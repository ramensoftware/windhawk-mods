// ==WindhawkMod==
// @id              file-explorer-address-bar-keep-parents-visible
// @name            File Explorer Address Bar Keep Parents Visible
// @description     Shortens long parent folder names in the file explorer address bar, so they stay visible and usable for navigation and drag & drop.
// @version         1.0.0
// @author          sxp2high
// @github          https://github.com/sxp2high
// @donateUrl       https://ko-fi.com/sxp2high
// @license         GPL-3.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# File Explorer Address Bar Keep Parents Visible

By default, Windows File Explorer will push parent folders into the `...` menu, when it can't fit them, rendering them unavailable.
  
With this Mod, the parents get shortened instead, remaining visible and usable for navigation and drag & drop:
  
![Before & After](https://i.imgur.com/R0MnDHq.png)

**The mod has a few different ways to use the address bar's space efficiently, while keeping the important things visible**
* The first level stays readable, and the current folder is trimmed only as a last resort, since they are most important
* If there is a drive letter involved, it will stay visible
* If there's still no room, the outermost folders move into the `...` menu

**More Info**
* For Windows 11 only
* Hover over a shortened folder to see its full name
* Only reads address bar UI text, doesn't touch any folders
* Some options can be changed through the settings menu, take a look!
* You can contact me through the profile link on top of this page
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- parentLevels: 6
  $name: Parent levels to keep visible
  $description: >-
    How many levels will be shortened max. (1-20) (Default: 6)
- keepChars: 4
  $name: Characters to show
  $description: >-
    Names are shortened only as much as needed, but at least this many
    characters stay visible (Default: 4)
- firstLevelChars: 15
  $name: Characters to show for the first level
  $description: >-
    Same as above, but only for the first level, like This PC or Network, so
    that it stays readable (Default: 15)
- marker: "..."
  $name: Text after shortened names
  $description: >-
    Shown at the end of a shortened name. Use any text you like, for example
    ".." or "~", or leave it empty for no text at all (Default: ...)
- onlyWhenNeeded: true
  $name: Shorten only when the path doesn't fit
  $description: >-
      When off, long parent names are always shortened
- neverTrimCurrent: false
  $name: Never shorten the current folder
  $description: >-
    By default, the current folder's name is trimmed if shortening the parents
    isn't enough. When on, it stays whole and parents may move into "..."
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <limits>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Media.Animation.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.h>

namespace wf = winrt::Windows::Foundation;
namespace mux = winrt::Microsoft::UI::Xaml;
namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
namespace muxm = winrt::Microsoft::UI::Xaml::Media;
namespace muxa = winrt::Microsoft::UI::Xaml::Media::Animation;

// What XAML's own trimming puts after a shortened text.
constexpr WCHAR kEllipsis[] = L"\u2026";

std::atomic<int> g_parentLevels{4};
std::atomic<int> g_keepChars{4};
std::atomic<int> g_firstLevelChars{15};
std::atomic<bool> g_onlyWhenNeeded{true};
std::atomic<bool> g_neverTrimCurrent{false};
std::atomic<bool> g_unloading{false};

std::mutex g_markerMutex;
std::wstring g_marker = kEllipsis;

std::mutex g_uiThreadsMutex;
std::unordered_set<DWORD> g_uiThreads;

// A text block we changed, with its previous local values.
struct Shortened {
    winrt::weak_ref<muxc::TextBlock> label;
    wf::IInspectable maxWidth, trimming, wrapping;
    std::wstring tooltip;  // Non-empty if the tooltip is ours.

    // Only used with a custom marker, see ShowText.
    std::wstring fullText;
    std::wstring shownText;
    muxa::Storyboard storyboard{nullptr};
};

// The widths PlanBreadcrumb last worked with. Changes of a few pixels are only
// layout rounding and are ignored, so that they can't cause flicker.
struct Room {
    double names = -1e9;
    double current = -1e9;

    static double Update(double& last, double width) {
        if (std::abs(width - last) > 4) {
            last = width;
        }
        return last;
    }
};

struct NavBar {
    void* key{};
    winrt::weak_ref<mux::FrameworkElement> element;
    winrt::event_token token{};
    std::vector<winrt::weak_ref<mux::FrameworkElement>> breadcrumbs;
    std::vector<Room> rooms;  // One per breadcrumb.
    std::vector<Shortened> shortened;
    std::wstring lastItems;
    ULONGLONG lastSearch = 0;
    ULONGLONG burstStart = 0;
    int burstCount = 0;
    int emptyPasses = 0;
    bool busy = false;
};

struct UiThread {
    std::vector<std::shared_ptr<NavBar>> navBars;
    std::unordered_map<std::wstring, double> textWidths;
};

// Freed on unload. A pointer, so nothing runs XAML code on thread exit.
thread_local UiThread* t_ui;

////////////////////////////////////////////////////////////////////////////////
// Visual tree

template <typename F>
void ForEachChild(mux::DependencyObject const& parent, F&& f) {
    int count = muxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        if (auto child = muxm::VisualTreeHelper::GetChild(parent, i)
                             .try_as<mux::FrameworkElement>()) {
            f(child);
        }
    }
}

