// ==WindhawkMod==
// @id              explorer-masonry-view
// @name            Explorer Masonry View
// @description     Adds a masonry gallery to File Explorer.
// @version         1.0.9
// @author          nami
// @github          https://github.com/nakunakumanami-design
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lruntimeobject -lole32 -loleaut32 -luuid -lshell32 -lgdi32 -lcomctl32 -lwindowscodecs -lshlwapi -ladvapi32 -lbcrypt -lgdiplus -lmfuuid
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Explorer Masonry View

Choose **View > Masonry** to browse photos and videos. Explorer remembers your choice per folder.

## Controls
- **Ctrl+wheel** resizes thumbnails. **Ctrl+Shift+R** rearranges tiles without changing file order.
- Click a photo to enlarge it. Scroll to zoom, drag to pan, or press **F** to fit. Browse with the filmstrip or arrow keys.
- Click the play badge for inline video or GIF playback. **Space** pauses or resumes.
- Press **L** to toggle a Like. Click the toolbar heart to browse Likes or right-click it to recover missing files.
- Press **Esc** to return to the gallery or leave Masonry.

## Notes
- Windows 11 · Modern View menu
- Local fixed and removable drives · 50,000 media files per folder
- Likes and folder preferences retained when disabled

## Screenshots

![Masonry view](https://i.imgur.com/TwOZdew.jpeg)

![Masonry view](https://i.imgur.com/m3F4b1k.jpeg)

![Media viewer](https://i.imgur.com/XhSQrGC.jpeg)

![Media viewer](https://i.imgur.com/cWhbbYG.jpeg)
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- layout:
    - thumbnailWidth: 385
      $name: Thumbnail width (px)
      $description: Height follows the original proportions. Minimum width is 90% and minimum height is 51% of this value where the pane permits. Ctrl+wheel adjusts the current tab.
      #! $min: 64
      #! $max: 512
      #! $format: slider
    - columns: 4
      $name: Columns
      $description: Preferred count across the gallery. Wider windows may fit more columns without enlarging the thumbnails.
      #! $min: 1
      #! $max: 5
      #! $format: slider
    - rollStrength: 100
      $name: Reroll strength (%)
      $description: From subtle changes to strong changes. Each roll uses fresh width targets.
      #! $min: 0
      #! $max: 100
      #! $format: slider
    - offset: 100
      $name: Tiling offset (%)
      $description: From aligned rows to staggered neighboring images. The pane width and original proportions limit feasible offsets.
      #! $min: 0
      #! $max: 100
      #! $format: slider
    - history: 150
      $name: Recent sizes to avoid
      $description: Avoid exact and nearby widths for each file, prioritizing the last five rolls. Zero still checks the preceding roll.
      #! $min: 0
      #! $max: 150
      #! $format: slider
    - randomizeOnOpen: false
      $name: Randomize on open
      $description: Start a fresh arrangement on each opening. The die rerolls without changing file order.
  $name: Layout
- spacing:
    - horizontalGap: 2
      $name: Horizontal image gap (0–40)
    - verticalGap: 2
      $name: Vertical image gap (0–40)
    - leftMargin: 6
      $name: Left border spacing (0–60)
    - rightMargin: 6
      $name: Right border spacing (0–60)
      $description: Space after the final column, measured to the scrollbar track when scrolling is available.
    - topMargin: 6
      $name: Top border spacing (0–60)
    - bottomMargin: 6
      $name: Bottom border spacing (0–60)
  $name: Gaps and margins
- appearance:
    - showVideos: true
      $name: Show videos
      $description: Include local video files alongside pictures. Configure playback under Media playback. Animated GIFs remain available when videos are hidden. Click a poster to enlarge. Click its play badge to play inline. Enter opens your player.
    - background: light
      $name: Background
      $options:
      - system: System
      - light: White
      - dark: Dark
      - custom: Custom
    - customColor: "#16171A"
      $name: Custom background (#RRGGBB)
      $description: Used when Background is set to Custom.
    - radius: 6
      $name: Tile corner radius (0–32)
    - captions: false
      $name: Always show filenames
    - hoverNames: true
      $name: Show filenames on hover
      $description: Wrap the full filename over the hovered file when permanent filenames are off.
    - filmstripWidth: 50
      $name: Filmstrip width (40–160 logical pixels)
      $description: Smaller panes limit the strip to preserve room for the viewer.
      #! $format: slider
      #! $min: 40
      #! $max: 160
    - filmstripZoom: 175
      $name: Filmstrip hover magnification (100–250%)
      $description: Thumbnails expand to the left over the viewer. Set to 100 to disable.
      #! $format: slider
      #! $min: 100
      #! $max: 250
  $name: Appearance and filenames
- playback:
    - trigger: staggered
      $name: Start playback
      $options:
      - click: Click the play badge
      - hover: Hover over a video or animated GIF
      - auto: Auto — one at a time
      - together: Auto — all at once
      - staggered: Auto — staggered
      $description: Auto waits for scrolling to settle. Parallel modes play visible clips together and allow one audible clip. Decoding several videos can use substantial resources.
    - startInterval: 1500
      $name: Staggered start interval (ms)
      #! $min: 100
      #! $max: 5000
      #! $format: slider
      $description: In staggered mode, start the next visible clip after this delay while earlier clips keep playing.
    - hoverDelay: 500
      $name: Hover delay (ms)
      #! $min: 0
      #! $max: 3000
      #! $format: slider
      $description: Time over the same video or animated GIF before playback starts in Hover mode.
    - muted: true
      $name: Mute videos by default
      $description: Applies to each new video. Click the speaker on the playing tile to toggle sound for that playback.
    - cycleVisible: true
      $name: Cycle visible media
      $description: Applies only to Auto — one at a time. Start nearest the center. Turn this off to play only the central video or GIF.
    - playsPerVideo: 3
      $name: Plays per item before cycling
      #! $min: 1
      #! $max: 10
      #! $format: slider
      $description: In Auto with cycling enabled, count the first play as 1. Set 3 for the first play and two repeats before advancing.
    - loopVideos: true
      $name: Loop media
      $description: Repeat the group in sequential cycling mode. In parallel modes each video or GIF repeats independently.
  $name: Media playback
- scroll:
    - scrollMode: drag
      $name: Masonry scrolling
      $description: Applies only inside Masonry. Plain wheel ignores the motion sliders.
      $options:
      - drag: Middle-button drag with momentum
      - wheel: Smooth wheel with momentum
      - both: Middle-button drag and smooth wheel
      - plain: Plain wheel only
    - momentumMs: 430
      $name: Momentum weight (ms)
      $description: Time for glide speed to drop by half. Higher values also increase wheel travel.
      #! $min: 150
      #! $max: 850
      #! $format: slider
    - smoothingMs: 22
      $name: Smoothing (ms)
      $description: Higher values soften the start of a drag or wheel movement.
      #! $min: 0
      #! $max: 120
      #! $format: slider
    - sensitivityPercent: 100
      $name: Sensitivity (%)
      #! $min: 25
      #! $max: 200
      #! $format: slider
  $name: Scrolling
- render:
    - quality: high
      $name: Thumbnail quality
      $options:
      - fast: Fast
      - standard: Standard
      - high: High
      - ultra: Ultra
    - interpolation: highQuality
      $name: Image interpolation
      $options:
      - bilinear: Bilinear
      - bicubic: Bicubic
      - highQuality: High quality
    - adaptive: true
      $name: Adaptive resolution (account for monitor DPI)
    - cacheMB: 128
      $name: Shared thumbnail budget (32–512 MB)
      $description: Up to half can hold the visible thumbnails of three recently used galleries.
  $name: Image quality and memory
*/
// ==/WindhawkModSettings==
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commctrl.h>
#include <windhawk_utils.h>
#include <exdisp.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <wincodec.h>
#include <shellapi.h>
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif
#include <utility>
#include <cstdlib>
#include <algorithm>
#include <atomic>
#include <array>
#include <vector>
#include <string>
#include <memory>
#include <mutex>
#include <cwchar>
#include <cstring>
#include <map>
#include <cmath>
#include <deque>
#include <set>
#include <unordered_map>
#include <optional>
#include <ole2.h>
#include <bcrypt.h>
#include <sddl.h>
#include <propsys.h>
#include <propkey.h>
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-W#warnings"
#include <mfplay.h>
#pragma clang diagnostic pop
#include <initializer_list>
#include <gdiplus.h>
#include <shlguid.h>
#include <servprov.h>
// Winbase.h defines a zero-argument macro that collides with WinUI animation methods.
#ifdef GetCurrentTime
#undef GetCurrentTime
#endif
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.System.h>
#include <type_traits>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Markup.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
namespace mg9 {
using U = unsigned long long;
constexpr int limit = 50000;
struct Tile {
    int x = 0, y = 0, w = 0, h = 0, col = 0;
};
struct Shape {
    int w = 1, h = 1;
};
U nextNumber(U & state) {
    U z = (state += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}
Tile containPhoto(Shape s, int w, int h) {
    if (s.w <= 0 || s.h <= 0) s = {1, 1};
    int dw = w, dh = h;
    if (1LL * w * s.h <= 1LL * h * s.w) dh = std::max(1, int((1LL * w * s.h + s.w / 2) / s.w));
    else dw = std::max(1, int((1LL * h * s.w + s.h / 2) / s.h));
    return {(w - dw) / 2, (h - dh) / 2, dw, dh};
}
struct RollHistory {
    std::deque<std::vector<unsigned short>> widths;
    U roster = 0;
    void clear() {
        widths.clear();
        roster = 0;
    }
    void remember(U order, const std::vector<Tile>& tiles, int depth) {
        if (roster != order) clear();
        roster = order;
        widths.emplace_front(tiles.size());
        for (size_t i = 0; i < tiles.size(); ++i) widths.front()[i] = static_cast<unsigned short>(tiles[i].w);
        while (int(widths.size()) > std::max(1, depth)) widths.pop_back();
    }
};
struct Layout {
    int width = 0, height = 0, cols = 0, extent = 0, scroll = 0, gap = 0, label = 0, rail = 0, vgap = 0, topMargin = 0, bottomMargin = 0;
    int shortRoll = 0, unfilled = 0;
    struct Recipe {
        int count = 0, k = 0;
        bool junction = false, open = false;
        unsigned short order[44] {};
    };
    std::vector<Recipe> recipes;
    int contentSpan = 0;
    U recipeKey = 0;
    int densitySpan = 0, densityTarget = 0, densityColumns = 0, replaySpan = 0;
    std::vector<unsigned short> sizeReference;


    std::vector<Tile> tiles;
    std::vector<std::vector<int>> lanes;
    int maximum() const {
        return std::max(0, extent - height);
    }
    void seek(long long y) {
        scroll = int(std::clamp(y, 0LL, 1LL * maximum()));
    }
    int first(int c, int top) const {
        auto & lane = lanes[c];
        return int(std::lower_bound(lane.begin(), lane.end(), top, [&](int i, int y) {
            return tiles[i].y + tiles[i].h + label <= y;
        }) - lane.begin());
    }
    template<class F> void visit(int pad, F fn) const {
        for (int c = 0; c < cols; ++c) {
            const auto & lane = lanes[c];
            for (int j = first(c, scroll - pad); j < int(lane.size()); ++j) {
                int i = lane[j];
                const auto & t = tiles[i];
                if (t.y >= scroll + height + pad) break;
                fn(i, t);
            }
        }
    }
    int hit(int x, int y) const {
        if (x < 0 || y < 0 || x >= width - rail || y >= height) return -1;
        y += scroll;
        for (int c = 0; c < cols; ++c) {
            int k = first(c, y);
            if (k >= int(lanes[c].size())) continue;
            int i = lanes[c][k];
            auto t = tiles[i];
            if (t.y <= y && y < t.y + t.h + label && x >= t.x && x < t.x + t.w) return i;
        }
        return -1;
    }
    int anchor() const {
        int best = -1;
        visit(0, [&](int i, Tile) {
            if (best < 0 || i < best) best = i;
        });
        return best;
    }
    // Solve a band of stacks. Each stack's height is linear in its width.
    // Closed bands share an exact baseline. The last band has no baseline.
    void build(const std::vector<Shape>& sizes, int w, int h, int target, int spacing, int caption, int bar,
               int vertical, int ml, int mr, int mt, int mb, int offset, int depth,
               U seed, const RollHistory & past, const std::vector<int>& originals, int columns = 4, int strength = 60, bool retainGeometry = false,
               const std::atomic<U>* generation = nullptr, U expected = 0,
               const std::atomic<bool>* retired = nullptr, const std::atomic<bool>* inactive = nullptr) {
        auto canceled = [&] {
            return (generation && generation->load() != expected) ||
                   (retired && retired->load()) || (inactive && inactive->load());
        };
        if (canceled()) return;
        int keep = anchor(), relative = keep < 0 ? 0:tiles[keep].y - scroll;
        bool atEnd = maximum() > 0 && scroll == maximum();
        width = std::clamp(w, 1, 32768);
        height = std::clamp(h, 1, 32768);
        rail = std::clamp(bar, 0, width - 1);
        int left = std::clamp(ml, 0, width - rail - 1);
        int pane = std::max(1, width - rail - left - mr);
        gap = spacing;
        vgap = vertical;
        label = caption;
        topMargin = mt;
        bottomMargin = mb;
        int line = label + vgap, n = int(std::min(sizes.size(), size_t(limit)));
        int y = mt;
        const int oldSpan = contentSpan;
        auto oldRecipes = std::move(recipes);
        bool retain = retainGeometry && oldSpan > 0 && oldRecipes.size() == size_t(n) && tiles.size() == size_t(n);
        std::vector<Tile> oldTiles;
        if (retain) oldTiles = tiles;
        if (!densitySpan || densityTarget != target || densityColumns != columns || tiles.size() != size_t(n)) {
            densitySpan = pane;
            densityTarget = target;
            densityColumns = columns;
        }
        // Keep the density of the deliberate layout across a larger window.
        // Small width changes may replay the geometry within a bounded range.
        bool replay = retain && replaySpan > 0 && std::abs(pane - replaySpan) <= std::max(2, replaySpan * 5 / 100);

        recipes.resize(n);
        contentSpan = pane;
        tiles.resize(n);
        lanes.clear();
        cols = 0;
        shortRoll = 0;
        unfilled = 0;
        auto random = [&]() {
            return double(nextNumber(seed) >> 32) / 4294967296.;
        };
        double force = strength * .01, loose = offset * .01;
        const double highOffset = retain ? 0.:std::pow(std::max(0., 4. * loose - 3.), 2.);
        const double strongRoll = force * force;
        const double maxRoll = std::pow(std::max(0., 4. * force - 3.), 2.);
        // The pane determines the outside edges. Only interior joins can move.
        int memory = past.widths.empty() || int(past.widths.front().size()) != n ? 0:
            std::min(int(past.widths.size()), std::max(1, depth));
        if (retain) memory = 0; // Resizing is independent of reroll history.
        int room = pane;
        constexpr int K = 32, M = 44;
        const int laneLimit = target <= 96 && room >= 2000 ? K:24;
        int requested = columns == 1 ? 1:std::clamp(int(std::round(columns * double(pane) / std::max(1, densitySpan))) + (pane > densitySpan * 1.1 ? 1:0), 2, laneLimit);
        if (columns != 1 && !retain) requested = std::min(laneLimit, std::max(requested, int(std::ceil(double(room + gap) / (1.25 * target + gap)))));
        if (columns != 1 && retain && sizeReference.size() == size_t(n) && n) {
            long long total = 0;
            for (auto v:sizeReference) total += v;
            requested = std::min(laneLimit, std::max(requested, int(std::ceil(double(room + gap) / (double(total) / n + gap))) + 1));
        }
        if (retain && columns != 1 && laneLimit > 24) requested = laneLimit;
        if (replay && columns != 1) requested = laneLimit; // Height-only rebuilds can reuse every selected recipe.
        requested = std::min(requested, std::max(1, n));
        struct Range {
            int low, high, previous;
            double slope, aim;
        };
        std::vector<Range> range(n);
        for (int i = 0; i < n; ++i) {
            int cap = room;
            int low = std::min(room, (90 * target + 99) / 100);
            int prev = memory ? int(past.widths.front()[i]):0;
            auto s = sizes[i];
            double slope = s.w > 0 && s.h > 0 ? double(s.h) / s.w:1.;
            // Deliberate integer ceil: preserve the accepted minimum-height floor.
            const int minHeight = (51 * target + 99) / 100;
            low = std::min(room, std::max(low, int(std::ceil(std::min(double(room), (double(minHeight) + 1.) / slope)))));
            double aim = target * (.9 + .55 * random());
            if (prev) {
                double shift = (.035 + .53 * force + .12 * maxRoll) * (.65 + .7 * random());
                bool grow = random() < .5;
                if (prev * (1. + shift) > cap) grow = false;
                if (prev * (1. - shift) < low) grow = true;
                aim = prev * (1. + (grow ? shift:-shift));
            }
            if (retain) aim = sizeReference.size() == size_t(n) ? sizeReference[i]:oldTiles[i].w;
            range[i] = {low, cap, prev, s.w > 0 && s.h > 0 ? double(s.h) / s.w:1., std::clamp(aim, double(low), double(cap))};
        }
        const int capacity = requested > 24 ? M:requested > 16 ? 36:24;
        struct Band {
            Tile t[M];
            int count = 0, k = 0, rise = 0;
            double score = 1e30;
            unsigned joined = 0;
            Recipe recipe;
        };

        // Dynamic programming over shared horizontal boundaries. Evaluate
        // a complete continuation before committing any widths.
        struct Plan {
            int count = 0, k = 0, rise = 0;
            double score = 0;
            unsigned joined = 0;
            Recipe recipe;
        };
        std::vector<Plan> plans(n + 1);
        std::vector<Tile> choice(size_t(n) * capacity);
        std::vector<std::vector<int>> prior(n);
        if (memory > 1) for (int i = 0; i < n; ++i) {
            auto & v = prior[i];
            v.reserve(memory - 1);
            for (int r = 1; r < memory; ++r) v.push_back(past.widths[r][i]);
            std::sort(v.begin(), v.end());
        }
        // A normal resize only needs to solve the selected bands. If any
        // recipe cannot be replayed, restart with the full bounded search.
        bool replayOnly = replay;
        U searchSeed = seed;
        for (int i = n - 1; i >= 0; --i) {
            if (canceled()) return;
            if (replayOnly && !oldRecipes[i].count) continue;
            int remain = n - i, bound = std::min(capacity, remain);
            Band best;
            int kmax = 0, used = -gap;
            while (kmax < std::min(requested, bound) && used + gap + range[i + kmax].low <= room)
                used += gap + range[i + kmax++].low;
            auto evaluate = [&](Band & b, bool open, int unused, int shortest) {
                int count = b.count, k = b.k;
                long long area = 0;
                int topWidth = 0;
                for (int a = 0; a < count; ++a) {
                    auto t = b.t[a];
                    int support = 0;
                    if (t.x < left || t.x + t.w > left + room || t.y < mt || t.w < 1 || t.h < 1) return;
                    if (t.y == mt) topWidth += t.w + gap;
                    area += 1LL * (t.w + gap) * (t.h + line);
                    for (int j = 0; j < count; ++j) {
                        auto u = b.t[j];
                        if (j < a && touches(t, u)) return;
                        if (u.y + u.h + line == t.y)
                            support += std::max(0, std::min(t.x + t.w, u.x + u.w) + gap - std::max(t.x, u.x));
                    }
                    if (t.y != mt && support != t.w + gap) return;
                }
                if (unused || topWidth != room + gap || (!open && area != 1LL * b.rise * topWidth)) return;
                double cost = 0, miss = 0, totalAim = 0, totalPlaced = 0;
                int fixed = 0, subtle = 0;
                for (int a = 0; a < count; ++a) {
                    auto z = range[i + a];
                    int tw = b.t[a].w;
                    totalAim += z.aim;
                    totalPlaced += tw;
                    int d = std::abs(tw - z.previous);
                    if (z.previous) {
                        double change = double(d) / z.previous;
                        double goal = .04 + .43 * force + .12 * maxRoll;
                        miss += std::max(0., goal - change) * (.8 + force);
                        // Weak rolls favor sizes near the previous layout, while strong
                        // rolls explicitly penalize changes too small to notice.
                        cost += 1400000. * (1. - force) * (1. - force) * std::max(0., change - goal);
                        cost += (1100000. * strongRoll + 1900000. * maxRoll) * std::max(0., goal - change);
                    }
                    cost += (retain ? 4500000.:memory ? 3500.:170000.) * std::abs(tw - z.aim) / std::max(1., z.aim);
                    if (originals[i + a] > 0 && tw > originals[i + a])
                        cost += 300. * std::min(5., double(tw) / originals[i + a] - 1.);
                    fixed += z.previous && d == 0;
                    subtle += z.previous && d < z.previous * (.025 + .205 * force + .065 * maxRoll);
                    double nearest = 1.;
                    if (memory > 1) {
                        const auto & list = prior[i + a];
                        auto it = std::lower_bound(list.begin(), list.end(), tw);
                        if (it != list.end()) nearest = double(*it - tw) / tw;
                        if (it != list.begin()) nearest = std::min(nearest, double(tw - it[-1]) / tw);
                        cost += (500. + 30. * depth) * std::max(0., 1. - nearest / .12);
                        for (int r = 1; r < std::min(6, memory); ++r)
                            cost += std::max(0., 1. - std::abs(tw - int(past.widths[r][i + a])) / (.17 * tw)) * (9000. + 120. * depth) / std::sqrt(double(r));
                    }
                    cost += 80. * std::abs(double(tw - target) / std::max(1, target));
                    if (tw > 1.65 * target) cost += 2500000. * double(tw - 1.65 * target) / target;
                    double oversized = std::max(0., double(tw) / target - 1.85);
                    cost += 12000000. * oversized * oversized;
                    if (retain && !replay) cost += 1500000. * std::max(0., double(tw - z.aim) / z.aim);
                    if (i + count < n && a < plans[i + count].count) {
                        int next = choice[size_t(i + count) * capacity + a].w;
                        if (std::abs(tw - next) * 10 < tw) cost += 100.;
                    }
                    
                }

                if (retain && !replay && target <= 96 && pane > densitySpan)
                    cost += 8000000. * std::abs(totalPlaced - totalAim) / target;

                // Look at actual edge neighbors, including the seam with the
                // selected continuation. A chain of three similar rectangles
                // is more conspicuous than one isolated pair.
                int links[M] {}, seam[K] {}, pairs = 0, clusters = 0, sidePairs = 0, aligned = 0;
                double stagger = 0.;
                auto compare = [&](int a, Tile t, int other) {
                    auto u = b.t[a];
                    bool side = (u.x + u.w + gap == t.x || t.x + t.w + gap == u.x) &&
                        u.y < t.y + t.h + label && t.y < u.y + u.h + label;
                    bool vertical = (u.y + u.h + line == t.y || t.y + t.h + line == u.y) &&
                        u.x < t.x + t.w && t.x < u.x + u.w;
                    if (!side && !vertical) return;
                    if (side) {
                        double distance = std::min(1., std::abs(u.y - t.y) / double(std::min(u.h, t.h)));
                        stagger += distance;
                        aligned += distance < .12;
                    }
                    double diff = std::max(double(std::abs(u.w - t.w)) / std::max(u.w, t.w),
                                         double(std::abs(u.h - t.h)) / std::max(u.h, t.h));
                    if (diff >= .18) return;
                    cost += (.18 - diff) * 180.;
                    if (diff > .12) return;
                    ++pairs;
                    sidePairs += side;
                    if (++links[a] > 1) ++clusters;
                    if (other >= 0) {
                        if (++links[other] > 1) ++clusters;
                    } else {
                        int q = -1 - other;
                        if (++seam[q] > 1 || (plans[i + count].joined & (1u << q))) ++clusters;
                    }
                };
                for (int a = 0; a < count; ++a) {
                    for (int q = 0; q < a; ++q) compare(a, b.t[q], q);
                    if (i + count < n && b.t[a].y + b.t[a].h + line == mt + b.rise) {
                        for (int q = 0; q < plans[i + count].k; ++q) {
                            auto t = choice[size_t(i + count) * capacity + q];
                            t.y += b.rise;
                            compare(a, t, -1 - q);
                        }
                    }
                }
                for (int q = 0; q < k; ++q) if (links[q]) b.joined |= 1u << q;
                cost += clusters * 2500000. + sidePairs * 100000. + pairs * 170000.;
                double stack = 1. - double(k) / count;
                // Offset directly controls the geometry of touching edges.
                // Section boundaries are also disfavored as offset increases.
                cost += aligned * (loose * 600000. + highOffset * 2100000.) +
                    stagger * ((1. - 2. * loose) * 850000. - highOffset * 1500000.);

                b.score = plans[i + count].score +
                    fixed * (700000. + 400000. * strongRoll + 600000. * maxRoll) + subtle * (55000. + 320000. * strongRoll + 750000. * maxRoll) + 5000. * miss + cost + count * (28. * std::abs(k - columns) +
                    (loose < .2 ? 72.:24. + 45. * loose * loose) * std::abs(stack - loose * .84) + random() * 4.);
                b.score += loose * 500000. + highOffset * 420000.;
                if (open && k > 1 && b.rise - shortest > 4) b.score -= 1500.;
                if (k == 1 && columns != 1 && n > 1) b.score += 2500000. + std::max(0, offset - 75) * 12.;
                if (b.score < best.score) best = b;
            };
            // Each candidate preserves input order. Additional files go
            // to the shortest projected stack before solving the widths.
            auto test = [&](int k, int count, bool open, const Recipe * reuse = nullptr) {
                if (count > bound || count < k) return;
                int usable = room - gap * (k - 1);
                int lane[M] {}, num[K] {}, lo[K] {}, hi[K] {}, widths[K] {}, xs[K] {};
                double sum[K] {};
                std::fill_n(hi, k, room);
                for (int a = 0; a < count; ++a) {
                    int j = a;
                    if (a >= k) {
                        j = 0;
                        for (int b = 1; b < k; ++b) if (sum[b] < sum[j]) j = b;
                        if (!open && random() < .6) j = int(random() * k);
                    }
                    if (reuse) j = reuse->order[a];
                    lane[a] = j;
                    auto z = range[i + a];
                    sum[j] += z.slope;
                    ++num[j];
                    lo[j] = std::max(lo[j], z.low);
                    hi[j] = std::min(hi[j], z.high);
                    if (lo[j] > hi[j]) return;
                }
                int lower = 0, upper = 0;
                double denom = 0, rhs = usable;
                for (int j = 0; j < k; ++j) {
                    lower += lo[j];
                    upper += hi[j];
                    denom += 1. / sum[j];
                    rhs += line * num[j] / sum[j];
                }
                if (lower > usable) return;
                int available = std::min(usable, upper);
                double baseline = rhs / denom;
                if (!open && k > 1 && baseline > 30000.) return;
                if (!open && upper < usable && k > 1) return;
                int spare = available;
                double cumulative = 0, openCumulative = 0;
                const int oldUsable = std::max(1, oldSpan - gap * (k - 1));
                for (int j = 0; j < k; ++j) {
                    lower -= lo[j];
                    upper -= hi[j];
                    int low = std::max(lo[j], spare - upper), high = std::min(hi[j], spare - lower);
                    cumulative += (baseline - line * num[j]) / sum[j];
                    int x = open ? low + int(random() * (high - low + 1)):int(std::round(cumulative)) - (available - spare);
                    if (open && reuse) {
                        openCumulative += double(oldTiles[i + j].w) * available / oldUsable;
                        x = int(std::round(openCumulative)) - (available - spare);
                    }
                    if (!open && k > 1 && (x < low || x > high)) return;
                    widths[j] = std::clamp(x, low, high);
                    xs[j] = left + available - spare + j * gap;
                    spare -= widths[j];
                }
                int bottoms[K] {};

                Band b;
                b.count = count;
                b.k = k;
                b.recipe.count = count;
                b.recipe.k = k;
                b.recipe.open = open;
                int shortest = 1000000;
                for (int a = 0; a < count; ++a) {
                    auto z = range[i + a];
                    int j = lane[a], tw = widths[j];
                    if (open && a >= k && !reuse) {
                        j = int(std::min_element(bottoms, bottoms + k) - bottoms);
                        tw = widths[j];
                        if (tw < z.low || tw > z.high) return;
                    }
                    int th = std::max(1, int(std::round(std::min(30000., tw * z.slope))));
                    if (!open && k > 1 && --num[j] == 0) {
                        int exact = int(std::round(baseline)) - bottoms[j] - line;
                        if (exact < 1 || std::abs(th - exact) > 1 + z.slope) return;
                        th = exact;
                    }
                    if (k > 1 && th < (51 * target + 99) / 100) return;
                    if (tw < z.low || tw > z.high) return;
                    b.recipe.order[a] = static_cast<unsigned char>(j);
                    b.t[a] = {xs[j], y + bottoms[j], tw, th, j};
                    bottoms[j] += th + line;
                }
                for (int j = 0; j < k; ++j) {
                    b.rise = std::max(b.rise, bottoms[j]);
                    shortest = std::min(shortest, bottoms[j]);
                }
                evaluate(b, open, usable - available, shortest);
            };
            // Model each horizontal junction as a height. The summed widths
            // entering and leaving it must match, including shared gutters.
            // A pair can move its divider without resetting the other lanes.
            auto interlock = [&](int k, int steps, const unsigned short * route, bool reuse = false) {
                constexpr int D = 15;
                int top[M] {}, bottom[M] {}, live[K] {}, nodes = 0, cnt = k, len = k;
                for (int j = 0; j < k; ++j) live[j] = j;
                bool mirror = !reuse && random() < .5;
                Recipe recipe;
                recipe.k = k;
                recipe.junction = true;
                for (int r = 0; r < steps && cnt + 2 <= bound; ++r) {
                    if (route && !route[r]) break;
                    int mode = route ? route[r] % 10:(!r ? 3 + int(random() * 2):3 + int(random() * 4));
                    int in = mode <= 4 ? 1:2, out = (mode == 3 || mode == 5) ? 1:2;
                    if (len < in || len + out - in > std::min(requested > 16 ? laneLimit:16, requested + 2) || len + out - in < 2) return;
                    int j = route ? route[r] / 10:int(random() * (len - in + 1));
                    if (j + in > len) return;
                    if (mirror) j = len - in - j;
                    recipe.order[nodes] = static_cast<unsigned short>(j * 10 + mode);
                    ++nodes;
                    for (int a = 0; a < in; ++a) bottom[live[j + a]] = nodes;
                    if (in > out) for (int a = j + in; a < len; ++a) live[a - 1] = live[a];
                    if (in < out) for (int a = len - 1; a >= j + in; --a) live[a + 1] = live[a];
                    for (int a = 0; a < out; ++a) {
                        top[cnt] = nodes;
                        live[j + a] = cnt++;
                    }
                    len += out - in;
                }
                if (nodes < 2 || cnt > remain - 2) return;
                double mat[D][D + 1] {}, level[D + 1] {};
                int sink = nodes + 1;
                mat[0][D] = -(room + gap);
                for (int a = 0; a < cnt; ++a) {
                    int u = top[a], v = bottom[a] ? bottom[a]:sink;
                    double factor = 1. / range[i + a].slope, extra = gap - line * factor;
                    mat[u][u] += factor;
                    mat[u][D] += extra;
                    if (v != sink) {
                        mat[u][v] -= factor;
                        mat[v][u] -= factor;
                        mat[v][v] += factor;
                        mat[v][D] -= extra;
                    }
                }
                for (int u = 0; u < sink; ++u) {
                    if (mat[u][u] < 1.e-10) return;
                    for (int v = u + 1; v < sink; ++v) if (mat[v][u]) {
                        double f = mat[v][u] / mat[u][u];
                        for (int j = u + 1; j <= sink - 1; ++j) mat[v][j] -= f * mat[u][j];
                        mat[v][D] -= f * mat[u][D];
                    }
                }
                for (int u = nodes; u >= 0; --u) {
                    double x = mat[u][D];
                    for (int v = u + 1; v < sink; ++v) x -= mat[u][v] * level[v];
                    level[u] = x / mat[u][u];
                }
                if (!(level[0] < 0 && level[0] > -150000)) return;
                double cursor[D] {};
                bool placed[D] {};
                Band band;
                band.k = k;
                band.count = cnt;
                recipe.count = cnt;
                band.recipe = recipe;
                band.rise = int(std::round(-level[0]));
                for (int a = 0; a < cnt; ++a) {
                    int u = top[a], v = bottom[a] ? bottom[a]:sink;
                    auto z = range[i + a];
                    double h = level[v] - level[u] - line;
                    if (!(h > 0 && h < 30000.)) return;
                    double begin = cursor[u];
                    if (bottom[a] && (!placed[v] || begin < cursor[v])) {
                        cursor[v] = begin;
                        placed[v] = true;
                    }
                    cursor[u] += h / z.slope + gap;
                    int x = int(std::round(begin)), tw = int(std::round(cursor[u])) - x - gap;
                    if (tw < z.low || tw > z.high || x < 0 || x + tw > room) return;
                    int ty = int(std::round(level[u] - level[0])), end = int(std::round(level[v] - level[0]));
                    if (end - ty <= line || (tw < room && end - ty - line < (51 * target + 99) / 100)) return;
                    band.t[a] = {left + x, mt + ty, tw, end - ty - line, 0};
                }
                for (int a = 0; a < cnt; ++a) for (int b = 0; b < a; ++b)
                    if (touches(band.t[a], band.t[b])) return;
                evaluate(band, false, 0, band.rise);
            };
            // Junction sequences that also work for identical aspect ratios.
            // First value is the initial lane count. Tens select the boundary,
            // units 3/4/5/6 continue, split, merge or move it. Dimensions are solved anew.
            static constexpr unsigned short cuts[][15] = {
                {2, 13, 6, 6, 13, 0},
                {3, 23, 5, 6, 13, 0},
                {2, 13, 6, 13, 4, 5, 13, 0},
                {2, 13, 13, 4, 3, 15, 0},
                {2, 3, 6, 6, 3, 6, 6, 3, 0},
                {3, 23, 5, 6, 3, 6, 6, 3, 0},
                {2, 13, 6, 13, 4, 15, 3, 3, 0},
                {2, 13, 6, 6, 3, 3, 14, 5, 13, 0},
                {2, 3, 6, 13, 4, 3, 15, 3, 6, 6, 13, 0},
                {2, 3, 6, 4, 5, 13, 13, 6, 3, 0},
                {3, 23, 5, 6, 3, 6, 4, 23, 0},
                {3, 3, 15, 6, 3, 6, 4, 5, 13, 13, 0},
                {2, 14, 23, 3, 5, 13, 6, 4, 23, 0},
                {2, 4, 23, 3, 23, 23, 15, 6, 3, 0},
                {2, 13, 6, 6, 3, 6, 14, 3, 15, 3, 0},

                {3, 3, 15, 0}, {2, 3, 6, 13, 0}, {2, 3, 6, 4, 23, 0}, {2, 3, 6, 6, 3, 0},
                {3, 23, 5, 6, 14, 3, 0}, {2, 14, 3, 16, 3, 0}, {2, 4, 23, 16, 3, 0},
                {2, 4, 23, 5, 13, 0}, {2, 13, 13, 3, 13, 4, 16, 3, 0}, {3, 13, 3, 6, 23, 0},
                {2, 4, 16, 6, 15, 0},
                {2, 4, 24, 14, 25, 5, 0},
                {3, 4, 24, 15, 25, 0},
                {3, 14, 25, 6, 16, 5, 0},
                {2, 4, 16, 6, 24, 15, 0},
                {2, 4, 16, 6, 16, 6, 15, 0},
                {3, 14, 5, 15, 4, 16, 6, 24, 15, 0},
                {3, 14, 25, 5, 4, 14, 34, 25, 5, 0},
                {2, 14, 6, 14, 25, 6, 14, 5, 24, 15, 0},
                {3, 14, 4, 35, 15, 6, 24, 15, 0},
                {3, 24, 14, 5, 16, 25, 6, 15, 0},
                {2, 14, 4, 15, 4, 34, 16, 25, 5, 0},
                {2, 14, 14, 6, 25, 14, 4, 15, 25, 0},
                {3, 14, 5, 16, 6, 4, 25, 24, 15, 0},
                {2, 4, 24, 16, 5, 16, 24, 5, 4, 15, 0},
                {2, 14, 6, 16, 24, 6, 14, 25, 5, 0},
                {3, 14, 25, 6, 14, 5, 24, 15, 0},
                {3, 14, 26, 5, 6, 24, 16, 25, 6, 15, 0},
                {3, 14, 6, 25, 14, 5, 16, 6, 15, 0},
                {2, 4, 16, 4, 16, 26, 5, 6, 15, 0},
                {4, 24, 35, 15, 24, 4, 16, 25, 25, 5, 0},
                {3, 4, 13, 34, 33, 0},
                {4, 3, 33, 24, 35, 6, 15, 0},
                {3, 24, 3, 6, 15, 0},
                {3, 13, 6, 16, 23, 0},
                {3, 14, 33, 26, 13, 6, 15, 0},
                {3, 14, 33, 26, 6, 15, 0},
                {4, 33, 14, 36, 6, 3, 25, 0},
                {3, 14, 13, 25, 4, 15, 0},
                {4, 23, 25, 4, 24, 15, 3, 25, 0},
                {3, 14, 26, 6, 33, 13, 15, 0},
                {4, 23, 34, 16, 5, 13, 15, 0},
                {3, 24, 13, 6, 4, 26, 16, 5, 26, 15, 0},
                {4, 4, 43, 34, 13, 45, 5, 15, 0},
                {3, 14, 34, 23, 25, 4, 15, 3, 0},
                {3, 14, 26, 6, 13, 33, 15, 0},
                {3, 13, 16, 4, 15, 6, 16, 23, 0}
            };
            if (replay && oldRecipes[i].count > 0) {
                const auto & r = oldRecipes[i];
                if (r.k <= kmax && r.count <= remain) {
                    if (r.junction) interlock(r.k, 13, r.order, true);
                    else test(r.k, r.count, r.open, &r);
                }
                if (best.count == r.count) {
                    plans[i] = {best.count, best.k, best.rise, best.score, best.joined, best.recipe};
                    std::copy_n(best.t, best.count, choice.data() + size_t(i) * capacity);
                    continue;
                }
            }
            if (replayOnly) {
                replayOnly = false;
                replay = false;
                seed = searchSeed;
                i = n;
                continue;
            }
            if (kmax >= 2 && remain >= 7 && (n <= 6000 || i % 2 == 0)) {
                for (auto & path:cuts) if (path[0] <= kmax) interlock(path[0], 13, path + 1);
            }
            for (int k = 1; k <= kmax; ++k) {
                if (k < remain || k == 1) test(k, k, false);
                if (k < 2) continue;
                int trials = n > 6000 ? 8:36;
                if (k >= 2 && k <= 8 && remain >= k + 5) {
                    int attempts = n > 6000 ? 6:24;
                    for (int q = 0; q < attempts; ++q) interlock(k, 3 + int(random() * 6), nullptr);
                }
                for (int r = 0; r < trials; ++r) {
                    if (remain <= capacity && remain <= k + int(5 + 10 * loose)) test(k, remain, true);
                    if (bound > k + 1 && remain > k + 2) {
                        int maxCount = std::min({bound, remain - 2, k + 12});
                        if (maxCount > k) test(k, k + 1 + int(random() * (maxCount - k)), false);
                    }
                }
            }
            plans[i] = {best.count, best.k, best.rise, best.score, best.joined, best.recipe};
            std::copy_n(best.t, best.count, choice.data() + size_t(i) * capacity);
        }
        for (int i = 0; i < n;) {
            if (canceled()) return;
            auto best = plans[i];
            recipes[i] = best.recipe;
            auto block = choice.data() + size_t(i) * capacity;
            // Rebuild the visibility index independently of the cuts. A
            // split adds a lane, a merge makes one available for reuse.
            int order[M] {}, ends[M] {}, used = 0;
            for (int q = 0; q < best.count; ++q) order[q] = q;
            std::sort(order, order + best.count, [&](int a, int b) {
                return block[a].y == block[b].y ? block[a].x < block[b].x:block[a].y < block[b].y;
            });
            for (int q = 0; q < best.count; ++q) {
                auto & t = block[order[q]];
                int c = 0;
                while (c < used && ends[c] > t.y) ++c;
                if (c == used) ++used;
                t.col = c;
                ends[c] = t.y + t.h + line;
                if (c >= cols) {
                    cols = c + 1;
                    lanes.resize(cols);
                }
                lanes[c].push_back(i + order[q]);
            }
            if (block[0].x != left || block[best.k - 1].x + block[best.k - 1].w != left + room) ++unfilled;
            for (int a = 0; a < best.count; ++a) {
                auto t = block[a];
                t.y += y - mt;
                tiles[i + a] = t;
                int old = range[i + a].previous;
                if (old && 4 * std::abs(t.w - old) < old) ++shortRoll;
            }
            i += best.count;
            y += best.rise;
        }
        if (!replay) replaySpan = pane;
        if (!retain || sizeReference.size() != size_t(n)) {
            sizeReference.resize(n);
            for (int i = 0; i < n; ++i) sizeReference[i] = static_cast<unsigned short>(tiles[i].w);
        }
        extent = n ? y - vgap + bottomMargin:0;
        seek(atEnd ? maximum():scroll == 0 ? 0:keep >= 0 && keep < n ? tiles[keep].y - relative:scroll);
    }
    bool touches(const Tile & a, const Tile & b) const {
        int line = label + vgap;
        return a.x < b.x + b.w + gap && b.x < a.x + a.w + gap &&
               a.y < b.y + b.h + line && b.y < a.y + a.h + line;
    }
    int arrow() const {
        return std::min(rail, height / 4);
    }
    int trackLength() const {
        return height - 2 * arrow();
    }
    int thumb() const {
        return std::min(trackLength(), std::max(2 * rail - 4, int(1LL * trackLength() * height / std::max(height, extent))));
    }
    int thumbY() const {
        return arrow() + int(1LL * scroll * (trackLength() - thumb()) / std::max(1, maximum()));
    }
    void drag(int y) {
        seek(1LL * maximum() * (y - arrow()) / std::max(1, trackLength() - thumb()));
    }
    int step(int id, int dx, int dy) const {
        if (tiles.empty()) return -1;
        if (id < 0 || id >= int(tiles.size())) return std::max(0, anchor());
        auto t = tiles[id];
        int result = id;
        long long best = 1LL << 60;
        for (int c = 0; c < cols; ++c) {
            const auto & lane = lanes[c];
            int start = first(c, t.y);
            int begin = dy < 0 ? std::max(0, start - 1):start;
            for (int j = begin; j < int(lane.size()); ++j) {
                int index = lane[j];
                auto u = tiles[index];
                if (u.y >= t.y + t.h + label + (dy > 0 ? vgap + 1:0)) break;
                if ((dy > 0 && u.y != t.y + t.h + label + vgap) ||
                   (dy < 0 && u.y + u.h + label + vgap != t.y) ||
                   (dx > 0 && u.x != t.x + t.w + gap) ||
                   (dx < 0 && u.x + u.w + gap != t.x)) continue;
                int a = dy ? t.x:t.y, b = dy ? u.x:u.y;
                int len = dy ? t.w:t.h + label, size = dy ? u.w:u.h + label;
                if (a + len <= b || b + size <= a) continue;
                long long distance = std::abs(2LL * (a - b) + len - size);
                if (distance < best) {
                    best = distance;
                    result = index;
                }
            }
        }
        return result;
    }
    void reveal(int i) {
        auto t = tiles[i];
        if (t.y < scroll + topMargin || t.h + label >= height) seek(t.y - topMargin);
        else if (t.y + t.h + label > scroll + height) seek(t.y + t.h + label - height + bottomMargin);
    }
};
HANDLE stopEvent = nullptr, monitor = nullptr, loader = nullptr, moveWorker = nullptr;
HANDLE monitorWake = nullptr, loaderWake = nullptr, trackerWake = nullptr;
std::atomic<U> navigationRevision{1};
void signalMonitor() { if (monitorWake) SetEvent(monitorWake); }
void signalLoader() { if (loaderWake) SetEvent(loaderWake); }
void signalTracker() { if (trackerWake) SetEvent(trackerWake); }
void signalNavigation() { ++navigationRevision; signalMonitor(); }
void waitMonitor(DWORD timeout) {
    HANDLE handles[] = {stopEvent, monitorWake};
    MsgWaitForMultipleObjectsEx(2, handles, timeout, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
}
constexpr auto shellApartment = COINIT_APARTMENTTHREADED;
void pumpShell() {
    MSG message{};
    for (int i = 0; i < 32 && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); ++i) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
}
bool stopped() {
    return WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT;
}
U clockMs() {
    return GetTickCount64();
}
template<class T> struct Ref {
    T * p = nullptr;
    Ref() = default;
    Ref(const Ref&) = delete;
    Ref & operator = (const Ref&) = delete;
    ~Ref() {
        if (p) p->Release();
    }
    T * operator->() const {
        return p;
    }
    void take(Ref & other) {
        std::swap(p, other.p);
    }
};
bool cls(HWND w, const wchar_t * expected) {
    wchar_t s[128] {};
    return GetClassNameW(w, s, 128) > 0 && !_wcsicmp(s, expected);
}
bool valid(HWND w) {
    DWORD pid = 0;
    return w && GetWindowThreadProcessId(w, &pid)
        && pid == GetCurrentProcessId() && cls(w, L"CabinetWClass");
}
struct Panes {
    HWND pane = nullptr, child = nullptr;
    int count = 0, nested = 0;
};
BOOL CALLBACK findPane(HWND h, LPARAM data) {
    auto & p = *reinterpret_cast<Panes*>(data);
    RECT r{};
    if (!IsWindowVisible(h) || !GetWindowRect(h, &r) || IsRectEmpty(&r)) return TRUE;
    if (cls(h, L"SHELLDLL_DefView")) {
        p.pane = h;
        ++p.count;
    }
    if (cls(h, L"DirectUIHWND")) {
        if (cls(GetParent(h), L"SHELLDLL_DefView")) {
            p.child = h;
            ++p.nested;
        }
    }
    return TRUE;
}
struct Value {
    VARIANT value{};
    ~Value() {
        VariantClear(&value);
    }
    IDispatch * object() const {
        return value.vt == VT_DISPATCH ? value.pdispVal:nullptr;
    }
    HRESULT get(IDispatch * d, const wchar_t * key) {
        if (!d) return E_POINTER;
        LPOLESTR name = const_cast<LPOLESTR>(key);
        DISPID id{};
        HRESULT hr = d->GetIDsOfNames(IID_NULL, &name, 1, LOCALE_USER_DEFAULT, &id);
        if (FAILED(hr)) return hr;
        DISPPARAMS args{};
        return d->Invoke(id, IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_PROPERTYGET, &args, &value, nullptr, nullptr);
    }
};
// A native sibling can be raised above our surface without changing its
// geometry or WS_VISIBLE. Test the branch containing the native pane, not
// unrelated siblings (e.g. toolbars or popups).
template<class Parent, class Previous>
bool nativeBranchAbove(HWND owner, HWND surface, HWND content, Parent parent, Previous previous) {
    if (!owner || !surface || !content || parent(surface) != owner) return false;
    HWND branch = content;
    for (int n = 0; n < 64 && branch && branch != owner; ++n) {
        HWND p = parent(branch);
        if (p == owner) {
            for (HWND h = previous(surface); h && h != surface; h = previous(h))
                if (h == branch) return true;
            return false;
        }
        if (p == branch) return false;
        branch = p;
    }
    return false;
}
struct Folder {
    HWND frame{}, content{}, tab{};
    UINT dpi{}, mode{};
    int iconSize = -1;
    bool nameOrderOnly = false;
    std::wstring sortKey;
    std::wstring path;
};
HWND tabAncestor(HWND h, HWND frame) {
    for (; h && h != frame; h = GetAncestor(h, GA_PARENT))
        if (cls(h, L"ShellTabWindowClass") && GetAncestor(h, GA_ROOT) == frame) return h;
    return nullptr;
}
struct Tabs {
    HWND visible{};
    int count = 0, total = 0;
};
BOOL CALLBACK findTab(HWND h, LPARAM data) {
    auto & t = *reinterpret_cast<Tabs*>(data);
    if (cls(h, L"ShellTabWindowClass")) {
        ++t.total;
        if (IsWindowVisible(h)) {
            t.visible = h;
            ++t.count;
        }
    }
    return TRUE;
}
constexpr wchar_t galleryPaneProperty[] = L"MG9.Gallery.NativePane.0179";
bool galleryOverPane(HWND hit, HWND pane, HWND frame) {
    for (auto h = hit; h && h != frame; h = GetAncestor(h, GA_PARENT))
        if (reinterpret_cast<HWND>(GetPropW(h, galleryPaneProperty)) == pane) return true;
    return false;
}
struct HitTabs {
    HWND frame{}, hit{};
    bool conflict = false;
};
BOOL CALLBACK hitPane(HWND h, LPARAM data) {
    auto & hit = *reinterpret_cast<HitTabs*>(data);
    if (!cls(h, L"SHELLDLL_DefView") || !IsWindowVisible(h)) return TRUE;
    HWND tab = tabAncestor(h, hit.frame);
    RECT rect{}, frameRect{}, visible{};
    if (!tab || !GetWindowRect(h, &rect) || !GetWindowRect(hit.frame, &frameRect) ||
       !IntersectRect(&visible, &rect, &frameRect) || IsRectEmpty(&visible)) return TRUE;
    for (int k:{2, 1, 3}) {
        POINT pt{visible.left + (visible.right - visible.left) * k / 4, visible.top + (visible.bottom - visible.top) / 2};
        HWND top = WindowFromPoint(pt);
        if (top != h && !IsChild(h, top) && !galleryOverPane(top, h, hit.frame)) continue;
        if (hit.hit && hit.hit != tab) hit.conflict = true;
        hit.hit = tab;
        break;
    }
    return TRUE;
}
HWND activeTab(HWND frame) {
    Tabs t{};
    EnumChildWindows(frame, findTab, reinterpret_cast<LPARAM>(&t));
    if (t.count == 1) return t.visible;
    if (t.total == 0) return frame;
    Panes p{};
    EnumChildWindows(frame, findPane, reinterpret_cast<LPARAM>(&p));
    if (p.count == 1) if (auto tab = tabAncestor(p.pane, frame)) return tab;
    HitTabs hit{frame};
    EnumChildWindows(frame, hitPane, reinterpret_cast<LPARAM>(&hit));
    if (hit.hit && !hit.conflict) return hit.hit;
    GUITHREADINFO info{};
    info.cbSize = sizeof(info);
    if (GetGUIThreadInfo(GetWindowThreadProcessId(frame, nullptr), &info))
        if (auto tab = tabAncestor(info.hwndFocus, frame); tab && IsWindowVisible(tab)) return tab;
    return nullptr;
}
Panes panesFor(HWND frame, HWND tab) {
    Panes panes{};
    if (tab && tab != frame) {
        EnumChildWindows(tab, findPane, reinterpret_cast<LPARAM>(&panes));
        if (panes.count == 1 && panes.nested == 1) return panes;
        if (panes.count || panes.nested) return panes;
    }
    EnumChildWindows(frame, findPane, reinterpret_cast<LPARAM>(&panes));
    if (tab && tab != frame && panes.count == 1) {
        HWND owner = tabAncestor(panes.pane, frame);
        if (owner && owner != tab) return {};
    }
    return panes;
}
int candidateRank(HWND active, HWND browser, HWND view, HWND reported, bool paneMatch, int total) {
    if (view && view != active) return 0;
    if (browser && browser != active && !(paneMatch && view == active)) return 0;
    if (reported && reported != active && !(paneMatch && view == active)) return 0;
    bool tabMatch = browser == active || reported == active || view == active;
    return tabMatch ? (paneMatch ? 4:3):paneMatch ? 2:total <= 1 ? 1:0;
}
bool filesystem(const wchar_t * s) {
    return s && ((*s >= L'A' && *s <= L'Z') || (*s >= L'a' && *s <= L'z')) &&
        s[1] == L':' && s[2] == L'\\' && s[3];
}
std::wstring normalize(std::wstring s) {
    std::replace(s.begin(), s.end(), L'/', L'\\');
    while (s.size() > 3 && s.back() == L'\\') s.pop_back();
    return s;
}
// Use only an absolute path from a visible address toolbar. Confirm against a
// document in this frame, never a caption or a same-named sibling directory.
std::wstring addressPath(const std::wstring & label) {
    for (size_t i = 0; i + 3 < label.size(); ++i)
        if ((!i || label[i - 1] == L' ') && filesystem(label.c_str() + i))
            return normalize(label.substr(i));
    return {};
}
struct Address {
    std::wstring path;
    bool conflict = false;
};
BOOL CALLBACK readAddress(HWND h, LPARAM data) {
    if (!IsWindowVisible(h) || !cls(h, L"ToolbarWindow32")) return TRUE;
    wchar_t text[2048] {};
    DWORD_PTR n = 0;
    if (!SendMessageTimeoutW(h, WM_GETTEXT, 2048, reinterpret_cast<LPARAM>(text),
        SMTO_ABORTIFHUNG | SMTO_BLOCK, 60, &n) || !n || n >= 2047) return TRUE;
    auto & a = *reinterpret_cast<Address*>(data);
    auto path = addressPath(text);
    if (!path.empty()) {
        if (!a.path.empty() && _wcsicmp(a.path.c_str(), path.c_str())) a.conflict = true;
        a.path = path;
    }
    return TRUE;
}
const wchar_t * folderOf(HWND frame, Folder & f, Ref<IDispatch>* document = nullptr, Ref<IShellView>* resolvedView = nullptr) {
    f = Folder{};
    if (!valid(frame)) return L"focus";
    f.frame = frame;
    f.dpi = GetDpiForWindow(frame);
    Ref<IShellWindows> list;
    long count = 0;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&list.p))) ||
       !list.p || FAILED(list->get_Count(&count)) || count > 512) return L"Shell inventory unavailable or over limit";
    f.tab = activeTab(frame);
    if (document) Wh_Log(L"TAB frame=%p active=%p shellEntries=%ld", frame, f.tab, count);
    if (!f.tab) return L"no unique visible native tab";
    Panes visible = panesFor(frame, f.tab);
    if (document) Wh_Log(L"TAB panes=%d children=%d pane=%p", visible.count, visible.nested, visible.pane);
    if (visible.count != 1 || visible.nested != 1) return L"need one visible folder pane in active tab";
    f.content = visible.child;
    Tabs inventory{};
    EnumChildWindows(frame, findTab, reinterpret_cast<LPARAM>(&inventory));
    std::wstring address;
    if (inventory.total > 1) {
        Address a;
        EnumChildWindows(frame, readAddress, reinterpret_cast<LPARAM>(&a));
        if (!a.conflict) address = a.path;
    }
    Ref<IDispatch> winning;
    Ref<IShellView> winningView;
    std::wstring bestPath;
    int bestRank = 0, conflicts = 0, candidates = 0, tabMatches = 0, viewMatches = 0;
    for (long i = 0; i < count && !stopped(); ++i) {
        VARIANT idx{};
        idx.vt = VT_I4;
        idx.lVal = i;
        Ref<IDispatch> disp;
        Ref<IWebBrowser2> web;
        SHANDLE_PTR handle = 0;
        if (FAILED(list->Item(idx, &disp.p)) || !disp.p ||
           FAILED(disp->QueryInterface(IID_PPV_ARGS(&web.p))) || !web.p) continue;
        if (FAILED(web->get_HWND(&handle))) handle = 0;
        HWND h = reinterpret_cast<HWND>(handle);
        if (h && h != frame && GetAncestor(h, GA_ROOT) != frame) {
            if (inventory.total < 2) continue;
            h = nullptr; // accept only independently verified browser/view ownership
        }
        ++candidates;
        Ref<IServiceProvider> provider;
        Ref<IShellBrowser> browser;
        Ref<IShellView> view;
        HWND bh = nullptr, vh = nullptr;
        if (SUCCEEDED(disp->QueryInterface(IID_PPV_ARGS(&provider.p))) && provider.p) {
            int bestService = -1;
            auto inspect = [&](REFGUID service) {
                Ref<IShellBrowser> candidate;
                Ref<IShellView> candidateView;
                HWND b = nullptr, v = nullptr;
                if (FAILED(provider->QueryService(service, IID_PPV_ARGS(&candidate.p))) || !candidate.p) return;
                candidate->GetWindow(&b);
                if (SUCCEEDED(candidate->QueryActiveShellView(&candidateView.p)) && candidateView.p)
                    candidateView->GetWindow(&v);
                HWND bt = tabAncestor(b, frame), vt = tabAncestor(v, frame), ht = tabAncestor(h, frame);
                int rank = candidateRank(f.tab, bt, vt, ht, v == visible.pane, inventory.total);
                // Keep a mismatching native-tab identity if no better service exists;
                // do not silently replace it with an unverified frame-level browser.
                if (rank > bestService) {
                    bestService = rank;
                    bh = b;
                    vh = v;
                    browser.take(candidate);
                    view.take(candidateView);
                }
            };
            inspect(SID_STopLevelBrowser);
            if (bestService < 4) inspect(SID_SShellBrowser);
        }
        if (vh != visible.pane) {
            Ref<IDispatch> docView;
            Ref<IShellView> direct;
            if (SUCCEEDED(web->get_Document(&docView.p)) && docView.p) {
                docView->QueryInterface(IID_PPV_ARGS(&direct.p));
                if (!direct.p) {
                    Ref<IServiceProvider> services;
                    if (SUCCEEDED(docView->QueryInterface(IID_PPV_ARGS(&services.p))) && services.p)
                        services->QueryService(IID_IFolderView, IID_PPV_ARGS(&direct.p));
                }
                HWND window = nullptr;
                if (direct.p && SUCCEEDED(direct->GetWindow(&window)) && window == visible.pane) {
                    vh = window;
                    view.take(direct);
                }
            }
        }
        HWND bt = tabAncestor(bh, frame), vt = tabAncestor(vh, frame), ht = tabAncestor(h, frame);
        bool tabMatch = bt == f.tab || ht == f.tab;
        bool viewMatch = vh == visible.pane;
        if (tabMatch) ++tabMatches;
        if (viewMatch) ++viewMatches;
        // A matching tab HWND outranks a shared top-level view. Never accept a hidden sibling.
        int rank = candidateRank(f.tab, bt, vt, ht, viewMatch, inventory.total);
        if (document) Wh_Log(L"TAB row=%ld web=%p browser=%p view=%p rank=%d addressKnown=%d", i, h, bh, vh, rank, !address.empty());
        if (!h && rank <= 1) continue;
        if (!rank && (address.empty() || bt || vt || ht || h != frame)) continue;
        Ref<IDispatch> doc;
        Value dir, self, path;
        std::wstring location, documentPath;
        UINT mode = 0;
        int iconSize = -1;
        bool locationKnown = false;
        [[maybe_unused]] bool nameOrderOnly = false;
        std::wstring sortKey;
        if (SUCCEEDED(web->get_Document(&doc.p)) && doc.p &&
           SUCCEEDED(dir.get(doc.p, L"Folder")) && SUCCEEDED(self.get(dir.object(), L"Self")) &&
           SUCCEEDED(path.get(self.object(), L"Path")) && path.value.vt == VT_BSTR &&
           filesystem(path.value.bstrVal)) documentPath = normalize(path.value.bstrVal);
        bool addressMatch = !address.empty() && !_wcsicmp(documentPath.c_str(), address.c_str());
        if (!rank && !addressMatch) continue;
        if (addressMatch && rank < 3) rank = 3;
        bool verified = viewMatch || vt == f.tab || (bt == f.tab && !vh);
        if (view.p && verified) {
            Ref<IFolderView> folder;
            Ref<IPersistFolder2> pf;
            if (SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&folder.p))) && folder.p) {
                folder->GetCurrentViewMode(&mode);
                Ref<IFolderView2> fv2;
                if (SUCCEEDED(folder->QueryInterface(IID_PPV_ARGS(&fv2.p))) && fv2.p) {
                    int columns = 0;
                    SORTCOLUMN sort[16] {};
                    auto keyText = [](const PROPERTYKEY & k) {
                        wchar_t id[48] {};
                        StringFromGUID2(k.fmtid, id, 48);
                        return std::wstring(id) + L"/" + std::to_wstring(k.pid);
                    };
                    bool sorted = SUCCEEDED(fv2->GetSortColumnCount(&columns)) && columns > 0 && columns <= 16 &&
                                  SUCCEEDED(fv2->GetSortColumns(sort, columns));
                    if (sorted) {
                        for (int j = 0; j < columns; ++j)
                            sortKey += keyText(sort[j].propkey) + L"/" + std::to_wstring(int(sort[j].direction)) + L";";
                    }
                    PROPERTYKEY group{};
                    BOOL ascending = FALSE;
                    HRESULT grouping = fv2->GetGroupBy(&group, &ascending);
                    if (grouping == S_OK) sortKey += keyText(group) + std::to_wstring(ascending);
                    nameOrderOnly = sorted && columns == 1 && grouping == S_FALSE &&
                        (IsEqualPropertyKey(sort[0].propkey, PKEY_ItemNameDisplay) ||
                         IsEqualPropertyKey(sort[0].propkey, PKEY_FileName));
                    int rows = 0;
                    if (SUCCEEDED(fv2->ItemCount(SVGIO_ALLVIEW, &rows)) && rows > 0) {
                        for (int index:{0, rows / 2, rows - 1}) {
                            Ref<IShellItem> item;
                            PWSTR pathText = nullptr;
                            if (SUCCEEDED(fv2->GetItem(index, IID_PPV_ARGS(&item.p))) && item.p &&
                               SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &pathText)) && pathText)
                                sortKey += std::wstring(L"|") + pathText;
                            CoTaskMemFree(pathText);
                        }
                    }
                    FOLDERVIEWMODE m = FVM_AUTO;
                    if (SUCCEEDED(fv2->GetViewModeAndIconSize(&m, &iconSize))) mode = UINT(m);
                }
                PIDLIST_ABSOLUTE pidl = nullptr;
                if (SUCCEEDED(folder->GetFolder(IID_PPV_ARGS(&pf.p))) && pf.p &&
                   SUCCEEDED(pf->GetCurFolder(&pidl)) && pidl) {
                    locationKnown = true;
                    PWSTR name = nullptr;
                    if (SUCCEEDED(SHGetNameFromIDList(pidl, SIGDN_FILESYSPATH, &name)) && filesystem(name))
                        location = normalize(name);
                    CoTaskMemFree(name);
                    CoTaskMemFree(pidl);
                }
            }
        }
        if ((bt && bt != f.tab) || (ht && ht != f.tab)) {
            if (!viewMatch || !locationKnown || vt != f.tab) continue;
            documentPath.clear();
        }
        if (!locationKnown) location = documentPath;
        if (!rank) continue;
        if (doc.p && !location.empty() && !_wcsicmp(location.c_str(), documentPath.c_str())) {
            Value sort;
            if (SUCCEEDED(sort.get(doc.p, L"SortColumns")) && sort.value.vt == VT_BSTR && sort.value.bstrVal)
                sortKey = std::wstring(sort.value.bstrVal) + L"|" + sortKey;
        }
        // A PIDL read directly from the actual displayed DefView outranks
        // automation documents that share a frame or report inconsistent paths.
        if (viewMatch && locationKnown) rank = 6;
        else if (vt == f.tab && locationKnown) rank = 5;
        if (rank < bestRank) continue;
        if (rank > bestRank) {
            bestRank = rank;
            conflicts = 0;
            bestPath = location;
            f.sortKey = sortKey;
            f.nameOrderOnly = nameOrderOnly;
            f.mode = mode;
            f.iconSize = iconSize;
            if (winningView.p) {
                winningView.p->Release();
                winningView.p = nullptr;
            }
            if ((viewMatch || vt == f.tab || (bt == f.tab && !vh)) && view.p) winningView.take(view);
            if (winning.p) {
                winning.p->Release();
                winning.p = nullptr;
            }
            if (!documentPath.empty() && !_wcsicmp(documentPath.c_str(), bestPath.c_str())) winning.take(doc);
        } else if (_wcsicmp(bestPath.c_str(), location.c_str())) ++conflicts;
        else {
            if (!winning.p && !documentPath.empty() && !_wcsicmp(documentPath.c_str(), bestPath.c_str())) winning.take(doc);
            if (!winningView.p && (viewMatch || vt == f.tab || (bt == f.tab && !vh)) && view.p) winningView.take(view);
        }
    }
    if (document) Wh_Log(L"TAB inventory=%d visible=%d candidates=%d native=%d pane=%d best=%d conflicts=%d", inventory.total, inventory.count, candidates, tabMatches, viewMatches, bestRank, conflicts);
    if (!bestRank && candidates == 1 && f.tab == frame) {
        return L"standalone shell view not verified";
    }
    if (!bestRank || conflicts || (bestRank == 1 && candidates != 1)) {
        if (document) Wh_Log(L"TAB unresolved candidates=%d tabMatches=%d viewMatches=%d rank=%d conflicts=%d", candidates, tabMatches, viewMatches, bestRank, conflicts);
        return L"ambiguous active Shell tab";
    }
    if (bestPath.empty()) return L"non-filesystem or unavailable location";
    f.path = bestPath;
    std::wstring drive = f.path.substr(0, 3);
    auto type = GetDriveTypeW(drive.c_str());
    if (type != DRIVE_FIXED && type != DRIVE_REMOVABLE) return L"local drives only";
    Panes panes = panesFor(frame, f.tab);
    if (panes.count != 1 || panes.nested != 1) return L"need one visible folder pane";
    if (visible.count != 1 || visible.pane != panes.pane || visible.child != panes.child) return L"pane changed";
    if (activeTab(frame) != f.tab) return L"active tab changed";
    if (resolvedView) resolvedView->take(winningView);
    if (document) {
        document->take(winning);
        Wh_Log(L"TAB resolved tab=%p candidates=%d tabMatches=%d viewMatches=%d rank=%d", f.tab, candidates, tabMatches, viewMatches, bestRank);
    }
    return nullptr;
}
struct Options {
    int filmstripWidth = 50, filmstripZoom = 175;
    int hgap = 2, vgap = 2, left = 6, right = 6, top = 6, bottom = 6, radius = 6, mb = 128;
    int background = 1, quality = 2, interpolation = 2;
    int thumbnail = 385, columns = 4, strength = 100, history = 150, offset = 100;
    COLORREF custom = 0x1a1716;
    bool showVideos = true;
    int trigger = 4, hoverDelay = 500, startInterval = 1500;
    bool muted = true, loopVideos = true, cycleVisible = true;
    int playsPerVideo = 3;
    bool captions = false, hoverNames = true, adaptive = true;
    int scrollMode = 0; // 0 drag, 1 smooth wheel, 2 plain wheel, 3 both
    bool dragEnabled() const {
        return scrollMode == 0 || scrollMode == 3;
    }
    bool wheelEnabled() const {
        return scrollMode == 1 || scrollMode == 3;
    }
    int smoothingMs = 22, momentumMs = 430, sensitivityPercent = 100;
    double gain() const {
        return .8 * sensitivityPercent / 100.;
    }
    bool randomizeOnOpen = false;
    bool operator == (const Options&) const = default;
}
opt;
std::mutex settingsLock;
Options requestedSettings;
int choice(const wchar_t * key, std::initializer_list<const wchar_t*> choices, int fallback) {
    auto value = WindhawkUtils::StringSetting::make(key);
    int index = 0;
    for (auto c : choices) {
        if (!_wcsicmp(c, value.get())) return index;
        ++index;
    }
    return fallback;
}
Options readSettings() {
    Options o;
    o.hgap = std::clamp(Wh_GetIntSetting(L"spacing.horizontalGap"), 0, 40);
    o.vgap = std::clamp(Wh_GetIntSetting(L"spacing.verticalGap"), 0, 40);
    o.left = std::clamp(Wh_GetIntSetting(L"spacing.leftMargin"), 0, 60);
    o.right = std::clamp(Wh_GetIntSetting(L"spacing.rightMargin"), 0, 60);
    o.top = std::clamp(Wh_GetIntSetting(L"spacing.topMargin"), 0, 60);
    o.bottom = std::clamp(Wh_GetIntSetting(L"spacing.bottomMargin"), 0, 60);
    o.radius = std::clamp(Wh_GetIntSetting(L"appearance.radius"), 0, 32);
    auto validValue = [](int n, int lo, int hi, int fallback) {
        return n >= lo && n <= hi ? n:fallback;
    };
    o.filmstripWidth = validValue(Wh_GetIntSetting(L"appearance.filmstripWidth"), 40, 160, 50);
    o.filmstripZoom = validValue(Wh_GetIntSetting(L"appearance.filmstripZoom"), 100, 250, 175);
    o.hoverNames = Wh_GetIntSetting(L"appearance.hoverNames") != 0;
    o.thumbnail = std::clamp(Wh_GetIntSetting(L"layout.thumbnailWidth"), 64, 512);
    o.columns = std::clamp(Wh_GetIntSetting(L"layout.columns"), 1, 5);
    o.strength = std::clamp(Wh_GetIntSetting(L"layout.rollStrength"), 0, 100);
    o.history = std::clamp(Wh_GetIntSetting(L"layout.history"), 0, 150);
    o.offset = std::clamp(Wh_GetIntSetting(L"layout.offset"), 0, 100);
    o.randomizeOnOpen = Wh_GetIntSetting(L"layout.randomizeOnOpen") != 0;
    o.showVideos = Wh_GetIntSetting(L"appearance.showVideos") != 0;
    o.trigger = choice(L"playback.trigger", {L"click", L"hover", L"auto", L"together", L"staggered"}, 4);
    o.startInterval = std::clamp(Wh_GetIntSetting(L"playback.startInterval"), 100, 5000);
    o.hoverDelay = std::clamp(Wh_GetIntSetting(L"playback.hoverDelay"), 0, 3000);
    o.playsPerVideo = std::clamp(Wh_GetIntSetting(L"playback.playsPerVideo"), 1, 10);
    o.cycleVisible = Wh_GetIntSetting(L"playback.cycleVisible") != 0;
    o.loopVideos = Wh_GetIntSetting(L"playback.loopVideos") != 0;
    o.muted = Wh_GetIntSetting(L"playback.muted") != 0;
    o.captions = Wh_GetIntSetting(L"appearance.captions") != 0;
    o.background = choice(L"appearance.background", {L"system", L"light", L"dark", L"custom"}, 1);
    auto colorSetting = WindhawkUtils::StringSetting::make(L"appearance.customColor");
    const auto* color = colorSetting.get();
    if (wcslen(color) == 7 && color[0] == L'#') {
        wchar_t * end = nullptr;
        auto n = wcstoul(color + 1, &end, 16);
        if (end == color + 7) o.custom = RGB((n >> 16) & 255, (n >> 8) & 255, n & 255);
    }
    o.quality = choice(L"render.quality", {L"fast", L"standard", L"high", L"ultra"}, 2);
    o.adaptive = Wh_GetIntSetting(L"render.adaptive") != 0;
    o.interpolation = choice(L"render.interpolation", {L"bilinear", L"bicubic", L"highQuality"}, 2);
    o.mb = std::clamp(Wh_GetIntSetting(L"render.cacheMB"), 32, 512);
    o.scrollMode = choice(L"scroll.scrollMode", {L"drag", L"wheel", L"plain", L"both"}, 0);
    o.smoothingMs = validValue(Wh_GetIntSetting(L"scroll.smoothingMs"), 0, 120, 22);
    o.momentumMs = validValue(Wh_GetIntSetting(L"scroll.momentumMs"), 150, 850, 430);
    o.sensitivityPercent = validValue(Wh_GetIntSetting(L"scroll.sensitivityPercent"), 25, 200, 100);
    return o;
}
void logSettings() {
    Wh_Log(L"LAYOUT thumbnail=%d columns=%d strength=%d history=%d offset=%d randomize=%d", opt.thumbnail, opt.columns, opt.strength, opt.history, opt.offset, int(opt.randomizeOnOpen));
    Wh_Log(L"GRAB sensitivity=%d smoothingMs=%d momentumMs=%d", opt.sensitivityPercent, opt.smoothingMs, opt.momentumMs);
    Wh_Log(L"SETTINGS gap=%d/%d margins=%d/%d/%d/%d radius=%d captions=%d background=%d color=%06x quality=%d adaptive=%d interpolation=%d cacheMB=%d scrollMode=%d",
        opt.hgap, opt.vgap, opt.left, opt.right, opt.top, opt.bottom, opt.radius, opt.captions, opt.background, unsigned(opt.custom), opt.quality, opt.adaptive, opt.interpolation, opt.mb, opt.scrollMode);
}
struct Bitmap {
    Shape original{0, 0};
    HBITMAP handle{};
    int w{}, h{};
    size_t bytes() const {
        return size_t(w) * h * 4;
    }
    ~Bitmap() {
        if (handle) DeleteObject(handle);
    }
};
// Full paths are keys only in the virtual collection. Native Shell commands
// are restricted to ordinary folder rows, which always have leaf names.
bool absoluteMedia(const std::wstring & n) {
    return n.size() > 3 && n[1] == L':' && n[2] == L'\\' &&
       ((n[0] >= L'A' && n[0] <= L'Z') || (n[0] >= L'a' && n[0] <= L'z')) &&
       n.find(L':', 2) == n.npos && n.find(L'/') == n.npos && n.find(L'\0') == n.npos;
}
std::wstring mediaPath(const std::wstring & dir, const std::wstring & n) {
    if (absoluteMedia(n)) return n;
    return dir + (!dir.empty() && dir.back() == L'\\' ? L"":L"\\") + n;
}
std::wstring leafName(const std::wstring & n) {
    return n.substr(n.find_last_of(L'\\') + 1);
}
struct LikeLess {
    bool operator()(const std::wstring & a, const std::wstring & b) const {
        return _wcsicmp(a.c_str(), b.c_str()) < 0;
    }
};
using Likes = std::map<std::wstring, U, LikeLess>;
std::atomic<U> likesVersion{1};
struct LikeRecord {
    U stamp = 0, volume = 0, index = 0, born = 0;
    U size = 0, modified = 0;
    std::array<unsigned char, 32> digest{};
    bool hashed() const {
        return size && digest != std::array<unsigned char, 32>{};
    }
    bool sameContent(const LikeRecord & b) const {
        return hashed() && size == b.size && digest == b.digest;
    }
    bool sameFile(const LikeRecord & b) const {
        return index && volume == b.volume && index == b.index && born == b.born;
    }
};
static_assert(sizeof(LikeRecord) == 80);
using LikeRows = std::vector<std::pair<std::wstring, LikeRecord>>;
// A byte-for-byte match must be unique on both sides. A name alone never transfers a like.
int moveMatch(const LikeRows & missing, const LikeRows & arrivals, int i) {
    auto & from = missing[i].second;
    if (!from.hashed() || !from.index) return -1;
    for (int k = 0; k < int(missing.size()); ++k)
        if (k != i && from.sameContent(missing[k].second)) return -1;
    int match = -1;
    for (int k = 0; k < int(arrivals.size()); ++k) {
        auto & to = arrivals[k].second;
        if (!to.index || from.volume == to.volume || !from.sameContent(to)) continue;
        if (match >= 0) return -1;
        match = k;
    }
    return match;
}
struct LikeFile {
    HANDLE value;
    ~LikeFile() {
        if (value != INVALID_HANDLE_VALUE) CloseHandle(value);
    }
};
std::wstring ioName(const std::wstring&);

// Use Windhawk's directory (including portable installations), with a separate
// private directory for each Explorer user, as with the previous per-user state.
std::wstring storageDirectory() {
    wchar_t root[32768] {};
    size_t length = Wh_GetModStoragePath(root, std::size(root));
    if (!length || length >= std::size(root)) return {};
    auto base = ioName(std::wstring(root, length));
    auto rootAttributes = GetFileAttributesW(base.c_str());
    if (rootAttributes == INVALID_FILE_ATTRIBUTES) {
        if (!CreateDirectoryW(base.c_str(), nullptr) &&
            GetLastError() != ERROR_ALREADY_EXISTS) return {};
    } else if (!(rootAttributes & FILE_ATTRIBUTE_DIRECTORY)) return {};

    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return {};
    LikeFile tokenOwner{token};
    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    if (!size) return {};
    std::vector<BYTE> buffer(size);
    if (!GetTokenInformation(token, TokenUser, buffer.data(), size, &size)) return {};
    PWSTR sid = nullptr;
    auto user = reinterpret_cast<const TOKEN_USER*>(buffer.data());
    if (!ConvertSidToStringSidW(user->User.Sid, &sid)) return {};
    std::wstring id(sid);
    LocalFree(sid);

    auto directory = ioName(base + (base.back() == L'\\' ? L"" : L"\\") + id);
    auto attributes = GetFileAttributesW(directory.c_str());
    if (attributes != INVALID_FILE_ATTRIBUTES) {
        return (attributes & FILE_ATTRIBUTE_DIRECTORY) &&
            !(attributes & FILE_ATTRIBUTE_REPARSE_POINT) ? directory : std::wstring{};
    }
    auto permissions = L"D:P(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)(A;OICI;FA;;;" + id + L")";
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            permissions.c_str(), SDDL_REVISION_1, &descriptor, nullptr)) return {};
    SECURITY_ATTRIBUTES security{sizeof(security), descriptor, FALSE};
    bool created = CreateDirectoryW(directory.c_str(), &security) != FALSE;
    DWORD error = created ? DWORD(ERROR_SUCCESS) : GetLastError();
    LocalFree(descriptor);
    if (!created && error != ERROR_ALREADY_EXISTS) return {};
    attributes = GetFileAttributesW(directory.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES ||
        !(attributes & FILE_ATTRIBUTE_DIRECTORY) ||
        (attributes & FILE_ATTRIBUTE_REPARSE_POINT)) return {};
    return directory;
}

// Hold an exclusive file handle during each read/modify/commit, including
// across Explorer processes. A process exit releases the lock automatically.
// A snapshot is replaced only after the complete new file has been flushed.
template<class T> using StoredRows = std::map<std::wstring, T, LikeLess>;
constexpr DWORD storeLimit = 256 * 1024 * 1024;
struct StorageFile {
    std::wstring path;
    LikeFile lock{INVALID_HANDLE_VALUE};
    StorageFile(const StorageFile&) = delete;
    StorageFile & operator = (const StorageFile&) = delete;
    explicit StorageFile(const wchar_t * name) {
        auto directory = storageDirectory();
        if (directory.empty()) return;
        path = ioName(directory + L"\\" + name);
        auto lockPath = path + L".lock";
        for (int attempt = 0; attempt < 100; ++attempt) {
            lock.value = CreateFileW(lockPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0,
                                     nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (lock.value != INVALID_HANDLE_VALUE) break;
            if (GetLastError() != ERROR_SHARING_VIOLATION ||
                WaitForSingleObject(stopEvent, 10) != WAIT_TIMEOUT) break;
        }
    }

    // Version 1: magic, record size, count; then UTF-16 paths and fixed-size values.
    // Malformed or unreadable stores must not be interpreted as empty.
    template<class T> bool load(StoredRows<T>& rows) {
        if (lock.value == INVALID_HANDLE_VALUE) return false;
        LikeFile file{CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                                  nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr)};
        if (file.value == INVALID_HANDLE_VALUE) {
            if (GetLastError() != ERROR_FILE_NOT_FOUND) return false;
            rows.clear();
            return true;
        }
        LARGE_INTEGER size{};
        if (!GetFileSizeEx(file.value, &size) || size.QuadPart < 12 ||
            size.QuadPart > storeLimit) return false;
        std::vector<BYTE> bytes(static_cast<size_t>(size.QuadPart));
        DWORD countRead = 0;
        if (!ReadFile(file.value, bytes.data(), DWORD(bytes.size()), &countRead, nullptr) ||
            countRead != bytes.size()) return false;
        size_t pos = 0;
        auto get = [&](void * dest, size_t count) {
            if (count > bytes.size() - pos) return false;
            std::memcpy(dest, bytes.data() + pos, count);
            pos += count;
            return true;
        };
        DWORD magic = 0, recordSize = 0, count = 0;
        if (!get(&magic, 4) || magic != 0x31564D45 ||
            !get(&recordSize, 4) || recordSize != sizeof(T) || !get(&count, 4) ||
            count > (bytes.size() - pos) / (4 + 8 + sizeof(T))) return false;
        StoredRows<T> found;
        for (DWORD i = 0; i < count; ++i) {
            DWORD chars = 0;
            if (!get(&chars, 4) || chars < 4 || chars > 16383 ||
                size_t(chars) * 2 + sizeof(T) > bytes.size() - pos) return false;
            std::wstring key(chars, L'\0');
            for (auto & ch : key) {
                unsigned short unit = 0;
                if (!get(&unit, 2)) return false;
                ch = unit;
            }
            T value{};
            if (!get(&value, sizeof(value)) || !absoluteMedia(key) ||
                !found.emplace(std::move(key), value).second) return false;
        }
        if (pos != bytes.size()) return false;
        rows.swap(found);
        return true;
    }

    template<class T> bool save(const StoredRows<T>& rows) {
        if (lock.value == INVALID_HANDLE_VALUE) return false;
        size_t size = 12;
        for (const auto& [key, value] : rows) {
            (void)value;
            if (!absoluteMedia(key) || key.size() > 16383) return false;
            size += 4 + key.size() * 2 + sizeof(T);
            if (size > storeLimit) return false;
        }
        std::vector<BYTE> bytes;
        bytes.reserve(size);
        auto put = [&](const void * src, size_t count) {
            auto first = static_cast<const BYTE*>(src);
            bytes.insert(bytes.end(), first, first + count);
        };
        DWORD magic = 0x31564D45, recordSize = sizeof(T), count = DWORD(rows.size());
        put(&magic, 4);
        put(&recordSize, 4);
        put(&count, 4);
        for (const auto& [key, value] : rows) {
            DWORD chars = DWORD(key.size());
            put(&chars, 4);
            for (wchar_t ch : key) {
                unsigned short unit = static_cast<unsigned short>(ch);
                put(&unit, 2);
            }
            put(&value, sizeof(value));
        }
        auto temporary = path + L".tmp";
        bool complete = false;
        {
            LikeFile file{CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr,
                                      CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr)};
            DWORD written = 0;
            complete = file.value != INVALID_HANDLE_VALUE &&
                WriteFile(file.value, bytes.data(), DWORD(bytes.size()), &written, nullptr) &&
                written == bytes.size() && FlushFileBuffers(file.value);
        }
        if (complete && MoveFileExW(temporary.c_str(), path.c_str(),
                                   MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
        DeleteFileW(temporary.c_str());
        return false;
    }
};
constexpr wchar_t likesFile[] = L"Likes.bin";
constexpr wchar_t modesFile[] = L"MasonryFolders.bin";
struct LikesStamp {
    U modified = 0, bytes = 0;
    bool known = false;
    bool operator==(const LikesStamp&) const = default;
};
LikesStamp likesStamp() {
    auto root = storageDirectory();
    if (root.empty()) return {};
    WIN32_FILE_ATTRIBUTE_DATA attrs{};
    if (!GetFileAttributesExW(ioName(root + L"\\" + likesFile).c_str(), GetFileExInfoStandard, &attrs)) {
        return {0, 0, GetLastError() == ERROR_FILE_NOT_FOUND};
    }
    return {(U(attrs.ftLastWriteTime.dwHighDateTime) << 32) | attrs.ftLastWriteTime.dwLowDateTime,
            (U(attrs.nFileSizeHigh) << 32) | attrs.nFileSizeLow, true};
}
struct FolderModes {
    std::set<std::wstring, LikeLess> paths;
    bool load() {
        StorageFile file(modesFile);
        StoredRows<DWORD> rows;
        if (!file.load(rows)) return false;
        std::set<std::wstring, LikeLess> found;
        for (const auto& [path, value] : rows)
            if (value == 1) found.insert(normalize(path));
        paths.swap(found);
        return true;
    }
    bool save(std::wstring path, bool enabled) {
        path = normalize(std::move(path));
        if (!absoluteMedia(path) || path.size() > 16383) return false;
        // Preserve the immediate local opt-out, even if persistence fails.
        if (!enabled) paths.erase(path);
        StorageFile file(modesFile);
        StoredRows<DWORD> rows;
        if (!file.load(rows)) return false;
        if (enabled) {
            if ((!rows.contains(path) || rows.at(path) != 1)) {
                rows[path] = 1;
                if (!file.save(rows)) return false;
            }
            paths.insert(std::move(path));
        } else if (rows.erase(path) && !file.save(rows)) return false;
        return true;
    }
};
constexpr DWORD likeShare = FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE;
bool localLike(const std::wstring & path) {
    if (!absoluteMedia(path)) return false;
    auto d = GetDriveTypeW(path.substr(0, 3).c_str());
    return d == DRIVE_FIXED || d == DRIVE_REMOVABLE || d == DRIVE_RAMDISK;
}
bool permitted(DWORD attr);
LikeRecord fileIdentity(HANDLE h, bool * available = nullptr) {
    BY_HANDLE_FILE_INFORMATION info{};
    if (h == INVALID_HANDLE_VALUE || !GetFileInformationByHandle(h, &info) ||
       (info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT))) return {};
    if (available) * available = permitted(info.dwFileAttributes);
    return {0, info.dwVolumeSerialNumber, (U(info.nFileIndexHigh) << 32) | info.nFileIndexLow,
            (U(info.ftCreationTime.dwHighDateTime) << 32) | info.ftCreationTime.dwLowDateTime};
}
LikeRecord identifyLike(const std::wstring & path, bool * available = nullptr) {
    if (!localLike(path)) return {};
    LikeFile f{CreateFileW(ioName(path).c_str(), FILE_READ_ATTRIBUTES, likeShare, nullptr,
        OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr)};
    return fileIdentity(f.value, available);
}
std::wstring relocatedLike(const std::wstring & old, const LikeRecord & row, bool * available = nullptr) {
    if (!row.index || !localLike(old)) return {};
    LikeFile root{CreateFileW(old.substr(0, 3).c_str(), FILE_READ_ATTRIBUTES, likeShare, nullptr,
        OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr)};
    if (root.value == INVALID_HANDLE_VALUE) return {};
    FILE_ID_DESCRIPTOR id{};
    id.dwSize = sizeof(id);
    id.Type = FileIdType;
    id.FileId.QuadPart = static_cast<LONGLONG>(row.index);
    LikeFile f{OpenFileById(root.value, &id, FILE_READ_ATTRIBUTES, likeShare, nullptr, FILE_FLAG_OPEN_REPARSE_POINT)};
    if (!row.sameFile(fileIdentity(f.value))) return {};
    std::wstring path(32768, L'\0');
    DWORD len = GetFinalPathNameByHandleW(f.value, path.data(), DWORD(path.size()), FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
    if (!len || len >= path.size()) return {};
    path.resize(len);
    if (path.starts_with(L"\\\\?\\")) path.erase(0, 4);
    if (!absoluteMedia(path) || path.size() > 16383 || !row.sameFile(identifyLike(path, available))) return {};
    return path;
}
// Never replace a reference from a stale scan. Each update is atomic, so a
// failed commit leaves the previous complete snapshot intact.
bool recordAt(const StoredRows<LikeRecord>& rows, const std::wstring & path, LikeRecord & record) {
    auto it = rows.find(path);
    if (it == rows.end()) return false;
    record = it->second;
    return true;
}
bool migrateLike(const std::wstring & old, const std::wstring & path, const LikeRecord & row) {
    StorageFile file(likesFile);
    StoredRows<LikeRecord> records;
    if (!file.load(records)) return false;
    LikeRecord before{};
    if (!recordAt(records, old, before) || before.stamp != row.stamp) return false;
    // A prior hashing job may finish after a manual same-path replacement.
    if (_wcsicmp(old.c_str(), path.c_str()) == 0 && before.index && !before.sameFile(row)) return false;
    bool rename = _wcsicmp(old.c_str(), path.c_str()) != 0;
    LikeRecord existing{};
    if (rename && recordAt(records, path, existing) && !row.sameFile(existing)) return false;
    auto next = row;
    if (before.sameFile(row) && before.hashed() && !next.hashed()) {
        next.digest = before.digest;
        next.size = before.size;
        next.modified = before.modified;
    }
    records[path] = existing.stamp > row.stamp ? existing:next;
    if (rename) records.erase(old);
    return file.save(records);
}
// Manual picks are explicit replacements. Never inherit another file's digest.
// Keep the original timestamp and refuse stale menu actions or occupied destinations.
enum class RepairResult {
    Done, Changed, Duplicate, Invalid, Failed
};
RepairResult repairLike(const std::wstring & old, const LikeRecord & saved, const std::wstring & dest, const LikeRecord * verified = nullptr) {
    LikeRecord next{};
    bool remove = dest.empty(), rename = !remove && _wcsicmp(old.c_str(), dest.c_str()) != 0;
    if (!remove) {
        bool available = false;
        if (dest.size() > 16383 || !absoluteMedia(dest)) return RepairResult::Invalid;
        next = identifyLike(dest, &available);
        if (!available || !next.index) return RepairResult::Invalid;
        if (verified) {
            if (!next.sameFile(*verified) || !saved.sameContent(*verified)) return RepairResult::Changed;
            next = *verified;
        }
        next.stamp = saved.stamp;
    }
    StorageFile file(likesFile);
    StoredRows<LikeRecord> records;
    if (!file.load(records)) return RepairResult::Failed;
    LikeRecord current{};
    if (!recordAt(records, old, current) || current.stamp != saved.stamp ||
       current.index != saved.index || (saved.index && !saved.sameFile(current))) return RepairResult::Changed;
    if (verified && !current.sameContent(saved)) return RepairResult::Changed;
    if (rename && records.contains(dest)) return RepairResult::Duplicate;
    if (!remove) records[dest] = next;
    if (remove || rename) records.erase(old);
    if (!file.save(records)) return RepairResult::Failed;
    ++likesVersion; signalTracker(); signalLoader();
    return RepairResult::Done;
}
bool loadLikeRows(LikeRows & rows) {
    StorageFile file(likesFile);
    StoredRows<LikeRecord> records;
    if (!file.load(records)) return false;
    for (auto& [path, row]:records) rows.emplace_back(path, row);
    return true;
}
// The loader resolves availability. The fingerprint worker only publishes saved digests.
// Merge by revision so a slower loader cannot undo a completed fingerprint.
struct LikesSummary {
    U version = 0, total = 0, hashed = 0, missing = 0;
    bool ready = false, error = false;
};
std::mutex summaryLock;
LikesSummary summary;
LikeRows unavailableLikes;
std::atomic<bool> refreshSummary{false};
std::atomic<U> summaryChecked{0};
struct FolderSearch {
    std::mutex lock;
    std::wstring folder, last;
    LikeRows targets;
    std::atomic<bool> running{false}, cancel{false}, online{false};
    std::atomic<U> visited{0}, checked{0};
    std::wstring status() {
        std::lock_guard guard(lock);
        if (!running) return last;
        if (cancel) return L"Stopping folder search...";
        return L"Folder search   " + std::to_wstring(visited.load()) + L" files   " + std::to_wstring(checked.load()) + L" hashed";
    }
    void finish(std::wstring text) {
        std::lock_guard guard(lock);
        last = std::move(text);
        folder.clear();
        targets.clear();
        running = false;
    }
}
searchJob;
void reportFingerprints(U version, U count) {
    std::lock_guard guard(summaryLock);
    if (version != likesVersion.load()) return;
    if (summary.version != version) summary = LikesSummary{version};
    summary.hashed = std::max(summary.hashed, count);
}
std::wstring likesTipText() {
    LikesSummary info;
    {std::lock_guard guard(summaryLock);
    info = summary;}
    if (info.version != likesVersion.load()) return L"Checking Likes...";
    if (info.error) return L"Likes unavailable";
    if (!info.ready) return L"Checking Likes...";
    auto extra = searchJob.running ? L"\r\n" + searchJob.status():std::wstring{};
    return L"Liked files    " + std::to_wstring(info.total) +
        L"\r\nFingerprinted    " + std::to_wstring(std::min(info.hashed, info.total)) +
        L"\r\nMissing or unavailable    " + std::to_wstring(info.missing) + extra;
}
bool readLikes(Likes & out, bool resolve = true, std::set<U>* missingSizes = nullptr) {
    LikesSummary info{likesVersion.load()};
    LikeRows rows;
    if (!loadLikeRows(rows)) {
        std::lock_guard guard(summaryLock);
        if (info.version == likesVersion.load()) {
            info.error = true;
            summary = info;
        }
        return false;
    }
    info.total = rows.size();
    LikeRows missing;
    for (auto& [path, row]:rows) {
        if (stopped()) return false;
        if (row.hashed()) ++info.hashed;
        if (resolve) {
            bool available = false;
            auto current = identifyLike(path, &available);
            if (!row.index && current.index) {
                current.stamp = row.stamp;
                migrateLike(path, path, current);
            } else if (row.index && !row.sameFile(current)) {
                auto moved = relocatedLike(path, row, &available);
                if (moved.empty() || !migrateLike(path, moved, row)) {
                    missing.emplace_back(path, row);
                    if (missingSizes && row.hashed()) missingSizes->insert(row.size);
                    continue;
                }
                path = std::move(moved);
            }
            if (!available) missing.emplace_back(path, row);
        }
        auto & stamp = out[path];
        stamp = std::max(stamp, row.stamp);
    }
    if (resolve) {
        std::lock_guard guard(summaryLock);
        if (info.version == likesVersion.load()) {
            if (info.version == summary.version) info.hashed = std::max(info.hashed, summary.hashed);
            info.missing = missing.size();
            unavailableLikes.swap(missing);
            info.ready = true;
            summary = info;
            summaryChecked.store(clockMs());
        }
    }
    return true;
}
bool storeLike(const std::wstring & path, bool add, U & when) {
    if (!absoluteMedia(path) || path.size() > 16383) return false;
    auto row = add ? identifyLike(path):LikeRecord{};
    StorageFile file(likesFile);
    StoredRows<LikeRecord> records;
    if (!file.load(records)) return false;
    if (!add) {
        if (!records.erase(path)) return true;
        return file.save(records);
    }
    FILETIME ft{};
    GetSystemTimeAsFileTime(&ft);
    when = (U(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    row.stamp = when;
    records[path] = row;
    return file.save(records);
}
struct Photo {
    std::wstring name;
    std::shared_ptr<Bitmap> image;
    U stamp = 0;
    bool failed = false;
    bool originalSize = false, video = false;
    int requestedSide = 0;
    U modified = 0, fileSize = 0;
    UINT gifFrames = 0; // 0 = not inspected/not GIF; 1 = static
    bool playable() const {
        return video || gifFrames > 1;
    }
};
struct Selection {
    std::set<int> items;
    int pivot = -1, focus = -1;
    bool contains(int i) const {
        return items.contains(i);
    }
    void clear() {
        items.clear();
        pivot = focus = -1;
    }
    void click(int i, bool ctrl, bool shift, int count) {
        if (i < 0) {
            if (!ctrl && !shift) clear();
            return;
        }
        if (i >= count) return;
        if (shift && pivot >= 0 && pivot < count) {
            if (!ctrl) items.clear();
            for (int j = std::min(pivot, i); j <= std::max(pivot, i); ++j) items.insert(j);
        } else if (ctrl) {
            if (items.contains(i)) items.erase(i); else items.insert(i);
            pivot = i;
        } else {
            items = {i};
            pivot = i;
        }
        focus = i;
    }
    void all(int count) {
        items.clear();
        for (int i = 0; i < count; ++i) items.insert(i);
        if (count) {
            focus = std::clamp(focus, 0, count - 1);
            pivot = focus;
        }
    }
};
enum class Gesture {
    None, Thumb, Middle, Item, Marquee, Pan
};
struct RenderTile {
    HBITMAP bitmap = nullptr;
    std::weak_ptr<Bitmap> image;
    int w = 0, h = 0, radius = 0, interpolation = 0;
    COLORREF background = 0;
    U stamp = 0;
    size_t bytes() const {
        return size_t(w) * h * 4;
    }
    ~RenderTile() {
        if (bitmap) DeleteObject(bitmap);
    }
};
// Vertical port of Browsing Tools 0.1.80 modules/grab-scroll.js.
// Mouse samples retain both axes for the original radial threshold and speed cap.
struct GrabPhysics {
    struct Sample {
        double x, y, time;
    };
    std::deque<Sample> samples;
    bool pressed = false, dragging = false, wheel = false;
    double x0 = 0, y0 = 0, start = 0, desired = 0, position = 0, lastFrame = -1;
    double vx = 0, vy = 0, pendingSpeed = 0, scale = 1, releaseTime = 0;
    int written = 0;
    void stop() {
        pressed = dragging = wheel = false;
        pendingSpeed = vx = vy = 0;
        lastFrame = -1;
        samples.clear();
    }
    bool running() const {
        return wheel || (pressed && dragging) || vx != 0 || vy != 0;
    }
    void sample(double x, double y, double now) {
        samples.push_back({x, y, now});
        while (samples.size() > 2 && samples.front().time < now - 75) samples.pop_front();
    }
    void begin(int x, int y, int scroll, double now, double dpi) {
        stop();
        pressed = true;
        scale = std::max(0.75, dpi / 96.0);
        x0 = x;
        y0 = y;
        start = position = desired = written = scroll;
        sample(x, y, now);
    }
    void move(int x, int y, double now, const Options & o) {
        if (!pressed) return;
        double dx = (x - x0) / scale, dy = (y - y0) / scale;
        if (!o.dragEnabled()) return;
        if (!dragging && std::hypot(dx, dy) >= 4) dragging = true;
        if (!dragging) return;
        desired = start - (y - y0) * o.gain();
        sample(x, y, now);
    }
    void release(double now, const Options & o) {
        if (!pressed) return;
        bool launch = dragging && o.dragEnabled() && samples.size() >= 2 && now - samples.back().time <= 70;
        pressed = dragging = false;
        if (launch) {
            releaseTime = now;
            auto a = samples.front(), b = samples.back();
            double dt = b.time - a.time;
            if (dt > 0) {
                double k = -1000 * o.gain() * 1.8 / dt;
                vx = (b.x - a.x) * k;
                vy = (b.y - a.y) * k;
                double speed = std::hypot(vx, vy);
                if (speed > 7000 * scale) {
                    double factor = 7000 * scale / speed;
                    vx *= factor;
                    vy *= factor;
                }
            }
        }
        samples.clear();
    }
    // Convert each wheel delta to a velocity impulse. Smooth the input,
    // then coast with the same half-life and stop threshold as a drag flick.
    void roll(Layout & grid, double pixels, double now, const Options & o, double dpi = 96) {
        if (!pixels || !o.wheelEnabled()) return;
        if (!wheel || written != grid.scroll || (vy + pendingSpeed) * pixels < 0) {
            stop();
            position = written = grid.scroll;
            lastFrame = now;
            scale = std::max(.75, dpi / 96.);
        }
        if ((pixels < 0 && position <= 0) || (pixels > 0 && position >= grid.maximum())) return;
        double limit = 7000 * scale;
        // A 140-pixel notch at 100% adds 350 logical pixels per second.
        pendingSpeed = std::clamp(vy + pendingSpeed + pixels * 2.5 * o.sensitivityPercent / 100., -limit, limit) - vy;
        wheel = true;
        releaseTime = now;
    }
    void frame(Layout & grid, double now, const Options & o) {
        if (!running()) return;
        if (wheel ? (!o.wheelEnabled() || written != grid.scroll) : !o.dragEnabled()) {
            stop();
            return;
        }
        double dt = lastFrame < 0 ? 1:std::clamp(now - lastFrame, 1., 40.);
        lastFrame = now;
        if (written != grid.scroll) position = grid.scroll;
        if (wheel) {
            double alpha = o.smoothingMs > 0 ? 1. - std::exp(-dt / o.smoothingMs):1.;
            double impulse = pendingSpeed * alpha;
            vy += impulse;
            pendingSpeed -= impulse;
        }
        if (pressed) {
            double alpha = o.smoothingMs <= 0 ? 1.:1. - std::exp(-dt / o.smoothingMs);
            position += (desired - position) * alpha;
        } else {
            if (std::hypot(vx, vy) + std::abs(pendingSpeed) <= 8 * scale) {
                stop();
                return;
            }
            position += vy * dt / 1000.;
            double decay = now > releaseTime ? std::pow(.5, dt / o.momentumMs):1.;
            vx *= decay;
            vy *= decay;
        }
        position = std::clamp(position, 0., double(grid.maximum()));
        grid.seek(std::llround(position));
        written = grid.scroll;
        if (!pressed && (vy == 0 || (position <= 0 && vy < 0) || (position >= grid.maximum() && vy > 0))) stop();
    }
};
double grabTime() {
    LARGE_INTEGER t{}, freq{};
    QueryPerformanceCounter(&t);
    QueryPerformanceFrequency(&freq);
    if (freq.QuadPart) return 1000. * t.QuadPart / freq.QuadPart;
    return double(clockMs());
}
// All player and child HWND operations run on the gallery's UI thread.
// The loader only updates the file list and layout under View::lock.
struct VideoTarget {
    int index = -1;
    std::wstring name;
    RECT rect{};
    bool enlarged = false;
};
bool onBadge(Tile t, int scroll, int diameter, int x, int y) {
    int d = std::min({diameter, t.w / 3, t.h / 3});
    int left = t.x + d / 3, top = t.y - scroll + d / 3;
    return d >= 9 && x >= left - 2 && x < left + d + 2 && y >= top - 2 && y < top + d + 2;
}
constexpr UINT videoTimer = 0x154, previewTimer = 0x155, rewindBase = 0x200;
constexpr UINT gifTimer = 0x159;
// Frame durations in milliseconds; the playback clock is independent of paint frequency.
struct GifClock {
    std::vector<U> ends;
    U position = 0, last = 0;
    bool paused = false;
    void append(UINT centiseconds) {
        U delay = centiseconds ? std::max<U>(20, std::min<U>(65535, centiseconds) * 10):100;
        ends.push_back((ends.empty() ? 0:ends.back()) + delay);
    }
    U duration() const {
        return ends.empty() ? 0:ends.back();
    }
    UINT frame() const {
        return ends.empty() ? 0:UINT(std::upper_bound(ends.begin(), ends.end(),
        std::min(position, duration() - 1)) - ends.begin());
        }
    void seek(U ms, U now) {
        position = std::min(ms, duration() ? duration() - 1:0);
        last = now;
    }
    // Return number of completed plays (possibly >1 after a delayed timer).
    U advance(U now, bool scrubbing) {
        U elapsed = now >= last ? now - last:0;
        last = now;
        if (paused || scrubbing || !duration()) return 0;
        U total = position + elapsed;
        position = total % duration();
        return total / duration();
    }
};
// GDI+ handles GIF compositing on the existing private media child.
std::atomic<U> gifReserved{0};
constexpr U gifBudget = 256ULL * 1024 * 1024;
struct GifPlayer {
    GifClock clock;
    U reserved = 0;
    std::unique_ptr<Gdiplus::Image> image;
    UINT shown = 0;
    GUID dimension{};
    COLORREF color = RGB(255, 255, 255);
    // Keep the frame offscreen until its background and image are complete.
    // Allocate for the dirty rectangle, not the potentially very tall tile.
    HDC back = nullptr;
    HBITMAP buffer = nullptr;
    HGDIOBJ original = nullptr;
    int bufferW = 0, bufferH = 0;
    void releaseBuffer() {
        if (back && original) SelectObject(back, original);
        if (back) DeleteDC(back);
        if (buffer) DeleteObject(buffer);
        back = nullptr;
        buffer = nullptr;
        original = nullptr;
        bufferW = bufferH = 0;
    }
    bool prepareBuffer(HDC dc, int w, int h) {
        if (original && bufferW >= w && bufferH >= h) return true;
        releaseBuffer();
        back = CreateCompatibleDC(dc);
        if (back) buffer = CreateCompatibleBitmap(dc, w, h);
        if (buffer) original = SelectObject(back, buffer);
        if (original == HGDI_ERROR) original = nullptr;
        if (!original) {
            releaseBuffer();
            return false;
        }
        bufferW = w;
        bufferH = h;
        return true;
    }
    ~GifPlayer() {
        releaseBuffer();
        image.reset();
        if (reserved) gifReserved.fetch_sub(reserved);
    }
    bool select() {
        UINT frame = clock.frame();
        if (frame == shown) return true;
        if (image->SelectActiveFrame(&dimension, frame) != Gdiplus::Ok) return false;
        shown = frame;
        return true;
    }
    void paint(HDC dc, RECT r, RECT dirty) {
        RECT clip{};
        if (GetClipBox(dc, &clip) <= NULLREGION) return;
        dirty.left = std::max({dirty.left, r.left, clip.left});
        dirty.top = std::max({dirty.top, r.top, clip.top});
        dirty.right = std::min({dirty.right, r.right, clip.right});
        dirty.bottom = std::min({dirty.bottom, r.bottom, clip.bottom});
        int bw = int(dirty.right - dirty.left), bh = int(dirty.bottom - dirty.top);
        int w = int(image->GetWidth()), h = int(image->GetHeight());
        if (w <= 0 || h <= 0 || bw <= 0 || bh <= 0 || r.right <= r.left || r.bottom <= r.top ||
           !prepareBuffer(dc, bw, bh)) return;
        double scale = std::min(double(r.right - r.left) / w, double(r.bottom - r.top) / h);
        int width = std::max(1, int(std::round(w * scale))), height = std::max(1, int(std::round(h * scale)));
        Gdiplus::Rect dest(int(r.left + (r.right - r.left - width) / 2 - dirty.left),
                           int(r.top + (r.bottom - r.top - height) / 2 - dirty.top), width, height);
        {
            Gdiplus::Graphics graphics(back);
            if (graphics.Clear(Gdiplus::Color(255, GetRValue(color), GetGValue(color), GetBValue(color))) != Gdiplus::Ok) return;
            graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
            if (graphics.DrawImage(image.get(), dest, 0, 0, w, h, Gdiplus::UnitPixel) != Gdiplus::Ok) return;
            graphics.Flush(Gdiplus::FlushIntentionSync);
        }
        // Never clear or draw a partial frame on the visible child DC.
        BitBlt(dc, dirty.left, dirty.top, bw, bh, back, 0, 0, SRCCOPY);
    }
};
struct PreviewIntent {
    int mode = 0, scroll = -1, eligible = 0;
    U since = 0;
    VideoTarget candidate;
    bool attempted = false, armed = false, cycling = false, completed = false;
    std::set<int> seen;
};
std::atomic<HMODULE> mediaModule{nullptr};
HMODULE acquireMediaModule() {
    auto loaded = mediaModule.load();
    if (loaded) return loaded;
    auto module = LoadLibraryExW(L"mfplay.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return nullptr;
    if (mediaModule.compare_exchange_strong(loaded, module)) return module;
    FreeLibrary(module);
    return loaded;
}
struct InlineVideo {
    HWND child = nullptr;
    std::vector<std::array<int, 4>> regionCuts;
    int regionWidth = 0, regionHeight = 0, regionDiameter = -1;
    IMFPMediaPlayer * player = nullptr;
    std::shared_ptr<GifPlayer> gif;
    bool active() const {
        if (gif) return true;
        return player != nullptr;
    }
    VideoTarget target;
    U began = 0;
    bool started = false, busy = false, muted = true, requested = false;
    int origin = 0, playNumber = 1;
    UINT rewindTimer = 0;
    bool rewinding = false;
    U probeAfter = 0;
    HWND sound = nullptr;
    RECT button{}, track{};
    HWND bar = nullptr, tip = nullptr;
    bool soundShown = false, tipShown = false;
    bool soundReady = false;
    int tipX = -1, tipWidth = 0, unit = 24, viewportTop = 0;
    wchar_t timestamp[32] {};
    U duration = 0, position = 0, lastSeek = 0;
    bool scrubbing = false, barShown = false;
    int thickness = 3;
};
bool renderSound(HWND child, int d, bool muted);
void refreshSound(InlineVideo & v) {
    if (!v.sound) return;
    const auto child = v.sound;
    const int d = int(v.button.right - v.button.left);
    bool ready = renderSound(child, d, v.muted);
    if (v.sound != child) return;
    v.soundReady = ready;
    if (!v.soundReady) {
        ShowWindow(child, SW_HIDE);
        v.soundShown = false;
    }
}
void positionSound(InlineVideo & v, int size, int height, int top) {
    auto r = v.target.rect;
    v.viewportTop = top;
    int visibleTop = std::max(top, int(r.top)), bottom = std::min(height, int(r.bottom));
    int d = std::min({size, int(r.right - r.left), bottom - visibleTop});
    v.button = {};
    if (v.sound) ShowWindow(v.sound, SW_HIDE);
    if (v.tip) ShowWindow(v.tip, SW_HIDE);
    if (v.bar) ShowWindow(v.bar, SW_HIDE);
    if (d > 0) {
        int x = r.right - d - std::min(5, int(r.right - r.left) - d);
        if (r.right - r.left >= 2 * d + 16) x -= d + 8;
        int y = std::min(bottom - d, visibleTop + 5);
        v.button = {x, y, x + d, y + d};
        if (v.sound) {
            SetWindowPos(v.sound, HWND_TOP, x, y, d, d, SWP_NOACTIVATE);
            refreshSound(v);
        }
    }
    v.unit = size;
    v.soundShown = v.tipShown = false;
    int pad = std::max(2, size / 3);
    v.track = {r.left + pad, std::max(visibleTop, bottom - 2 * pad), r.right - pad, bottom};
    v.thickness = std::max(2, size / 8);
    v.barShown = false;
}
LRESULT CALLBACK progressProc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
    auto & video = *reinterpret_cast<InlineVideo*>(data);
    if (m == WM_NCHITTEST) return HTTRANSPARENT;
    if (m == WM_ERASEBKGND) return 1;
    if (m == WM_PAINT) {
        PAINTSTRUCT ps{};
        auto dc = BeginPaint(h, &ps);
        RECT r{};
        GetClientRect(h, &r);
        auto brush = reinterpret_cast<HBRUSH>(GetStockObject(DC_BRUSH));
        if (h == video.tip) {
            SetDCBrushColor(dc, RGB(49, 51, 55));
            FillRect(dc, &r, brush);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            auto font = CreateFontW(-video.unit / 2, 0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI");
            auto old = font ? SelectObject(dc, font):nullptr;
            DrawTextW(dc, video.timestamp, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            if (font) {
                SelectObject(dc, old);
                DeleteObject(font);
            }
            EndPaint(h, &ps);
            return 0;
        }
        SetDCBrushColor(dc, RGB(82, 85, 90));
        FillRect(dc, &r, brush);
        r.right = video.duration ? LONG(double(video.position) / video.duration * r.right + 0.5):0;
        SetDCBrushColor(dc, video.scrubbing ? RGB(114, 207, 255):RGB(245, 245, 245));
        FillRect(dc, &r, brush);
        EndPaint(h, &ps);
        return 0;
    }
    if (m == WM_NCDESTROY) {
        if (video.bar == h) video.bar = nullptr;
        if (video.tip == h) video.tip = nullptr;
        RemoveWindowSubclass(h, progressProc, 1);
    }
    return DefSubclassProc(h, m, wp, lp);
}
LRESULT CALLBACK roundButtonProc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
    if (m == WM_NCHITTEST) return HTTRANSPARENT;
    if (m == WM_ERASEBKGND) return 1;
    if (m == WM_PAINT) {
        PAINTSTRUCT ps{};
        BeginPaint(h, &ps);
        EndPaint(h, &ps);
        return 0;
    }
    if (m == WM_NCDESTROY) {
        if (data) {
            auto & v = *reinterpret_cast<InlineVideo*>(data);
            if (v.sound == h) {
                v.sound = nullptr;
                v.soundReady = false;
            }
        }
        RemoveWindowSubclass(h, roundButtonProc, 1);
    }
    return DefSubclassProc(h, m, wp, lp);
}
LRESULT CALLBACK movieProc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
    auto & video = *reinterpret_cast<InlineVideo*>(data);
    if (m == WM_NCHITTEST) return HTTRANSPARENT;
    if (m == WM_ERASEBKGND) return 1;
    // Hold independently across paint dispatch, just as for MFPlay.
    if (auto gif = video.gif; gif && (m == WM_PAINT || m == WM_SIZE)) {
        if (m == WM_SIZE) {
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
        PAINTSTRUCT ps{};
        auto dc = BeginPaint(h, &ps);
        RECT bounds{};
        if (dc && GetClientRect(h, &bounds)) gif->paint(dc, bounds, ps.rcPaint);
        EndPaint(h, &ps);
        return 0;
    }
    if (m == WM_PAINT || m == WM_SIZE) {
        // BeginPaint and UpdateVideo may pump a focus change and retire this slot.
        // Hold the COM object independently. Never read the slot after dispatch.
        auto player = video.player;
        if (player) player->AddRef();
        PAINTSTRUCT ps{};
        if (m == WM_PAINT) BeginPaint(h, &ps);
        static thread_local bool updating = false;
        if (player && !updating && IsWindow(h) && IsWindowVisible(h)) {
            updating = true;
            player->UpdateVideo();
            updating = false;
        }
        if (m == WM_PAINT) EndPaint(h, &ps);
        if (player) player->Release();
        if (m == WM_PAINT || !IsWindow(h)) return 0;
    }
    if (m == WM_NCDESTROY) {
        if (video.child == h) video.child = nullptr;
        RemoveWindowSubclass(h, movieProc, 1);
    }
    return DefSubclassProc(h, m, wp, lp);
}
void cancelRewind(InlineVideo & video, HWND parent) {
    if (video.rewindTimer) KillTimer(parent, std::exchange(video.rewindTimer, 0u));
    video.probeAfter = 0;
}
void closeMovie(InlineVideo & v, HWND parent) {
    cancelRewind(v, parent);
    v.rewinding = false;
    bool wasBusy = v.busy;
    v.busy = true;
    if (v.origin < 3) KillTimer(parent, videoTimer);
    auto player = std::exchange(v.player, nullptr);
    v.gif.reset();
    if (std::exchange(v.scrubbing, false) && GetCapture() == parent) ReleaseCapture();
    v.barShown = false;
    v.duration = v.position = v.lastSeek = 0;
    v.track = {};
    v.tipShown = v.soundShown = false;
    auto tip = std::exchange(v.tip, nullptr);
    if (tip && IsWindow(tip)) DestroyWindow(tip);
    auto bar = std::exchange(v.bar, nullptr);
    if (bar && IsWindow(bar)) DestroyWindow(bar);
    auto sound = std::exchange(v.sound, nullptr);
    if (sound && IsWindow(sound)) DestroyWindow(sound);
    auto child = std::exchange(v.child, nullptr);
    v.regionCuts.clear();
    v.regionWidth = v.regionHeight = 0;
    v.regionDiameter = -1;
    v.soundReady = false;
    v.target = {};
    v.started = false;
    if (child && IsWindow(child)) RemoveWindowSubclass(child, movieProc, 1);
    if (player) {
        player->Shutdown();
        player->Release();
    }
    if (child && IsWindow(child)
       && GetParent(child) == parent
    ) DestroyWindow(child);
    v.busy = wasBusy;
    if (IsWindow(parent)) InvalidateRect(parent, nullptr, FALSE);
}
struct View;
struct LikeWrite {
    std::weak_ptr<View> owner;
    std::wstring path;
    U sequence = 0;
    bool add = false;
    std::optional<U> previous;
};
std::mutex likeWriteLock;
std::deque<LikeWrite> likeWrites;
bool acceptLikeWrites = false;
// The monitor queues geometry notifications. Only the surface UI thread
// changes the timer. A late WM_TIMER or refresh must never wake a parked tab.
struct SurfaceSchedule {
    static constexpr unsigned fallbackMs = 750;
    std::atomic<bool> pending{false}, armed{false};
    template<class Post> bool request(bool active, Post post) {
        if (!active || pending.exchange(true)) return false;
        if (post()) return true;
        pending = false;
        return false;
    }
    template<class Start> bool arm(bool active, Start start) {
        if (!active) return false;
        if (!armed.load()) armed = start(fallbackMs);
        return armed.load();
    }
    template<class Stop> void suspend(Stop stop) {
        if (armed.exchange(false)) stop();
        // Keep a posted refresh pending until it is consumed. If the tab
        // resumes first, that same message services the new active state.
    }
    bool tick(bool active) const { return active && armed.load(); }
};
template<class Parent>
bool surfaceGeometrySource(HWND changed, HWND content, HWND tab, HWND frame, Parent parent) {
    if (!changed || !content || !frame) return false;
    if (changed == frame || changed == tab || changed == content) return true;
    for (int i = 0; i < 64 && content && content != frame; ++i) {
        HWND next = parent(content);
        if (!next || next == content) break;
        if (next == changed) return true;
        content = next;
    }
    return false;
}
struct View : std::enable_shared_from_this<View> {
    int previewError = -1;
    Likes likes;
    struct PendingLike { U sequence; bool add; };
    std::map<std::wstring, PendingLike, LikeLess> pendingLikes;
    U likeSequence = 0;
    U likesSeen = likesVersion.load();
    LikesStamp savedLikesStamp;
    std::set<U> savedMissingSizes;
    void overlayPendingLikes(Likes& snapshot) const {
        for (const auto& [path, pending] : pendingLikes) {
            if (pending.add) snapshot.try_emplace(path, 0);
            else snapshot.erase(path);
        }
    }
    bool library = false, wantLibrary = false, toolsEnabled = false, likesError = false;
    int folderScroll = 0, toolsX = -1, toolsY = -1;
    struct FolderShape {
        U modified, bytes;
        Shape size;
        bool known;
        UINT gifFrames = 0;
    };
    std::unordered_map<std::wstring, FolderShape> folderShapes;
    std::wstring folderFocus, folderPivot;
    std::vector<std::pair<std::wstring, int>> folderAnchors;
    int folderTarget = 0;
    bool folderBottom = false;
    unsigned folderRoll = 0, libraryRoll = 0;
    RollHistory folderWidths, likedWidths;
    U fileOrder() const {
        U h = files.size() + 1;
        for (const auto & f:files) {
            for (wchar_t c:f.name) h = (h ^ U(c)) * 1099511628211ULL;
            h *= 1099511628211ULL;
        }
        return h;
    }
    std::vector<std::wstring> folderSelection;
    HWND heartWindow = nullptr, likesTip = nullptr;
    bool tipArmed = false;
    wchar_t tipText[192] {};
    bool movingTools = false, restoreDrop = false;
    RECT shownBar{}, shownHeart{};
    int lastBar = -1, lastHeart = -1;
    std::atomic<int> shownProgress{0};
    InlineVideo movie;
    // Child subclasses point into these nodes, so their addresses must stay stable.
    std::map<int, InlineVideo> parallel;
    std::map<int, std::wstring> tried;
    U lastLaunch = 0;
    bool updatingGroup = false, stopGroup = false, groupStopped = false;
    int groupFocus = -1;
    PreviewIntent intent;
    bool foregroundReady = false;
    unsigned opening = 0, reshuffle = 0;
    GrabPhysics motion;
    std::atomic<bool> parked{false};
    size_t reserved = 0;
    size_t budget() const {
        size_t full = size_t(options.mb) * 1024 * 1024;
        return full - std::min(reserved, full / 2);
    }
    // The single loader owns these. A signal while inactive stays pending.
    HANDLE notification = INVALID_HANDLE_VALUE;
    U rescanAt = 0, rescanFirst = 0;
    std::atomic<bool> needsWatchCheck{false};
    ~View() {
        if (notification != INVALID_HANDLE_VALUE) FindCloseChangeNotification(notification);
    }
    Folder host;
    std::mutex lock;
    Layout grid;
    std::vector<Photo> files;
    std::vector<Shape> sizes;
    std::atomic<bool> forgetMode{false};
    std::atomic<bool> closing{false}, dead{false}, reload{false}, rescan{false}, modal{false};
    // Accessed only from the surface UI thread, including nested modal pumps.
    U surfaceInvalidSince = 0, surfaceRaiseAt = 0; // surface UI thread only
    IFileDialog* activePicker = nullptr;
    PCWSTR activeMessageBox = nullptr;
    std::atomic<HWND> surface{nullptr};
    HWND input() const {
        return surface.load(); // never fall back to the native view
    }
    std::atomic<bool> sortChanged{false};
    Selection selection;
    std::vector<std::wstring> restoreSelection;
    Gesture gesture = Gesture::None;
    int fitted = -1, photoPress = -1;
    // Center offsets in image units preserve the viewed region on pane resize.
    double zoom = 1, panX = 0, panY = 0;
    bool panMoved = false, fullFit = false;
    // Prefix sums in display pixels, one interval per file in Explorer order.
    // The same boundaries drive hit testing, painting and decode scheduling.
    std::vector<int> filmEdges;
    double filmOffset = 0;
    int filmWidthFor(int width, int height) const {
        if (files.empty() || (!library && files.size() < 2) || width < px(144) || height < px(84)) return 0;
        return std::min({px(options.filmstripWidth), width / 5, std::max(px(40), height / 3)});
    }
    int filmWidth() const {
        return filmWidthFor(grid.width, grid.height);
    }
    bool hasFilm() const {
        return fitted >= 0 || library;
    }
    int filmInset() const {
        return hasFilm() ? viewportTop():0;
    }
    int filmRight() const {
        return grid.width - (library && fitted < 0 ? grid.rail:0);
    }
    int filmStart() const {
        return filmRight() - filmWidth();
    }
    int photoWidth() const {
        return grid.width - filmWidth();
    }
    int photoHeight() const {
        return std::max(1, grid.height - viewportTop());
    }
    int filmLimit() const {
        return filmEdges.empty() ? 0:std::max(0, filmEdges.back() - grid.height + filmInset());
    }
    int filmTop() const {
        return int(std::round(std::clamp(filmOffset, 0., double(filmLimit()))));
    }
    int filmAt(int y) const {
        if (filmEdges.empty() || !filmWidth() || y < filmInset() || y >= grid.height) return -1;
        int pos = filmTop() + y - filmInset();
        if (pos < 0) return -1;
        if (pos >= filmEdges.back()) return -1;
        return int(std::upper_bound(filmEdges.begin(), filmEdges.end(), pos) - filmEdges.begin()) - 1;
    }
    void centerFilm() {
        if (fitted < 0 || fitted + 1 >= int(filmEdges.size())) return;
        double middle = .5 * (filmEdges[fitted] + filmEdges[fitted + 1]);
        filmOffset = std::clamp(middle - (grid.height - filmInset()) * .5, 0., double(filmLimit()));
    }
    void buildFilm(bool center) {
        int width = filmWidth();
        if (!width) {
            filmEdges.clear();
            filmOffset = 0;
            return;
        }
        int top = filmAt(filmInset()), skip = top < 0 ? 0:filmTop() - filmEdges[top];
        int d = filmBase(), gap = px(3);
        filmEdges.resize(files.size() + 1);
        filmEdges[0] = 0;
        for (int i = 0; i < int(files.size()); ++i) {
            auto t = containPhoto(sizes[i], d, d * 2);
            filmEdges[i + 1] = filmEdges[i] + t.h + gap;
        }
        if (center || top < 0) centerFilm();
        else filmOffset = std::min(filmLimit(), std::min(filmEdges[top] + skip, filmEdges[top + 1] - 1));
    }
    void scrollFilm(int delta) {
        filmOffset = std::clamp(filmOffset - delta * filmWidth() / 120., 0., double(filmLimit()));
    }
    // The resting strip sets the viewport. Only painted thumbnails expand.
    int filmBase() const {
        return std::max(1, (filmWidth() - 2 * px(3)) * 24 / 29);
    }
    int lensExtra() const {
        return std::min(photoWidth(), (filmBase() * (options.filmstripZoom - 100) + 50) / 100);
    }
    int filmLeft() const {
        return filmStart() - lensExtra();
    }
    double lensY = 0, lensAmount = 0;
    int lensTarget = -1;
    bool lensTimer = false;
    void resetLens() {
        lensAmount = 0;
        lensTarget = -1;
    }
    bool stepLens() {
        if (!hasFilm() || !filmWidth()) {
            resetLens();
            return false;
        }
        if (lensTarget >= 0) {
            if (!lensAmount) lensY = lensTarget;
            lensY += (lensTarget - lensY) * .45;
            if (std::abs(lensY - lensTarget) < .5) lensY = lensTarget;
            lensAmount = std::min(1., lensAmount + .20);
            return lensAmount < 1 || lensY != lensTarget;
        }
        lensAmount = std::max(0., lensAmount - .16);
        return lensAmount > 0;
    }
    template<class F> void visitFilm(F fn) const {
        int first = filmAt(filmInset());
        if (first < 0) return;
        int offset = filmTop() - filmInset(), width = filmWidth(), pad = px(3), base = filmBase();
        int anchor = lensAmount > 0 ? filmAt(int(lensY)):-1;
        double fraction = 0;
        if (anchor >= 0) fraction = (lensY + offset - filmEdges[anchor]) / (filmEdges[anchor + 1] - filmEdges[anchor]);
        auto extra = [&](int i) {
            if (anchor < 0 || std::abs(i - anchor) > 2) return 0;
            double d = (i - anchor + .5 - fraction) / 2.5;
            double falloff = 1 - d * d;
            return int(std::round(lensExtra() * lensAmount * falloff * falloff));
        };
        auto height = [&](int i) {
            int h = filmEdges[i + 1] - filmEdges[i] - pad;
            return h + int(std::round(double(h) * extra(i) / base));
        };
        // Keep the content beneath the lens stationary as its neighbors expand.
        int y = filmEdges[first] - offset;
        if (anchor >= 0) {
            y = int(std::round(lensY - fraction * (height(anchor) + pad)));
            for (int i = anchor - 1; i >= first; --i) y -= height(i) + pad;
        }
        for (int i = first; i < int(files.size()) && y < grid.height; ++i) {
            int h = height(i);
            if (y + pad / 2 + h > 0) {
                auto t = containPhoto(sizes[i], base, filmEdges[i + 1] - filmEdges[i] - pad);
                t.w = std::max(1, int(std::round(t.w * (1. + double(extra(i)) / base))));
                t.h = h;
                t.x = filmStart() + (width - t.w - extra(i)) / 2;
                t.y = y + pad / 2;
                if (t.y < grid.height) fn(i, t);
            }
            y += h + pad;
        }
    }
    int filmHit(int y) const {
        if (y < filmInset() || y >= grid.height) return -1;
        if (!lensAmount) return filmAt(y);
        int hit = -1;
        visitFilm([&](int i, Tile t) {
            if (y >= t.y - px(3) / 2 && y < t.y + t.h + px(3) - px(3) / 2) hit = i;
        });
        return hit;
    }
    bool overFilm(int x, int y) const {
        if (!hasFilm() || !filmWidth() || x >= filmRight() || y < filmInset() || y >= grid.height) return false;
        if (x >= filmStart()) return true;
        if (!lensAmount || x < filmLeft()) return false;
        bool hit = false;
        visitFilm([&](int, Tile t) {
            if (x >= t.x && x < t.x + t.w && y >= t.y && y < t.y + t.h) hit = true;
        });
        return hit;
    }
    bool wheelZoomed = false;
    void fitPhoto() {
        wheelZoomed = false;
        fullFit = true;
        zoom = 1.;
        panX = panY = 0;
    }
    void browsePhoto(int index, bool follow) {
        if (index < 0 || index >= int(files.size())) return;
        if (fitted != index) {
            bool keepFit = fullFit;
            showPhoto(index);
            if (keepFit) fitPhoto();
        }
        if (follow) centerFilm();
    }
    Shape photoShape() const {
        if (auto & b = files[fitted].image; b && !files[fitted].originalSize) return {b->w, b->h};
        return sizes[fitted];
    }
    void openPhoto(int id) {
        resetLens();
        showPhoto(id);
        buildFilm(true);
    }
    void showPhoto(int id) {
        wheelZoomed = false;
        fullFit = false;
        fitted = id;
        panX = panY = 0;
        panMoved = false;
        if (files[id].playable()) {
            zoom = 1.;
            return;
        }
        auto shape = photoShape();
        auto full = containPhoto(shape, photoWidth(), photoHeight());
        auto tile = id < int(grid.tiles.size()) ? grid.tiles[id] : Tile{0, 0, px(target), px(target)};
        auto thumb = containPhoto(shape, tile.w, tile.h);
        zoom = std::clamp(.5 + .5 * std::max(thumb.w, thumb.h) / std::max(full.w, full.h), .70, .96);
    }
    struct PhotoRect {
        double x, y, w, h;
    };
    PhotoRect photoRect() const {
        auto s = photoShape();
        if (s.w <= 0 || s.h <= 0) s = {1, 1};
        double scale = zoom * std::min(double(photoWidth()) / s.w, double(photoHeight()) / s.h);
        double w = std::max(1., s.w * scale), h = std::max(1., s.h * scale);
        auto edge = [&](double offset, double size, int room) {
            double visible = std::min({double(px(32)), room * .5, size * .5});
            return std::clamp((room - size) * .5 + offset * size, visible - size, room - visible);
        };
        return {edge(panX, w, photoWidth()), viewportTop() + edge(panY, h, photoHeight()), w, h};
    }
    Tile fittedTile() const {
        auto r = photoRect();
        return {int(std::round(r.x)), int(std::round(r.y)), int(std::round(r.w)), int(std::round(r.h))};
    }
    void positionPhoto(double x, double y) {
        auto r = photoRect();
        panX = (x - (photoWidth() - r.w) * .5) / r.w;
        panY = (y - viewportTop() - (photoHeight() - r.h) * .5) / r.h;
        // Discard overshoot so reversing a drag responds immediately.
        r = photoRect();
        panX = (r.x - (photoWidth() - r.w) * .5) / r.w;
        panY = (r.y - viewportTop() - (photoHeight() - r.h) * .5) / r.h;
    }
    void zoomPhoto(int x, int y, int delta) {
        auto old = photoRect();
        double next = std::clamp(zoom * std::exp2(delta / 960.), .125, 8.);
        if (next == zoom) return;
        wheelZoomed = true;
        zoom = next;
        auto r = photoRect();
        double ax = std::clamp(double(x), old.x, old.x + old.w);
        double ay = std::clamp(double(y), old.y, old.y + old.h);
        positionPhoto(ax - (ax - old.x) * r.w / old.w, ay - (ay - old.y) * r.h / old.h);
        lastInput = clockMs();
    }
    void dragPhoto(int x, int y) {
        int dx = x - startX, dy = y - startY;
        if (!panMoved && std::max(std::abs(dx), std::abs(dy)) < px(4)) return;
        panMoved = true;
        startX = x;
        startY = y;
        auto r = photoRect();
        positionPhoto(r.x + dx, r.y + dy);
    }
    int startX = 0, startY = 0, collapse = -1, marqueeY = 0;
    int marqueeX = 0, marqueeEndY = 0;
    std::set<int> marqueeBase;
    U lastInput = 0;
    bool oleReady = false, dropReady = false; // owner UI thread only
    SurfaceSchedule surfaceSchedule;
    bool surfaceDestroying = false; // own window lifecycle, owner UI thread only
    HWND overlayOwner = nullptr, nativePane = nullptr; // immutable after creation on owner UI thread
    std::map<int, std::unique_ptr<RenderTile>> renderCache;
    size_t renderBytes = 0;
    U renderTick = 0;
    HDC back = nullptr;
    HBITMAP buffer = nullptr;
    HGDIOBJ oldBuffer = nullptr;
    int bufferW = 0, bufferH = 0;
    Options options;
    int restoreIndex = -1, restoreOffset = 0, restoreScroll = 0;
    bool restoring = false;
    int target = options.thumbnail, grab = -1, action = 0;
    bool geometryPending = false;
    U geometrySince = 0;
    U geometryInterval() const {
        return files.size() > 6000 ? 1500 : files.size() >= 3000 ? 750 : 220;
    }
    int headers = 0, errors = 0, loaded = 0, cached = 0, drawn = 0, wheels = 0, paints = 0, clicks = 0;
    int hoverX = -1, hoverY = -1;
    U tick = 0;
    size_t bytes = 0;
    bool listed = false, capped = false, scanError = false;
    int px(int n) const {
        return (n * std::clamp(int(host.dpi), 72, 384) + 48) / 96;
    }
    int barHeight() const {
        return toolsEnabled ? px(28):0;
    }
    int viewportTop() const {
        return fitted >= 0 ? std::min(barHeight(), std::max(0, grid.height - 1)):barHeight();
    }
    int themeOverride = 0;
    bool paintedDark = false;
    void toggleTheme() {
        bool dark = themeOverride ? themeOverride == 2:paintedDark;
        themeOverride = dark ? 1:2;
    }
    bool hasThemeButton() const {
        return barWidth() > px(fitted >= 0 ? 70:102);
    }
    int barWidth() const {
        return grid.width - (fitted < 0 && grid.maximum() ? grid.rail:0);
    }
    RECT headerRect() const {
        return {0, 0, std::max(0, barWidth()), std::min(grid.height, viewportTop())};
    }
    int headerCode(int progress) const {
        return (toolAt(toolsX, toolsY) & 3) | (wantLibrary ? 4:0) | (likesError ? 16:0) | (progress << 5);
    }
    RECT toolBox(int which) const {
        if (which == 2 && fitted >= 0) return {}; // No reroll in the enlarged viewer.
        int right = barWidth() - px(5) - (which == 1 ? 0:px(which == 2 && hasThemeButton() ? 64:32));
        return {right - px(30), px(1), right, px(27)};
    }
    static bool within(RECT r, int x, int y) {
        return x >= r.left && x < r.right && y >= r.top && y < r.bottom;
    }
    int toolAt(int x, int y) const {
        if (!within(headerRect(), x, y)) return 0;
        if (barWidth() <= px(70)) return 4;
        return within(toolBox(1), x, y) ? 1:within(toolBox(2), x, y) ? 2:
            hasThemeButton() && within(toolBox(3), x, y) ? 3:4;
    }
    int galleryHit(int x, int y) const {
        return y < viewportTop() ?-1:grid.hit(x, y);
    }
    int heartAt(int x, int y, RECT & r) const {
        if (!toolsEnabled || gesture != Gesture::None || library != wantLibrary ||
           x < 0 || y < 0 || x >= grid.width || y >= grid.height || toolAt(x, y)) return -1;
        if (overFilm(x, y)) return -1;
        int i = fitted >= 0 ? fitted:galleryHit(x, y);
        if (i < 0 || i >= int(files.size())) return -1;
        Tile t = fitted >= 0 ? fittedTile():grid.tiles[i];
        if (fitted < 0) t.y -= grid.scroll;
        int right = std::min(t.x + t.w, fitted < 0 ? barWidth():photoWidth());
        int top = std::max(t.y, viewportTop());
        int bottom = std::min(t.y + t.h, grid.height);
        if (x < t.x || x >= right || y < top || y >= bottom) return -1;
        int gap = px(5), d = std::min({px(24), right - std::max(t.x, 0) - 2 * gap, bottom - top - 2 * gap});
        if (d < px(13)) return -1;
        r = {right - gap - d, top + gap, right - gap, top + gap + d};
        if (overFilm(r.right - 1, r.top + d / 2)) return -1;
        return i;
    }
    bool viewerTarget(std::wstring & parent, std::vector<std::wstring>& names) const {
        if (fitted < 0 || fitted >= int(files.size()) || library != wantLibrary) return false;
        if (library) return libraryTarget(parent, names);
        parent = host.path;
        names = {files[fitted].name};
        return !names[0].empty() && !absoluteMedia(names[0]);
    }
    bool libraryTarget(std::wstring & parent, std::vector<std::wstring>& names) const {
        if (!library || !wantLibrary) return false;
        int id = fitted >= 0 ? fitted:selection.focus;
        if (id < 0 || id >= int(files.size()) || (fitted < 0 && !selection.contains(id))) return false;
        auto & path = files[id].name;
        if (!absoluteMedia(path)) return false;
        auto slash = path.find_last_of(L'\\');
        parent = path.substr(0, slash == 2 ? 3:slash);
        names = {leafName(path)};
        return !names.front().empty();
    }
    bool virtualRows() const {
        return library || wantLibrary;
    }
    void reroll() {
        auto & records = library ? likedWidths:folderWidths;
        if (grid.tiles.size() != sizes.size() || sizes.empty()) return;
        records.remember(fileOrder(), grid.tiles, options.history);
        ++reshuffle;
        rebuild();
        lastInput = clockMs();
    }
    void switchLibrary() {
        // Leave the enlarged view before switching to the other collection.
        if (fitted >= 0) {
            fitted = -1;
            photoPress = -1;
            resetLens();
        }
        wantLibrary = !wantLibrary;
        motion.stop();
        rescan = true;
        signalLoader();
        action = 0;
        toolsX = toolsY = -1;
        if (!library && wantLibrary) {
            folderScroll = grid.scroll;
            folderBottom = folderScroll > 0 && folderScroll == grid.maximum();
            folderTarget = target;
            folderAnchors.clear();
            grid.visit(0, [&](int i, const Tile & t) {
                if (i < int(files.size()) && t.y + t.h > grid.scroll + barHeight())
                    folderAnchors.emplace_back(files[i].name, t.y - grid.scroll);
            });
            std::stable_sort(folderAnchors.begin(), folderAnchors.end(), [&](const auto & a, const auto & b) {
                return std::abs(a.second - barHeight()) < std::abs(b.second - barHeight());
            });
        }
    }
    bool toggleLike(int id) {
        if (id < 0 || id >= int(files.size()) || library != wantLibrary) return false;
        auto path = mediaPath(host.path, files[id].name);
        bool add = !likes.contains(path);
        std::lock_guard guard(likeWriteLock);
        if (!acceptLikeWrites || likeWrites.size() >= 4096) {
            likesError = true;
            return false;
        }
        auto owner = weak_from_this();
        if (owner.expired()) { likesError = true; return false; }
        U sequence = ++likeSequence;
        auto existing = likes.find(path);
        std::optional<U> previous;
        if (existing != likes.end()) previous = existing->second;
        likeWrites.push_back({owner, path, sequence, add, previous});
        pendingLikes[path] = {sequence, add};
        if (add) likes[path] = 0;
        else likes.erase(path);
        likesError = false;
        signalLoader();
        return true;
    }
    // View::lock serializes geometry requests. The loader solves each snapshot.
    bool layoutPending = false;
    int requestedWidth = 0, requestedHeight = 0;
    std::atomic<U> layoutEpoch{0};
    bool deferredSeek = false, deferredBottom = false;
    int deferredIndex = -1, deferredOffset = 0, deferredScroll = 0;
    struct LayoutJob {
        Layout result;
        std::vector<Shape> sizes;
        std::vector<int> original;
        RollHistory history;
        U epoch = 0, seed = 0, key = 0;
        int paneWidth = 0, width = 0, height = 0;
        int target = 0, gap = 0, caption = 0, scrollbar = 0, vertical = 0;
        int left = 0, right = 0, top = 0, bottom = 0, offset = 0;
        int depth = 0, columns = 0, strength = 0;
        bool solve(const std::atomic<U>* generation = nullptr,
                   const std::atomic<bool>* closing = nullptr,
                   const std::atomic<bool>* parked = nullptr) {
            auto canceled = [&] {
                return (generation && generation->load() != epoch) ||
                    (closing && closing->load()) || (parked && parked->load());
            };
            auto fit = [&](Layout& g, int gutter) {
                if (canceled()) return false;
                g.build(sizes, width, height, target, gap, caption, gutter,
                        vertical, left, right, top, bottom, offset, depth,
                        seed, history, original, columns, strength, g.recipeKey == key,
                        generation, epoch, closing, parked);
                if (canceled()) return false;
                g.recipeKey = key;
                return true;
            };
            bool withoutRail = result.recipeKey == key && !result.rail && !sizes.empty();
            if (!fit(result, withoutRail ? 0 : scrollbar)) return false;
            if (withoutRail && result.maximum() && !fit(result, scrollbar)) return false;
            if (!result.maximum() && result.rail && !sizes.empty()) {
                Layout full = result;
                if (!fit(full, 0)) return false;
                if (!full.maximum()) result = std::move(full);
            }
            result.width = paneWidth;
            return !canceled();
        }
    };
    LayoutJob snapshotLayout(int w, int h) const {
        LayoutJob job;
        job.result = grid;
        job.sizes = sizes;
        job.original.resize(sizes.size());
        for (size_t i = 0; i < sizes.size(); ++i)
            if (i >= files.size() || files[i].originalSize) job.original[i] = sizes[i].w;
        job.history = library ? likedWidths : folderWidths;
        job.epoch = layoutEpoch.load();
        job.seed = (U(opening) << 32) | reshuffle;
        for (auto c : host.path) job.seed = job.seed * 1099511628211ULL + unsigned(c);
        job.key = job.seed ^ fileOrder();
        for (int v : {int(library), px(target), px(options.hgap), px(options.vgap), px(options.left), px(options.right),
                     px(options.top), px(options.bottom), barHeight(), int(options.captions),
                     options.offset, options.history, options.columns, options.strength})
            job.key = (job.key ^ U(v)) * 1099511628211ULL;
        job.paneWidth = w;
        job.width = w - (library ? filmWidthFor(w, h) : 0);
        job.height = h;
        job.target = px(target);
        job.gap = px(options.hgap);
        job.caption = options.captions ? px(23) : 0;
        job.scrollbar = px(16);
        job.vertical = px(options.vgap);
        job.left = px(options.left);
        job.right = px(options.right);
        job.top = px(options.top) + barHeight();
        job.bottom = px(options.bottom);
        job.offset = options.offset;
        job.depth = options.history;
        job.columns = options.columns;
        job.strength = options.strength;
        return job;
    }
    void installLayout(LayoutJob&& job, bool latestScroll) {
        bool resized = grid.width != job.paneWidth || grid.height != job.height;
        int keep = grid.anchor();
        int oldScroll = grid.scroll;
        int relative = keep < 0 ? 0 : grid.tiles[keep].y - oldScroll;
        bool atEnd = grid.maximum() > 0 && oldScroll == grid.maximum();
        grid = std::move(job.result);
        if (latestScroll && !deferredSeek && !grid.tiles.empty()) {
            grid.seek(atEnd ? grid.maximum() : oldScroll == 0 ? 0 :
                keep >= 0 && keep < int(grid.tiles.size()) ? grid.tiles[keep].y - relative : oldScroll);
        }
        if (deferredSeek) {
            grid.seek(deferredBottom ? grid.maximum() :
                deferredIndex >= 0 && deferredIndex < int(grid.tiles.size()) ?
                    grid.tiles[deferredIndex].y - deferredOffset : deferredScroll);
            deferredSeek = false;
        }
        if (restoring && restoreIndex >= 0 && restoreIndex < int(grid.tiles.size()))
            grid.seek(grid.tiles[restoreIndex].y - restoreOffset);
        if (hasFilm()) buildFilm(resized);
        if (restoring && headers == int(files.size())) {
            if (restoreIndex < 0 || restoreIndex >= int(grid.tiles.size())) grid.seek(restoreScroll);
            restoring = false;
        }
        layoutPending = false;
    }
    void layout(int w, int h) {
        if (w <= 0 || h <= 0) return;
        requestedWidth = w;
        requestedHeight = h;
        geometryPending = false;
        ++layoutEpoch;
        layoutPending = true;
        signalLoader();
        // Initial dimensions are needed before the first roster arrives.
        if (grid.tiles.empty()) {
            grid.width = w;
            grid.height = h;
        }
    }
    void rebuild() {
        layout(requestedWidth ? requestedWidth : grid.width,
               requestedHeight ? requestedHeight : grid.height);
    }
    // A changed file roster must never be indexed with old tiles. A same-roster
    // resize, reflow or reroll keeps painting the published geometry.
    void retireRosterLayout() {
        grid = {};
        grid.width = requestedWidth;
        grid.height = requestedHeight;
        filmEdges.clear();
        ++layoutEpoch;
    }
    void deferViewport(int index, int offset, int scroll, bool bottom = false) {
        deferredSeek = true;
        deferredBottom = bottom;
        deferredIndex = index;
        deferredOffset = offset;
        deferredScroll = scroll;
    }
    bool processLayout() {
        std::optional<LayoutJob> job;
        {
            std::lock_guard guard(lock);
            if (!layoutPending || closing || parked ||
                modal || gesture != Gesture::None) return false;
            job.emplace(snapshotLayout(requestedWidth, requestedHeight));
        }
        // No gallery mutex or Explorer API is held/called during the search.
        bool solved = job->solve(&layoutEpoch, &closing, &parked);
        {
            std::lock_guard guard(lock);
            if (!solved || job->epoch != layoutEpoch.load() || closing || parked ||
                modal || gesture != Gesture::None) return false;
            installLayout(std::move(*job), true);
        }
        return true;
    }
    void trim(size_t budget) {
        if (bytes <= budget && cached <= 512) return;
        std::vector<Photo*> order;
        order.reserve(size_t(std::max(0, cached)));
        for (auto & f:files) if (f.image) order.push_back(&f);
        std::sort(order.begin(), order.end(), [](auto a, auto b) {
            return a->stamp < b->stamp;
        });
        for (auto oldest:order) {
            if (bytes <= budget && cached <= 512) break;
            bytes -= oldest->image->bytes();
            oldest->image.reset();
            oldest->requestedSide = 0;
            --cached;
        }
    }
    void keepViewport() {
        // Retain decoded pixels only for visible tiles. No second decode queue.
        bytes = 0;
        cached = 0;
        for (size_t i = 0; i < files.size(); ++i) {
            auto & p = files[i];
            if (!p.image) continue;
            if (i < grid.tiles.size()) {
                auto & t = grid.tiles[i];
                if (int(i) == fitted || (t.y + t.h + grid.label > grid.scroll && t.y < grid.scroll + grid.height)) {
                    bytes += p.image->bytes();
                    ++cached;
                    continue;
                }
            }
            p.image.reset();
            p.requestedSide = 0;
        }
    }
    void apply(Options next) {
        bool resolution = options.quality != next.quality || options.adaptive != next.adaptive;
        if (options.thumbnail != next.thumbnail) folderTarget = target = next.thumbnail;
        bool reflow = options.thumbnail != next.thumbnail || options.columns != next.columns || options.strength != next.strength || options.history != next.history || options.offset != next.offset ||
            options.hgap != next.hgap || options.vgap != next.vgap || options.left != next.left ||
            options.right != next.right || options.top != next.top || options.bottom != next.bottom || options.captions != next.captions;
        if (options.showVideos != next.showVideos) rescan = true;
        if (next.scrollMode != options.scrollMode) motion.stop();
        if (!next.hoverNames || next.captions) hoverX = hoverY = -1;
        bool resizeFilm = options.filmstripWidth != next.filmstripWidth;
        if (resizeFilm || options.filmstripZoom != next.filmstripZoom) resetLens();
        if (options.background != next.background || options.custom != next.custom) themeOverride = 0;
        options = next;
        if (resizeFilm && library) reflow = true;
        else if (resizeFilm && fitted >= 0) buildFilm(true);
        if (resolution) for (auto & f:files) {
            f.requestedSide = 0;
            f.failed = false;
        }
        trim(budget());
        if (reflow) rebuild();
    }
    void queue(int i, int what) {
        if (i >= 0 && i < int(files.size())) {
            action = what;
            requestName = files[i].name;
            signalMonitor();
        }
    }
    std::wstring requestName;
    std::vector<std::wstring> selectedNames() const {
        std::vector<std::wstring> names;
        names.reserve(selection.items.size());
        for (int i:selection.items) if (i >= 0 && i < int(files.size())) names.push_back(files[i].name);
        return names;
    }
    void cancelGesture() {
        if (gesture == Gesture::Middle) motion.stop();
        gesture = Gesture::None;
        photoPress = -1;
        grab = -1;
        collapse = -1;
        marqueeBase.clear();
    }
    void marquee(int x, int y) {
        marqueeX = x;
        marqueeEndY = y + grid.scroll;
        int left = std::min(startX, x), right = std::max(startX, x);
        int top = std::min(marqueeY, marqueeEndY), bottom = std::max(marqueeY, marqueeEndY);
        selection.items = marqueeBase;
        for (int c = 0; c < grid.cols; ++c) {
            auto & lane = grid.lanes[c];
            for (int j = grid.first(c, top); j < int(lane.size()); ++j) {
                int i = lane[j];
                const auto & t = grid.tiles[i];
                if (t.y > bottom) break;
                if (t.x <= right && t.x + t.w >= left && t.y + t.h + grid.label >= top) selection.items.insert(i);
            }
        }
        selection.focus = selection.items.empty() ?-1:*selection.items.begin();
    }
};
using Session = std::shared_ptr<View>;
bool processLikeWrite() {
    LikeWrite write;
    {
        std::lock_guard guard(likeWriteLock);
        if (likeWrites.empty()) return false;
        write = std::move(likeWrites.front());
        likeWrites.pop_front();
    }
    U when = 0;
    bool ok = false;
    try {
        ok = storeLike(write.path, write.add, when);
    } catch (...) {
        Wh_Log(L"Likes write interrupted by an exception");
    }
    if (ok) {
        ++likesVersion;
        signalTracker();
    }
    if (auto owner = write.owner.lock()) {
        {
            std::lock_guard guard(owner->lock);
            auto it = owner->pendingLikes.find(write.path);
            if (it != owner->pendingLikes.end() && it->second.sequence == write.sequence) {
                owner->pendingLikes.erase(it);
                if (ok) {
                    if (write.add) owner->likes[write.path] = when;
                    else owner->likes.erase(write.path);
                } else {
                    if (write.previous) owner->likes[write.path] = *write.previous;
                    else owner->likes.erase(write.path);
                    owner->likesSeen = 0; // Reconcile from the actual store.
                }
                owner->likesError = !ok;
            }
        }
        if (!owner->closing && !owner->parked)
            if (auto h = owner->input()) InvalidateRect(h, nullptr, FALSE);
    }
    if (!ok) Wh_Log(L"Likes write failed; persisted data was retained");
    return true;
}
std::mutex sessionLock;
Session current;
// Only the monitor changes this list. Subclass callbacks look up their own
// parent/child window under sessionLock, including during teardown.
std::vector<Session> recent;
Session windowSession(HWND h) {
    if (!h) return {};
    std::lock_guard guard(sessionLock);
    auto matches = [&](Session const & v) {
        return v && v->surface.load() == h;
    };
    if (matches(current)) return current;
    for (auto & v:recent) if (matches(v)) return v;
    return {};
}
Session nativeSession(HWND h) {
    if (!h) return {};
    std::lock_guard guard(sessionLock);
    if (current && current->host.content == h) return current;
    for (auto & v:recent) if (v->host.content == h) return v;
    return {};
}
Session recentTab(HWND tab) {
    std::lock_guard guard(sessionLock);
    for (auto & v:recent) if (v->host.tab == tab) return v;
    return {};
}
void makeRecent(Session const & s) {
    std::lock_guard guard(sessionLock);
    recent.push_back(s);
    current.reset();
}
void reactivate(Session const & s) {
    std::lock_guard guard(sessionLock);
    std::erase(recent, s);
    current = s;
    s->needsWatchCheck = true;
    s->parked = false;
    signalLoader();
}
void withdraw(Session const & s) {
    std::lock_guard guard(sessionLock);
    std::erase(recent, s);
    if (current == s) current.reset();
}
Session session() {
    std::lock_guard guard(sessionLock);
    return current;
}
void publish(Session s) {
    std::lock_guard guard(sessionLock);
    current = std::move(s);
    signalLoader();
}
bool permitted(DWORD attr) {
    return attr != INVALID_FILE_ATTRIBUTES && !(attr & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM |
           FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_OFFLINE));
}
bool gifName(const wchar_t * name) {
    auto dot = wcsrchr(name, L'.');
    return dot && !_wcsicmp(dot, L".gif");
}
bool imageName(const wchar_t * name) {
    auto dot = wcsrchr(name, L'.');
    if (!dot) return false;
    for (auto ext:{L".jpg", L".jpeg", L".jfif", L".png", L".webp", L".avif", L".heic", L".heif",
                  L".gif", L".bmp", L".tiff", L".tif", L".jxl"}) if (!_wcsicmp(dot, ext)) return true;
    return false;
}
bool videoName(const wchar_t * name) {
    auto dot = wcsrchr(name, L'.');
    if (!dot) return false;
    for (auto ext:{L".mp4", L".m4v", L".mov", L".mkv", L".webm", L".avi", L".wmv",
                  L".mpg", L".mpeg", L".mpe", L".mpv", L".m2v", L".m2ts", L".mts",
                  L".3gp", L".3g2", L".flv", L".ogv", L".vob", L".asf", L".mxf"})
        if (!_wcsicmp(dot, ext)) return true;
    return false;
}
bool mediaName(const wchar_t * name, bool showVideos) {
    return imageName(name) || (showVideos && videoName(name));
}
// Shell items keep their display paths. Only native file I/O gets the
// extended-length prefix. Normalize the duplicate separator at drive roots.
std::wstring ioName(const std::wstring & path) {
    if (path.size() < 248 || path[1] != L':' || path[2] != L'\\') return path;
    std::wstring name = L"\\\\?\\";
    name.reserve(path.size() + 4);
    for (wchar_t c:path) if (c != L'\\' || name.back() != L'\\') name += c;
    return name;
}
struct ImageInput {
    HANDLE file = INVALID_HANDLE_VALUE;
    ~ImageInput() {
        if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
    }
    bool open(IWICImagingFactory * wic, const std::wstring & path, Ref<IWICBitmapDecoder>& decoder) {
        if (!wic) return false;
        auto native = ioName(path);
        if (SUCCEEDED(wic->CreateDecoderFromFilename(native.c_str(), nullptr, GENERIC_READ,
            WICDecodeMetadataCacheOnDemand, &decoder.p)) && decoder.p) return true;
        if (decoder.p) {
            decoder.p->Release();
            decoder.p = nullptr;
        }
        // Some filename loaders reject a valid extended path. Keep the
        // read-only handle alive until all lazily decoded frames are released.
        if (native != path) {
            file = CreateFileW(native.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                             nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (file != INVALID_HANDLE_VALUE)
                return SUCCEEDED(wic->CreateDecoderFromFileHandle(reinterpret_cast<ULONG_PTR>(file),
                        nullptr, WICDecodeMetadataCacheOnDemand, &decoder.p)) && decoder.p;
        }
        return false;
    }
};
struct Search {
    HANDLE h;
    ~Search() {
        if (h != INVALID_HANDLE_VALUE) FindClose(h);
    }
};
bool hasMedia(const std::wstring & path, bool showVideos) {
    WIN32_FIND_DATAW data{};
    Search q{FindFirstFileW(ioName(path + L"\\*").c_str(), &data)};
    if (q.h == INVALID_HANDLE_VALUE) return false;
    do {
        if (stopped()) return false;
        if (permitted(data.dwFileAttributes) && mediaName(data.cFileName, showVideos)) return true;
    } while (FindNextFileW(q.h, &data));
    return false;
}
using Order = std::unordered_map<std::wstring, size_t>;
bool reuseNameOrder(const std::vector<Photo>& prior, const std::vector<Photo>& fresh, Order& order) {
    if (prior.size() != fresh.size()) return false;
    Order found;
    found.reserve(prior.size());
    for (size_t i = 0; i < prior.size(); ++i)
        if (!found.emplace(prior[i].name, i).second) return false;
    if (std::any_of(fresh.begin(), fresh.end(), [&](const Photo& file) { return !found.contains(file.name); })) return false;
    order.swap(found);
    return true;
}
void orderImages(std::vector<Photo>& files, const Order & order) {
    auto rank = [&](const std::wstring & name) {
        auto it = order.find(name);
        return it == order.end() ? size_t(-1):it->second;
    };
    std::sort(files.begin(), files.end(), [&](const Photo & a, const Photo & b) {
        auto x = rank(a.name), y = rank(b.name);
        return x == y ? StrCmpLogicalW(a.name.c_str(), b.name.c_str()) < 0:x < y;
    });
}
// Read view order on the loader's COM apartment, only on initial load,
// directory refresh or a changed native sort/group specification.
bool explorerOrder(const Folder & host, Order & out) {
    Folder f;
    Ref<IShellView> view;
    Ref<IFolderView> folder;
    if (folderOf(host.frame, f, nullptr, &view) || f.tab != host.tab || f.content != host.content ||
       _wcsicmp(f.path.c_str(), host.path.c_str()) || !view.p ||
       FAILED(view->QueryInterface(IID_PPV_ARGS(&folder.p))) || !folder.p) return false;
    Ref<IFolderView2> indexed;
    int count = 0;
    if (SUCCEEDED(folder->QueryInterface(IID_PPV_ARGS(&indexed.p))) && indexed.p &&
       SUCCEEDED(indexed->ItemCount(SVGIO_ALLVIEW, &count)) && count > 0 && count <= 250000) {
        for (int i = 0; i < count; ++i) {
            if (i % 128 == 0) {
                pumpShell();
                if (stopped() || activeTab(host.frame) != host.tab) return false;
            }
            Ref<IShellItem> item;
            PWSTR path = nullptr;
            if (SUCCEEDED(indexed->GetItem(i, IID_PPV_ARGS(&item.p))) && item.p &&
               SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path)
                out.emplace(PathFindFileNameW(path), size_t(i));
            CoTaskMemFree(path);
        }
        if (!out.empty()) return activeTab(host.frame) == host.tab;
    }
    Ref<IEnumIDList> rows;
    Ref<IShellFolder> shell;
    if (FAILED(folder->GetFolder(IID_PPV_ARGS(&shell.p))) || !shell.p ||
       FAILED(folder->Items(SVGIO_ALLVIEW | SVGIO_FLAG_VIEWORDER, IID_PPV_ARGS(&rows.p))) || !rows.p) return false;
    size_t index = 0;
    while (!stopped()) {
        PITEMID_CHILD ids[64] {};
        ULONG n = 0;
        HRESULT hr = rows->Next(64, ids, &n);
        for (ULONG i = 0; i < n; ++i) {
            STRRET value{};
            wchar_t name[1024] {};
            if (ids[i] && SUCCEEDED(shell->GetDisplayNameOf(ids[i], SHGDN_FORPARSING | SHGDN_INFOLDER, &value)) &&
               SUCCEEDED(StrRetToBufW(&value, ids[i], name, 1024)) && name[0])
                out.emplace(PathFindFileNameW(name), index);
            CoTaskMemFree(ids[i]);
            ++index;
        }
        if (FAILED(hr)) return false;
        if (hr == S_FALSE || !n) break;
        if (index > 250000 || activeTab(host.frame) != host.tab) return false;
    }
    return !stopped() && !out.empty() && activeTab(host.frame) == host.tab;
}
bool fallbackOrder(std::vector<Photo>& files, std::wstring key) {
    if (key.starts_with(L"prop:")) key.erase(0, 5);
    key = key.substr(0, key.find_first_of(L";|"));
    bool desc = key.starts_with(L"-");
    if (desc || key.starts_with(L"+")) key.erase(0, 1);
    bool size = key == L"System.Size", date = key == L"System.DateModified";
    if (!size && !date && key != L"System.ItemNameDisplay" && key != L"System.FileName") return false;
    std::sort(files.begin(), files.end(), [&](const Photo & a, const Photo & b) {
        U x = size ? a.fileSize:a.modified, y = size ? b.fileSize:b.modified;
        if ((size || date) && x != y) return desc ? x > y:x < y;
        int n = StrCmpLogicalW(a.name.c_str(), b.name.c_str());
        return desc && !size && !date ? n > 0:n < 0;
    });
    return true;
}
Shape dimensions(IWICImagingFactory*, const std::wstring&, UINT * gifFrames = nullptr);
Shape videoSize(const std::wstring&);
// No directory traversal. The only possible destinations are Shell events
// and same-size media already enumerated by a normal gallery folder visit.
using CandidateMap = std::map<std::wstring, U, LikeLess>;
// Only the tracking thread writes this. 0 means idle, 1..100 mean 0..99%.
std::atomic<int> fingerprintBar{0};
struct FingerprintBatch {
    size_t count, completed = 0;
    explicit FingerprintBatch(size_t n):count(n) {
        if (count) update(0, 1);
    }
    void update(U bytes, U total) const {
        if (!count || !total) return;
        double fraction = std::min(1.0, double(bytes) / double(total));
        int code = 1 + std::min(99, int(100.0 * (double(completed) + fraction) / double(count)));
        if (fingerprintBar.load() != code) fingerprintBar.store(code);
    }
    ~FingerprintBatch() {
        fingerprintBar.store(0);
    }
};
std::mutex candidateLock;
CandidateMap folderCandidates;
struct HashState {
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    ~HashState() {
        if (hash) BCryptDestroyHash(hash);
        if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    }
};
bool fileStats(HANDLE file, LikeRecord & row) {
    BY_HANDLE_FILE_INFORMATION info{};
    if (!GetFileInformationByHandle(file, &info) || !permitted(info.dwFileAttributes)) return false;
    row = fileIdentity(file);
    row.size = (U(info.nFileSizeHigh) << 32) | info.nFileSizeLow;
    row.modified = (U(info.ftLastWriteTime.dwHighDateTime) << 32) | info.ftLastWriteTime.dwLowDateTime;
    return row.index && row.size;
}
bool fingerprint(const std::wstring & path, LikeRecord & result, const LikeRecord * prior = nullptr, const FingerprintBatch * progress = nullptr, bool searching = false) {
    if (!localLike(path) || stopped()) return false;
    auto native = ioName(path);
    if (!permitted(GetFileAttributesW(native.c_str()))) return false;
    LikeFile file{CreateFileW(native.c_str(), GENERIC_READ, likeShare, nullptr, OPEN_EXISTING,
        FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_SEQUENTIAL_SCAN, nullptr)};
    if (file.value == INVALID_HANDLE_VALUE || !fileStats(file.value, result)) return false;
    if (prior && prior->index && !prior->sameFile(result)) return false;
    if (prior && prior->hashed() && prior->size == result.size && prior->modified == result.modified) {
        result.digest = prior->digest;
        return true;
    }
    HashState state;
    if (BCryptOpenAlgorithmProvider(&state.alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0 ||
       BCryptCreateHash(state.alg, &state.hash, nullptr, 0, nullptr, 0, 0) < 0) return false;
    std::vector<unsigned char> data(512 * 1024);
    U done = 0;
    while (done < result.size) {
        DWORD bytes = 0;
        if (stopped() || (searching && searchJob.cancel) || !ReadFile(file.value, data.data(), DWORD(data.size()), &bytes, nullptr) ||
           !bytes || BCryptHashData(state.hash, data.data(), bytes, 0) < 0) return false;
        done += bytes;
        if (progress) progress->update(done, result.size);
        if ((done & 0x7fffff) == 0) pumpShell();
    }
    LikeRecord after;
    return done == result.size && fileStats(file.value, after) && result.sameFile(after) &&
        after.modified == result.modified && after.size == result.size &&
        BCryptFinishHash(state.hash, result.digest.data(), ULONG(result.digest.size()), 0) >= 0;
}
bool absentOriginal(const std::wstring & path, const LikeRecord & row) {
    if (!localLike(path) || !row.index || !row.hashed()) return false;
    DWORD serial = 0;
    if (!GetVolumeInformationW(path.substr(0, 3).c_str(), nullptr, 0, &serial, nullptr, nullptr, nullptr, 0) ||
       serial != row.volume) return false;
    if (GetFileAttributesW(ioName(path).c_str()) != INVALID_FILE_ATTRIBUTES) return false;
    DWORD error = GetLastError();
    return (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) && relocatedLike(path, row).empty();
}
void recoverMoves(const LikeRows & records, const CandidateMap & candidates) {
    if (candidates.empty()) return;
    std::set<U> sizes;
    for (auto & pair:candidates) if (pair.second) sizes.insert(pair.second);
    if (sizes.empty()) return;
    LikeRows missing, arrivals;
    std::set<std::wstring, LikeLess> alreadyLiked;
    std::set<U> wanted;
    for (auto& [path, row]:records) {
        if (stopped()) return;
        alreadyLiked.insert(path);
        if (sizes.contains(row.size) && absentOriginal(path, row)) {
            missing.emplace_back(path, row);
            wanted.insert(row.size);
        }
    }
    if (missing.empty()) return;
    for (auto& [path, size]:candidates) {
        if (stopped()) return;
        if (!wanted.contains(size) || alreadyLiked.contains(path)) continue;
        LikeRecord file;
        if (fingerprint(path, file) && file.size == size) arrivals.emplace_back(path, file);
    }
    for (int i = 0; i < int(missing.size()) && !stopped(); ++i) {
        int j = moveMatch(missing, arrivals, i);
        if (j < 0) continue;
        auto& [old, row] = missing[i];
        auto& [dest, next] = arrivals[j];
        LikeRecord checked;
        if (!absentOriginal(old, row) || !fingerprint(dest, checked, &next) || !next.sameContent(checked)) continue;
        next.stamp = row.stamp;
        if (migrateLike(old, dest, next)) {
            ++likesVersion;
            signalTracker();
            signalLoader();
        }
    }
}
// No directory recursion on the stack. Only an explicit folder request enters this path.
using ContentKey = std::pair<U, std::array<unsigned char, 32>>;
struct SearchHit {
    size_t index = 0, originals = 0, copies = 0;
    std::wstring path;
    LikeRecord file;
};
bool searchStopped() {
    return stopped() || searchJob.cancel.load();
}
bool searchDirectory(DWORD attr) {
    return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY) &&
        !(attr & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_OFFLINE | FILE_ATTRIBUTE_SYSTEM));
}
struct SearchHandle {
    HANDLE value;
    ~SearchHandle() {
        if (value != INVALID_HANDLE_VALUE) FindClose(value);
    }
};
void searchFolder(std::wstring root, const LikeRows & targets) {
    std::map<ContentKey, SearchHit> matches;
    std::set<U> sizes;
    size_t noHash = 0, skipped = 0, linked = 0, ambiguous = 0;
    for (size_t i = 0; i < targets.size(); ++i) {
        auto & row = targets[i].second;
        if (!row.hashed()) {
            ++noHash;
            continue;
        }
        auto & hit = matches[{row.size, row.digest}];
        hit.index = i;
        ++hit.originals;
        sizes.insert(row.size);
    }
    if (matches.empty()) {
        searchJob.finish(L"No saved fingerprints. Use Locate manually.");
        return;
    }
    std::vector<std::wstring> stack;
    stack.push_back(std::move(root));
    while (!stack.empty() && !searchStopped()) {
        auto dir = std::move(stack.back());
        stack.pop_back();
        if (!searchDirectory(GetFileAttributesW(ioName(dir).c_str()))) {
            ++skipped;
            continue;
        }
        WIN32_FIND_DATAW data{};
        SearchHandle find{FindFirstFileW(ioName(mediaPath(dir, L"*")).c_str(), &data)};
        if (find.value == INVALID_HANDLE_VALUE) {
            if (GetLastError() != ERROR_FILE_NOT_FOUND) ++skipped;
            continue;
        }
        do {
            if (searchStopped()) break;
            std::wstring name = data.cFileName;
            if (name == L"." || name == L"..") continue;
            auto attr = data.dwFileAttributes;
            if (attr & FILE_ATTRIBUTE_DIRECTORY) {
                if (searchDirectory(attr)) stack.push_back(mediaPath(dir, name));
                continue;
            }
            if ((++searchJob.visited % 128) == 0) pumpShell();
            U size = (U(data.nFileSizeHigh) << 32) | data.nFileSizeLow;
            if (!sizes.contains(size) || !permitted(attr) || !mediaName(name.c_str(), true)) continue;
            auto path = mediaPath(dir, name);
            LikeRecord file;
            if (!fingerprint(path, file, nullptr, nullptr, true)) {
                ++skipped;
                continue;
            }
            ++searchJob.checked;
            auto it = matches.find({file.size, file.digest});
            if (it == matches.end()) continue;
            auto & hit = it->second;
            if (!hit.copies++) {
                hit.path = std::move(path);
                hit.file = file;
            }
        } while (FindNextFileW(find.value, &data));
        if (!searchStopped() && GetLastError() != ERROR_NO_MORE_FILES) ++skipped;
        pumpShell();
    }
    // Finalize only after the entire accessible tree has been checked for duplicates.
    for (auto & entry:matches) {
        if (searchStopped()) break;
        auto & hit = entry.second;
        if (!hit.copies) continue;
        if (hit.originals != 1 || hit.copies != 1) {
            ambiguous += hit.originals;
            continue;
        }
        auto& [old, row] = targets[hit.index];
        bool available = false;
        auto current = identifyLike(old, &available);
        if (available && (!row.index || row.sameFile(current))) continue;
        if (row.index && !relocatedLike(old, row).empty()) continue;
        LikeRecord checked;
        if (!fingerprint(hit.path, checked, &hit.file, nullptr, true) || !checked.sameContent(row) || searchStopped()) continue;
        if (repairLike(old, row, hit.path, &checked) == RepairResult::Done) ++linked;
    }
    refreshSummary = true;
    searchJob.finish(std::wstring(searchStopped() ? L"Canceled   ":L"Last search   ") + std::to_wstring(linked) +
        L" linked   " + std::to_wstring(ambiguous) + L" ambiguous   " + std::to_wstring(noHash) +
        L" without fingerprint   " + std::to_wstring(skipped) + L" read errors");
}
void processSearch() {
    if (!searchJob.running) return;
    std::wstring root;
    LikeRows targets;
    {
        std::lock_guard guard(searchJob.lock);
        if (searchJob.folder.empty()) return;
        root.swap(searchJob.folder);
        targets.swap(searchJob.targets);
    }
    try {
        searchFolder(std::move(root), targets);
    }
    catch (...) {
        searchJob.finish(L"Folder search failed. Refresh availability.");
    }
}
constexpr UINT mediaChange = WM_APP + 721, progressMessage = WM_APP + 722;
struct ShellMoves {
    HWND window = nullptr;
    ULONG subscription = 0;
    std::map<std::wstring, U, LikeLess> recent;
    U due = 0;
    ~ShellMoves() { stop(); }
    void stop() {
        if (subscription) SHChangeNotifyDeregister(subscription);
        if (window) {
            RemoveWindowSubclass(window, receive, 1);
            DestroyWindow(window);
        }
        subscription = 0;
        window = nullptr;
        recent.clear();
        due = 0;
    }
    static LRESULT CALLBACK receive(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
        if (m != mediaChange) return DefSubclassProc(h, m, wp, lp);
        PIDLIST_ABSOLUTE * ids = nullptr;
        LONG event = 0;
        HANDLE token = SHChangeNotification_Lock(reinterpret_cast<HANDLE>(wp), DWORD(lp), &ids, &event);
        if (!token) return 0;
        try {
            auto & self = *reinterpret_cast<ShellMoves*>(data);
            auto id = ids ? ids[(event & SHCNE_RENAMEITEM) ? 1:0]:nullptr;
            wchar_t name[MAX_PATH] {};
            if (id && SHGetPathFromIDListW(id, name) && mediaName(name, true) && absoluteMedia(name)) {
                U now = clockMs();
                if (!(event & SHCNE_DELETE) && self.recent.size() < 2048) self.recent[name] = now;
                if (!self.due) self.due = now + 800;
            }
        } catch (...) {}
        SHChangeNotification_Unlock(token);
        return 0;
    }
    void start() {
        if (window) return;
        window = CreateWindowExW(0, L"STATIC", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!window || !SetWindowSubclass(window, receive, 1, reinterpret_cast<DWORD_PTR>(this))) return;
        PIDLIST_ABSOLUTE desktop = nullptr;
        if (SUCCEEDED(SHGetSpecialFolderLocation(nullptr, CSIDL_DESKTOP, &desktop)) && desktop) {
            SHChangeNotifyEntry entry{desktop, TRUE};
            subscription = SHChangeNotifyRegister(window, SHCNRF_ShellLevel | SHCNRF_NewDelivery,
                SHCNE_CREATE | SHCNE_RENAMEITEM | SHCNE_DELETE, mediaChange, 1, &entry);
            CoTaskMemFree(desktop);
        }
    }
};
void runTracking() {
    ShellMoves events;
    Wh_Log(L"TRACK awaiting Likes work");
    searchJob.online = true;
    U version = 0;
    LikeRows records;
    while (!stopped()) {
        pumpShell();
        U current = likesVersion.load();
        if (version != current) {
            FingerprintBatch progress(1); // Show the start of the track during metadata checks.
            version = current;
            records.clear();
            if (loadLikeRows(records)) {
                if (records.empty()) events.stop();
                else events.start();
                U prepared = 0;
                std::vector<size_t> pending;
                for (size_t index = 0; index < records.size(); ++index) {
                    auto& [path, row] = records[index];
                    if (stopped()) return;
                    if (version != likesVersion.load()) break;
                    if (row.hashed()) {
                        ++prepared;
                        WIN32_FILE_ATTRIBUTE_DATA attrs{};
                        if (!localLike(path) || !GetFileAttributesExW(ioName(path).c_str(), GetFileExInfoStandard, &attrs)) continue;
                        U modified = (U(attrs.ftLastWriteTime.dwHighDateTime) << 32) | attrs.ftLastWriteTime.dwLowDateTime;
                        U size = (U(attrs.nFileSizeHigh) << 32) | attrs.nFileSizeLow;
                        if (row.modified == modified && row.size == size) continue;
                    }
                    pending.push_back(index);
                }
                reportFingerprints(version, prepared);
                progress.count = pending.size();
                for (auto index:pending) {
                    if (stopped()) return;
                    if (version != likesVersion.load()) break;
                    auto& [path, row] = records[index];
                    LikeRecord file;
                    if (fingerprint(path, file, &row, &progress) && (!row.hashed() || row.digest != file.digest || row.modified != file.modified || row.size != file.size)) {
                        file.stamp = row.stamp;
                        if (migrateLike(path, path, file)) {
                            if (!row.hashed()) reportFingerprints(version, ++prepared);
                            row = file;
                        }
                    }
                    ++progress.completed;
                    progress.update(0, 1);
                    pumpShell();
                }
            }
        }
        processSearch();
        CandidateMap batch;
        {std::lock_guard guard(candidateLock);
        batch.swap(folderCandidates);}
        U now = clockMs();
        if (events.due && now >= events.due) {
            events.due = 0;
            std::erase_if(events.recent, [&](const auto & p) {
                return now >= p.second && now - p.second > 300000;
            });
            if (!records.empty()) for (auto& [path, time]:events.recent) {
                WIN32_FILE_ATTRIBUTE_DATA attrs{};
                if (localLike(path) && GetFileAttributesExW(ioName(path).c_str(), GetFileExInfoStandard, &attrs) &&
                   permitted(attrs.dwFileAttributes)) batch[path] = (U(attrs.nFileSizeHigh) << 32) | attrs.nFileSizeLow;
            }
        }
        if (!batch.empty()) {
            LikeRows latest;
            if (loadLikeRows(latest)) recoverMoves(latest, batch);
        }
        if (likesVersion.load() != version) continue;
        U settle = clockMs();
        DWORD timeout = events.due ? DWORD(std::min<U>(INFINITE - 1ULL, events.due > settle ? events.due - settle : 0)) : INFINITE;
        HANDLE handles[] = {stopEvent, trackerWake};
        MsgWaitForMultipleObjectsEx(2, handles, timeout, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
    }
}
DWORD WINAPI trackMoves(void*) {
    bool backgroundPriority = SetThreadPriority(GetCurrentThread(), THREAD_MODE_BACKGROUND_BEGIN) != FALSE;
    if (!backgroundPriority) SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    if (FAILED(CoInitializeEx(nullptr, shellApartment))) {
        if (backgroundPriority) SetThreadPriority(GetCurrentThread(), THREAD_MODE_BACKGROUND_END);
        return 0;
    }
    try {
        runTracking();
    } catch (...) {
        Wh_Log(L"cross-drive tracking stopped");
    }
    searchJob.online = false;
    if (searchJob.running) searchJob.finish(L"Folder search stopped.");
    CoUninitialize();
    if (backgroundPriority) SetThreadPriority(GetCurrentThread(), THREAD_MODE_BACKGROUND_END);
    return 0;
}

void enumerate(View & v, IWICImagingFactory * initialWic = nullptr) {
    bool showVideos, library;
    U version = likesVersion.load();
    {std::lock_guard guard(v.lock);
    showVideos = v.options.showVideos;
    library = v.wantLibrary;}
    std::set<U> missingSizes;
    Likes saved;
    bool likesOK = true;
    LikesStamp stamp = likesStamp();
    bool resolve = true;
    {
        std::lock_guard guard(v.lock);
        if (!library && v.listed && !v.library && v.likesSeen == version && !v.likesError &&
            stamp.known && stamp == v.savedLikesStamp && !refreshSummary.load()) {
            resolve = false;
            saved = v.likes;
            missingSizes = v.savedMissingSizes;
        }
    }
    if (resolve) {
        likesOK = readLikes(saved, true, &missingSizes);
        // Stamp the version read, not a possibly newer concurrent replacement.
    }
    std::vector<Photo> files;
    bool error = false, cap = false;
    if (library) {
        error = !likesOK;
        std::vector<std::pair<U, std::wstring>> paths;
        for (auto& [path, stamp]:saved) if (mediaName(path.c_str(), showVideos)) paths.emplace_back(stamp, path);
        std::sort(paths.rbegin(), paths.rend());
        for (auto & item:paths) {
            if (stopped() || v.closing || v.parked) return;
            if (files.size() == limit) {
                cap = true;
                break;
            }
            auto & path = item.second;
            auto root = path.substr(0, 3);
            auto drive = GetDriveTypeW(root.c_str());
            if (drive != DRIVE_FIXED && drive != DRIVE_REMOVABLE && drive != DRIVE_RAMDISK) continue;
            WIN32_FILE_ATTRIBUTE_DATA attrs{};
            if (!GetFileAttributesExW(ioName(path).c_str(), GetFileExInfoStandard, &attrs) || !permitted(attrs.dwFileAttributes)) continue;
            auto & f = files.emplace_back();
            f.name = path;
            f.video = videoName(path.c_str());
            f.modified = (U(attrs.ftLastWriteTime.dwHighDateTime) << 32) | attrs.ftLastWriteTime.dwLowDateTime;
            f.fileSize = (U(attrs.nFileSizeHigh) << 32) | attrs.nFileSizeLow;
        }
    } else {
    WIN32_FIND_DATAW data{};
    Search q{FindFirstFileW(ioName(v.host.path + L"\\*").c_str(), &data)};
    if (q.h == INVALID_HANDLE_VALUE) error = GetLastError() != ERROR_FILE_NOT_FOUND;
    else {
        do {
            if (stopped() || v.closing) return;
            if (permitted(data.dwFileAttributes) && mediaName(data.cFileName, showVideos)) {
                if (files.size() == limit) {
                    cap = true;
                    break;
                }
                files.emplace_back();
                files.back().name = data.cFileName;
                files.back().video = videoName(data.cFileName);
                files.back().modified = (U(data.ftLastWriteTime.dwHighDateTime) << 32) | data.ftLastWriteTime.dwLowDateTime;
                files.back().fileSize = (U(data.nFileSizeHigh) << 32) | data.nFileSizeLow;
            }
        } while (FindNextFileW(q.h, &data));
        if (!cap) error = GetLastError() != ERROR_NO_MORE_FILES;
    }
    Order order;
    bool fallback = false;
    Folder snapshot;
    bool reusedOrder = false, sameNames = false;
    {
        std::lock_guard guard(v.lock);
        snapshot = v.host;
        if (v.listed && !v.library && !library) {
            sameNames = reuseNameOrder(v.files, files, order);
            reusedOrder = sameNames && snapshot.nameOrderOnly && !v.sortChanged;
        }
    }
    if (!resolve && !sameNames) {
        resolve = true;
        saved.clear();
        missingSizes.clear();
        likesOK = readLikes(saved, true, &missingSizes);
    }
    if (!reusedOrder) {
        order.clear();
    }
    if (!reusedOrder && (!explorerOrder(snapshot, order) || std::none_of(files.begin(), files.end(), [&](auto & file) {
        return order.contains(file.name);
    }))) {
        order.clear();
        fallback = fallbackOrder(files, snapshot.sortKey);
        Wh_Log(L"SORT native rows unavailable, property fallback=%d", int(fallback));
    }
    else if (!reusedOrder) Wh_Log(L"SORT native rows=%llu", static_cast<U>(order.size()));
    if (!fallback) orderImages(files, order);
    if (!missingSizes.empty()) {
        std::lock_guard guard(candidateLock);
        for (auto & f:files) if (missingSizes.contains(f.fileSize) && folderCandidates.size() < limit)
            folderCandidates.emplace(mediaPath(v.host.path, f.name), f.fileSize);
        signalTracker();
    }
    }
    // Warm up the first view on the worker, before publishing provisional
    // square tiles. Stop at a short time budget between metadata requests.
    std::vector<Shape> ready;
    if (initialWic) {
        U began = clockMs();
        for (auto & file:files) {
            if (ready.size() >= 128 || clockMs() - began >= 90 || v.closing || v.parked) break;
            auto path = mediaPath(v.host.path, file.name);
            auto shape = file.video ? videoSize(path):dimensions(initialWic, path, &file.gifFrames);
            ready.push_back(shape);
        }
    }
    std::lock_guard guard(v.lock);
    if (v.modal || v.closing || v.parked || showVideos != v.options.showVideos || v.wantLibrary != library || version != likesVersion.load()) {
        v.rescan = true;
        return;
    }
    if (v.listed && v.gesture != Gesture::None) {
        v.rescan = true;
        return;
    }
    bool switching = library != v.library;
    if (!switching && library && v.fitted >= 0 && version != v.likesSeen) {
        v.rescan = true;
        return;
    }
    v.likesSeen = version;
    v.likesError = !likesOK;
    if (likesOK) {
        v.overlayPendingLikes(saved);
        v.likes.swap(saved);
        if (resolve) {
            v.savedLikesStamp = stamp;
            v.savedMissingSizes = missingSizes;
        }
    }
    // A revalidated Shell order can be identical after window activation.
    // Keep the decoded thumbnails, anchor, header progress and selection.
    if (!switching && v.listed && !error && !v.scanError && cap == v.capped &&
       std::equal(files.begin(), files.end(), v.files.begin(), v.files.end(), [](const Photo & a, const Photo & b) {
           return a.name == b.name && a.modified == b.modified && a.fileSize == b.fileSize && !b.failed;
       })) {
        v.sortChanged = false;
        return;
    }
    auto names = v.listed ? v.selectedNames():v.restoreSelection;
    if (switching) {
        if (library) {
            v.folderRoll = v.reshuffle;
            auto leaf = [&](int i) {
                return i >= 0 && i < int(v.files.size()) ? v.files[i].name:std::wstring{};
            };
            v.folderFocus = leaf(v.selection.focus);
            v.folderPivot = leaf(v.selection.pivot);
            v.folderShapes.clear();
            v.folderShapes.reserve(v.files.size());
            for (size_t i = 0; i < v.files.size(); ++i) {
                auto & f = v.files[i];
                v.folderShapes.emplace(std::move(f.name), View::FolderShape{f.modified, f.fileSize, v.sizes[i], f.originalSize, f.gifFrames});
            }
            v.folderSelection = names;
            names.clear();
            v.reshuffle = v.libraryRoll;
        } else {
            if (v.folderTarget) v.target = v.folderTarget;
            names = v.folderSelection;
            v.libraryRoll = v.reshuffle;
            v.reshuffle = v.folderRoll;
        }
        v.library = library;
        v.restoring = false;
        v.toolsX = v.toolsY = -1;
    }
    std::wstring anchorName, focusName, pivotName;
    int anchor = v.grid.anchor(), offset = anchor < 0 ? 0:v.grid.tiles[anchor].y - v.grid.scroll;
    int previousScroll = v.grid.scroll;
    if (v.listed && anchor >= 0 && anchor < int(v.files.size())) anchorName = v.files[anchor].name;
    if (v.selection.focus >= 0 && v.selection.focus < int(v.files.size())) focusName = v.files[v.selection.focus].name;
    if (v.selection.pivot >= 0 && v.selection.pivot < int(v.files.size())) pivotName = v.files[v.selection.pivot].name;
    std::unordered_map<std::wstring, int> previous;
    if (!switching) {
        for (int i = 0; i < int(v.files.size()); ++i) previous.emplace(v.files[i].name, i);
    } else if (!library) {
        focusName = v.folderFocus;
        pivotName = v.folderPivot;
        for (int i = 0; i < int(files.size()); ++i) previous.emplace(files[i].name, i);
    }
    std::set<std::wstring> selectedNames(names.begin(), names.end());
    std::vector<Shape> sizes(files.size());
    v.bytes = 0;
    v.cached = 0;
    v.headers = 0;
    v.selection.clear();
    int newAnchor = -1;
    bool initial = !v.listed;
    for (int i = 0; i < int(files.size()); ++i) {
        auto & next = files[i];
        if (next.video) sizes[i] = {16, 9};
        if (i < int(ready.size()) && ready[i].w > 0 && ready[i].h > 0) {
            sizes[i] = ready[i];
            next.originalSize = true;
        }
        auto found = previous.find(next.name);
        if (switching && !library) {
            auto cached = v.folderShapes.find(next.name);
            if (cached != v.folderShapes.end()) {
                const auto & f = cached->second;
                if (next.modified == f.modified && next.fileSize == f.bytes && (f.known || !next.originalSize)) {
                    sizes[i] = f.size;
                    next.originalSize = f.known;
                    next.gifFrames = f.gifFrames;
                }
            }
        } else if (found != previous.end()) {
            int j = found->second;
            auto & old = v.files[j];
            if (next.modified == old.modified && next.fileSize == old.fileSize)
            {
                sizes[i] = v.sizes[j];
                next.originalSize = old.originalSize;
                next.gifFrames = old.gifFrames;
                next.image = std::move(old.image);
                next.requestedSide = old.requestedSide;
                next.stamp = old.stamp;
                if (next.image) {
                    v.bytes += next.image->bytes();
                    ++v.cached;
                }
            }
        }
        if (selectedNames.contains(next.name)) v.selection.items.insert(i);
        if (next.name == anchorName) newAnchor = i;
        if (next.name == focusName) v.selection.focus = i;
        if (next.name == pivotName) v.selection.pivot = i;
    }
    if (v.selection.focus < 0 && !v.selection.items.empty()) v.selection.focus = *v.selection.items.begin();
    if (v.selection.pivot < 0) v.selection.pivot = v.selection.focus;
    v.fitted = -1;
    v.filmEdges.clear();
    v.resetLens();
    if (switching) v.filmOffset = 0;
    if (!initial) v.restoring = false;
    v.previewError = -1;
    bool sameRoster = !switching && files.size() == v.files.size() &&
        std::equal(files.begin(), files.end(), v.files.begin(), [](const Photo& a, const Photo& b) {
            return a.name == b.name;
        });
    if (!sameRoster) v.retireRosterLayout();
    v.files.swap(files);
    v.sizes.swap(sizes);
    auto & history = library ? v.likedWidths:v.folderWidths;
    if (!history.widths.empty() && history.roster != v.fileOrder()) history.clear();
    v.rebuild();
    v.listed = true;
    v.capped = cap;
    v.scanError = error;
    v.restoreSelection.clear();
    v.cancelGesture();
    if (switching) {
        v.sortChanged = false;
        v.deferViewport(-1, 0, library ? 0 : v.folderScroll, !library && v.folderBottom);
        if (!library) {
            if (!v.folderBottom && v.folderScroll > 0) for (auto& [name, y] : v.folderAnchors) {
                auto it = previous.find(name);
                if (it == previous.end()) continue;
                v.restoreIndex = it->second;
                v.restoreOffset = y;
                v.restoreScroll = v.folderScroll;
                v.restoring = true;
                break;
            }
            v.folderShapes.clear();
            v.folderAnchors.clear();
        }
    } else if (v.sortChanged.exchange(false)) {
        v.deferViewport(-1, 0, 0);
        v.restoring = false;
    } else if (newAnchor >= 0) {
        v.deferViewport(newAnchor, offset, previousScroll);
    } else if (!initial && !sameRoster) {
        v.deferViewport(-1, 0, previousScroll);
    }
}
int sourceOrientation(IWICBitmapFrameDecode * frame) {
    Ref<IWICMetadataQueryReader> meta;
    if (FAILED(frame->GetMetadataQueryReader(&meta.p)) || !meta.p) return 1;
    for (auto key:{L"/app1/ifd/{ushort=274}", L"/ifd/{ushort=274}"}) {
        PROPVARIANT value{};
        int n = SUCCEEDED(meta->GetMetadataByName(key, &value)) && value.vt == VT_UI2 ? value.uiVal:0;
        PropVariantClear(&value);
        if (n >= 1 && n <= 8) return n;
    }
    return 1;
}
Shape orientedSize(UINT w, UINT h, int orientation) {
    if (orientation >= 5 && orientation <= 8) std::swap(w, h);
    return {int(w), int(h)};
}
Shape dimensions(IWICImagingFactory * wic, const std::wstring & path, UINT * gifFrames) {
    ImageInput input;
    Ref<IWICBitmapDecoder> decoder;
    Ref<IWICBitmapFrameDecode> frame;
    UINT w = 0, h = 0;
    bool gif = gifFrames && gifName(path.c_str());
    if (gif) * gifFrames = 1;
    if (!input.open(wic, path, decoder) ||
        FAILED(decoder->GetFrame(0, &frame.p)) || !frame.p || FAILED(frame->GetSize(&w, &h)) ||
        !w || !h || w > 1000000 || h > 1000000) return {0, 0};
    if (gif) {
        UINT count = 0;
        if (SUCCEEDED(decoder->GetFrameCount(&count)) && count > 1) {
            Ref<IWICMetadataQueryReader> meta;
            if (SUCCEEDED(decoder->GetMetadataQueryReader(&meta.p)) && meta.p) {
                auto read = [&](const wchar_t * key) {
                    PROPVARIANT value{};
                    UINT n = SUCCEEDED(meta->GetMetadataByName(key, &value)) && value.vt == VT_UI2 ? value.uiVal:0;
                    PropVariantClear(&value);
                    return n;
                };
                UINT width = read(L"/logscrdesc/Width"), height = read(L"/logscrdesc/Height");
                if (width && height) {
                    *gifFrames = count;
                    return {int(width), int(height)};
                }
            }
        }
    }
    return orientedSize(w, h, sourceOrientation(frame.p));
}
std::shared_ptr<Bitmap> directThumbnail(IWICImagingFactory * wic, const std::wstring & path, int side, int quality) {
    ImageInput input;
    Ref<IWICBitmapDecoder> decoder;
    Ref<IWICBitmapFrameDecode> frame;
    UINT w = 0, h = 0;
    if (!input.open(wic, path, decoder) ||
       FAILED(decoder->GetFrame(0, &frame.p)) || !frame.p || FAILED(frame->GetSize(&w, &h)) ||
       !w || !h || w > 100000 || h > 100000 || 1ULL * w * h > 160000000) return {};
    int orientation = sourceOrientation(frame.p);
    UINT longest = std::max(w, h), target = std::min<UINT>(longest, side);
    UINT sw = std::max<UINT>(1, UINT((1ULL * w * target + longest / 2) / longest));
    UINT sh = std::max<UINT>(1, UINT((1ULL * h * target + longest / 2) / longest));
    IWICBitmapSource * source = frame.p;
    Ref<IWICBitmapScaler> scaler;
    if (sw != w || sh != h) {
        if (FAILED(wic->CreateBitmapScaler(&scaler.p)) || !scaler.p ||
           FAILED(scaler->Initialize(source, sw, sh, quality >= 2 ? WICBitmapInterpolationModeFant:WICBitmapInterpolationModeLinear))) return {};
        source = scaler.p;
    }
    Ref<IWICBitmapFlipRotator> rotated;
    const WICBitmapTransformOptions transforms[] = {WICBitmapTransformRotate0, WICBitmapTransformRotate0,
        WICBitmapTransformFlipHorizontal, WICBitmapTransformRotate180, WICBitmapTransformFlipVertical,
        WICBitmapTransformOptions(WICBitmapTransformRotate90 | WICBitmapTransformFlipHorizontal),
        WICBitmapTransformRotate90, WICBitmapTransformOptions(WICBitmapTransformRotate270 | WICBitmapTransformFlipHorizontal),
        WICBitmapTransformRotate270};
    if (orientation >= 2 && orientation <= 8) {
        if (FAILED(wic->CreateBitmapFlipRotator(&rotated.p)) || !rotated.p ||
           FAILED(rotated->Initialize(source, transforms[orientation]))) return {};
        source = rotated.p;
    }
    Ref<IWICFormatConverter> convert;
    if (FAILED(wic->CreateFormatConverter(&convert.p)) || !convert.p ||
       FAILED(convert->Initialize(source, GUID_WICPixelFormat32bppBGR, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) ||
       FAILED(convert->GetSize(&sw, &sh)) || !sw || !sh || sw > 2048 || sh > 2048) return {};
    auto b = std::make_shared<Bitmap>();
    b->original = orientedSize(w, h, orientation);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = LONG(sw);
    info.bmiHeader.biHeight = -LONG(sh);
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void * bits = nullptr;
    b->handle = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!b->handle || !bits || FAILED(convert->CopyPixels(nullptr, sw * 4, sw * sh * 4, static_cast<BYTE*>(bits)))) return {};
    b->w = int(sw);
    b->h = int(sh);
    return b;
}
// Read inexpensive Shell properties only. Do not start a player or
// decode offscreen frames. A visible poster can correct a rotated clip.
Shape videoSize(const std::wstring & path) {
    Ref<IShellItem2> item;
    Ref<IPropertyStore> store;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item.p))) || !item.p ||
       FAILED(item->GetPropertyStore(GPS_FASTPROPERTIESONLY, IID_PPV_ARGS(&store.p))) || !store.p) return {0, 0};
    // System.Video.FrameWidth and System.Video.FrameHeight.
    auto read = [&](DWORD id) {
        const PROPERTYKEY key = {{0x64440491, 0x4c8b, 0x11d1, {0x8b, 0x70, 0x08, 0x00, 0x36, 0xb1, 0x1a, 0x03}}, id};
        PROPVARIANT value{};
        int n = SUCCEEDED(store->GetValue(key, &value)) && value.vt == VT_UI4 && value.ulVal <= 100000 ?
            int(value.ulVal):0;
        PropVariantClear(&value);
        return n;
    };
    return {read(3), read(4)};
}
std::shared_ptr<Bitmap> thumbnail(const std::wstring & path, int side, IWICImagingFactory * wic, int quality, bool video) {
    if (!video && (quality >= 1 || path.size() >= 248)) if (auto b = directThumbnail(wic, path, side, quality)) return b;
    Ref<IShellItemImageFactory> factory;
    auto b = std::make_shared<Bitmap>();
    BITMAP info{};
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&factory.p))) ||
       !factory.p || FAILED(factory->GetImage(SIZE{side, side}, SIIGBF_THUMBNAILONLY, &b->handle)) ||
       !b->handle || !GetObjectW(b->handle, sizeof(info), &info) || info.bmWidth < 1 || info.bmHeight < 1 ||
       info.bmWidth > side || info.bmHeight > side) {
        if (!video && quality == 0 && path.size() < 248) return directThumbnail(wic, path, side, quality);
        return {};
    }
    b->w = info.bmWidth;
    b->h = info.bmHeight;
    return b;
}
// One worker owns enumeration and decoding. The file vector never changes length after publication.
bool work(View & v, IWICImagingFactory * wic) {
    if (v.parked) return false;
    if (!v.listed) {
        enumerate(v, wic);
        return true;
    }
    if (!v.modal && !v.rescan && v.likesSeen == likesVersion.load() && refreshSummary.exchange(false)) {
        Likes snapshot;
        readLikes(snapshot);
    }
    if (!v.modal && v.likesSeen != likesVersion.load()) {
        if (!v.library) {
            Likes saved;
            U revision = likesVersion.load();
            bool ok = readLikes(saved);
            std::lock_guard guard(v.lock);
            if (revision == likesVersion.load()) {
                if (ok) {
                    v.overlayPendingLikes(saved);
                    v.likes.swap(saved);
                }
                v.likesError = !ok;
                v.likesSeen = revision;
            }
            return true;
        }
        std::lock_guard guard(v.lock);
        if (v.fitted < 0) v.rescan = true;
    }
    if (v.rescan && !v.modal) {
        bool idle = false;
        {std::lock_guard guard(v.lock);
        idle = v.gesture == Gesture::None && !(v.library && v.fitted >= 0 && v.likesSeen != likesVersion.load());}
        if (idle && v.rescan.exchange(false)) {
            enumerate(v);
            return true;
        }
    }
    int pick = -1, side = 0, quality = 0;
    bool adaptive = true;
    size_t budget = 0;
    {
        std::lock_guard guard(v.lock);
        auto & g = v.grid;
        if (g.tiles.empty()) return false;
        if (v.lastInput && clockMs() - v.lastInput < 80) return false;
        budget = v.budget();
        quality = v.options.quality;
        adaptive = v.options.adaptive;
        int visible = v.fitted >= 0 ? 1:0;
        if (!visible) g.visit(0, [&](int, Tile) {
            ++visible;
        });
        visible = std::min(512, visible);
        const int scales[] = {75, 100, 150, 200};
        int maxSide = 2048;
        while (maxSide > 64 && size_t(visible + 2) * maxSide * maxSide * 4 > budget) maxSide -= 32;
        int inspected = 0;
        auto inspect = [&](int i, Tile t) {
            if (++inspected > 512) return;
            auto & p = v.files[i];
            int requested = std::max(t.w, t.h);
            if (!adaptive) requested = int(96LL * requested / std::max(96u, v.host.dpi));
            requested = std::clamp((requested * scales[quality] + 99) / 100, 64, maxSide);
            if (p.image) p.stamp = ++v.tick;
            if (pick < 0 && !p.failed && (!p.image || p.requestedSide < requested)) {
                pick = i;
                side = requested;
            }
        };
        if (v.fitted >= 0) {
            inspect(v.fitted, v.fittedTile());
            // Touch neighbors before eviction, without repeatedly upgrading a
            // large previously viewed image just to draw its small preview.
            v.visitFilm([&](int i, Tile t) {
                if (i == v.fitted) return;
                auto & file = v.files[i];
                if (file.image) file.stamp = ++v.tick;
                else inspect(i, t);
            });
            if (v.files[v.fitted].image) v.files[v.fitted].stamp = ++v.tick;
        }
        else {
            g.visit(0, inspect);
            if (v.library) v.visitFilm([&](int i, Tile t) {
                if (!v.files[i].image) inspect(i, t);
                else v.files[i].stamp = ++v.tick;
            });
        }
        // Include the nearby posters that could enter the viewport after
        // reflow. Reuse normal thumbnail work and stay within its budget.
        if (v.fitted < 0 && v.geometryPending && pick < 0 && clockMs() - v.geometrySince < v.geometryInterval() &&
           v.cached < 480 && v.bytes + size_t(maxSide) * maxSide * 4 < budget) {
            inspected = 0;
            g.visit(g.height, [&](int i, Tile t) {
                if (v.files[i].video && !v.files[i].originalSize) inspect(i, t);
            });
        }
        if (v.geometryPending && ((pick < 0 && (v.headers == 0 || v.headers == int(v.files.size()))) || clockMs() - v.geometrySince >= v.geometryInterval())) {
            v.rebuild();
            return true;
        }
        if (v.fitted < 0 && pick < 0 && v.headers == int(v.files.size()) && v.cached < 480 &&
           v.bytes + size_t(maxSide) * maxSide * 4 < budget) {
               inspected = 0;
               g.visit(g.height / 2, inspect);
           }
    }
    if (pick >= 0) {
        auto path = mediaPath(v.host.path, v.files[pick].name);
        auto attrs = GetFileAttributesW(ioName(path).c_str());
        DWORD fileError = attrs == INVALID_FILE_ATTRIBUTES ? GetLastError():0;
        UINT gifFrames = 0;
        Shape gifSize{0, 0};
        if (permitted(attrs) && !v.files[pick].gifFrames && gifName(path.c_str()))
            gifSize = dimensions(wic, path, &gifFrames);
        auto b = permitted(attrs) ? thumbnail(path, side, wic, quality, v.files[pick].video):nullptr;
        if (!b) {
            bool log = false;
            {std::lock_guard guard(v.lock);
            log = v.errors < 20;}
            if (log) Wh_Log(L"PREVIEW failed index=%d pathChars=%llu nameChars=%llu stage=%ls error=%lu",
                pick, static_cast<U>(path.size()), static_cast<U>(v.files[pick].name.size()),
                fileError ? L"attributes":!permitted(attrs) ? L"filtered":L"decoder-or-shell", fileError);
        }
        std::lock_guard guard(v.lock);
        if (v.closing || v.parked || v.options.quality != quality || v.options.adaptive != adaptive) return false;
        auto & p = v.files[pick];
        p.requestedSide = side;
        if (gifFrames) {
            p.gifFrames = gifFrames;
            if (gifSize.w && gifSize.h) {
                if (v.sizes[pick].w != gifSize.w || v.sizes[pick].h != gifSize.h) {
                    v.sizes[pick] = gifSize;
                    if (!v.geometryPending) {
                        v.geometryPending = true;
                        v.geometrySince = clockMs();
                    }
                }
                p.originalSize = true;
            }
        }
        if (!b) {
            p.failed = true;
            ++v.errors;
            return true;
        }
        if (p.image) {
            v.bytes -= p.image->bytes();
            --v.cached;
            p.image.reset();
        }
        p.image = b;
        p.stamp = ++v.tick;
        v.bytes += b->bytes();
        ++v.loaded;
        ++v.cached;
        v.trim(v.budget());
        auto & shape = v.sizes[pick];
        auto record = [&](Shape z) {
            bool changed = 1LL * shape.w * z.h != 1LL * shape.h * z.w;
            shape = z;
            if (changed && !v.geometryPending) {
                v.geometryPending = true;
                v.geometrySince = clockMs();
            }
        };
        if (p.video) {
            // Keep known metadata or the first poster ratio across quality changes. Shell
            // providers can add borders or return an already rotated frame.
            if (!p.originalSize) {
                p.originalSize = true;
                if ((shape.w != b->w) || 1LL * shape.w * b->h != 1LL * b->w * shape.h) {
                    record({b->w, b->h});
                }
            }
        } else if (p.gifFrames > 1 && p.originalSize) {
            // Retain the GIF canvas rather than a partial first-frame rectangle.
        } else if (b->original.w > 0 && b->original.h > 0) {
            p.originalSize = true;
            if (shape.w != b->original.w || shape.h != b->original.h) {
                record(b->original);
            }
        } else if (!p.originalSize && (shape.w <= 0 || shape.h <= 0 ||
                 (shape.w == shape.h) != (b->w == b->h) || (shape.w > shape.h) != (b->w > b->h) ||
                 std::abs(1LL * shape.w * b->h - 1LL * b->w * shape.h) * 100 > 2LL * std::max(1LL, 1LL * shape.w * b->h))) {
            record({b->w, b->h});
        }
        return true;
    }
    int start = v.headers;
    if (start >= int(v.files.size())) return false;
    std::vector<std::pair<Shape, UINT>> batch;
    U begin = clockMs();
    for (int i = start; i < std::min(start + 256, int(v.files.size())); ++i) {
        if (stopped() || v.closing) return false;
        auto path = mediaPath(v.host.path, v.files[i].name);
        const auto & file = v.files[i];
        Shape size{0, 0};
        UINT frames = 0;
        if ((!file.originalSize || (!file.gifFrames && gifName(path.c_str()))) &&
           permitted(GetFileAttributesW(ioName(path).c_str())))
            size = file.video ? videoSize(path):dimensions(wic, path, &frames);
        batch.emplace_back(size, frames);
        if (clockMs() - begin >= 65) break;
    }
    std::lock_guard guard(v.lock);
    if (v.parked || v.closing) return false;
    bool changed = false;
    for (auto [s, frames]:batch) {
        int i = v.headers++;
        if (frames) v.files[i].gifFrames = frames;
        if (s.w && s.h) {
            changed |= !v.files[i].originalSize;
            v.files[i].originalSize = true;
        }
        if (s.w && s.h && (v.sizes[i].w != s.w || v.sizes[i].h != s.h)) {
            v.sizes[i] = s;
            changed = true;
        }
    }
    if (changed && !v.geometryPending) {
        v.geometryPending = true;
        v.geometrySince = clockMs();
    }
    if (v.geometryPending &&
       (v.headers == int(v.files.size()) || clockMs() - v.geometrySince >= v.geometryInterval())) v.rebuild();
    if (v.restoring && !v.layoutPending && v.headers == int(v.files.size())) {
        if (v.restoreIndex >= 0 && v.restoreIndex < int(v.grid.tiles.size()))
            v.grid.seek(v.grid.tiles[v.restoreIndex].y - v.restoreOffset);
        else v.grid.seek(v.restoreScroll);
        v.restoring = false;
    }
    return true;
}
DWORD WINAPI loadLoop(void*) {
    if (FAILED(CoInitializeEx(nullptr, shellApartment))) {
        Wh_Log(L"loader COM failed");
        SetEvent(stopEvent);
        return 1;
    }
    {
        Ref<IWICImagingFactory> wic;
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic.p));
        U last = 0;
        bool dirty = false;
        U sentAt = 0;
        while (!stopped()) {
            pumpShell();
            if (processLikeWrite()) continue;
            auto s = session();
            bool busy = false;
            if (s && !s->closing && !s->parked) {
                HWND pane = s->surface.load();
                int progress = fingerprintBar.load();
                if (pane && progress != s->shownProgress.load() && clockMs() - sentAt >= 80 &&
                   PostMessageW(pane, progressMessage, 0, 0)) sentAt = clockMs();
                auto & handle = s->notification;
                if (s->needsWatchCheck.exchange(false) && handle == INVALID_HANDLE_VALUE && s->listed) s->rescan = true;
                if (handle == INVALID_HANDLE_VALUE && !s->rescanAt)
                    handle = FindFirstChangeNotificationW(s->host.path.c_str(), FALSE,
                        FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_ATTRIBUTES);
                if (handle != INVALID_HANDLE_VALUE && WaitForSingleObject(handle, 0) == WAIT_OBJECT_0) {
                    if (!FindNextChangeNotification(handle)) {
                        FindCloseChangeNotification(handle);
                        handle = INVALID_HANDLE_VALUE;
                    }
                    U now = clockMs();
                    if (!s->rescanFirst) s->rescanFirst = now;
                    s->rescanAt = std::min(now + 1000, s->rescanFirst + 5000);
                }
                if (s->rescanAt && clockMs() >= s->rescanAt && !s->modal) {
                    s->rescan = true;
                    s->rescanAt = s->rescanFirst = 0;
                }
            }
            if (s && !s->closing && !s->parked) {
                try {
                    busy = s->processLayout();
                    if (!busy) busy = work(*s, wic.p);
                }
                catch (...) {
                    s->closing = true;
                }
                dirty |= busy;
                if (dirty && (!busy || clockMs() - last >= 40) && !s->closing && !s->parked) {
                    if (auto h = s->input()) InvalidateRect(h, nullptr, FALSE);
                    last = clockMs();
                    dirty = false;
                }
            }
            if (!busy) {
                HANDLE handles[] = {stopEvent, loaderWake, nullptr};
                DWORD count = 2, timeout = INFINITE;
                if (s && !s->closing && !s->parked) {
                    timeout = 250; // Active-only fallback for scroll/gesture and paint demand.
                    if (s->notification != INVALID_HANDLE_VALUE) handles[count++] = s->notification;
                    if (s->rescanAt && !s->modal) {
                        U now = clockMs();
                        timeout = DWORD(std::min<U>(timeout, s->rescanAt > now ? s->rescanAt - now : 0));
                    }
                }
                MsgWaitForMultipleObjectsEx(count, handles, timeout, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            }
        }
    }
    while (processLikeWrite()) {}
    CoUninitialize();
    return 0;
}
// Bind to the real folder and ask Shell for its own data object, context menu and drop target.
struct ShellItems {
    Ref<IShellFolder> folder;
    PIDLIST_ABSOLUTE absolute = nullptr;
    std::vector<PITEMID_CHILD> owned;
    std::vector<PCUITEMID_CHILD> items;
    ~ShellItems() {
        for (auto p:owned) CoTaskMemFree(p);
        CoTaskMemFree(absolute);
    }
    bool bind(const std::wstring & path, HWND h, const std::vector<std::wstring>& names) {
        Ref<IShellFolder> desktop;
        if (FAILED(SHParseDisplayName(path.c_str(), nullptr, &absolute, 0, nullptr)) || !absolute ||
           FAILED(SHGetDesktopFolder(&desktop.p)) || !desktop.p ||
           FAILED(desktop->BindToObject(reinterpret_cast<PCUIDLIST_RELATIVE>(absolute), nullptr, IID_PPV_ARGS(&folder.p))) || !folder.p) return false;
        owned.reserve(names.size());
        items.reserve(names.size());
        for (auto name:names) {
            // Only direct children, never a path supplied by another source.
            if (name.empty() || name == L"." || name == L".." || name.find_first_of(L"\\/:") != std::wstring::npos ||
               !permitted(GetFileAttributesW((path + L"\\" + name).c_str()))) return false;
            PIDLIST_RELATIVE pidl = nullptr;
            if (FAILED(folder->ParseDisplayName(h, nullptr, name.data(), nullptr, &pidl, nullptr)) || !pidl) {
                CoTaskMemFree(pidl);
                return false;
            }
            if (!ILIsEmpty(ILNext(pidl))) {
                CoTaskMemFree(pidl);
                return false;
            }
            auto child = reinterpret_cast<PITEMID_CHILD>(pidl);
            owned.push_back(child);
            items.push_back(child);
        }
        return true;
    }
    bool menu(HWND h, Ref<IContextMenu>& out) {
        HRESULT hr = items.empty() ? folder->CreateViewObject(h, IID_PPV_ARGS(&out.p)):
            folder->GetUIObjectOf(h, UINT(items.size()), items.data(), IID_IContextMenu, nullptr, reinterpret_cast<void * *>(&out.p));
        return SUCCEEDED(hr) && out.p;
    }
    bool data(HWND h, Ref<IDataObject>& out) {
        return !items.empty() && SUCCEEDED(folder->GetUIObjectOf(h, UINT(items.size()), items.data(), IID_IDataObject,
            nullptr, reinterpret_cast<void * *>(&out.p))) && out.p;
    }
};
bool exactFolder(View & v) {
    if (v.closing || v.dead || activeTab(v.host.frame) != v.host.tab) return false;
    Folder f;
    return !folderOf(v.host.frame, f) && f.tab == v.host.tab &&
        f.content == v.host.content && !_wcsicmp(f.path.c_str(), v.host.path.c_str());
}
// The menu object lives only for the modal menu call on the child window's UI thread.
thread_local IContextMenu2 * activeMenu2 = nullptr;
thread_local IContextMenu3 * activeMenu3 = nullptr;
struct MenuScope {
    MenuScope(IContextMenu2 * a, IContextMenu3 * b) {
        activeMenu2 = a;
        activeMenu3 = b;
    }
    ~MenuScope() {
        activeMenu2 = nullptr;
        activeMenu3 = nullptr;
    }
};
struct ModalScope {
    View & v;
    bool acquired;
    explicit ModalScope(View & a):v(a), acquired(!v.modal.exchange(true)) {}
    ~ModalScope() {
        if (acquired) { v.modal = false; signalMonitor(); signalLoader(); }
    }
};
bool menuMessage(UINT m, WPARAM wp, LPARAM lp, LRESULT & result) {
    if (m != WM_INITMENUPOPUP && m != WM_DRAWITEM && m != WM_MEASUREITEM && m != WM_MENUCHAR) return false;
    if (activeMenu3 && SUCCEEDED(activeMenu3->HandleMenuMsg2(m, wp, lp, &result))) return true;
    if (activeMenu2 && m != WM_MENUCHAR && SUCCEEDED(activeMenu2->HandleMenuMsg(m, wp, lp))) {
        result = 0;
        return true;
    }
    return false;
}
void nativeMenu(View & v, HWND h, POINT screen, const char * verb = nullptr) {
    ModalScope modal(v);
    if (!modal.acquired || v.closing) return;
    std::vector<std::wstring> names;
    std::wstring parent = v.host.path;
    bool library = false;
    {
        std::lock_guard guard(v.lock);
        library = v.virtualRows();
        if (v.fitted >= 0) {
            if (verb || !v.viewerTarget(parent, names)) return;
        } else if (library) {
            if (verb || !v.libraryTarget(parent, names)) return;
        } else names = v.selectedNames();
    }
    auto original = library ? mediaPath(parent, names.front()):std::wstring{};
    auto unchanged = [&] {
        if (!library) return true;
        StorageFile file(likesFile);
        StoredRows<LikeRecord> records;
        LikeRecord record{};
        return file.load(records) && recordAt(records, original, record) &&
            (!record.index || record.sameFile(identifyLike(original)));
    };
    if (!unchanged()) {
        v.rescan = true;
        return;
    }
    if (verb && strcmp(verb, "paste") == 0) names.clear();
    if (verb && names.empty() && strcmp(verb, "paste") != 0) return;
    if (!exactFolder(v)) return;
    ShellItems items;
    Ref<IContextMenu> menu;
    if (!items.bind(parent, h, names) || !items.menu(h, menu)) {
        Wh_Log(L"Shell context unavailable");
        return;
    }
    struct Popup {
        HMENU h = CreatePopupMenu();
        ~Popup() {
            if (h) DestroyMenu(h);
        }
    }
    popup;
    if (!popup.h) return;
    HRESULT queried = menu->QueryContextMenu(popup.h, 0, 1, 0x7fff, CMF_NORMAL);
    if (FAILED(queried)) return;
    UINT consumed = HRESULT_CODE(queried);
    Ref<IContextMenu2> m2;
    Ref<IContextMenu3> m3;
    menu->QueryInterface(IID_PPV_ARGS(&m2.p));
    menu->QueryInterface(IID_PPV_ARGS(&m3.p));
    MenuScope scope(m2.p, m3.p);
    UINT command = 0;
    if (verb) {
        // Resolve canonical verb via the actual supplied Shell menu; do not synthesize operations.
        for (UINT i = 0; i < consumed && i < 0x7fff; ++i) {
            char name[128] {};
            HRESULT hr = menu->GetCommandString(i, GCS_VERBA, nullptr, name, sizeof(name));
            name[sizeof(name) - 1] = 0;
            if (SUCCEEDED(hr) && !_stricmp(name, verb)) {
                command = i + 1;
                break;
            }
        }
    } else command = TrackPopupMenuEx(popup.h, TPM_RETURNCMD | TPM_RIGHTBUTTON, screen.x, screen.y, h, nullptr);
    if ((!command && !verb) || v.closing || stopped() || !exactFolder(v)) return;
    if (!unchanged()) {
        v.rescan = true;
        return;
    }
    CMINVOKECOMMANDINFOEX info{};
    info.cbSize = sizeof(info);
    info.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE;
    info.hwnd = h;
    std::wstring wideVerb;
    if (command) {
        info.lpVerb = MAKEINTRESOURCEA(command - 1);
        info.lpVerbW = MAKEINTRESOURCEW(command - 1);
    } else {
        for (auto c = verb; *c; ++c) wideVerb += wchar_t(*c);
        info.lpVerb = verb;
        info.lpVerbW = wideVerb.c_str();
    }
    info.nShow = SW_SHOWNORMAL;
    info.ptInvoke = screen;
    HRESULT hr = menu->InvokeCommand(reinterpret_cast<LPCMINVOKECOMMANDINFO>(&info));
    Wh_Log(L"Shell command hr=%08lx", long(hr));
    if (SUCCEEDED(hr) && (!verb || (strcmp(verb, "copy") && strcmp(verb, "cut")))) v.rescan = true;
}
struct DragSource final:IDropSource {
    std::atomic<ULONG> refs{1};
    View & v;
    explicit DragSource(View & a):v(a) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void * * out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (id == IID_IUnknown || id == IID_IDropSource) {
            *out = static_cast<IDropSource*>(this);
            AddRef();
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return ++refs;
    }
    ULONG STDMETHODCALLTYPE Release() override {
        auto n = --refs;
        if (!n) delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE QueryContinueDrag(BOOL escape, DWORD keys) override {
        if (escape || v.closing || stopped()) return DRAGDROP_S_CANCEL;
        return (keys & MK_LBUTTON) ? S_OK:DRAGDROP_S_DROP;
    }
    HRESULT STDMETHODCALLTYPE GiveFeedback(DWORD) override {
        return DRAGDROP_S_USEDEFAULTCURSORS;
    }
};
void nativeDrag(View & v, HWND h) {
    ModalScope modal(v);
    if (!modal.acquired || v.closing || !v.oleReady || !exactFolder(v)) return;
    std::vector<std::wstring> names;
    {std::lock_guard guard(v.lock);
    if (v.virtualRows()) return;
    names = v.selectedNames();}
    if (names.empty()) return;
    ShellItems items;
    Ref<IDataObject> data;
    if (!items.bind(v.host.path, h, names) || !items.data(h, data) || !exactFolder(v)) return;
    Ref<IDropSource> source;
    source.p = new DragSource(v);
    DWORD effect = 0;
    HRESULT hr = SHDoDragDrop(h, data.p, source.p, DROPEFFECT_COPY | DROPEFFECT_MOVE | DROPEFFECT_LINK, &effect);
    Wh_Log(L"Shell drag hr=%08lx effect=%lu", long(hr), effect);
    v.rescan = true;
}
struct Brush {
    HBRUSH b;
    explicit Brush(COLORREF c):b(CreateSolidBrush(c)) {}
    ~Brush() {
        if (b) DeleteObject(b);
    }
};
COLORREF background(const Options & o) {
    if (o.background == 3) return o.custom;
    bool dark = o.background == 2;
    if (o.background == 0) {
        DWORD light = 1, size = sizeof(light);
        RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
        dark = !light;
    }
    return dark ? RGB(22, 23, 26):RGB(255, 255, 255);
}
ULONG_PTR gdipToken = 0;
void roundPath(Gdiplus::GraphicsPath & path, const RECT & r, int radius) {
    using namespace Gdiplus;
    int d = std::min({2 * radius, int(r.right - r.left), int(r.bottom - r.top)});
    if (d <= 1) {
        path.AddRectangle(Rect(r.left, r.top, r.right - r.left, r.bottom - r.top));
        return;
    }
    path.AddArc(r.left, r.top, d, d, 180, 90);
    path.AddArc(r.right - d, r.top, d, d, 270, 90);
    path.AddArc(r.right - d, r.bottom - d, d, d, 0, 90);
    path.AddArc(r.left, r.bottom - d, d, d, 90, 90);
    path.CloseFigure();
}
bool smoothTile(HDC dc, const RECT & r, std::shared_ptr<Bitmap> const & image,
                int radius, int interpolation, COLORREF empty) {
    using namespace Gdiplus;
    if (!gdipToken) return false;
    Graphics g(dc);
    if (g.GetLastStatus() != Ok) return false;
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetInterpolationMode(interpolation == 0 ? InterpolationModeBilinear:
        interpolation == 1 ? InterpolationModeBicubic:InterpolationModeHighQualityBicubic);
    GraphicsPath path;
    roundPath(path, r, radius);
    SolidBrush fill(Color(255, GetRValue(empty), GetGValue(empty), GetBValue(empty)));
    g.FillPath(&fill, &path);
    if (image) {
        Gdiplus::Bitmap img(image->handle, nullptr);
        if (img.GetLastStatus() != Ok) return false;
        int w = r.right - r.left, h = r.bottom - r.top;
        int dw = std::min(w, std::max(1, (h * image->w + image->h / 2) / image->h));
        int dh = std::min(h, std::max(1, (w * image->h + image->w / 2) / image->w));
        int x = r.left + (w - dw) / 2, y = r.top + (h - dh) / 2;
        TextureBrush texture(&img, WrapModeClamp);
        texture.ScaleTransform(REAL(dw) / image->w, REAL(dh) / image->h, MatrixOrderAppend);
        texture.TranslateTransform(REAL(x), REAL(y), MatrixOrderAppend);
        g.SetClip(Rect(x, y, dw, dh));
        if (g.FillPath(&texture, &path) != Ok) return false;
    }
    return true;
}
bool cachedTile(View & v, HDC dc, HDC src, int index, const RECT & r, std::shared_ptr<Bitmap> const & image,
                int radius, int interpolation, COLORREF color, COLORREF placeholder) {
    constexpr size_t budget = 32 * 1024 * 1024;
    if (!src || !image || !gdipToken) return false;
    int w = r.right - r.left, h = r.bottom - r.top;
    size_t bytes = size_t(w) * h * 4;
    if (bytes > budget / 2) return false;
    auto it = v.renderCache.find(index);
    if (it != v.renderCache.end()) {
        auto & t = *it->second;
        if (t.image.lock() != image || t.w != w || t.h != h || t.radius != radius ||
           t.interpolation != interpolation || t.background != color) {
            v.renderBytes -= t.bytes();
            v.renderCache.erase(it);
            it = v.renderCache.end();
        }
    }
    if (it == v.renderCache.end()) {
        while (!v.renderCache.empty() && (v.renderBytes + bytes > budget || v.renderCache.size() >= 256)) {
            auto oldest = std::min_element(v.renderCache.begin(), v.renderCache.end(), [](auto & a, auto & b) {
                return a.second->stamp < b.second->stamp;
            });
            v.renderBytes -= oldest->second->bytes();
            v.renderCache.erase(oldest);
        }
        auto t = std::make_unique<RenderTile>();
        t->bitmap = CreateCompatibleBitmap(dc, w, h);
        if (!t->bitmap) return false;
        t->w = w;
        t->h = h;
        t->radius = radius;
        t->interpolation = interpolation;
        t->background = color;
        t->image = image;
        auto old = SelectObject(src, t->bitmap);
        if (!old || old == HGDI_ERROR) return false;
        RECT local{0, 0, w, h};
        Brush bg(color);
        FillRect(src, &local, bg.b);
        bool ok = smoothTile(src, local, image, radius, interpolation, placeholder);
        SelectObject(src, old);
        if (!ok) return false;
        v.renderBytes += bytes;
        it = v.renderCache.emplace(index, std::move(t)).first;
    }
    auto & t = *it->second;
    t.stamp = ++v.renderTick;
    auto old = SelectObject(src, t.bitmap);
    if (!old || old == HGDI_ERROR) return false;
    bool ok = BitBlt(dc, r.left, r.top, w, h, src, 0, 0, SRCCOPY) != FALSE;
    SelectObject(src, old);
    return ok;
}
void releasePaint(View & v) {
    if (v.back && v.oldBuffer) SelectObject(v.back, v.oldBuffer);
    if (v.buffer) DeleteObject(v.buffer);
    if (v.back) DeleteDC(v.back);
    v.back = nullptr;
    v.buffer = nullptr;
    v.oldBuffer = nullptr;
    v.bufferW = v.bufferH = 0;
    v.renderCache.clear();
    v.renderBytes = 0;
}
// Measure in the selected font. Prefer natural filename breaks, but split
// long tokens as well. Keep both halves of a UTF-16 surrogate pair together.
template<class Measure>
int nameRows(const std::wstring & name, int width, Measure fit, int * ends) {
    int n = int(name.size()), start = 0, rows = 0;
    while (start < n) {
        int count = std::clamp(fit(name.c_str() + start, n - start, width), 1, n - start);
        int end = start + count;
        if (end < n) {
            for (int j = end; j > start + count / 2; --j) {
                wchar_t ch = name[j - 1];
                if (ch == L' ' || ch == L'_' || ch == L'-') {
                    end = j;
                    break;
                }
            }
            if (name[end - 1] >= 0xd800 && name[end - 1] <= 0xdbff && name[end] >= 0xdc00 && name[end] <= 0xdfff)
                end += end == start + 1 ? 1:-1;
        }
        ends[rows++] = end;
        start = end;
    }
    return rows;
}
void hoverLabel(HDC dc, const std::wstring & name, Tile t, int scroll, int width, int height) {
    if (name.empty() || width < 18 || height < 12) return;
    int line = 12;
    LOGFONTW spec{};
    HFONT smaller = nullptr;
    HGDIOBJ original = nullptr;
    TEXTMETRICW metrics{};
    if (GetTextMetricsW(dc, &metrics) && GetObjectW(GetCurrentObject(dc, OBJ_FONT), sizeof(spec), &spec)) {
        spec.lfHeight = -std::max(1, int(metrics.tmHeight - metrics.tmInternalLeading) - 1);
        smaller = CreateFontIndirectW(&spec);
        if (smaller) original = SelectObject(dc, smaller);
    }
    if (GetTextMetricsW(dc, &metrics)) line = int(metrics.tmHeight) + 1;
    auto fit = [dc](const wchar_t * text, int length, int available) {
        int n = 0;
        SIZE sz{};
        if (GetTextExtentExPointW(dc, text, length, available, &n, nullptr, &sz)) return n;
        return std::min(length, std::max(1, available / 8));
    };
    // A filename is one directory component, never an entire path.
    std::vector<int> ends(name.size());
    int w = std::min(width - 4, std::max(24, t.w - 8));
    int rows = nameRows(name, w - 10, fit, ends.data());
    int room = std::min(height, std::max(t.h, 3 * line + 14));
    while (rows * line + 8 > room && w < width - 4) {
        w = std::min(width - 4, w + w / 2);
        rows = nameRows(name, w - 10, fit, ends.data());
    }
    int block = rows * line + 8;
    int left = std::clamp(t.x + (t.w - w) / 2, 2, width - w - 2);
    int top = std::clamp(t.y + t.h - scroll - 4 - block, 0, std::max(0, height - block));
    RECT badge{left, top, left + w, top + block};
    if (gdipToken) {
        Gdiplus::Graphics graphics(dc);
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::GraphicsPath path;
        roundPath(path, badge, 4);
        Gdiplus::SolidBrush tint(Gdiplus::Color(218, 66, 69, 74));
        graphics.FillPath(&tint, &path);
    } else
    {Brush shade(RGB(76, 79, 84));
    FillRect(dc, &badge, shade.b);}
    SetTextColor(dc, RGB(255, 255, 255));
    for (int row = 0, start = 0; row < rows; start = ends[row++]) {
        int y = top + 4 + row * line;
        RECT text{left + 5, y, left + w - 5, y + line};
        DrawTextW(dc, name.c_str() + start, ends[row] - start, &text, DT_NOPREFIX | DT_SINGLELINE | DT_CENTER | DT_VCENTER);
    }
    if (original) SelectObject(dc, original);
    if (smaller) DeleteObject(smaller);
}
bool videoRect(View & v, const VideoTarget & target, RECT & r) {
    std::lock_guard guard(v.lock);
    int id = target.index;
    if (v.parked || v.closing || id < 0 ||
       id >= int(v.files.size()) || id >= int(v.grid.tiles.size()) ||
       v.files[id].name != target.name || !v.files[id].playable() ||
       (v.files[id].video && !v.options.showVideos)) return false;
    if (target.enlarged) {
        if (v.fitted != id) return false;
        auto t = v.fittedTile();
        r = {t.x, t.y, t.x + t.w, t.y + t.h};
        return t.w > 0 && t.h > 0;
    }
    if (v.fitted >= 0) return false;
    auto t = v.grid.tiles[id];
    int y = t.y - v.grid.scroll;
    r = {t.x, y, t.x + t.w, y + t.h};
    return r.bottom > v.viewportTop() && y < v.grid.height;
}
bool requestPlay(InlineVideo & video) {
    if (video.requested) return true;
    MFP_MEDIAPLAYER_STATE state = MFP_MEDIAPLAYER_STATE_EMPTY;
    if (FAILED(video.player->GetState(&state))) return false;
    if (state == MFP_MEDIAPLAYER_STATE_EMPTY) return true;
    // Configure sound after the media item becomes ready and before Play.
    if (FAILED(video.player->SetMute(video.muted)) && video.muted) return false;
    video.requested = true;
    return !FAILED(video.player->Play());
}
void applyMovieRegion(View & v, InlineVideo & video);
std::shared_ptr<GifPlayer> openGif(View & v, const VideoTarget & target, const std::wstring & path) {
    if (!gdipToken) return {};
    UINT frames = 0;
    Shape shape{0, 0};
    U bytes = 0, modified = 0;
    Options options;
    {
        std::lock_guard guard(v.lock);
        int i = target.index;
        if (i < 0 || i >= int(v.files.size()) || v.files[i].name != target.name) return {};
        frames = v.files[i].gifFrames;
        shape = v.sizes[i];
        bytes = v.files[i].fileSize;
        modified = v.files[i].modified;
        options = v.options;
        if (v.themeOverride) options.background = v.themeOverride;
    }
    // A conservative reservation based on a full RGBA canvas for every frame.
    // Avoid large synchronous decoder loads inside Explorer.
    if (frames < 2 || frames > 4096 || shape.w <= 0 || shape.h <= 0 ||
       shape.w > 8192 || shape.h > 8192 || bytes > 64ULL * 1024 * 1024) return {};
    WIN32_FILE_ATTRIBUTE_DATA attrs{};
    if (!GetFileAttributesExW(ioName(path).c_str(), GetFileExInfoStandard, &attrs) || !permitted(attrs.dwFileAttributes) ||
       ((U(attrs.nFileSizeHigh) << 32) | attrs.nFileSizeLow) != bytes ||
       ((U(attrs.ftLastWriteTime.dwHighDateTime) << 32) | attrs.ftLastWriteTime.dwLowDateTime) != modified) return {};
    U need = 4ULL * shape.w * shape.h * frames;
    if (need > gifBudget) return {};
    auto gif = std::make_shared<GifPlayer>();
    U used = gifReserved.load();
    do {
        if (used > gifBudget - need) return {};
    } while (!gifReserved.compare_exchange_weak(used, used + need));
    gif->reserved = need;
    gif->color = background(options);
    gif->image.reset(Gdiplus::Image::FromFile(ioName(path).c_str(), FALSE));
    if (!gif->image || gif->image->GetLastStatus() != Gdiplus::Ok) return {};
    auto & img = *gif->image;
    if (img.GetFrameDimensionsCount() != 1 || img.GetFrameDimensionsList(&gif->dimension, 1) != Gdiplus::Ok) return {};
    UINT actual = img.GetFrameCount(&gif->dimension), w = img.GetWidth(), h = img.GetHeight();
    if (actual != frames || w != UINT(shape.w) || h != UINT(shape.h)) return {};
    // The delay property contains one unsigned LONG per frame, in hundredths of a second.
    UINT propertySize = img.GetPropertyItemSize(PropertyTagFrameDelay);
    std::vector<BYTE> storage;
    const Gdiplus::PropertyItem * delay = nullptr;
    if (propertySize >= sizeof(Gdiplus::PropertyItem) && propertySize <= sizeof(Gdiplus::PropertyItem) + 4 * frames + 64) {
        storage.resize(propertySize);
        auto item = reinterpret_cast<Gdiplus::PropertyItem*>(storage.data());
        if (img.GetPropertyItem(PropertyTagFrameDelay, propertySize, item) == Gdiplus::Ok &&
           item->type == PropertyTagTypeLong && item->length >= 4 * frames && item->value) {
            auto base = reinterpret_cast<uintptr_t>(storage.data()), value = reinterpret_cast<uintptr_t>(item->value);
            if (value >= base && value - base <= storage.size() && 4ULL * frames <= storage.size() - (value - base)) delay = item;
        }
    }
    for (UINT i = 0; i < frames; ++i) {
        UINT cs = 10;
        if (delay) std::memcpy(&cs, static_cast<const BYTE*>(delay->value) + 4ULL * i, 4);
        gif->clock.append(cs);
    }
    gif->clock.last = clockMs();
    return gif;
}
void startMovie(View & v, HWND parent, VideoTarget target, int origin = 0, InlineVideo * slot = nullptr, bool forceMute = false) {
    auto & video = slot ?*slot:v.movie;
    if (video.busy || video.active()) return;
    {std::lock_guard guard(v.lock);
    video.muted = forceMute || v.options.muted;}
    video.origin = origin;
    video.requested = false;
    video.playNumber = 1;
    if (!slot) v.intent.attempted = true;
    const auto path = mediaPath(v.host.path, target.name);
    RECT r{};
    if (!videoRect(v, target, r) || !permitted(GetFileAttributesW((gifName(path.c_str()) ? ioName(path):path).c_str()))) return;
    video.busy = true;
    video.target = std::move(target);
    video.target.rect = r;
    // Resolve only when requested. A missing Media Feature Pack must not
    // prevent Explorer or the image gallery from loading.
    bool animated = false;
    {
        std::lock_guard guard(v.lock);
        int i = video.target.index;
        animated = i >= 0 && i < int(v.files.size()) && v.files[i].gifFrames > 1 && !v.files[i].video;
    }
    if (animated) video.gif = openGif(v, video.target, path);
    auto library = animated ? nullptr:acquireMediaModule();
    using CreatePlayer = HRESULT (WINAPI*)(LPCWSTR, BOOL, DWORD, IMFPMediaPlayerCallback*, HWND, IMFPMediaPlayer * *);
    auto create = library ? reinterpret_cast<CreatePlayer>(GetProcAddress(library, "MFPCreateMediaPlayer")):nullptr;
    if (create || video.active()) video.child = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | WS_DISABLED | WS_CLIPSIBLINGS,
        r.left, r.top, r.right - r.left, r.bottom - r.top, parent, nullptr, GetModuleHandleW(nullptr), nullptr);
    IMFPMediaPlayer * player = nullptr;
    bool subclassed = video.child && SetWindowSubclass(video.child, movieProc, 1, reinterpret_cast<DWORD_PTR>(&video));
    if (subclassed && create) {
        if (FAILED(create(path.c_str(), FALSE, 0, nullptr, video.child, &player)) && player) {
            player->Shutdown();
            player->Release();
            player = nullptr;
        }
    }
    video.player = player;
    bool live = subclassed && video.active() && IsWindow(video.child) && !v.closing && !v.parked &&
        IsWindowVisible(v.host.tab) && GetForegroundWindow() == v.host.frame;
    bool ready = false;
    if (animated) {
        ready = live && SetTimer(parent, gifTimer, 15, nullptr);
        if (ready) {
            video.duration = video.gif->clock.duration() * 10000;
            video.started = true;
            video.gif->clock.last = clockMs();
        }
    }
    if (!animated) {
        ready = live && player && requestPlay(video) && (slot || SetTimer(parent, videoTimer, 100, nullptr));
    }
    if (ready) {
        video.began = clockMs();
        applyMovieRegion(v, video);
        SetWindowPos(video.child, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
        video.bar = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | WS_DISABLED | WS_CLIPSIBLINGS,
            0, 0, 1, 1, parent, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (video.bar && !SetWindowSubclass(video.bar, progressProc, 1, reinterpret_cast<DWORD_PTR>(&video))) {
            DestroyWindow(video.bar);
            video.bar = nullptr;
        }
        video.tip = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | WS_DISABLED | WS_CLIPSIBLINGS,
            0, 0, 1, 1, parent, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (video.tip && !SetWindowSubclass(video.tip, progressProc, 1, reinterpret_cast<DWORD_PTR>(&video))) {
            DestroyWindow(video.tip);
            video.tip = nullptr;
        }
        if (!animated) video.sound = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT, L"STATIC", L"", WS_CHILD | WS_DISABLED | WS_CLIPSIBLINGS,
            0, 0, 1, 1, parent, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (video.sound && !SetWindowSubclass(video.sound, roundButtonProc, 1, reinterpret_cast<DWORD_PTR>(&video))) {
            DestroyWindow(video.sound);
            video.sound = nullptr;
        }
        positionSound(video, v.px(24), v.grid.height, v.viewportTop());
    } else {
        {std::lock_guard guard(v.lock);
        v.previewError = video.target.index;}
        closeMovie(video, parent);
    }
    video.busy = false;
}
U mediaTime(IMFPMediaPlayer * p, bool duration) {
    PROPVARIANT value{};
    auto hr = duration ? p->GetDuration(MFP_POSITIONTYPE_100NS, &value):
                     p->GetPosition(MFP_POSITIONTYPE_100NS, &value);
    U n = 0;
    if (!FAILED(hr)) {
        if (value.vt == VT_UI8) n = value.uhVal.QuadPart;
        else if (value.vt == VT_I8 && value.hVal.QuadPart > 0) n = U(value.hVal.QuadPart);
    }
    PropVariantClear(&value);
    return n <= 0x7fffffffffffffffULL ? n:0;
}
bool seekMovie(InlineVideo & video, U time) {
    if (auto gif = video.gif) {
        gif->clock.seek(time / 10000, clockMs());
        if (!gif->select()) return false;
        video.position = gif->clock.position * 10000;
        video.lastSeek = clockMs();
        if (video.child) InvalidateRect(video.child, nullptr, FALSE);
        return true;
    }
    PROPVARIANT value{};
    value.vt = VT_I8;
    value.hVal.QuadPart = static_cast<long long>(time);
    if (FAILED(video.player->SetPosition(MFP_POSITIONTYPE_100NS, &value))) return false;
    video.lastSeek = clockMs();
    video.position = time;
    return true;
}
U timeAt(const InlineVideo & video, int x) {
    auto r = video.track;
    int width = int(r.right - r.left) - 1;
    if (width <= 0 || !video.duration) return 0;
    U offset = U(std::clamp(x - int(r.left), 0, width));
    U length = video.duration - 1;
    return length / width * offset + (length % width) * offset / width;
}
void showProgress(InlineVideo & video, bool hover, POINT pt = {-1, -1}) {
    auto r = video.track;
    hover = hover && pt.y >= video.viewportTop;
    bool visible = (hover || video.scrubbing) && video.duration && r.right - r.left >= 12 &&
        r.bottom - r.top >= video.thickness;
    if (video.bar && visible != video.barShown) {
        if (visible) SetWindowPos(video.bar, HWND_TOP, r.left, (r.top + r.bottom - video.thickness) / 2,
            r.right - r.left, video.thickness, SWP_SHOWWINDOW | SWP_NOACTIVATE);
        else ShowWindow(video.bar, SW_HIDE);
    }
    video.barShown = visible;
    bool tip = visible && (video.scrubbing || PtInRect(&r, pt));
    bool soundHover = hover && video.sound && video.soundReady;
    if (video.sound && video.soundShown != soundHover) ShowWindow(video.sound, soundHover ? SW_SHOWNOACTIVATE:SW_HIDE);
    if (video.tip && !tip && video.tipShown) ShowWindow(video.tip, SW_HIDE);
    video.soundShown = soundHover;
    if (tip && (!video.tipShown || video.tipX != pt.x)) {
        video.tipX = pt.x;
        U sec = timeAt(video, pt.x) / 10000000;
        if (sec >= 3600) swprintf(video.timestamp, 32, L"%llu:%02llu:%02llu", sec / 3600, sec / 60 % 60, sec % 60);
        else swprintf(video.timestamp, 32, L"%llu:%02llu", sec / 60, sec % 60);
        if (video.tip) {
            int d = video.unit;
            int w = std::min(int(r.right - r.left), int(wcslen(video.timestamp) + 2) * d / 3);
            int h = d * 5 / 6;
            int x = std::clamp(int(pt.x) - w / 2, int(r.left), int(r.right) - w);
            int y = std::max({video.viewportTop, int(video.target.rect.top), int(r.top) - h});
            if (!video.tipShown || w != video.tipWidth) {
                auto shape = CreateRoundRectRgn(0, 0, w + 1, h + 1, d / 3, d / 3);
                if (shape && !SetWindowRgn(video.tip, shape, FALSE)) DeleteObject(shape);
                video.tipWidth = w;
            }
            SetWindowPos(video.tip, HWND_TOP, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
            InvalidateRect(video.tip, nullptr, FALSE);
        }
    }
    video.tipShown = tip;
}
void scrubTo(InlineVideo & video, int x, bool commit) {
    auto r = video.track;
    int width = int(r.right - r.left) - 1;
    if (width <= 0 || !video.duration) return;
    video.position = timeAt(video, x);
    video.probeAfter = 0;
    video.rewinding = false;
    if (commit || clockMs() - video.lastSeek >= 70) seekMovie(video, video.position);
    if (video.bar) InvalidateRect(video.bar, nullptr, FALSE);
}
void updateMovie(View & v, HWND parent, bool pause, InlineVideo * slot = nullptr) {
    auto & video = slot ?*slot:v.movie;
    if (!video.active() || video.busy) return;
    // A media call may dispatch another window message on this thread.
    struct UpdateScope {
        InlineVideo & clip;
        explicit UpdateScope(InlineVideo & c):clip(c) {
            clip.busy = true;
        }
        ~UpdateScope() {
            clip.busy = false;
        }
    }
    updating(video);
    RECT r{};
    if (!video.child || !IsWindowVisible(video.child) || GetForegroundWindow() != v.host.frame ||
       !videoRect(v, video.target, r)) {
        closeMovie(video, parent);
        return;
    }
    if (auto gif = video.gif) {
        bool loop, cycle;
        int plays;
        {
            std::lock_guard guard(v.lock);
            loop = v.options.loopVideos;
            cycle = v.options.trigger == 2 && v.options.cycleVisible && video.origin == 2;
            plays = v.options.playsPerVideo;
        }
        U completed = gif->clock.advance(clockMs(), video.scrubbing);
        if (completed) {
            bool repeatGroup = cycle && loop && v.intent.eligible == 1;
            if (cycle && !repeatGroup && completed >= U(std::max(0, plays - video.playNumber + 1))) {
                v.intent.seen.insert(video.target.index);
                v.intent.completed = true;
                v.intent.attempted = false;
                v.intent.since = clockMs();
                closeMovie(video, parent);
                return;
            }
            if (!cycle && !loop) {
                closeMovie(video, parent);
                return;
            }
            if (cycle) video.playNumber = 1 + int((U(video.playNumber - 1) + completed) % U(std::max(1, plays)));
        }
        if (pause) gif->clock.paused = !gif->clock.paused;
        UINT old = gif->shown;
        if (!gif->select()) {
            closeMovie(video, parent);
            return;
        }
        if (old != gif->shown) InvalidateRect(video.child, nullptr, FALSE);
        if (!video.scrubbing) video.position = gif->clock.position * 10000;
    } else
    {
    MFP_MEDIAPLAYER_STATE state = MFP_MEDIAPLAYER_STATE_EMPTY;
    bool valid = requestPlay(video) && !FAILED(video.player->GetState(&state));
    bool loop, cycle;
    int plays;
    {
        std::lock_guard guard(v.lock);
        loop = v.options.loopVideos;
        cycle = v.options.trigger == 2 && v.options.cycleVisible && video.origin == 2;
        plays = v.options.playsPerVideo;
    }
    // A one-item Auto group can repeat on its existing surface too.
    bool repeatGroup = cycle && loop && v.intent.eligible == 1;
    bool replay = cycle ? video.playNumber < plays || repeatGroup : loop;
    if (valid && video.started && state == MFP_MEDIAPLAYER_STATE_STOPPED) {
        // A slow decoder or a late timer can still reach the end before the seek.
        video.rewinding = false;
        cancelRewind(video, parent);
        if (replay && !video.scrubbing && seekMovie(video, 0) && !FAILED(video.player->Play())) {
            if (cycle) video.playNumber = video.playNumber < plays ? video.playNumber + 1:1;
            video.started = false;
            video.began = clockMs();
            if (video.bar) InvalidateRect(video.bar, nullptr, FALSE);
            return;
        }
        if (cycle && !video.scrubbing) {
            auto & a = v.intent;
            a.seen.insert(video.target.index);
            a.completed = true;
            a.attempted = false;
            a.since = clockMs();
            closeMovie(video, parent);
            return;
        }
    }
    if (!valid ||
       (state != MFP_MEDIAPLAYER_STATE_PLAYING && state != MFP_MEDIAPLAYER_STATE_PAUSED &&
        (video.started || clockMs() - video.began > 5000))) {
        if (!video.started) {
            std::lock_guard guard(v.lock);
            v.previewError = video.target.index;
        }
        if (video.origin == 2 && v.intent.cycling) {
            v.intent.seen.insert(video.target.index);
            v.intent.attempted = false;
        }
        closeMovie(video, parent);
        return;
    }
    if (state == MFP_MEDIAPLAYER_STATE_PLAYING || state == MFP_MEDIAPLAYER_STATE_PAUSED) {
        video.started = true;
        if (!video.duration) video.duration = mediaTime(video.player, true);
        // Avoid the renderer clearing its surface at end-of-stream. Seek on
        // the running player, leaving its child windows and audio state intact.
        // Confirm an asynchronous rewind before counting another play.
        U now = clockMs();
        if (video.rewinding && !video.scrubbing && mediaTime(video.player, false) < video.duration / 2) {
            video.rewinding = false;
            if (cycle) video.playNumber = video.playNumber < plays ? video.playNumber + 1:1;
            replay = cycle ? video.playNumber < plays || repeatGroup : loop;
        }
        if (!replay || pause || video.scrubbing || state != MFP_MEDIAPLAYER_STATE_PLAYING) {
            cancelRewind(video, parent);
        } else if (!video.rewinding && video.duration >= 2000000 && now >= video.probeAfter &&
                 (!video.lastSeek || now - video.lastSeek >= 60)) {
            U at = mediaTime(video.player, false);
            U left = video.duration - std::min(at, video.duration);
            // 100 ns units. Aim for 24 ms before the end, never more than
            // 5 percent of a short clip. Only use a finer timer near the end.
            U lead = std::min<U>(240000, video.duration / 20);
            if (left <= lead) {
                cancelRewind(video, parent);
                if (seekMovie(video, 0)) {
                    video.rewinding = true;
                    if (video.bar) InvalidateRect(video.bar, nullptr, FALSE);
                }
            } else if (left <= 1700000) {
                UINT id = rewindBase + UINT(video.target.index);
                UINT delay = UINT(std::max<U>(10, (left - lead) / 10000));
                if (SetTimer(parent, id, delay, nullptr)) video.rewindTimer = id;
            } else {
                video.probeAfter = now + left / 10000 - 165;
            }
        }
        if (pause) {
            if (state == MFP_MEDIAPLAYER_STATE_PLAYING) video.player->Pause();
            else video.player->Play();
        }
    }
    }
    if (!EqualRect(&r, &video.target.rect) || video.viewportTop != v.viewportTop()) {
        video.target.rect = r;
        SetWindowPos(video.child, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOACTIVATE);
        positionSound(video, v.px(24), v.grid.height, v.viewportTop());
    }
    applyMovieRegion(v, video);
    POINT pt{};
    bool hover = GetCursorPos(&pt) != 0;
    if (hover) {
        auto under = WindowFromPoint(pt);
        hover = (under == parent || IsChild(parent, under)) && ScreenToClient(parent, &pt) &&
            PtInRect(&video.target.rect, pt);
    }
    showProgress(video, hover, pt);
    if (video.barShown && !video.scrubbing && (!video.lastSeek || clockMs() - video.lastSeek > 180)) {
        if (video.player) video.position = std::min(video.duration, mediaTime(video.player, false));
        if (video.bar) InvalidateRect(video.bar, nullptr, FALSE);
    }
}
void stopParallel(View & v, HWND h, bool hold) {
    v.groupStopped = hold;
    if (v.updatingGroup) {
        v.stopGroup = true;
        return;
    }
    v.updatingGroup = true;
    for (auto & entry:v.parallel) closeMovie(entry.second, h);
    v.parallel.clear();
    v.tried.clear();
    v.lastLaunch = 0;
    v.groupFocus = -1;
    v.updatingGroup = false;
    v.stopGroup = false;
}
// A nested wheel or focus event may request teardown while a message
// handler still holds a reference to an element of the player map.
struct PlayerAccess {
    View & view;
    HWND parent;
    bool owns;
    PlayerAccess(View & v, HWND h, bool group):view(v), parent(h), owns(group && !v.updatingGroup) {
        if (owns) view.updatingGroup = true;
    }
    ~PlayerAccess() {
        if (!owns) return;
        view.updatingGroup = false;
        if (view.stopGroup) stopParallel(view, parent, view.groupStopped);
    }
};
void parallelTick(View & v, HWND h, U now, int mode, bool active) {
    if (v.updatingGroup) return;
    auto & a = v.intent;
    int scroll, interval;
    std::vector<std::pair<double, VideoTarget>> visible;
    std::vector<int> departed;
    {
        std::lock_guard guard(v.lock);
        auto & g = v.grid;
        scroll = g.scroll;
        interval = v.options.startInterval;
        active = active && !v.motion.running() && v.gesture == Gesture::None;
        if (active && !v.groupStopped) {
            // Inspect the previous slots directly. Copy names only for new arrivals.
            for (auto& [id, name]:v.tried) {
                if (id >= int(g.tiles.size()) || id >= int(v.files.size()) ||
                   !v.files[id].playable() || (v.files[id].video && !v.options.showVideos) || v.files[id].name != name ||
                   g.tiles[id].y >= scroll + g.height || g.tiles[id].y + g.tiles[id].h <= scroll + v.viewportTop())
                    departed.push_back(id);
            }
            for (int id:departed) v.tried.erase(id);
        }
        if (active && !v.groupStopped) g.visit(0, [&](int i, Tile t) {
            if (!v.files[i].playable() || (v.files[i].video && !v.options.showVideos) || v.tried.count(i)) return;
            int y = t.y - scroll;
            if (std::min(g.height, y + t.h) <= std::max(v.viewportTop(), y)) return;
            double dx = 2. * t.x + t.w - g.width, dy = 2. * y + t.h - g.height;
            visible.push_back({dx * dx + dy * dy, {i, v.files[i].name, {}}});
        });
    }
    if (!active || mode != a.mode || scroll != a.scroll) {
        stopParallel(v, h, false);
        a.mode = mode;
        a.scroll = scroll;
        a.since = now;
        a.candidate = {};
        a.seen.clear();
        a.completed = a.cycling = a.attempted = false;
        return;
    }
    if (v.groupStopped || now < a.since || now - a.since < 400 || v.movie.active()) return;
    std::sort(visible.begin(), visible.end(), [](const auto & l, const auto & r) {
        return l.first == r.first ? l.second.index < r.second.index:l.first < r.first;
    });
    v.updatingGroup = true;
    struct Reset {
        View & view;
        ~Reset() {
            view.updatingGroup = false;
        }
    };
    {
        Reset reset{v};
        for (int id:departed) {
            auto node = v.parallel.find(id);
            if (node != v.parallel.end()) {
                closeMovie(node->second, h);
                v.parallel.erase(node);
            }
        }
        for (auto it = v.parallel.begin(); it != v.parallel.end() && !v.stopGroup;) {
            auto & clip = it->second;
            updateMovie(v, h, false, &clip);
            if (!clip.active()) it = v.parallel.erase(it);
            else ++it;
        }
        // Yield between expensive opens, without imposing a fixed player limit.
        U batchStart = clockMs();
        for (auto & entry:visible) {
            auto & target = entry.second;
            if (v.stopGroup || v.closing || v.parked || GetForegroundWindow() != v.host.frame) break;
            if (clockMs() - batchStart >= 25) break;
            if (mode == 4 && v.lastLaunch && (now < v.lastLaunch || now - v.lastLaunch < U(interval))) break;
            int id = target.index;
            bool silence = std::any_of(v.parallel.begin(), v.parallel.end(), [](const auto & e) {
                return e.second.player != nullptr;
            });
            v.tried.emplace(id, target.name);
            auto & clip = v.parallel[id];
            startMovie(v, h, std::move(target), mode, &clip, silence);
            if (!clip.active()) {
                v.parallel.erase(id);
                continue;
            }
            if (v.parallel.size() == 1) v.groupFocus = id;
            v.lastLaunch = now;
            if (mode == 4) break;
        }
    }
    if (v.stopGroup) stopParallel(v, h, v.groupStopped);
}
void previewTick(View & v, HWND h, U now, POINT cursor) {
    auto & a = v.intent;
    auto & video = v.movie;
    if (video.busy || video.scrubbing || v.updatingGroup) return;
    int mode = 0, delay = 0, scroll = 0;
    VideoTarget next;
    bool active = !v.closing && !v.parked && !v.modal && IsWindowVisible(h) &&
        IsWindowVisible(v.host.tab) && GetForegroundWindow() == v.host.frame;
    {std::lock_guard guard(v.lock);
    mode = v.fitted < 0 ? v.options.trigger:0;}
    if (!active) v.foregroundReady = false;
    else if (!v.foregroundReady) {
        v.foregroundReady = true;
        a.since = now;
        a.attempted = false;
    }
    if (mode >= 3) {
        if (video.active() && video.origin) closeMovie(video, h);
        parallelTick(v, h, now, mode, active);
        return;
    }
    if (a.mode >= 3 || !v.parallel.empty()) stopParallel(v, h, false);
    {
        std::lock_guard guard(v.lock);
        auto & g = v.grid;
        delay = mode == 1 ? v.options.hoverDelay:400;
        scroll = g.scroll;
        a.eligible = 0;
        bool cycle = mode == 2 && v.options.cycleVisible;
        if (!active || mode != a.mode || scroll != a.scroll || cycle != a.cycling || v.motion.running()) {
            a.seen.clear();
            a.completed = false;
            if (cycle != a.cycling) a.attempted = false;
            a.cycling = cycle;
        }
        if (active && mode && v.gesture == Gesture::None && !v.motion.running()) {
            int id = -1;
            if (mode == 1) {
                if (cursor.x >= 0 && cursor.y >= v.viewportTop() && cursor.x < g.width && cursor.y < g.height)
                    id = v.galleryHit(cursor.x, cursor.y);
            } else {
                double best = 1e30, anyBest = 1e30;
                int first = -1;
                g.visit(0, [&](int i, Tile t) {
                    if (!v.files[i].playable() || (v.files[i].video && !v.options.showVideos)) return;
                    int y = t.y - scroll;
                    int visible = std::min(g.height, y + t.h) - std::max(v.viewportTop(), y);
                    if (visible * 2 < std::min(g.height, t.h)) return;
                    ++a.eligible;
                    double dx = 2. * t.x + t.w - g.width, dy = 2. * y + t.h - g.height;
                    double score = dx * dx + dy * dy;
                    if (score < anyBest) {
                        anyBest = score;
                        first = i;
                    }
                    if (cycle && a.seen.count(i)) return;
                    if (cycle && a.attempted && scroll == a.scroll && i == a.candidate.index && v.files[i].name == a.candidate.name) score = -1;
                    if (score < best) {
                        best = score;
                        id = i;
                    }
                });
                if (cycle && id < 0 && first >= 0 && a.completed && v.options.loopVideos) {
                    a.seen.clear();
                    a.completed = false;
                    id = first;
                }
            }
            if (id >= 0 && id < int(v.files.size()) && v.files[id].playable() &&
               (!v.files[id].video || v.options.showVideos)) {
                next.index = id;
                next.name = v.files[id].name;
            }
        }
    }
    bool changed = mode != a.mode || scroll != a.scroll || a.candidate.index != next.index || a.candidate.name != next.name;
    if (changed) {
        a.mode = mode;
        a.scroll = scroll;
        a.since = now;
        a.candidate = std::move(next);
        a.attempted = false;
    }
    if (video.active() && video.origin && (video.origin != mode || video.target.index != a.candidate.index ||
        video.target.name != a.candidate.name || !active)) {
        closeMovie(video, h);
        return;
    }
    if (video.active()) {
        a.attempted = true;
        return;
    }
    if (!a.attempted && a.candidate.index >= 0 && now >= a.since && now - a.since >= U(delay)) {
        startMovie(v, h, a.candidate, mode);
        if (a.cycling && !video.active()) a.seen.insert(a.candidate.index);
    }
}
void drawHeader(View & v, HDC dc, COLORREF color, bool dark);
struct DrawItem {
    Tile tile;
    int index = 0;
    std::shared_ptr<Bitmap> image;
    std::wstring name;
    bool selected = false, failed = false, video = false, previewError = false;
};
void draw(View & v, HDC dc, int w, int h, int dirtyLeft = 0) {
    Options o;
    std::vector<DrawItem> items;
    int badgeSize = 0;
    bool photo = false, library = false;
    int contentTop = 0;
    int filmWidth = 0, filmThumb = 0, filmPos = 0, filmRight = w;
    size_t filmBegin = 0;
    int scroll = 0, label = 0, rail = 0, thumbY = 0, thumbHeight = 0, radius = 0, hover = -1;
    bool canScroll = false, listed = false, scanError = false, marquee = false;
    RECT selectionRect{};
    {
        std::lock_guard guard(v.lock);
        // WM_SIZE requests geometry. Painting consumes only published geometry.
        library = v.wantLibrary;
        contentTop = v.viewportTop();
        auto & g = v.grid;
        o = v.options;
        if (v.themeOverride) o.background = v.themeOverride;
        radius = v.px(o.radius);
        badgeSize = v.px(24);
        scroll = g.scroll;
        label = g.label;
        rail = g.rail;
        canScroll = g.maximum() > 0;
        thumbY = g.thumbY();
        thumbHeight = g.thumb();
        listed = v.listed && !(v.layoutPending && v.grid.tiles.empty() && !v.files.empty());
        scanError = v.scanError;
        marquee = v.gesture == Gesture::Marquee;
        if (marquee) selectionRect = {std::min(v.startX, v.marqueeX), std::min(v.marqueeY, v.marqueeEndY) - scroll,
            std::max(v.startX, v.marqueeX), std::max(v.marqueeY, v.marqueeEndY) - scroll};
        if (o.hoverNames && !label && v.gesture == Gesture::None) {
            hover = v.galleryHit(v.hoverX, v.hoverY);
        }
        auto append = [&](int i, Tile t) {
            auto & p = v.files[i];
            items.push_back({t, i, p.image, (label || i == hover || (p.playable() && p.failed)) ? leafName(p.name):L"", v.selection.contains(i), p.failed, p.playable(), v.previewError == i});
        };
        if (v.fitted >= 0) {
            photo = true;
            scroll = label = rail = 0;
            canScroll = marquee = false;
            hover = -1;
            append(v.fitted, v.fittedTile());
            items.back().selected = false;
        } else g.visit(0, append);
        filmBegin = items.size();
        if (v.hasFilm()) {
            filmWidth = v.filmWidth();
            filmRight = v.filmRight();
            int height = h - v.filmInset();
            if (filmWidth && v.filmLimit()) {
                filmThumb = std::min(height, std::max(v.px(16), int(1LL * height * height / (height + v.filmLimit()))));
                filmPos = v.filmInset() + int(1LL * v.filmTop() * (height - filmThumb) / v.filmLimit());
            }
            v.visitFilm([&](int i, Tile t) {
                append(i, t);
                items.back().selected = i == (photo ? v.fitted:v.selection.focus);
            });
        }
        ++v.paints;
    }
    static thread_local U themeAt = 0;
    static thread_local COLORREF themeColor = 0;
    COLORREF color;
    if (o.background == 0) {
        if (!themeAt || clockMs() >= themeAt) {
            themeColor = background(o);
            themeAt = clockMs() + 1000;
        }
        color = themeColor;
    } else color = background(o);
    bool dark = ((color & 255) + ((color >> 8) & 255) + ((color >> 16) & 255)) < 3 * 128;
    v.paintedDark = dark;
    auto placeholder = dark ? RGB(40, 42, 46):RGB(225, 227, 230);
    Brush bg(color), empty(placeholder), accent(RGB(32, 152, 244)), thumb(dark ? RGB(161, 161, 161):RGB(136, 136, 136));
    Brush track(dark ? RGB(44, 44, 44):RGB(243, 243, 243));
    RECT all{0, 0, w, h};
    if (!filmWidth || dirtyLeft < w - filmWidth) FillRect(dc, &all, bg.b);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, dark ? RGB(232, 233, 235):RGB(28, 30, 35));
    SetStretchBltMode(dc, HALFTONE);
    SetBrushOrgEx(dc, 0, 0, nullptr);
    auto font = SelectObject(dc, GetStockObject(DEFAULT_GUI_FONT));
    int contentClip = contentTop > 0 ? SaveDC(dc):0;
    if (contentClip) IntersectClipRect(dc, 0, contentTop, w, h);
    if (items.empty()) {
        auto msg = !listed ? L"Reading folder...":scanError ? L"Could not read this folder.":
            library ? L"No available likes. Hover a photo or video and click its heart.":L"No media found.";
        DrawTextW(dc, msg, -1, &all, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
    }
    HDC src = CreateCompatibleDC(dc);
    int drawn = 0;
    for (auto & p:items) {
        // Paint a separate opaque lane over the main image, even while panned.
        bool strip = size_t(&p - items.data()) >= filmBegin;
        if (filmWidth && strip && &p == &items[filmBegin]) {
            RECT lane{filmRight - filmWidth, 0, filmRight, h};
            FillRect(dc, &lane, bg.b);
        }
        bool mainPhoto = photo && &p == items.data();
        if (mainPhoto && filmWidth && dirtyLeft >= w - filmWidth) continue;
        auto t = p.tile;
        int y = t.y - (strip ? 0:scroll);
        RECT r{t.x, y, t.x + t.w, y + t.h};
        bool copied = false;
        // A zoomed photo is drawn straight into the pane-sized buffer. Never
        // allocate a scaled bitmap for the potentially much larger offscreen area.
        if (mainPhoto) copied = false;
        else if (strip && radius) copied = smoothTile(dc, r, p.image, radius, o.interpolation, placeholder);
        else if (strip) copied = false;
        else if (p.image && v.parked) copied = smoothTile(dc, r, p.image, radius, o.interpolation, placeholder);
        else if (p.image) copied = cachedTile(v, dc, src, p.index, r, p.image, radius, o.interpolation, color, placeholder);
        else if (radius) copied = smoothTile(dc, r, {}, radius, o.interpolation, placeholder);
        if (copied) {
            if (p.image) ++drawn;
        }
        else {
            FillRect(dc, &r, empty.b);
            if (src && p.image) {
                auto & b = *p.image;
                int dw = mainPhoto ? t.w:std::min(t.w, std::max(1, (t.h * b.w + b.h / 2) / b.h));
                int dh = mainPhoto ? t.h:std::min(t.h, std::max(1, (t.w * b.h + b.w / 2) / b.w));
                auto old = SelectObject(src, b.handle);
                if (old && old != HGDI_ERROR) {
                    if (StretchBlt(dc, t.x + (t.w - dw) / 2, y + (t.h - dh) / 2, dw, dh, src, 0, 0, b.w, b.h, SRCCOPY)) ++drawn;
                    SelectObject(src, old);
                }
            }
        }
        if (!p.image && p.failed && (!strip && (!photo || mainPhoto))) {
            const auto * text = p.video && !label ? p.name.c_str():L"No preview";
            DrawTextW(dc, text, -1, &r, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
        }
        if (p.video) {
            int d = strip ? std::min({badgeSize * 2 / 3, t.w / 2, t.h * 2 / 3}):
                std::min({badgeSize, t.w / 3, t.h / 3});
            if (d >= 9) {
                int bx = t.x + d / 3, by = y + d / 3;
                if (gdipToken) {
                    Gdiplus::Graphics graphics(dc);
                    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                    Gdiplus::SolidBrush tint(Gdiplus::Color(166, 25, 26, 29));
                    Gdiplus::SolidBrush ink(Gdiplus::Color(250, 255, 255, 255));
                    graphics.FillEllipse(&tint, bx, by, d, d);
                    Gdiplus::Point triangle[] = {{bx + d * 39 / 100, by + d / 4}, {bx + d * 39 / 100, by + 3 * d / 4}, {bx + 3 * d / 4, by + d / 2}};
                    graphics.FillPolygon(&ink, triangle, 3);
                } else
                {
                    RECT box{bx, by, bx + d, by + d};
                    Brush shade(RGB(44, 45, 48));
                    FillRect(dc, &box, shade.b);
                    auto old = SetTextColor(dc, RGB(255, 255, 255));
                    DrawTextW(dc, L"\x25B6", -1, &box, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
                    SetTextColor(dc, old);
                }
            }
        }
        if (p.previewError && p.video && (!strip && (!photo || mainPhoto))) {
            RECT notice{r.left, r.top + (t.h - 22) / 2, r.right, r.top + (t.h - 22) / 2 + 22};
            Brush bgNotice(RGB(44, 45, 48));
            FillRect(dc, &notice, bgNotice.b);
            auto old = SetTextColor(dc, RGB(255, 255, 255));
            DrawTextW(dc, L"Preview unavailable", -1, &notice, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_END_ELLIPSIS);
            SetTextColor(dc, old);
        }
        if (label && !strip) {
            RECT text{r.left, r.bottom, r.right, r.bottom + label};
            DrawTextW(dc, p.name.c_str(), -1, &text, DT_END_ELLIPSIS | DT_NOPREFIX | DT_SINGLELINE | DT_CENTER | DT_VCENTER);
        }
        if (p.selected) {
            if (radius && gdipToken) {
                Gdiplus::Graphics graphics(dc);
                graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                Gdiplus::GraphicsPath path;
                roundPath(path, r, radius);
                Gdiplus::Pen pen(Gdiplus::Color(255, 32, 152, 244), 2.0f);
                pen.SetAlignment(Gdiplus::PenAlignmentInset);
                graphics.DrawPath(&pen, &path);
            } else
            for (int j = 0; j < 3; ++j) {
                FrameRect(dc, &r, accent.b);
                InflateRect(&r, -1, -1);
            }
        }
    }
    if (filmWidth && items.size() == filmBegin) {
        RECT lane{filmRight - filmWidth, 0, filmRight, h};
        FillRect(dc, &lane, bg.b);
    }
    if (filmThumb) {
        RECT bar{filmRight - 3, filmPos, filmRight, filmPos + filmThumb};
        FillRect(dc, &bar, thumb.b);
    }
    if (src) DeleteDC(src);
    if (hover >= 0) for (auto & p:items) if (p.index == hover) {
        hoverLabel(dc, p.name, p.tile, scroll, w - rail, h);
        break;
    }
    if (marquee) FrameRect(dc, &selectionRect, accent.b);
    if (contentClip) RestoreDC(dc, contentClip);
    if (canScroll) {
        RECT groove{w - rail, 0, w, h};
        FillRect(dc, &groove, track.b);
        int half = std::max(1, (rail * 3 + 8) / 16), cx = w - rail / 2;
        RECT r{cx - half, thumbY, cx + half, thumbY + thumbHeight};
        if (gdipToken) {
            using namespace Gdiplus;
            Graphics graphics(dc);
            graphics.SetSmoothingMode(SmoothingModeAntiAlias);
            int c = dark ? 161:136;
            SolidBrush ink(Color(255, c, c, c));
            GraphicsPath path;
            roundPath(path, r, half);
            graphics.FillPath(&ink, &path);
            if (h >= 4 * rail) {
                int a = std::max(2, rail / 4), mid = rail / 2;
                Point up[] = {{cx - a, mid + a / 2}, {cx, mid - a / 2 - 1}, {cx + a, mid + a / 2}};
                Point dn[] = {{cx - a, h - mid - a / 2}, {cx, h - mid + a / 2 + 1}, {cx + a, h - mid - a / 2}};
                graphics.FillPolygon(&ink, up, 3);
                graphics.FillPolygon(&ink, dn, 3);
            }
        } else
        FillRect(dc, &r, thumb.b);
    }
    // Paint the fixed header last, in the same back buffer as the gallery.
    // The scrollbar remains independently usable at the far right.
    drawHeader(v, dc, color, dark);
    if (font) SelectObject(dc, font);
    {std::lock_guard guard(v.lock);
    v.drawn = drawn;}
}
// A movie is a native child surface. Use the same corner radius as
// the gallery thumbnail, and preserve the separate enlarged-film cutouts.
// The OS owns a successfully installed region. Cache by size, radius and
// cutouts; retry a failed installation without discarding the previous one.
void applyMovieRegion(View & v, InlineVideo & video) {
    if (!video.child) return;
    const auto r = video.target.rect;
    const int w = int(r.right - r.left), h = int(r.bottom - r.top);
    if (w <= 0 || h <= 0) return;
    int diameter = 0;
    std::vector<std::array<int, 4>> cuts;
    {
        std::lock_guard guard(v.lock);
        int cut = std::clamp(v.viewportTop() - int(r.top), 0, h);
        if (cut > 0) cuts.push_back({0, 0, w, cut});
        if (!video.target.enlarged) {
            diameter = std::min({2 * v.px(v.options.radius), w, h});
        }
        else if (v.fitted >= 0 && v.lensAmount > 0 && v.filmLeft() < r.right) {
            v.visitFilm([&](int, Tile t) {
                RECT thumbRect{t.x, t.y, t.x + t.w, t.y + t.h}, overlap{};
                if (IntersectRect(&overlap, &thumbRect, &r))
                    cuts.push_back({int(overlap.left - r.left), int(overlap.top - r.top),
                                    int(overlap.right - r.left), int(overlap.bottom - r.top)});
            });
        }
    }
    if (w == video.regionWidth && h == video.regionHeight && diameter == video.regionDiameter && cuts == video.regionCuts) return;
    HRGN visible = nullptr;
    if (diameter || !cuts.empty()) {
        visible = diameter ? CreateRoundRectRgn(0, 0, w, h, diameter, diameter):CreateRectRgn(0, 0, w, h);
        if (!visible) return;
        for (auto c:cuts) {
            HRGN cut = CreateRectRgn(c[0], c[1], c[2], c[3]);
            bool ok = cut && CombineRgn(visible, visible, cut, RGN_DIFF) != ERROR;
            if (cut) DeleteObject(cut);
            if (!ok) {
                DeleteObject(visible);
                return;
            }
        }
    }
    HWND child = video.child;
    bool wasBusy = video.busy;
    video.busy = true;
    if (SetWindowRgn(child, visible, TRUE)) {
        if (video.child == child) {
            video.regionCuts.swap(cuts);
            video.regionWidth = w;
            video.regionHeight = h;
            video.regionDiameter = diameter;
        }
    } else if (visible) DeleteObject(visible);
    video.busy = wasBusy;
}
void paint(View & v, HWND h) {
    if (v.movie.target.enlarged && !v.movie.busy) applyMovieRegion(v, v.movie);
    PAINTSTRUCT ps{};
    HDC dc = BeginPaint(h, &ps);
    RECT r{};
    if (dc && GetClientRect(h, &r) && r.right > 0 && r.bottom > 0) {
        if (v.parked) {
            try {
                draw(v, dc, r.right, r.bottom);
            } catch (...) {
                v.closing = true;
            }
            EndPaint(h, &ps);
            return;
        }
        if (!v.back || !v.buffer || v.bufferW != r.right || v.bufferH != r.bottom) {
            releasePaint(v);
            v.back = CreateCompatibleDC(dc);
            v.buffer = v.back ? CreateCompatibleBitmap(dc, r.right, r.bottom):nullptr;
            if (v.buffer) v.oldBuffer = SelectObject(v.back, v.buffer);
            if (v.oldBuffer == HGDI_ERROR) v.oldBuffer = nullptr;
            v.bufferW = r.right;
            v.bufferH = r.bottom;
        }
        try {
            // Redraw the exposed sliver of the underlying photo during hover.
            int saved = v.oldBuffer ? SaveDC(v.back):0;
            if (saved) IntersectClipRect(v.back, ps.rcPaint.left, ps.rcPaint.top, ps.rcPaint.right, ps.rcPaint.bottom);
            try {
                draw(v, v.oldBuffer ? v.back:dc, r.right, r.bottom, ps.rcPaint.left);
            }
            catch (...) {
                if (saved) RestoreDC(v.back, saved);
                throw;
            }
            if (saved) RestoreDC(v.back, saved);
            if (v.oldBuffer) BitBlt(dc, ps.rcPaint.left, ps.rcPaint.top, ps.rcPaint.right - ps.rcPaint.left,
                ps.rcPaint.bottom - ps.rcPaint.top, v.back, ps.rcPaint.left, ps.rcPaint.top, SRCCOPY);
        } catch (...) {
            v.closing = true;
        }
    }
    EndPaint(h, &ps);
}
void installFolderDrop(View & v, HWND h) {
    if (v.oleReady && exactFolder(v)) {
        ShellItems folder;
        Ref<IDropTarget> target;
        if (folder.bind(v.host.path, h, {})) {
            if (FAILED(folder.folder->CreateViewObject(h, IID_PPV_ARGS(&target.p))) || !target.p) {
                if (target.p) {
                    target.p->Release();
                    target.p = nullptr;
                }
                Ref<IShellFolder> parentFolder;
                PCUITEMID_CHILD child = nullptr;
                if (SUCCEEDED(SHBindToParent(folder.absolute, IID_PPV_ARGS(&parentFolder.p), &child)) && parentFolder.p && child)
                    parentFolder->GetUIObjectOf(h, 1, &child, IID_IDropTarget, nullptr, reinterpret_cast<void * *>(&target.p));
            }
            if (target.p) v.dropReady = SUCCEEDED(RegisterDragDrop(h, target.p));
        }
    }
}
// The header is painted directly in the private gallery surface; the
// individual hover badges remain transparent and never capture input.
void heartShape(Gdiplus::GraphicsPath & path) {
        path.AddBezier(10, 18, 8, 16, 1, 11, 1, 6);
        path.AddBezier(1, 6, 1, 1, 7, 0, 10, 5);
        path.AddBezier(10, 5, 13, 0, 19, 1, 19, 6);
        path.AddBezier(19, 6, 19, 11, 12, 16, 10, 18);
        path.CloseFigure();
}
void drawToolIcon(HDC dc, RECT r, bool heart, bool active, bool hot, bool dark, bool theme = false) {
    using namespace Gdiplus;
    Graphics g(dc);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    float w = float(r.right - r.left), h = float(r.bottom - r.top);
    if (hot || active) {
        GraphicsPath outline;
        roundPath(outline, r, std::max(3, int(h * .18f)));
        SolidBrush fill(Color(active ? 34:20, dark ? 255:0, dark ? 255:0, dark ? 255:0));
        g.FillPath(&fill, &outline);
    }
    float size = std::min(w, h) * .54f;
    g.TranslateTransform(float(r.left) + (w - size) * .5f, float(r.top) + (h - size) * .5f);
    g.ScaleTransform(size / 20.f, size / 20.f);
    auto ink = active ? Color(255, 244, 62, 99):dark ? Color(255, 248, 248, 249):Color(255, 37, 38, 41);
    Pen pen(ink, 1.65f);
    pen.SetLineJoin(LineJoinRound);
    SolidBrush solid(ink);
    GraphicsPath path;
    if (theme) {
        g.FillPie(&solid, 2, 2, 16, 16, dark ? 90.f:-90.f, 180.f);
        g.DrawEllipse(&pen, 2, 2, 16, 16);
    } else if (heart) {
        heartShape(path);
        if (active) g.FillPath(&solid, &path);
        g.DrawPath(&pen, &path);
    } else {
        RECT box{1, 1, 19, 19};
        roundPath(path, box, 4);
        g.DrawPath(&pen, &path);
        for (int x:{6, 14}) for (int y:{6, 14}) g.FillEllipse(&solid, x - 1, y - 1, 3, 3);
        g.FillEllipse(&solid, 9, 9, 3, 3);
    }
}
// A region gives a one-bit edge. Render the complete badge at 4x and
// average premultiplied samples, including the translucent outer pixels.
bool renderMediaBadge(HWND child, int d, int code, bool sound) {
    if (!gdipToken || d <= 0 || d > 256) return false;
    constexpr int scale = 4;
    int side = d * scale;
    std::vector<unsigned char> samples(size_t(side) * side * 4);
    {
        Gdiplus::Bitmap layer(side, side, side * 4, PixelFormat32bppPARGB, samples.data());
        if (layer.GetLastStatus() != Gdiplus::Ok) return false;
        Gdiplus::Graphics g(&layer);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::SolidBrush base(Gdiplus::Color((code & 2) ? 190:148, 18, 19, 23));
        g.FillEllipse(&base, 2, 2, side - 4, side - 4);
        float extent = side * (sound ? .61f:.57f), off = (side - extent) * .5f;
        g.TranslateTransform(off, off);
        g.ScaleTransform(extent / 20.f, extent / 20.f);
        if (sound) {
            // A small vector speaker, with either sound waves or a mute X.
            // Both the glyph and translucent background are supersampled.
            Gdiplus::SolidBrush ink(Gdiplus::Color(255, 255, 255, 255));
            Gdiplus::PointF speaker[] = {{2, 7}, {5.6f, 7}, {10, 3.8f}, {10, 16.2f}, {5.6f, 13}, {2, 13}};
            g.FillPolygon(&ink, speaker, 6);
            Gdiplus::Pen outline(Gdiplus::Color(255, 255, 255, 255), 1.65f);
            outline.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
            if (code & 1) {
                g.DrawLine(&outline, 13.f, 7.f, 18.f, 13.f);
                g.DrawLine(&outline, 18.f, 7.f, 13.f, 13.f);
            } else {
                g.DrawArc(&outline, 8.5f, 6.f, 6.f, 8.f, -55.f, 110.f);
                g.DrawArc(&outline, 7.f, 2.f, 12.f, 16.f, -55.f, 110.f);
            }
        } else {
            Gdiplus::GraphicsPath path;
            heartShape(path);
            auto ink = (code & 1) ? Gdiplus::Color(255, 255, 86, 117):Gdiplus::Color(255, 255, 255, 255);
            Gdiplus::SolidBrush fill(ink);
            Gdiplus::Pen outline(ink, 1.8f);
            outline.SetLineJoin(Gdiplus::LineJoinRound);
            if (code & 1) g.FillPath(&fill, &path);
            g.DrawPath(&outline, &path);
        }
    }
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = d;
    bi.bmiHeader.biHeight = -d;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return false;
    void * bits = nullptr;
    auto bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (bmp && bits) {
        auto dst = static_cast<unsigned char*>(bits);
        for (int y = 0; y < d; ++y) for (int x = 0; x < d; ++x) for (int c = 0; c < 4; ++c) {
            unsigned total = 0;
            for (int j = 0; j < scale; ++j) for (int i = 0; i < scale; ++i)
                total += samples[((y * scale + j) * side + x * scale + i) * 4 + c];
            *dst++ = static_cast<unsigned char>((total + 8) / 16);
        }
        auto old = SelectObject(dc, bmp);
        if (old && old != HGDI_ERROR) {
            POINT src{};
            SIZE size{d, d};
            BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            ok = UpdateLayeredWindow(child, nullptr, nullptr, &size, dc, &src, 0, &blend, ULW_ALPHA) != FALSE;
            SelectObject(dc, old);
        }
    }
    if (bmp) DeleteObject(bmp);
    DeleteDC(dc);
    return ok;
}
bool renderHeart(HWND child, int d, int code) {
    return renderMediaBadge(child, d, code, false);
}
bool renderSound(HWND child, int d, bool muted) {
    return renderMediaBadge(child, d, muted ? 1:0, true);
}
void drawHeader(View & v, HDC dc, COLORREF color, bool dark) {
    RECT r{}, one{}, two{}, theme{};
    int code = 0;
    bool buttons = false;
    {
        std::lock_guard guard(v.lock);
        r = v.headerRect();
        buttons = v.barWidth() > v.px(70);
        if (buttons) {
            one = v.toolBox(1);
            two = v.toolBox(2);
            if (v.hasThemeButton()) theme = v.toolBox(3);
            code = v.headerCode(fingerprintBar.load());
        }
    }
    if (r.right <= r.left || r.bottom <= r.top) return;
    Brush bg(color);
    FillRect(dc, &r, bg.b);
    if (!buttons || !gdipToken || r.bottom < one.bottom) return;
    // Keep the entire header opaque, even with no visible controls.
    drawToolIcon(dc, one, true, code & 4, (code & 3) == 1, dark);
    if (two.right > two.left) drawToolIcon(dc, two, false, false, (code & 3) == 2, dark);
    if (theme.right > theme.left) drawToolIcon(dc, theme, false, false, (code & 3) == 3, dark, true);
    int endX = theme.right > theme.left ? theme.left:two.right > two.left ? two.left:one.left;
    if (code & 16) {
        r.right = endX - 6;
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, dark ? RGB(255, 152, 152):RGB(180, 32, 36));
        if (r.right > 0) DrawTextW(dc, L"Likes unavailable", -1, &r, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    } else if (code >= 32) {
        using namespace Gdiplus;
        float height = float(r.bottom - r.top), end = float(endX) - height * .34f;
        float width = std::min(height * 2.35f, end - height * .25f);
        if (width > height * .55f) {
            Graphics g(dc);
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            float y = height * .5f, stroke = std::max(2.f, height * .075f);
            Pen track(Color(46, dark ? 255:0, dark ? 255:0, dark ? 255:0), stroke);
            Pen fill(Color(210, 241, 65, 101), stroke);
            track.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
            fill.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
            float fraction = float((code >> 5) - 1) * .01f;
            g.DrawLine(&track, end - width, y, end, y);
            g.DrawLine(&fill, end - width, y, end - width + std::max(stroke, width * fraction), y);
        }
    }
}
LRESULT CALLBACK heartProc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR kind, DWORD_PTR) {
    if (m == WM_NCHITTEST) return HTTRANSPARENT;
    if (m == WM_ERASEBKGND) return 1;
    if (m == WM_PAINT) {
        PAINTSTRUCT ps{};
        BeginPaint(h, &ps);
        EndPaint(h, &ps);
        return 0;
    }
    if (m == WM_NCDESTROY) RemoveWindowSubclass(h, heartProc, kind);
    return DefSubclassProc(h, m, wp, lp);
}
void placeHeart(HWND parent, HWND & child, RECT & old, int & code, RECT rect, int next) {
    if (next < 0) {
        if (child && code >= 0) {
            code = -1;
            ShowWindow(child, SW_HIDE);
        }
        return;
    }
    if (!child) {
        child = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT, L"STATIC", L"", WS_CHILD | WS_DISABLED | WS_CLIPSIBLINGS,
            0, 0, 1, 1, parent, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!child) return;
        if (!SetWindowSubclass(child, heartProc, 2, 0)) {
            DestroyWindow(child);
            child = nullptr;
            return;
        }
    }
    bool moved = code < 0 || !EqualRect(&old, &rect), changed = moved || next != code;
    old = rect;
    code = next;
    if (changed && !renderHeart(child, rect.right - rect.left, code)) {
        ShowWindow(child, SW_HIDE);
        code = -1;
        return;
    }
    if (moved || GetWindow(parent, GW_CHILD) != child)
        SetWindowPos(child, HWND_TOP, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}
std::wstring missingLabel(const std::wstring & path) {
    std::wstring name = leafName(path);
    auto parent = path.substr(0, path.size() - name.size());
    if (parent.size() > 54) parent = parent.substr(0, 20) + L"..." + parent.substr(parent.size() - 30);
    std::wstring label;
    for (wchar_t c:name + L"    (" + parent + L")") {
        if (c == L'&') label += L'&';
        label += c;
    }
    return label;
}
HRESULT showPicker(View& v, IFileDialog* picker, HWND h) {
    if (v.closing || v.parked) return HRESULT_FROM_WIN32(ERROR_CANCELLED);
    struct Guard {
        View& v;
        ~Guard() { v.activePicker = nullptr; }
    } guard{v};
    v.activePicker = picker;
    return picker->Show(h);
}
int likesMessage(View& v, HWND h, PCWSTR message, PCWSTR title, UINT flags) {
    if (v.closing || v.parked) return IDCANCEL;
    struct Guard {
        View& v;
        ~Guard() { v.activeMessageBox = nullptr; }
    } guard{v};
    v.activeMessageBox = title;
    return MessageBoxW(h, message, title, flags);
}
void closeLikesDialogs(View& v, HWND owner) {
    if (v.activePicker) v.activePicker->Close(HRESULT_FROM_WIN32(ERROR_CANCELLED));
    if (!v.activeMessageBox || !owner) return;
    struct Target { HWND frame; PCWSTR title; };
    Target target{GetAncestor(owner, GA_ROOT), v.activeMessageBox};
    if (!target.frame) return;
    EnumThreadWindows(GetCurrentThreadId(), [](HWND w, LPARAM data) -> BOOL {
        auto& t = *reinterpret_cast<const Target*>(data);
        if (GetWindow(w, GW_OWNER) != t.frame || !cls(w, L"#32770")) return TRUE;
        wchar_t title[64]{};
        if (!GetWindowTextW(w, title, 64) || std::wcscmp(title, t.title) != 0) return TRUE;
        return EndDialog(w, IDCANCEL) ? FALSE : TRUE;
    }, reinterpret_cast<LPARAM>(&target));
}
void chooseSearchFolder(View & v, HWND h, const LikeRows & rows) {
    Ref<IFileOpenDialog> picker;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&picker.p)))) {
        likesMessage(v, h, L"Could not open the folder picker.", L"Likes", MB_ICONWARNING);
        return;
    }
    FILEOPENDIALOGOPTIONS flags{};
    if (FAILED(picker->GetOptions(&flags)) || FAILED(picker->SetOptions(flags | FOS_PICKFOLDERS |
       FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR | FOS_DONTADDTORECENT))) return;
    picker->SetTitle(L"Locate missing likes in this folder and its subfolders");
    if (FAILED(showPicker(v, picker.p, h)) || v.closing || v.parked || v.surface.load() != h) return;
    Ref<IShellItem> item;
    PWSTR path = nullptr;
    if (FAILED(picker->GetResult(&item.p)) || FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) || !path) return;
    std::wstring root(path);
    CoTaskMemFree(path);
    if (!localLike(root) || !searchDirectory(GetFileAttributesW(ioName(root).c_str()))) {
        likesMessage(v, h, L"Choose a local folder below the drive root. Linked folders are skipped.", L"Likes", MB_ICONWARNING);
        return;
    }
    std::lock_guard guard(searchJob.lock);
    if (searchJob.running || !searchJob.online) return;
    searchJob.targets = rows;
    searchJob.folder = std::move(root);
    searchJob.cancel = false;
    searchJob.visited = 0;
    searchJob.checked = 0;
    searchJob.running = true;
    signalTracker();
}
struct LikesPopup {
    HMENU menu = CreatePopupMenu();
    ~LikesPopup() {
        if (menu) DestroyMenu(menu);
    }
};
void missingMenu(View & v, HWND h, POINT screen) {
    ModalScope modal(v);
    if (!modal.acquired || v.closing || v.parked) return;
    LikeRows missing;
    bool ready = false, error = false;
    {
        std::lock_guard guard(summaryLock);
        ready = summary.ready && summary.version == likesVersion.load();
        error = summary.error;
        if (ready) missing = unavailableLikes;
    }
    constexpr size_t pageSize = 18;
    size_t start = 0;
    auto alive = [&] {
        return !v.closing && !v.parked && v.surface.load() == h && IsWindow(h);
    };
    while (alive()) {
        LikesPopup root;
        if (!root.menu) return;
        auto title = L"Missing or unavailable  (" + std::to_wstring(missing.size()) + L")";
        AppendMenuW(root.menu, MF_STRING | MF_GRAYED, 0, error ? L"Likes unavailable":!ready ? L"Checking Likes...":title.c_str());
        auto status = searchJob.status();
        if (!status.empty()) AppendMenuW(root.menu, MF_STRING | MF_GRAYED, 0, status.c_str());
        if (searchJob.running) AppendMenuW(root.menu, MF_STRING, 5, L"Cancel folder search");
        else if (!missing.empty()) {
            bool canSearch = searchJob.online && std::any_of(missing.begin(), missing.end(), [](auto & p) {
                return p.second.hashed();
            });
            AppendMenuW(root.menu, MF_STRING | (canSearch ? 0:MF_GRAYED), 4, L"Locate all in folder (including subfolders)...");
        }
        if (!missing.empty()) AppendMenuW(root.menu, MF_SEPARATOR, 0, nullptr);
        if (start) AppendMenuW(root.menu, MF_STRING, 1, L"Previous page");
        size_t end = std::min(start + pageSize, missing.size());
        for (size_t i = start; i < end; ++i) {
            LikesPopup actions;
            if (!actions.menu) return;
            UINT id = UINT(10 + (i - start) * 2);
            AppendMenuW(actions.menu, MF_STRING, id, L"Locate manually...");
            AppendMenuW(actions.menu, MF_STRING, id + 1, L"Remove from Likes...");
            if (!AppendMenuW(root.menu, MF_POPUP, reinterpret_cast<UINT_PTR>(actions.menu),
                            missingLabel(missing[i].first).c_str())) return;
            actions.menu = nullptr; // parent owns it
        }
        if (end < missing.size()) AppendMenuW(root.menu, MF_STRING, 2, L"Next page");
        AppendMenuW(root.menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(root.menu, MF_STRING, 3, L"Refresh availability");
        UINT cmd = TrackPopupMenuEx(root.menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_RIGHTALIGN,
                                  screen.x, screen.y, h, nullptr);
        if (!cmd || !alive()) return;
        if (cmd == 1 && start) {
            start -= pageSize;
            continue;
        }
        if (cmd == 2 && end < missing.size()) {
            start = end;
            continue;
        }
        if (cmd == 3) {
            v.rescan = true;
            return;
        }
        if (cmd == 4) {
            chooseSearchFolder(v, h, missing);
            return;
        }
        if (cmd == 5) {
            searchJob.cancel = true;
            return;
        }
        if (cmd < 10 || start + (cmd - 10) / 2 >= end) return;
        const auto& [old, row] = missing[start + (cmd - 10) / 2];
        std::wstring dest;
        if (cmd & 1) {
            auto question = L"Remove this entry from Likes?\n\n" + old + L"\n\nThe file will stay on disk.";
            if (likesMessage(v, h, question.c_str(), L"Remove from Likes", MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) != IDYES) return;
        } else {
            Ref<IFileOpenDialog> picker;
            if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&picker.p)))) {
                likesMessage(v, h, L"Could not open the file picker.", L"Likes", MB_ICONWARNING);
                return;
            }
            FILEOPENDIALOGOPTIONS flags{};
            if (FAILED(picker->GetOptions(&flags)) || FAILED(picker->SetOptions(flags | FOS_FORCEFILESYSTEM |
                FOS_FILEMUSTEXIST | FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR | FOS_DONTADDTORECENT))) return;
            picker->SetTitle((L"Locate " + leafName(old)).c_str());
            picker->SetFileName(leafName(old).c_str());
            if (FAILED(showPicker(v, picker.p, h)) || !alive()) return;
            Ref<IShellItem> item;
            PWSTR path = nullptr;
            if (FAILED(picker->GetResult(&item.p)) || FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) || !path) return;
            dest = path;
            CoTaskMemFree(path);
            if (!mediaName(dest.c_str(), true) || !localLike(dest)) {
                likesMessage(v, h, L"Select a supported local image or video.", L"Likes", MB_ICONWARNING);
                return;
            }
            auto question = L"Link this like to the selected file?\n\n" + old + L"\n\n" + dest +
                L"\n\nThe selected file will be fingerprinted again.";
            if (likesMessage(v, h, question.c_str(), L"Locate manually", MB_YESNO | MB_ICONQUESTION) != IDYES) return;
        }
        if (!alive()) return;
        auto result = repairLike(old, row, dest);
        v.rescan = true;
        if (result != RepairResult::Done && alive()) {
            auto msg = result == RepairResult::Duplicate ? L"The selected file is already liked. Both entries were kept.":
                result == RepairResult::Invalid ? L"The selected file is unavailable or has no usable file ID.":
                result == RepairResult::Changed ? L"This like has changed. Reopen the menu to see the updated list.":
                L"Could not update Likes. The original entry was kept.";
            likesMessage(v, h, msg, L"Likes", MB_ICONWARNING);
        }
        return;
    }
}
constexpr UINT likesTipTimer = 0x157;
void dismissLikesTip(View & v, HWND h) {
    if (v.tipArmed) {
        KillTimer(h, likesTipTimer);
        v.tipArmed = false;
    }
    HWND tip = v.likesTip;
    v.likesTip = nullptr;
    if (tip && IsWindow(tip)) DestroyWindow(tip);
}
void tickLikesTip(View & v, HWND h) {
    if (!v.tipArmed) return;
    POINT pt{};
    RECT box{};
    HWND under = GetCursorPos(&pt) ? WindowFromPoint(pt):nullptr;
    bool hot = !v.closing && !v.parked && IsWindowVisible(h) && under &&
        under == h && ScreenToClient(h, &pt);
    if (hot) {
        std::lock_guard guard(v.lock);
        hot = v.library == v.wantLibrary && v.gesture == Gesture::None && v.toolAt(pt.x, pt.y) == 1;
        if (hot) box = v.toolBox(1);
    }
    if (!hot) {
        dismissLikesTip(v, h);
        return;
    }
    auto text = likesTipText();
    if (v.likesTip && text == v.tipText) return;
    if (text.size() >= std::size(v.tipText)) {
        dismissLikesTip(v, h);
        return;
    }
    std::copy_n(text.c_str(), text.size() + 1, v.tipText);
    TOOLINFOW item{};
    item.cbSize = sizeof(item);
    item.hwnd = h;
    item.uId = 1;
    item.uFlags = TTF_TRACK | TTF_TRANSPARENT | TTF_ABSOLUTE;
    item.lpszText = v.tipText;
    if (v.likesTip) {
        SendMessageW(v.likesTip, TTM_UPDATETIPTEXTW, 0, LPARAM(&item));
        return;
    }
    HWND tip = CreateWindowExW(WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT, TOOLTIPS_CLASSW,
        nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, 0, 0, 0, 0, h, nullptr, GetModuleHandleW(nullptr), nullptr);
    v.likesTip = tip;
    if (!tip || !SendMessageW(tip, TTM_ADDTOOLW, 0, LPARAM(&item))) {
        dismissLikesTip(v, h);
        return;
    }
    int unit = std::max(1, int(box.bottom - box.top));
    SendMessageW(tip, TTM_SETMAXTIPWIDTH, 0, unit * 11);
    POINT pos{box.right - unit * 7, box.bottom + unit / 3};
    ClientToScreen(h, &pos);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi)) {
        pos.x = std::max(mi.rcWork.left, std::min(pos.x, mi.rcWork.right - unit * 9));
        if (pos.y + unit * 3 > mi.rcWork.bottom) pos.y -= unit * 5;
    }
    SendMessageW(tip, TTM_TRACKPOSITION, 0, MAKELPARAM(pos.x, pos.y));
    SendMessageW(tip, TTM_TRACKACTIVATE, TRUE, LPARAM(&item));
    U now = clockMs();
    U checked = summaryChecked.load();
    if (!checked || (now >= checked && now - checked >= 15000)) refreshSummary.store(true);
}
void refreshTools(View & v, HWND h) {
    if (v.movingTools || !v.toolsEnabled || v.closing || v.parked) return;
    RECT bar{}, heart{};
    int header = -1, badge = -1;
    {
        std::lock_guard guard(v.lock);
        int x = v.toolsX, y = v.toolsY;
        v.shownProgress.store(fingerprintBar.load());
        bar = v.headerRect();
        if (bar.right > 0 && bar.bottom > 0) header = v.headerCode(v.shownProgress.load());
        int id = v.heartAt(x, y, heart);
        if (id >= 0) badge = (v.likes.contains(mediaPath(v.host.path, v.files[id].name)) ? 1:0) | (View::within(heart, x, y) ? 2:0);
    }
    v.movingTools = true;
    if (header != v.lastBar || !EqualRect(&bar, &v.shownBar)) {
        RECT previous = v.shownBar;
        v.shownBar = bar;
        v.lastBar = header;
        if (previous.right > 0 && previous.bottom > 0) InvalidateRect(h, &previous, FALSE);
        if (bar.right > 0 && bar.bottom > 0) InvalidateRect(h, &bar, FALSE);
    }
    if (!v.closing && v.surface.load() == h && IsWindow(h)) placeHeart(h, v.heartWindow, v.shownHeart, v.lastHeart, heart, badge);
    v.movingTools = false;
}
bool down(int key) {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}
constexpr UINT surfaceTimer = 0x158;
UINT surfaceMessage() {
    static UINT m = RegisterWindowMessageW(L"MG9.Gallery.0179.Surface");
    return m;
}
bool armSurface(View& v, HWND h) {
    return v.surfaceSchedule.arm(!v.parked && !v.closing && !v.surfaceDestroying, [h](unsigned ms) {
        return SetTimer(h, surfaceTimer, ms, nullptr) != 0;
    });
}
void suspendSurface(View& v, HWND h) {
    v.surfaceSchedule.suspend([h] { KillTimer(h, surfaceTimer); });
}
void requestSurfaceRefresh(const Session& s) {
    if (!s || s->closing) return;
    HWND h = s->surface.load();
    if (!h || !surfaceMessage()) return;
    if (s->parked && !IsWindowVisible(h)) return;
    s->surfaceSchedule.request(!s->closing, [h] {
        return PostMessageW(h, surfaceMessage(), 2, 0) != FALSE;
    });
}
void destroySurface(View & v, HWND h);
bool updateSurface(View & v, HWND h);
bool surfaceIdentity(const View & v);
bool surfaceVisible(const View & v);
void destroySurfaceResources(View & v, HWND h) {
    dismissLikesTip(v, h);
    if (v.dropReady) {
        RevokeDragDrop(h);
        v.dropReady = false;
    }
    v.heartWindow = nullptr;
    v.shownBar = {};
    v.lastBar = v.lastHeart = -1;
    releasePaint(v);
    if (v.oleReady) {
        OleUninitialize();
        v.oleReady = false;
    }
}
LRESULT paneProcImpl(HWND h, UINT m, WPARAM wp, LPARAM lp, DWORD_PTR) {
    auto s = windowSession(h);
    // DefWindowProc forwards an unhandled wheel message to the parent.
    // Consume it even if the native tab disappears before this dispatch.
    if (m == WM_MOUSEWHEEL && (!s || h != s->input() || s->closing || s->parked ||
       !IsWindowVisible(s->host.tab))) return 0;
    if (!s || h != s->input()) return DefSubclassProc(h, m, wp, lp);
    auto & v = *s;
    if (m == WM_LBUTTONDOWN || m == WM_LBUTTONUP || m == WM_RBUTTONUP ||
        m == WM_MOUSEWHEEL || m == WM_KEYDOWN || m == WM_SIZE ||
        m == WM_SHOWWINDOW || m == WM_NCDESTROY) {
        signalLoader();
        signalMonitor();
    }
    if ((m == WM_LBUTTONDOWN || m == WM_LBUTTONDBLCLK ||
        m == WM_RBUTTONDOWN || m == WM_MBUTTONDOWN || m == WM_CONTEXTMENU ||
        (m == WM_KEYDOWN && wp != VK_ESCAPE))) {
        std::lock_guard guard(v.lock);
        if (v.layoutPending && v.grid.tiles.size() != v.files.size()) return 0;
    }
    // Only the gallery's own window receives geometry and retirement requests.
    if (surfaceMessage() && m == surfaceMessage()) {
        if (wp == 1) destroySurface(v, h);
        else if (wp == 2) {
            v.surfaceSchedule.pending = false;
            if (v.closing || v.surfaceDestroying) return TRUE;
            if (v.parked) {
                suspendSurface(v, h);
                if (IsWindowVisible(h) && (v.host.tab == v.host.frame ||
                    activeTab(v.host.frame) == v.host.tab)) updateSurface(v, h);
            } else {
                // A failed timer allocation does not prevent event updates.
                // The monitor will retry on its next active-gallery wake.
                armSurface(v, h);
                updateSurface(v, h);
            }
        }
        return TRUE;
    }
    if (m == WM_TIMER && wp == surfaceTimer) {
        if (v.surfaceSchedule.tick(!v.parked && !v.closing && !v.surfaceDestroying))
            updateSurface(v, h);
        return 0;
    }
    if (m == WM_CANCELMODE && v.parked) {
        suspendSurface(v, h);
        // Keep visible galleries in separate windows intact. A frame-owned
        // overlay from the previous tab must never cover the new tab.
        if (!surfaceVisible(v) || (v.host.tab != v.host.frame &&
            activeTab(v.host.frame) != v.host.tab)) {
            if (GetWindowLongPtrW(h, GWL_STYLE) & WS_VISIBLE) ShowWindow(h, SW_HIDE);
        }
        v.surfaceInvalidSince = 0;
    }
    if (m == WM_LBUTTONDOWN || m == WM_RBUTTONDOWN || m == WM_MBUTTONDOWN ||
       m == WM_LBUTTONDBLCLK || m == WM_LBUTTONUP || m == WM_RBUTTONUP ||
       m == WM_MOUSEWHEEL || m == WM_KEYDOWN || m == WM_CONTEXTMENU) {
        if (!surfaceIdentity(v) || !surfaceVisible(v)) {
            updateSurface(v, h);
            return 0;
        }
    }
    if (m == WM_DESTROY) {
        v.surfaceDestroying = true;
        if (!v.closing.exchange(true)) v.dead = true;
        signalMonitor();
        suspendSurface(v, h);
    }
    if (m == WM_TIMER && wp == likesTipTimer) {
        tickLikesTip(v, h);
        return 0;
    }
    if (v.tipArmed && (m == WM_MOUSELEAVE || m == WM_KILLFOCUS || m == WM_CANCELMODE || m == WM_SIZE ||
       m == WM_LBUTTONDOWN || m == WM_RBUTTONDOWN || m == WM_MBUTTONDOWN || m == WM_KEYDOWN ||
       m == WM_MOUSEWHEEL || m == WM_SHOWWINDOW || v.parked || v.closing)) dismissLikesTip(v, h);
    if (m == progressMessage) {
        refreshTools(v, h);
        return 0;
    }
    if (v.toolsEnabled && !v.closing && !v.parked) {
        bool move = m == WM_MOUSEMOVE, press = m == WM_LBUTTONDOWN || m == WM_LBUTTONDBLCLK;
        bool shortcut = m == WM_KEYDOWN && wp == 'L' && !down(VK_CONTROL) && !down(VK_MENU) && !down(VK_SHIFT);
        bool leave = m == WM_MOUSELEAVE || m == WM_KILLFOCUS || m == WM_CANCELMODE || m == WM_SIZE || m == WM_SHOWWINDOW;
        bool consumed = false, switched = false, rerolled = false, track = false;
        if (move || press || leave || shortcut || m == WM_RBUTTONDOWN || m == WM_MBUTTONDOWN) {
            int x = short(LOWORD(lp)), y = short(HIWORD(lp));
            {
                std::lock_guard guard(v.lock);
                if (leave) v.toolsX = v.toolsY = -1;
                if (move || press) {
                    track = v.toolsX < 0;
                    v.toolsX = x;
                    v.toolsY = y;
                }
                int tool = v.toolAt(x, y);
                if ((press || shortcut) && v.gesture == Gesture::None && !v.movie.scrubbing && !v.movie.busy && !v.updatingGroup) {
                    RECT r{};
                    int id = v.heartAt(x, y, r);
                    if (shortcut) {
                        id = v.fitted >= 0 ? v.fitted:v.selection.focus;
                        if (id < 0) id = v.heartAt(v.toolsX, v.toolsY, r);
                        if (!(lp & (1LL << 30))) v.toggleLike(id);
                        consumed = true;
                    } else if (tool) {
                        if (m == WM_LBUTTONDOWN) {
                            if (tool == 1) {
                                v.switchLibrary();
                                switched = true;
                            }
                            if (tool == 3) v.toggleTheme();
                            if (tool == 2 && v.library == v.wantLibrary) {
                                v.reroll();
                                rerolled = true;
                            }
                        }
                        consumed = true;
                    } else if (id >= 0 && View::within(r, x, y)) {
                        if (m == WM_LBUTTONDOWN) v.toggleLike(id);
                        consumed = true;
                    }
                }
                if (tool && (m == WM_RBUTTONDOWN || m == WM_MBUTTONDOWN)) consumed = true;
                if (v.wantLibrary != v.library && (press || shortcut)) consumed = true;
            }
            if (move) {
                bool hot = false;
                {std::lock_guard guard(v.lock);
                 hot = v.toolAt(x, y) == 1 && v.library == v.wantLibrary && v.gesture == Gesture::None && !(wp & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON));}
                if (hot && !v.tipArmed) v.tipArmed = SetTimer(h, likesTipTimer, 400, nullptr) != 0;
                else if (!hot && v.tipArmed) dismissLikesTip(v, h);
            }
            if (track) {
                TRACKMOUSEEVENT event{sizeof(TRACKMOUSEEVENT), TME_LEAVE, h, 0};
                TrackMouseEvent(&event);
            }
            if (switched || rerolled) {
                if (v.movie.active() && !v.movie.busy) closeMovie(v.movie, h);
                if (!v.parallel.empty()) stopParallel(v, h, false);
                v.intent.attempted = false;
                v.intent.seen.clear();
                if (switched && v.dropReady) {
                    RevokeDragDrop(h);
                    v.dropReady = false;
                    v.restoreDrop = true;
                }
            }
            if (consumed && press) SetFocus(h);
            refreshTools(v, h);
            if (consumed) {
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            }
        }
    }
    constexpr UINT dockTimer = 0x156;
    if (m == WM_TIMER && wp == dockTimer) {
        RECT dirty{};
        {
            std::lock_guard guard(v.lock);
            if (v.closing || v.parked || !v.hasFilm()) v.resetLens();
            if (!v.stepLens()) {
                KillTimer(h, dockTimer);
                v.lensTimer = false;
            }
            if (!v.hasFilm() || v.closing || v.parked) return 0;
            dirty = {v.filmLeft(), 0, v.grid.width, v.grid.height};
        }
        InvalidateRect(h, &dirty, FALSE);
        return 0;
    }
    if (m == WM_MOUSEMOVE || m == WM_MOUSELEAVE || m == WM_KILLFOCUS || m == WM_NCDESTROY ||
       m == WM_CANCELMODE || m == WM_SIZE || (m == WM_SHOWWINDOW && !wp)) {
        std::lock_guard guard(v.lock);
        if (m != WM_MOUSEMOVE && m != WM_MOUSELEAVE) {
            if ((v.lensAmount || v.lensTimer) && m != WM_NCDESTROY && m != WM_CANCELMODE) InvalidateRect(h, nullptr, FALSE);
            if (v.lensTimer) KillTimer(h, dockTimer);
            v.lensTimer = false;
            v.resetLens();
        } else if (v.hasFilm() && !v.closing && !v.parked) {
            int x = short(LOWORD(lp)), y = short(HIWORD(lp));
            int target = m == WM_MOUSEMOVE && !(wp & MK_LBUTTON) && v.options.filmstripZoom > 100 &&
                v.overFilm(x, y) && (v.filmAt(y) >= 0 || v.filmHit(y) >= 0) ? std::min(y, v.filmEdges.back() - 1 - v.filmTop() + v.filmInset()):-1;
            if (target != v.lensTarget) {
                if (target >= 0 && v.lensTarget < 0) {
                    TRACKMOUSEEVENT track{sizeof(TRACKMOUSEEVENT), TME_LEAVE, h, 0};
                    TrackMouseEvent(&track);
                }
                v.lensTarget = target;
                if (!v.lensTimer) v.lensTimer = SetTimer(h, dockTimer, 15, nullptr) != 0;
                if (!v.lensTimer) v.resetLens();
            }
        }
    }
    if (m == WM_RBUTTONUP && !v.modal && !v.closing && !v.parked) {
        POINT pt{short(LOWORD(lp)), short(HIWORD(lp))};
        bool show = false;
        int tool = 0;
        {
            std::lock_guard guard(v.lock);
            if (v.gesture == Gesture::None) tool = v.toolAt(pt.x, pt.y);
            if (v.fitted >= 0 && v.gesture == Gesture::None && !v.overFilm(pt.x, pt.y)) {
                auto t = v.fittedTile();
                show = pt.x >= t.x && pt.x < t.x + t.w && pt.y >= t.y && pt.y < t.y + t.h;
            }
        }
        if (tool) {
            if (tool == 1 && ClientToScreen(h, &pt)) {
                dismissLikesTip(v, h);
                missingMenu(v, h, pt);
            }
            return 0;
        }
        if (show && ClientToScreen(h, &pt)) {
            nativeMenu(v, h, pt);
            return 0;
        }
    }
    [[maybe_unused]] bool viewerControl = false, overStrip = false;
    bool cancelPan = m == WM_CAPTURECHANGED || m == WM_KILLFOCUS || m == WM_NCDESTROY ||
                   m == WM_SIZE || (m == WM_SHOWWINDOW && !wp);
    cancelPan = cancelPan || m == WM_CANCELMODE || m == WM_DESTROY;
    if (cancelPan) {
        bool release = false;
        {
            std::lock_guard guard(v.lock);
            if (v.gesture == Gesture::Pan) {
                v.cancelGesture();
                release = m != WM_CAPTURECHANGED;
            }
        }
        if (release && GetCapture() == h) ReleaseCapture();
    }
    if (!v.closing && !v.parked && (m == WM_LBUTTONDOWN || m == WM_LBUTTONDBLCLK || m == WM_LBUTTONUP || m == WM_MOUSEMOVE ||
       m == WM_KEYDOWN || m == WM_MOUSEWHEEL || m == WM_VSCROLL || m == WM_CONTEXTMENU ||
       m == WM_RBUTTONDOWN || m == WM_RBUTTONUP || m == WM_MBUTTONDOWN || m == WM_MBUTTONUP)) {
        POINT pt{short(LOWORD(lp)), short(HIWORD(lp))};
        // Wheel messages carry screen coordinates, including on monitors left of the primary.
        if (m == WM_MOUSEWHEEL && !ScreenToClient(h, &pt)) return 0;
        bool handled = false, capture = false, release = false;
        [[maybe_unused]] bool replacePlayer = false;
        VideoTarget enlarged;
        {
            std::lock_guard guard(v.lock);
            if (v.library && v.wantLibrary && v.fitted < 0 && v.gesture == Gesture::None &&
               (m == WM_LBUTTONDOWN || m == WM_LBUTTONDBLCLK || m == WM_MOUSEWHEEL ||
                m == WM_RBUTTONDOWN || m == WM_RBUTTONUP) && v.overFilm(pt.x, pt.y)
               && !v.movie.scrubbing && !v.movie.busy && !v.updatingGroup
            ) {
                int index = v.filmHit(pt.y);
                if (m == WM_MOUSEWHEEL) v.scrollFilm(short(HIWORD(wp)));
                else if (m == WM_RBUTTONUP) {/* normal menu dispatch below */}
                else if (index >= 0) {
                    v.selection.click(index, false, false, int(v.files.size()));
                    if (m != WM_RBUTTONDOWN) {
                        v.motion.stop();
                        v.openPhoto(index);
                        replacePlayer = true;
                        if (v.files[index].playable()) enlarged = {index, v.files[index].name, {}, true};
                    }
                } else if (m == WM_RBUTTONDOWN) v.selection.clear();
                handled = m != WM_RBUTTONUP;
            } else if (v.fitted >= 0) {
                if (m == WM_MOUSEWHEEL && v.gesture == Gesture::None && v.toolAt(pt.x, pt.y)) return 0;
                int previous = v.fitted;
                bool clip = v.files[previous].playable();
                bool playAgain = false;
                bool panning = v.gesture == Gesture::Pan;
                bool inFilm = v.overFilm(pt.x, pt.y);
                overStrip = inFilm;
                bool press = m == WM_LBUTTONDOWN || m == WM_LBUTTONDBLCLK;
                auto main = v.fittedTile();
                bool inside = pt.x >= main.x && pt.x < main.x + main.w && pt.y >= main.y && pt.y < main.y + main.h;
                // Let the same gallery handler own every player gesture, including
                // a captured seek that extends across the strip or outside the pane.
                if (v.movie.busy || v.updatingGroup) return 0;
                bool playing = clip && v.movie.active() && v.movie.target.enlarged;
                if (playing && (m == WM_MOUSEMOVE || (v.movie.scrubbing && m == WM_LBUTTONUP) ||
                   (press && !inFilm && inside) ||
                   (m == WM_KEYDOWN && (wp == VK_SPACE || wp == VK_ESCAPE)))) {
                    viewerControl = true;
                } else if (playing && v.movie.scrubbing) return 0;
                else if (clip && m == WM_KEYDOWN && wp == VK_SPACE) {
                    playAgain = !(lp & (1LL << 30));
                } else
                if (!panning && inFilm && press) {
                    int index = v.filmHit(pt.y);
                    if (index == previous && clip) {
                        playAgain = !v.movie.active();
                    } else v.browsePhoto(index, false);
                } else if (!panning && inFilm && m == WM_MOUSEWHEEL) {
                    v.scrollFilm(short(HIWORD(wp)));
                } else if (!panning && m == WM_KEYDOWN && (wp == VK_LEFT || wp == VK_RIGHT || wp == VK_UP || wp == VK_DOWN)) {
                    v.browsePhoto(previous + ((wp == VK_LEFT || wp == VK_UP) ?-1:1), true);
                } else if (clip && press) {
                    if (inside) playAgain = true;
                    else v.fitted = -1;
                } else if (clip && m == WM_MOUSEWHEEL) {
                    v.scrollFilm(short(HIWORD(wp)));
                } else if (press) {
                    auto t = v.fittedTile();
                    if (pt.x >= t.x && pt.x < t.x + t.w && pt.y >= t.y && pt.y < t.y + t.h) {
                        v.gesture = Gesture::Pan;
                        v.panMoved = false;
                        v.startX = pt.x;
                        v.startY = pt.y;
                        capture = true;
                    } else v.fitted = -1;
                } else if (m == WM_MOUSEWHEEL) {
                    v.zoomPhoto(pt.x, pt.y, short(HIWORD(wp)));
                    if (panning) {
                        v.panMoved = true;
                        v.startX = pt.x;
                        v.startY = pt.y;
                    }
                } else if (panning && (m == WM_MOUSEMOVE || m == WM_LBUTTONUP)) {
                    v.dragPhoto(pt.x, pt.y);
                    if (m == WM_LBUTTONUP) {
                        if (!v.panMoved) {
                            if (v.fullFit || v.wheelZoomed) v.showPhoto(v.fitted);
                            else v.fitPhoto();
                        }
                        v.cancelGesture();
                        release = true;
                    } else if (!v.panMoved) return 0;
                } else if (m == WM_KEYDOWN && wp == VK_ESCAPE) v.fitted = -1;
                else if (m == WM_KEYDOWN && wp == 'F' && !down(VK_CONTROL)) {
                    v.fitPhoto();
                    if (panning) v.panMoved = true;
                } else if (m == WM_KEYDOWN && wp == VK_RETURN && !(lp & (1LL << 30))) v.queue(v.fitted, 1);
                else return 0;
                if (v.fitted < 0) v.resetLens();
                if (v.fitted < 0 && panning) {
                    v.cancelGesture();
                    release = true;
                }
                replacePlayer = previous != v.fitted || playAgain;
                if (replacePlayer && v.fitted >= 0 && v.files[v.fitted].playable()) {
                    enlarged = {v.fitted, v.files[v.fitted].name, {}, true};
                    v.previewError = -1;
                }
                handled = !viewerControl;
            }
        }
        // Capture changes dispatch synchronously, so never hold the view lock here.
        if (handled) {
            if (m == WM_LBUTTONDOWN && !capture && replacePlayer) SetFocus(h);
            if (replacePlayer) {
                if (!v.parallel.empty()) stopParallel(v, h, false);
                if (v.movie.active()) closeMovie(v.movie, h);
                if (enlarged.index >= 0) startMovie(v, h, std::move(enlarged));
            }
            if (capture) {
                SetCapture(h);
                if (GetCapture() != h) {
                    std::lock_guard guard(v.lock);
                    v.cancelGesture();
                }
            }
            if (release && GetCapture() == h) ReleaseCapture();
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
    }
    auto & intent = v.intent;
    // A folder replacement may retire the viewer between two timer ticks.
    if (m == WM_PAINT && v.movie.active() && v.movie.target.enlarged && !v.movie.busy) {
        RECT bounds{};
        if (!videoRect(v, v.movie.target, bounds)) closeMovie(v.movie, h);
    }
    if (m == WM_PAINT || m == WM_SHOWWINDOW || m == WM_DESTROY || m == WM_NCDESTROY || m == WM_CANCELMODE) {
        int mode;
        {std::lock_guard guard(v.lock);
        mode = v.fitted < 0 ? v.options.trigger:0;}
        if (!mode || v.parked || v.closing || m == WM_DESTROY || m == WM_NCDESTROY || (m == WM_SHOWWINDOW && !wp)) {
            if (!v.parallel.empty() || intent.mode >= 3) stopParallel(v, h, false);
            if (intent.armed) KillTimer(h, previewTimer);
            intent = {};
        } else if (!intent.armed) intent.armed = SetTimer(h, previewTimer, 75, nullptr) != 0;
        if (v.movie.active() && !v.movie.busy && v.movie.origin && mode != v.movie.origin) closeMovie(v.movie, h);
    }
    if (m == WM_TIMER && wp == previewTimer) {
        POINT pt{-1, -1};
        POINT screen{};
        if (GetCursorPos(&screen)) {
            auto under = WindowFromPoint(screen);
            if (under == h || IsChild(h, under)) {
                pt = screen;
                if (!ScreenToClient(h, &pt)) pt = {-1, -1};
            }
        }
        if (intent.armed) previewTick(v, h, clockMs(), pt);
        return 0;
    }
    if (m == WM_MOUSEWHEEL || m == WM_VSCROLL) {
        v.groupStopped = false;
        intent.since = clockMs();
        intent.attempted = false;
        intent.seen.clear();
        intent.completed = false;
    }
    if (m == WM_TIMER && wp >= rewindBase && wp < rewindBase + limit) {
        if (v.updatingGroup) return 0;
        int id = int(wp - rewindBase);
        auto it = v.parallel.find(id);
        auto & clip = it == v.parallel.end() ? v.movie:it->second;
        if (clip.rewindTimer == wp && !clip.busy) {
            PlayerAccess access(v, h, it != v.parallel.end());
            cancelRewind(clip, h);
            updateMovie(v, h, false, &clip);
        }
        return 0;
    }
    if (m == WM_TIMER && wp == gifTimer) {
        if (v.updatingGroup || v.movie.busy) return 0;
        if (v.movie.gif) updateMovie(v, h, false);
        {
            PlayerAccess access(v, h, !v.parallel.empty());
            for (auto& [id, clip]:v.parallel) {
                (void)id;
                if (v.stopGroup || v.closing || v.parked) break;
                if (clip.gif) updateMovie(v, h, false, &clip);
            }
        }
        if (!v.movie.gif && std::none_of(v.parallel.begin(), v.parallel.end(),
           [](const auto & pair) {
               return bool(pair.second.gif);
           })) KillTimer(h, gifTimer);
        return 0;
    }
    if (m == WM_DESTROY || m == WM_NCDESTROY) KillTimer(h, gifTimer);
    if (m == WM_TIMER && wp == videoTimer) {
        updateMovie(v, h, false);
        return 0;
    }
    {
    InlineVideo * selected = v.movie.active() ?&v.movie:nullptr;
    bool groupInput = m == WM_MOUSEMOVE || m == WM_MOUSELEAVE || m == WM_LBUTTONDOWN ||
        m == WM_LBUTTONDBLCLK || m == WM_LBUTTONUP || m == WM_CAPTURECHANGED ||
        m == WM_CANCELMODE || m == WM_DESTROY || m == WM_NCDESTROY || m == WM_KILLFOCUS ||
        m == WM_SHOWWINDOW || m == WM_MOUSEWHEEL || m == WM_VSCROLL || m == WM_MBUTTONDOWN ||
        m == WM_RBUTTONDOWN || m == WM_KEYDOWN;
    if (v.updatingGroup && (m == WM_CANCELMODE || m == WM_KILLFOCUS || m == WM_MOUSEWHEEL ||
       m == WM_VSCROLL || (m == WM_KEYDOWN && wp == VK_ESCAPE))) {
        v.stopGroup = true;
        v.groupStopped = m == WM_KEYDOWN;
    }
    bool dispatchGroup = !v.updatingGroup && !v.parallel.empty() && groupInput;
    PlayerAccess inputAccess(v, h, dispatchGroup);
    if (dispatchGroup) {
        POINT pos{short(LOWORD(lp)), short(HIWORD(lp))};
        bool pointer = m == WM_MOUSEMOVE || m == WM_LBUTTONDOWN || m == WM_LBUTTONUP || m == WM_LBUTTONDBLCLK;
        bool escape = m == WM_KEYDOWN && wp == VK_ESCAPE;
        bool reset = m == WM_CANCELMODE || m == WM_DESTROY || m == WM_NCDESTROY || m == WM_KILLFOCUS ||
            (m == WM_SHOWWINDOW && !wp) || m == WM_MOUSEWHEEL || m == WM_VSCROLL || m == WM_MBUTTONDOWN;
        if (reset || escape || m == WM_RBUTTONDOWN || (m == WM_KEYDOWN && wp != VK_SPACE)) {
            stopParallel(v, h, !reset);
            if (escape) return 0;
        } else {
            for (auto& [id, clip]:v.parallel) {
                if (clip.busy || !clip.active()) continue;
                bool inside = pointer && pos.y >= clip.viewportTop && PtInRect(&clip.target.rect, pos);
                if (m == WM_MOUSELEAVE || (m == WM_MOUSEMOVE && !inside && !clip.scrubbing)) showProgress(clip, false);
                if (inside) v.groupFocus = id;
                if (clip.scrubbing || (inside && (!selected || !selected->scrubbing))) selected = &clip;
            }
            if (m == WM_KEYDOWN && wp == VK_SPACE) {
                auto it = v.parallel.find(v.groupFocus);
                if (it == v.parallel.end()) it = v.parallel.begin();
                selected = &it->second;
            }
        }
    }
    if (intent.mode >= 3 && m == WM_KEYDOWN && wp == VK_ESCAPE && !selected && !v.groupStopped) {
        stopParallel(v, h, true);
        return 0;
    }
    if (selected && !selected->busy) {
        auto & video = *selected;
        POINT pt{short(LOWORD(lp)), short(HIWORD(lp))};
        // Calls to child windows and MFPlay can pump messages. Protect the
        // standalone player too while its controls hold a live reference.
        struct ControlScope {
            InlineVideo & clip;
            explicit ControlScope(InlineVideo & c):clip(c) {
                clip.busy = true;
            }
            ~ControlScope() {
                clip.busy = false;
            }
        };
        if (video.scrubbing) {
            ControlScope scope(video);
            if (m == WM_CAPTURECHANGED) {
                video.scrubbing = false;
                return 0;
            }
            if (m == WM_MOUSEMOVE || m == WM_LBUTTONUP) {
                showProgress(video, PtInRect(&video.target.rect, pt), pt);
                scrubTo(video, pt.x, m == WM_LBUTTONUP);
                if (m == WM_LBUTTONUP) {
                    video.scrubbing = false;
                    if (GetCapture() == h) ReleaseCapture();
                    showProgress(video, PtInRect(&video.target.rect, pt), pt);
                }
                return 0;
            }
        }
        if (m == WM_MOUSEMOVE || m == WM_MOUSELEAVE) {
            ControlScope scope(video);
            showProgress(video, m == WM_MOUSEMOVE && !overStrip && PtInRect(&video.target.rect, pt), pt);
        }
        if ((m == WM_LBUTTONDOWN || m == WM_LBUTTONDBLCLK) && video.duration &&
           video.track.right - video.track.left >= 12 && PtInRect(&video.track, pt)) {
            ControlScope scope(video);
            SetCapture(h);
            video.scrubbing = GetCapture() == h;
            showProgress(video, true, pt);
            scrubTo(video, pt.x, true);
            return 0;
        }
        if ((m == WM_LBUTTONDOWN || m == WM_LBUTTONDBLCLK) &&
           video.soundShown && PtInRect(&video.button, POINT{short(LOWORD(lp)), short(HIWORD(lp))})) {
            ControlScope scope(video);
            if (m == WM_LBUTTONDOWN && video.muted) {
                for (auto & item:v.parallel) {
                    auto & other = item.second;
                    if (&other == selected || other.muted || !other.player) continue;
                    if (FAILED(other.player->SetMute(TRUE))) return 0;
                    other.muted = true;
                    refreshSound(other);
                }
            }
            if (m == WM_LBUTTONDOWN && video.player && !FAILED(video.player->SetMute(!video.muted))) {
                video.muted = !video.muted;
                refreshSound(video);
            }
            return 0;
        }
        if (m == WM_KEYDOWN && wp == VK_SPACE) {
            if (!(lp & (1LL << 30))) updateMovie(v, h, true, selected);
            return 0;
        }
        bool escape = m == WM_KEYDOWN && wp == VK_ESCAPE;
        bool inside = m == WM_LBUTTONDOWN && short(HIWORD(lp)) >= video.viewportTop && PtInRect(&video.target.rect, POINT{short(LOWORD(lp)), short(HIWORD(lp))});
        if (m == WM_CANCELMODE || m == WM_DESTROY || m == WM_NCDESTROY || m == WM_LBUTTONDOWN ||
           m == WM_RBUTTONDOWN || m == WM_MBUTTONDOWN || m == WM_MOUSEWHEEL || m == WM_VSCROLL ||
           m == WM_KEYDOWN || m == WM_KILLFOCUS || (m == WM_SHOWWINDOW && !wp)) {
            int index = video.target.index;
            closeMovie(video, h);
            if (selected != &v.movie) v.parallel.erase(index);
            if (escape || inside) return 0;
        }
    }
    }
    if (viewerControl) return 0;
    LRESULT menuResult = 0;
    if (menuMessage(m, wp, lp, menuResult)) return menuResult;
    if (m == WM_DESTROY) {
        Wh_Log(L"DETACH child resources begin");
        KillTimer(h, 0x153);
        destroySurfaceResources(v, h);
        Wh_Log(L"DETACH child resources end");
        return DefSubclassProc(h, m, wp, lp);
    }
    if (m == WM_NCDESTROY) {
        suspendSurface(v, h);
        RemovePropW(h, galleryPaneProperty);
        if (!v.closing.exchange(true)) v.dead = true;
        auto result = DefSubclassProc(h, m, wp, lp);
        HWND expected = h;
        v.surface.compare_exchange_strong(expected, nullptr);
        return result;
    }
    if (m == WM_CANCELMODE) {
        KillTimer(h, 0x153);
        {std::lock_guard guard(v.lock);
        v.motion.stop();}
        if (v.parked) releasePaint(v);
        if (v.modal) {
            EndMenu();
            if (v.closing) closeLikesDialogs(v, h);
        }
        if (GetCapture() == h) ReleaseCapture();
        {std::lock_guard guard(v.lock);
        v.cancelGesture();}
        return 0;
    }
    if (m == WM_GETDLGCODE) return DLGC_WANTALLKEYS | DLGC_WANTARROWS | DLGC_WANTCHARS;
    if (m == WM_SETCURSOR) {
        std::lock_guard guard(v.lock);
        auto cursor = (v.fitted >= 0 || v.gesture == Gesture::Middle) ? IDC_HAND:IDC_ARROW;
        SetCursor(LoadCursorW(nullptr, cursor));
        return TRUE;
    }
    if (v.parked) {
        // Do not bubble a wheel packet back to the forwarding parent.
        if (m == WM_MOUSEWHEEL || m == WM_MOUSEHWHEEL) return 0;
        if (m == WM_PAINT) {
            paint(v, h);
            return 0;
        }
        if (m == WM_ERASEBKGND) return 1;
        return DefSubclassProc(h, m, wp, lp);
    }
    if (v.closing || !IsWindowVisible(v.host.tab)) {
        if (m == WM_MOUSEWHEEL) return 0;
        return DefSubclassProc(h, m, wp, lp);
    }
    if ((m == WM_LBUTTONDOWN || m == WM_RBUTTONDOWN || m == WM_MBUTTONDOWN || m == WM_KEYDOWN) &&
        activeTab(v.host.frame) != v.host.tab) return 0;
    auto & g = v.grid;
    int x = short(LOWORD(lp)), y = short(HIWORD(lp));
    if (m == WM_KILLFOCUS || m == WM_MOUSEWHEEL || m == WM_KEYDOWN ||
       m == WM_LBUTTONDOWN || m == WM_RBUTTONDOWN ) {
        bool releaseGrab = false;
        bool keepWheel = false;
        {std::lock_guard guard(v.lock);
         if (m == WM_KILLFOCUS || m == WM_KEYDOWN || m == WM_MOUSEWHEEL) v.photoPress = -1;
         keepWheel = m == WM_MOUSEWHEEL && !(wp & MK_CONTROL) && v.motion.wheel;
         if (!keepWheel) v.motion.stop();
         if (v.gesture == Gesture::Middle) {
             v.cancelGesture();
             releaseGrab = true;
         }}
        if (releaseGrab && GetCapture() == h) ReleaseCapture();
        if (!keepWheel) KillTimer(h, 0x153);
    }
    VideoTarget play;
    [[maybe_unused]] bool zoomStarted = false;
    bool capture = false, release = false, drag = false, menu = false, repaint = true;
    const char * verb = nullptr;
    POINT menuPoint{x, y};
    switch (m) {
    case WM_TIMER:{
        if (wp != 0x153) return DefSubclassProc(h, m, wp, lp);
        std::lock_guard guard(v.lock);
        int before = g.scroll;
        v.motion.frame(g, grabTime(), v.options);
        if (before != g.scroll) {
            if (v.motion.pressed) v.lastInput = clockMs();
            v.restoring = false;
        }
        else repaint = false;
        if (!v.motion.running()) KillTimer(h, 0x153);
        break;
    }
    case WM_PAINT:{
        paint(v, h);
        refreshTools(v, h);
        if (v.restoreDrop && !v.dropReady) {
            bool ready = false;
            {std::lock_guard guard(v.lock);
            ready = !v.virtualRows();}
            if (ready) {
                v.restoreDrop = false;
                installFolderDrop(v, h);
            }
        }
        return 0;
    }
    case WM_ERASEBKGND:return 1;
    case WM_SETFOCUS:case WM_KILLFOCUS:
        return DefSubclassProc(h, m, wp, lp);
    case WM_SIZE:case WM_SHOWWINDOW:{
        auto result = DefSubclassProc(h, m, wp, lp);
        if (m == WM_SIZE) {
            RECT bounds{};
            if (GetClientRect(h, &bounds)) {
                std::lock_guard guard(v.lock);
                if (bounds.right > 0 && bounds.bottom > 0 &&
                    (bounds.right != v.requestedWidth || bounds.bottom != v.requestedHeight))
                    v.layout(bounds.right, bounds.bottom);
            }
        }
        InvalidateRect(h, nullptr, FALSE);
        return result;
    }
    case WM_MOUSEWHEEL:{
        std::lock_guard guard(v.lock);
        int delta = short(HIWORD(wp));
        if (wp & MK_CONTROL) {
            v.target = std::clamp(v.target + (delta > 0 ? 24:-24), 64, 512);
            try {
                v.rebuild();
            } catch (...) {
                v.closing = true;
            }
        } else if (v.options.wheelEnabled() && v.gesture == Gesture::None) {
            bool alreadyRolling = v.motion.wheel;
            repaint = false;
            v.motion.roll(g, -double(delta) * v.px(140) / 120., grabTime(), v.options, v.host.dpi);
            if (!alreadyRolling && v.motion.running() && !SetTimer(h, 0x153, 10, nullptr)) {
                g.seek(g.scroll - 1LL * delta * v.px(140) / 120);
                v.motion.stop();
                repaint = true;
            }
        } else g.seek(g.scroll - 1LL * delta * v.px(140) / 120);
        ++v.wheels;
        v.restoring = false;
        v.lastInput = clockMs();
        break;
    }
    case WM_LBUTTONDOWN:case WM_LBUTTONDBLCLK:case WM_RBUTTONDOWN:{
        SetFocus(h);
        std::lock_guard guard(v.lock);
        v.cancelGesture();
        v.restoring = false;
        if (x >= g.width - g.rail && g.maximum() && m != WM_RBUTTONDOWN) {
            if (y < g.arrow() || y >= g.height - g.arrow()) {
                g.seek(g.scroll + (y < g.arrow() ?-1:1) * v.px(40));
                v.lastInput = clockMs();
                break;
            }
            int offset = y - g.thumbY();
            v.grab = offset >= 0 && offset < g.thumb() ? offset:g.thumb() / 2;
            g.drag(y - v.grab);
            v.gesture = Gesture::Thumb;
            capture = true;
            v.lastInput = clockMs();
        } else {
            int id = v.galleryHit(x, y);
            ++v.clicks;
            bool ctrl = (wp & MK_CONTROL) != 0, shift = (wp & MK_SHIFT) != 0;
            if (m == WM_RBUTTONDOWN) {
                if (id < 0) v.selection.clear();
                else if (v.library || !v.selection.contains(id)) v.selection.click(id, false, false, int(v.files.size()));
                else v.selection.focus = id;
                break;
            }
            v.previewError = -1;
            if (id >= 0 && !ctrl && v.files[id].playable() &&
               onBadge(g.tiles[id], g.scroll, v.px(24), x, y)) {

                if (m == WM_LBUTTONDOWN) {
                    play.index = id;
                    play.name = v.files[id].name;
                    if (shift) {
                        v.openPhoto(id);
                        play.enlarged = true;
                        zoomStarted = true;
                    }
                }
                break;
            }
            v.startX = x;
            v.startY = y;
            if (id >= 0) {
                if (!ctrl && !shift && v.selection.contains(id) && v.selection.items.size() > 1) {
                    v.collapse = id;
                    v.selection.focus = id;
                } else v.selection.click(id, ctrl, shift, int(v.files.size()));
                v.gesture = Gesture::Item;
                capture = true;
                if (!ctrl && !shift && (v.files[id].playable() || !v.files[id].failed) &&
                   y + g.scroll < g.tiles[id].y + g.tiles[id].h) v.photoPress = id;
            } else {
                if (ctrl) v.marqueeBase = v.selection.items; else v.selection.clear();
                v.gesture = Gesture::Marquee;
                v.marqueeX = x;
                v.marqueeY = y + g.scroll;
                v.marqueeEndY = v.marqueeY;
                capture = true;
            }
        }
        break;
    }
    case WM_MBUTTONDOWN:{
        SetFocus(h);
        std::lock_guard guard(v.lock);
        if (!v.options.dragEnabled()) return 0;
        v.cancelGesture();
        v.gesture = Gesture::Middle;
        v.motion.begin(x, y, g.scroll, grabTime(), v.host.dpi);
        v.restoring = false;
        capture = true;
        break;
    }
    case WM_MOUSELEAVE:{
        std::lock_guard guard(v.lock);
        v.hoverX = v.hoverY = -1;
        break;
    }
    case WM_MOUSEMOVE:{
        std::lock_guard guard(v.lock);
        if (v.options.hoverNames && !v.options.captions) {
            int previous = v.galleryHit(v.hoverX, v.hoverY);
            if (v.hoverX < 0) {
                TRACKMOUSEEVENT track{sizeof(TRACKMOUSEEVENT), TME_LEAVE, h, 0};
                TrackMouseEvent(&track);
            }
            v.hoverX = x;
            v.hoverY = y;
            if (v.gesture == Gesture::None) {
                repaint = previous != v.galleryHit(x, y);
                break;
            }
        }
        if (v.gesture == Gesture::Thumb) {
            g.drag(y - v.grab);
            v.restoring = false;
            v.lastInput = clockMs();
        }
        else if (v.gesture == Gesture::Middle) {
            bool wasRunning = v.motion.running();
            v.motion.move(x, y, grabTime(), v.options);
            repaint = false;
            if (!wasRunning && v.motion.running()) SetTimer(h, 0x153, 10, nullptr);
        }
        else if (v.gesture == Gesture::Marquee) {
            v.marquee(x, y);
        }
        else if (v.gesture == Gesture::Item) {
            int dx = std::max(4, GetSystemMetrics(SM_CXDRAG)), dy = std::max(4, GetSystemMetrics(SM_CYDRAG));
            if ((std::abs(x - v.startX) >= dx || std::abs(y - v.startY) >= dy) && !v.selection.items.empty()) {
                v.cancelGesture();
                drag = true;
                release = true;
            } else repaint = false;
        } else return 0;
        break;
    }
    case WM_CAPTURECHANGED:{
        {std::lock_guard guard(v.lock);
        v.cancelGesture();}
        InvalidateRect(h, nullptr, FALSE);
        return DefSubclassProc(h, m, wp, lp);
    }
    case WM_LBUTTONUP:case WM_MBUTTONUP:{
        std::lock_guard guard(v.lock);
        if ((m == WM_MBUTTONUP && v.gesture != Gesture::Middle) ||
           (m == WM_LBUTTONUP && v.gesture == Gesture::Middle)) return 0;
        if (v.gesture == Gesture::Middle) {
            v.motion.release(grabTime(), v.options);
            v.gesture = Gesture::None; // releasing capture must preserve the flick
        }
        if (v.gesture == Gesture::Item && v.collapse >= 0) {
            v.selection.click(v.collapse, false, false, int(v.files.size()));
        }
        int id = v.photoPress;
        if (m == WM_LBUTTONUP && v.gesture == Gesture::Item && id >= 0 && id < int(v.files.size()) &&
           !(wp & MK_CONTROL) && !(wp & MK_SHIFT) && v.galleryHit(x, y) == id && y + g.scroll < g.tiles[id].y + g.tiles[id].h) {
            v.openPhoto(id);
            v.hoverX = v.hoverY = -1;
            if (v.files[id].playable()) play = {id, v.files[id].name, {}, true};
            v.motion.stop();
            zoomStarted = true;
        }
        v.cancelGesture();
        release = true;
        break;
    }
    case WM_RBUTTONUP:menu = true;
    break;
    case WM_CONTEXTMENU:{
        if (x == -1 && y == -1) {
            std::lock_guard guard(v.lock);
            int id = v.selection.focus;
            if (id >= 0 && id < int(g.tiles.size())) {
                auto t = g.tiles[id];
                menuPoint = {t.x + t.w / 2, t.y - g.scroll + t.h / 2};
            }
            else menuPoint = {8, 8};
            ClientToScreen(h, &menuPoint);
        } else menuPoint = {x, y};
        nativeMenu(v, h, menuPoint);
        InvalidateRect(h, nullptr, FALSE);
        return 0;
    }
    case WM_KEYDOWN:{
        std::lock_guard guard(v.lock);
        if (v.layoutPending && v.grid.tiles.size() != v.files.size() && wp != VK_ESCAPE) return 0;
        v.restoring = false;
        bool ctrl = down(VK_CONTROL), shift = down(VK_SHIFT);
        if (wp == VK_ESCAPE) {
            if (v.gesture != Gesture::None) {
                v.cancelGesture();
                release = true;
            }
            else {
                v.forgetMode = true;
                v.closing = true;
                signalMonitor();
            }
        } else if (wp == VK_F5) v.rescan = true;
        else if (ctrl && shift && wp == 'R' && !(lp & (1LL << 30)) && v.gesture == Gesture::None) {
            v.reroll();
        } else if (ctrl && wp == 'A') {
            v.selection.all(int(v.files.size()));
        }
        else if (ctrl && wp == 'C') verb = "copy";
        else if (ctrl && wp == 'X') verb = "cut";
        else if (ctrl && wp == 'V') verb = "paste";
        else if (wp == VK_DELETE) verb = "delete";
        else if (wp == VK_APPS || (wp == VK_F10 && shift)) {
            int id = v.selection.focus;
            if (id >= 0 && id < int(g.tiles.size())) {
                auto t = g.tiles[id];
                menuPoint = {t.x + t.w / 2, t.y - g.scroll + t.h / 2};
            } else menuPoint = {8, 8};
            menu = true;
        } else if (wp == VK_RETURN && !(lp & (1LL << 30))) {
            int id = v.selection.focus;
            if (shift && id >= 0 && id < int(v.files.size()) && v.files[id].playable() && v.gesture == Gesture::None) {
                v.openPhoto(id);
                play = {id, v.files[id].name, {}, true};
                zoomStarted = true;
            } else v.queue(id, 1);
        }
        else if (wp == VK_HOME || wp == VK_END) {
            int id = wp == VK_HOME ? 0:int(g.tiles.size()) - 1;
            if (!g.tiles.empty()) {
                v.selection.click(id, false, shift, int(v.files.size()));
            }
            g.seek(wp == VK_HOME ? 0:g.maximum());
            v.lastInput = clockMs();
        } else if (wp == VK_NEXT || wp == VK_PRIOR) {
            g.seek(g.scroll + (wp == VK_NEXT ? 1:-1) * g.height * 9 / 10);
            v.lastInput = clockMs();
        } else if (wp == VK_LEFT || wp == VK_RIGHT || wp == VK_UP || wp == VK_DOWN) {
            int id = g.step(v.selection.focus, (wp == VK_RIGHT) - (wp == VK_LEFT), (wp == VK_DOWN) - (wp == VK_UP));
            if (id >= 0) {
                v.selection.click(id, false, shift, int(v.files.size()));
                g.reveal(id);
            }
        }
        break;
    }
    case WM_VSCROLL:{
        std::lock_guard guard(v.lock);
        switch (LOWORD(wp)) {
        case SB_LINEUP:g.seek(g.scroll - v.px(40));
        break;
        case SB_LINEDOWN:g.seek(g.scroll + v.px(40));
        break;
        case SB_PAGEUP:g.seek(g.scroll - g.height);
        break;
        case SB_PAGEDOWN:g.seek(g.scroll + g.height);
        break;
        case SB_TOP:g.seek(0);
        break;
        case SB_BOTTOM:g.seek(g.maximum());
        break;
        default:break;
        }
        v.lastInput = clockMs();
        break;
    }
    case WM_KEYUP:case WM_CHAR:case WM_RBUTTONDBLCLK:
    case WM_MOUSEHWHEEL:case WM_HSCROLL:return 0;
    default:return DefSubclassProc(h, m, wp, lp);
    }
    if (zoomStarted) {
        if (v.movie.active() && !v.movie.busy) closeMovie(v.movie, h);
        if (!v.parallel.empty()) stopParallel(v, h, false);
    }
    if (play.index >= 0) {
        if (intent.mode >= 3) stopParallel(v, h, true);
        startMovie(v, h, std::move(play));
    }
    if (capture) SetCapture(h);
    if (release && GetCapture() == h) ReleaseCapture();
    if (m == WM_MBUTTONDOWN && capture) SetCursor(LoadCursorW(nullptr, IDC_HAND));
    if (m == WM_MBUTTONUP) SetCursor(LoadCursorW(nullptr, IDC_ARROW));
    if (drag) nativeDrag(v, h);
    if (menu || verb) {
        if (verb) GetCursorPos(&menuPoint); else ClientToScreen(h, &menuPoint);
        nativeMenu(v, h, menuPoint, verb);
    }
    if (repaint) InvalidateRect(h, nullptr, FALSE);
    return 0;
}
LRESULT CALLBACK paneProc(HWND h, UINT m, WPARAM wp, LPARAM lp, DWORD_PTR data) {
    try {
        return paneProcImpl(h, m, wp, lp, data);
    }
    catch (...) {
        if (auto v = windowSession(h)) v->closing = true;
        if (GetCapture() == h) ReleaseCapture();
        return DefSubclassProc(h, m, wp, lp);
    }
}
constexpr wchar_t surfaceClass[] = L"MG9.Gallery.PrivateSurface.0179";
std::atomic<bool> surfaceClassReady{false};
bool ensureSurfaceClass() {
    if (surfaceClassReady) return true;
    WNDCLASSW wc{};
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = surfaceClass;
    if (!RegisterClassW(&wc)) return false;
    surfaceClassReady = true;
    return true;
}
// The native DirectUI is a read-only geometry reference. Host under the
// enclosing tab (or frame for a view outside the tab HWND tree), never
// under the Shell folder pane or DirectUIHWND itself.
HWND chooseSurfaceOwner(const Folder & f) {
    if (f.tab && f.tab != f.frame && cls(f.tab, L"ShellTabWindowClass") &&
       IsChild(f.tab, f.content)) return f.tab;
    return f.frame;
}
bool surfaceIdentity(const View & v) {
    const auto & f = v.host;
    if (!v.overlayOwner || !v.nativePane || !IsWindow(f.frame) || !IsWindow(f.tab) ||
       !IsWindow(v.overlayOwner) || !IsWindow(v.nativePane) || !IsWindow(f.content) ||
       !cls(f.content, L"DirectUIHWND") || !cls(v.nativePane, L"SHELLDLL_DefView") ||
       GetParent(f.content) != v.nativePane || GetAncestor(f.content, GA_ROOT) != f.frame ||
       chooseSurfaceOwner(f) != v.overlayOwner) return false;
    auto tab = tabAncestor(f.content, f.frame);
    return (!tab || tab == f.tab) &&
        GetWindowThreadProcessId(f.content, nullptr) == GetCurrentThreadId() &&
        GetWindowThreadProcessId(v.overlayOwner, nullptr) == GetCurrentThreadId();
}
bool mapSurfaceRect(HWND from, HWND to, RECT & r) {
    SetLastError(ERROR_SUCCESS);
    auto result = MapWindowPoints(from, to, reinterpret_cast<POINT*>(&r), 2);
    return result != 0 || GetLastError() == ERROR_SUCCESS;
}
bool nativeSurfaceBounds(const View & v, RECT & rect) {
    return GetClientRect(v.host.content, &rect) && !IsRectEmpty(&rect) &&
        mapSurfaceRect(v.host.content, v.overlayOwner, rect);
}
bool surfaceVisible(const View & v) {
    return !IsIconic(v.host.frame) && IsWindowVisible(v.host.content) &&
           IsWindowVisible(v.host.tab) && IsWindowVisible(v.overlayOwner) &&
           (v.overlayOwner != v.host.frame || v.host.tab == v.host.frame ||
                activeTab(v.host.frame) == v.host.tab);
}
bool updateSurface(View & v, HWND h) {
    if (v.surface.load() != h || v.surfaceDestroying || v.closing) return false;
    // A parked tab can temporarily have no usable native pane. Do not
    // retire its cached gallery solely because Explorer hid that tab.
    if (v.parked && v.host.tab != v.host.frame &&
        IsWindow(v.host.tab) && !IsWindowVisible(v.host.tab)) {
        if (GetWindowLongPtrW(h, GWL_STYLE) & WS_VISIBLE) ShowWindow(h, SW_HIDE);
        v.surfaceInvalidSince = 0;
        return true;
    }
    if (!surfaceIdentity(v) || GetParent(h) != v.overlayOwner) {
        // Never paint over an unverified native location. A transient native
        // pane replacement can settle without destroying our own surface.
        if (GetWindowLongPtrW(h, GWL_STYLE) & WS_VISIBLE) ShowWindow(h, SW_HIDE);
        U now = clockMs();
        if (!v.surfaceInvalidSince) {
            v.surfaceInvalidSince = now;
            signalNavigation();
            Wh_Log(L"OVERLAY native reference awaiting revalidation");
        }
        if (now - v.surfaceInvalidSince < 350 && IsWindow(v.host.tab) &&
            GetParent(h) == v.overlayOwner) return true;
        v.dead = true;
        v.closing = true;
        signalMonitor();
        Wh_Log(L"OVERLAY native reference retired");
        return false;
    }
    v.surfaceInvalidSince = 0;
    RECT desired{}, current{};
    if (!surfaceVisible(v) || !nativeSurfaceBounds(v, desired)) {
        // WS_VISIBLE can remain set while an ancestor is hidden.
        if (GetWindowLongPtrW(h, GWL_STYLE) & WS_VISIBLE) ShowWindow(h, SW_HIDE);
        return true;
    }
    bool exact = GetWindowRect(h, &current) && mapSurfaceRect(nullptr, v.overlayOwner, current) &&
        EqualRect(&current, &desired);
    bool nativeAbove = nativeBranchAbove(v.overlayOwner, h, v.host.content,
        [](HWND w) { return GetParent(w); },
        [](HWND w) { return GetWindow(w, GW_HWNDPREV); });
    if (!exact || !IsWindowVisible(h) || nativeAbove) {
        if (!SetWindowPos(h, HWND_TOP, desired.left, desired.top, desired.right - desired.left,
                        desired.bottom - desired.top, SWP_NOACTIVATE | SWP_SHOWWINDOW)) {
            v.dead = true;
            v.closing = true;
            ShowWindow(h, SW_HIDE);
            signalMonitor();
            return false;
        }
        if (nativeAbove && clockMs() - v.surfaceRaiseAt >= 1000) {
            v.surfaceRaiseAt = clockMs();
            Wh_Log(L"OVERLAY restored above native pane tab=%p", v.host.tab);
        }
    }
    return true;
}
void destroySurface(View & v, HWND h) {
    if (v.surface.load() != h || v.surfaceDestroying || !IsWindow(h) ||
       GetWindowThreadProcessId(h, nullptr) != GetCurrentThreadId()) return;
    v.surfaceDestroying = true;
    Wh_Log(L"OVERLAY own surface destroy begin");
    if (GetCapture() == h) ReleaseCapture();
    if (v.surface.load() == h && IsWindow(h)) {
        if (!DestroyWindow(h)) {
            v.surfaceDestroying = false;
            Wh_Log(L"OVERLAY own surface destroy failed error=%lu", GetLastError());
        }
    }
    Wh_Log(L"OVERLAY own surface destroy end");
}
bool createSurface(View & v) {
    if (v.closing || v.surface.load() || !surfaceClassReady) return false;
    if (!IsWindow(v.host.content)) return false;
    v.nativePane = GetParent(v.host.content);
    v.overlayOwner = chooseSurfaceOwner(v.host);
    RECT r{};
    if (!surfaceIdentity(v) || !surfaceVisible(v) || !nativeSurfaceBounds(v, r)) {
        Wh_Log(L"OVERLAY hold unverified UI owner or native bounds frame=%p tab=%p native=%p owner=%p",
               v.host.frame, v.host.tab, v.host.content, v.overlayOwner);
        return false;
    }
    HWND h = CreateWindowExW(WS_EX_NOPARENTNOTIFY, surfaceClass, L"",
        WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_TABSTOP,
        r.left, r.top, r.right - r.left, r.bottom - r.top, v.overlayOwner, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!h) {
        Wh_Log(L"OVERLAY private window creation failed error=%lu", GetLastError());
        return false;
    }
    // The marker is on our own window, not the native pane. It allows native
    // tab detection to account for the overlay being above the folder view.
    if (!SetPropW(h, galleryPaneProperty, reinterpret_cast<HANDLE>(v.nativePane))) {
        Wh_Log(L"OVERLAY private marker failed error=%lu", GetLastError());
        DestroyWindow(h);
        return false;
    }
    v.surface = h;
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(h, paneProc, 0)) {
        Wh_Log(L"OVERLAY private input subclass failed");
        v.surface = nullptr;
        RemovePropW(h, galleryPaneProperty);
        DestroyWindow(h);
        return false;
    }
    v.oleReady = SUCCEEDED(OleInitialize(nullptr));
    installFolderDrop(v, h);
    if (!armSurface(v, h) || !updateSurface(v, h) ||
        v.surfaceInvalidSince || !surfaceIdentity(v)) {
        Wh_Log(L"OVERLAY private timer or initial positioning failed");
        v.closing = true;
        destroySurface(v, h);
        return false;
    }
    Wh_Log(L"OVERLAY surface=%p owner=%p native=%p native drop=%d", h, v.overlayOwner, v.host.content, int(v.dropReady));
    return v.surface.load() == h && !v.closing;
}
// Only a temporary dispatcher on the stable frame is needed to create our
// window on the Explorer UI thread; no DirectUI subclass is installed.
LRESULT CALLBACK surfaceDispatch(HWND h, UINT m, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (surfaceMessage() && m == surfaceMessage() && !wp) {
        try {
            auto s = session();
            if (s && s->host.frame == h) return createSurface(*s);
        } catch (...) {
            if (auto s = session()) s->closing = true;
        }
        return FALSE;
    }
    return DefSubclassProc(h, m, wp, lp);
}
bool attachSurface(Session const & s) {
    HWND frame = s->host.frame;
    if (!surfaceMessage() || !ensureSurfaceClass() || !IsWindow(frame) ||
       !WindhawkUtils::SetWindowSubclassFromAnyThread(frame, surfaceDispatch, 0)) return false;
    bool ok = SendMessageW(frame, surfaceMessage(), 0, 0) != 0;
    if (IsWindow(frame)) WindhawkUtils::RemoveWindowSubclassFromAnyThread(frame, surfaceDispatch);
    return ok;
}
void detachSurface(Session const & s) {
    // No action targets the underlying shell pane, even if it is already gone.
    // Keep the session published until our window's NCDESTROY has completed.
    while (auto h = s->surface.load()) {
        if (!IsWindow(h) || !cls(h, surfaceClass)) {
            // A retired/reused HWND is not ours to destroy.
            HWND expected = h;
            s->surface.compare_exchange_strong(expected, nullptr);
            break;
        }
        HWND pane = reinterpret_cast<HWND>(GetPropW(h, galleryPaneProperty));
        if (!pane) {
            // WM_NCDESTROY removes the marker before forwarding. Do not
            // withdraw its session while that callback is still executing.
            pumpShell();
            Sleep(5);
            continue;
        }
        if (pane != s->nativePane) {
            HWND expected = h;
            s->surface.compare_exchange_strong(expected, nullptr);
            break;
        }
        PostMessageW(h, WM_CANCELMODE, 0, 0);
        SendMessageW(h, surfaceMessage(), 1, 0);
        if (s->surface.load() == h) {
            pumpShell();
            Sleep(15);
        }
    }
}
void stats(View & v, const wchar_t * stage) {
    int n, headers, cols, extent, scroll, loaded, errors, cached, drawn, frames, clicks, wheels, cap, issue, selectedCount = 0, stagger = 0;
    U bytes;
    int paneWidth, shortRoll, unfilled;
    {
        std::lock_guard guard(v.lock);
        paneWidth = v.grid.width;
        shortRoll = v.grid.shortRoll;
        unfilled = v.grid.unfilled;
        n = int(v.files.size());
        headers = v.headers;
        cols = v.grid.cols;
        extent = v.grid.extent;
        scroll = v.grid.scroll;
        loaded = v.loaded;
        errors = v.errors;
        cached = v.cached;
        bytes = v.bytes;
        drawn = v.drawn;
        frames = v.paints;
        clicks = v.clicks;
        wheels = v.wheels;
        cap = v.capped;
        issue = v.scanError;
        selectedCount = int(v.selection.items.size());
        auto & tiles = v.grid.tiles;
        for (int i = 1; i < int(tiles.size()) && i < 512; ++i)
            if (tiles[i].y != tiles[i - 1].y && tiles[i].col != tiles[i - 1].col) ++stagger;
    }
    Wh_Log(L"%ls files=%d headersVisited=%d columns=%d staggerPairsFirst512=%d extent=%d scroll=%d loaded=%d errors=%d cached=%d bytes=%llu lastPaintDrawn=%d paints=%d clicks=%d wheels=%d capped=%d scanError=%d selected=%d paneWidth=%d below25=%d incompleteBands=%d",
        stage, n, headers, cols, stagger, extent, scroll, loaded, errors, cached, bytes, drawn, frames, clicks, wheels, cap, issue, selectedCount, paneWidth, shortRoll, unfilled);
}
std::atomic<HWND> pendingToggle{nullptr}, pendingTab{nullptr};
std::atomic<bool> menuReady{false};
std::atomic<HWND> pendingPoll{nullptr};
std::atomic<HWND> checkedTab{nullptr};
namespace toolbar {
namespace X = winrt::Microsoft::UI::Xaml;
namespace C = winrt::Microsoft::UI::Xaml::Controls;
using Object = winrt::Windows::Foundation::IInspectable;
using Items = winrt::Windows::Foundation::Collections::IVector < C::MenuFlyoutItemBase > ;
// Resolve the two ShowAt overloads using the installed C++/WinRT projection.
// A local, non-rendering COM receiver records the requested interface and
// method. No slot numbers are assumed for the WinUI methods and no WinUI
// object's table is modified. Only the x64 ABI is targeted by this mod.
struct Method {
    winrt::guid iid{};
    unsigned index = 0;
};
template<class... Args> struct LocalReceiver {
    void * * table;
    Method * selected;
    static __declspec(noinline) HRESULT STDMETHODCALLTYPE query(LocalReceiver * p, winrt::guid const & id, void * * out) noexcept {
        p->selected->iid = id;
        *out = p;
        return S_OK;
    }
    static ULONG STDMETHODCALLTYPE retain(LocalReceiver*) noexcept {
        return 1;
    }
    template<size_t N> static __declspec(noinline) HRESULT STDMETHODCALLTYPE record(LocalReceiver * p, Args... args) noexcept {
        if constexpr((std::is_same_v<Args, void * *> && ...)) {
            ((*args = nullptr), ...);
        }
        p->selected->index = unsigned(N) + 6;
        return S_OK;
    }
    template<size_t... N> static void * * methods(std::index_sequence < N... > ) {
        static void * slots[] = {reinterpret_cast<void*>(&query),
            reinterpret_cast<void*>(&retain), reinterpret_cast<void*>(&retain),
            nullptr, nullptr, nullptr, reinterpret_cast<void*>(&record < N > )...};
        return slots;
    }
    template<class T, class Fn> static Method resolve(Fn call) {
        Method selected{winrt::guid_of < T > (), 0};
        LocalReceiver receiver{methods(std::make_index_sequence < 128 > {}), &selected};
        T projection{static_cast<void*>(&receiver), winrt::take_ownership_from_abi};
        call(projection);
        return selected;
    }
};
namespace P = winrt::Microsoft::UI::Xaml::Controls::Primitives;
using ShowOne = HRESULT(STDMETHODCALLTYPE*)(void*, void*);
using ShowTwo = HRESULT(STDMETHODCALLTYPE*)(void*, void*, void*);
ShowOne originalOne = nullptr;
ShowTwo originalTwo = nullptr;
// Compare two independent WinUI instances. A package can expose a XAML
// implementation through a different loaded image than its activation DLL.
bool imageAddress(const void * ptr, bool code) {
    MEMORY_BASIC_INFORMATION memory{};
    if (!ptr || VirtualQuery(ptr, &memory, sizeof(memory)) != sizeof(memory) ||
       memory.State != MEM_COMMIT || memory.Type != MEM_IMAGE ||
       (memory.Protect & (PAGE_GUARD | PAGE_NOACCESS))) return false;
    if (!code) return (memory.Protect & 0xff) != PAGE_EXECUTE;
    DWORD p = memory.Protect & 0xff;
    return p == PAGE_EXECUTE || p == PAGE_EXECUTE_READ ||
           p == PAGE_EXECUTE_READWRITE || p == PAGE_EXECUTE_WRITECOPY;
}
template<class T> void * readMethod(T const & sample, Method m, PCWSTR name) {
    if (m.index < 6 || m.index >= 134) {
        Wh_Log(L"%ls invalid method index %u", name, m.index);
        return nullptr;
    }
    auto unknown = reinterpret_cast<::IUnknown*>(winrt::get_abi(sample));
    GUID id{};
    static_assert(sizeof(id) == sizeof(m.iid));
    std::memcpy(&id, &m.iid, sizeof(id));
    void * raw = nullptr;
    HRESULT hr = unknown->QueryInterface(id, &raw);
    if (FAILED(hr) || !raw) {
        Wh_Log(L"%ls interface hr=%08lx", name, hr);
        return nullptr;
    }
    void * * table = *reinterpret_cast<void * **>(raw);
    void * addr = nullptr;
    if (table && imageAddress(table, false) && imageAddress(table + m.index, false))
        addr = table[m.index];
    reinterpret_cast<::IUnknown*>(raw)->Release();
    if (!imageAddress(addr, true)) {
        Wh_Log(L"%ls slot=%u unavailable image", name, m.index);
        return nullptr;
    }
    return addr;
}
template<class T> void * resolveAddress(T const & a, T const & b, Method m, PCWSTR name) {
    auto first = readMethod(a, m, name);
    if (!first) return nullptr;
    if (first != readMethod(b, m, name)) {
        Wh_Log(L"%ls inconsistent implementation", name);
        return nullptr;
    }
    MEMORY_BASIC_INFORMATION info{};
    VirtualQuery(first, &info, sizeof(info));
    wchar_t file[MAX_PATH] {};
    DWORD n = GetModuleFileNameW(static_cast<HMODULE>(info.AllocationBase), file, MAX_PATH);
    Wh_Log(L"%ls slot=%u image=%ls", name, m.index,
           n && n < MAX_PATH ? PathFindFileNameW(file) : L"(package)");
    return first;
}
template<class F> bool registerMethod(void * addr, F hook, F & original, PCWSTR name) {
    if (!addr || !menuReady.load()) return false;
    BOOL ok = WindhawkUtils::SetFunctionHook(reinterpret_cast<F>(addr), hook, &original);
    if (!ok) Wh_Log(L"%ls registration declined", name);
    return ok != FALSE;
}
using Getter = HRESULT(STDMETHODCALLTYPE*)(void*, void * *);
Getter itemsOriginal = nullptr, buttonOriginal = nullptr;
std::atomic<int> stage{0};
std::atomic<bool> showHooksComplete{false};
// Match only non-display metadata. The standard layout block runs from
// the four icon sizes through list, details, tiles and content. Some
// Explorer builds supply no XAML identifiers or actual key bindings.
enum class EntryKind { Command, Separator, Submenu, Other };
struct MenuEntry {
    EntryKind kind = EntryKind::Other;
    int mode = 0;
    bool radio = false, toggle = false;
    bool identifier = false, accelerator = false;
    std::wstring group;
};
std::wstring controlKey(const std::wstring& raw) {
    std::wstring key;
    if (raw.size() > 128) return key;
    for (wchar_t c : raw) {
        if (c >= L'A' && c <= L'Z') c += L'a' - L'A';
        if (c == L'_' || c == L'-' || c == L'.' || c == L':') continue;
        if ((c < L'a' || c > L'z') && (c < L'0' || c > L'9')) return {};
        key += c;
    }
    return key;
}
int viewCommand(const std::wstring& key) {
    static constexpr const wchar_t* names[] = {L"extralargeicons", L"largeicons",
        L"mediumicons", L"smallicons", L"list", L"details", L"tiles", L"content"};
    for (int i = 0; i < 8; ++i) {
        std::wstring name = names[i];
        if (key == name || key == L"view" + name || key == L"layout" + name ||
            key == name + L"view" || key == L"viewmode" + name ||
            key == name + L"menuitem" || key == L"view" + name + L"menuitem") return i + 1;
    }
    return 0;
}
bool viewOwnerKey(const std::wstring& key) {
    return key == L"view" || key == L"viewbutton" || key == L"viewmenubutton" ||
           key == L"viewflyout" || key == L"viewoptions" || key == L"viewoptionsbutton" ||
           key == L"viewdropdownbutton" || key == L"layoutoptionsbutton" ||
           key == L"viewmenuflyout" || key == L"viewmenu";
}
bool viewAnchor(void* target) noexcept {
    if (!target) return false;
    try {
        Object object{nullptr};
        winrt::copy_from_abi(object, target);
        auto element = object.try_as<X::FrameworkElement>();
        if (!element) return false;
        return viewOwnerKey(controlKey(X::Automation::AutomationProperties::GetAutomationId(element).c_str())) ||
            viewOwnerKey(controlKey(element.Name().c_str()));
    } catch (...) { return false; }
}
MenuEntry describeEntry(const C::MenuFlyoutItemBase& base, const C::MenuFlyoutItem& cmd) {
    MenuEntry entry;
    if (!base) return entry;
    if (!cmd) {
        if (base.try_as<C::MenuFlyoutSeparator>()) entry.kind = EntryKind::Separator;
        else if (base.try_as<C::MenuFlyoutSubItem>()) entry.kind = EntryKind::Submenu;
        return entry;
    }
    entry.kind = EntryKind::Command;
    if (auto radio = base.try_as<C::RadioMenuFlyoutItem>()) {
        entry.radio = true;
        entry.group = radio.GroupName().c_str();
    } else entry.toggle = bool(base.try_as<C::ToggleMenuFlyoutItem>());
    try {
        entry.mode = viewCommand(controlKey(X::Automation::AutomationProperties::GetAutomationId(cmd).c_str()));
        if (!entry.mode) entry.mode = viewCommand(controlKey(cmd.Name().c_str()));
    } catch (...) {}
    entry.identifier = entry.mode > 0;
    try {
        for (auto const& binding : cmd.KeyboardAccelerators()) {
            auto key = static_cast<unsigned>(binding.Key());
            using Mod = winrt::Windows::System::VirtualKeyModifiers;
            if (binding.Modifiers() == (Mod::Control | Mod::Shift) && key >= '1' && key <= '8') {
                entry.accelerator = true;
                int mode = int(key - '0');
                if (entry.mode && entry.mode != mode) { entry.mode = -1; break; }
                entry.mode = mode;
            }
        }
    } catch (...) {}
    return entry;
}
// Return the indexes of the native layout commands, excluding compact
// spacing, preview/details panes, and all nested Show commands.
std::vector<size_t> layoutCommands(const std::vector<MenuEntry>& entries, bool ownerHint) {
    std::vector<size_t> known;
    unsigned mask = 0;
    for (size_t i = 0; i < entries.size(); ++i) {
        int mode = entries[i].mode;
        if (!mode) continue;
        if (mode < 1 || mode > 8 || (mask & (1u << mode))) return {};
        mask |= 1u << mode;
        known.push_back(i);
    }
    if (known.size() == 8) return known;
    if (entries.size() < 8) return {};
    bool radios = true, toggles = true;
    for (size_t i = 0; i < 8; ++i) {
        const auto& row = entries[i];
        if (row.kind != EntryKind::Command || (row.mode && row.mode != int(i + 1))) return {};
        radios &= row.radio && row.group == entries.front().group;
        toggles &= row.toggle;
    }
    if (!known.empty() && known.back() >= 8) return {};
    bool boundary = entries.size() == 8 || entries[8].kind == EntryKind::Separator;
    if (!boundary) return {};
    size_t i = 8;
    auto separators = [&] {
        while (i < entries.size() && entries[i].kind == EntryKind::Separator) ++i;
    };
    separators();
    bool spacing = i < entries.size() && entries[i].kind == EntryKind::Command && !entries[i].radio;
    if (spacing) ++i;
    separators();
    bool show = i < entries.size() && entries[i].kind == EntryKind::Submenu;
    bool signature = show && (radios || toggles || (spacing && entries.size() == i + 1));
    if (!ownerHint && known.size() < 3 && !signature) return {};
    return {0, 1, 2, 3, 4, 5, 6, 7};
}
void nativeViewChosen(HWND owner) {
    auto s = session();
    if (!s || s->host.frame != owner || s->host.tab != activeTab(owner)) s = recentTab(activeTab(owner));
    if (s && s->host.frame == owner && activeTab(owner) == s->host.tab) {
        s->forgetMode = true;
        s->reload = false;
        s->closing = true;
        signalMonitor();
    }
}
struct Watch {
    HWND owner{};
    winrt::weak_ref < C::MenuFlyout > menu;
    C::RadioMenuFlyoutItem item{nullptr};
    bool ownerHint = false;
    struct Handler {
        C::MenuFlyoutItem item{nullptr};
        winrt::event_token token{};
        ~Handler() {
            if (item && token.value) try {
                item.Click(token);
            } catch (...) {}
        }
    };
    std::shared_ptr<Handler> masonry;
    std::vector<std::shared_ptr<Handler>> handlers;
    void listen(C::MenuFlyoutItem const & cmd) {
        for (auto & h:handlers) if (h->item == cmd) return;
        auto h = std::make_shared<Handler>();
        h->item = cmd;
        h->token = cmd.Click([frame = owner](auto const&, auto const&) noexcept {
            if (menuReady.load()) nativeViewChosen(frame);
        });
        handlers.push_back(h);
    }
};
thread_local Watch watches[24];
thread_local bool busy = false;
struct Guard {
    Guard() {
        busy = true;
    }
    ~Guard() {
        busy = false;
    }
};
thread_local HWND watching = nullptr;
thread_local int seen = 0;
void scan(Watch & w, bool remove = false) {
    auto m = w.menu.get();
    if (!m) {
        w = {};
        return;
    }
    auto list = m.Items();
    int index = -1;
    auto count = list.Size();
    if (!remove && count > 96 && !w.item) { w = {}; return; }
    std::vector<MenuEntry> entries;
    std::vector<C::MenuFlyoutItem> commands;
    for (unsigned i = 0; i < count; ++i) {
        auto base = list.GetAt(i);
        if (w.item && base == w.item.as<C::MenuFlyoutItemBase>()) {
            index = int(i);
            continue;
        }
        if (remove || count > 96) continue;
        auto cmd = base ? base.try_as<C::MenuFlyoutItem>() : C::MenuFlyoutItem{nullptr};
        entries.push_back(describeEntry(base, cmd));
        commands.push_back(cmd);
    }
    auto ids = layoutCommands(entries, w.ownerHint);
    if (remove || ids.empty()) {
        if (index >= 0) list.RemoveAt(unsigned(index));
        w = {};
        return;
    }
    unsigned identified = 0, shortcuts = 0, recognized = 0;
    for (size_t i : ids) {
        identified += entries[i].identifier;
        shortcuts += entries[i].accelerator;
        recognized += entries[i].mode > 0;
    }
    const wchar_t* match = recognized == 8 ? L"commands" :
        w.ownerHint ? L"anchor" : recognized >= 3 ? L"partial commands" : L"layout";
    Wh_Log(L"View menu via %s (IDs/names=%u, shortcuts=%u)", match, identified, shortcuts);
    std::vector<C::MenuFlyoutItem> modes;
    for (size_t i : ids) modes.push_back(commands[i]);
    std::erase_if(w.handlers, [&](auto& handler) {
        return std::find(modes.begin(), modes.end(), handler->item) == modes.end();
    });
    for (auto& cmd : modes) try {
        w.listen(cmd);
    } catch (...) {}
    auto syncDot = [&] {
        HWND tab = checkedTab.load();
        HWND visible = activeTab(w.owner);
        bool active = visible && (tab == visible || recentTab(visible) != nullptr);
        if (!pendingToggle.load() && w.item.IsChecked() != active) w.item.IsChecked(active);
    };
    if (w.item) syncDot();
    if (index > 0) {
        list.RemoveAt(unsigned(index));
        list.InsertAt(0, w.item.as<C::MenuFlyoutItemBase>());
        return;
    }
    if (index == 0) return;
    if (!w.item) {
        C::RadioMenuFlyoutItem radio;
        radio.Text(L"Masonry");
        // Keep Explorer's underlying layout choice intact. Handle Click
        // explicitly because a selected radio item stays checked on a second click.
        radio.GroupName(std::wstring(L"MG9_") + std::to_wstring(reinterpret_cast<DWORD_PTR>(&w)));
        auto listener = std::make_shared<Watch::Handler>();
        listener->item = radio.as<C::MenuFlyoutItem>();
        listener->token = listener->item.Click([frame = w.owner](auto const&, auto const&) noexcept {
            if (menuReady.load() && valid(frame) && GetForegroundWindow() == frame) {
                pendingTab.store(activeTab(frame));
                pendingToggle.store(frame);
                signalMonitor();
                Wh_Log(L"VIEW click=1");
            }
        });
        w.masonry = listener;
        w.item = radio;
        syncDot();
        try {
            auto icon = X::Markup::XamlReader::Load(LR"(<PathIcon xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" Data="F0 M0,0 H7 V9 H0 Z M1,1 H6 V8 H1 Z M0,11 H7 V16 H0 Z M1,12 H6 V15 H1 Z M9,0 H16 V5 H9 Z M10,1 H15 V4 H10 Z M9,7 H16 V16 H9 Z M10,8 H15 V15 H10 Z"/>)").as<C::PathIcon>();
            w.item.Icon(icon);
        } catch (...) {
            try {
                C::FontIcon icon;
                icon.Glyph(L"\uE8A9");
                w.item.Icon(icon);
            } catch (...) {}
        }
    }
    list.InsertAt(0, w.item.as<C::MenuFlyoutItemBase>());
    Wh_Log(L"VIEW inserted items=%u", count);
}
void remember(C::MenuFlyout const & m, bool now, bool ownerHint = false) {
    if (!m || !watching || !valid(watching)) return;
    Watch * empty = nullptr;
    for (auto & w:watches) {
        if (w.owner && !w.menu.get()) w = {};
        if (!w.owner) {
            if (!empty) empty = &w;
            continue;
        }
        if (w.menu.get() == m) {
            w.ownerHint |= ownerHint;
            if (now) scan(w);
            return;
        }
    }
    if (!empty) return;
    empty->menu = winrt::make_weak(m);
    empty->owner = watching;
    empty->ownerHint = ownerHint;
    if (++seen <= 4) Wh_Log(L"VIEW observed WinUI flyout %d", seen);
    if (now) scan(*empty);
}
void observe(void * ptr, bool now, void* anchor = nullptr) noexcept {
    if (!ptr || busy || !watching || !menuReady.load() || GetForegroundWindow() != watching) return;
    Guard guard;
    try {
        Object obj{nullptr};
        winrt::copy_from_abi(obj, ptr);
        remember(obj.try_as<C::MenuFlyout>(), now, viewAnchor(anchor));
    } catch (...) {}
}
HRESULT STDMETHODCALLTYPE oneHook(void * self, void * target) {
    observe(self, true, target);
    return originalOne(self, target);
}
HRESULT STDMETHODCALLTYPE twoHook(void * self, void * target, void * options) {
    observe(self, true, target);
    return originalTwo(self, target, options);
}
HRESULT STDMETHODCALLTYPE itemsHook(void * self, void * * out) {
    HRESULT hr = itemsOriginal(self, out);
    if (SUCCEEDED(hr) && out && *out && !showHooksComplete.load()) observe(self, true);
    return hr;
}
HRESULT STDMETHODCALLTYPE buttonHook(void * self, void * * out) {
    HRESULT hr = buttonOriginal(self, out);
    if (SUCCEEDED(hr) && out && *out) observe(*out, true, self);
    return hr;
}
void install() {
    int idle = 0;
    if (!GetModuleHandleW(L"Microsoft.UI.Xaml.dll") || !stage.compare_exchange_strong(idle, 1)) return;
    bool queued = false;
    try {
        C::MenuFlyout sample, second;
        C::AppBarButton firstButton, secondButton;
        auto one = LocalReceiver<void*>::resolve<P::FlyoutBase>([](auto const & f) {
            f.ShowAt(X::FrameworkElement{nullptr});
        });
        auto two = LocalReceiver<void*, void*>::resolve<P::FlyoutBase>([](auto const & f) {
            f.ShowAt(X::DependencyObject{nullptr}, P::FlyoutShowOptions{nullptr});
        });
        auto getter = LocalReceiver<void * *>::resolve<C::MenuFlyout>([](auto const & f) {
            (void)f.Items();
        });
        auto button = LocalReceiver<void * *>::resolve<C::Button>([](auto const & f) {
            (void)f.Flyout();
        });
        auto a = resolveAddress(sample, second, one, L"ShowAt");
        auto b = resolveAddress(sample, second, two, L"Options");
        auto c = resolveAddress(sample, second, getter, L"Items");
        auto d = resolveAddress(firstButton, secondButton, button, L"ButtonFlyout");
        bool x = a != b && a != c && a != d && registerMethod(a, oneHook, originalOne, L"ShowAt");
        bool y = b != a && b != c && b != d && registerMethod(b, twoHook, originalTwo, L"Options");
        bool z = c != a && c != b && c != d && registerMethod(c, itemsHook, itemsOriginal, L"Items");
        bool v = d != a && d != b && d != c && registerMethod(d, buttonHook, buttonOriginal, L"ButtonFlyout");
        queued = x || y || z || v;
        bool ok = queued && menuReady.load() && Wh_ApplyHookOperations();
        showHooksComplete = ok && x && y;
        stage = ok ? 2:3;
        Wh_Log(L"VIEW ShowAt=%d options=%d Items=%d button=%d applied=%d", x, y, z, v, ok);
    } catch (...) {
        stage = queued ? 3:0;
        Wh_Log(L"VIEW WinUI initialization unavailable");
    }
}
UINT message() {
    static UINT id = RegisterWindowMessageW(L"MG9.Gallery.01520.Poll");
    return id;
}
bool msg(UINT m) {
    return m && m == message();
}
void post(HWND h, bool cleanup) {
    if (!message()) return;
    if (cleanup) {
        SendMessageW(h, message(), 1, 0);
    }
    else if (!PostMessageW(h, message(), 0, 0)) pendingPoll = nullptr;
}
void tick(HWND h, bool cleanup) noexcept {
    if (busy) {
        if (cleanup && watching == h) watching = nullptr;
        return;
    }
    Guard guard;
    if (!cleanup) {
        if (!menuReady.load() || !valid(h) || h != GetForegroundWindow() ||
           !IsWindowVisible(h) || IsIconic(h) || pendingPoll.load() != h) return;
        watching = h;
        static thread_local U retry = 0;
        if (stage == 0 && GetTickCount64() >= retry) {
            retry = GetTickCount64() + 4000;
            Wh_Log(L"VIEW entering WinUI installation");
            install();
        }
    } else watching = nullptr;
    if (cleanup) for (auto & w:watches) if (w.owner == h) {
        try {
            scan(w, true);
        } catch (...) {
            if (cleanup) w = {};
        }
    }
}
}
LRESULT CALLBACK frameProc(HWND h, UINT m, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (m == WM_ACTIVATE || m == WM_NCDESTROY) signalNavigation();
    if (m == WM_NCDESTROY) {
        toolbar::tick(h, true);
        HWND expected = h;
        pendingPoll.compare_exchange_strong(expected, nullptr);
    }
    if (m == WM_MOUSEWHEEL) {
        auto s = session();
        if (s && !s->closing && !s->parked && s->host.frame == h) {
            HWND child = s->surface.load();
            POINT point{};
            if (child && IsWindowVisible(child) && GetCursorPos(&point)) {
                HWND hit = WindowFromPoint(point);
                if (hit == child || IsChild(child, hit)) return SendMessageW(child, m, wp, lp);
            }
        }
    }
    if (toolbar::msg(m)) {
        toolbar::tick(h, wp != 0);
        HWND expected = h;
        pendingPoll.compare_exchange_strong(expected, nullptr);
        return 0;
    }
    return DefSubclassProc(h, m, wp, lp);
}
struct FrameWatch {
    HWND h{};
    U sentAt = 0;
    bool warned = false;
    void reset() {
        if (h && IsWindow(h)) {
            toolbar::post(h, true);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(h, frameProc);
        }
        pendingPoll = nullptr;
        warned = false;
        h = nullptr;
    }
    void poll(HWND fg, [[maybe_unused]] bool activated = false) {
        if (!valid(fg) || !menuReady.load() || stopped() ||
           fg != GetForegroundWindow() || !IsWindowVisible(fg) || IsIconic(fg)) return;
        bool attached = h != fg;
        if (attached) {
            reset();
            if (!menuReady.load() || stopped() || fg != GetForegroundWindow() || !valid(fg)) return;
            Wh_Log(L"VIEW attaching frame=%p", fg);
            if (WindhawkUtils::SetWindowSubclassFromAnyThread(fg, frameProc, 0)) h = fg;
            Wh_Log(L"VIEW frame attached=%d", h != nullptr);
        }
        if (!h) return;
        HWND expected = nullptr;
        U now = clockMs();
        if (!attached && !activated && toolbar::stage.load() != 0) return;
        if (pendingPoll.compare_exchange_strong(expected, h)) {
            if (warned) Wh_Log(L"UI poll resumed frame=%p", h);
            sentAt = now;
            warned = false;
            toolbar::post(h, false);
        } else if (!warned && now - sentAt >= 2000) {
            warned = true;
            Wh_Log(L"UI poll delayed frame=%p elapsedMs=%llu", h, now - sentAt);
        }
    }
    ~FrameWatch() {
        menuReady = false;
        reset();
    }
};
void detach(Session s) {
    if (checkedTab.load() == s->host.tab) checkedTab = nullptr;
    s->closing = true;
    if (s->modal) {
        if (auto child = s->surface.load()) PostMessageW(child, WM_CANCELMODE, 0, 0);
        while (s->modal) Sleep(100);
    }
    detachSurface(s);
    withdraw(s);
    stats(*s, L"DETACH");
}
bool same(const std::wstring & a, const std::wstring & b) {
    return !_wcsicmp(a.c_str(), b.c_str());
}
struct TabState {
    unsigned opening = 0, reshuffle = 0;
    HWND frame{};
    std::wstring path;
    int target = Options{}.thumbnail, scroll = 0, anchor = -1, offset = 0;
    unsigned attachFailures = 0;
    std::vector<std::wstring> selection;
};
// Only a fresh attachment consumes a new pattern. A suspended gallery
// may have released all its images, but the per-tab state survives eviction.
void restorePattern(View & v, const TabState * saved) {
    if (saved) {
        v.opening = saved->opening;
        v.reshuffle = saved->reshuffle;
    } else if (v.options.randomizeOnOpen) {
        static std::atomic<unsigned> sequence{0};
        unsigned next = sequence.fetch_add(1, std::memory_order_relaxed) + 1;
        unsigned noise = unsigned(clockMs());
        LARGE_INTEGER ticks{};
        QueryPerformanceCounter(&ticks);
        noise ^= unsigned(ticks.QuadPart) ^ unsigned(GetCurrentProcessId());
        U state = (U(next) << 32) | noise;
        v.opening = unsigned(nextNumber(state)) | 1u;
    }
}
bool keepAfterSurfaceLoss(bool explicitExit, bool dead, bool tabExists) {
    // Surface death is not a request to change view mode. A live tab must
    // be re-resolved by folder path before another surface is installed.
    return !explicitExit && dead && tabExists;
}
bool sameFolderPaneReplacement(const Folder& previous, const Folder& fresh) {
    return previous.frame == fresh.frame && previous.tab == fresh.tab &&
           previous.content != fresh.content && !fresh.path.empty() && same(previous.path, fresh.path);
}
void rememberState(std::map<HWND, TabState>& states, Session const & s) {
    std::lock_guard guard(s->lock);
    if (s->virtualRows()) return;
    auto & t = states[s->host.tab];
    t.opening = s->opening;
    t.reshuffle = s->reshuffle;
    t.attachFailures = 0;
    t.frame = s->host.frame;
    t.path = s->host.path;
    t.target = s->target;
    t.selection = s->listed ? s->selectedNames():s->restoreSelection;
    if (s->deferredSeek && !s->restoring) {
        t.scroll = s->deferredScroll;
        t.anchor = s->deferredIndex;
        t.offset = s->deferredOffset;
    } else if (!s->restoring) {
        t.scroll = s->grid.scroll;
        t.anchor = s->grid.anchor();
        t.offset = t.anchor < 0 ? 0:s->grid.tiles[t.anchor].y - t.scroll;
    } else {
        t.scroll = s->restoreScroll;
        t.anchor = s->restoreIndex;
        t.offset = s->restoreOffset;
    }
}
// Limit inactive windows to three, half the configured thumbnail bytes
// and 384 retained bitmaps. Metadata and layout are bounded separately.
size_t retainedBytes() {
    size_t total = 0;
    for (auto & v:recent) {
        std::lock_guard guard(v->lock);
        total += v->bytes;
    }
    return total;
}
bool overLimit(int mb, size_t count, size_t bytes, int images, size_t files) {
    return count > 3 || bytes > size_t(mb) * 512 * 1024 || images > 384 || files > 60000;
}
void limitRecent(int mb) {
    size_t bytes = 0, files = 0;
    int images = 0;
    for (auto & v:recent) {
        std::lock_guard guard(v->lock);
        bytes += v->bytes;
        files += v->files.size();
        images += v->cached;
    }
    while (!recent.empty() && overLimit(mb, recent.size(), bytes, images, files)) {
        auto old = recent.front();
        {std::lock_guard guard(old->lock);
        bytes -= old->bytes;
        files -= old->files.size();
        images -= old->cached;}
        detach(old);
    }
}
void parkGallery(Session const & s) {
    s->parked = true;
    if (auto h = s->surface.load(); h && IsWindow(h)) SendMessageW(h, WM_CANCELMODE, 0, 0);
    {
        std::lock_guard guard(s->lock);
        s->motion.stop();
        s->cancelGesture();
        s->hoverX = s->hoverY = -1;
        s->keepViewport();
    }
    checkedTab = nullptr;
    makeRecent(s);
    Wh_Log(L"PARK tab=%p", s->host.tab);
}
bool switchGallery(HWND host, HWND currentTab, HWND foreground, HWND tab, bool toggle, bool remembered) {
    if (!tab) return false;
    if (host == foreground) return currentTab != tab;
    // Keep the live surface attached while a normal Explorer window has focus.
    return toggle || remembered;
}
// Only probe a stable foreground pane. A fresh Shell snapshot is required again
// at attachment, since navigation can change while a COM query is in flight.
struct RestoreProbe {
    HWND frame{}, tab{}, pane{};
    U due = 0;
    std::wstring expected;
    bool matches(const Folder & f) const {
        return f.frame == frame && f.tab == tab && f.content == pane && !expected.empty() && same(expected, f.path);
    }
    bool ready(HWND f, HWND t, HWND p, U now) {
        if (!p || !t || !f) {
            *this = {};
            return false;
        }
        if (frame != f || tab != t || pane != p) {
            frame = f;
            tab = t;
            pane = p;
            expected.clear();
            due = now + 180;
            return false;
        }
        if (now < due) return false;
        due = now + 2500;
        return true;
    }
};
// Out-of-context events run on the monitor, the only writer of recent.
// Take a bounded snapshot before calling window APIs that may reenter.
std::array<Session, 5> geometrySessions() {
    std::array<Session, 5> views{};
    std::lock_guard guard(sessionLock);
    views[0] = current;
    size_t i = 1;
    for (const auto& s : recent) {
        if (i == views.size()) break;
        views[i++] = s;
    }
    return views;
}
bool needsGeometry() {
    for (const auto& s : geometrySessions()) {
        if (!s || s->closing) continue;
        HWND h = s->surface.load();
        if (!s->parked || (h && IsWindowVisible(h))) return true;
    }
    return false;
}
struct ExplorerEvents {
    std::array<HWINEVENTHOOK, 6> hooks{};
    bool trackingGeometry = false;
    // Out-of-context callbacks execute on the monitor's message pump.
    // Avoid geometry callbacks in Explorer processes without a live gallery.
    void trackGeometry(bool active) {
        if (trackingGeometry == active) return;
        trackingGeometry = active;
        if (!active) {
            for (int i : {4, 5}) {
                if (hooks[i]) UnhookWinEvent(hooks[i]);
                hooks[i] = nullptr;
            }
            return;
        }
        DWORD pid = GetCurrentProcessId();
        hooks[4] = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE,
            nullptr, changed, pid, 0, WINEVENT_OUTOFCONTEXT);
        hooks[5] = SetWinEventHook(EVENT_OBJECT_REORDER, EVENT_OBJECT_REORDER,
            nullptr, changed, pid, 0, WINEVENT_OUTOFCONTEXT);
        if (!hooks[4] || !hooks[5]) Wh_Log(L"OVERLAY geometry events incomplete, using fallback");
    }
    static void CALLBACK changed(HWINEVENTHOOK, DWORD event, HWND h, LONG object, LONG child, DWORD, DWORD) {
        if (event == EVENT_SYSTEM_FOREGROUND) {
            signalNavigation();
            requestSurfaceRefresh(session());
            return;
        }
        if (!h || child != 0) return;
        if (event == EVENT_OBJECT_LOCATIONCHANGE || event == EVENT_OBJECT_REORDER) {
            if (object != OBJID_WINDOW && object != OBJID_CLIENT) return;
            for (const auto& s : geometrySessions()) {
                if (!s || s->closing || s->surface.load() == h) continue;
                const auto& host = s->host;
                if (surfaceGeometrySource(h, host.content, host.tab, host.frame,
                        [](HWND w) { return GetAncestor(w, GA_PARENT); }))
                    requestSurfaceRefresh(s);
            }
            return; // geometry alone must not trigger folderOf() or a COM rescan
        }
        if (object != OBJID_WINDOW) return;
        if (event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_HIDE) {
            auto s = session();
            if (s && (h == s->host.frame || h == s->host.tab || h == s->host.content))
                requestSurfaceRefresh(s);
        }
        if (cls(h, L"CabinetWClass") || cls(h, L"ShellTabWindowClass") ||
            cls(h, L"SHELLDLL_DefView") || cls(h, L"DirectUIHWND")) signalNavigation();
    }
    ExplorerEvents() {
        hooks[0] = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, changed, 0, 0, WINEVENT_OUTOFCONTEXT);
        DWORD pid = GetCurrentProcessId();
        hooks[1] = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE, nullptr, changed, pid, 0, WINEVENT_OUTOFCONTEXT);
        hooks[2] = SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE, nullptr, changed, pid, 0, WINEVENT_OUTOFCONTEXT);
        hooks[3] = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY, nullptr, changed, pid, 0, WINEVENT_OUTOFCONTEXT);
    }
    ~ExplorerEvents() { for (auto hook : hooks) if (hook) UnhookWinEvent(hook); }
    bool ready() const { return hooks[0] && hooks[1] && hooks[2]; }
};
void run() {
    logSettings();
    if (stopped()) return;
    FrameWatch watch;
    ExplorerEvents events;
    U navigationSeen = 0;
    bool modesRead = false;
    menuReady = true;
    std::map<HWND, TabState> states;
    RestoreProbe probe;
    bool haveModes = false;
    U idleProbeAt = 0;
    FolderModes modes;
    U probeAt = 0;
    std::wstring suppressed;
    HWND suppressedTab = nullptr;
    auto persist = [&](const std::wstring & path, bool enabled) {
        bool ok = modes.save(path, enabled);
        haveModes = !modes.paths.empty();
        Wh_Log(L"FOLDER mode=%d saved=%d count=%llu", int(enabled), int(ok), U(modes.paths.size()));
    };
    U checkAt = 0, pollAt = 0, statsAt = 0;
    U sortCheck = 0;
    HWND sortTab = nullptr;
    int lastLoaded = -1, lastScroll = -1, lastPaints = -1, lastHeaders = -1, lastErrors = -1;
    HWND lastFrame = nullptr, lastTab = nullptr;
    U uncertainSince = 0, settleUntil = 0;
    HWND observedFrame = nullptr;
    Wh_Log(L"READY View > Masonry (decoder and tracking deferred)");
    while (!stopped()) {
        pumpShell();
        auto s = session();
        events.trackGeometry(needsGeometry());
        if (s && !s->surfaceSchedule.armed.load()) requestSurfaceRefresh(s);
        HWND foreground = GetForegroundWindow();
        bool explorer = valid(foreground);
        U now = clockMs();
        bool activated = foreground != observedFrame;
        bool navigated = activated;
        U navigation = navigationRevision.load();
        navigated |= navigationSeen != navigation;
        navigationSeen = navigation;
        if (activated) {
            checkAt = 0;
            probe = {};
            probeAt = 0;
        } else if (navigated) {
            checkAt = std::min(checkAt, now + 150);
            probeAt = std::min(probeAt, now + 150);
        }
        if (activated) {
            observedFrame = foreground;
            pollAt = now;
            settleUntil = explorer ? now + 350:0;
            if (explorer && (s || !states.empty())) Wh_Log(L"FOCUS settling frame=%p", foreground);
        }
        if (sortCheck && now >= sortCheck) {
            if (s && s->host.tab == sortTab && !s->closing) s->rescan = true;
            sortCheck = 0;
        }
        Options next;
        {std::lock_guard guard(settingsLock);
        next = requestedSettings;}
        if (next != opt) {
            if (opt.thumbnail != next.thumbnail) for (auto & entry:states) entry.second.target = next.thumbnail;
            opt = next;
            limitRecent(opt.mb);
            if (s) {
                size_t reserved = retainedBytes();
                {std::lock_guard guard(s->lock);
                s->reserved = reserved;
                s->apply(opt);}
                if (auto h = s->input()) InvalidateRect(h, nullptr, FALSE);
            }
            logSettings();
        }
        // Native popup menus and outgoing OLE drag are modal. Do not remove their window underneath them.
        if (s && s->modal && !s->closing) {
            waitMonitor(250);
            continue;
        }
        if ((activated || now >= pollAt) && now >= settleUntil) {
            watch.poll(foreground, activated);
            pollAt = now + 4000; // Retry initialization only, not a menu rescan.
        }
        HWND request = pendingToggle.exchange(nullptr);
        HWND clickedTab = request ? pendingTab.exchange(nullptr):nullptr;
        bool toggle = request && request == foreground && explorer;
        if (explorer && (!modesRead || activated || toggle)) {
            modesRead = true;
            if (modes.load()) haveModes = !modes.paths.empty();
        }
        // Avoid enumerating native child windows on every idle monitor tick.
        if (explorer && haveModes && !s && !toggle && states.empty() && now >= settleUntil) {
            if (now < idleProbeAt) {
                waitMonitor(500);
                continue;
            }
            idleProbeAt = now + 500;
        }
        HWND tab = explorer && (s || toggle || !states.empty() || (haveModes && now >= settleUntil)) ? activeTab(foreground):nullptr;
        if (toggle && !clickedTab && !tab) {
            for (int i = 0; i < 4 && !tab && !stopped() && GetForegroundWindow() == foreground; ++i) {
                WaitForSingleObject(stopEvent, 30);
                tab = activeTab(foreground);
            }
        }
        if (toggle && !clickedTab && tab && GetForegroundWindow() == foreground) clickedTab = tab;
        if (toggle && (!tab || clickedTab != tab)) {
            Wh_Log(L"HOLD tab changed during menu click");
            toggle = false;
        }
        if (!toggle && now < settleUntil) {
            waitMonitor(DWORD(std::max<U>(1, settleUntil - now)));
            continue;
        }
        for (auto it = states.begin(); it != states.end();) {
            if (!IsWindow(it->first) || !valid(it->second.frame) ||
               (it->first != it->second.frame && (!cls(it->first, L"ShellTabWindowClass") ||
                    GetAncestor(it->first, GA_ROOT) != it->second.frame))) it = states.erase(it);
            else ++it;
        }
        for (size_t i = 0; i < recent.size();) {
            auto idle = recent[i];
            if (!states.contains(idle->host.tab) || idle->dead || idle->closing || !IsWindow(idle->host.content)) {
                if (idle->forgetMode.exchange(false)) persist(idle->host.path, false);
                if (idle->closing && !idle->dead) states.erase(idle->host.tab);
                detach(idle);
            } else ++i;
        }
        if (s && s->closing) {
            bool explicitExit = s->forgetMode.exchange(false);
            if (explicitExit) persist(s->host.path, false);
            else if (!s->dead && !s->reload) {
                suppressed = s->host.path;
                suppressedTab = s->host.tab;
            }
            bool reload = s->reload && !s->dead;
            bool tabExists = valid(s->host.frame) && IsWindow(s->host.tab) &&
                (s->host.tab == s->host.frame || (cls(s->host.tab, L"ShellTabWindowClass") &&
                 GetAncestor(s->host.tab, GA_ROOT) == s->host.frame));
            bool replaced = keepAfterSurfaceLoss(explicitExit, s->dead, tabExists);
            if (reload || replaced) rememberState(states, s);
            else states.erase(s->host.tab);
            detach(s);
            s.reset();
            checkAt = 0;
            if (!reload && !replaced) toggle = false;
        }
        if (s && (!valid(s->host.frame) || s->dead || !IsWindow(s->host.tab))) {
            states.erase(s->host.tab);
            detach(s);
            s.reset();
            checkAt = 0;
        }
        bool autoOpen = false;
        bool possible = haveModes && !toggle && explorer && tab && !states.contains(tab) &&
            (!s || s->host.tab != tab) && IsWindowVisible(foreground) && !IsIconic(foreground);
        if (!possible) {
            probe = {};
            probeAt = 0;
        }
        else if (now >= probeAt) {
            probeAt = now + 200;
            auto panes = panesFor(foreground, tab);
            HWND pane = panes.count == 1 && panes.nested == 1 ? panes.child:nullptr;
            if (probe.ready(foreground, tab, pane, now)) {
                Folder candidate;
                auto reason = folderOf(foreground, candidate);
                if (!reason && candidate.tab == tab && candidate.content == pane &&
                   GetForegroundWindow() == foreground && activeTab(foreground) == tab) {
                    if (suppressedTab != tab || !same(suppressed, candidate.path)) {
                        suppressed.clear();
                        suppressedTab = nullptr;
                        autoOpen = modes.paths.contains(normalize(candidate.path));
                        if (autoOpen) probe.expected = candidate.path;
                    }
                } else if (reason) probe.due = now + 950;
            }
        }
        if (s && explorer && switchGallery(s->host.frame, s->host.tab, foreground, tab, toggle, states.contains(tab) || autoOpen)) {
            rememberState(states, s);
            parkGallery(s);
            s.reset();
            checkAt = 0;
            // Do not evict the destination just before resuming it.
            if (!recentTab(tab)) limitRecent(opt.mb);
        }
        if (!s && recent.size() > 3 && (!explorer || !tab || !recentTab(tab))) limitRecent(opt.mb);
        if (foreground != lastFrame || tab != lastTab) {
            lastFrame = foreground;
            lastTab = tab;
            checkAt = 0;
            uncertainSince = 0;
        }
        if (toggle && states.contains(tab)) {
            persist(states.at(tab).path, false);
            states.erase(tab);
            if (auto idle = recentTab(tab)) detach(idle);
            if (s && s->host.tab == tab) {
                detach(s);
                s.reset();
            }
            Wh_Log(L"VIEW masonry off tab=%p", tab);
            toggle = false;
        }
        int action = 0;
        std::wstring name;
        if (s) {
            std::lock_guard guard(s->lock);
            action = s->action;
            s->action = 0;
            if (action && !s->requestName.empty()) name = s->requestName;
            else action = 0;
        }
        bool restore = explorer && tab && !s && states.contains(tab);
        if (action || toggle || autoOpen || (now >= checkAt && ((s && foreground == s->host.frame && IsWindowVisible(s->host.frame) && !IsIconic(s->host.frame)) || restore))) {
            checkAt = now + 1500;
            HWND frame = s ? s->host.frame:foreground;
            Folder f;
            Ref<IDispatch> doc;
            auto reason = folderOf(frame, f, toggle ?&doc:nullptr);
            if (stopped()) break;
            // Do not tear down or attach from a Shell snapshot that went stale.
            if (!action && (GetForegroundWindow() != frame || activeTab(frame) != tab)) {
                checkAt = 0;
                continue;
            }
            if (s) {
                // During activation the Shell may briefly lack an unambiguous
                // document. Do not discard a live pane on a single failed query.
                if (reason && !action && !toggle && tab == s->host.tab && IsWindow(s->host.content) &&
                   IsWindowVisible(s->host.content) && wcscmp(reason, L"non-filesystem or unavailable location") &&
                   wcscmp(reason, L"local drives only")) {
                    if (!uncertainSince) uncertainSince = now;
                    if (now - uncertainSince < 700) {
                        checkAt = now + 120;
                        continue;
                    }
                }
                uncertainSince = 0;
                if (auto nowTab = activeTab(frame); !action && !toggle && foreground == frame && nowTab && nowTab != s->host.tab && IsWindow(s->host.tab)) {
                    rememberState(states, s);
                    parkGallery(s);
                    s.reset();
                    limitRecent(opt.mb);
                    checkAt = 0;
                    continue;
                }
                if (reason || f.tab != s->host.tab || f.content != s->host.content || !same(f.path, s->host.path)) {
                    // A transition can temporarily hide the old tab before the next one is visible.
                    HWND actual = activeTab(frame);
                    if (!actual || actual != s->host.tab ||
                       (!reason && sameFolderPaneReplacement(s->host, f)) ||
                       (reason && wcscmp(reason, L"non-filesystem or unavailable location") && wcscmp(reason, L"local drives only")))
                        rememberState(states, s);
                    else states.erase(s->host.tab);
                    Wh_Log(L"LEAVE %ls", reason ? reason:L"folder or tab changed");
                    detach(s);
                    s.reset();
                } else if ((f.mode && s->host.mode && f.mode != s->host.mode) ||
                         (f.iconSize >= 0 && s->host.iconSize >= 0 && f.iconSize != s->host.iconSize)) {
                    persist(s->host.path, false);
                    states.erase(s->host.tab);
                    detach(s);
                    s.reset();
                    Wh_Log(L"VIEW native mode changed");
                } else {
                    if (!f.sortKey.empty() && f.sortKey != s->host.sortKey) {
                        {std::lock_guard guard(s->lock);
                        s->host.sortKey = f.sortKey;
                        s->host.nameOrderOnly = f.nameOrderOnly;}s->sortChanged = true;
                        s->rescan = true;
                        sortCheck = now + 800;
                        sortTab = f.tab;
                        Wh_Log(L"SORT changed, refreshing view order");
                    }
                    if (f.dpi != s->host.dpi) {
                        {std::lock_guard guard(s->lock);
                        s->host.dpi = f.dpi;
                        s->rebuild();}
                        if (auto h = s->input()) InvalidateRect(h, nullptr, FALSE);
                    }
                    if (action && foreground == frame && !s->closing) {
                        auto full = mediaPath(f.path, name);
                        if (mediaName(name.c_str(), opt.showVideos) && permitted(GetFileAttributesW(full.c_str()))) {
                            auto result = ShellExecuteW(frame, L"open", full.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                            Wh_Log(L"OPEN accepted=%d", reinterpret_cast<INT_PTR>(result) > 32);
                        }
                    }
                }
            } else if (reason) {
                limitRecent(opt.mb);
                if (toggle) Wh_Log(L"HOLD %ls", reason);
                if (restore && (!wcscmp(reason, L"non-filesystem or unavailable location") || !wcscmp(reason, L"local drives only"))) states.erase(tab);
                // Keep state through temporary native tab transitions; clear once a
                // different valid location is known.
            } else if ((toggle || restore || autoOpen) && GetForegroundWindow() == frame && activeTab(frame) == f.tab) {
                if (autoOpen && (!probe.matches(f) || !modes.paths.contains(normalize(f.path)))) continue;
                auto saved = states.find(f.tab);
                if (saved != states.end() && !same(saved->second.path, f.path)) {
                    states.erase(saved);
                    saved = states.end();
                }
                auto idle = recentTab(f.tab);
                if (idle && (saved == states.end() || idle->host.frame != frame || idle->host.content != f.content ||
                            !same(f.path, idle->host.path) || idle->dead || idle->closing)) {
                    detach(idle);
                    idle.reset();
                }
                if (idle && (!idle->surface.load() || !IsWindow(idle->surface.load()) ||
                   GetParent(idle->surface.load()) != idle->overlayOwner ||
                   chooseSurfaceOwner(f) != idle->overlayOwner
                   )) {
                    detach(idle);
                    idle.reset();
                }
                if (idle) {
                    // The existing child surface stays in place. Reactivate it only
                    // after verifying the actual Shell tab, pane and directory.
                    size_t reserved = retainedBytes();
                    RECT bounds{};
                    GetClientRect(f.content, &bounds);
                    bool redraw = false;
                    {
                        std::lock_guard guard(idle->lock);
                        idle->reserved = reserved - std::min(reserved, idle->bytes);
                        redraw = idle->options != opt || idle->host.dpi != f.dpi ||
                            idle->grid.width != bounds.right || idle->grid.height != bounds.bottom;
                        idle->host.dpi = f.dpi;
                        idle->apply(opt);
                        if (redraw) idle->layout(bounds.right, bounds.bottom);
                        if (!f.sortKey.empty() && f.sortKey != idle->host.sortKey) {
                            idle->host.sortKey = f.sortKey;
                            idle->host.nameOrderOnly = f.nameOrderOnly;
                            idle->sortChanged = true;
                            idle->rescan = true;
                        }
                    }
                    reactivate(idle);
                    limitRecent(opt.mb);
                    checkedTab = f.tab;
                    checkAt = now + 1500;
                    statsAt = now + 1000;
                    if (auto h = idle->input()) {
                        // Restore z-order and visibility immediately on the UI
                        // thread, rather than waiting for its surface timer.
                        requestSurfaceRefresh(idle);
                        InvalidateRect(h, nullptr, FALSE);
                    }
                    Wh_Log(L"RESUME tab=%p redraw=%d", f.tab, int(redraw));
                    continue;
                }
                // A tab may reuse an old native pane after navigation.
                if (auto stale = nativeSession(f.content)) detach(stale);
                limitRecent(opt.mb);
                if (toggle || autoOpen || saved != states.end()) {
                    if (!hasMedia(f.path, opt.showVideos)) {
                        if (autoOpen) probe.due = clockMs() + 15000;
                        states.erase(f.tab);
                        Wh_Log(L"HOLD no supported local media");
                    } else {
                        auto v = std::make_shared<View>();
                        v->reserved = retainedBytes();
                        v->host = f;
                        v->options = opt;
                        v->target = opt.thumbnail;
                        restorePattern(*v, saved == states.end() ? nullptr:&saved->second);
                        if (saved != states.end()) {
                            auto & t = saved->second;
                            v->target = t.target;
                            v->restoreSelection = t.selection;
                            v->restoreIndex = t.anchor;
                            v->restoreOffset = t.offset;
                            v->restoreScroll = t.scroll;
                            v->restoring = t.scroll > 0;
                        }
                        v->toolsEnabled = true;
                        RECT r{};
                        GetClientRect(f.content, &r);
                        v->layout(r.right, r.bottom);
                        if (stopped() || GetForegroundWindow() != frame || activeTab(frame) != f.tab) continue;
                        publish(v);
                        if (attachSurface(v)) {
                            if (toggle) persist(f.path, true);
                            if (autoOpen) Wh_Log(L"FOLDER auto-restored tab=%p", f.tab);
                            suppressed.clear();
                            suppressedTab = nullptr;
                            if (!loader) {
                                Wh_Log(L"START first attached gallery, initializing decoder");
                                loader = CreateThread(nullptr, 0, loadLoop, nullptr, 0, nullptr);
                                if (!loader) {
                                    Wh_Log(L"STOP loader creation failed");
                                    v->closing = true;
                                    break;
                                }
                                std::lock_guard guard(likeWriteLock);
                                acceptLikeWrites = !stopped();
                            }
                            if (!moveWorker) {
                                Wh_Log(L"START initializing Likes tracking");
                                moveWorker = CreateThread(nullptr, 0, trackMoves, nullptr, 0, nullptr);
                                if (!moveWorker) Wh_Log(L"TRACK creation failed");
                            }
                            if (saved == states.end()) rememberState(states, v);
                            else saved->second.attachFailures = 0;
                            checkedTab = f.tab;
                            statsAt = now + 1000;
                            lastLoaded = lastScroll = lastPaints = lastHeaders = lastErrors = -1;
                            if (auto h = v->input()) InvalidateRect(h, nullptr, TRUE);
                            Wh_Log(L"ATTACH tab=%p width=%ld height=%ld dpi=%u restored=%d", f.tab, long(r.right), long(r.bottom), f.dpi, restore);
                            logSettings();
                        } else {
                            v->closing = true;
                            detach(v);
                            // A tab may still be settling when Explorer
                            // recreates its native pane. Retry a remembered
                            // location a bounded number of times.
                            if (saved != states.end() && ++saved->second.attachFailures < 3) {
                                checkAt = clockMs() + 750;
                                Wh_Log(L"HOLD overlay attachment retry tab=%p attempt=%u", f.tab, saved->second.attachFailures);
                            } else {
                                suppressed = f.path;
                                suppressedTab = f.tab;
                                states.erase(f.tab);
                                Wh_Log(L"HOLD overlay attachment failed");
                            }
                        }
                    }
                }
            }
        }
        if (s && now >= statsAt) {
            bool changed = false;
            {std::lock_guard guard(s->lock);
                changed = lastLoaded != s->loaded || lastScroll != s->grid.scroll ||
                    lastPaints != s->paints || lastHeaders != s->headers || lastErrors != s->errors;
                lastLoaded = s->loaded;
                lastScroll = s->grid.scroll;
                lastPaints = s->paints;
                lastHeaders = s->headers;
                lastErrors = s->errors;
            }
            if (changed) stats(*s, L"LIVE");
            statsAt = now + 1000;
        }
        // Attachment or parking may have changed the active gallery this pass.
        events.trackGeometry(needsGeometry());
        // No work and no visible gallery: block until a real event. A bounded
        // bootstrap retry covers late WinUI loading; remembered-folder probing
        // uses a slow fallback because some Explorer versions omit tab events.
        DWORD delay = INFINITE;
        if (s || !states.empty()) delay = 500;
        else if (explorer && haveModes) delay = 5000;
        else if (!events.ready()) delay = 1000;
        if (explorer && (!watch.h || toolbar::stage.load() == 0)) {
            U next = clockMs();
            delay = DWORD(std::min<U>(delay, pollAt > next ? pollAt - next : 0));
        }
        if (settleUntil > now) delay = DWORD(std::min<U>(delay, settleUntil - now));
        waitMonitor(delay);
    }
}
DWORD WINAPI watch(void*) {
    HRESULT hr = CoInitializeEx(nullptr, shellApartment);
    if (SUCCEEDED(hr)) {
        try {
            run();
        } catch (...) {
            Wh_Log(L"STOP monitor exception");
        }
        if (auto v = session()) detach(v);
        while (!recent.empty()) detach(recent.back());
        CoUninitialize();
    } else Wh_Log(L"STOP COM initialization");
    SetEvent(stopEvent);
    return 0;
}
void finish() {
    if (!stopEvent) return;
    {
        std::lock_guard guard(likeWriteLock);
        acceptLikeWrites = false;
        SetEvent(stopEvent);
    }
    // Join the producer before reading handles it may still be publishing.
    if (monitor) {
        WaitForSingleObject(monitor, INFINITE);
        CloseHandle(monitor);
    }
    for (auto h:{loader, moveWorker}) if (h) {
        WaitForSingleObject(h, INFINITE);
        CloseHandle(h);
    }
    for (auto h : {monitorWake, loaderWake, trackerWake}) if (h) CloseHandle(h);
    monitorWake = loaderWake = trackerWake = nullptr;
    CloseHandle(stopEvent);
    stopEvent = loader = monitor = moveWorker = nullptr;
    if (surfaceClassReady.exchange(false)) UnregisterClassW(surfaceClass, GetModuleHandleW(nullptr));
}
} // namespace mg9
BOOL Wh_ModInit() {
    using namespace mg9;
    opt = readSettings();
    requestedSettings = opt;
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&gdipToken, &input, nullptr) != Gdiplus::Ok) gdipToken = 0;
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    monitorWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    loaderWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    trackerWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!stopEvent || !monitorWake || !loaderWake || !trackerWake) {
        for (auto h : {stopEvent, monitorWake, loaderWake, trackerWake}) if (h) CloseHandle(h);
        stopEvent = monitorWake = loaderWake = trackerWake = nullptr;
    }
    if (!stopEvent && gdipToken) {
        Gdiplus::GdiplusShutdown(gdipToken);
        gdipToken = 0;
    }
    return stopEvent != nullptr;
}
void Wh_ModAfterInit() {
    using namespace mg9;
    monitor = CreateThread(nullptr, 0, watch, nullptr, 0, nullptr);
    if (!monitor) {
        Wh_Log(L"worker startup failed");
        finish();
    }

}
void Wh_ModSettingsChanged() {
    auto next = mg9::readSettings();
    std::lock_guard guard(mg9::settingsLock);
    mg9::requestedSettings = next;
    mg9::signalMonitor();
}
void Wh_ModBeforeUninit() {
    mg9::menuReady = false;
    mg9::finish();
}
void Wh_ModUninit() {
    mg9::finish();
    if (auto module = mg9::mediaModule.exchange(nullptr)) FreeLibrary(module);
    if (mg9::gdipToken) {
        Gdiplus::GdiplusShutdown(mg9::gdipToken);
        mg9::gdipToken = 0;
    }
}