void DumpTree(mux::FrameworkElement const& element, int depth) {
    auto textBlock = element.try_as<muxc::TextBlock>();
    Wh_Log(L"%*s%s#%s %s", depth * 2, L"",
           winrt::get_class_name(element).c_str(), element.Name().c_str(),
           textBlock ? textBlock.Text().c_str() : L"");
    if (depth < 30) {
        ForEachChild(element,
                     [&](auto const& child) { DumpTree(child, depth + 1); });
    }
}

void FindBreadcrumbs(mux::FrameworkElement const& element,
                     std::vector<mux::FrameworkElement>& found) {
    if (element.Name() == L"PART_BreadcrumbBar" ||
        element.try_as<muxc::BreadcrumbBar>()) {
        found.push_back(element);
        return;
    }
    ForEachChild(element,
                 [&](auto const& child) { FindBreadcrumbs(child, found); });
}

muxc::ItemsRepeater FindRepeater(mux::FrameworkElement const& element) {
    if (auto repeater = element.try_as<muxc::ItemsRepeater>()) {
        return repeater;
    }
    muxc::ItemsRepeater result{nullptr};
    ForEachChild(element, [&](auto const& child) {
        if (!result) {
            result = FindRepeater(child);
        }
    });
    return result;
}

void FindItemsByClassName(mux::FrameworkElement const& element,
                          std::vector<mux::FrameworkElement>& items) {
    std::wstring_view className{winrt::get_class_name(element)};
    if (className.find(L"BreadcrumbBarItem") != std::wstring_view::npos) {
        items.push_back(element);
        return;
    }
    ForEachChild(element, [&](auto const& child) {
        FindItemsByClassName(child, items);
    });
}

struct Crumb {
    mux::FrameworkElement element{nullptr};
    muxc::TextBlock label{nullptr};
    std::wstring text;
};

// The folder name of a label, even while ShowText displays something else.
std::wstring FullText(muxc::TextBlock const& label) {
    for (auto const& nav : t_ui->navBars) {
        for (auto const& shortened : nav->shortened) {
            if (!shortened.storyboard || shortened.label.get() != label) {
                continue;
            }
            // Explorer can reuse the label for another folder, so ask for the
            // current value underneath the animation.
            auto value = label.GetAnimationBaseValue(
                muxc::TextBlock::TextProperty());
            std::wstring text{winrt::unbox_value_or<winrt::hstring>(value, L"")};
            return text.empty() || text == shortened.shownText
                       ? shortened.fullText
                       : text;
        }
    }
    return std::wstring{label.Text()};
}

// The label is the longest visible text in the item, icon glyphs excluded.
void FindLabel(mux::FrameworkElement const& element, Crumb& crumb) {
    if (element.Visibility() == mux::Visibility::Collapsed ||
        element.try_as<muxc::FontIcon>()) {
        return;
    }
    if (auto textBlock = element.try_as<muxc::TextBlock>()) {
        std::wstring text = FullText(textBlock);
        bool glyph =
            text.size() == 1 && text[0] >= 0xE000 && text[0] <= 0xF8FF;
        if (!glyph && text.size() > crumb.text.size()) {
            crumb.label = textBlock;
            crumb.text = std::move(text);
        }
        return;
    }
    ForEachChild(element,
                 [&](auto const& child) { FindLabel(child, crumb); });
}

// Returns the folders, outermost first. ellipsisWidth and otherWidth receive the
// widths of the items without text (the "..." button, icons).
std::vector<Crumb> CollectCrumbs(mux::FrameworkElement const& bar,
                                 double& ellipsisWidth,
                                 double& otherWidth) {
    std::vector<mux::FrameworkElement> items;
    auto repeater = FindRepeater(bar);
    if (repeater) {
        // Visual child order isn't necessarily the item order.
        std::vector<std::pair<int, mux::FrameworkElement>> indexed;
        ForEachChild(repeater, [&](auto const& child) {
            int index = repeater.GetElementIndex(child);
            if (index >= 0) {
                indexed.emplace_back(index, child);
            }
        });
        std::sort(indexed.begin(), indexed.end(), [](auto& a, auto& b) {
            return a.first < b.first;
        });
        for (auto& [index, item] : indexed) {
            items.push_back(item);
        }
    } else {
        FindItemsByClassName(bar, items);
    }

    std::vector<Crumb> crumbs;
    for (auto const& item : items) {
        Crumb crumb{item};
        FindLabel(item, crumb);
        if (crumb.label) {
            crumbs.push_back(std::move(crumb));
        } else if (repeater && repeater.GetElementIndex(item) == 0) {
            ellipsisWidth = item.DesiredSize().Width;
        } else {
            otherWidth += item.DesiredSize().Width;
        }
    }
    return crumbs;
}

////////////////////////////////////////////////////////////////////////////////
// Shortening

double TextWidth(muxc::TextBlock const& like, std::wstring const& text) {
    std::wstring key = std::to_wstring(like.FontSize()) + L'|' +
                       std::to_wstring(like.FontWeight().Weight) + L'|' + text;
    auto& cache = t_ui->textWidths;
    if (auto it = cache.find(key); it != cache.end()) {
        return it->second;
    }

    muxc::TextBlock probe;
    probe.FontFamily(like.FontFamily());
    probe.FontSize(like.FontSize());
    probe.FontWeight(like.FontWeight());
    probe.FontStyle(like.FontStyle());
    probe.CharacterSpacing(like.CharacterSpacing());
    probe.Text(text);
    constexpr float kInfinity = std::numeric_limits<float>::infinity();
    probe.Measure({kInfinity, kInfinity});
    double width = probe.DesiredSize().Width;

    if (cache.size() > 1000) {
        cache.clear();
    }
    if (width > 0) {
        cache.emplace(std::move(key), width);
    }
    return width;
}

struct Change {
    muxc::TextBlock label{nullptr};
    double width;
    std::wstring text;
    std::wstring shownText;  // Empty if XAML's own trimming does the job.
};

// The first characters of a name, without splitting a surrogate pair.
std::wstring Prefix(std::wstring const& text, size_t length) {
    std::wstring prefix = text.substr(0, length);
    if (prefix.size() > 1 && IS_HIGH_SURROGATE(prefix.back())) {
        prefix.pop_back();
    } else if (prefix.size() == 1 && IS_HIGH_SURROGATE(prefix[0])) {
        prefix = text.substr(0, 2);
    }
    return prefix;
}

// The length of a drive letter at the end of a name, like " (D:)", or 0.
size_t DriveSuffixLength(std::wstring const& text) {
    constexpr size_t kLength = 5;
    if (text.size() <= kLength) {
        return 0;
    }
    std::wstring_view end{text};
    end.remove_prefix(text.size() - kLength);
    bool letter = (end[2] >= L'A' && end[2] <= L'Z') ||
                  (end[2] >= L'a' && end[2] <= L'z');
    return letter && end.starts_with(L" (") && end.ends_with(L":)") ? kLength
                                                                    : 0;
}

// The first characters of a name and the marker. Drives keep their letter.
std::wstring ShortText(std::wstring const& text,
                       std::wstring const& marker,
                       size_t length) {
    size_t suffix = DriveSuffixLength(text);
    std::wstring result = Prefix(text.substr(0, text.size() - suffix), length);
    while (result.size() > 1 && result.back() == L' ') {
        result.pop_back();
    }
    return result + marker + text.substr(text.size() - suffix);
}

// Exactly wide enough for a shortened text. With the default marker, XAML's own
// character trimming then produces that text.
double ShortWidth(muxc::TextBlock const& label, std::wstring const& shortText) {
    return std::ceil(TextWidth(label, shortText)) + 1;
}

// Shortens a name to the width, but keeps at least minLength characters.
Change Shorten(muxc::TextBlock const& label,
               std::wstring const& text,
               std::wstring const& marker,
               size_t minLength,
               double width) {
    size_t suffix = DriveSuffixLength(text);
    size_t low = minLength;
    size_t high = text.size() - suffix - 1;
    while (low < high) {
        size_t middle = (low + high + 1) / 2;
        if (ShortWidth(label, ShortText(text, marker, middle)) <= width) {
            low = middle;
        } else {
            high = middle - 1;
        }
    }

    std::wstring shortText = ShortText(text, marker, low);
    bool xamlTrimming = marker == kEllipsis && !suffix;
    return {label, ShortWidth(label, shortText), text,
            xamlTrimming ? std::wstring{} : shortText};
}

// Characters of the current folder that stay visible when it has to be trimmed.
constexpr size_t kMinCurrentChars = 12;

// Decides which labels of one breadcrumb bar should be shortened.
void PlanBreadcrumb(mux::FrameworkElement const& bar,
                    Room& lastRoom,
                    std::vector<Change>& plan,
                    std::wstring& itemsText) {
    double ellipsisWidth = 0;
    double otherWidth = 0;
    auto crumbs = CollectCrumbs(bar, ellipsisWidth, otherWidth);
    for (auto const& crumb : crumbs) {
        itemsText += crumb.text;
        itemsText += L" | ";
    }
    if (crumbs.size() < 2) {
        return;
    }

    size_t parents = crumbs.size() - 1;  // The last one is the current folder.
    size_t levels = g_parentLevels;
    size_t first = parents > levels ? parents - levels : 0;
    bool onlyWhenNeeded = g_onlyWhenNeeded;
    std::wstring marker;
    {
        std::lock_guard lock(g_markerMutex);
        marker = g_marker;
    }

    // Names that wouldn't get shorter stay whole. The default marker counts as
    // three characters, the way it's written in the settings.
    size_t markerLength = marker == kEllipsis ? 3 : marker.size();

    // Based on the unshortened text, so the result doesn't depend on what is
    // shortened right now. That avoids flip-flopping between two states.
    auto margin = bar.Margin();
    double available = std::min<double>(
        muxc::Primitives::LayoutInformation::GetLayoutSlot(bar).Width -
            margin.Left - margin.Right,
        bar.MaxWidth());
    if (auto control = bar.try_as<muxc::Control>()) {
        auto padding = control.Padding();
        available -= padding.Left + padding.Right;
    }

    // The "..." button only appears if folders are left out. Everything but the
    // names themselves (chevrons, padding, icons) has a fixed width.
    double fixed = otherWidth + (first > 0 ? ellipsisWidth : 0);
    double names = 0;
    std::vector<double> extraWidths(crumbs.size());
    std::vector<double> nameWidths(crumbs.size());
    for (size_t i = first; i < crumbs.size(); i++) {
        auto const& crumb = crumbs[i];
        auto labelMargin = crumb.label.Margin();
        extraWidths[i] = crumb.element.DesiredSize().Width -
                         crumb.label.DesiredSize().Width + labelMargin.Left +
                         labelMargin.Right;
        nameWidths[i] = TextWidth(crumb.label, crumb.text);
        fixed += extraWidths[i];
        names += nameWidths[i];
    }

    // Diagnostics, logged together with the items.
    itemsText += L"needed=" + std::to_wstring(std::lround(fixed + names)) +
                 L" available=" + std::to_wstring(std::lround(available));

    // The room for the names, with a small reserve.
    double budget = Room::Update(lastRoom.names, available - 8 - fixed);
    if (onlyWhenNeeded && names <= budget) {
        return;
    }

    // The parents that can be shortened, and their smallest widths.
    std::vector<double> minWidths(crumbs.size());
    for (size_t i = first; i < parents; i++) {
        auto const& [element, label, text] = crumbs[i];
        size_t keep = i == 0 ? g_firstLevelChars : g_keepChars;
        minWidths[i] = nameWidths[i];
        if (text.size() - DriveSuffixLength(text) > keep + markerLength) {
            minWidths[i] =
                std::min(minWidths[i],
                         ShortWidth(label, ShortText(text, marker, keep)));
        }
    }

    // Longest names first: find the largest common limit with which all names
    // fit. Only the names that are wider than the limit get shortened.
    double limit = 0;
    if (onlyWhenNeeded) {
        double high = *std::max_element(nameWidths.begin(), nameWidths.end());
        while (high - limit > 0.5) {
            double middle = (limit + high) / 2;
            double total = nameWidths[parents];
            for (size_t i = first; i < parents; i++) {
                total += std::clamp(middle, minWidths[i], nameWidths[i]);
            }
            (total <= budget ? limit : high) = middle;
        }
    }

    for (size_t i = first; i < parents; i++) {
        auto const& [element, label, text] = crumbs[i];
        if (minWidths[i] >= nameWidths[i] || limit >= nameWidths[i]) {
            continue;
        }
        auto change = Shorten(label, text, marker,
                              i == 0 ? g_firstLevelChars : g_keepChars, limit);
        if (change.width < nameWidths[i]) {
            names -= nameWidths[i] - change.width;
            nameWidths[i] = change.width;
            plan.push_back(std::move(change));
        }
    }

    // Last resort: the parents are as short as they get and it still doesn't
    // fit, so trim the current folder by as much as is missing.
    auto const& [element, label, text] = crumbs.back();
    if (g_neverTrimCurrent || names <= budget ||
        text.size() - DriveSuffixLength(text) <= kMinCurrentChars) {
        return;
    }

    // If even that isn't enough, the outermost folders will end up in "...",
    // and the current folder can use the space they leave.
    double minWidth =
        ShortWidth(label, ShortText(text, marker, kMinCurrentChars));
    double room = budget - (names - nameWidths[parents]);
    for (size_t i = first; i < parents && room < minWidth; i++) {
        room += extraWidths[i] + nameWidths[i];
        if (i == 0) {
            room -= ellipsisWidth;
        }
    }
    room = Room::Update(lastRoom.current, room);

    auto change = Shorten(label, text, marker, kMinCurrentChars, room);
    if (change.width < nameWidths[parents] && room < nameWidths[parents]) {
        plan.push_back(std::move(change));
    }
}

void RestoreValue(muxc::TextBlock const& label,
                  mux::DependencyProperty const& property,
                  wf::IInspectable const& value) {
    if (value == mux::DependencyProperty::UnsetValue()) {
        label.ClearValue(property);
    } else {
        label.SetValue(property, value);
    }
}

// Displays a text without touching the label's real one. A finished animation
// holds its value on top of it, so Explorer's own updates and bindings keep
// working. An empty text ends that.
void ShowText(Shortened& shortened,
              muxc::TextBlock const& label,
              std::wstring const& text) {
    if (shortened.storyboard) {
        shortened.storyboard.Stop();
        shortened.storyboard = nullptr;
    }
    shortened.shownText = text;
    if (text.empty()) {
        return;
    }

    try {
        muxa::DiscreteObjectKeyFrame frame;
        frame.KeyTime(muxa::KeyTime{wf::TimeSpan{0}});
        frame.Value(winrt::box_value(winrt::hstring{text}));
        muxa::ObjectAnimationUsingKeyFrames animation;
        animation.KeyFrames().Append(frame);
        muxa::Storyboard::SetTarget(animation, label);
        muxa::Storyboard::SetTargetProperty(animation, L"Text");
        muxa::Storyboard storyboard;
        storyboard.Children().Append(animation);
        storyboard.Begin();
        shortened.storyboard = storyboard;
    } catch (...) {
        // The label is still trimmed by XAML, with the default marker.
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

void Restore(Shortened& shortened) {
    auto label = shortened.label.get();
    if (!label) {
        return;
    }
    ShowText(shortened, label, L"");
    RestoreValue(label, mux::FrameworkElement::MaxWidthProperty(),
                 shortened.maxWidth);
    RestoreValue(label, muxc::TextBlock::TextTrimmingProperty(),
                 shortened.trimming);
    RestoreValue(label, muxc::TextBlock::TextWrappingProperty(),
                 shortened.wrapping);
    if (!shortened.tooltip.empty()) {
        muxc::ToolTipService::SetToolTip(label, nullptr);
    }
}

// Brings the visual tree in line with the plan. Returns true if the layout was
// affected.
bool Reconcile(NavBar& nav, std::vector<Change> const& plan) {
    bool changed = false;

    std::erase_if(nav.shortened, [&](Shortened& shortened) {
        auto label = shortened.label.get();
        if (label && std::any_of(plan.begin(), plan.end(), [&](auto& change) {
                return change.label == label;
            })) {
            return false;
        }
        Restore(shortened);
        changed |= !!label;
        return true;
    });

    for (auto const& change : plan) {
        auto const& label = change.label;
        auto it = std::find_if(
            nav.shortened.begin(), nav.shortened.end(),
            [&](auto& s) { return s.label.get() == label; });
        if (it == nav.shortened.end()) {
            nav.shortened.push_back(
                {winrt::make_weak(label),
                 label.ReadLocalValue(mux::FrameworkElement::MaxWidthProperty()),
                 label.ReadLocalValue(muxc::TextBlock::TextTrimmingProperty()),
                 label.ReadLocalValue(muxc::TextBlock::TextWrappingProperty()),
                 {}});
            it = nav.shortened.end() - 1;
        }

        if (label.MaxWidth() != change.width) {
            label.MaxWidth(change.width);
            changed = true;
        }
        if (label.TextTrimming() != mux::TextTrimming::CharacterEllipsis) {
            label.TextTrimming(mux::TextTrimming::CharacterEllipsis);
            changed = true;
        }
        if (label.TextWrapping() != mux::TextWrapping::NoWrap) {
            label.TextWrapping(mux::TextWrapping::NoWrap);
            changed = true;
        }

        it->fullText = change.text;
        if (it->shownText != change.shownText) {
            ShowText(*it, label, change.shownText);
            changed = true;
        }

        bool ourTooltip = !it->tooltip.empty();
        if (ourTooltip ? it->tooltip != change.text
                       : !muxc::ToolTipService::GetToolTip(label)) {
            muxc::ToolTipService::SetToolTip(label,
                                             winrt::box_value(change.text));
            it->tooltip = change.text;
        }
    }

    return changed;
}

void Apply(NavBar& nav) {
    if (g_unloading || nav.busy || !t_ui) {
        return;
    }

    // Safety valve against a layout loop.
    ULONGLONG now = GetTickCount64();
    if (now - nav.burstStart > 1000) {
        nav.burstStart = now;
        nav.burstCount = 0;
    }
    if (nav.burstCount >= 20) {
        return;
    }

    nav.busy = true;
    try {
        if (auto element = nav.element.get()) {
            bool stale =
                nav.breadcrumbs.empty() || now - nav.lastSearch > 1000;
            for (auto const& weak : nav.breadcrumbs) {
                auto bar = weak.get();
                stale = stale || !bar || !bar.IsLoaded();
            }
            if (stale) {
                nav.lastSearch = now;
                nav.breadcrumbs.clear();
                std::vector<mux::FrameworkElement> found;
                FindBreadcrumbs(element, found);
                for (auto const& bar : found) {
                    nav.breadcrumbs.push_back(winrt::make_weak(bar));
                }
            }

            std::vector<Change> plan;
            std::wstring itemsText;
            nav.rooms.resize(nav.breadcrumbs.size());
            for (size_t i = 0; i < nav.breadcrumbs.size(); i++) {
                if (auto bar = nav.breadcrumbs[i].get()) {
                    PlanBreadcrumb(bar, nav.rooms[i], plan, itemsText);
                }
            }

            // Diagnostics, visible with debug logging enabled.
            if (itemsText.empty()) {
                if (++nav.emptyPasses == 30) {
                    Wh_Log(L"No breadcrumb items found, navigation bar tree:");
                    DumpTree(element, 0);
                }
            } else if (itemsText != nav.lastItems) {
                if (nav.lastItems.empty()) {
                    for (auto const& weak : nav.breadcrumbs) {
                        if (auto bar = weak.get()) {
                            DumpTree(bar, 0);
                        }
                    }
                }
                Wh_Log(L"Items: %s", itemsText.c_str());
                nav.lastItems = itemsText;
            }

            if (Reconcile(nav, plan)) {
                nav.burstCount++;
            }
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
    nav.busy = false;
}

// Called on the UI thread with a NavigationBarControl interface pointer.
void Track(void* pThis) {
    if (g_unloading || !pThis) {
        return;
    }

    try {
        if (!t_ui) {
            t_ui = new UiThread;
        }

        auto& navBars = t_ui->navBars;
        std::erase_if(navBars,
                      [](auto const& nav) { return !nav->element.get(); });
        for (auto const& nav : navBars) {
            if (nav->key == pThis) {
                return;
            }
        }

        mux::FrameworkElement element{nullptr};
        winrt::check_hresult(static_cast<IUnknown*>(pThis)->QueryInterface(
            winrt::guid_of<mux::FrameworkElement>(), winrt::put_abi(element)));

        auto nav = std::make_shared<NavBar>();
        nav->key = pThis;
        nav->element = winrt::make_weak(element);
        nav->token = element.LayoutUpdated(
            [nav](auto&&, auto&&) { Apply(*nav); });
        navBars.push_back(nav);

        std::lock_guard lock(g_uiThreadsMutex);
        g_uiThreads.insert(GetCurrentThreadId());
        Wh_Log(L"Tracking a navigation bar");
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Hooks

using OnApplyTemplate_t = int32_t(WINAPI*)(void* pThis);
OnApplyTemplate_t OnApplyTemplate_Original;
int32_t WINAPI OnApplyTemplate_Hook(void* pThis) {
    int32_t result = OnApplyTemplate_Original(pThis);
    Track(pThis);
    return result;
}

using LayoutOverride_t = int32_t(WINAPI*)(void* pThis,
                                          wf::Size size,
                                          wf::Size* resultSize);
LayoutOverride_t MeasureOverride_Original;
int32_t WINAPI MeasureOverride_Hook(void* pThis,
                                    wf::Size size,
                                    wf::Size* resultSize) {
    int32_t result = MeasureOverride_Original(pThis, size, resultSize);
    Track(pThis);
    return result;
}

LayoutOverride_t ArrangeOverride_Original;
int32_t WINAPI ArrangeOverride_Hook(void* pThis,
                                    wf::Size size,
                                    wf::Size* resultSize) {
    int32_t result = ArrangeOverride_Original(pThis, size, resultSize);
    Track(pThis);
    return result;
}

bool HookFileExplorerExtensions(HMODULE module) {
    // FileExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::NavigationBarControl,struct winrt::Microsoft::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))"},
            &OnApplyTemplate_Original,
            OnApplyTemplate_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::NavigationBarControl,struct winrt::Microsoft::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &MeasureOverride_Original,
            MeasureOverride_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::NavigationBarControl,struct winrt::Microsoft::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &ArrangeOverride_Original,
            ArrangeOverride_Hook,
            true,
        },
    };

    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

std::atomic<bool> g_hookAttempted;

// FileExplorerExtensions.dll may only be loaded with the first window.
void HookIfLoaded(bool apply) {
    HMODULE module = GetModuleHandleW(L"FileExplorerExtensions.dll");
    if (!module || g_hookAttempted.exchange(true)) {
        return;
    }
    if (!HookFileExplorerExtensions(module)) {
        Wh_Log(L"HookSymbols failed");
    } else if (apply) {
        Wh_ApplyHookOperations();
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName,
                                   HANDLE file,
                                   DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
    DWORD lastError = GetLastError();
    if (module && !g_hookAttempted && !g_unloading &&
        module == GetModuleHandleW(L"FileExplorerExtensions.dll")) {
        HookIfLoaded(true);
    }
    SetLastError(lastError);
    return module;
}

////////////////////////////////////////////////////////////////////////////////
// Running code on the UI threads

bool RunOnWindowThread(HWND hWnd, void (*proc)()) {
    static const UINT message = RegisterWindowMessageW(
        L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (!threadId) {
        return false;
    }
    if (threadId == GetCurrentThreadId()) {
        proc();
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                auto* data = reinterpret_cast<CWPSTRUCT const*>(lParam);
                if (data->message == message) {
                    reinterpret_cast<void (*)()>(data->lParam)();
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }

    SendMessageW(hWnd, message, 0, reinterpret_cast<LPARAM>(proc));
    UnhookWindowsHookEx(hook);
    return true;
}

void RunOnUiThreads(void (*proc)()) {
    std::vector<DWORD> threads;
    {
        std::lock_guard lock(g_uiThreadsMutex);
        threads.assign(g_uiThreads.begin(), g_uiThreads.end());
    }

    for (DWORD threadId : threads) {
        HWND hWnd = nullptr;
        EnumThreadWindows(
            threadId,
            [](HWND window, LPARAM lParam) -> BOOL {
                *reinterpret_cast<HWND*>(lParam) = window;
                return FALSE;
            },
            reinterpret_cast<LPARAM>(&hWnd));
        if (hWnd) {
            RunOnWindowThread(hWnd, proc);
        }
    }
}

void RefreshThread() {
    if (!t_ui) {
        return;
    }
    t_ui->textWidths.clear();
    for (auto const& nav : t_ui->navBars) {
        nav->burstCount = 0;
        Apply(*nav);
    }
}

void CleanupThread() {
    if (!t_ui) {
        return;
    }
    for (auto const& nav : t_ui->navBars) {
        try {
            if (auto element = nav->element.get()) {
                element.LayoutUpdated(nav->token);
            }
            for (auto& shortened : nav->shortened) {
                Restore(shortened);
            }
            nav->shortened.clear();
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult().value);
        }
    }
    delete t_ui;
    t_ui = nullptr;
}

// Resizes the XAML areas of open windows by one pixel and back, so that the
// layout hooks run and the mod applies without reopening the windows.
void NudgeExplorerWindows() {
    EnumWindows(
        [](HWND hWnd, LPARAM) -> BOOL {
            DWORD processId = 0;
            WCHAR className[64];
            GetWindowThreadProcessId(hWnd, &processId);
            if (processId != GetCurrentProcessId() ||
                !GetClassNameW(hWnd, className, ARRAYSIZE(className)) ||
                wcscmp(className, L"CabinetWClass") != 0) {
                return TRUE;
            }

            EnumChildWindows(
                hWnd,
                [](HWND child, LPARAM) -> BOOL {
                    WCHAR className[64];
                    RECT rc;
                    if (GetClassNameW(child, className, ARRAYSIZE(className)) &&
                        wcscmp(className,
                               L"Microsoft.UI.Content.DesktopChildSiteBridge") ==
                            0 &&
                        GetWindowRect(child, &rc) && rc.right - rc.left > 10) {
                        int width = rc.right - rc.left;
                        int height = rc.bottom - rc.top;
                        constexpr UINT kFlags =
                            SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE;
                        SetWindowPos(child, nullptr, 0, 0, width - 1, height,
                                     kFlags);
                        Sleep(100);
                        SetWindowPos(child, nullptr, 0, 0, width, height,
                                     kFlags);
                    }
                    return TRUE;
                },
                0);
            return TRUE;
        },
        0);
}

////////////////////////////////////////////////////////////////////////////////
// Mod entry points

void LoadSettings() {
    g_parentLevels = std::clamp(Wh_GetIntSetting(L"parentLevels"), 1, 20);
    g_keepChars = std::clamp(Wh_GetIntSetting(L"keepChars"), 1, 40);
    g_firstLevelChars =
        std::clamp(Wh_GetIntSetting(L"firstLevelChars"), 1, 100);
    g_onlyWhenNeeded = Wh_GetIntSetting(L"onlyWhenNeeded") != 0;
    g_neverTrimCurrent = Wh_GetIntSetting(L"neverTrimCurrent") != 0;

    auto setting = WindhawkUtils::StringSetting::make(L"marker");
    std::wstring marker = setting.get();
    if (marker == L"...") {
        marker = kEllipsis;
    }
    std::lock_guard lock(g_markerMutex);
    g_marker = std::move(marker);
}

BOOL Wh_ModInit() {
    Wh_Log(L">");
    LoadSettings();
    HookIfLoaded(false);

    auto loadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(
        GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW"));
    WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                   &LoadLibraryExW_Original);
    return TRUE;
}

void Wh_ModAfterInit() {
    HookIfLoaded(true);
    NudgeExplorerWindows();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    RunOnUiThreads(RefreshThread);
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
}

void Wh_ModUninit() {
    Wh_Log(L">");
    RunOnUiThreads(CleanupThread);
}