// ==WindhawkMod==
// @id              notepad-pro
// @name            Notepad Pro
// @description     A collection of useful tweaks, tools, and upgrades for Windows 11 Notepad
// @version         1.6.0
// @author          Armaninyow
// @github          https://github.com/armaninyow
// @include         notepad.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -luser32 -ladvapi32 -ldwmapi -luxtheme -lshell32 -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Notepad Pro

![Notepad Pro](https://raw.githubusercontent.com/armaninyow/Remove-Context-Menu-Items/refs/heads/main/Don't%20Touch/NP6.png)

Upgrade the standard Windows Notepad with modern code-editor features while keeping it fast and lightweight.

## Line-Number Gutter

Adds a clean line-number margin to the left side of the editor.

- `Smart wrapping`: Displays numbers only on the first row of wrapped lines.
- `Markers`: Colors the left edge next to every line you changed, added, or removed.

## Syntax Highlighting

Brings color and readability to code and data files based on file type.

- `Rich color coding`: Highlights keywords, types, strings, numbers, and directives while keeping plain text clean.
- `Supported languages`: C/C++, C#, CSS, Go, HTML, Java, JavaScript/TypeScript, JSON, Python, Rust, XML, and more soon.
- `Indent guides`: Draws faint vertical lines inside indentation based on each file's indent size.
- `Saved files only`: Relies on the file extension to detect the language, so unsaved tabs remain plain text.
- `Custom colors`: Lets you set every syntax color in the mod settings (click [here](https://github.com/armaninyow/Notepad-Pro) for presets).

## Preview

Shows a read-only preview beside the editor for common document and data files.

- `Markdown`: Renders headings, emphasis, lists, quotes, code, tables, and clickable links.
- `Data files`: Displays CSV/TSV as tables and JSON, XML, and INI as expandable trees.
- `RTF`: Renders formatted documents instead of raw markup.
- `HTML`: Renders read-only documents via Microsoft Edge WebView2, with remote content and scripts opt-in.
- `Saved files only`: Uses the file extension to pick the right renderer.

## Folder Tree

Adds a collapsible folder sidebar beside the editor.

- `Open Folder`: Picks any folder and loads it as the expandable root of the tree.
- `File actions`: Double-click or press Enter to open a file, or right-click for Open and Reveal in File Explorer.
- `Folder actions`: Expand or collapse folders on demand, or right-click for Refresh Folder and Unload Root Folder.

## Unsaved Changes

Shows your file in a read-only pane beside the editor, highlighting everything changed since the last save.

- `Full-file context`: Displays the entire file rather than isolated diffs, with a status bar counting added and removed lines.
- `Clear diff colors`: Highlights added lines in green and removed lines in red, with exact character changes in a stronger shade.
- `Save aware`: Detects when you save the file, updates its baseline to match the new version, and clears the diff highlights and status bar counters.
- `Single pane view`: Shares space with Preview, so enabling one closes the other.
- `Saved files only`: Compares against the last saved version Notepad Pro has seen, ignoring edits that were already unsaved when a tab was first opened.

## Minimap

Adds a high-level visual overview of your file alongside the scrollbar.

- `Visual preview`: Represents text as clean, color-coded blocks for quick scanning.
- `Smooth navigation`: Click to jump, drag the viewport slider, or scroll with the mouse wheel.
- `Responsive layout`: Scales with the window and hides automatically when too narrow.
- `Dual display`: Displays on both the editor and the Unsaved Changes pane when enabled.

![Notepad Pro](https://raw.githubusercontent.com/armaninyow/Remove-Context-Menu-Items/refs/heads/main/Don't%20Touch/NP2.png)

![Notepad Pro](https://raw.githubusercontent.com/armaninyow/Remove-Context-Menu-Items/refs/heads/main/Don't%20Touch/NP3.png)

![Notepad Pro](https://raw.githubusercontent.com/armaninyow/Remove-Context-Menu-Items/refs/heads/main/Don't%20Touch/NP7.png)

## Status Bar

Adds optional items to Notepad's status bar.

- `Left group`: Find Matches follows your Find results, Selection reports lines and characters, and Last Action shows the latest activities.
- `Right group`: Indent shows the indent step and Language the detected file type.
- `Narrow windows`: Added items drop from the outer end first.

## Shortcuts

Line and selection shortcuts for everyday editing.

- `Basic Editing`: Line deletion, insertion, moving, copying, commenting, selection, indentation, bracket matching, scrolling.
- `Rich Languages Editing`: Block comments and trailing-whitespace trimming.
- `Multi-cursor Editing`: Extra carets above, below, or at a Ctrl+Click, all receiving the same typing, Backspace, Delete and Enter.

## Extras

Miscellaneous quality-of-life toggles.

- `Horizontal Scrolling`: Enables horizontal scrolling in the editor, Preview, and Unsaved Changes panes when Shift is held.
- `Auto-close Pairs`: Types the matching closing character for `(`, `[`, `{`, `"`, and `'`, or surrounds selected text.
- `Maximize on Open`: Maximizes Notepad windows on first open.

## Live Updates & Theme Sync

Keeps side panes, visuals, and editor elements responsive without manual refreshes.

- `Editor sync`: The gutter matches your font, size, zoom, and display scaling in real time while highlighting the active line.
- `Dynamic sizing`: The gutter adjusts its width automatically as your document grows, and the folder sidebar remembers its width.
- `Debounced refreshes`: The Preview and Unsaved Changes update automatically shortly after you stop typing and follow your scroll position (only for Unsaved Changes).
- `Real-time theming`: The gutter, minimap, syntax colors, and side panes adapt immediately to Windows light and dark modes.

Note: Very large files may cause slight delays, slower rendering, or higher memory usage when calculating line numbers, drawing the minimap, or running syntax highlighting.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Editor:
  - AutoClosePairs: false
    $name: Auto-close Pairs
    $description: Types the matching closing character for (, [, {, ", and ', or surrounds selected text.
  $name: Editor Settings
  $description: Editor behavior settings.
- PreviewSettings:
  - HtmlRemoteContent: false
    $name: HTML Preview Remote Content
    $description: Lets the HTML preview run page scripts and load http/https resources. While on, each preview build sends requests to the servers the file references, revealing your IP address, when the file was opened, and your WebView2 cookies.
  $name: Preview Settings
  $description: Preview behavior settings.
- Shortcuts:
  - Enabled: true
    $name: Shortcuts
    $description: Controls all Basic Editing, Rich Languages Editing and Multi-cursor Editing shortcuts.
  - BasicEditing:
    - DeleteLine: "Ctrl+Shift+K"
      $name: Delete Line
      $description: Removes the current line, or every selected line.
    - CutLine: "Ctrl+X"
      $name: Cut line (empty selection)
      $description: Cuts the whole line when nothing is selected; normal cut handles selections.
    - CopyLine: "Ctrl+C"
      $name: Copy line (empty selection)
      $description: Copies the whole line when nothing is selected; normal copy handles selections.
    - InsertLineBelow: "Ctrl+Enter"
      $name: Insert Line Below
      $description: Adds an empty line under the current line and moves the caret to it.
    - InsertLineAbove: "Ctrl+Shift+Enter"
      $name: Insert Line Above
      $description: Adds an empty line above the current line.
    - MoveLineUp: "Alt+Up"
      $name: Move Line Up
      $description: Swaps the current line with the line above it.
    - MoveLineDown: "Alt+Down"
      $name: Move Line Down
      $description: Swaps the current line with the line below it.
    - CopyLineUp: "Shift+Alt+Up"
      $name: Copy Line Up
      $description: Duplicates the current line above itself.
    - CopyLineDown: "Shift+Alt+Down"
      $name: Copy Line Down
      $description: Duplicates the current line below itself.
    - ToggleLineComment: "Ctrl+/"
      $name: Toggle Line Comment
      $description: Adds or removes the line comment marker for the file type.
    - SelectLine: "Ctrl+L"
      $name: Select Line
      $description: Selects the current line together with its line break.
    - IndentLine: "Ctrl+]"
      $name: Indent Line
      $description: Adds four spaces to the start of every selected line.
    - OutdentLine: "Ctrl+["
      $name: Outdent Line
      $description: Removes up to four spaces from the start of every selected line.
    - JumpToBracket: "Ctrl+Shift+\\"
      $name: Jump to Matching Bracket
      $description: Moves the caret to the bracket that matches the one at the caret.
    - ScrollLineUp: "Ctrl+Up"
      $name: Scroll Line Up
      $description: Scrolls the view up by one line without moving the caret.
    - ScrollLineDown: "Ctrl+Down"
      $name: Scroll Line Down
      $description: Scrolls the view down by one line without moving the caret.
    - GoToLineStart: "Home"
      $name: Go to Beginning of Line
      $description: Moves the caret to the start of the current line.
    - GoToLineEnd: "End"
      $name: Go to End of Line
      $description: Moves the caret to the end of the current line.
    $name: Basic Editing
    $description: Shortcuts that act on the current line or on the selection.
  - RichLanguagesEditing:
    - ToggleBlockComment: "Shift+Alt+A"
      $name: Toggle Block Comment
      $description: Wraps the selection in a block comment, or removes the markers.
    - TrimTrailingWhitespace: "Ctrl+K Ctrl+X"
      $name: Trim Trailing Whitespace
      $description: Removes trailing spaces and tabs from the selection or the whole file.
    $name: Rich Languages Editing
    $description: Shortcuts that follow the detected file type.
  - MultiCursorEditing:
    - InsertCursorAbove: "Ctrl+Alt+Up"
      $name: Insert Cursor Above
      $description: Adds a caret on the line above, at the same column.
    - InsertCursorBelow: "Ctrl+Alt+Down"
      $name: Insert Cursor Below
      $description: Adds a caret on the line below, at the same column.
    - InsertCursorAtClick: false
      $name: Insert Cursor at Click
      $description: Ctrl+Click adds a caret at the clicked position, or removes one that is already there.
    $name: Multi-cursor Editing
    $description: Extra carets that all receive the same typing and edits.
  $name: Shortcuts Settings
  $description: >-
    Leave a shortcut empty to turn it off.

    Use Ctrl, Shift, Alt or Win with a key, and separate two-step shortcuts such as Ctrl+K Ctrl+X with a space.
- SyntaxColors:
  - Dark:
    - Default: "#FFFFFF"
      $name: Default
      $description: Hex color for plain text.
    - Keyword: "#FFFFFF"
      $name: Keyword
      $description: Hex color for keywords.
    - Type: "#FFFFFF"
      $name: Type
      $description: Hex color for type names.
    - String: "#FFFFFF"
      $name: String
      $description: Hex color for string contents.
    - Comment: "#FFFFFF"
      $name: Comment
      $description: Hex color for comments.
    - Number: "#FFFFFF"
      $name: Number
      $description: Hex color for numeric literals.
    - Preprocessor: "#FFFFFF"
      $name: Preprocessor
      $description: Hex color for preprocessor directives and imports.
    - Constant: "#FFFFFF"
      $name: Constant
      $description: Hex color for constants and literal values.
    - DeclarationKeyword: "#FFFFFF"
      $name: Declaration Keyword
      $description: Hex color for declaration keywords.
    - ControlKeyword: "#FFFFFF"
      $name: Control Keyword
      $description: Hex color for control-flow keywords.
    - Modifier: "#FFFFFF"
      $name: Modifier
      $description: Hex color for modifiers such as public, static, and const.
    - PrimitiveType: "#FFFFFF"
      $name: Primitive Type
      $description: Hex color for primitive type names.
    - ClassName: "#FFFFFF"
      $name: Class Name
      $description: Hex color for class, interface, enum, and namespace names.
    - InheritedClass: "#FFFFFF"
      $name: Inherited Class
      $description: Hex color for inherited class names.
    - MethodDeclaration: "#FFFFFF"
      $name: Method Declaration
      $description: Hex color for declared function and method names.
    - MethodCall: "#FFFFFF"
      $name: Method Call
      $description: Hex color for called function and method names.
    - AnnotationAt: "#FFFFFF"
      $name: Annotation At Sign
      $description: Hex color for the at sign of annotations and decorators.
    - AnnotationName: "#FFFFFF"
      $name: Annotation Name
      $description: Hex color for annotation and decorator names.
    - ThisSuper: "#FFFFFF"
      $name: This and Super
      $description: Hex color for this, super, self, and cls.
    - Escape: "#FFFFFF"
      $name: Escape
      $description: Hex color for string escape sequences.
    - TextBlock: "#FFFFFF"
      $name: Text Block
      $description: Hex color for text blocks and docstring contents.
    - CharLiteral: "#FFFFFF"
      $name: Character Literal
      $description: Hex color for character literals.
    - StringQuote: "#FFFFFF"
      $name: String Quote
      $description: Hex color for string delimiters.
    - Parameter: "#FFFFFF"
      $name: Parameter
      $description: Hex color for parameter names.
    - DocTag: "#FFFFFF"
      $name: Doc Tag
      $description: Hex color for doc-comment tags.
    - DocParam: "#FFFFFF"
      $name: Doc Param
      $description: Hex color for doc-comment parameter names.
    - DocRef: "#FFFFFF"
      $name: Doc Reference
      $description: Hex color for doc-comment references.
    - Operator: "#FFFFFF"
      $name: Operator
      $description: Hex color for operators.
    - Separator: "#FFFFFF"
      $name: Separator
      $description: Hex color for separators and terminators such as commas and semicolons.
    - Key: "#FFFFFF"
      $name: Key
      $description: Hex color for object and JSON keys.
    - Tag: "#FFFFFF"
      $name: Tag
      $description: Hex color for HTML and XML tag names and CSS element selectors.
    - Attribute: "#FFFFFF"
      $name: Attribute
      $description: Hex color for HTML and XML attribute names and CSS class and id selectors.
    - Invalid: "#FFFFFF"
      $name: Invalid
      $description: Hex color for unknown and unterminated tokens.
    - Accessor: "#FFFFFF"
      $name: Accessor
      $description: Hex color for member access punctuation such as a dot, an arrow, or a double colon.
    - LibraryConstant: "#FFFFFF"
      $name: Library Constant
      $description: Hex color for library and predefined constants.
    - Property: "#FFFFFF"
      $name: Property
      $description: Hex color for CSS property names.
    - Entity: "#FFFFFF"
      $name: Entity
      $description: Hex color for HTML and XML entity references and CSS color values.
    - Punctuation: "#FFFFFF"
      $name: Punctuation
      $description: Hex color for tag brackets and other punctuation delimiters.
    - Section: "#FFFFFF"
      $name: Section
      $description: Hex color for bracket delimiters.
    $name: Dark Mode
    $description: Syntax highlighting colors used while Notepad is in dark mode.
  - Light:
    - Default: "#000000"
      $name: Default
      $description: Hex color for plain text.
    - Keyword: "#000000"
      $name: Keyword
      $description: Hex color for keywords.
    - Type: "#000000"
      $name: Type
      $description: Hex color for type names.
    - String: "#000000"
      $name: String
      $description: Hex color for string contents.
    - Comment: "#000000"
      $name: Comment
      $description: Hex color for comments.
    - Number: "#000000"
      $name: Number
      $description: Hex color for numeric literals.
    - Preprocessor: "#000000"
      $name: Preprocessor
      $description: Hex color for preprocessor directives and imports.
    - Constant: "#000000"
      $name: Constant
      $description: Hex color for constants and literal values.
    - DeclarationKeyword: "#000000"
      $name: Declaration Keyword
      $description: Hex color for declaration keywords.
    - ControlKeyword: "#000000"
      $name: Control Keyword
      $description: Hex color for control-flow keywords.
    - Modifier: "#000000"
      $name: Modifier
      $description: Hex color for modifiers such as public, static, and const.
    - PrimitiveType: "#000000"
      $name: Primitive Type
      $description: Hex color for primitive type names.
    - ClassName: "#000000"
      $name: Class Name
      $description: Hex color for class, interface, enum, and namespace names.
    - InheritedClass: "#000000"
      $name: Inherited Class
      $description: Hex color for inherited class names.
    - MethodDeclaration: "#000000"
      $name: Method Declaration
      $description: Hex color for declared function and method names.
    - MethodCall: "#000000"
      $name: Method Call
      $description: Hex color for called function and method names.
    - AnnotationAt: "#000000"
      $name: Annotation At Sign
      $description: Hex color for the at sign of annotations and decorators.
    - AnnotationName: "#000000"
      $name: Annotation Name
      $description: Hex color for annotation and decorator names.
    - ThisSuper: "#000000"
      $name: This and Super
      $description: Hex color for this, super, self, and cls.
    - Escape: "#000000"
      $name: Escape
      $description: Hex color for string escape sequences.
    - TextBlock: "#000000"
      $name: Text Block
      $description: Hex color for text blocks and docstring contents.
    - CharLiteral: "#000000"
      $name: Character Literal
      $description: Hex color for character literals.
    - StringQuote: "#000000"
      $name: String Quote
      $description: Hex color for string delimiters.
    - Parameter: "#000000"
      $name: Parameter
      $description: Hex color for parameter names.
    - DocTag: "#000000"
      $name: Doc Tag
      $description: Hex color for doc-comment tags.
    - DocParam: "#000000"
      $name: Doc Param
      $description: Hex color for doc-comment parameter names.
    - DocRef: "#000000"
      $name: Doc Reference
      $description: Hex color for doc-comment references.
    - Operator: "#000000"
      $name: Operator
      $description: Hex color for operators.
    - Separator: "#000000"
      $name: Separator
      $description: Hex color for separators and terminators such as commas and semicolons.
    - Key: "#000000"
      $name: Key
      $description: Hex color for object and JSON keys.
    - Tag: "#000000"
      $name: Tag
      $description: Hex color for HTML and XML tag names and CSS element selectors.
    - Attribute: "#000000"
      $name: Attribute
      $description: Hex color for HTML and XML attribute names and CSS class and id selectors.
    - Invalid: "#000000"
      $name: Invalid
      $description: Hex color for unknown and unterminated tokens.
    - Accessor: "#000000"
      $name: Accessor
      $description: Hex color for member access punctuation such as a dot, an arrow, or a double colon.
    - LibraryConstant: "#000000"
      $name: Library Constant
      $description: Hex color for library and predefined constants.
    - Property: "#000000"
      $name: Property
      $description: Hex color for CSS property names.
    - Entity: "#000000"
      $name: Entity
      $description: Hex color for HTML and XML entity references and CSS color values.
    - Punctuation: "#000000"
      $name: Punctuation
      $description: Hex color for tag brackets and other punctuation delimiters.
    - Section: "#000000"
      $name: Section
      $description: Hex color for bracket delimiters.
    $name: Light Mode
    $description: Syntax highlighting colors used while Notepad is in light mode.
  $name: Syntax Highlight Colors
  $description: >-
    Hex colors for each syntax highlighting class. Use #RRGGBB.

    A value that is empty or invalid falls back to the default for that class.

    Go to https://github.com/armaninyow/Notepad-Pro for presets.
*/
// ==/WindhawkModSettings==

#define _RICHEDIT_VER 0x0800
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <richedit.h>
#include <dwmapi.h>
#include <shellapi.h>  // [keep] ShellExecuteW linked directly
#include <shobjidl.h>
#include <sddl.h>  // [keep] ConvertSidToStringSidW for the per-user WebView2 profile
#include <uxtheme.h>  // [keep] SetWindowTheme linked directly

#include <d2d1.h>
#include <d2d1_1.h>
#include <d3d11.h>
#include <dwrite.h>
#include <dxgi.h>

#include <algorithm>
#include <atomic>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdarg>
#include <cstdio>
#include <cwchar>
#include <functional>
#include <cwctype>  // [keep] include <cwctype> directly
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <windhawk_utils.h>  // [keep] typed hook / string-setting helpers

static LONG TextLenFast(HWND h) {
    GETTEXTLENGTHEX gtl = {GTL_NUMCHARS, 1200};
    return (LONG)SendMessageW(h, EM_GETTEXTLENGTHEX, (WPARAM)&gtl, 0);
}

#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Microsoft.UI.h>
#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Documents.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <objidl.h>
#include <oaidl.h>
#include <eventtoken.h>

struct ICoreWebView2CapturePreviewCompletedHandler;
struct ICoreWebView2ContainsFullScreenElementChangedEventHandler;
struct ICoreWebView2WebMessageReceivedEventHandler;
struct ICoreWebView2DocumentTitleChangedEventHandler;
struct ICoreWebView2PermissionRequestedEventHandler;
struct ICoreWebView2Frame;
struct ICoreWebView2MoveFocusRequestedEventHandler;
struct ICoreWebView2NavigationStartingEventHandler;
struct ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler;
struct ICoreWebView2ContentLoadingEventHandler;
struct ICoreWebView2PermissionRequestedEventArgs;
struct ICoreWebView2Deferral;
struct ICoreWebView2ZoomFactorChangedEventHandler;
struct ICoreWebView2NavigationStartingEventArgs;
struct ICoreWebView2NavigationCompletedEventHandler;
struct ICoreWebView2ScriptDialogOpeningEventHandler;
struct ICoreWebView2Controller;
struct ICoreWebView2AcceleratorKeyPressedEventHandler;
struct ICoreWebView2Environment;
struct ICoreWebView2FocusChangedEventHandler;
struct ICoreWebView2DevToolsProtocolEventReceiver;
struct ICoreWebView2CreateCoreWebView2ControllerCompletedHandler;
struct ICoreWebView2CallDevToolsProtocolMethodCompletedHandler;
struct ICoreWebView2ProcessFailedEventHandler;
struct ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler;
struct ICoreWebView2NewWindowRequestedEventHandler;
struct ICoreWebView2NewWindowRequestedEventArgs;
struct ICoreWebView2WindowFeatures;
struct ICoreWebView2NewBrowserVersionAvailableEventHandler;
struct ICoreWebView2WebResourceRequestedEventHandler;
struct ICoreWebView2WindowCloseRequestedEventHandler;
struct ICoreWebView2_4;
struct ICoreWebView2;
struct ICoreWebView2WebResourceResponse;
struct ICoreWebView2Settings2;
struct ICoreWebView2Settings3;
struct ICoreWebView2Controller2;
struct ICoreWebView2HttpRequestHeaders;
struct ICoreWebView2Settings;
struct ICoreWebView2EnvironmentOptions;
struct ICoreWebView2FrameNavigationStartingEventHandler;
struct ICoreWebView2HistoryChangedEventHandler;
struct ICoreWebView2ExecuteScriptCompletedHandler;
struct ICoreWebView2WebResourceRequest;
struct ICoreWebView2SourceChangedEventHandler;
struct ICoreWebView2WebResourceRequestedEventArgs;

struct ICoreWebView2EnvironmentOptions : IUnknown {};
struct ICoreWebView2WebResourceResponse : IUnknown {};
struct ICoreWebView2Frame : IUnknown {};

typedef
enum COREWEBVIEW2_CAPTURE_PREVIEW_IMAGE_FORMAT
    {
        COREWEBVIEW2_CAPTURE_PREVIEW_IMAGE_FORMAT_PNG = 0,
        COREWEBVIEW2_CAPTURE_PREVIEW_IMAGE_FORMAT_JPEG  = ( COREWEBVIEW2_CAPTURE_PREVIEW_IMAGE_FORMAT_PNG + 1 ) 
    }   COREWEBVIEW2_CAPTURE_PREVIEW_IMAGE_FORMAT;

typedef
enum COREWEBVIEW2_MOVE_FOCUS_REASON
    {
        COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC = 0,
        COREWEBVIEW2_MOVE_FOCUS_REASON_NEXT = ( COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC + 1 ) ,
        COREWEBVIEW2_MOVE_FOCUS_REASON_PREVIOUS = ( COREWEBVIEW2_MOVE_FOCUS_REASON_NEXT + 1 ) 
    }   COREWEBVIEW2_MOVE_FOCUS_REASON;

typedef
enum COREWEBVIEW2_PERMISSION_KIND
    {
        COREWEBVIEW2_PERMISSION_KIND_UNKNOWN_PERMISSION = 0,
        COREWEBVIEW2_PERMISSION_KIND_MICROPHONE = ( COREWEBVIEW2_PERMISSION_KIND_UNKNOWN_PERMISSION + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_CAMERA = ( COREWEBVIEW2_PERMISSION_KIND_MICROPHONE + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_GEOLOCATION  = ( COREWEBVIEW2_PERMISSION_KIND_CAMERA + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_NOTIFICATIONS  = ( COREWEBVIEW2_PERMISSION_KIND_GEOLOCATION + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_OTHER_SENSORS  = ( COREWEBVIEW2_PERMISSION_KIND_NOTIFICATIONS + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_CLIPBOARD_READ = ( COREWEBVIEW2_PERMISSION_KIND_OTHER_SENSORS + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_MULTIPLE_AUTOMATIC_DOWNLOADS = ( COREWEBVIEW2_PERMISSION_KIND_CLIPBOARD_READ + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_FILE_READ_WRITE  = ( COREWEBVIEW2_PERMISSION_KIND_MULTIPLE_AUTOMATIC_DOWNLOADS + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_AUTOPLAY = ( COREWEBVIEW2_PERMISSION_KIND_FILE_READ_WRITE + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_LOCAL_FONTS  = ( COREWEBVIEW2_PERMISSION_KIND_AUTOPLAY + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_MIDI_SYSTEM_EXCLUSIVE_MESSAGES = ( COREWEBVIEW2_PERMISSION_KIND_LOCAL_FONTS + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_WINDOW_MANAGEMENT  = ( COREWEBVIEW2_PERMISSION_KIND_MIDI_SYSTEM_EXCLUSIVE_MESSAGES + 1 ) ,
        COREWEBVIEW2_PERMISSION_KIND_PERSISTENT_STORAGE = ( COREWEBVIEW2_PERMISSION_KIND_WINDOW_MANAGEMENT + 1 ) 
    }   COREWEBVIEW2_PERMISSION_KIND;

typedef
enum COREWEBVIEW2_PERMISSION_STATE
    {
        COREWEBVIEW2_PERMISSION_STATE_DEFAULT = 0,
        COREWEBVIEW2_PERMISSION_STATE_ALLOW = ( COREWEBVIEW2_PERMISSION_STATE_DEFAULT + 1 ) ,
        COREWEBVIEW2_PERMISSION_STATE_DENY  = ( COREWEBVIEW2_PERMISSION_STATE_ALLOW + 1 ) 
    }   COREWEBVIEW2_PERMISSION_STATE;

typedef
enum COREWEBVIEW2_WEB_RESOURCE_CONTEXT
    {
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_ALL = 0,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_DOCUMENT  = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_ALL + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_STYLESHEET  = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_DOCUMENT + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_IMAGE = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_STYLESHEET + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_MEDIA = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_IMAGE + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_FONT  = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_MEDIA + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_SCRIPT  = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_FONT + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_XML_HTTP_REQUEST  = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_SCRIPT + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_FETCH = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_XML_HTTP_REQUEST + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_TEXT_TRACK  = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_FETCH + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_EVENT_SOURCE  = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_TEXT_TRACK + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_WEBSOCKET = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_EVENT_SOURCE + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_MANIFEST  = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_WEBSOCKET + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_SIGNED_EXCHANGE = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_MANIFEST + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_PING  = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_SIGNED_EXCHANGE + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_CSP_VIOLATION_REPORT  = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_PING + 1 ) ,
        COREWEBVIEW2_WEB_RESOURCE_CONTEXT_OTHER = ( COREWEBVIEW2_WEB_RESOURCE_CONTEXT_CSP_VIOLATION_REPORT + 1 ) 
    }   COREWEBVIEW2_WEB_RESOURCE_CONTEXT;

typedef struct COREWEBVIEW2_COLOR
    {
    BYTE A;
    BYTE R;
    BYTE G;
    BYTE B;
    }   COREWEBVIEW2_COLOR;

    MIDL_INTERFACE("76eceacb-0462-4d94-ac83-423a6793775e")
    ICoreWebView2 : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_Settings( 
            ICoreWebView2Settings **settings) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_Source( 
            LPWSTR *uri) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Navigate( 
            LPCWSTR uri) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE NavigateToString( 
            LPCWSTR htmlContent) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_NavigationStarting( 
            ICoreWebView2NavigationStartingEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_NavigationStarting( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_ContentLoading( 
            ICoreWebView2ContentLoadingEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_ContentLoading( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_SourceChanged( 
            ICoreWebView2SourceChangedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_SourceChanged( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_HistoryChanged( 
            ICoreWebView2HistoryChangedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_HistoryChanged( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_NavigationCompleted( 
            ICoreWebView2NavigationCompletedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_NavigationCompleted( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_FrameNavigationStarting( 
            ICoreWebView2NavigationStartingEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_FrameNavigationStarting( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_FrameNavigationCompleted( 
            ICoreWebView2NavigationCompletedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_FrameNavigationCompleted( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_ScriptDialogOpening( 
            ICoreWebView2ScriptDialogOpeningEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_ScriptDialogOpening( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_PermissionRequested( 
            ICoreWebView2PermissionRequestedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_PermissionRequested( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_ProcessFailed( 
            ICoreWebView2ProcessFailedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_ProcessFailed( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE AddScriptToExecuteOnDocumentCreated( 
            LPCWSTR javaScript,
            ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler *handler) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE RemoveScriptToExecuteOnDocumentCreated( 
            LPCWSTR id) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE ExecuteScript( 
            LPCWSTR javaScript,
            ICoreWebView2ExecuteScriptCompletedHandler *handler) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE CapturePreview( 
            COREWEBVIEW2_CAPTURE_PREVIEW_IMAGE_FORMAT imageFormat,
            IStream *imageStream,
            ICoreWebView2CapturePreviewCompletedHandler *handler) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Reload( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE PostWebMessageAsJson( 
            LPCWSTR webMessageAsJson) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE PostWebMessageAsString( 
            LPCWSTR webMessageAsString) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_WebMessageReceived( 
            ICoreWebView2WebMessageReceivedEventHandler *handler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_WebMessageReceived( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE CallDevToolsProtocolMethod( 
            LPCWSTR methodName,
            LPCWSTR parametersAsJson,
            ICoreWebView2CallDevToolsProtocolMethodCompletedHandler *handler) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_BrowserProcessId( 
            UINT32 *value) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_CanGoBack( 
            BOOL *canGoBack) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_CanGoForward( 
            BOOL *canGoForward) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GoBack( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GoForward( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetDevToolsProtocolEventReceiver( 
            LPCWSTR eventName,
            ICoreWebView2DevToolsProtocolEventReceiver **receiver) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Stop( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_NewWindowRequested( 
            ICoreWebView2NewWindowRequestedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_NewWindowRequested( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_DocumentTitleChanged( 
            ICoreWebView2DocumentTitleChangedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_DocumentTitleChanged( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_DocumentTitle( 
            LPWSTR *title) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE AddHostObjectToScript( 
            LPCWSTR name,
            VARIANT *object) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE RemoveHostObjectFromScript( 
            LPCWSTR name) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE OpenDevToolsWindow( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_ContainsFullScreenElementChanged( 
            ICoreWebView2ContainsFullScreenElementChangedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_ContainsFullScreenElementChanged( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_ContainsFullScreenElement( 
            BOOL *containsFullScreenElement) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_WebResourceRequested( 
            ICoreWebView2WebResourceRequestedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_WebResourceRequested( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE AddWebResourceRequestedFilter( 
            const LPCWSTR uri,
            const COREWEBVIEW2_WEB_RESOURCE_CONTEXT resourceContext) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE RemoveWebResourceRequestedFilter( 
            const LPCWSTR uri,
            const COREWEBVIEW2_WEB_RESOURCE_CONTEXT resourceContext) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_WindowCloseRequested( 
            ICoreWebView2WindowCloseRequestedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_WindowCloseRequested( 
            EventRegistrationToken token) = 0;
        
    };

    MIDL_INTERFACE("9adbe429-f36d-432b-9ddc-f8881fbd76e3")
    ICoreWebView2NavigationStartingEventHandler : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Invoke( 
            ICoreWebView2 *sender,
            ICoreWebView2NavigationStartingEventArgs *args) = 0;
        
    };

    MIDL_INTERFACE("d4c185fe-c81c-4989-97af-2d3fa7ab5651")
    ICoreWebView2NewWindowRequestedEventHandler : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Invoke( 
            ICoreWebView2 *sender,
            ICoreWebView2NewWindowRequestedEventArgs *args) = 0;
        
    };

    MIDL_INTERFACE("15e1c6a3-c72a-4df3-91d7-d097fbec6bfd")
    ICoreWebView2PermissionRequestedEventHandler : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Invoke( 
            ICoreWebView2 *sender,
            ICoreWebView2PermissionRequestedEventArgs *args) = 0;
        
    };

    MIDL_INTERFACE("ab00b74c-15f1-4646-80e8-e76341d25d71")
    ICoreWebView2WebResourceRequestedEventHandler : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Invoke( 
            ICoreWebView2 *sender,
            ICoreWebView2WebResourceRequestedEventArgs *args) = 0;
        
    };

    MIDL_INTERFACE("4d00c0d1-9434-4eb6-8078-8697a560334f")
    ICoreWebView2Controller : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_IsVisible( 
            BOOL *isVisible) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_IsVisible( 
            BOOL isVisible) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_Bounds( 
            RECT *bounds) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_Bounds( 
            RECT bounds) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_ZoomFactor( 
            double *zoomFactor) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_ZoomFactor( 
            double zoomFactor) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_ZoomFactorChanged( 
            ICoreWebView2ZoomFactorChangedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_ZoomFactorChanged( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SetBoundsAndZoomFactor( 
            RECT bounds,
            double zoomFactor) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE MoveFocus( 
            COREWEBVIEW2_MOVE_FOCUS_REASON reason) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_MoveFocusRequested( 
            ICoreWebView2MoveFocusRequestedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_MoveFocusRequested( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_GotFocus( 
            ICoreWebView2FocusChangedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_GotFocus( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_LostFocus( 
            ICoreWebView2FocusChangedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_LostFocus( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_AcceleratorKeyPressed( 
            ICoreWebView2AcceleratorKeyPressedEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_AcceleratorKeyPressed( 
            EventRegistrationToken token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_ParentWindow( 
            HWND *parentWindow) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_ParentWindow( 
            HWND parentWindow) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE NotifyParentWindowPositionChanged( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Close( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_CoreWebView2( 
            ICoreWebView2 **coreWebView2) = 0;
        
    };

    MIDL_INTERFACE("c979903e-d4ca-4228-92eb-47ee3fa96eab")
    ICoreWebView2Controller2 : public ICoreWebView2Controller
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_DefaultBackgroundColor( 
            COREWEBVIEW2_COLOR *value) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_DefaultBackgroundColor( 
            COREWEBVIEW2_COLOR value) = 0;
        
    };

    MIDL_INTERFACE("4e8a3389-c9d8-4bd2-b6b5-124fee6cc14d")
    ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Invoke( 
            HRESULT errorCode,
            ICoreWebView2Environment *result) = 0;
        
    };

    MIDL_INTERFACE("b96d755e-0319-4e92-a296-23436f46a1fc")
    ICoreWebView2Environment : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE CreateCoreWebView2Controller( 
            HWND parentWindow,
            ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *handler) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE CreateWebResourceResponse( 
            IStream *content,
            int statusCode,
            LPCWSTR reasonPhrase,
            LPCWSTR headers,
            ICoreWebView2WebResourceResponse **response) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_BrowserVersionString( 
            LPWSTR *versionInfo) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE add_NewBrowserVersionAvailable( 
            ICoreWebView2NewBrowserVersionAvailableEventHandler *eventHandler,
            EventRegistrationToken *token) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE remove_NewBrowserVersionAvailable( 
            EventRegistrationToken token) = 0;
        
    };

    MIDL_INTERFACE("6c4819f3-c9b7-4260-8127-c9f5bde7f68c")
    ICoreWebView2CreateCoreWebView2ControllerCompletedHandler : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Invoke( 
            HRESULT errorCode,
            ICoreWebView2Controller *result) = 0;
        
    };

    MIDL_INTERFACE("e79908bf-2d5d-4968-83db-263fea2c1da3")
    ICoreWebView2FrameNavigationStartingEventHandler : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Invoke( 
            ICoreWebView2Frame *sender,
            ICoreWebView2NavigationStartingEventArgs *args) = 0;
        
    };

    MIDL_INTERFACE("5b495469-e119-438a-9b18-7604f25f2e49")
    ICoreWebView2NavigationStartingEventArgs : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_Uri( 
            LPWSTR *uri) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_IsUserInitiated( 
            BOOL *isUserInitiated) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_IsRedirected( 
            BOOL *isRedirected) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_RequestHeaders( 
            ICoreWebView2HttpRequestHeaders **requestHeaders) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_Cancel( 
            BOOL *cancel) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_Cancel( 
            BOOL cancel) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_NavigationId( 
            UINT64 *navigationId) = 0;
        
    };

    MIDL_INTERFACE("34acb11c-fc37-4418-9132-f9c21d1eafb9")
    ICoreWebView2NewWindowRequestedEventArgs : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_Uri( 
            LPWSTR *uri) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_NewWindow( 
            ICoreWebView2 *newWindow) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_NewWindow( 
            ICoreWebView2 **newWindow) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_Handled( 
            BOOL handled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_Handled( 
            BOOL *handled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_IsUserInitiated( 
            BOOL *isUserInitiated) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetDeferral( 
            ICoreWebView2Deferral **deferral) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_WindowFeatures( 
            ICoreWebView2WindowFeatures **value) = 0;
        
    };

    MIDL_INTERFACE("973ae2ef-ff18-4894-8fb2-3c758f046810")
    ICoreWebView2PermissionRequestedEventArgs : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_Uri( 
            LPWSTR *uri) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_PermissionKind( 
            COREWEBVIEW2_PERMISSION_KIND *permissionKind) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_IsUserInitiated( 
            BOOL *isUserInitiated) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_State( 
            COREWEBVIEW2_PERMISSION_STATE *state) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_State( 
            COREWEBVIEW2_PERMISSION_STATE state) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetDeferral( 
            ICoreWebView2Deferral **deferral) = 0;
        
    };

    MIDL_INTERFACE("e562e4f0-d7fa-43ac-8d71-c05150499f00")
    ICoreWebView2Settings : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_IsScriptEnabled( 
            BOOL *isScriptEnabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_IsScriptEnabled( 
            BOOL isScriptEnabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_IsWebMessageEnabled( 
            BOOL *isWebMessageEnabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_IsWebMessageEnabled( 
            BOOL isWebMessageEnabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_AreDefaultScriptDialogsEnabled( 
            BOOL *areDefaultScriptDialogsEnabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_AreDefaultScriptDialogsEnabled( 
            BOOL areDefaultScriptDialogsEnabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_IsStatusBarEnabled( 
            BOOL *isStatusBarEnabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_IsStatusBarEnabled( 
            BOOL isStatusBarEnabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_AreDevToolsEnabled( 
            BOOL *areDevToolsEnabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_AreDevToolsEnabled( 
            BOOL areDevToolsEnabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_AreDefaultContextMenusEnabled( 
            BOOL *enabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_AreDefaultContextMenusEnabled( 
            BOOL enabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_AreHostObjectsAllowed( 
            BOOL *allowed) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_AreHostObjectsAllowed( 
            BOOL allowed) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_IsZoomControlEnabled( 
            BOOL *enabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_IsZoomControlEnabled( 
            BOOL enabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_IsBuiltInErrorPageEnabled( 
            BOOL *enabled) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_IsBuiltInErrorPageEnabled( 
            BOOL enabled) = 0;
        
    };

    MIDL_INTERFACE("ee9a0f68-f46c-4e32-ac23-ef8cac224d2a")
    ICoreWebView2Settings2 : public ICoreWebView2Settings
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_UserAgent( 
            LPWSTR *value) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_UserAgent( 
            LPCWSTR value) = 0;
        
    };

    MIDL_INTERFACE("fdb5ab74-af33-4854-84f0-0a631deb5eba")
    ICoreWebView2Settings3 : public ICoreWebView2Settings2
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_AreBrowserAcceleratorKeysEnabled( 
            BOOL *value) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_AreBrowserAcceleratorKeysEnabled( 
            BOOL value) = 0;
        
    };

    MIDL_INTERFACE("97055cd4-512c-4264-8b5f-e3f446cea6a5")
    ICoreWebView2WebResourceRequest : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_Uri( 
            LPWSTR *uri) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_Uri( 
            LPCWSTR uri) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_Method( 
            LPWSTR *method) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_Method( 
            LPCWSTR method) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_Content( 
            IStream **content) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_Content( 
            IStream *content) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_Headers( 
            ICoreWebView2HttpRequestHeaders **headers) = 0;
        
    };

    MIDL_INTERFACE("453e667f-12c7-49d4-be6d-ddbe7956f57a")
    ICoreWebView2WebResourceRequestedEventArgs : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE get_Request( 
            ICoreWebView2WebResourceRequest **request) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_Response( 
            ICoreWebView2WebResourceResponse **response) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE put_Response( 
            ICoreWebView2WebResourceResponse *response) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetDeferral( 
            ICoreWebView2Deferral **deferral) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE get_ResourceContext( 
            COREWEBVIEW2_WEB_RESOURCE_CONTEXT *context) = 0;
        
    };


#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif

constexpr WCHAR kGutterClass[] = L"WhNotepadProGutter";
constexpr WCHAR kMinimapClass[] = L"WhNotepadProMinimap";
constexpr WCHAR kPropEditor[] = L"WhNotepadPro.Editor";
constexpr WCHAR kPropTop[] = L"WhNotepadPro.Top";
constexpr WCHAR kPropNewTop[] = L"WhNotepadPro.NewTop";
constexpr UINT_PTR kEditSubclassId = 0x4E505245;
constexpr UINT_PTR kTopSubclassId = 0x4E505254;
constexpr UINT_PTR kPvRichSubclassId = 0x4E505256;
constexpr UINT_PTR kFdTreeSubclassId = 0x4E505247;
constexpr UINT kSysCmdId = 0xA1F0;
constexpr UINT_PTR kTickTimer = 1;
constexpr UINT_PTR kMenuTimer = 0x4D02;
static constexpr UINT_PTR kMcTimer = 0x4D01;
constexpr UINT kTickFastMs = 16;
constexpr UINT kTickSlowMs = 250;
constexpr ULONGLONG kTickGraceMs = 300;
constexpr ULONGLONG kTickStartMs = 1000;
constexpr WCHAR kMenuText[] = L"Line Numbers";
constexpr UINT kSysCmdSyntaxId = 0xA1B0;
constexpr WCHAR kMenuTextSyntax[] = L"Syntax Highlighting";
constexpr UINT kSysCmdMinimapId = 0xA1E0;
constexpr WCHAR kMenuTextMinimap[] = L"Minimap";
constexpr WCHAR kPreviewClass[] = L"WhNotepadProPreview";
constexpr UINT kSysCmdPreviewId = 0xA1D0;
constexpr WCHAR kMenuTextPreview[] = L"Preview";
constexpr WCHAR kDiffClass[] = L"WhNotepadProDiff";
constexpr WCHAR kDiffMmClass[] = L"WhNotepadProDiffMinimap";
constexpr UINT kSysCmdDiffId = 0xA1C0;
constexpr WCHAR kMenuTextDiff[] = L"Unsaved Changes";
constexpr UINT kSysCmdIndentId = 0xA200;
constexpr UINT kSysCmdMarkersId = 0xA210;
constexpr UINT kSysCmdHlNoneId = 0xA220;
constexpr UINT kSysCmdHlUnderlineId = 0xA230;
constexpr UINT kSysCmdHlBoldId = 0xA240;
constexpr UINT kSysCmdHlBothId = 0xA250;
constexpr UINT kSysCmdHlFillId = 0xA2D0;
constexpr UINT kSysCmdMmBarId = 0xA260;
constexpr UINT kSysCmdMmLineId = 0xA270;
constexpr UINT kSysCmdMmPercentId = 0xA280;
constexpr UINT kSysCmdPaneMmId = 0xA290;
constexpr UINT kSysCmdPanePvId = 0xA2A0;
constexpr UINT kSysCmdDfFollowId = 0xA2B0;
constexpr UINT kSysCmdDfOnlyId = 0xA2C0;
constexpr UINT kSysCmdSbId = 0xA300;
constexpr UINT kSysCmdHScrollId = 0xA400;
constexpr UINT kSysCmdMaximizeId = 0xA410;
constexpr UINT kSysCmdFolderOpenId = 0xA500;
constexpr UINT kSysCmdFolderTreeId = 0xA510;
constexpr WCHAR kMenuTextOpenFolder[] = L"Open Folder...";
constexpr WCHAR kMenuTextFolderTree[] = L"Folder Tree";
constexpr WCHAR kFolderClass[] = L"WhNotepadProFolder";
constexpr COLORREF kFolderDarkBg = RGB(0x20, 0x20, 0x20);
constexpr COLORREF kFolderLightBg = RGB(0xE8, 0xE8, 0xE8);

constexpr ULONGLONG kDfSettleMs = 500;

constexpr COLORREF kEditorGuessDark = RGB(0x27, 0x27, 0x27);
constexpr COLORREF kEditorGuessLight = RGB(0xF9, 0xF9, 0xF9);

constexpr size_t kMkMaxChars = 2000000;
constexpr int kMkBarDip = 3;
constexpr int kMkStripDip = 6;

constexpr ULONGLONG kMkFollowMs = 1500;

constexpr double kMmWidthRatio = 0.10;
constexpr int kMmMinDip = 60;
constexpr int kMmMaxDip = 160;
constexpr int kMmStepDip = 4;
constexpr int kMmMinTextDip = 300;
constexpr int kMmCols = 100;

struct Palette {
    COLORREF bg, text, current, separator;
    COLORREF mkAdd, mkMod, mkDel;
};
constexpr Palette kDark = {RGB(0x2C, 0x2C, 0x2C), RGB(0x85, 0x85, 0x85),
                           RGB(0xFF, 0xFF, 0xFF), RGB(0x3E, 0x3E, 0x3E),
                           RGB(0x60, 0xAA, 0x60), RGB(0xE0, 0x96, 0x3C), RGB(0xE0, 0x5C, 0x5C)};
constexpr Palette kLight = {RGB(0xF8, 0xF8, 0xF8), RGB(0x8A, 0x8A, 0x8A),
                            RGB(0x00, 0x00, 0x00), RGB(0xE2, 0xE2, 0xE2),
                            RGB(0x34, 0xA0, 0x48), RGB(0xDC, 0x82, 0x14), RGB(0xD2, 0x3C, 0x3C)};

std::atomic<bool> g_enabled{true};
std::atomic<bool> g_minimapEnabled{true};
std::atomic<bool> g_previewEnabled{false};
std::atomic<bool> g_diffEnabled{false};
std::atomic<bool> g_mmOnlyScroll{false};
std::atomic<bool> g_mmClickLine{true};
std::atomic<bool> g_mmBeforePreview{true};
std::atomic<bool> g_dfFollow{true};
std::atomic<bool> g_dfDiffOnly{false};
std::atomic<bool> g_hScroll{true};
std::atomic<bool> g_autoPairs{false};
std::atomic<bool> g_scEnabled{true};
std::atomic<bool> g_mcClick{false};
std::atomic<bool> g_maximizeOnOpen{false};
std::atomic<int> g_themeEpoch{0};
std::atomic<int> g_highlightStyle{0};
std::atomic<bool> g_indentEnabled{true};
std::atomic<bool> g_markersEnabled{true};
std::atomic<bool> g_folderEnabled{false};
std::atomic<int> g_folderWidth{220};
std::atomic<bool> g_folderClassOk{false};
std::mutex g_folderMu;
std::wstring g_folderRoot;
std::unordered_set<std::wstring> g_folderOpen;
std::atomic<int> g_folderOpenGen{1};
constexpr int kSbLineColumn = 1;
constexpr int kSbCharacters = 2;
constexpr int kSbFormatting = 4;
constexpr int kSbZoom = 8;
constexpr int kSbEol = 16;
constexpr int kSbEncoding = 32;
constexpr int kSbUnsavedChanges = 64;
constexpr int kSbAll = 127;
constexpr int kSbProFind = 1;
constexpr int kSbProSelection = 2;
constexpr int kSbProActivity = 4;
constexpr int kSbProIndent = 8;
constexpr int kSbProLanguage = 16;
constexpr int kSbProAll = 31;
std::atomic<int> g_sbShown{kSbAll};
std::atomic<int> g_sbPro{0};
std::atomic<bool> g_syntaxEnabled{true};
std::atomic<int> g_syntaxEpoch{0};
std::atomic<bool> g_unloading{false};
UINT g_runMsg = 0;
UINT g_xamlMsg = 0;

std::mutex g_statusMu;
std::unordered_map<HWND, HWND> g_statusEdits;

// [keep] classes use the mod's own module; windows are skipped if registration failed
HINSTANCE g_hInst = nullptr;
std::atomic<bool> g_gutterClassOk{false};
std::atomic<bool> g_minimapClassOk{false};
std::atomic<bool> g_previewClassOk{false};
std::atomic<bool> g_diffClassOk{false};
std::atomic<bool> g_diffMmClassOk{false};

std::mutex g_mutex;
static thread_local bool tl_paintSigDone = false;

struct CrCache {
    bool valid = false;
    LONG pos = 0;
    LONG count = 0;
    LONG len = -1;
};

struct SnapRow {
    LONG idx;
    LONG end;
    int y;
    int x;
};

struct MmSig {
    double top = 0, view = 0;
    LONG nLines = 0;
    unsigned rev = 0;
    int w = 0, h = 0;
    bool dark = false, hot = false;
};

static bool SigSame(const MmSig& a, const MmSig& b) {
    return a.top == b.top && a.view == b.view && a.nLines == b.nLines && a.rev == b.rev &&
           a.w == b.w && a.h == b.h && a.dark == b.dark && a.hot == b.hot;
}

struct GuideRow {
    int y;
    int h;
    int levels;
};

struct GuideModel {
    bool valid = false;
    bool dark = false;
    int x0 = 0;
    int unitPx = 0;
    int unitPitch = 0;
    int pitch = 0;
    int clientW = 0, clientH = 0;
    POINT scroll = {};
    std::vector<GuideRow> rows;
    uint64_t hash = 0;

    LONG sig[16] = {};
    bool sigValid = false;
    LONG sigLen = -1, sigLines = -1;
    int settle = 0;
    int themeTick = 0;
    int themeEpoch = -1;
};

struct PvNode {
    std::wstring text;
    std::vector<int> kids;
    bool done = false;
};

struct PvLink {
    LONG a, b;
    std::wstring url;
};

struct PvToggle {
    LONG a, b;
    int id;
};

struct DfRow {
    uint8_t kind = 0;
    std::wstring text;
    std::vector<std::pair<int, int>> words;
    size_t off = 0;
    bool base = false;
    int lrow = 0;
    int num = 0;
    bool cont = false;
};

struct DfData {
    HWND view = nullptr;
    std::vector<DfRow> rows;
    std::vector<DfRow> logRows;
    std::vector<int> logSrc;
    int wrapCols = 0;
    unsigned long long edKey = 0;
    ULONGLONG wrapAt = 0;
    std::vector<int> srcRow;
    std::vector<size_t> srcStart;
    int added = 0, removed = 0;
    int msg = 0;
    int maxCols = 0;
    int maxW = 0;
    int top = 0, xOff = 0;
    int wheel = 0, hwheel = 0;
    int rowH = 0, charW = 0, gutW = 0, numW = 0;
    int page = 1;
    int yOff = 0;
    int syncLine = -1;
    int syncY = INT_MIN;
    int syncX = INT_MIN;
    bool xManual = false;
    std::vector<uint8_t> curCls;
};

struct PvData {
    HWND rich = nullptr, list = nullptr, tree = nullptr;
    DfData df;
    std::vector<PvNode> nodes;
    std::vector<int> roots;
    std::vector<std::vector<std::wstring>> rows;
    std::vector<PvLink> links;
    std::unordered_set<int> flip;
    std::vector<PvToggle> toggles;
};

// [keep] remote opt-in flag, live COM object count, loader DLLs freed only after the wait
static std::atomic<bool> g_wv2Remote{false};
static std::atomic<int> g_wv2RemoteEpoch{0};
static std::atomic<LONG> g_wv2Live{0};
static std::vector<HMODULE> g_wv2Loaders;
static std::mutex g_wv2LoaderMu;
static void Wv2FreeLoader(HMODULE m) {
    if (!m) return;
    if (g_unloading.load()) {
        std::lock_guard<std::mutex> lk(g_wv2LoaderMu);
        g_wv2Loaders.push_back(m);
    } else {
        FreeLibrary(m);
    }
}

struct Wv2State {
    std::atomic<bool> dead{false};
    HWND host = nullptr;
    bool envStarted = false;
    bool ctrlStarted = false;
    bool ready = false;
    bool failed = false;
    bool dark = false;
    bool authored = false;
    std::wstring error;
    std::vector<uint8_t> bytes;
    HMODULE loader = nullptr;
    ICoreWebView2Environment* env = nullptr;
    ICoreWebView2Controller* ctrl = nullptr;
    ICoreWebView2* web = nullptr;
    EventRegistrationToken tokNav{}, tokFrame{}, tokNew{}, tokPerm{}, tokRes{}, tokDl{};
    ~Wv2State() {
        if (web) web->Release();
        if (ctrl) {
            ctrl->Close();
            ctrl->Release();
        }
        if (env) env->Release();
        Wv2FreeLoader(loader);
    }
};

struct EditorCtx {
    HWND edit = nullptr;
    HWND gutter = nullptr;
    bool active = false;
    bool addedClipSiblings = false;
    bool captured = false;
    DWORD origMargins = 0;
    bool rectFallback = false;
    int insetFailures = 0;
    int gutterW = 0;

    HFONT font = nullptr;
    HFONT fontBold = nullptr;
    WCHAR face[LF_FACESIZE] = {};
    int fontPx = 0;
    bool textColorKnown = false;
    COLORREF textColor = 0;

    bool dark = false;
    int themeEpoch = -1;
    int tickCount = 0;
    bool inTick = false;

    bool textDirty = true;
    LONG textLen = -1, lineCount = -1;
    LONG liveLen = 0, liveLines = 0;
    int zeroRun = 0;
    ULONGLONG sampleAt = 0;
    ULONGLONG lastChangeTick = 0;
    LONG totalLogical = 1;
    bool gutterKnown = false;
    CrCache viewCache, caretCache;

    bool sigValid = false;
    LONG sFirst = 0;
    POINT sScroll = {};
    DWORD sSelS = 0, sSelE = 0;
    int sW = 0, sH = 0;
    RECT lastPlacement = {};

    DWORD uiThread = 0;
    bool shown = false;
    int lang = -2;
    int synTick = 0;
    int synEpochSeen = -1;
    int dfModeSeen = -1;
    bool docStale = true;
    std::wstring docText;
    LONG docLines = 0;
    LONG docRows = 0;
    bool rowsSplit = false;
    std::vector<uint8_t> cls;
    std::vector<SnapRow> snap;
    int snapPitch = 18;
    double baseOff = 0;
    bool offValid = false;

    HWND sbVert = nullptr, sbHorz = nullptr;
    int sbT = 0, sbRight = 0;
    bool sbMoved = false;
    int sbShrink = 0;
    int sbOff = 0;
    bool sbOffOk = false;
    ULONGLONG sbSettleAt = 0;
    int sbDip = 0;
    ULONGLONG sbAgain = 0;
    bool wrapGap = false;
    bool wrapOn = false;
    bool wrapKnown = false;
    ULONGLONG wrapCheckAt = 0;
    int wrapW = -1;
    int wrapCacheW = -1;
    unsigned wrapCacheRev = ~0u;
    LONG wrapStart = 0, wrapLen = 0;
    LONG linesLen = -1;
    int linesW = -1;
    ULONGLONG linesAt = 0;
    ULONGLONG sizeTick = 0;
    bool insetDirty = false;
    int sbSetW = 0;
    int sbSetL = 0;
    int sbLShift = 0;

    int hMaxX = -1;
    int hMaxW = 0;
    LONG hMaxLen = -1;
    ULONGLONG hMaxAt = 0;

    HWND minimap = nullptr;
    bool mmActive = false;
    int mmW = 0;
    RECT mmPlacement = {};
    bool mmHot = false, mmDrag = false, mmTracking = false;
    int mmGrab = 0;
    bool mmDragPending = false;
    int mmDragY = 0;
    double mmDragV = 0;
    LONG mmEndRows = -1, mmEndY = -1;
    int mmEndH = -1;
    bool docOk = false;
    unsigned docRev = 0;
    unsigned mmBuiltRev = ~0u;
    std::vector<uint32_t> mmStart;
    bool mmSigValid = false;
    MmSig mmSig;
    bool inMsg = false;
    int settle = 0;
    std::vector<LONG> mc;
    UINT mcBlinkMs = 0;
    bool mcBlinkOn = true;
    bool mcCaretHidden = false;

    bool numsShown = true;
    bool nativeNums = false;
    bool mkOn = false;
    bool mkNameOk = false;
    bool mkNameKnown = false;
    std::wstring mkName, mkPendingName;
    std::wstring titleText;
    ULONGLONG titleAt = 0;
    bool mkHave = false;
    bool mkFrozen = false;
    bool mkEmptyBase = false;
    bool mkUserEdit = false;
    bool mkReload = false;
    ULONGLONG mkFollowUntil = 0;
    bool mkBaseEmpty = false;
    std::vector<uint64_t> mkBaseHash;
    std::vector<uint8_t> mkState;
    std::vector<uint32_t> mkDel;
    unsigned mkRev = ~0u;
    bool mkDirty = false;
    bool mkExactFailed = false;  // [keep] exact diff gave up for this baseline
    int mkExactSkips = 0;  // [keep] runs since then (every 32nd retries)

    int synSettle = 0;
    uint64_t snapHash = 0;
    int docRetry = 0;

    LONG synLen = -1, synLines = -1;
    LONG docSynLen = -2;
    std::wstring winText;
    std::vector<uint8_t> winCls;
    LONG winStart = 0;
    ULONGLONG synChangeTick = 0;
    bool synSigValid = false;
    LONG synFirst = 0;
    POINT synScroll = {};
    DWORD synSelS = 0, synSelE = 0;
    int synW = 0, synH = 0;
    LONG synWinLen = -1;

    // [keep] row calibration moved from shared globals into the editor
    int calKey = 0;
    int calPitch = 0;
    int calOrigin = 0;
    bool calPitchValid = false;
    bool calOriginValid = false;

    // [keep] adaptive tick rate state
    UINT tickMs = 0;
    ULONGLONG fastUntil = 0;

    GuideModel guide;
    bool docLenient = false;
    COLORREF edBg = 0;
    int edBgKey = -1;
    int mkOff = 0;

    HWND preview = nullptr;
    bool pvActive = false;
    bool pvDark = false;
    bool pvKeep = false;
    int pvW = 0, pvKind = 0;
    unsigned pvRev = ~0u;
    int wv2RemoteSeen = 0;
    ULONGLONG pvDue = 0;
    RECT pvPlacement = {};
    std::wstring pvName, pvText;

    std::wstring dfBase;
    std::vector<uint64_t> dfBaseHash;
    std::vector<uint8_t> dfBaseCls;
    int dfBaseClsLang = -3;
    bool pvDiffMode = false;
    HWND dfMm = nullptr;
    RECT dfMmPlacement{};
    bool dfMmDrag = false;
    int dfMmGrab = 0;
    int pvGap = 0;
    bool dfHave = false;
    unsigned dfBaseRev = ~0u;
    unsigned dfCleanRev = ~0u;
    ULONGLONG dfCleanSince = 0;
    HFONT pvFont = nullptr;
    int pvFontPx = 0;
    WCHAR pvFace[LF_FACESIZE] = {};
    PvData pv;
    std::shared_ptr<Wv2State> wv2;

    HWND folder = nullptr;
    void* fdData = nullptr;
    int fdW = 0;
    int fdHeal = 0;
    ULONGLONG fdTopAt = 0;
    RECT fdPlacement = {};
    std::wstring fdRoot;

    std::wstring actText, indentText, langText, matchText;
    ULONGLONG actUntil = 0, undoAt = 0;
    bool wasDirty = false;
    bool dirtyKnown = false;
    bool dirtyVal = false;
    ULONGLONG dirtyAt = 0;
    bool cleanKnown = false;
    uint64_t cleanHash = 0;
    LONG cleanLen = -1;
    bool selUser = false, sbMatch = false;
    ULONGLONG selProgUntil = 0;
    unsigned indentRev = ~0u, matchRev = ~0u;
    DWORD matchS = 0, matchE = 0;
    DWORD selSeenS = 0, selSeenE = 0;
    int langTextFor = -3;
    int scPend = -1;
    ULONGLONG scPendUntil = 0;
    ULONGLONG scSwallow = 0;
};

struct XamlMenuState;

struct TopCtx {
    HWND hwnd = nullptr;
    bool iconic = false;
    ULONGLONG menuUntil = 0;
    ULONGLONG menuLayoutAt = 0;
    int menuLayoutTries = 0;
    XamlMenuState* menu = nullptr;  // [keep] per-window menu state, window thread only
};

std::vector<EditorCtx*> g_editors;
std::vector<TopCtx*> g_tops;

// [keep] per-thread WH_KEYBOARD hooks (one per editor thread) instead of system-wide LL hooks
static std::vector<std::pair<DWORD, HHOOK>> g_kbHooks;
static std::mutex g_kbMutex;

struct RunParam {
    void (*proc)(void*);
    void* arg;
};

static LRESULT CALLBACK RunHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
        if (cwp->message == g_runMsg) {
            auto* p = (RunParam*)cwp->lParam;
            p->proc(p->arg);
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

static bool RunFromWindowThread(HWND hwnd, void (*proc)(void*), void* arg) {
    DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        proc(arg);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunHookProc, nullptr, tid);
    if (!hook) return false;
    RunParam p{proc, arg};
    SendMessageW(hwnd, g_runMsg, 0, (LPARAM)&p);
    UnhookWindowsHookEx(hook);
    return true;
}

static bool IsRichEditName(PCWSTR name) {
    return name && _wcsnicmp(name, L"RichEdit", 8) == 0;
}

static int CountDigits(LONG n) {
    int d = 1;
    while (n >= 10) {
        n /= 10;
        d++;
    }
    return d;
}

static bool SystemAppsUseDark() {
    HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
    if (ux) {
        using Fn = bool(WINAPI*)();
        auto fn = (Fn)GetProcAddress(ux, MAKEINTRESOURCEA(132));
        if (fn) return fn();
    }
    DWORD v = 1, sz = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz);
    return v == 0;
}

static bool IsDarkTheme(EditorCtx* c, bool textKnown, COLORREF text) {  // [keep] shared by GuideDark
    HWND top = GetAncestor(c->edit, GA_ROOT);
    BOOL dwmDark = FALSE;
    if (top && SUCCEEDED(DwmGetWindowAttribute(top, DWMWA_USE_IMMERSIVE_DARK_MODE, &dwmDark,
                                               sizeof(dwmDark))) &&
        dwmDark) {
        return true;
    }
    if (textKnown) {
        int lum = (30 * GetRValue(text) + 59 * GetGValue(text) + 11 * GetBValue(text)) / 100;
        return lum >= 128;
    }
    return SystemAppsUseDark();
}
static bool IsDarkTheme(EditorCtx* c) {
    return IsDarkTheme(c, c->textColorKnown, c->textColor);
}

static bool PosFromChar(HWND edit, LONG idx, POINT* out) {
    POINTL pt = {LONG_MIN, LONG_MIN};
    LRESULT r = SendMessageW(edit, EM_POSFROMCHAR, (WPARAM)&pt, idx);
    if (pt.x != LONG_MIN) {
        out->x = pt.x;
        out->y = pt.y;
        return true;
    }
    if (r == -1) return false;
    out->x = (short)LOWORD(r);
    out->y = (short)HIWORD(r);
    return true;
}

static bool RowStartsParagraph(HWND edit, LONG idx) {
    if (idx <= 0) return true;
    WCHAR ch[2] = {};  // [keep] EM_GETTEXTRANGE also writes a NUL
    TEXTRANGEW tr{{idx - 1, idx}, ch};
    LONG got = (LONG)SendMessageW(edit, EM_GETTEXTRANGE, 0, (LPARAM)&tr);
    if (got == 1) return ch[0] == L'\r' || ch[0] == L'\n';
    LONG pv = (LONG)SendMessageW(edit, EM_LINEFROMCHAR, idx, 0);
    if (pv <= 0) return true;
    LONG pidx = (LONG)SendMessageW(edit, EM_LINEINDEX, pv - 1, 0);
    if (pidx < 0) return true;
    if (idx - pidx <= 1) return true;
    LONG plen = (LONG)SendMessageW(edit, EM_LINELENGTH, pidx, 0);
    return idx > pidx + plen;
}

static bool RowStartsParagraphByGap(HWND edit, LONG v, LONG idx) {
    (void)v;
    return RowStartsParagraph(edit, idx);
}

static LONG CountBreaksRows(HWND edit, LONG from, LONG to) {
    LONG v = (LONG)SendMessageW(edit, EM_LINEFROMCHAR, from, 0);
    if (v < 0) v = 0;
    LONG end = (LONG)SendMessageW(edit, EM_LINEFROMCHAR, to, 0);
    if (end < v) end = v;
    LONG total = 0;
    for (v++; v <= end + 1; v++) {
        LONG idx = (LONG)SendMessageW(edit, EM_LINEINDEX, v, 0);
        if (idx < 0 || idx > to) break;
        if (RowStartsParagraph(edit, idx)) total++;
    }
    return total;
}

static LONG CountBreaks(EditorCtx* c, LONG from, LONG to) {
    return CountBreaksRows(c->edit, from, to);
}

// [keep] line-count shortcut: use the minimap line table when the document copy is current, else walk rows
static LONG MmLineOf(const EditorCtx* c, LONG idx);
static void BuildMmLines(EditorCtx* c);

static int EditorTextWidth(EditorCtx* c);
static int LeftInset(EditorCtx* c);

// [keep] a zero size sample during a wrap relayout is transient; confirm it before the layout trusts it
static LONG CountDocLines(const std::wstring& t, LONG* outStart = nullptr, LONG* outLen = nullptr,
                          LONG* outRows = nullptr, bool* outSplit = nullptr) {
    const LONG kSplitChars = 1000;
    LONG n = 1;
    LONG rows = 0;
    bool split = false;
    LONG cur = 0;
    LONG bestStart = 0, bestLen = 0;
    for (LONG i = 0; i < (LONG)t.size(); i++) {
        if (t[(size_t)i] == L'\r') {
            LONG ll = i - cur;
            if (ll > bestLen) {
                bestLen = ll;
                bestStart = cur;
            }
            rows += 1 + (ll >= kSplitChars ? ll / kSplitChars : 0);
            if (ll >= kSplitChars) split = true;
            n++;
            cur = i + 1;
        }
    }
    LONG ll = (LONG)t.size() - cur;
    if (ll > bestLen) {
        bestLen = ll;
        bestStart = cur;
    }
    rows += 1 + (ll >= kSplitChars ? ll / kSplitChars : 0);
    if (ll >= kSplitChars) split = true;
    if (outStart) *outStart = bestStart;
    if (outLen) *outLen = bestLen;
    if (outRows) *outRows = rows;
    if (outSplit) *outSplit = split;
    return n;
}

static bool WrapByScroll(EditorCtx* c, bool* out) {
    SCROLLINFO si{};
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_PAGE;
    if (!GetScrollInfo(c->edit, SB_HORZ, &si)) return false;
    if (si.nMax > si.nMin) {
        *out = false;
        return true;
    }
    int w = EditorTextWidth(c);
    if (w < 40) {
        RECT er;
        GetClientRect(c->edit, &er);
        w = er.right - er.left;
    }
    *out = c->wrapLen > 0 && c->wrapLen * 5 > w;
    return true;
}

static bool DetectWrap(EditorCtx* c) {
    if (!c->docOk || c->docLines <= 0 || c->wrapLen <= 0) return c->wrapOn;
    if (c->docStale) return c->wrapOn;
    int w = EditorTextWidth(c);
    if (w < 40) {
        RECT er;
        GetClientRect(c->edit, &er);
        w = er.right - er.left;
    }
    bool now = c->wrapOn;
    bool done = false;
    LONG len = c->liveLen > 0 ? c->liveLen : (LONG)c->docText.size();
    if (len > 200000) {
        if (c->wrapKnown && c->wrapOn) {
            done = true;
        } else {
            ULONGLONG nowMs = GetTickCount64();
            if (c->wrapKnown && nowMs - c->wrapCheckAt < 1000) {
                done = true;
            } else {
                c->wrapCheckAt = nowMs;
                if (!WrapByScroll(c, &now)) now = c->wrapOn;
                done = true;
            }
        }
    }
    if (!done) {
        LONG rows = (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0);
        if (rows > 0) now = rows > c->docLines;
    }
    if (now != c->wrapOn) {
        c->liveLines = 0;
        c->linesLen = -1;
    }
    c->wrapW = w;
    c->wrapCacheW = w;
    c->wrapCacheRev = c->docRev;
    c->wrapKnown = true;
    c->wrapOn = now;
    return now;
}

static void SampleDoc(EditorCtx* c) {
    ULONGLONG now = GetTickCount64();
    if (c->sampleAt == now) return;
    c->sampleAt = now;
    LONG len = TextLenFast(c->edit);
    LONG lines = 0;
    bool haveDoc = c->docOk && c->docLines > 0;
    if (haveDoc) DetectWrap(c);
    int w = EditorTextWidth(c);
    int estW = w + LeftInset(c);
    if (estW < 80) {
        RECT er;
        if (GetClientRect(c->edit, &er) && er.right > 0) estW = std::max<int>(er.right - 56, 80);
        else estW = 80;
    }
    if (len <= 200000 && !haveDoc) {
        lines = (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0);
        c->linesLen = len;
        c->linesW = w;
        c->linesAt = GetTickCount64();
    } else if (haveDoc && (!c->wrapKnown || !c->wrapOn)) {
        lines = c->docRows > 0 ? c->docRows : c->docLines;
        c->linesLen = len;
        c->linesW = estW;
        c->linesAt = GetTickCount64();
    } else if (c->wrapKnown && c->wrapOn) {
        ULONGLONG tn = GetTickCount64();
        LONG minLines = haveDoc ? c->docLines : 1;
        bool changed = (len != c->linesLen || estW != c->linesW);
        if (c->liveLines <= 0 || (changed && (len > 200000 || tn - c->linesAt >= 200))) {
            if (len > 200000) {
                LONG rows = c->liveLines;
                if (rows <= 0) {
                    int cw = 8;
                    HDC dc = GetDC(c->edit);
                    if (dc) {
                        HFONT f = (HFONT)SendMessageW(c->edit, WM_GETFONT, 0, 0);
                        HGDIOBJ old = f ? SelectObject(dc, f) : nullptr;
                        TEXTMETRICW tm{};
                        if (GetTextMetricsW(dc, &tm) && tm.tmAveCharWidth > 0) cw = tm.tmAveCharWidth;
                        if (old) SelectObject(dc, old);
                        ReleaseDC(c->edit, dc);
                    }
                    LONG cols = std::max<LONG>(20, estW / std::max(1, cw));
                    rows = minLines + (LONG)(len / cols);
                } else if (c->linesW > 0 && c->linesLen > 0 && estW > 0) {
                    double extra = (double)(rows - minLines);
                    if (extra < 0) extra = 0;
                    double r = (double)c->linesW / (double)estW * ((double)len / (double)c->linesLen);
                    rows = minLines + (LONG)(extra * r + 0.5);
                }
                if (rows < minLines) rows = minLines;
                lines = rows;
                c->linesLen = len;
                c->linesW = estW;
                c->linesAt = tn;
            } else {
                LONG raw = (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0);
                if (raw >= minLines) {
                    lines = raw;
                    c->linesLen = len;
                    c->linesW = w;
                    c->linesAt = GetTickCount64();
                } else {
                    lines = c->liveLines >= minLines ? c->liveLines : minLines;
                }
            }
        } else {
            lines = c->liveLines;
        }
    } else {
        lines = c->liveLines > 0 ? c->liveLines : 0;
    }
    if (len > 0) {
        c->liveLen = len;
        if (lines > 0) c->liveLines = lines;
        if (haveDoc && c->wrapKnown && c->wrapOn && c->liveLines < c->docLines) c->liveLines = c->docLines;
        c->zeroRun = 0;
        return;
    }
    if (c->liveLen > 0 && ++c->zeroRun < 3) return;
    c->liveLen = 0;
    c->liveLines = std::max<LONG>(lines, 0);
}

static bool LineModelUsable(EditorCtx* c) {
    if (!c->docOk || c->docStale) return false;
    if (c->docSynLen != c->liveLen) return false;
    if (c->mmBuiltRev != c->docRev) BuildMmLines(c);
    return !c->mmStart.empty();
}

static bool NoWrapKnown(const EditorCtx* c) {
    return c->wrapKnown && !c->wrapOn && !c->rowsSplit;
}

static bool ForceLineModel(EditorCtx* c);

static LONG BreaksBefore(EditorCtx* c, CrCache& cache, LONG idx) {
    if (NoWrapKnown(c)) {
        LONG line = (LONG)SendMessageW(c->edit, EM_LINEFROMCHAR, idx, 0);
        if (line < 0) line = 0;
        cache.valid = true;
        cache.pos = idx;
        cache.count = line;
        cache.len = c->liveLen;
        return line;
    }
    if (LineModelUsable(c)) {  // [keep] one lookup instead of walking rows
        LONG line = MmLineOf(c, idx);
        cache.valid = true;
        cache.pos = idx;
        cache.count = line;
        cache.len = c->liveLen;
        return line;
    }
    LONG dist = cache.valid ? (idx > cache.pos ? idx - cache.pos : cache.pos - idx) : idx;
    if (dist > 4000 && !c->inMsg && ForceLineModel(c) && LineModelUsable(c)) {
        LONG line = MmLineOf(c, idx);
        cache.valid = true;
        cache.pos = idx;
        cache.count = line;
        cache.len = c->liveLen;
        return line;
    }
    LONG result;
    if (cache.valid) {
        if (idx >= cache.pos)
            result = cache.count + CountBreaks(c, cache.pos, idx);
        else if (cache.pos - idx < idx)
            result = cache.count - CountBreaks(c, idx, cache.pos);
        else {
            result = CountBreaks(c, 0, idx);
        }
    } else {
        result = CountBreaks(c, 0, idx);
    }
    cache.valid = true;
    cache.pos = idx;
    cache.count = result;
    cache.len = c->liveLen;
    return result;
}

static bool UpdateFont(EditorCtx* c) {
    CHARFORMAT2W cf{};
    cf.cbSize = sizeof(cf);
    SendMessageW(c->edit, EM_GETCHARFORMAT, SCF_DEFAULT, (LPARAM)&cf);
    if (!cf.szFaceName[0] || cf.yHeight <= 0) {
        cf = {};
        cf.cbSize = sizeof(cf);
        SendMessageW(c->edit, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
    }
    WCHAR face[LF_FACESIZE];
    if (cf.szFaceName[0]) {
        wcsncpy(face, cf.szFaceName, LF_FACESIZE - 1);
        face[LF_FACESIZE - 1] = 0;
    } else {
        wcscpy(face, L"Consolas");
    }
    LONG twips = cf.yHeight > 0 ? cf.yHeight : 220;
    c->textColorKnown = (cf.dwMask & CFM_COLOR) && !(cf.dwEffects & CFE_AUTOCOLOR);
    c->textColor = cf.crTextColor;

    UINT num = 0, den = 0;
    SendMessageW(c->edit, EM_GETZOOM, (WPARAM)&num, (LPARAM)&den);
    if (!num || !den) num = den = 1;
    int dpi = (int)GetDpiForWindow(c->edit);
    if (dpi <= 0) dpi = 96;
    int px = (int)((double)twips * dpi * num / (1440.0 * den) + 0.5);
    px = std::max(px, 6);

    if (c->font && px == c->fontPx && wcscmp(face, c->face) == 0) return false;

    if (c->font) DeleteObject(c->font);
    if (c->fontBold) DeleteObject(c->fontBold);
    c->fontBold = CreateFontW(-px, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                              DEFAULT_PITCH | FF_DONTCARE, face);
    c->font = CreateFontW(-px, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                          OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                          DEFAULT_PITCH | FF_DONTCARE, face);
    c->fontPx = px;
    wcscpy(c->face, face);
    return true;
}

static int MeasureGutterWidth(EditorCtx* c, int digits) {
    HWND wnd = c->gutter ? c->gutter : c->edit;
    HDC dc = GetDC(wnd);
    HGDIOBJ old = SelectObject(dc, c->font);
    std::wstring s(digits, L'8');
    SIZE sz{};
    GetTextExtentPoint32W(dc, s.c_str(), digits, &sz);
    SelectObject(dc, old);
    ReleaseDC(wnd, dc);
    int dpi = (int)GetDpiForWindow(c->edit);
    if (dpi <= 0) dpi = 96;
    return sz.cx + MulDiv(8, dpi, 96) + MulDiv(10, dpi, 96);
}

static bool InsetHonored(EditorCtx* c, int minX) {
    POINT sp{};
    SendMessageW(c->edit, EM_GETSCROLLPOS, 0, (LPARAM)&sp);
    if (sp.x != 0) return true;
    POINT pt{};
    if (!PosFromChar(c->edit, 0, &pt)) return true;
    return pt.x >= minX;
}

static void ApplyRect(EditorCtx* c, int leftInset, int rightInset) {
    RECT r;
    GetClientRect(c->edit, &r);
    r.left += leftInset;
    r.right -= rightInset;
    SendMessageW(c->edit, EM_SETRECT, 0, (LPARAM)&r);
}

static void ForceEditorRedraw(EditorCtx* c) {
    RedrawWindow(c->edit, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
}

static int RightInset(EditorCtx* c) {
    int dpi = (int)GetDpiForWindow(c->edit);
    int gap = c->wrapGap && c->mmActive ? MulDiv(10, dpi > 0 ? dpi : 96, 96) : 0;
    return gap + (c->mmActive ? c->mmW : 0) + (c->pvActive ? c->pvW : 0) +
           (c->pvActive && c->pvDiffMode && c->mmActive ? c->mmW : 0);
}

static int LeftInset(EditorCtx* c) {
    return c->fdW + (c->active ? c->gutterW : 0);
}

static int EditorTextWidth(EditorCtx* c) {
    RECT er;
    if (!GetClientRect(c->edit, &er)) return 0;
    int origLeft = (int)LOWORD(c->origMargins);
    int origRight = (int)HIWORD(c->origMargins);
    int left = LeftInset(c);
    return (int)er.right - (origLeft + left) - (origRight + RightInset(c));
}

static void ApplyInset(EditorCtx* c) {
    int origLeft = (int)LOWORD(c->origMargins);
    int origRight = (int)HIWORD(c->origMargins);
    int left = LeftInset(c);
    int right = RightInset(c);
    if (c->rectFallback) {
        SendMessageW(c->edit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                     MAKELPARAM(origLeft, origRight));
        ApplyRect(c, left, right);
    } else {
        SendMessageW(c->edit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                     MAKELPARAM(origLeft + left, origRight + right));
    }
    ForceEditorRedraw(c);
}

static void Reposition(EditorCtx* c) {
    HWND parent = GetParent(c->edit);
    if (!parent || !c->gutter) return;
    RECT cr;
    GetClientRect(c->edit, &cr);
    POINT p{0, 0};
    MapWindowPoints(c->edit, parent, &p, 1);
    RECT want = {p.x + c->fdW, p.y, p.x + c->fdW + c->gutterW, p.y + cr.bottom};
    bool visible = IsWindowVisible(c->gutter);
    if (visible && EqualRect(&want, &c->lastPlacement)) return;
    c->lastPlacement = want;
    SetWindowPos(c->gutter, HWND_TOP, want.left, want.top, want.right - want.left,
                 want.bottom - want.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    c->sigValid = false;
}

static void CaptureOriginals(EditorCtx* c) {
    if (c->captured) return;
    LONG_PTR st = GetWindowLongPtrW(c->edit, GWL_STYLE);
    if (!(st & WS_CLIPSIBLINGS)) {
        SetWindowLongPtrW(c->edit, GWL_STYLE, st | WS_CLIPSIBLINGS);
        c->addedClipSiblings = true;
    }
    c->origMargins = (DWORD)SendMessageW(c->edit, EM_GETMARGINS, 0, 0);
    c->captured = true;
}

static void ReleaseOrReapply(EditorCtx* c) {
    if (c->active || c->mmActive || c->pvActive || c->fdW) {
        ApplyInset(c);
        return;
    }
    if (!c->captured) return;
    SendMessageW(c->edit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                 MAKELPARAM(LOWORD(c->origMargins), HIWORD(c->origMargins)));
    if (c->rectFallback) ApplyRect(c, 0, 0);
    if (c->addedClipSiblings) {
        LONG_PTR st = GetWindowLongPtrW(c->edit, GWL_STYLE);
        SetWindowLongPtrW(c->edit, GWL_STYLE, st & ~(LONG_PTR)WS_CLIPSIBLINGS);
        c->addedClipSiblings = false;
    }
    ForceEditorRedraw(c);
    c->captured = false;
}

static void Activate(EditorCtx* c) {
    CaptureOriginals(c);
    c->active = true;
    c->textDirty = true;
    c->gutterW = 0;
    c->gutterKnown = false;
    c->totalLogical = 1;
    c->sigValid = false;
}

static void Deactivate(EditorCtx* c) {
    if (c->gutter) ShowWindow(c->gutter, SW_HIDE);
    bool was = c->active;
    c->active = false;
    c->gutterW = 0;
    c->lastPlacement = {};
    if (was && IsWindow(c->edit)) ReleaseOrReapply(c);
}

// Syntax Highlighting

enum SynClass : uint8_t {
    kcDefault,
    kcKeyword,
    kcType,
    kcString,
    kcComment,
    kcNumber,
    kcPreproc,
    kcConst,
    kcDeclKeyword,
    kcControl,
    kcModifier,
    kcPrimitive,
    kcClassName,
    kcInherit,
    kcMethodDecl,
    kcMethodCall,
    kcAnnotAt,
    kcAnnotName,
    kcThisSuper,
    kcEscape,
    kcTextBlock,
    kcCharLit,
    kcStringQuote,
    kcParam,
    kcDocTag,
    kcDocParam,
    kcDocRef,
    kcOperator,
    kcSeparator,
    kcKey,
    kcTag,
    kcAttribute,
    kcInvalid,
    kcAccessor,
    kcLibraryConst,
    kcProperty,
    kcEntity,
    kcPunctuation,
    kcSection,
    kcCount
};

static const WCHAR* const kSynClassKeys[kcCount] = {
    L"Default", L"Keyword", L"Type", L"String", L"Comment", L"Number",
    L"Preprocessor", L"Constant", L"DeclarationKeyword", L"ControlKeyword", L"Modifier",
    L"PrimitiveType", L"ClassName", L"InheritedClass", L"MethodDeclaration", L"MethodCall",
    L"AnnotationAt", L"AnnotationName", L"ThisSuper", L"Escape", L"TextBlock",
    L"CharLiteral", L"StringQuote", L"Parameter", L"DocTag", L"DocParam", L"DocRef",
    L"Operator", L"Separator", L"Key",
    L"Tag", L"Attribute", L"Invalid", L"Accessor", L"LibraryConstant", L"Property",
    L"Entity", L"Punctuation", L"Section",
};

static constexpr uint32_t kSynDarkDefaults[kcCount] = {
    0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF,
    0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF,
    0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF,
    0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF,
    0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF,
    0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF,
    0xFFFFFF, 0xFFFFFF, 0xFFFFFF,
};

static constexpr uint32_t kSynLightDefaults[kcCount] = {
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
    0x000000, 0x000000, 0x000000,
};

std::atomic<uint32_t> g_synDark[kcCount];
std::atomic<uint32_t> g_synLight[kcCount];


enum LangFlags {
    // [keep] generic-pass flags removed; each language has a dedicated tokenizer flag
    fJava = 1,
    fCpp = 2,
    fCSharp = 4,
    fJson = 8,
    fJs = 16,
    fTs = 32,
    fPython = 64,
    fXml = 128,
    fCss = 256,
    fHtml = 512,
    fRust = 1024,
    fGo = 2048,
    fC = 4096
};

struct LangCfg {
    const WCHAR* exts;
    int flags;
};  // [keep] kw/ty/cn word sets removed (tokenizers own their tables)

static void BuildSet(std::unordered_set<std::wstring_view>& s, const WCHAR* list) {
    const WCHAR* p = list;
    while (*p) {
        while (*p == L' ') p++;
        const WCHAR* q = p;
        while (*q && *q != L' ') q++;
        if (q > p) s.insert(std::wstring_view(p, (size_t)(q - p)));
        p = q;
    }
}

static std::vector<LangCfg> BuildLangs() {
    std::vector<LangCfg> v;
    v.push_back({L"h cpp cc cxx c++ hpp hh hxx h++ ino cu cuh", fCpp});
    v.push_back({L"c", fCpp | fC});
    v.push_back({L"java", fJava});
    v.push_back({L"cs csx", fCSharp});
    v.push_back({L"js jsx mjs cjs", fJs});
    v.push_back({L"ts tsx mts cts", fTs});
    v.push_back({L"py pyw pyi", fPython});
    v.push_back({L"json jsonc", fJson});
    v.push_back({L"xml xaml svg xsl xslt xsd wsdl rss opml plist csproj vbproj fsproj vcxproj "
                 L"props targets resx nuspec config drawio",
                 fXml});
    v.push_back({L"css", fCss});
    v.push_back({L"html htm xhtml", fHtml});
    v.push_back({L"rs", fRust});
    v.push_back({L"go", fGo});
    return v;
}

static std::vector<LangCfg>& Langs() {
    static std::vector<LangCfg> v = BuildLangs();
    return v;
}

static bool IsIdStart(WCHAR c) {
    return c == L'_' || c == L'$' ||
           (c < 128 ? ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) : iswalpha(c) != 0);
}
static bool IsIdPart(WCHAR c) {
    return IsIdStart(c) || (c >= L'0' && c <= L'9');
}
static bool IsDigitCh(WCHAR c) {
    return c >= L'0' && c <= L'9';
}

// Java Highlighting

struct JavaWords {
    std::unordered_set<std::wstring_view> decl, control, modifiers, primitive, literal, other;
};

static JavaWords BuildJavaWords() {
    JavaWords w;
    BuildSet(w.decl, L"class interface enum import package");
    BuildSet(w.control, L"assert break case catch continue default do else finally for if return "
                        L"switch synchronized throw try while");
    BuildSet(w.modifiers, L"public protected private abstract final native static strictfp transient "
                          L"volatile extends implements throws");
    BuildSet(w.primitive, L"boolean byte char short int float long double void");
    BuildSet(w.literal, L"true false null");
    BuildSet(w.other, L"new instanceof const goto");
    return w;
}

static const JavaWords& JavaWordList() {
    static JavaWords w = BuildJavaWords();
    return w;
}

static bool JwIs(const std::wstring_view& w, const WCHAR* s) {
    const size_t n = wcslen(s);
    return w.size() == n && wcsncmp(w.data(), s, n) == 0;
}

static bool JavaUpper(WCHAR c) {
    return c < 128 ? (c >= L'A' && c <= L'Z') : iswupper(c) != 0;
}

static void JavaDocTags(const std::wstring& t, size_t a, size_t b, std::vector<uint8_t>& cls) {
    auto paint = [&](size_t p, size_t q, uint8_t k) {
        if (q > b) q = b;
        for (; p < q; p++) cls[p] = k;
    };
    auto blank = [&](size_t p, size_t e) {
        while (p < e && (t[p] == L' ' || t[p] == L'\t')) p++;
        return p;
    };
    auto wordEnd = [&](size_t p, size_t e) {
        while (p < e && t[p] != L' ' && t[p] != L'\t' && t[p] != L'}') p++;
        return p;
    };
    for (size_t line = a; line < b;) {
        size_t e = line;
        while (e < b && t[e] != L'\r' && t[e] != L'\n') e++;
        size_t p = blank(line, e);
        if (p < e && t[p] == L'*') p = blank(p + 1, e);
        if (p < e && t[p] == L'@') {
            size_t q = p + 1;
            while (q < e && IsIdPart(t[q])) q++;
            const std::wstring_view name(t.data() + p + 1, q - p - 1);
            if (!name.empty()) {
                paint(p, q, kcDocTag);
                const size_t arg = blank(q, e);
                if (arg < e && t[arg] != L'@') {
                    const size_t end = wordEnd(arg, e);
                    if (JwIs(name, L"param")) {
                        paint(arg, end, kcDocParam);
                    } else if (JwIs(name, L"see") || JwIs(name, L"throws") ||
                               JwIs(name, L"exception") || JwIs(name, L"uses") ||
                               JwIs(name, L"provides")) {
                        paint(arg, end, kcDocRef);
                    }
                }
            }
        }
        for (size_t k = line; k + 2 < e; k++) {
            if (t[k] != L'{' || t[k + 1] != L'@') continue;
            size_t q = k + 2;
            while (q < e && IsIdPart(t[q])) q++;
            const std::wstring_view name(t.data() + k + 2, q - k - 2);
            if (name.empty()) continue;
            paint(k, k + 1, kcPunctuation);
            paint(k + 1, q, kcDocTag);
            size_t cb = q;
            while (cb < e && t[cb] != L'}') cb++;
            if (cb < e) paint(cb, cb + 1, kcPunctuation);
            size_t next = q;
            if (JwIs(name, L"link") || JwIs(name, L"linkplain") || JwIs(name, L"value") ||
                JwIs(name, L"inheritDoc")) {
                size_t r = q;
                while (r < e && (t[r] == L' ' || t[r] == L'\t')) r++;
                const size_t end = wordEnd(r, e);
                if (end > r) paint(r, end, kcDocRef);
                next = end;
            }
            k = next;
        }
        line = e + 1;
    }
}

static void TokenizeJava(const std::wstring& t, std::vector<uint8_t>& cls) {
    const size_t n = t.size();
    cls.assign(n, kcDefault);
    const JavaWords& W = JavaWordList();

    auto fill = [&](size_t a, size_t b, uint8_t k) {
        if (b > n) b = n;
        for (size_t q = a; q < b; q++) cls[q] = k;
    };
    auto skipWs = [&](size_t p) {
        while (p < n && (t[p] == L' ' || t[p] == L'\t' || t[p] == L'\r' || t[p] == L'\n')) p++;
        return p;
    };
    auto nextIs = [&](size_t p, WCHAR ch) {
        p = skipWs(p);
        return p < n && t[p] == ch;
    };
    auto nextWord = [&](size_t p, std::wstring_view& out) {
        p = skipWs(p);
        const size_t a = p;
        if (p < n && IsIdStart(t[p])) {
            size_t b = p + 1;
            while (b < n && IsIdPart(t[b])) b++;
            out = std::wstring_view(t.data() + a, b - a);
            return b;
        }
        return p;
    };
    auto escapeEnd = [&](size_t q, size_t lim) {
        size_t e = q + 1;
        if (e >= lim) return e;
        if (t[e] == L'u') {
            while (e < lim && t[e] == L'u') e++;
            for (int d = 0; d < 4 && e < lim && iswxdigit((wint_t)t[e]); d++) e++;
            return e;
        }
        if (t[e] >= L'0' && t[e] <= L'7') {
            for (int d = 0; d < 3 && e < lim && t[e] >= L'0' && t[e] <= L'7'; d++) e++;
            return e;
        }
        return e + 1;
    };

    size_t i = 0;
    WCHAR prevPunct = 0;
    bool prevTypeLike = false;
    bool prevModifier = false;
    bool prevDeclKw = false;
    bool prevNew = false;
    bool prevDot = false;
    bool pendingParams = false;
    bool pendingAnnot = false;
    int parenDepth = 0;
    int braceDepth = 0;
    int paramDepth = 0;
    int annotDepth = 0;
    int moduleDepth = 0;
    bool modulePending = false;
    bool inheritMode = false;
    bool importMode = false;
    bool recordDecl = false;
    int genDepth = 0;
    int ternDepth = 0;

    auto clear = [&] {
        prevPunct = 0;
        prevTypeLike = prevModifier = prevDeclKw = prevNew = prevDot = false;
    };
    auto opEdge = [](WCHAR ch) {
        return ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n' ||
               ch == L'(' || ch == L')' || ch == L';' || ch == L',';
    };
    auto spacedOp = [&](size_t p) {
        return (p == 0 || opEdge(t[p - 1])) && (p + 1 >= n || opEdge(t[p + 1]));
    };
    auto allCaps = [](const std::wstring_view& w) {
        bool any = false;
        for (const WCHAR c : w) {
            if (c >= L'A' && c <= L'Z') {
                any = true;
            } else if (!(c >= L'0' && c <= L'9') && c != L'_') {
                return false;
            }
        }
        return any;
    };
    auto genericAt = [&](size_t p) {
        size_t b = p;
        while (b > 0 && (t[b - 1] == L' ' || t[b - 1] == L'\t')) b--;
        if (b == 0 || !IsIdPart(t[b - 1])) return false;
        int d = 0;
        for (size_t q = p; q < n; q++) {
            const WCHAR d2 = t[q];
            if (d2 == L'\r' || d2 == L'\n' || d2 == L';' || d2 == L'{' || d2 == L'"' ||
                d2 == L'\'')
                return false;
            if (d2 == L'<') d++;
            else if (d2 == L'>' && !(q > p && (t[q - 1] == L'-' || t[q - 1] == L'='))) {
                d--;
                if (d == 0) return true;
            }
        }
        return false;
    };

    std::unordered_set<size_t> lambdaArrows;
    auto inCaseLabel = [&](size_t p) {
        for (size_t q = p; q > 0 && p - q < 200; q--) {
            const WCHAR d = t[q - 1];
            if (d == L';' || d == L'{' || d == L'}') return false;
            if (d == L'>' && q >= 2 && t[q - 2] == L'-') return false;
            if (d == L'e' && q >= 4 && t.compare(q - 4, 4, L"case") == 0 &&
                (q == 4 || !IsIdPart(t[q - 5])) && q < n && !IsIdPart(t[q]))
                return true;
        }
        return false;
    };
    auto lambdaParens = [&](size_t open) {
        int d = 0;
        for (size_t q = open; q < n && q < open + 300; q++) {
            const WCHAR d2 = t[q];
            if (d2 == L';' || d2 == L'{' || d2 == L'}') return false;
            if (d2 == L'(') d++;
            else if (d2 == L')' && --d == 0) {
                const size_t a = skipWs(q + 1);
                if (a + 1 < n && t[a] == L'-' && t[a + 1] == L'>' && !inCaseLabel(open)) {
                    lambdaArrows.insert(a);
                    return true;
                }
                return false;
            }
        }
        return false;
    };

    while (i < n) {
        const WCHAR c = t[i];
        if (c == L'\r' || c == L'\n' || c == L' ' || c == L'\t') {
            i++;
            continue;
        }

        if (c == L'/' && i + 1 < n && t[i + 1] == L'/') {
            size_t e = i;
            while (e < n && t[e] != L'\r' && t[e] != L'\n') e++;
            fill(i, e, kcComment);
            i = e;
            clear();
            continue;
        }
        if (c == L'/' && i + 1 < n && t[i + 1] == L'*') {
            const bool doc = i + 2 < n && t[i + 2] == L'*' && !(i + 3 < n && t[i + 3] == L'/');
            const size_t close = t.find(L"*/", i + 2);
            const size_t e = close == std::wstring::npos ? n : close + 2;
            fill(i, e, kcComment);
            if (doc) JavaDocTags(t, i + 3, close == std::wstring::npos ? n : close, cls);
            i = e;
            clear();
            continue;
        }

        if (c == L'@' && i + 1 < n && IsIdStart(t[i + 1])) {
            size_t e = i + 1;
            while (e < n && IsIdPart(t[e])) e++;
            if (JwIs(std::wstring_view(t.data() + i + 1, e - i - 1), L"interface")) {
                fill(i, e, kcDeclKeyword);
                clear();
                prevDeclKw = true;
                i = e;
                continue;
            }
            fill(i, i + 1, kcAnnotAt);
            fill(i + 1, e, kcAnnotName);
            size_t end = e;
            for (;;) {
                const size_t dot = skipWs(end);
                if (dot >= n || t[dot] != L'.') break;
                const size_t r = skipWs(dot + 1);
                if (r >= n || !IsIdStart(t[r])) break;
                size_t s = r + 1;
                while (s < n && IsIdPart(t[s])) s++;
                fill(r, s, kcAnnotName);
                end = s;
            }
            i = end;
            clear();
            pendingAnnot = nextIs(end, L'(');
            continue;
        }

        if (c == L'"' && i + 2 < n && t[i + 1] == L'"' && t[i + 2] == L'"') {
            size_t e = i + 3;
            bool closed = false;
            while (e < n) {
                if (t[e] == L'\\' && e + 1 < n) {
                    e += 2;
                    continue;
                }
                if (t[e] == L'"' && e + 2 < n && t[e + 1] == L'"' && t[e + 2] == L'"') {
                    e += 3;
                    closed = true;
                    break;
                }
                e++;
            }
            fill(i, e, kcTextBlock);
            fill(i, i + 3, kcStringQuote);
            if (closed) fill(e - 3, e, kcStringQuote);
            for (size_t q = i + 3; q + 1 < e;) {
                if (t[q] == L'\\') {
                    const size_t r = escapeEnd(q, e);
                    fill(q, r, kcEscape);
                    q = r;
                } else {
                    q++;
                }
            }
            i = e;
            clear();
            continue;
        }

        if (c == L'"') {
            size_t e = i + 1;
            while (e < n) {
                const WCHAR d = t[e];
                if (d == L'\\' && e + 1 < n && t[e + 1] != L'\r' && t[e + 1] != L'\n') {
                    e += 2;
                    continue;
                }
                if (d == L'"') {
                    e++;
                    break;
                }
                if (d == L'\r' || d == L'\n') break;
                e++;
            }
            fill(i, e, kcString);
            fill(i, i + 1, kcStringQuote);
            if (e > i + 1 && t[e - 1] == L'"') fill(e - 1, e, kcStringQuote);
            for (size_t q = i + 1; q + 1 < e;) {
                if (t[q] == L'\\') {
                    const size_t r = escapeEnd(q, e);
                    fill(q, r, kcEscape);
                    q = r;
                } else {
                    q++;
                }
            }
            i = e;
            clear();
            continue;
        }

        if (c == L'\'') {
            size_t e = i + 1;
            while (e < n) {
                const WCHAR d = t[e];
                if (d == L'\\' && e + 1 < n && t[e + 1] != L'\r' && t[e + 1] != L'\n') {
                    e += 2;
                    continue;
                }
                if (d == L'\'') {
                    e++;
                    break;
                }
                if (d == L'\r' || d == L'\n') break;
                e++;
            }
            fill(i, e, kcCharLit);
            fill(i, i + 1, kcStringQuote);
            if (e > i + 1 && t[e - 1] == L'\'') fill(e - 1, e, kcStringQuote);
            for (size_t q = i + 1; q + 1 < e;) {
                if (t[q] == L'\\') {
                    const size_t r = escapeEnd(q, e);
                    fill(q, r, kcEscape);
                    q = r;
                } else {
                    q++;
                }
            }
            i = e;
            clear();
            continue;
        }

        if (IsDigitCh(c) || (c == L'.' && i + 1 < n && IsDigitCh(t[i + 1]))) {
            const bool hex = c == L'0' && i + 1 < n && (t[i + 1] == L'x' || t[i + 1] == L'X');
            size_t e = i + 1;
            while (e < n) {
                const WCHAR d = t[e];
                if ((d < 128 && iswalnum(d)) || d == L'_' || (d >= 128 && iswalpha(d))) {
                    e++;
                    continue;
                }
                if (d == L'.' && !(e + 1 < n && t[e + 1] == L'.')) {
                    e++;
                    continue;
                }
                if (d == L'+' || d == L'-') {
                    const WCHAR p = t[e - 1];
                    if (p == L'e' || p == L'E' || (hex && (p == L'p' || p == L'P'))) {
                        e++;
                        continue;
                    }
                }
                break;
            }
            size_t suf = e;
            if (suf > i + 1) {
                const WCHAR d = t[suf - 1];
                const bool ok = hex ? (d == L'L' || d == L'l' || d == L'u' || d == L'U')
                                    : (d == L'L' || d == L'l' || d == L'f' || d == L'F' ||
                                       d == L'd' || d == L'D');
                if (ok) suf--;
            }
            fill(i, suf, kcNumber);
            if (suf < e) fill(suf, e, kcKeyword);
            i = e;
            clear();
            continue;
        }

        if (IsIdStart(c)) {
            size_t e = i + 1;
            while (e < n && IsIdPart(t[e])) e++;
            const std::wstring_view w(t.data() + i, e - i);
            const bool afterDot = prevDot;
            const WCHAR mark = prevPunct;
            const bool wasType = prevTypeLike;
            const bool wasMod = prevModifier;
            const bool wasDecl = prevDeclKw;
            const bool wasNew = prevNew;
            const bool wasRecord = recordDecl;
            clear();
            recordDecl = false;
            pendingParams = false;
            pendingAnnot = false;

            uint8_t k = kcDefault;
            bool typeLike = false;
            bool mod = false;
            bool declKw = false;
            bool isNew = false;

            if (!afterDot && JwIs(w, L"non") && e + 7 <= n && t[e] == L'-' &&
                wcsncmp(t.data() + e + 1, L"sealed", 6) == 0 &&
                (e + 7 == n || !IsIdPart(t[e + 7]))) {
                fill(i, e + 7, kcModifier);
                mod = true;
                i = e + 7;
                prevModifier = mod;
                continue;
            }

            if (JwIs(w, L"class") && afterDot) {
                k = kcThisSuper;
            } else if (W.decl.count(w)) {
                k = kcDeclKeyword;
                declKw = JwIs(w, L"class") || JwIs(w, L"interface") || JwIs(w, L"enum");
                if (JwIs(w, L"import") || JwIs(w, L"package")) importMode = true;
            } else if (W.control.count(w)) {
                k = kcControl;
            } else if (W.modifiers.count(w)) {
                k = kcModifier;
                mod = true;
                if (JwIs(w, L"extends") || JwIs(w, L"implements")) inheritMode = true;
            } else if (W.primitive.count(w)) {
                k = kcPrimitive;
                typeLike = true;
            } else if (W.literal.count(w)) {
                k = kcConst;
            } else if (W.other.count(w)) {
                k = kcKeyword;
                isNew = JwIs(w, L"new");
            } else if (JwIs(w, L"this") || JwIs(w, L"super")) {
                k = kcThisSuper;
            } else if (JwIs(w, L"record")) {
                std::wstring_view nw;
                nextWord(e, nw);
                if (!afterDot && !nw.empty() && JavaUpper(nw[0])) {
                    k = kcDeclKeyword;
                    declKw = true;
                }
            } else if (JwIs(w, L"sealed")) {
                std::wstring_view nw;
                nextWord(e, nw);
                if (!afterDot && (JwIs(nw, L"class") || JwIs(nw, L"interface") ||
                                  JwIs(nw, L"enum") || JwIs(nw, L"record") ||
                                  JwIs(nw, L"abstract") || JwIs(nw, L"final") ||
                                  JwIs(nw, L"static") || JwIs(nw, L"public") ||
                                  JwIs(nw, L"protected") || JwIs(nw, L"private") ||
                                  JwIs(nw, L"strictfp"))) {
                    k = kcModifier;
                    mod = true;
                }
            } else if (JwIs(w, L"permits")) {
                std::wstring_view nw;
                nextWord(e, nw);
                if (!afterDot && !nw.empty() && JavaUpper(nw[0])) {
                    k = kcModifier;
                    mod = true;
                    inheritMode = true;
                }
            } else if (JwIs(w, L"yield")) {
                const size_t q = skipWs(e);
                const bool plain = q < n && (t[q] == L'(' || t[q] == L'.' || t[q] == L'=' ||
                                             t[q] == L';' || t[q] == L')' || t[q] == L',' ||
                                             t[q] == L':');
                if (!afterDot && !plain) k = kcControl;
            } else if (JwIs(w, L"var")) {
                std::wstring_view nw;
                const size_t nb = nextWord(e, nw);
                const size_t q = skipWs(nb);
                if (!afterDot && !nw.empty() && q < n &&
                    (t[q] == L'=' || t[q] == L';' || t[q] == L',' || t[q] == L')' ||
                     t[q] == L':' || t[q] == L'[')) {
                    k = kcPrimitive;
                    typeLike = true;
                }
            } else if (JwIs(w, L"module")) {
                std::wstring_view nw;
                nextWord(e, nw);
                if (!afterDot && !nw.empty()) {
                    k = kcDeclKeyword;
                    modulePending = true;
                }
            } else if (JwIs(w, L"open")) {
                std::wstring_view nw;
                nextWord(e, nw);
                if (!afterDot && JwIs(nw, L"module")) {
                    k = kcModifier;
                    mod = true;
                }
            } else if (moduleDepth > 0 &&
                       (JwIs(w, L"requires") || JwIs(w, L"exports") || JwIs(w, L"opens") ||
                        JwIs(w, L"uses") || JwIs(w, L"provides") || JwIs(w, L"to") ||
                        JwIs(w, L"with") || JwIs(w, L"transitive"))) {
                k = kcDeclKeyword;
            } else if (JwIs(w, L"when")) {
                const size_t q = skipWs(e);
                const bool plain = q < n && (t[q] == L'(' || t[q] == L'.' || t[q] == L'=' ||
                                             t[q] == L';' || t[q] == L')' || t[q] == L',');
                if (!afterDot && !plain) k = kcControl;
            }

            if (k == kcDefault) {
                const size_t q = skipWs(e);
                const bool nextParen = q < n && t[q] == L'(';
                const bool paramEnd = q < n && (t[q] == L')' || t[q] == L',' || t[q] == L'[');
                if (wasDecl) {
                    k = kcClassName;
                    if (wasRecord && nextIs(e, L'(')) pendingParams = true;
                } else if (!afterDot && q + 1 < n && t[q] == L'-' && t[q + 1] == L'>' && !inCaseLabel(i)) {
                    k = kcParam;
                    lambdaArrows.insert(q);
                } else if (paramDepth > 0 && paramEnd) {
                    k = JavaUpper(w[0]) ? kcMethodCall : kcParam;
                } else if (annotDepth > 0 && q < n && t[q] == L'=') {
                    k = kcParam;
                } else if (inheritMode) {
                    k = genDepth > 0 ? kcType : kcInherit;
                    typeLike = true;
                } else if (nextParen) {
                    if (afterDot) {
                        k = kcMethodCall;
                    } else if (wasType || wasMod) {
                        k = kcMethodDecl;
                        pendingParams = true;
                    } else if (wasNew) {
                        k = kcType;
                        typeLike = true;
                    } else if (JavaUpper(w[0]) &&
                               (mark == 0 || mark == L'{' || mark == L'}' || mark == L';' ||
                                mark == L'(' || mark == L')')) {
                        k = kcMethodDecl;
                        pendingParams = true;
                    } else {
                        k = kcMethodCall;
                    }
                } else if (importMode && q < n && t[q] == L';') {
                    k = kcClassName;
                } else if (afterDot && allCaps(w)) {
                    k = kcLibraryConst;
                } else if (allCaps(w)) {
                    k = kcClassName;
                } else if (JavaUpper(w[0])) {
                    k = kcType;
                    typeLike = true;
                }
            }

            if (k != kcDefault) fill(i, e, k);
            i = e;
            prevTypeLike = typeLike;
            prevModifier = mod;
            prevDeclKw = declKw;
            prevNew = isNew;
            recordDecl = k == kcDeclKeyword && JwIs(w, L"record");
            if ((k == kcDeclKeyword || k == kcControl || k == kcModifier ||
                 k == kcPrimitive || k == kcConst || k == kcThisSuper || k == kcKeyword) &&
                !(JwIs(w, L"extends") || JwIs(w, L"implements") || JwIs(w, L"permits")))
                inheritMode = false;
            continue;
        }

        if (c == L'(') {
            inheritMode = false;
            parenDepth++;
            if (pendingParams) {
                paramDepth = parenDepth;
                pendingParams = false;
            } else if (paramDepth == 0 && lambdaParens(i)) {
                paramDepth = parenDepth;
            }
            if (pendingAnnot) {
                annotDepth = parenDepth;
                pendingAnnot = false;
            }
            clear();
            prevPunct = L'(';
            i++;
            continue;
        }
        if (c == L')') {
            if (paramDepth == parenDepth) paramDepth = 0;
            if (annotDepth == parenDepth) annotDepth = 0;
            if (parenDepth > 0) parenDepth--;
            clear();
            prevPunct = L')';
            i++;
            continue;
        }
        if (c == L'{') {
            braceDepth++;
            if (modulePending) {
                moduleDepth = braceDepth;
                modulePending = false;
            }
            inheritMode = false;
            clear();
            prevPunct = L'{';
            i++;
            continue;
        }
        if (c == L'}') {
            if (moduleDepth == braceDepth) moduleDepth = 0;
            if (braceDepth > 0) braceDepth--;
            inheritMode = false;
            clear();
            prevPunct = L'}';
            i++;
            continue;
        }
        if (c == L';') {
            inheritMode = false;
            importMode = false;
            modulePending = false;
            clear();
            prevPunct = L';';
            i++;
            continue;
        }
        if (c == L'.') {
            fill(i, i + 1, kcAccessor);
            clear();
            prevDot = true;
            i++;
            continue;
        }
        if (c == L'[') {
            if (paramDepth > 0) fill(i, i + 1, kcConst);
            clear();
            prevPunct = c;
            i++;
            continue;
        }
        if (c == L':' && ternDepth > 0) {
            fill(i, i + 1, kcOperator);
            ternDepth--;
            clear();
            prevPunct = c;
            i++;
            continue;
        }
        if (c == L'<' && (genDepth > 0 || genericAt(i))) {
            fill(i, i + 1, kcPunctuation);
            genDepth++;
            clear();
            prevPunct = c;
            prevTypeLike = true;
            i++;
            continue;
        }
        if (c == L'>' && genDepth > 0) {
            fill(i, i + 1, kcPunctuation);
            genDepth--;
            clear();
            prevPunct = c;
            prevTypeLike = true;
            i++;
            continue;
        }
        {
            const WCHAR d1 = i + 1 < n ? t[i + 1] : 0;
            size_t len = 0, skip = 0;
            switch (c) {
            case L'=': len = d1 == L'=' ? 2 : 1; break;
            case L'!': len = d1 == L'=' ? 2 : 1; break;
            case L'<':
                if (d1 == L'=') len = 2;
                else if (d1 == L'<') {
                    skip = 2;
                    while (i + skip < n && t[i + skip] == L'<') skip++;
                    if (i + skip < n && t[i + skip] == L'=') skip++;
                }
                break;
            case L'>':
                if (d1 == L'=') len = 2;
                else if (d1 == L'>') {
                    skip = 2;
                    while (i + skip < n && t[i + skip] == L'>') skip++;
                    if (i + skip < n && t[i + skip] == L'=') skip++;
                }
                break;
            case L'+': len = (d1 == L'+' || d1 == L'=') ? 2 : 1; break;
            case L'-': len = (d1 == L'-' || d1 == L'=' || d1 == L'>') ? 2 : 1; break;
            case L'*': case L'/': case L'%': case L'&': case L'|': case L'^':
                len = (d1 == L'=' || ((c == L'&' || c == L'|') && d1 == c)) ? 2 : 1;
                break;
            case L'?':
                len = 1;
                if (genDepth == 0) ternDepth++;
                break;
            case L'~': len = 1; break;
            default: break;
            }
            if (skip > 0) {
                clear();
                prevPunct = c;
                i += skip;
                continue;
            }
            if (len == 0 && (c == L'<' || c == L'>') && spacedOp(i)) len = 1;
            if (len > 0) {
                fill(i, i + len, (c == L'-' && d1 == L'>' && lambdaArrows.count(i)) ? kcKeyword : kcOperator);
                clear();
                prevPunct = c;
                i += len;
                continue;
            }
        }
        if (c == L'>' || c == L']') {
            if (c == L'>' && !nextIs(i + 1, L',')) inheritMode = false;
            if (c == L']' && paramDepth > 0) fill(i, i + 1, kcConst);
            clear();
            prevTypeLike = true;
            prevPunct = c;
            i++;
            continue;
        }
        clear();
        prevPunct = c;
        i++;
    }
}

// C / C++ Highlighting

enum CppWordKind : uint8_t {
    cwNone, cwControl, cwDecl, cwTypename, cwModifier, cwPrimitive, cwType, cwLiteral,
    cwNull, cwSizeof, cwLibConst, cwOpword, cwMisc, cwThis
};

struct CppWords {
    std::unordered_set<std::wstring_view> control, decl, modifier, primitive, type, literal,
        opword, misc, libConst;
    std::unordered_map<std::wstring_view, uint8_t> kind;
};

static CppWords BuildCppWords() {
    CppWords w;
    BuildSet(w.control, L"break case catch continue default do else for goto if return switch "
                        L"throw try while co_await co_return co_yield new delete using operator");
    BuildSet(w.decl, L"class struct enum union concept");
    BuildSet(w.modifier, L"static extern register thread_local _Thread_local constexpr consteval "
                         L"constinit inline restrict __restrict __restrict__ _Noreturn noreturn "
                         L"const volatile _Atomic export friend explicit virtual mutable typename "
                         L"final override noexcept public private protected");
    BuildSet(w.primitive, L"asm __asm__ auto bool _Bool char _Complex double float _Imaginary int "
                          L"long short signed unsigned void");
    BuildSet(w.type, L"wchar_t char8_t char16_t char32_t size_t ssize_t ptrdiff_t intptr_t "
                     L"uintptr_t int8_t int16_t int32_t int64_t uint8_t uint16_t uint32_t uint64_t "
                     L"string wstring string_view vector map set unordered_map unordered_set list "
                     L"deque array pair tuple optional variant unique_ptr shared_ptr weak_ptr "
                     L"function __int8 __int16 __int32 __int64 BOOL BOOLEAN BYTE CHAR DWORD DWORD32 "
                     L"DWORD64 DWORD_PTR FLOAT HANDLE HINSTANCE HKEY HKL HMODULE HRESULT HWND INT "
                     L"INT8 INT16 INT32 INT64 LANGID LCID LONG LONGLONG LONG_PTR LPARAM LPCSTR "
                     L"LPCWSTR LPSTR LPVOID LPWSTR LRESULT PSTR PVOID QWORD SHORT SIZE_T SSIZE_T "
                     L"TCHAR UCHAR UINT UINT8 UINT16 UINT32 UINT64 ULONG ULONGLONG ULONG_PTR USHORT "
                     L"VOID WCHAR WINAPI WORD WPARAM");
    BuildSet(w.literal, L"true false nullptr");
    BuildSet(w.libConst, L"TRUE FALSE NULL __func__ __FILE__ __FUNCTION__ __LINE__");
    BuildSet(w.opword, L"sizeof alignof _Alignof _Countof _Generic static_assert _Static_assert "
                       L"const_cast dynamic_cast static_cast reinterpret_cast and and_eq bitand "
                       L"bitor compl not not_eq or or_eq xor xor_eq");
    BuildSet(w.misc, L"namespace template typedef typeid alignas _Alignas __declspec __attribute__");
    w.kind.emplace(std::wstring_view(L"typename"), (uint8_t)cwTypename);
    w.kind.emplace(std::wstring_view(L"NULL"), (uint8_t)cwNull);
    w.kind.emplace(std::wstring_view(L"sizeof"), (uint8_t)cwSizeof);
    w.kind.emplace(std::wstring_view(L"alignof"), (uint8_t)cwSizeof);
    w.kind.emplace(std::wstring_view(L"this"), (uint8_t)cwThis);
    auto putKind = [&](const std::unordered_set<std::wstring_view>& src, uint8_t k) {
        for (const std::wstring_view& s : src) w.kind.emplace(s, k);
    };
    putKind(w.control, (uint8_t)cwControl);
    putKind(w.decl, (uint8_t)cwDecl);
    putKind(w.modifier, (uint8_t)cwModifier);
    putKind(w.primitive, (uint8_t)cwPrimitive);
    putKind(w.type, (uint8_t)cwType);
    putKind(w.literal, (uint8_t)cwLiteral);
    putKind(w.libConst, (uint8_t)cwLibConst);
    putKind(w.opword, (uint8_t)cwOpword);
    putKind(w.misc, (uint8_t)cwMisc);
    return w;
}

static const CppWords& CppWordList() {
    static CppWords w = BuildCppWords();
    return w;
}

static bool SameWord(const std::wstring_view& a, const std::wstring_view& b) {
    return a.size() == b.size() && (a.empty() || wcsncmp(a.data(), b.data(), a.size()) == 0);
}

static void TokenizeCpp(const std::wstring& t, std::vector<uint8_t>& cls, bool cMode = false) {
    const size_t n = t.size();
    cls.assign(n, kcDefault);
    const CppWords& W = CppWordList();

    auto fill = [&](size_t a, size_t b, uint8_t k) {
        if (b > n) b = n;
        for (size_t q = a; q < b; q++) cls[q] = k;
    };
    auto skipWs = [&](size_t p) {
        while (p < n && (t[p] == L' ' || t[p] == L'\t' || t[p] == L'\r' || t[p] == L'\n')) p++;
        return p;
    };
    auto escapeEnd = [&](size_t q, size_t lim) {
        size_t e = q + 1;
        if (e >= lim) return e;
        if (t[e] == L'x' || t[e] == L'X') {
            e++;
            while (e < lim && iswxdigit((wint_t)t[e])) e++;
            return e;
        }
        if (t[e] == L'u' || t[e] == L'U') {
            const int max = t[e] == L'U' ? 8 : 4;
            e++;
            for (int d = 0; d < max && e < lim && iswxdigit((wint_t)t[e]); d++) e++;
            return e;
        }
        if (t[e] >= L'0' && t[e] <= L'7') {
            for (int d = 0; d < 3 && e < lim && t[e] >= L'0' && t[e] <= L'7'; d++) e++;
            return e;
        }
        return e + 1;
    };

    size_t i = 0;
    bool lineStart = true;
    bool prevTypeLike = false;
    bool prevModifier = false;
    bool prevDeclKw = false;
    bool prevOperatorKw = false;
    bool prevTemplateKw = false;
    bool prevDot = false;
    bool prevColonColon = false;
    bool pendingParams = false;
    int parenDepth = 0;
    int paramDepth = 0;
    int braceDepth = 0;
    int enumDepth = 0;
    int ternDepth = 0;
    bool enumPending = false;
    bool typedefDecl = false;
    bool afterBrace = false;
    bool classHead = false;
    bool inBaseList = false;
    bool accessSpec = false;
    int genDepth = 0;
    bool ctorInit = false;
    bool prevNamespace = false;
    std::wstring_view qualifier;

    auto reset = [&] {
        prevTypeLike = prevModifier = prevDeclKw = false;
        prevOperatorKw = prevTemplateKw = false;
        prevDot = prevColonColon = false;
    };
    auto opEdge = [](WCHAR ch) {
        return ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n' ||
               ch == L'(' || ch == L')' || ch == L';' || ch == L',';
    };
    auto spacedOp = [&](size_t p, size_t len) {
        return (p == 0 || opEdge(t[p - 1])) && (p + len >= n || opEdge(t[p + len]));
    };
    auto genericAt = [&](size_t p) {
        size_t b = p;
        while (b > 0 && (t[b - 1] == L' ' || t[b - 1] == L'\t')) b--;
        if (b == 0 || !IsIdPart(t[b - 1])) return false;
        int d = 0;
        for (size_t q = p; q < n; q++) {
            const WCHAR d2 = t[q];
            if (d2 == L'\r' || d2 == L'\n' || d2 == L';' || d2 == L'{' || d2 == L'"' ||
                d2 == L'\'')
                return false;
            if (d2 == L'<') d++;
            else if (d2 == L'>' && !(q > p && (t[q - 1] == L'-' || t[q - 1] == L'='))) {
                d--;
                if (d == 0) return true;
            }
        }
        return false;
    };

    while (i < n) {
        const WCHAR c = t[i];
        if (c == L'\r' || c == L'\n') {
            i++;
            lineStart = true;
            continue;
        }
        if (c == L' ' || c == L'\t') {
            i++;
            continue;
        }
        const bool atStart = lineStart;
        lineStart = false;

        if (c == L'/' && i + 1 < n && t[i + 1] == L'/') {
            size_t e = i;
            while (e < n && t[e] != L'\r' && t[e] != L'\n') e++;
            fill(i, e, kcComment);
            i = e;
            reset();
            continue;
        }
        if (c == L'/' && i + 1 < n && t[i + 1] == L'*') {
            size_t e = t.find(L"*/", i + 2);
            e = (e == std::wstring::npos) ? n : e + 2;
            fill(i, e, kcComment);
            i = e;
            reset();
            continue;
        }

        if (c == L'#' && atStart) {
            size_t e = i + 1;
            while (e < n && (t[e] == L' ' || t[e] == L'\t')) e++;
            const size_t ws = e;
            while (e < n && IsIdPart(t[e])) e++;
            fill(i, e, kcPreproc);
            if (t.compare(ws, e - ws, L"include") == 0) {
                size_t p = e;
                while (p < n && (t[p] == L' ' || t[p] == L'\t')) p++;
                if (p < n && t[p] == L'<') {
                    size_t q = p;
                    while (q < n && t[q] != L'>' && t[q] != L'\r' && t[q] != L'\n') q++;
                    if (q < n && t[q] == L'>') {
                        fill(p, q + 1, kcString);
                        fill(p, p + 1, kcPunctuation);
                        fill(q, q + 1, kcPunctuation);
                        e = q + 1;
                    }
                }
            }
            if (t.compare(ws, e - ws, L"define") == 0) {
                size_t p = e;
                while (p < n && (t[p] == L' ' || t[p] == L'\t')) p++;
                const size_t ms = p;
                while (p < n && IsIdPart(t[p])) p++;
                if (p > ms) {
                    const bool fn = p < n && t[p] == L'(';
                    fill(ms, p, fn ? kcMethodDecl : kcClassName);
                    e = p;
                    if (fn) {
                        size_t q = p + 1;
                        while (q < n && t[q] != L')' && t[q] != L'\r' && t[q] != L'\n') {
                            if (IsIdStart(t[q])) {
                                size_t r = q + 1;
                                while (r < n && IsIdPart(t[r])) r++;
                                fill(q, r, kcParam);
                                q = r;
                            } else {
                                q++;
                            }
                        }
                        if (q < n && t[q] == L')') e = q + 1;
                    }
                }
            }
            i = e;
            reset();
            continue;
        }

        {
            size_t sp = i;
            if ((c == L'L' || c == L'u' || c == L'U' || c == L'R') && i + 1 < n) {
                size_t q = i + 1;
                if (c == L'u' && q < n && t[q] == L'8') q++;
                if (q < n && (t[q] == L'"' || t[q] == L'\'')) sp = q;
            }
            if (t[sp] == L'"' || t[sp] == L'\'') {
                const WCHAR quote = t[sp];
                size_t e;
                bool raw = false;
                if (quote == L'"' && sp > i && t[sp - 1] == L'R' && sp + 1 < n &&
                    t[sp + 1] == L'(') {
                    const size_t close = t.find(L")\"", sp + 2);
                    e = close == std::wstring::npos ? n : close + 2;
                    raw = true;
                } else {
                    e = sp + 1;
                    while (e < n) {
                        const WCHAR d = t[e];
                        if (d == L'\\' && e + 1 < n && t[e + 1] != L'\r' && t[e + 1] != L'\n') {
                            e += 2;
                            continue;
                        }
                        if (d == quote) {
                            e++;
                            break;
                        }
                        if (d == L'\r' || d == L'\n') break;
                        e++;
                    }
                }
                fill(i, e, quote == L'\'' ? kcCharLit : kcString);
                if (sp > i) fill(i, sp, kcPrimitive);
                fill(sp, sp + 1, kcStringQuote);
                if (e > sp + 1 && t[e - 1] == quote) fill(e - 1, e, kcStringQuote);
                if (!raw) {
                    for (size_t q = sp + 1; q + 1 < e;) {
                        if (t[q] == L'\\') {
                            const size_t r = escapeEnd(q, e);
                            fill(q, r, kcEscape);
                            q = r;
                        } else {
                            q++;
                        }
                    }
                    if (quote == L'"') {
                        for (size_t q = sp + 1; q + 1 < e;) {
                            if (t[q] != L'%') {
                                q++;
                                continue;
                            }
                            size_t r = q + 1;
                            if (r < e && t[r] == L'%') {
                                fill(q, r + 1, kcEntity);
                                q = r + 1;
                                continue;
                            }
                            while (r < e && (t[r] == L'-' || t[r] == L'+' || t[r] == L'#' ||
                                             t[r] == L'0' || t[r] == L' ' || t[r] == L'.' ||
                                             t[r] == L'*' || (t[r] >= L'1' && t[r] <= L'9'))) r++;
                            while (r < e && (t[r] == L'h' || t[r] == L'l' || t[r] == L'L' ||
                                             t[r] == L'z' || t[r] == L'j' || t[r] == L't')) r++;
                            if (r < e && iswalpha((wint_t)t[r])) {
                                r++;
                                fill(q, r, kcEntity);
                                q = r;
                            } else {
                                q++;
                            }
                        }
                    }
                }
                i = e;
                reset();
                continue;
            }
        }

        if (IsDigitCh(c) || (c == L'.' && i + 1 < n && IsDigitCh(t[i + 1]))) {
            const bool hex = c == L'0' && i + 1 < n && (t[i + 1] == L'x' || t[i + 1] == L'X');
            size_t e = i + 1;
            while (e < n) {
                const WCHAR d = t[e];
                if ((d < 128 && iswalnum(d)) || d == L'_' || (d >= 128 && iswalpha(d))) {
                    e++;
                    continue;
                }
                if (d == L'.' && !(e + 1 < n && t[e + 1] == L'.')) {
                    e++;
                    continue;
                }
                if (d == L'\'' && e + 1 < n && IsIdPart(t[e + 1])) {
                    e++;
                    continue;
                }
                if (d == L'+' || d == L'-') {
                    const WCHAR p = t[e - 1];
                    if (p == L'e' || p == L'E' || (hex && (p == L'p' || p == L'P'))) {
                        e++;
                        continue;
                    }
                }
                break;
            }
            size_t suf = e;
            while (suf > i + 1) {
                const WCHAR d = t[suf - 1];
                const bool ok = d == L'u' || d == L'U' || d == L'l' || d == L'L' ||
                                d == L'z' || d == L'Z' || (!hex && (d == L'f' || d == L'F'));
                if (!ok) break;
                suf--;
            }
            fill(i, suf, kcNumber);
            if (suf < e) fill(suf, e, kcEntity);
            i = e;
            reset();
            continue;
        }

        if (IsIdStart(c)) {
            size_t e = i + 1;
            while (e < n && IsIdPart(t[e])) e++;
            const std::wstring_view w(t.data() + i, e - i);
            const bool afterDot = prevDot;
            const bool afterColon = prevColonColon;
            const bool wasType = prevTypeLike;
            const bool wasMod = prevModifier;
            const bool wasDecl = prevDeclKw;
            reset();

            uint8_t k = kcDefault;
            bool typeLike = false;
            bool mod = false;
            bool declKw = false;

            const bool braceClosed = afterBrace;
            afterBrace = false;
            uint8_t wk = cwNone;
            if (!afterDot) {
                auto it = W.kind.find(w);
                if (it != W.kind.end()) wk = it->second;
            }
            if (prevNamespace) {
                k = kcClassName;
                typeLike = true;
            } else if (enumDepth > 0 && braceDepth == enumDepth) {
                k = kcClassName;
            } else if (typedefDecl && braceClosed) {
                k = kcClassName;
                typedefDecl = false;
            } else if (afterDot) {
            } else if (wk == cwControl) {
                k = kcControl;
            } else if (wk == cwDecl) {
                k = kcDeclKeyword;
                declKw = true;
                if (JwIs(w, L"enum")) enumPending = true;
                if (JwIs(w, L"class") || JwIs(w, L"struct")) classHead = true;
            } else if (wk == cwTypename) {
                k = kcPrimitive;
                typeLike = true;
            } else if (wk == cwModifier) {
                k = kcModifier;
                mod = true;
            } else if (wk == cwPrimitive) {
                k = kcPrimitive;
                typeLike = true;
            } else if (afterColon && SameWord(qualifier, L"std")) {
            } else if (wk == cwType) {
                k = kcType;
                typeLike = true;
            } else if (inBaseList) {
                k = kcInherit;
                typeLike = true;
            } else if (wk == cwLiteral || wk == cwNull) {
                k = kcConst;
            } else if (wk == cwSizeof) {
                k = kcKeyword;
            } else if (wk == cwLibConst) {
                k = kcLibraryConst;
            } else if (wk == cwOpword) {
                k = kcOperator;
            } else if (wk == cwMisc) {
                k = kcKeyword;
                if (JwIs(w, L"typedef")) typedefDecl = true;
            } else if (wk == cwThis && !cMode) {
                k = kcThisSuper;
            }

            if (k == kcDefault) {
                const size_t q = skipWs(e);
                const bool nextParen = q < n && t[q] == L'(';
                const bool paramEnd = q < n && (t[q] == L')' || t[q] == L',' ||
                                                t[q] == L'[' || t[q] == L'=');
                if (wasDecl) {
                    if (q < n && (t[q] == L'{' || t[q] == L';' || t[q] == L':'))
                        k = kcClassName;
                } else if (typedefDecl && q < n && t[q] == L';') {
                    k = kcClassName;
                    typedefDecl = false;
                } else if (paramDepth > 0 && parenDepth == paramDepth && paramEnd) {
                    k = kcParam;
                } else if (nextParen) {
                    if (afterDot) {
                        k = kcMethodCall;
                    } else if (afterColon) {
                        if (wasType || SameWord(w, qualifier)) {
                            k = kcMethodDecl;
                            pendingParams = true;
                        } else {
                            k = kcMethodCall;
                        }
                    } else if (wasType || wasMod) {
                        k = kcMethodDecl;
                        pendingParams = true;
                    } else {
                        k = kcMethodCall;
                    }
                } else if (wasType) {
                    typeLike = true;
                }
            }

            if (ctorInit && k == kcMethodCall) k = kcDefault;
            if (k != kcDefault) fill(i, e, k);
            i = e;
            prevTypeLike = typeLike;
            prevModifier = mod;
            prevDeclKw = declKw;
            prevOperatorKw = JwIs(w, L"operator");
            prevTemplateKw = JwIs(w, L"template");
            prevNamespace = JwIs(w, L"namespace");
            accessSpec = JwIs(w, L"public") || JwIs(w, L"private") ||
                         JwIs(w, L"protected");
            qualifier = w;
            continue;
        }

        if (c == L'(') {
            parenDepth++;
            if (pendingParams) {
                paramDepth = parenDepth;
                pendingParams = false;
            }
            reset();
            i++;
            continue;
        }
        if (c == L')') {
            if (paramDepth == parenDepth) paramDepth = 0;
            if (parenDepth > 0) parenDepth--;
            if (parenDepth == 0 && ternDepth == 0) {
                const size_t q2 = skipWs(i + 1);
                if (q2 < n && t[q2] == L':' && (q2 + 1 >= n || t[q2 + 1] != L':'))
                    ctorInit = true;
            }
            reset();
            i++;
            continue;
        }
        if (c == L'{') {
            braceDepth++;
            afterBrace = false;
            inBaseList = false;
            classHead = false;
            ctorInit = false;
            if (enumPending) {
                enumDepth = braceDepth;
                enumPending = false;
            }
            paramDepth = 0;
            pendingParams = false;
            ternDepth = 0;
            reset();
            i++;
            continue;
        }
        if (c == L'}' || c == L';') {
            inBaseList = false;
            classHead = false;
            ctorInit = false;
            if (c == L'}') {
                if (enumDepth == braceDepth) enumDepth = 0;
                if (braceDepth > 0) braceDepth--;
                afterBrace = true;
            } else {
                enumPending = false;
                afterBrace = false;
            }
            paramDepth = 0;
            pendingParams = false;
            ternDepth = 0;
            reset();
            i++;
            continue;
        }
        if (c == L'.') {
            if (i + 2 < n && t[i + 1] == L'.' && t[i + 2] == L'.') {
                fill(i, i + 3, kcOperator);
                reset();
                i += 3;
                continue;
            }
            fill(i, i + 1, kcAccessor);
            reset();
            prevDot = true;
            i++;
            continue;
        }
        if (c == L'-' && i + 1 < n && t[i + 1] == L'>') {
            fill(i, i + 2, kcAccessor);
            reset();
            prevDot = true;
            i += 2;
            continue;
        }
        if (c == L'~' && i + 1 < n && IsIdStart(t[i + 1])) {
            size_t e = i + 2;
            while (e < n && IsIdPart(t[e])) e++;
            if (e < n && t[e] == L'(') {
                fill(i, e, kcMethodDecl);
                pendingParams = true;
                reset();
                i = e;
                continue;
            }
        }
        if (c == L':' && i + 1 < n && t[i + 1] == L':') {
            const bool wasType = prevTypeLike || prevModifier;
            fill(i, i + 2, kcAccessor);
            reset();
            prevColonColon = true;
            prevTypeLike = wasType;
            i += 2;
            continue;
        }
        if (c == L':' && classHead) {
            inBaseList = true;
            classHead = false;
            reset();
            i++;
            continue;
        }
        if (c == L'?') {
            const size_t len = (i + 1 < n && t[i + 1] == L'?') ? 2 : 1;
            fill(i, i + len, kcOperator);
            ternDepth++;
            reset();
            i += len;
            continue;
        }
        if (c == L':') {
            if (ternDepth > 0) {
                fill(i, i + 1, kcOperator);
                ternDepth--;
                ctorInit = false;
            } else if (accessSpec) {
                fill(i, i + 1, kcSection);
            }
            accessSpec = false;
            reset();
            i++;
            continue;
        }

        if (c == L'<' && (genDepth > 0 || genericAt(i))) {
            fill(i, i + 1, kcPunctuation);
            genDepth++;
            reset();
            i++;
            continue;
        }
        if (c == L'>' && genDepth > 0) {
            fill(i, i + 1, kcPunctuation);
            genDepth--;
            reset();
            i++;
            continue;
        }

        {
            const WCHAR d1 = i + 1 < n ? t[i + 1] : 0;
            const WCHAR d2 = i + 2 < n ? t[i + 2] : 0;
            size_t len = 0;
            bool skip = false;
            switch (c) {
            case L'=': len = d1 == L'=' ? 2 : 1; break;
            case L'!': len = d1 == L'=' ? 2 : 1; break;
            case L'<':
                if (d1 == L'=' && d2 == L'>') len = 3;
                else if (d1 == L'=') len = 2;
                else if (d1 == L'<' && d2 == L'=') len = 3;
                else if (d1 == L'<' && !prevTemplateKw) len = 2;
                break;
            case L'>':
                if (d1 == L'=') len = 2;
                else if (d1 == L'>' && d2 == L'=') len = 3;
                else if (d1 == L'>') {
                    if (spacedOp(i, 2)) len = 2;
                    else skip = true;
                }
                break;
            case L'+': len = (d1 == L'+' || d1 == L'=') ? 2 : 1; break;
            case L'-': len = (d1 == L'-' || d1 == L'=') ? 2 : 1; break;
            case L'*': case L'/': case L'%': case L'&': case L'|': case L'^':
                len = (d1 == L'=' || ((c == L'&' || c == L'|') && d1 == c)) ? 2 : 1;
                break;
            case L'~': len = 1; break;
            default: break;
            }
            if (skip) {
                reset();
                i += 2;
                continue;
            }
            if (len == 0 && (c == L'<' || c == L'>') && !prevOperatorKw && !prevTemplateKw &&
                spacedOp(i, 1))
                len = 1;
            if (len > 0) {
                fill(i, i + len, kcOperator);
                const bool keepType = prevTypeLike || prevModifier;
                const bool pointer = c == L'*' || c == L'&';
                reset();
                if (pointer) prevTypeLike = keepType;
                i += len;
                continue;
            }
        }
        reset();
        i++;
    }
}

// C# Highlighting

struct CSharpWords {
    std::unordered_set<std::wstring_view> control, decl, accessor, modifier, primitive, type,
        literal, other;
};

static CSharpWords BuildCSharpWords() {
    CSharpWords w;
    BuildSet(w.control, L"break case catch continue default do else finally for foreach goto if "
                        L"lock return switch throw try while await yield");
    BuildSet(w.decl, L"class struct interface namespace using alias enum record union delegate event fixed");
    BuildSet(w.accessor, L"get set init add remove");
    BuildSet(w.modifier, L"abstract async const explicit extern implicit override partial readonly "
                         L"required scoped sealed static unsafe virtual volatile in out params ref "
                         L"where file allows unmanaged notnull");
    BuildSet(w.modifier, L"internal private protected public");
    BuildSet(w.primitive, L"bool byte sbyte char decimal double float int uint nint nuint long "
                          L"ulong short ushort dynamic object string void var");
    BuildSet(w.type, L"String Object Boolean Byte SByte Char Decimal Double Single Int16 Int32 "
                     L"Int64 UInt16 UInt32 UInt64 IntPtr UIntPtr Guid DateTime TimeSpan Exception "
                     L"Task ValueTask List Dictionary HashSet SortedSet Queue Stack IEnumerable "
                     L"IList IDictionary ICollection IDisposable IReadOnlyList Span Memory Array "
                     L"Console Math Regex StringBuilder Stream Path File Directory Encoding "
                     L"Convert Tuple Nullable Attribute Action Func Predicate Comparison Converter "
                     L"Marshal Environment Random Uri Version Type Activator Thread Monitor "
                     L"Interlocked CancellationToken CancellationTokenSource Lazy");
    BuildSet(w.literal, L"true false null");
    BuildSet(w.other, L"checked unchecked nameof sizeof typeof stackalloc");
    return w;
}

static const CSharpWords& CSharpWordList() {
    static CSharpWords w = BuildCSharpWords();
    return w;
}

static void CSharpDocTags(const std::wstring& t, size_t a, size_t b, std::vector<uint8_t>& cls) {
    size_t p = a;
    while (p + 2 < b && !(t[p] == L'/' && t[p + 1] == L'/' && t[p + 2] == L'/')) p++;
    if (p + 2 >= b) return;
    p += 3;
    while (p < b) {
        if (t[p] != L'<') { p++; continue; }
        cls[p] = kcPunctuation;
        bool closing = (p + 1 < b && t[p + 1] == L'/');
        if (closing && p + 1 < b) cls[p + 1] = kcPunctuation;
        size_t q = closing ? p + 2 : p + 1;
        size_t nameStart = q;
        while (q < b && IsIdPart(t[q])) q++;
        if (q > nameStart) {
            for (size_t r = nameStart; r < q; r++) cls[r] = kcDocTag;
        }
        size_t tagEnd = q;
        while (tagEnd < b && t[tagEnd] != L'>') {
            while (tagEnd < b && (t[tagEnd] == L' ' || t[tagEnd] == L'\t')) tagEnd++;
            if (tagEnd >= b || t[tagEnd] == L'>') break;
            if (t[tagEnd] == L'/') { cls[tagEnd] = kcPunctuation; tagEnd++; continue; }
            size_t attrStart = tagEnd;
            while (tagEnd < b && (IsIdPart(t[tagEnd]) || t[tagEnd] == L':')) tagEnd++;
            if (tagEnd == attrStart) { tagEnd++; continue; }
            size_t attrEnd = tagEnd;
            for (size_t r = attrStart; r < attrEnd; r++) cls[r] = kcAttribute;
            while (tagEnd < b && (t[tagEnd] == L' ' || t[tagEnd] == L'\t')) tagEnd++;
            if (tagEnd < b && t[tagEnd] == L'=') tagEnd++;
            while (tagEnd < b && (t[tagEnd] == L' ' || t[tagEnd] == L'\t')) tagEnd++;
            if (tagEnd < b && (t[tagEnd] == L'"' || t[tagEnd] == L'\'')) {
                const WCHAR quote = t[tagEnd];
                cls[tagEnd] = kcPunctuation;
                size_t valStart = tagEnd + 1;
                size_t valEnd = valStart;
                while (valEnd < b && t[valEnd] != quote) valEnd++;
                for (size_t r = valStart; r < valEnd; r++) cls[r] = kcString;
                if (valEnd < b) cls[valEnd] = kcPunctuation;
                tagEnd = valEnd + (valEnd < b ? 1 : 0);
            }
        }
        if (tagEnd < b && t[tagEnd] == L'>') cls[tagEnd] = kcPunctuation;
        while (p < b && t[p] != L'>') p++;
        if (p < b) p++;
    }
}

static void TokenizeCsharp(const std::wstring& t, std::vector<uint8_t>& cls) {
    const size_t n = t.size();
    cls.assign(n, kcDefault);
    const CSharpWords& W = CSharpWordList();

    auto fill = [&](size_t a, size_t b, uint8_t k) {
        if (b > n) b = n;
        for (size_t q = a; q < b; q++) cls[q] = k;
    };
    auto skipWs = [&](size_t p) {
        while (p < n && (t[p] == L' ' || t[p] == L'\t' || t[p] == L'\r' || t[p] == L'\n')) p++;
        return p;
    };
    auto escapeEnd = [&](size_t q, size_t lim) {
        size_t e = q + 1;
        if (e >= lim) return e;
        if (t[e] == L'x' || t[e] == L'X') {
            e++;
            while (e < lim && iswxdigit((wint_t)t[e])) e++;
            return e;
        }
        if (t[e] == L'u' || t[e] == L'U') {
            const int max = t[e] == L'U' ? 8 : 4;
            e++;
            for (int d = 0; d < max && e < lim && iswxdigit((wint_t)t[e]); d++) e++;
            return e;
        }
        return e + 1;
    };
    auto numberEnd = [&](size_t p, size_t lim) {
        size_t e = p + 1;
        while (e < lim) {
            const WCHAR d = t[e];
            if ((d < 128 && iswalnum(d)) || d == L'_' || (d >= 128 && iswalpha(d))) {
                e++;
                continue;
            }
            if (d == L'.' && !(e + 1 < lim && t[e + 1] == L'.')) {
                e++;
                continue;
            }
            if ((d == L'+' || d == L'-') && (t[e - 1] == L'e' || t[e - 1] == L'E')) {
                e++;
                continue;
            }
            break;
        }
        return e;
    };
    auto colourHole = [&](size_t a, size_t b) {
        fill(a, b, kcDefault);
        size_t p = a;
        while (p < b) {
            const WCHAR d = t[p];
            if (d == L' ' || d == L'\t' || d == L'\r' || d == L'\n') {
                p++;
                continue;
            }
            if (d == L'"') {
                size_t e = p + 1;
                while (e < b && t[e] != L'"' && t[e] != L'\r' && t[e] != L'\n') {
                    if (t[e] == L'\\' && e + 1 < b) e++;
                    e++;
                }
                if (e < b && t[e] == L'"') e++;
                fill(p, e, kcString);
                fill(p, p + 1, kcStringQuote);
                if (e > p + 1 && t[e - 1] == L'"') fill(e - 1, e, kcStringQuote);
                p = e;
                continue;
            }
            if (IsDigitCh(d)) {
                const size_t e = numberEnd(p, b);
                fill(p, e, kcNumber);
                p = e;
                continue;
            }
            if (IsIdStart(d)) {
                size_t e = p + 1;
                while (e < b && IsIdPart(t[e])) e++;
                const std::wstring_view w2(t.data() + p, e - p);
                uint8_t k = kcDefault;
                if (W.control.count(w2)) k = kcControl;
                else if (W.literal.count(w2)) k = kcConst;
                else if (W.primitive.count(w2)) k = kcPrimitive;
                else if (W.type.count(w2)) k = kcType;
                else if (W.modifier.count(w2)) k = kcModifier;
                if (k != kcDefault) fill(p, e, k);
                p = e;
                continue;
            }
            size_t len = 0;
            switch (d) {
            case L'=': len = (p + 1 < b && t[p + 1] == L'=') ? 2 : 1; break;
            case L'!': len = (p + 1 < b && t[p + 1] == L'=') ? 2 : 1; break;
            case L'<': len = (p + 1 < b && t[p + 1] == L'=') ? 2 : 1; break;
            case L'>': len = (p + 1 < b && (t[p + 1] == L'=' || t[p + 1] == L'>')) ? 2 : 1; break;
            case L'+': case L'-': case L'*': case L'/': case L'%':
            case L'&': case L'|': case L'^': case L'?':
                len = (p + 1 < b && (t[p + 1] == L'=' || t[p + 1] == d)) ? 2 : 1;
                break;
            default: break;
            }
            if (len > 0) {
                fill(p, p + len, kcOperator);
                p += len;
                continue;
            }
            p++;
        }
    };

    size_t i = 0;
    bool lineStart = true;
    bool prevTypeLike = false;
    bool prevModifier = false;
    bool prevDeclKw = false;
    bool prevDot = false;
    bool prevNew = false;
    bool typeHeader = false;
    bool inBaseList = false;
    bool inNamespace = false;
    bool inAttr = false;
    bool inConstraint = false;
    int attrParen = 0;
    int genericDepth = 0;
    int ternDepth = 0;
    int parenDepth = 0;
    int paramDepth = 0;
    bool pendingParams = false;
    bool expectType = false;
    bool enumPending = false;
    int braceDepth = 0;
    int enumDepth = 0;
    std::wstring_view declName;
    std::wstring_view lastWord;

    auto reset = [&] {
        prevTypeLike = prevModifier = prevDeclKw = false;
        prevDot = prevNew = false;
    };
    auto genericAt = [&](size_t p) {
        size_t b = p;
        while (b > 0 && (t[b - 1] == L' ' || t[b - 1] == L'\t')) b--;
        if (b == 0 || !IsIdPart(t[b - 1])) return false;
        int d = 0;
        for (size_t q = p; q < n; q++) {
            const WCHAR d2 = t[q];
            if (d2 == L'\r' || d2 == L'\n' || d2 == L';' || d2 == L'{' || d2 == L'"' ||
                d2 == L'\'')
                return false;
            if (d2 == L'<') d++;
            else if (d2 == L'>' && !(q > p && (t[q - 1] == L'-' || t[q - 1] == L'='))) {
                d--;
                if (d == 0) return true;
            }
        }
        return false;
    };

    while (i < n) {
        const WCHAR c = t[i];
        if (c == L'\r' || c == L'\n') {
            i++;
            lineStart = true;
            continue;
        }
        if (c == L' ' || c == L'\t') {
            i++;
            continue;
        }
        const bool atStart = lineStart;
        lineStart = false;

        if (c == L'/' && i + 1 < n && t[i + 1] == L'/') {
            size_t e = i;
            while (e < n && t[e] != L'\r' && t[e] != L'\n') e++;
            fill(i, e, kcComment);
            if (i + 2 < n && t[i + 2] == L'/') CSharpDocTags(t, i, e, cls);
            i = e;
            reset();
            continue;
        }
        if (c == L'/' && i + 1 < n && t[i + 1] == L'*') {
            size_t e = t.find(L"*/", i + 2);
            e = (e == std::wstring::npos) ? n : e + 2;
            fill(i, e, kcComment);
            i = e;
            reset();
            continue;
        }

        if (c == L'#' && atStart) {
            size_t e = i + 1;
            while (e < n && (t[e] == L' ' || t[e] == L'\t')) e++;
            const size_t ws = e;
            while (e < n && IsIdPart(t[e])) e++;
            fill(i, e, kcPreproc);
            fill(i, i + 1, kcPunctuation);
            if (t.compare(ws, e - ws, L"nullable") == 0) {
                size_t p = e;
                while (p < n && (t[p] == L' ' || t[p] == L'\t')) p++;
                const size_t ps = p;
                while (p < n && IsIdPart(t[p])) p++;
                if (p > ps) fill(ps, p, kcPreproc);
                e = p;
            }
            i = e;
            reset();
            continue;
        }

        {
            size_t sp = i;
            bool dollar = false;
            bool at = false;
            size_t q = i;
            while (q < n && (t[q] == L'$' || t[q] == L'@') && q - i < 4) {
                if (t[q] == L'$') dollar = true;
                else at = true;
                q++;
            }
            if (q < n && (t[q] == L'"' || t[q] == L'\'')) sp = q;
            if (t[sp] == L'"' || t[sp] == L'\'') {
                const WCHAR quote = t[sp];
                size_t qlen = 1;
                if (quote == L'"')
                    while (sp + qlen < n && t[sp + qlen] == L'"') qlen++;
                if (qlen == 2) qlen = 1;
                const bool raw = qlen >= 3;
                const bool verbatim = at && !raw;
                size_t e = sp + qlen;
                if (raw) {
                    while (e < n) {
                        if (t[e] != L'"') {
                            e++;
                            continue;
                        }
                        size_t r = e;
                        while (r < n && t[r] == L'"') r++;
                        const bool closes = r - e >= qlen;
                        e = r;
                        if (closes) break;
                    }
                } else {
                    while (e < n) {
                        const WCHAR d = t[e];
                        if (verbatim) {
                            if (d == L'"') {
                                if (e + 1 < n && t[e + 1] == L'"') {
                                    e += 2;
                                    continue;
                                }
                                e++;
                                break;
                            }
                        } else {
                            if (d == L'\\' && e + 1 < n && t[e + 1] != L'\r' &&
                                t[e + 1] != L'\n') {
                                e += 2;
                                continue;
                            }
                            if (d == quote) {
                                e++;
                                break;
                            }
                            if (d == L'\r' || d == L'\n') break;
                        }
                        e++;
                    }
                }
                fill(i, e, quote == L'\'' ? kcCharLit : kcString);
                if (sp > i) fill(i, sp, kcStringQuote);
                fill(sp, sp + qlen, kcStringQuote);
                if (raw) {
                    if (e >= qlen && e - qlen >= sp) fill(e - qlen, e, kcStringQuote);
                } else if (e > sp + 1 && t[e - 1] == quote) {
                    fill(e - 1, e, kcStringQuote);
                }
                if (!raw && !verbatim) {
                    for (size_t p = sp + 1; p + 1 < e;) {
                        if (t[p] == L'\\') {
                            const size_t r = escapeEnd(p, e);
                            fill(p, r, kcEscape);
                            p = r;
                        } else {
                            p++;
                        }
                    }
                }
                if (dollar) {
                    const size_t lim = raw ? (e >= qlen ? e - qlen : e)
                                           : (e > sp ? e - 1 : e);
                    size_t p = sp + qlen;
                    while (p < lim) {
                        if (t[p] != L'{') {
                            p++;
                            continue;
                        }
                        if (p + 1 < lim && t[p + 1] == L'{') {
                            p += 2;
                            continue;
                        }
                        size_t h = p + 1;
                        int depth = 1;
                        while (h < lim) {
                            if (t[h] == L'{') depth++;
                            else if (t[h] == L'}' && --depth == 0) break;
                            h++;
                        }
                        colourHole(p + 1, h < lim ? h : lim);
                        fill(p, p + 1, kcSection);
                        if (h < lim) fill(h, h + 1, kcSection);
                        p = h < lim ? h + 1 : lim;
                    }
                }
                i = e;
                reset();
                continue;
            }
        }

        if (IsDigitCh(c) || (c == L'.' && i + 1 < n && IsDigitCh(t[i + 1]))) {
            const size_t e = numberEnd(i, n);
            const bool hexNum = t[i] == L'0' && i + 1 < n && (t[i + 1] == L'x' || t[i + 1] == L'X');
            size_t suf = e;
            while (!hexNum && suf > i + 1) {
                const WCHAR d = t[suf - 1];
                if (d != L'u' && d != L'U' && d != L'l' && d != L'L' && d != L'f' &&
                    d != L'F' && d != L'd' && d != L'D' && d != L'm' && d != L'M')
                    break;
                suf--;
            }
            fill(i, suf, kcNumber);
            if (suf < e) fill(suf, e, kcEntity);
            i = e;
            reset();
            continue;
        }

        if (c == L'@' && i + 1 < n && IsIdStart(t[i + 1])) {
            size_t e = i + 2;
            while (e < n && IsIdPart(t[e])) e++;
            reset();
            i = e;
            continue;
        }

        if (IsIdStart(c)) {
            size_t e = i + 1;
            while (e < n && IsIdPart(t[e])) e++;
            const std::wstring_view w(t.data() + i, e - i);
            const bool afterDot = prevDot;
            const bool wasType = prevTypeLike;
            const bool wasMod = prevModifier;
            const bool wasDecl = prevDeclKw;
            const bool wasNew = prevNew;
            const bool wasNamespaceKw = JwIs(w, L"namespace");
            const bool upper = JavaUpper(w[0]);
            const bool wasExpectType = expectType;
            expectType = false;
            reset();

            uint8_t k = kcDefault;
            bool typeLike = false;
            bool mod = false;
            bool declKw = false;

            if (wasExpectType) {
                k = kcType;
                typeLike = true;
            } else if (enumDepth > 0 && braceDepth == enumDepth) {
                k = kcClassName;
            } else if (inNamespace) {
                const size_t qn = skipWs(e);
                if (qn < n && t[qn] == L'.') {
                } else {
                    k = kcClassName;
                    typeLike = true;
                }
            } else if (afterDot) {
            } else if (inAttr && !(attrParen > 0 && parenDepth >= attrParen)) {
                if (JwIs(w, L"assembly") || JwIs(w, L"module") || JwIs(w, L"event") ||
                    JwIs(w, L"field") || JwIs(w, L"method") || JwIs(w, L"param") ||
                    JwIs(w, L"property") || JwIs(w, L"return") || JwIs(w, L"type")) {
                    k = kcModifier;
                } else {
                    k = kcAnnotName;
                    typeLike = true;
                }
            } else if (inConstraint && (JwIs(w, L"class") || JwIs(w, L"struct"))) {
                k = kcPrimitive;
                typeLike = true;
            } else if (W.decl.count(w)) {
                k = kcDeclKeyword;
                declKw = JwIs(w, L"class") || JwIs(w, L"struct") || JwIs(w, L"interface") ||
                         JwIs(w, L"enum") || JwIs(w, L"record") || JwIs(w, L"union");
                if (JwIs(w, L"enum")) enumPending = true;
                if (declKw) typeHeader = true;
                if (wasNamespaceKw) inNamespace = true;
            } else if (W.control.count(w)) {
                k = kcControl;
            } else if (JwIs(w, L"operator")) {
                k = kcDeclKeyword;
                pendingParams = true;
            } else if (W.accessor.count(w)) {
                const size_t q2 = skipWs(e);
                if (q2 < n && (t[q2] == L'{' || t[q2] == L';'))
                    k = kcDeclKeyword;
                else if (q2 + 1 < n && t[q2] == L'=' && t[q2 + 1] == L'>')
                    k = kcDeclKeyword;
            } else if (JwIs(w, L"new")) {
                k = kcOperator;
            } else if (JwIs(w, L"as") || JwIs(w, L"is") || JwIs(w, L"and") || JwIs(w, L"or") ||
                       JwIs(w, L"not")) {
                k = kcOperator;
            } else if (JwIs(w, L"this") || JwIs(w, L"base")) {
                k = kcThisSuper;
            } else if (JwIs(w, L"in")) {
                k = genericDepth > 0 ? kcModifier : kcControl;
            } else if (W.modifier.count(w)) {
                k = kcModifier;
                mod = true;
                if (JwIs(w, L"where")) {
                    inBaseList = false;
                    typeHeader = false;
                    inConstraint = true;
                }
            } else if (W.primitive.count(w)) {
                k = kcPrimitive;
                typeLike = true;
            } else if (inBaseList && upper) {
                const size_t q3 = skipWs(e);
                if (q3 >= n || t[q3] != L'(') {
                    k = kcInherit;
                    typeLike = true;
                }
            } else if (W.type.count(w)) {
                const size_t qd = skipWs(e);
                if (!(qd < n && t[qd] == L'.')) {
                    k = kcType;
                    typeLike = true;
                }
            } else if (W.literal.count(w)) {
                k = kcConst;
            } else if (W.other.count(w)) {
                k = kcKeyword;
            }

            if (k == kcDefault) {
                const size_t q2 = skipWs(e);
                const bool nextParen = q2 < n && t[q2] == L'(';
                bool genericThenParen = false;
                if (q2 < n && t[q2] == L'<') {
                    size_t r = q2 + 1;
                    int d = 1;
                    while (r < n && d > 0 && r - q2 < 512) {
                        if (t[r] == L'<') d++;
                        else if (t[r] == L'>') d--;
                        else if (t[r] == L';' || t[r] == L'{' || t[r] == L'}') break;
                        r++;
                    }
                    if (d == 0) {
                        const size_t r2 = skipWs(r);
                        genericThenParen = r2 < n && t[r2] == L'(';
                    }
                }
                const bool memberEnd = q2 < n && (t[q2] == L')' || t[q2] == L',' ||
                                                   t[q2] == L']' || t[q2] == L'=' ||
                                                   t[q2] == L';' || t[q2] == L'{');
                const bool nextArrow = q2 + 1 < n && t[q2] == L'=' && t[q2 + 1] == L'>';
                if (wasDecl) {
                    k = kcClassName;
                    declName = w;
                    typeLike = true;
                    if (nextParen) pendingParams = true;
                } else if (wasNew) {
                    k = kcType;
                    typeLike = true;
                } else if (inBaseList && upper && !nextParen) {
                    k = kcInherit;
                } else if (nextArrow) {
                    k = kcParam;
                } else if (paramDepth > 0 && parenDepth == paramDepth && memberEnd) {
                    k = kcParam;
                } else if (nextParen || genericThenParen) {
                    if (afterDot) {
                        k = kcMethodCall;
                    } else if (wasType || wasMod ||
                               (declName.size() && SameWord(w, declName))) {
                        k = kcMethodDecl;
                        pendingParams = true;
                        typeLike = genericThenParen;
                    } else {
                        k = kcMethodCall;
                        typeLike = genericThenParen;
                    }
                } else if (wasType) {
                    typeLike = true;
                }
            }

            if (k != kcDefault) fill(i, e, k);
            if (JwIs(w, L"is") || JwIs(w, L"as")) expectType = true;
            lastWord = w;
            if (inNamespace && !wasNamespaceKw) {
                const size_t q2 = skipWs(e);
                inNamespace = q2 < n && t[q2] == L'.';
            }
            i = e;
            prevTypeLike = typeLike;
            prevModifier = mod;
            prevDeclKw = declKw;
            prevNew = JwIs(w, L"new");
            continue;
        }

        if (c == L'[') {
            if ((atStart || prevModifier) && i + 1 < n && JavaUpper(t[i + 1])) {
                inAttr = true;
                attrParen = 0;
                fill(i, i + 1, kcAnnotAt);
                reset();
                i++;
                continue;
            }
        }
        if (c == L']' && inAttr && attrParen == 0) {
            inAttr = false;
            fill(i, i + 1, kcAnnotAt);
            reset();
            i++;
            continue;
        }

        if (c == L'(') {
            parenDepth++;
            if (JwIs(lastWord, L"nameof") || JwIs(lastWord, L"typeof")) expectType = true;
            if (pendingParams) {
                paramDepth = parenDepth;
                pendingParams = false;
            }
            if (inAttr) attrParen = parenDepth;
            reset();
            i++;
            continue;
        }
        if (c == L')') {
            if (paramDepth == parenDepth) paramDepth = 0;
            if (inAttr && attrParen == parenDepth) attrParen = 0;
            if (parenDepth > 0) parenDepth--;
            reset();
            i++;
            continue;
        }
        if (c == L'{' || c == L'}' || c == L';') {
            if (c == L'{') {
                braceDepth++;
                if (enumPending) {
                    enumDepth = braceDepth;
                    enumPending = false;
                }
            } else if (c == L'}') {
                if (enumDepth == braceDepth) enumDepth = 0;
                if (braceDepth > 0) braceDepth--;
            } else {
                enumPending = false;
            }
            paramDepth = 0;
            pendingParams = false;
            genericDepth = 0;
            typeHeader = false;
            inBaseList = false;
            inConstraint = false;
            ternDepth = 0;
            reset();
            i++;
            continue;
        }

        if (c == L'~' && i + 1 < n && IsIdStart(t[i + 1])) {
            size_t e = i + 2;
            while (e < n && IsIdPart(t[e])) e++;
            const size_t q2 = skipWs(e);
            if (q2 < n && t[q2] == L'(') {
                fill(i, e, kcMethodDecl);
                i = e;
                pendingParams = true;
                reset();
                continue;
            }
        }

        if (c == L'?') {
            const WCHAR d1 = i + 1 < n ? t[i + 1] : 0;
            if (d1 == L'?') {
                const size_t len = (i + 2 < n && t[i + 2] == L'=') ? 3 : 2;
                fill(i, i + len, kcOperator);
                reset();
                i += len;
                continue;
            }
            if (d1 == L'.' || d1 == L'[') {
                fill(i, i + 2, kcOperator);
                reset();
                prevDot = d1 == L'.';
                i += 2;
                continue;
            }
            if (prevTypeLike) {
                fill(i, i + 1, kcModifier);
                reset();
                prevTypeLike = true;
                i++;
                continue;
            }
            fill(i, i + 1, kcOperator);
            ternDepth++;
            reset();
            i++;
            continue;
        }

        if (c == L':') {
            if (i + 1 < n && t[i + 1] == L':') {
                fill(i, i + 2, kcAccessor);
                reset();
                i += 2;
                continue;
            }
            if (ternDepth > 0) {
                fill(i, i + 1, kcOperator);
                ternDepth--;
                reset();
                i++;
                continue;
            }
            if (typeHeader && !inBaseList) inBaseList = true;
            reset();
            i++;
            continue;
        }

        if (c == L'.' && !(i + 1 < n && t[i + 1] == L'.')) {
            fill(i, i + 1, kcAccessor);
            reset();
            prevDot = true;
            i++;
            continue;
        }

        if (c == L'<' && (prevTypeLike || genericAt(i))) {
            const WCHAR d1 = i + 1 < n ? t[i + 1] : 0;
            if (d1 != L'=' && d1 != L'<') {
                fill(i, i + 1, kcPunctuation);
                genericDepth++;
                reset();
                i++;
                continue;
            }
        }
        if (c == L'>' && genericDepth > 0) {
            size_t k2 = 0;
            while (i + k2 < n && t[i + k2] == L'>' && (int)k2 < genericDepth) k2++;
            fill(i, i + k2, kcPunctuation);
            genericDepth -= (int)k2;
            reset();
            prevTypeLike = true;
            i += k2;
            continue;
        }

        if (c == L'=' && i + 1 < n && t[i + 1] == L'>') {
            fill(i, i + 2, kcKeyword);
            reset();
            i += 2;
            continue;
        }

        {
            const WCHAR d1 = i + 1 < n ? t[i + 1] : 0;
            const WCHAR d2 = i + 2 < n ? t[i + 2] : 0;
            size_t len = 0;
            switch (c) {
            case L'=': len = (d1 == L'=' || d1 == L'>') ? 2 : 1; break;
            case L'!': len = d1 == L'=' ? 2 : 1; break;
            case L'<': len = d1 == L'=' ? 2 : 1; break;
            case L'>':
                if (d1 == L'>') len = (d2 == L'>' || d2 == L'=') ? 3 : 2;
                else len = d1 == L'=' ? 2 : 1;
                break;
            case L'+': len = (d1 == L'+' || d1 == L'=') ? 2 : 1; break;
            case L'-':
                if (d1 == L'>') len = 2;
                else len = (d1 == L'-' || d1 == L'=') ? 2 : 1;
                break;
            case L'*': case L'/': case L'%': case L'&': case L'|': case L'^':
                len = (d1 == L'=' || d1 == c) ? 2 : 1;
                break;
            case L'~': len = 1; break;
            case L'.': len = d1 == L'.' ? 2 : 0; break;
            default: break;
            }
            if (len > 0) {
                fill(i, i + len, (c == L'-' && d1 == L'>') ? kcAccessor : kcOperator);
                const bool member = c == L'-' && d1 == L'>';
                reset();
                if (member) prevDot = true;
                i += len;
                continue;
            }
        }
        reset();
        i++;
    }
}

// JSON Highlighting

static void TokenizeJson(const std::wstring& t, std::vector<uint8_t>& cls) {
    const size_t n = t.size();
    cls.assign(n, kcDefault);

    auto fill = [&](size_t a, size_t b, uint8_t k) {
        if (b > n) b = n;
        for (size_t q = a; q < b; q++) cls[q] = k;
    };

    size_t i = 0;
    while (i < n) {
        const WCHAR c = t[i];
        if (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n') {
            i++;
            continue;
        }
        if (c == L'/' && i + 1 < n && t[i + 1] == L'/') {
            size_t e = i;
            while (e < n && t[e] != L'\r' && t[e] != L'\n') e++;
            fill(i, e, kcComment);
            i = e;
            continue;
        }
        if (c == L'/' && i + 1 < n && t[i + 1] == L'*') {
            size_t e = t.find(L"*/", i + 2);
            e = (e == std::wstring::npos) ? n : e + 2;
            fill(i, e, kcComment);
            i = e;
            continue;
        }

        if (c == L'"') {
            size_t e = i + 1;
            bool closed = false;
            while (e < n) {
                const WCHAR d = t[e];
                if (d == L'\\' && e + 1 < n) {
                    e += 2;
                    continue;
                }
                if (d == L'"') {
                    e++;
                    closed = true;
                    break;
                }
                if (d == L'\r' || d == L'\n') break;
                e++;
            }
            if (!closed) {
                fill(i, e, kcInvalid);
            } else {
                size_t k = e;
                while (k < n && (t[k] == L' ' || t[k] == L'\t')) k++;
                if (k < n && t[k] == L':') {
                    fill(i, e, kcKey);
                } else {
                    fill(i, e, kcString);
                    fill(i, i + 1, kcStringQuote);
                    if (e > i + 1 && t[e - 1] == L'"') fill(e - 1, e, kcStringQuote);
                    for (size_t q = i + 1; q + 1 < e;) {
                        if (t[q] != L'\\') {
                            q++;
                            continue;
                        }
                        size_t r = q + 1;
                        if (r + 4 < e && t[r] == L'u') r += 5;
                        else if (r < e) r++;
                        fill(q, r, kcEscape);
                        q = r;
                    }
                }
            }
            i = e;
            continue;
        }

        if (c == L',' || c == L':') {
            fill(i, i + 1, kcSeparator);
            i++;
            continue;
        }
        if (c == L'-') {
            fill(i, i + 1, kcOperator);
            i++;
            continue;
        }
        if (IsDigitCh(c)) {
            size_t e = i;
            while (e < n && IsDigitCh(t[e])) e++;
            fill(i, e, kcNumber);
            if (e + 1 < n && t[e] == L'.' && IsDigitCh(t[e + 1])) {
                fill(e, e + 1, kcSeparator);
                const size_t f = e + 1;
                e = f;
                while (e < n && IsDigitCh(t[e])) e++;
                fill(f, e, kcNumber);
            }
            if (e < n && (t[e] == L'e' || t[e] == L'E')) {
                size_t g = e + 1;
                if (g < n && (t[g] == L'+' || t[g] == L'-')) g++;
                while (g < n && IsDigitCh(t[g])) g++;
                fill(e, g, kcNumber);
                e = g;
            }
            i = e;
            continue;
        }

        if (IsIdStart(c)) {
            size_t e = i + 1;
            while (e < n && IsIdPart(t[e])) e++;
            const std::wstring_view w(t.data() + i, e - i);
            if (JwIs(w, L"true") || JwIs(w, L"false") || JwIs(w, L"null"))
                fill(i, e, kcConst);
            else
                fill(i, e, kcInvalid);
            i = e;
            continue;
        }
        i++;
    }
}

// JavaScript / TypeScript Highlighting

struct JsWords {
    std::unordered_set<std::wstring_view> control, decl, modifier, accessor, literal, language,
        builtinClass, builtinConst, builtinFunc, tsType, tsDecl, tsModifier;
};

static JsWords BuildJsWords() {
    JsWords w;
    BuildSet(w.control, L"break case catch continue debugger default do else finally for if "
                        L"return switch throw try while with import export from await async yield");
    BuildSet(w.decl, L"var let const function class using");
    BuildSet(w.modifier, L"static extends");
    BuildSet(w.accessor, L"get set");
    BuildSet(w.literal, L"true false null undefined NaN Infinity");
    BuildSet(w.language, L"this super arguments globalThis");
    BuildSet(w.builtinClass, L"Array ArrayBuffer BigInt BigInt64Array BigUint64Array Boolean DataView "
                             L"Date Error EvalError FinalizationRegistry Float32Array Float64Array "
                             L"Function Int8Array Int16Array Int32Array Intl Map Number Record "
                             L"Object Promise Proxy RangeError ReferenceError Reflect RegExp Set "
                             L"SharedArrayBuffer String Symbol SyntaxError TypeError URIError "
                             L"Uint8Array Uint8ClampedArray Uint16Array Uint32Array WeakMap WeakRef "
                             L"WeakSet console document navigator window");
    BuildSet(w.builtinConst, L"Atomics JSON Math PI");
    BuildSet(w.builtinFunc, L"decodeURI decodeURIComponent encodeURI encodeURIComponent eval "
                            L"isFinite isNaN parseFloat parseInt");
    BuildSet(w.tsType, L"any unknown never void string number boolean object symbol bigint");
    BuildSet(w.tsDecl, L"interface type enum namespace module declare abstract");
    BuildSet(w.tsModifier, L"public private protected readonly override accessor implements");
    return w;
}

static const JsWords& JsWordList() {
    static JsWords w = BuildJsWords();
    return w;
}

static size_t JsMatchParen(const std::wstring& t, size_t open, size_t lim) {
    size_t d = 0;
    for (size_t p = open; p < lim; p++) {
        if (t[p] == L'(') d++;
        else if (t[p] == L')' && --d == 0) return p;
    }
    return lim;
}

static size_t JsCode(const std::wstring& t, size_t start, size_t lim, std::vector<uint8_t>& cls,
                     bool ts, int depth) {
    const JsWords& W = JsWordList();
    auto fill = [&](size_t a, size_t b, uint8_t k) {
        if (b > lim) b = lim;
        for (size_t q = a; q < b; q++) cls[q] = k;
    };
    auto skipWs = [&](size_t p) {
        while (p < lim && (t[p] == L' ' || t[p] == L'\t' || t[p] == L'\r' || t[p] == L'\n')) p++;
        return p;
    };
    auto escapes = [&](size_t a, size_t b) {
        for (size_t q = a; q < b; q++) {
            if (t[q] != L'\\' || q + 1 >= b) continue;
            size_t e = q + 2;
            if (t[q + 1] == L'u' && q + 2 < b && t[q + 2] == L'{') {
                e = q + 3;
                while (e < b && t[e] != L'}') e++;
                if (e < b) e++;
            } else if (t[q + 1] == L'x' || t[q + 1] == L'u') {
                const int max = t[q + 1] == L'x' ? 2 : 4;
                e = q + 2;
                for (int d = 0; d < max && e < b && iswxdigit((wint_t)t[e]); d++) e++;
            }
            fill(q, e, kcEscape);
            q = e - 1;
        }
    };
    auto opLen = [&](size_t p) -> size_t {
        const WCHAR a = t[p];
        const WCHAR b = p + 1 < lim ? t[p + 1] : 0;
        const WCHAR d = p + 2 < lim ? t[p + 2] : 0;
        const WCHAR f = p + 3 < lim ? t[p + 3] : 0;
        if (a == L'=' && b == L'=' && d == L'=') return 3;
        if (a == L'!' && b == L'=' && d == L'=') return 3;
        if (a == L'>' && b == L'>' && d == L'>') return f == L'=' ? 4 : 3;
        if ((a == L'<' || a == L'>') && b == a && d == L'=') return 3;
        if ((a == L'&' || a == L'|' || a == L'?') && b == a && d == L'=') return 3;
        if (a == L'*' && b == L'*' && d == L'=') return 3;
        if ((a == L'+' || a == L'-') && b == a) return 2;
        if (a == L'=' && b == L'>') return 2;
        if (a == L'?' && b == L'.') return 2;
        if (a == L'?' && b == L'?') return 2;
        if (a == L'*' && b == L'*') return 2;
        if ((a == L'&' || a == L'|') && b == a) return 2;
        if ((a == L'!' || a == L'<' || a == L'>' || a == L'%' || a == L'^' || a == L'/' || a == L'*' ||
             a == L'&' || a == L'|' || a == L'+' || a == L'-') && b == L'=') return 2;
        if (a == L'=' || a == L'!' || a == L'<' || a == L'>' || a == L'~' || a == L'?' || a == L'+' ||
            a == L'-' || a == L'*' || a == L'/' || a == L'%' || a == L'&' || a == L'|' || a == L'^')
            return 1;
        return 0;
    };

    size_t i = start;
    size_t braces = 0;
    int pending = 0;
    int paramDepth = 0;
    bool canEnd = false;
    bool inParams = false;
    bool inAnnotation = false;
    bool awaitingParen = false;
    int ternDepth = 0;
    int genDepth = 0;
    bool afterAs = false;
    bool ifacePending = false;
    int ifaceDepth = -1;
    bool inTypeAlias = false;
    bool lastImport = false;
    auto genericAt = [&](size_t p) {
        size_t b = p;
        while (b > start && (t[b - 1] == L' ' || t[b - 1] == L'\t')) b--;
        if (b == start || !IsIdPart(t[b - 1])) return false;
        int d = 0;
        for (size_t q = p; q < lim; q++) {
            const WCHAR d2 = t[q];
            if (d2 == L'\r' || d2 == L'\n' || d2 == L';' || d2 == L'{' || d2 == L'"' ||
                d2 == L'\'')
                return false;
            if (d2 == L'<') d++;
            else if (d2 == L'>' && !(q > p && (t[q - 1] == L'-' || t[q - 1] == L'='))) {
                d--;
                if (d == 0) return true;
            }
        }
        return false;
    };
    auto arrowAhead = [&](size_t p) {
        size_t s0 = p + 1;
        while (s0 < lim && (t[s0] == L' ' || t[s0] == L'\t')) s0++;
        if (s0 + 5 < lim && t.compare(s0, 5, L"async") == 0 && !IsIdPart(t[s0 + 5])) {
            s0 += 5;
            while (s0 < lim && (t[s0] == L' ' || t[s0] == L'\t')) s0++;
        }
        if (s0 < lim && t[s0] == L'<') {
            size_t g = s0, gd = 0;
            for (; g < lim && g < s0 + 200; g++) {
                if (t[g] == L'<') gd++;
                else if (t[g] == L'>' && gd > 0 && --gd == 0) break;
            }
            if (g >= lim || t[g] != L'>') return false;
            s0 = g + 1;
            while (s0 < lim && (t[s0] == L' ' || t[s0] == L'\t')) s0++;
        }
        if (s0 >= lim || t[s0] != L'(') return false;
        const size_t cl = JsMatchParen(t, s0, lim);
        if (cl >= lim || cl > s0 + 200) return false;
        for (size_t r = cl + 1; r < lim && r < cl + 120; r++) {
            const WCHAR c2 = t[r];
            if (c2 == L'\r' || c2 == L'\n' || c2 == L';' || c2 == L'{') return false;
            if (c2 == L'=' && r + 1 < lim && t[r + 1] == L'>') return true;
        }
        return false;
    };
    auto arrowParens = [&](size_t open) {
        const size_t cl = JsMatchParen(t, open, lim);
        if (cl >= lim) return false;
        const size_t a = skipWs(cl + 1);
        if (a + 1 < lim && t[a] == L'=' && t[a + 1] == L'>') return true;
        if (!ts || ternDepth > 0 || a >= lim || t[a] != L':') return false;
        for (size_t r = a + 1; r + 1 < lim && r < a + 120; r++) {
            const WCHAR c2 = t[r];
            if (c2 == L'\r' || c2 == L'\n' || c2 == L';' || c2 == L'{' || c2 == L')') return false;
            if (c2 == L'=' && t[r + 1] == L'>') return true;
        }
        return false;
    };

    while (i < lim) {
        const WCHAR c = t[i];
        if (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n') {
            i++;
            continue;
        }
        if (c == L'/' && i + 1 < lim && t[i + 1] == L'/') {
            size_t e = i + 2;
            while (e < lim && t[e] != L'\r' && t[e] != L'\n') e++;
            fill(i, e, kcComment);
            i = e;
            continue;
        }
        if (c == L'/' && i + 1 < lim && t[i + 1] == L'*') {
            size_t e = i + 2;
            while (e + 1 < lim && !(t[e] == L'*' && t[e + 1] == L'/')) e++;
            e = e + 1 < lim ? e + 2 : lim;
            fill(i, e, kcComment);
            i = e;
            continue;
        }
        if (c == L'/' && !canEnd) {
            size_t e = i + 1;
            bool inClass = false;
            bool closed = false;
            while (e < lim) {
                const WCHAR d = t[e];
                if (d == L'\\') {
                    e += 2;
                    continue;
                }
                if (d == L'\r' || d == L'\n') break;
                if (d == L'[') inClass = true;
                else if (d == L']') inClass = false;
                else if (d == L'/' && !inClass) {
                    closed = true;
                    break;
                }
                e++;
            }
            if (closed) {
                fill(i, i + 1, kcStringQuote);
                fill(i + 1, e, kcString);
                for (size_t q = i + 1; q < e; q++)
                    if (t[q] == L'+' || t[q] == L'*' || t[q] == L'?') cls[q] = kcOperator;
                fill(e, e + 1, kcStringQuote);
                size_t f = e + 1;
                while (f < lim && ((t[f] >= L'a' && t[f] <= L'z') || (t[f] >= L'A' && t[f] <= L'Z'))) f++;
                if (f > e + 1) fill(e + 1, f, kcKeyword);
                i = f;
                canEnd = true;
                continue;
            }
        }
        if (c == L'"' || c == L'\'') {
            fill(i, i + 1, kcStringQuote);
            size_t e = i + 1;
            while (e < lim) {
                if (t[e] == L'\\') {
                    e += 2;
                    continue;
                }
                if (t[e] == c || t[e] == L'\r' || t[e] == L'\n') break;
                e++;
            }
            fill(i + 1, e, kcString);
            escapes(i + 1, e);
            if (e < lim && t[e] == c) {
                fill(e, e + 1, kcStringQuote);
                const size_t nx = skipWs(e + 1);
                size_t b = i;
                while (b > start && (t[b - 1] == L' ' || t[b - 1] == L'\t' || t[b - 1] == L'\r' ||
                                     t[b - 1] == L'\n'))
                    b--;
                if (nx < lim && t[nx] == L':' &&
                    (b <= start || t[b - 1] == L'{' || t[b - 1] == L','))
                    fill(i, e + 1, kcKey);
                i = e + 1;
            } else {
                i = e;
            }
            canEnd = true;
            continue;
        }
        if (c == L'`') {
            fill(i, i + 1, kcStringQuote);
            size_t seg = i + 1;
            size_t p = i + 1;
            while (p < lim) {
                const WCHAR d = t[p];
                if (d == L'\\') {
                    p += 2;
                    continue;
                }
                if (d == L'`') {
                    fill(seg, p, kcString);
                    escapes(seg, p);
                    fill(p, p + 1, kcStringQuote);
                    p++;
                    break;
                }
                if (d == L'$' && p + 1 < lim && t[p + 1] == L'{') {
                    fill(seg, p, kcString);
                    escapes(seg, p);
                    fill(p, p + 2, kcSection);
                    const size_t close = depth < 16 ? JsCode(t, p + 2, lim, cls, ts, depth + 1) : lim;
                    if (close >= lim) {
                        p = lim;
                        break;
                    }
                    p = close + 1;
                    seg = p;
                    continue;
                }
                p++;
            }
            i = p;
            canEnd = true;
            continue;
        }
        if ((c >= L'0' && c <= L'9') ||
            (c == L'.' && i + 1 < lim && t[i + 1] >= L'0' && t[i + 1] <= L'9')) {
            size_t e = i + 1;
            while (e < lim) {
                const WCHAR d = t[e];
                if ((d >= L'0' && d <= L'9') || (d >= L'a' && d <= L'z') || (d >= L'A' && d <= L'Z') ||
                    d == L'_') {
                    e++;
                    continue;
                }
                if (d == L'.' && !(e + 1 < lim && t[e + 1] == L'.')) {
                    e++;
                    continue;
                }
                if ((d == L'+' || d == L'-') && (t[e - 1] == L'e' || t[e - 1] == L'E')) {
                    e++;
                    continue;
                }
                break;
            }
            for (size_t q = i; q < e; q++) cls[q] = t[q] == L'.' ? kcSeparator : kcNumber;
            if (e > i + 1 && t[e - 1] == L'n' && t[e - 2] != L'x' && t[e - 2] != L'X')
                cls[e - 1] = kcKeyword;
            i = e;
            canEnd = true;
            continue;
        }
        if (c == L'@' && i + 1 < lim && IsIdStart(t[i + 1])) {
            size_t e = i + 1;
            while (e < lim && IsIdPart(t[e])) e++;
            fill(i, i + 1, kcAnnotAt);
            fill(i + 1, e, kcAnnotName);
            i = e;
            canEnd = true;
            continue;
        }
        if (IsIdStart(c)) {
            size_t e = i;
            while (e < lim && IsIdPart(t[e])) e++;
            const std::wstring_view w(t.data() + i, e - i);
            const size_t nx = skipWs(e);
            uint8_t k = kcDefault;
            if (W.literal.count(w)) {
                k = kcConst;
            } else if (W.language.count(w)) {
                k = kcThisSuper;
            } else if (ts && W.tsType.count(w)) {
                k = kcType;
            } else if (JwIs(w, L"new") || JwIs(w, L"in") || JwIs(w, L"of")) {
                k = kcKeyword;
                if (JwIs(w, L"new")) pending = 4;
            } else if (JwIs(w, L"typeof") || JwIs(w, L"instanceof") ||
                       JwIs(w, L"delete") || JwIs(w, L"void")) {
                k = kcOperator;
            } else if (ts && JwIs(w, L"as")) {
                k = kcOperator;
                afterAs = true;
            } else if (ts && (JwIs(w, L"satisfies") || JwIs(w, L"keyof") ||
                              JwIs(w, L"infer") || JwIs(w, L"is") || JwIs(w, L"asserts") ||
                              JwIs(w, L"unique"))) {
                k = kcOperator;
            } else if (ts && JwIs(w, L"abstract")) {
                k = kcConst;
            } else if (ts && W.tsDecl.count(w)) {
                k = kcDeclKeyword;
                pending = 3;
                if (JwIs(w, L"interface")) ifacePending = true;
                if (JwIs(w, L"type") && !lastImport) inTypeAlias = true;
            } else if (JwIs(w, L"extends") || JwIs(w, L"implements")) {
                k = kcModifier;
                pending = 5;
            } else if (ts && W.tsModifier.count(w)) {
                k = kcModifier;
            } else if (JwIs(w, L"function")) {
                k = kcDeclKeyword;
                pending = 1;
            } else if (JwIs(w, L"class")) {
                k = kcDeclKeyword;
                pending = 2;
            } else if (W.control.count(w)) {
                k = kcKeyword;
            } else if (W.decl.count(w)) {
                k = kcDeclKeyword;
            } else if (W.modifier.count(w)) {
                k = kcModifier;
            } else if (W.accessor.count(w)) {
                k = kcPrimitive;
            } else if (W.builtinClass.count(w)) {
                k = kcType;
            } else if (W.builtinConst.count(w)) {
                k = kcKeyword;
            } else if (W.builtinFunc.count(w)) {
                k = nx < lim && t[nx] == L'(' ? kcMethodCall : kcDefault;
            }
            if (k == kcDefault) {
                if (afterAs) {
                    k = kcType;
                    afterAs = false;
                } else if (genDepth > 0 && w.size() == 1 && w[0] >= L'A' && w[0] <= L'Z') {
                    k = kcParam;
                } else if (pending == 1) {
                    k = kcMethodDecl;
                    pending = 0;
                    if (nx < lim && t[nx] == L'(') inParams = true;
                    else if (nx < lim && t[nx] == L'<') awaitingParen = true;
                } else if (pending == 4) {
                    k = kcMethodCall;
                    pending = 0;
                } else if (pending == 2 || pending == 3) {
                    k = kcClassName;
                    pending = 0;
                } else if (pending == 5) {
                    k = kcInherit;
                    pending = 0;
                } else if (ts && inTypeAlias && w[0] >= L'A' && w[0] <= L'Z') {
                    k = kcType;
                } else if (inParams && paramDepth == 1 && !inAnnotation) {
                    k = kcParam;
                } else if (nx < lim && (t[nx] == L'(' || t[nx] == L'<')) {
                    size_t open = nx;
                    if (t[nx] == L'<') {
                        size_t d = 0;
                        const size_t cap = nx + 512 < lim ? nx + 512 : lim;
                        while (open < cap) {
                            if (t[open] == L'<') d++;
                            else if (t[open] == L'>' && d > 0 && --d == 0) {
                                open++;
                                break;
                            }
                            open++;
                        }
                        open = skipWs(open);
                    }
                    if (ifaceDepth == (int)braces) {
                        k = kcDefault;
                    } else if (open < lim && t[open] == L'(') {
                        const size_t close = JsMatchParen(t, open, lim);
                        const size_t after = close < lim ? skipWs(close + 1) : lim;
                        if (after < lim && (t[after] == L'{' || (ts && t[after] == L':'))) {
                            k = kcMethodDecl;
                            inParams = true;
                        } else {
                            k = kcMethodCall;
                        }
                    }
                } else if (nx + 1 < lim && t[nx] == L'=' && t[nx + 1] == L'>') {
                    k = kcParam;
                } else if (nx < lim && t[nx] == L'=' && (nx + 1 >= lim || t[nx + 1] != L'=') &&
                           arrowAhead(nx)) {
                    k = kcMethodDecl;
                    awaitingParen = true;
                }
            }
            if (k != kcDefault) fill(i, e, k);
            if (k == kcParam && nx < lim && t[nx] == L':') inAnnotation = true;
            canEnd = !(k == kcKeyword || k == kcDeclKeyword || k == kcModifier || k == kcPrimitive ||
                       k == kcOperator);
            lastImport = JwIs(w, L"import");
            i = e;
            continue;
        }
        if (c == L'(') {
            if (awaitingParen) {
                awaitingParen = false;
                inParams = true;
                paramDepth = 1;
            } else if (inParams) {
                paramDepth++;
            } else if (arrowParens(i)) {
                inParams = true;
                paramDepth = 1;
            }
            pending = 0;
            canEnd = false;
            i++;
            continue;
        }
        if (c == L')') {
            if (inParams) {
                if (paramDepth > 0) paramDepth--;
                if (paramDepth == 0) {
                    inParams = false;
                    inAnnotation = false;
                }
            }
            canEnd = true;
            i++;
            continue;
        }
        if (c == L'{') {
            braces++;
            if (ifacePending) {
                ifaceDepth = braces;
                ifacePending = false;
            }
            if (paramDepth == 0) inParams = false;
            inAnnotation = false;
            pending = 0;
            canEnd = false;
            i++;
            continue;
        }
        if (c == L'}') {
            if (braces == 0) return i;
            if (ifaceDepth == (int)braces) ifaceDepth = -1;
            braces--;
            pending = 0;
            canEnd = true;
            i++;
            continue;
        }
        if (c == L'#' && i + 1 < lim && IsIdStart(t[i + 1])) {
            fill(i, i + 1, kcPunctuation);
            i++;
            canEnd = false;
            continue;
        }
        if (c == L'?' && i + 1 < lim && t[i + 1] == L'.') {
            fill(i, i + 2, kcAccessor);
            i += 2;
            canEnd = false;
            continue;
        }
        if (c == L'=' && i + 1 < lim && t[i + 1] == L'>') {
            fill(i, i + 2, kcKeyword);
            i += 2;
            canEnd = false;
            continue;
        }
        if (c == L':' && ternDepth > 0) {
            fill(i, i + 1, kcOperator);
            ternDepth--;
            i++;
            canEnd = false;
            continue;
        }
        if (c == L'?' && ifaceDepth == (int)braces && i + 1 < lim && t[i + 1] == L':') {
            fill(i, i + 1, kcConst);
            i++;
            canEnd = false;
            continue;
        }
        if (c == L'[' && i + 1 < lim && t[i + 1] == L']' && i > start && cls[i - 1] == kcType) {
            fill(i, i + 2, kcConst);
            i += 2;
            canEnd = true;
            continue;
        }
        if (ts && c == L'<' && (genDepth > 0 || genericAt(i))) {
            fill(i, i + 1, kcPunctuation);
            genDepth++;
            i++;
            canEnd = false;
            continue;
        }
        if (ts && c == L'>' && genDepth > 0) {
            fill(i, i + 1, kcPunctuation);
            genDepth--;
            i++;
            canEnd = false;
            continue;
        }
        if (c == L'?' && (i + 1 >= lim || t[i + 1] != L'?')) ternDepth++;
        if (c == L'[' || c == L']') {
            canEnd = c == L']';
            i++;
            continue;
        }
        if (c == L',' || c == L';') {
            fill(i, i + 1, kcSeparator);
            pending = 0;
            inAnnotation = false;
            if (c == L';' && braces == 0) {
                inTypeAlias = false;
                lastImport = false;
            }
            canEnd = false;
            i++;
            continue;
        }
        if (c == L'.') {
            if (i + 2 < lim && t[i + 1] == L'.' && t[i + 2] == L'.') {
                fill(i, i + 3, kcOperator);
                i += 3;
                canEnd = false;
                continue;
            }
            fill(i, i + 1, kcAccessor);
            canEnd = false;
            i++;
            continue;
        }
        const size_t len = opLen(i);
        if (len) {
            fill(i, i + len, kcOperator);
            i += len;
            canEnd = false;
            continue;
        }
        i++;
    }
    return lim;
}

static void TokenizeJs(const std::wstring& t, std::vector<uint8_t>& cls, bool ts) {
    const size_t n = t.size();
    cls.assign(n, kcDefault);
    size_t i = 0;
    while (i < n) {
        const size_t r = JsCode(t, i, n, cls, ts, 0);
        if (r >= n) break;
        i = r + 1;
    }
}

// Python Highlighting

struct PyWords {
    std::unordered_set<std::wstring_view> keyword, operatorWord, builtinFunc, builtinType,
        builtinError, constant, language;
};

static PyWords BuildPyWords() {
    PyWords w;
    BuildSet(w.keyword, L"as assert async await break case class continue def del elif else except "
                        L"finally for from global if import lambda match nonlocal pass raise return "
                        L"try while with yield");
    BuildSet(w.operatorWord, L"and in is not or");
    BuildSet(w.constant, L"True False None NotImplemented Ellipsis __debug__");
    BuildSet(w.language, L"self cls");
    BuildSet(w.builtinType, L"bool bytearray bytes complex dict float frozenset frozendict int list "
                            L"memoryview object sentinel set slice str tuple basestring long unicode "
                            L"List Dict Optional Set Tuple Any Union Callable Iterable Iterator Sequence "
                            L"Mapping MutableMapping Type IO Text");
    BuildSet(w.builtinError,
             L"ArithmeticError AssertionError AttributeError BaseException BlockingIOError "
             L"BrokenPipeError BufferError BytesWarning ChildProcessError ConnectionAbortedError "
             L"ConnectionRefusedError ConnectionResetError DeprecationWarning EnvironmentError "
             L"EOFError Exception FileExistsError FileNotFoundError FloatingPointError "
             L"FutureWarning GeneratorExit ImportError ImportWarning IndentationError IndexError "
             L"InterruptedError IOError IsADirectoryError KeyboardInterrupt KeyError LookupError "
             L"MemoryError ModuleNotFoundError NameError NotADirectoryError NotImplementedError "
             L"OSError OverflowError PendingDeprecationWarning PermissionError ProcessLookupError "
             L"RecursionError ReferenceError ResourceWarning RuntimeError RuntimeWarning StopIteration "
             L"StopAsyncIteration SyntaxError SyntaxWarning SystemError SystemExit TabError "
             L"TimeoutError TypeError UnboundLocalError UnicodeDecodeError UnicodeEncodeError "
             L"UnicodeTranslateError UnicodeWarning UserWarning ValueError Warning "
             L"ZeroDivisionError");
    BuildSet(w.builtinFunc, L"all abs any ascii bin callable chr classmethod compile delattr dir "
                            L"divmod enumerate eval filter format getattr globals hasattr hash help "
                            L"hex id input isinstance issubclass iter len locals map max min next oct "
                            L"open ord pow property range repr reversed round setattr sorted "
                            L"staticmethod sum super type vars zip aiter anext breakpoint compile "
                            L"exec print apply cmp coerce execfile intern raw_input reduce reload "
                            L"unichr xrange __import__");
    return w;
}

static const PyWords& PyWordList() {
    static PyWords w = BuildPyWords();
    return w;
}

static size_t PyCode(const std::wstring& t, size_t start, size_t lim, std::vector<uint8_t>& cls,
                     int depth, bool inF) {
    const PyWords& W = PyWordList();
    auto fill = [&](size_t a, size_t b, uint8_t k) {
        if (b > lim) b = lim;
        for (size_t q = a; q < b; q++) cls[q] = k;
    };
    auto skipWs = [&](size_t p) {
        while (p < lim && (t[p] == L' ' || t[p] == L'\t' || t[p] == L'\r' || t[p] == L'\n')) p++;
        return p;
    };
    auto escapes = [&](size_t a, size_t b) {
        for (size_t q = a; q < b; q++) {
            if (t[q] != L'\\' || q + 1 >= b) continue;
            size_t e = q + 2;
            if ((t[q + 1] == L'x' || t[q + 1] == L'u' || t[q + 1] == L'U') && q + 2 < b) {
                const int max = t[q + 1] == L'x' ? 2 : (t[q + 1] == L'u' ? 4 : 8);
                e = q + 2;
                for (int d = 0; d < max && e < b && iswxdigit((wint_t)t[e]); d++) e++;
            } else if (t[q + 1] >= L'0' && t[q + 1] <= L'7') {
                e = q + 2;
                for (int d = 0; d < 2 && e < b && t[e] >= L'0' && t[e] <= L'7'; d++) e++;
            }
            fill(q, e, kcEscape);
            q = e - 1;
        }
    };

    size_t i = start;
    size_t braces = 0;
    int pending = 0;
    int paramDepth = 0;
    bool inParams = false;
    bool inBase = false;
    bool lambdaParams = false;
    bool inAnnotation = false;
    bool pendingF = false;
    bool pendingRaw = false;

    while (i < lim) {
        const WCHAR c = t[i];
        if (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n') {
            i++;
            continue;
        }
        if (c == L'#') {
            size_t e = i + 1;
            while (e < lim && t[e] != L'\r' && t[e] != L'\n') e++;
            fill(i, e, kcComment);
            i = e;
            continue;
        }
        if (c == L'"' || c == L'\'') {
            const bool triple = i + 2 < lim && t[i + 1] == c && t[i + 2] == c;
            size_t b = i;
            while (b > start && (t[b - 1] == L' ' || t[b - 1] == L'\t')) b--;
            const bool doc = triple && (b <= start || t[b - 1] == L'\r' || t[b - 1] == L'\n');
            const bool fstr = pendingF;
            const bool raw = pendingRaw;
            pendingF = false;
            pendingRaw = false;
            if (doc) {
                size_t p = i + 3;
                while (p < lim && !(t[p] == c && p + 2 < lim && t[p + 1] == c && t[p + 2] == c)) p++;
                fill(i, p < lim ? p + 3 : lim, kcComment);
                i = p < lim ? p + 3 : lim;
                continue;
            }
            fill(i, i + (triple ? 3 : 1), kcStringQuote);
            size_t p = i + (triple ? 3 : 1);
            size_t seg = p;
            bool closed = false;
            while (p < lim) {
                if (!raw && t[p] == L'\\') {
                    p += 2;
                    continue;
                }
                if (t[p] == c) {
                    if (triple) {
                        if (p + 2 < lim && t[p + 1] == c && t[p + 2] == c) {
                            fill(seg, p, kcString);
                            escapes(seg, p);
                            fill(p, p + 3, kcStringQuote);
                            p += 3;
                            closed = true;
                            break;
                        }
                        p++;
                        continue;
                    }
                    fill(seg, p, kcString);
                    escapes(seg, p);
                    fill(p, p + 1, kcStringQuote);
                    p++;
                    closed = true;
                    break;
                }
                if (fstr && t[p] == L'{') {
                    if (p + 1 < lim && t[p + 1] == L'{') {
                        p += 2;
                        continue;
                    }
                    fill(seg, p, kcString);
                    escapes(seg, p);
                    const size_t close =
                        depth < 16 ? PyCode(t, p + 1, lim, cls, depth + 1, true) : lim;
                    if (close >= lim) {
                        p = lim;
                        break;
                    }
                    p = close + 1;
                    seg = p;
                    continue;
                }
                if (fstr && t[p] == L'}' && p + 1 < lim && t[p + 1] == L'}') {
                    p += 2;
                    continue;
                }
                p++;
            }
            if (!closed) {
                fill(seg, p, kcString);
                escapes(seg, p);
            }
            {
                const size_t nx = skipWs(p);
                if (nx < lim && t[nx] == L':' && braces > 0) {
                    const size_t ka = i + (triple ? 3 : 1);
                    const size_t kb = closed ? (triple ? p - 3 : p - 1) : p;
                    fill(ka, kb, kcKey);
                }
            }
            i = p;
            continue;
        }
        if ((c >= L'0' && c <= L'9') ||
            (c == L'.' && i + 1 < lim && t[i + 1] >= L'0' && t[i + 1] <= L'9')) {
            size_t e = i + 1;
            while (e < lim) {
                const WCHAR d = t[e];
                if (iswalnum((wint_t)d) || d == L'_') {
                    e++;
                    continue;
                }
                if (d == L'.' && !(e + 1 < lim && t[e + 1] == L'.')) {
                    e++;
                    continue;
                }
                if ((d == L'+' || d == L'-') && (t[e - 1] == L'e' || t[e - 1] == L'E')) {
                    e++;
                    continue;
                }
                break;
            }
            for (size_t q = i; q < e; q++) cls[q] = t[q] == L'.' ? kcSeparator : kcNumber;
            if (e - i > 1 && (t[e - 1] == L'j' || t[e - 1] == L'J')) cls[e - 1] = kcEntity;
            i = e;
            continue;
        }
        if (c == L'@') {
            size_t b = i;
            while (b > start && (t[b - 1] == L' ' || t[b - 1] == L'\t')) b--;
            if (b <= start || t[b - 1] == L'\r' || t[b - 1] == L'\n') {
                fill(i, i + 1, kcAnnotAt);
                size_t p = i + 1;
                while (p < lim) {
                    if (t[p] == L'_' || iswalnum((wint_t)t[p])) {
                        size_t e = p;
                        while (e < lim && (t[e] == L'_' || iswalnum((wint_t)t[e]))) e++;
                        fill(p, e, kcAnnotName);
                        p = e;
                        continue;
                    }
                    if (t[p] == L'.') {
                        p++;
                        continue;
                    }
                    break;
                }
                i = p;
                continue;
            }
        }
        if (c == L'_' || iswalpha((wint_t)c)) {
            size_t e = i;
            while (e < lim && (t[e] == L'_' || iswalnum((wint_t)t[e]))) e++;
            const std::wstring_view w(t.data() + i, e - i);
            const size_t nx = skipWs(e);
            if (w.size() <= 2 && e < lim && (t[e] == L'"' || t[e] == L'\'')) {
                bool ok = true, f = false, r = false;
                for (size_t k = 0; k < w.size(); k++) {
                    const WCHAR d = (WCHAR)towlower((wint_t)w[k]);
                    if (d == L'f') f = true;
                    else if (d == L'r') r = true;
                    else if (d != L'b' && d != L'u') ok = false;
                }
                if (ok && (w.size() == 1 || w[0] != w[1])) {
                    fill(i, e, kcPrimitive);
                    pendingF = f;
                    pendingRaw = r;
                    i = e;
                    continue;
                }
            }
            uint8_t k = kcDefault;
            if (W.constant.count(w)) {
                k = kcConst;
            } else if (W.language.count(w)) {
                k = kcThisSuper;
            } else if (JwIs(w, L"in")) {
                k = kcKeyword;
            } else if (JwIs(w, L"global") || JwIs(w, L"nonlocal")) {
                k = kcModifier;
            } else if (W.operatorWord.count(w)) {
                k = kcOperator;
            } else if (W.keyword.count(w)) {
                k = kcKeyword;
            } else if (W.builtinType.count(w) || W.builtinError.count(w)) {
                k = kcType;
            } else if (W.builtinFunc.count(w) && nx < lim && t[nx] == L'(') {
                k = kcMethodCall;
            }
            if (k == kcDefault) {
                if (pending == 1) {
                    const bool dunder = w.size() > 4 && w[0] == L'_' && w[1] == L'_' &&
                                        w[w.size() - 1] == L'_' && w[w.size() - 2] == L'_';
                    k = dunder ? kcMethodCall : kcMethodDecl;
                    pending = 0;
                    if (nx < lim && t[nx] == L'(') inParams = true;
                } else if (pending == 2) {
                    k = kcClassName;
                    pending = 0;
                    if (nx < lim && t[nx] == L'(') inBase = true;
                } else if (inBase) {
                    k = kcInherit;
                } else if (lambdaParams) {
                    k = kcParam;
                } else if (inParams && paramDepth == 1 && !inAnnotation) {
                    k = kcParam;
                } else if (nx < lim && t[nx] == L'(') {
                    k = kcMethodCall;
                }
            }
            if (k == kcKeyword) {
                if (JwIs(w, L"def")) pending = 1;
                else if (JwIs(w, L"class")) pending = 2;
                else if (JwIs(w, L"lambda")) lambdaParams = true;
            }
            if (k != kcDefault) fill(i, e, k);
            if (k == kcParam && nx < lim && t[nx] == L':') inAnnotation = true;
            i = e;
            continue;
        }
        if (c == L'(') {
            if (inParams) paramDepth++;
            pending = 0;
            i++;
            continue;
        }
        if (c == L')') {
            if (inParams) {
                if (paramDepth > 0) paramDepth--;
                if (paramDepth == 0) {
                    inParams = false;
                    inAnnotation = false;
                }
            }
            inBase = false;
            i++;
            continue;
        }
        if (c == L'{') {
            braces++;
            pending = 0;
            i++;
            continue;
        }
        if (c == L'}') {
            if (braces == 0) return i;
            braces--;
            i++;
            continue;
        }
        if (c == L':' && lambdaParams) {
            lambdaParams = false;
            i++;
            continue;
        }
        if (inF && c == L':' && braces == 0) {
            size_t p = i + 1;
            size_t d = 0;
            while (p < lim) {
                if (t[p] == L'{') d++;
                else if (t[p] == L'}') {
                    if (d == 0) break;
                    d--;
                }
                p++;
            }
            cls[i] = kcDefault;
            fill(i + 1, p, kcEscape);
            return p;
        }
        if (c == L'[' || c == L']') {
            i++;
            continue;
        }
        if (c == L',' || c == L';') {
            fill(i, i + 1, kcSeparator);
            pending = 0;
            inAnnotation = false;
            i++;
            continue;
        }
        if (c == L'.') {
            if (i + 2 < lim && t[i + 1] == L'.' && t[i + 2] == L'.') {
                fill(i, i + 3, kcConst);
                i += 3;
                continue;
            }
            fill(i, i + 1, kcAccessor);
            i++;
            continue;
        }
        {
            const WCHAR d1 = i + 1 < lim ? t[i + 1] : 0;
            const WCHAR d2 = i + 2 < lim ? t[i + 2] : 0;
            size_t len = 0;
            if ((c == L'*' && d1 == L'*') || (c == L'/' && d1 == L'/') || (c == L'<' && d1 == L'<') ||
                (c == L'>' && d1 == L'>') || (c == L'<' && d1 == L'=') || (c == L'>' && d1 == L'=') ||
                (c == L'=' && d1 == L'=') || (c == L'!' && d1 == L'=') || (c == L':' && d1 == L'=') ||
                (c == L'-' && d1 == L'>'))
                len = 2;
            if (len == 2 && d2 == L'=' && d1 == c && c != L'=') len = 3;
            if (!len && (c == L'+' || c == L'-' || c == L'*' || c == L'/' || c == L'%' ||
                         c == L'&' || c == L'|' || c == L'^' || c == L'~' || c == L'<' || c == L'>' ||
                         c == L'=' || c == L'@'))
                len = 1;
            if (len) {
                fill(i, i + len, kcOperator);
                i += len;
                continue;
            }
        }
        i++;
    }
    return lim;
}

static void TokenizePython(const std::wstring& t, std::vector<uint8_t>& cls) {
    const size_t n = t.size();
    cls.assign(n, kcDefault);
    size_t i = 0;
    while (i < n) {
        const size_t r = PyCode(t, i, n, cls, 0, false);
        if (r >= n) break;
        i = r + 1;
    }
}

// XML Highlighting

static void TokenizeXml(const std::wstring& t, std::vector<uint8_t>& cls) {
    const size_t n = t.size();
    cls.assign(n, kcDefault);

    auto fill = [&](size_t a, size_t b, uint8_t k) {
        if (b > n) b = n;
        for (size_t q = a; q < b; q++) cls[q] = k;
    };
    auto nameCh = [](WCHAR c) {
        return IsIdPart(c) || c == L':' || c == L'.' || c == L'-';
    };
    auto at = [&](size_t p, const WCHAR* s) {
        const size_t m = wcslen(s);
        return p + m <= n && t.compare(p, m, s) == 0;
    };
    auto entity = [&](size_t q, size_t* end) {
        size_t e = q + 1;
        const size_t s = e;
        if (e < n && t[e] == L'#') {
            e++;
            const bool hex = e < n && (t[e] == L'x' || t[e] == L'X');
            if (hex) e++;
            const size_t d = e;
            while (e < n && (hex ? iswxdigit((wint_t)t[e]) != 0 : IsDigitCh(t[e]))) e++;
            if (e == d) return false;
        } else {
            while (e < n && IsIdPart(t[e])) e++;
            if (e == s) return false;
        }
        if (e >= n || t[e] != L';') return false;
        *end = e + 1;
        return true;
    };
    auto refs = [&](size_t a, size_t b) {
        for (size_t q = a; q < b; q++) {
            size_t e = 0;
            if (t[q] != L'&' || !entity(q, &e)) continue;
            if (e > b) e = b;
            fill(q, e, kcEntity);
            fill(q, q + 1, kcPunctuation);
            fill(e - 1, e, kcSeparator);
            if (q + 1 < e && t[q + 1] == L'#') fill(q + 1, q + 2, kcPunctuation);
            if (q + 2 < e && (t[q + 2] == L'x' || t[q + 2] == L'X')) fill(q + 2, q + 3, kcPunctuation);
            q = e - 1;
        }
    };
    auto quar = [&](size_t p) {
        const WCHAR q0 = t[p];
        size_t e = p + 1;
        while (e < n) {
            const WCHAR d = t[e];
            if (d == q0) {
                e++;
                break;
            }
            if (d == L'\r' || d == L'\n') break;  // [keep] an unclosed quote must not flood the rest
            e++;
        }
        const bool closed = (e > p + 1 && t[e - 1] == q0);
        if (!closed) {
            fill(p, e, kcInvalid);
            return e;
        }
        fill(p, e, kcString);
        fill(p, p + 1, kcStringQuote);
        const size_t last = e - 1;
        fill(last, e, kcStringQuote);
        refs(p + 1, last);
        return e;
    };
    auto attrs = [&](size_t p, bool pi, bool xmlDecl) {
        while (p < n) {
            const WCHAR c = t[p];
            if (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n') {
                p++;
                continue;
            }
            if (c == L'>' || (c == L'/' && p + 1 < n && t[p + 1] == L'>') ||
                (c == L'?' && p + 1 < n && t[p + 1] == L'>')) {
                const size_t dlen = (c == L'>') ? 1 : 2;
                fill(p, p + dlen, kcPunctuation);
                return p + dlen;
            }
            if (c == L'=') {
                fill(p, p + 1, kcSeparator);
                p++;
                continue;
            }
            const size_t s = p;
            while (p < n && nameCh(t[p])) p++;
            if (p == s) {
                p++;
                continue;
            }
            fill(s, p, (pi && !xmlDecl) ? kcDefault : kcAttribute);
            for (size_t q = s; q < p; q++)
                if (t[q] == L':') fill(q, q + 1, kcSeparator);
            size_t q = p;
            while (q < n && (t[q] == L' ' || t[q] == L'\t')) q++;
            if (q >= n) break;
            if (t[q] != L'=') continue;
            fill(q, q + 1, kcSeparator);
            q++;
            while (q < n && (t[q] == L' ' || t[q] == L'\t')) q++;
            if (q < n && (t[q] == L'"' || t[q] == L'\'')) {
                p = quar(q);
                continue;
            }
            const size_t v = q;
            while (q < n && t[q] != L'>' && t[q] != L'<' && t[q] != L' ' && t[q] != L'\t' &&
                   t[q] != L'\r' && t[q] != L'\n' && !(t[q] == L'/' && q + 1 < n && t[q + 1] == L'>'))
                q++;
            if (q > v) {
                fill(v, q, kcString);
                refs(v, q);
            }
            p = q > v ? q : q + 1;
        }
        return p;
    };

    size_t i = 0;
    while (i < n) {
        const WCHAR c = t[i];
        if (c == L'&') {
            size_t e = 0;
            if (entity(i, &e)) {
                fill(i, e, kcEntity);
                fill(i, i + 1, kcPunctuation);
                fill(e - 1, e, kcSeparator);
                if (i + 1 < e && t[i + 1] == L'#') fill(i + 1, i + 2, kcPunctuation);
                if (i + 2 < e && (t[i + 2] == L'x' || t[i + 2] == L'X'))
                    fill(i + 2, i + 3, kcPunctuation);
                i = e;
                continue;
            }
            i++;
            continue;
        }
        if (c != L'<') {
            i++;
            continue;
        }
        if (at(i, L"<!--")) {
            size_t e = t.find(L"-->", i + 4);
            e = (e == std::wstring::npos) ? n : e + 3;
            fill(i, e, kcComment);
            i = e;
            continue;
        }
        if (at(i, L"<![CDATA[")) {
            size_t e = t.find(L"]]>", i + 9);
            fill(i, i + 3, kcPunctuation);
            fill(i + 3, i + 8, kcKeyword);
            fill(i + 8, i + 9, kcPunctuation);
            fill(i + 9, e == std::wstring::npos ? n : e, kcTextBlock);
            if (e != std::wstring::npos) fill(e, e + 3, kcPunctuation);
            i = e == std::wstring::npos ? n : e + 3;
            continue;
        }
        if (at(i, L"<!")) {
            fill(i, i + 2, kcPunctuation);
            size_t p = i + 2;
            const size_t s = p;
            while (p < n && nameCh(t[p])) p++;
            fill(s, p, kcPreproc);
            int depth = 0;
            while (p < n) {
                const WCHAR d = t[p];
                if (d == L'"' || d == L'\'') {
                    p = quar(p);
                    continue;
                }
                if (at(p, L"<!--")) {
                    size_t e = t.find(L"-->", p + 4);
                    e = (e == std::wstring::npos) ? n : e + 3;
                    fill(p, e, kcComment);
                    p = e;
                    continue;
                }
                if (d == L'[') {
                    depth++;
                } else if (d == L']') {
                    if (depth > 0) depth--;
                } else if (d == L'>' && depth == 0) {
                    fill(p, p + 1, kcPunctuation);
                    p++;
                    break;
                } else if (IsIdStart(d)) {
                    size_t e = p + 1;
                    while (e < n && IsIdPart(t[e])) e++;
                    const std::wstring_view dw(t.data() + p, e - p);
                    if (JwIs(dw, L"SYSTEM") || JwIs(dw, L"PUBLIC")) fill(p, e, kcKeyword);
                    p = e;
                    continue;
                }
                p++;
            }
            i = p;
            continue;
        }
        const bool pi = i + 1 < n && t[i + 1] == L'?';
        size_t p = i + 1 + (pi ? 1 : 0);
        fill(i, p, kcPunctuation);
        if (!pi && p < n && t[p] == L'/') {
            fill(p, p + 1, kcPunctuation);
            p++;
        }
        const size_t s = p;
        while (p < n && nameCh(t[p])) p++;
        if (p == s) {
            i++;
            continue;
        }
        const std::wstring_view nm(t.data() + s, p - s);
        fill(s, p, kcTag);
        for (size_t q = s; q < p; q++)
            if (t[q] == L':') fill(q, q + 1, kcSeparator);
        i = attrs(p, pi, pi && JwIs(nm, L"xml"));
    }
}

// HTML Highlighting

static void TokenizeCss(const std::wstring& t, std::vector<uint8_t>& cls);
static void TokenizeJs(const std::wstring& t, std::vector<uint8_t>& cls, bool ts);

static void TokenizeHtml(const std::wstring& t, std::vector<uint8_t>& cls) {
    TokenizeXml(t, cls);
    for (size_t q = 0; q + 2 < t.size(); q++)
        if (t[q] == L':' && t[q + 1] == L'/' && t[q + 2] == L'/' && cls[q] == kcString)
            for (size_t r = q; r < q + 3; r++) cls[r] = kcSeparator;

    const size_t n = t.size();
    for (size_t q = 0; q + 9 <= n; q++) {
        if (_wcsnicmp(t.c_str() + q, L"<!DOCTYPE", 9) != 0) continue;
        size_t p = q + 9;
        while (p < n && (t[p] == L' ' || t[p] == L'\t')) p++;
        const size_t ds = p;
        while (p < n && IsIdPart(t[p])) p++;
        for (size_t r = ds; r < p; r++) cls[r] = kcTag;
        q = p;
    }
    size_t i = 0;
    while (i < n) {
        if (t[i] != L'<') { i++; continue; }
        size_t p = i + 1;
        if (p < n && (t[p] == L'/' || t[p] == L'!')) { i++; continue; }
        while (p < n && (t[p] == L' ' || t[p] == L'\t' || t[p] == L'\r' || t[p] == L'\n')) p++;
        size_t nameStart = p;
        while (p < n && IsIdPart(t[p])) p++;
        if (p == nameStart) { i++; continue; }
        std::wstring name(t.data() + nameStart, p - nameStart);
        std::wstring low = name;
        for (WCHAR& c : low) if (c >= L'A' && c <= L'Z') c = (WCHAR)(c + 32);
        bool isStyle = (low == L"style");
        bool isScript = (low == L"script");
        if (!isStyle && !isScript) { i++; continue; }
        size_t gt = t.find(L'>', p);
        if (gt == std::wstring::npos) break;
        size_t contentStart = gt + 1;
        std::wstring closeTag = isStyle ? L"</style>" : L"</script>";
        size_t closePos = std::wstring::npos;
        for (size_t q = contentStart; q + closeTag.size() <= n; q++) {
            size_t k = 0;
            for (; k < closeTag.size(); k++) {
                WCHAR ch = t[q + k];
                if (ch >= L'A' && ch <= L'Z') ch = (WCHAR)(ch + 32);
                if (ch != closeTag[k]) break;
            }
            if (k == closeTag.size()) {
                closePos = q;
                break;
            }
        }
        size_t contentEnd = (closePos == std::wstring::npos) ? n : closePos;
        if (contentEnd > contentStart) {
            std::wstring sub = t.substr(contentStart, contentEnd - contentStart);
            std::vector<uint8_t> subCls;
            if (isStyle) TokenizeCss(sub, subCls);
            else TokenizeJs(sub, subCls, false);
            if (subCls.size() == sub.size()) {
                for (size_t q = 0; q < sub.size(); q++) {
                    if (contentStart + q < n) cls[contentStart + q] = subCls[q];
                }
            }
        }
        i = (closePos == std::wstring::npos) ? n : closePos + closeTag.size();
    }
}

// Rust Highlighting

struct RustWords {
    std::unordered_set<std::wstring_view> control, decl, modifier, primitive, literal, other,
        stdType;
};

static RustWords BuildRustWords() {
    RustWords w;
    BuildSet(w.control, L"if else match for while loop return break continue in await yield");
    BuildSet(w.decl, L"fn struct enum trait impl type mod use let const static macro_rules");
    BuildSet(w.modifier, L"pub mut unsafe async move ref extern dyn static const");
    BuildSet(w.primitive, L"bool char str i8 i16 i32 i64 i128 isize u8 u16 u32 u64 u128 usize f32 f64");
    BuildSet(w.literal, L"true false None Some Ok Err");
    BuildSet(w.other, L"self Self super crate where as");
    BuildSet(w.stdType, L"String Vec Option Result HashMap HashSet BTreeMap BTreeSet Box Rc Arc "
                       L"Cell RefCell Mutex RwLock Path PathBuf Cow Duration Instant");
    return w;
}

static const RustWords& RustWordList() {
    static RustWords w = BuildRustWords();
    return w;
}

static void TokenizeRust(const std::wstring& t, std::vector<uint8_t>& cls) {
    const size_t n = t.size();
    cls.assign(n, kcDefault);
    const RustWords& W = RustWordList();

    auto fill = [&](size_t a, size_t b, uint8_t k) {
        if (b > n) b = n;
        for (size_t q = a; q < b; q++) cls[q] = k;
    };
    auto escapeEnd = [&](size_t q, size_t lim) {
        size_t e = q + 1;
        if (e >= lim) return e;
        if (t[e] == L'u' || t[e] == L'U') {
            e++;
            if (e < lim && t[e] == L'{') {
                e++;
                while (e < lim && iswxdigit((wint_t)t[e])) e++;
                if (e < lim && t[e] == L'}') e++;
                return e;
            }
            for (int d = 0; d < 4 && e < lim && iswxdigit((wint_t)t[e]); d++) e++;
            return e;
        }
        if (t[e] == L'x') {
            e++;
            for (int d = 0; d < 2 && e < lim && iswxdigit((wint_t)t[e]); d++) e++;
            return e;
        }
        if (t[e] >= L'0' && t[e] <= L'7') {
            for (int d = 0; d < 3 && e < lim && t[e] >= L'0' && t[e] <= L'7'; d++) e++;
            return e;
        }
        return e + 1;
    };

    auto genericAt = [&](size_t p) {
        size_t b = p;
        while (b > 0 && (t[b - 1] == L' ' || t[b - 1] == L'\t')) b--;
        if (b == 0 || !IsIdPart(t[b - 1])) return false;
        int d = 0;
        for (size_t q = p; q < n; q++) {
            const WCHAR d2 = t[q];
            if (d2 == L'\r' || d2 == L'\n' || d2 == L';' || d2 == L'{' || d2 == L'"' ||
                d2 == L'\'')
                return false;
            if (d2 == L'<') d++;
            else if (d2 == L'>' && !(q > p && (t[q - 1] == L'-' || t[q - 1] == L'='))) {
                d--;
                if (d == 0) return true;
            }
        }
        return false;
    };

    size_t i = 0;
    int declKind = 0;
    bool inUse = false;
    bool implMode = false;
    int braceDepth = 0;
    int enumDepth = -1;
    bool enumPending = false;
    bool afterColonColon = false;
    int genDepth = 0;
    bool funcSig = false;
    int sigParens = 0;
    bool pendingClosure = false;
    bool closureParams = false;
    bool implHeader = false;
    while (i < n) {
        const WCHAR c = t[i];
        if (c == L'\r' || c == L'\n' || c == L' ' || c == L'\t') {
            i++;
            continue;
        }

        if (c == L'/' && i + 1 < n && t[i + 1] == L'/') {
            size_t e = i;
            while (e < n && t[e] != L'\r' && t[e] != L'\n') e++;
            fill(i, e, kcComment);
            i = e;
            continue;
        }
        if (c == L'/' && i + 1 < n && t[i + 1] == L'*') {
            size_t depth = 1;
            size_t e = i + 2;
            while (e < n && depth > 0) {
                if (e + 1 < n && t[e] == L'/' && t[e + 1] == L'*') {
                    depth++;
                    e += 2;
                } else if (e + 1 < n && t[e] == L'*' && t[e + 1] == L'/') {
                    depth--;
                    e += 2;
                } else {
                    e++;
                }
            }
            fill(i, e, kcComment);
            i = e;
            continue;
        }

        if (c == L'#') {
            size_t e = i;
            if (e + 1 < n && t[e + 1] == L'!') e++;
            if (e + 1 < n && t[e + 1] == L'[') {
                e += 2;
                int depth = 1;
                while (e < n && depth > 0) {
                    if (t[e] == L'[') depth++;
                    else if (t[e] == L']') depth--;
                    e++;
                }
                fill(i, e, kcPreproc);
                bool first = false;
                for (size_t p = i; p < e; p++) {
                    const WCHAR d = t[p];
                    if (d == L'#' || d == L'!') {
                        cls[p] = kcPunctuation;
                    } else if (d == L'[' || d == L']' || d == L'(' || d == L')') {
                        cls[p] = kcSection;
                        if (d == L'[') first = true;
                    } else if (d == L',') {
                        cls[p] = kcSeparator;
                    } else if (IsIdStart(d)) {
                        size_t r = p;
                        while (r < e && IsIdPart(t[r])) r++;
                        for (size_t x = p; x < r; x++) cls[x] = first ? kcMethodCall : kcDefault;
                        first = false;
                        p = r - 1;
                    }
                }
                i = e;
                continue;
            }
        }

        if (c == L'r' && i + 1 < n && (t[i + 1] == L'"' || t[i + 1] == L'#')) {
            size_t hashes = 0;
            size_t p = i + 1;
            while (p < n && t[p] == L'#') { hashes++; p++; }
                            if (p < n && t[p] == L'"') {
                p++;
                std::wstring needle;
                needle.push_back(L'"');
                for (size_t h = 0; h < hashes; h++) needle.push_back(L'#');
                size_t close = t.find(needle, p);
                size_t e = close == std::wstring::npos ? n : close + needle.size();
                fill(i, e, kcString);
                fill(i, i + 1, kcKeyword);
                fill(i + 1, i + 2 + hashes, kcPunctuation);
                if (close != std::wstring::npos) fill(close, e, kcPunctuation);
                i = e;
                continue;
            }
        }

        if (c == L'b' && i + 1 < n && (t[i + 1] == L'"' || t[i + 1] == L'\'')) {
            size_t e = i + 1;
            const WCHAR quote = t[e];
            e++;
            if (quote == L'"') {
                while (e < n) {
                    if (t[e] == L'\\' && e + 1 < n) { e += 2; continue; }
                    if (t[e] == L'"') { e++; break; }
                    if (t[e] == L'\r' || t[e] == L'\n') break;
                    e++;
                }
            } else {
                while (e < n) {
                    if (t[e] == L'\\' && e + 1 < n) { e += 2; continue; }
                    if (t[e] == L'\'') { e++; break; }
                    if (t[e] == L'\r' || t[e] == L'\n') break;
                    e++;
                }
            }
            fill(i, e, quote == L'\'' ? kcCharLit : kcString);
            fill(i, i + 1, kcPrimitive);
            fill(i + 1, i + 2, kcPunctuation);
            if (e > i + 2 && t[e - 1] == quote) fill(e - 1, e, kcPunctuation);
            if (quote == L'"') {
                for (size_t q = i + 2; q + 1 < e;) {
                    if (t[q] == L'\\') {
                        const size_t r = escapeEnd(q, e);
                        fill(q, r, kcEscape);
                        q = r;
                    } else q++;
                }
            }
            i = e;
            continue;
        }

        if (c == L'"') {
            size_t e = i + 1;
            while (e < n) {
                if (t[e] == L'\\' && e + 1 < n && t[e + 1] != L'\r' && t[e + 1] != L'\n') {
                    e += 2;
                    continue;
                }
                if (t[e] == L'"') { e++; break; }
                if (t[e] == L'\r' || t[e] == L'\n') break;
                e++;
            }
            fill(i, e, kcString);
            fill(i, i + 1, kcStringQuote);
            if (e > i + 1 && t[e - 1] == L'"') fill(e - 1, e, kcStringQuote);
            for (size_t q = i + 1; q + 1 < e;) {
                if (t[q] == L'\\') {
                    const size_t r = escapeEnd(q, e);
                    fill(q, r, kcEscape);
                    q = r;
                } else q++;
            }
            for (size_t p = i + 1; p + 1 < e; p++) {
                if (t[p] != L'{') continue;
                size_t r = p + 1;
                while (r < e && t[r] != L'}' && t[r] != L'\r' && t[r] != L'\n') r++;
                if (r < e && t[r] == L'}') {
                    fill(p, r + 1, kcKeyword);
                    p = r;
                }
            }
            i = e;
            continue;
        }

        if (c == L'\'') {
            if (i + 1 < n && IsIdStart(t[i + 1])) {
                size_t e = i + 1;
                while (e < n && IsIdPart(t[e])) e++;
                if (e < n && t[e] != L'\'') {
                    fill(i, e, kcConst);
                    i = e;
                    continue;
                }
            }
            size_t e = i + 1;
            while (e < n) {
                if (t[e] == L'\\' && e + 1 < n && t[e + 1] != L'\r' && t[e + 1] != L'\n') {
                    e += 2;
                    continue;
                }
                if (t[e] == L'\'') { e++; break; }
                if (t[e] == L'\r' || t[e] == L'\n') break;
                e++;
            }
            fill(i, e, kcCharLit);
            fill(i, i + 1, kcStringQuote);
            if (e > i + 1 && t[e - 1] == L'\'') fill(e - 1, e, kcStringQuote);
            for (size_t q = i + 1; q + 1 < e;) {
                if (t[q] == L'\\') {
                    const size_t r = escapeEnd(q, e);
                    fill(q, r, kcEscape);
                    q = r;
                } else q++;
            }
            i = e;
            continue;
        }

        if (IsDigitCh(c) || (c == L'.' && i + 1 < n && IsDigitCh(t[i + 1]))) {
            const bool hex = c == L'0' && i + 1 < n && (t[i + 1] == L'x' || t[i + 1] == L'X');
            size_t e = i + 1;
            while (e < n) {
                const WCHAR d = t[e];
                if ((d < 128 && iswalnum(d)) || d == L'_') {
                    e++;
                    continue;
                }
                if (d == L'.' && !(e + 1 < n && (t[e + 1] == L'.' || IsIdStart(t[e + 1])))) {
                    e++;
                    continue;
                }
                if ((d == L'+' || d == L'-') && !hex && (t[e - 1] == L'e' || t[e - 1] == L'E')) {
                    e++;
                    continue;
                }
                break;
            }
            size_t p2 = i;
            while (p2 < e && (IsDigitCh(t[p2]) || t[p2] == L'_' || t[p2] == L'.')) p2++;
            if (p2 < e && (t[p2] == L'u' || t[p2] == L'i' || t[p2] == L'f')) {
                fill(i, p2, kcNumber);
                fill(p2, e, kcKeyword);
            } else {
                fill(i, e, kcNumber);
            }
            i = e;
            continue;
        }

        if (c == L'{') {
            braceDepth++;
            implHeader = false;
            if (enumPending) {
                enumDepth = braceDepth;
                enumPending = false;
            }
            i++;
            continue;
        }
        if (c == L'}') {
            if (enumDepth == braceDepth) enumDepth = -1;
            if (braceDepth > 0) braceDepth--;
            i++;
            continue;
        }
        if (c == L':' && i + 1 < n && t[i + 1] == L':') {
            fill(i, i + 2, kcAccessor);
            afterColonColon = true;
            i += 2;
            continue;
        }
        if (c == L'-' && i + 1 < n && t[i + 1] == L'>') {
            fill(i, i + 2, kcSeparator);
            i += 2;
            continue;
        }
        if (c == L'(') {
            if (funcSig) sigParens++;
            i++;
            continue;
        }
        if (c == L')') {
            if (funcSig && sigParens > 0) {
                sigParens--;
                if (sigParens == 0) funcSig = false;
            }
            i++;
            continue;
        }
        if (c == L';') {
            inUse = false;
            i++;
            continue;
        }
        if (c == L'<' && (genDepth > 0 || genericAt(i) || (i + 1 < n && t[i + 1] == L'\''))) {
            fill(i, i + 1, kcPunctuation);
            genDepth++;
            i++;
            continue;
        }
        if (c == L'>' && genDepth > 0) {
            fill(i, i + 1, kcPunctuation);
            genDepth--;
            i++;
            continue;
        }

        if (IsIdStart(c)) {
            size_t e = i + 1;
            while (e < n && IsIdPart(t[e])) e++;
            std::wstring_view w(t.data() + i, e - i);
            size_t q = e;
            while (q < n && (t[q] == L' ' || t[q] == L'\t')) q++;
            const bool wasScope = afterColonColon;
            afterColonColon = false;
            const int pendingDecl = declKind;
            declKind = 0;
            uint8_t k = kcDefault;
            const bool caps = !w.empty() && w[0] >= L'A' && w[0] <= L'Z';
            if (!caps && !inUse && q < n && t[q] == L'=') {
                size_t r = q + 1;
                while (r < n && (t[r] == L' ' || t[r] == L'\t')) r++;
                if (r < n && t[r] == L'|') {
                    fill(i, e, kcMethodDecl);
                    pendingClosure = true;
                    i = e;
                    continue;
                }
            }
            if (pendingDecl == 1 || pendingDecl == 3) {
                k = kcClassName;
            } else if (pendingDecl == 2) {
                k = kcMethodDecl;
            } else if (JwIs(w, L"impl")) {
                k = kcDeclKeyword;
                implMode = true;
                implHeader = true;
            } else if (implMode && caps) {
                std::wstring_view nw;
                if (q < n) {
                    size_t r = q;
                    while (r < n && IsIdPart(t[r])) r++;
                    nw = std::wstring_view(t.data() + q, r - q);
                }
                k = JwIs(nw, L"for") ? kcKeyword : kcClassName;
                implMode = false;
            } else if (JwIs(w, L"for")) {
                k = kcControl;
                implMode = implHeader;
            } else if (JwIs(w, L"fn")) {
                k = kcDeclKeyword;
                declKind = 2;
                funcSig = true;
                sigParens = 0;
            } else if (JwIs(w, L"struct") || JwIs(w, L"enum") || JwIs(w, L"trait") ||
                       JwIs(w, L"union")) {
                k = kcDeclKeyword;
                declKind = 1;
                if (JwIs(w, L"enum")) enumPending = true;
            } else if (JwIs(w, L"type") || JwIs(w, L"mod")) {
                k = kcDeclKeyword;
                declKind = 1;
            } else if (JwIs(w, L"const") || JwIs(w, L"static")) {
                k = kcDeclKeyword;
                declKind = 3;
            } else if (JwIs(w, L"let")) {
                k = kcDeclKeyword;
                inUse = false;
            } else if (JwIs(w, L"use")) {
                k = kcDeclKeyword;
                inUse = true;
            } else if (JwIs(w, L"Self")) {
                k = kcKeyword;
            } else if (JwIs(w, L"crate")) {
                k = kcKeyword;
            } else if (JwIs(w, L"as")) {
                k = kcOperator;
            } else if (JwIs(w, L"self")) {
                k = (!inUse && q < n && (t[q] == L',' || t[q] == L')' || t[q] == L':')) ? kcParam
                                                                                     : kcThisSuper;
            } else if (JwIs(w, L"super")) {
                k = kcThisSuper;
            } else if (JwIs(w, L"true") || JwIs(w, L"false") || JwIs(w, L"Err")) {
                k = kcConst;
            } else if (W.literal.count(w)) {
                k = kcMethodCall;
            } else if (W.primitive.count(w)) {
                k = kcPrimitive;
            } else if (JwIs(w, L"in")) {
                k = kcOperator;
            } else if (W.control.count(w)) {
                k = kcControl;
            } else if (W.modifier.count(w)) {
                k = kcModifier;
            } else if (W.decl.count(w)) {
                k = kcDeclKeyword;
            } else if (e < n && t[e] == L'!') {
                fill(i, e + 1, kcMethodCall);
                i = e + 1;
                continue;
            } else if (enumDepth > 0 && braceDepth == enumDepth && caps) {
                k = kcKeyword;
            } else if (inUse) {
                k = caps ? (wasScope ? kcMethodCall : kcKeyword) : kcDefault;
            } else if (W.stdType.count(w)) {
                k = kcMethodCall;
            } else if (closureParams) {
                k = kcParam;
            } else if (caps) {
                k = kcKeyword;
            } else if (funcSig && sigParens > 0) {
                k = kcParam;
            } else if (q < n && t[q] == L'(' && !inUse) {
                k = kcMethodCall;
            }
            if (k != kcDefault) fill(i, e, k);
            i = e;
            continue;
        }

        if (c == L'|' && (pendingClosure || closureParams)) {
            fill(i, i + 1, kcSection);
            closureParams = !closureParams;
            pendingClosure = false;
            i++;
            continue;
        }
        if (c == L'.' && i + 1 < n && t[i + 1] == L'.') {
            const size_t len = (i + 2 < n && t[i + 2] == L'=') ? 3 : 2;
            fill(i, i + len, kcOperator);
            i += len;
            continue;
        }
        if (c == L'.') {
            fill(i, i + 1, kcAccessor);
            i++;
            continue;
        }

        i++;
    }
}

// Go Highlighting

struct GoWords {
    std::unordered_set<std::wstring_view> control, decl, modifier, primitive, literal, other;
};

static GoWords BuildGoWords() {
    GoWords w;
    BuildSet(w.control, L"if else for range return break continue goto fallthrough switch case default select defer");
    BuildSet(w.decl, L"func type var const package import");
    BuildSet(w.modifier, L"go");
    BuildSet(w.primitive, L"bool byte comparable complex64 complex128 error float32 float64 int int8 int16 int32 int64 rune string uint uint8 uint16 uint32 uint64 uintptr");
    BuildSet(w.literal, L"true false nil iota");
    BuildSet(w.other, L"make new append cap close complex copy delete imag len panic print println real recover");
    return w;
}

static const GoWords& GoWordList() {
    static GoWords w = BuildGoWords();
    return w;
}

static void TokenizeGo(const std::wstring& t, std::vector<uint8_t>& cls) {
    const size_t n = t.size();
    cls.assign(n, kcDefault);
    const GoWords& W = GoWordList();
    int declKind = 0;
    bool funcSig = false;
    int sigParens = 0;
    bool gotName = false;
    bool ifacePending = false;
    int ifaceDepth = -1;
    int braceDepth = 0;
    int funcState = 0;

    auto fill = [&](size_t a, size_t b, uint8_t k) {
        if (b > n) b = n;
        for (size_t q = a; q < b; q++) cls[q] = k;
    };
    auto escapeEnd = [&](size_t q, size_t lim) {
        size_t e = q + 1;
        if (e >= lim) return e;
        if (t[e] == L'u' || t[e] == L'U') {
            e++;
            if (e < lim && t[e] == L'{') {
                e++;
                while (e < lim && iswxdigit((wint_t)t[e])) e++;
                if (e < lim && t[e] == L'}') e++;
                return e;
            }
            int digits = (t[q + 1] == L'u') ? 4 : 8;
            for (int d = 0; d < digits && e < lim && iswxdigit((wint_t)t[e]); d++) e++;
            return e;
        }
        if (t[e] == L'x') {
            e++;
            for (int d = 0; d < 2 && e < lim && iswxdigit((wint_t)t[e]); d++) e++;
            return e;
        }
        return e + 1;
    };

    size_t i = 0;
    while (i < n) {
        const WCHAR c = t[i];
        if (c == L'\r' || c == L'\n' || c == L' ' || c == L'\t') {
            i++;
            continue;
        }

        if (c == L'/' && i + 1 < n && t[i + 1] == L'/') {
            size_t e = i;
            while (e < n && t[e] != L'\r' && t[e] != L'\n') e++;
            fill(i, e, kcComment);
            i = e;
            continue;
        }
        if (c == L'/' && i + 1 < n && t[i + 1] == L'*') {
            size_t e = i + 2;
            while (e < n) {
                if (e + 1 < n && t[e] == L'*' && t[e + 1] == L'/') { e += 2; break; }
                e++;
            }
            if (e > n) e = n;
            fill(i, e, kcComment);
            i = e;
            continue;
        }

        if (c == L'`') {
            size_t e = i + 1;
            while (e < n && t[e] != L'`') e++;
            if (e < n) e++;
            fill(i, e, kcString);
            fill(i, i + 1, kcPunctuation);
            if (e > i + 1) fill(e - 1, e, kcPunctuation);
            i = e;
            continue;
        }

        if (c == L'"') {
            size_t e = i + 1;
            while (e < n) {
                if (t[e] == L'\\' && e + 1 < n && t[e + 1] != L'\r' && t[e + 1] != L'\n') {
                    e += 2;
                    continue;
                }
                if (t[e] == L'"') { e++; break; }
                if (t[e] == L'\r' || t[e] == L'\n') break;
                e++;
            }
            fill(i, e, kcString);
            fill(i, i + 1, kcStringQuote);
            if (e > i + 1 && t[e - 1] == L'"') fill(e - 1, e, kcStringQuote);
            for (size_t q = i + 1; q + 1 < e;) {
                if (t[q] == L'\\') {
                    const size_t r = escapeEnd(q, e);
                    fill(q, r, kcEscape);
                    q = r;
                } else q++;
            }
            for (size_t q = i + 1; q + 1 < e; q++) {
                if (t[q] != L'%') continue;
                size_t r = q + 1;
                if (r < e && t[r] == L'%') {
                    q = r;
                    continue;
                }
                while (r < e && (wcschr(L"#0-+ .*", t[r]) != nullptr ||
                                 (t[r] >= L'0' && t[r] <= L'9')))
                    r++;
                if (r < e && iswalpha((wint_t)t[r])) {
                    fill(q, r + 1, kcKeyword);
                    q = r;
                }
            }
            i = e;
            continue;
        }

        if (c == L'\'') {
            size_t e = i + 1;
            while (e < n) {
                if (t[e] == L'\\' && e + 1 < n && t[e + 1] != L'\r' && t[e + 1] != L'\n') {
                    e += 2;
                    continue;
                }
                if (t[e] == L'\'') { e++; break; }
                if (t[e] == L'\r' || t[e] == L'\n') break;
                e++;
            }
            fill(i, e, kcCharLit);
            fill(i, i + 1, kcStringQuote);
            if (e > i + 1 && t[e - 1] == L'\'') fill(e - 1, e, kcStringQuote);
            for (size_t q = i + 1; q + 1 < e;) {
                if (t[q] == L'\\') {
                    const size_t r = escapeEnd(q, e);
                    fill(q, r, kcEscape);
                    q = r;
                } else q++;
            }
            i = e;
            continue;
        }

        if (IsDigitCh(c) || (c == L'.' && i + 1 < n && IsDigitCh(t[i + 1]))) {
            const bool hex = c == L'0' && i + 1 < n && (t[i + 1] == L'x' || t[i + 1] == L'X');
            size_t e = i + 1;
            while (e < n) {
                const WCHAR d = t[e];
                if ((d < 128 && iswalnum(d)) || d == L'_') {
                    e++;
                    continue;
                }
                if (d == L'.' && !(e + 1 < n && t[e + 1] == L'.')) {
                    e++;
                    continue;
                }
                if (d == L'+' || d == L'-') {
                    const WCHAR q = t[e - 1];
                    if ((!hex && (q == L'e' || q == L'E')) || (hex && (q == L'p' || q == L'P'))) {
                        e++;
                        continue;
                    }
                }
                break;
            }
            while (e < n && IsIdPart(t[e])) e++;
            fill(i, e, kcNumber);
            i = e;
            continue;
        }

        if (c == L'{') {
            braceDepth++;
            if (ifacePending) {
                ifaceDepth = braceDepth;
                ifacePending = false;
            }
            gotName = false;
            i++;
            continue;
        }
        if (c == L'}') {
            if (ifaceDepth == braceDepth) ifaceDepth = -1;
            if (braceDepth > 0) braceDepth--;
            gotName = false;
            i++;
            continue;
        }
        if (c == L'(') {
            if (funcSig && sigParens == 0 && funcState == 1) {
                size_t r = i + 1;
                while (r < n && (t[r] == L' ' || t[r] == L'\t')) r++;
                funcState = (r < n && t[r] == L')') ? 0 : 2;
                declKind = 0;
            }
            if (funcSig) sigParens++;
            gotName = false;
            i++;
            continue;
        }
        if (c == L')') {
            if (funcSig && sigParens > 0) {
                sigParens--;
                if (sigParens == 0) {
                    if (funcState == 2) {
                        funcState = 1;
                        declKind = 2;
                    } else {
                        funcSig = false;
                    }
                }
            }
            gotName = false;
            i++;
            continue;
        }
        if (c == L',') {
            gotName = false;
            i++;
            continue;
        }
        if (c == L':' && i + 1 < n && t[i + 1] == L'=') {
            size_t ls = t.find_last_of(L"\r\n", i);  // [keep] collapsed text uses \r only
            ls = (ls == std::wstring::npos) ? 0 : ls + 1;
            while (ls < i && (t[ls] == L' ' || t[ls] == L'\t')) ls++;
            if (t.compare(ls, 4, L"case") == 0) {
                fill(i + 1, i + 2, kcOperator);
                i++;
                continue;
            }
            fill(i, i + 2, kcOperator);
            i += 2;
            continue;
        }

        if (IsIdStart(c)) {
            size_t e = i + 1;
            while (e < n && IsIdPart(t[e])) e++;
            std::wstring_view w(t.data() + i, e - i);
            size_t q = e;
            while (q < n && (t[q] == L' ' || t[q] == L'\t')) q++;
            size_t b = i;
            while (b > 0 && (t[b - 1] == L' ' || t[b - 1] == L'\t')) b--;
            const int pendingDecl = declKind;
            declKind = 0;
            uint8_t k = kcDefault;
            if (pendingDecl == 1) {
                k = kcClassName;
            } else if (pendingDecl == 2) {
                k = kcMethodDecl;
                funcState = 0;
            } else if (JwIs(w, L"package") || JwIs(w, L"type")) {
                k = kcDeclKeyword;
                declKind = 1;
            } else if (JwIs(w, L"var") || JwIs(w, L"const") || JwIs(w, L"import")) {
                k = kcDeclKeyword;
            } else if (JwIs(w, L"func")) {
                k = kcDeclKeyword;
                declKind = 2;
                funcSig = true;
                sigParens = 0;
                funcState = 1;
                gotName = false;
            } else if (JwIs(w, L"interface")) {
                k = kcKeyword;
                ifacePending = true;
            } else if (JwIs(w, L"struct") || JwIs(w, L"map") || JwIs(w, L"chan") ||
                       JwIs(w, L"go")) {
                k = kcKeyword;
            } else if (JwIs(w, L"_")) {
                k = kcConst;
            } else if (W.control.count(w)) {
                k = kcControl;
            } else if (W.literal.count(w)) {
                k = kcConst;
            } else if (W.primitive.count(w)) {
                k = kcType;
            } else if (W.other.count(w)) {
                k = kcMethodCall;
            } else if (b > 0 && t[b - 1] == L'*' && w[0] >= L'A' && w[0] <= L'Z') {
                k = kcKeyword;
            } else if (funcSig && sigParens > 0) {
                if (gotName) {
                    k = kcKeyword;
                    gotName = false;
                } else {
                    k = kcParam;
                    gotName = true;
                }
            } else if (ifaceDepth == braceDepth && q < n && t[q] == L'(') {
                k = kcMethodDecl;
            } else if (q < n && t[q] == L'(') {
                k = kcMethodCall;
            } else if (b > 0 && t[b - 1] == L'(' && q < n && t[q] == L')' && w[0] >= L'A' &&
                       w[0] <= L'Z') {
                k = kcKeyword;
            } else if (e < n && t[e] == L'!') {
                k = kcMethodCall;
            }
            fill(i, e, k);
            i = e;
            continue;
        }

        if (c == L'.') {
            fill(i, i + 1, kcAccessor);
            i++;
            continue;
        }

        i++;
    }
}

// CSS Highlighting

static const std::unordered_set<std::wstring_view>& CssValueWords() {
    static std::unordered_set<std::wstring_view> s = [] {
        std::unordered_set<std::wstring_view> v;
        BuildSet(v, L"auto none inherit initial unset revert revert-layer normal bold bolder lighter "
                    L"italic oblique underline overline line-through center left right top bottom "
                    L"middle baseline flex block inline grid table absolute relative fixed sticky "
                    L"static hidden visible scroll clip solid dashed dotted double groove ridge inset "
                    L"outset transparent currentcolor pointer default cover contain repeat no-repeat "
                    L"nowrap wrap space-between space-around space-evenly stretch start end justify "
                    L"border-box content-box forwards backwards infinite ease linear ease-in ease-out "
                    L"ease-in-out alternate both running paused min-content max-content fit-content "
                    L"all serif sans-serif monospace cursive fantasy system-ui black white red green blue "
                    L"yellow orange purple gray grey silver maroon olive lime aqua teal navy fuchsia "
                    L"magenta pink brown gold violet indigo cyan");
        return v;
    }();
    return s;
}

static void TokenizeCss(const std::wstring& t, std::vector<uint8_t>& cls) {
    const size_t n = t.size();
    cls.assign(n, kcDefault);

    auto fill = [&](size_t a, size_t b, uint8_t k) {
        if (b > n) b = n;
        for (size_t q = a; q < b; q++) cls[q] = k;
    };
    auto ws = [&](size_t p) {
        while (p < n && (t[p] == L' ' || t[p] == L'\t' || t[p] == L'\r' || t[p] == L'\n')) p++;
        return p;
    };
    auto ident = [&](size_t p) {
        while (p < n && (IsIdPart(t[p]) || t[p] == L'-')) p++;
        return p;
    };
    auto str = [&](size_t p) {
        const WCHAR q0 = t[p];
        size_t e = p + 1;
        while (e < n) {
            const WCHAR d = t[e];
            if (d == L'\\' && e + 1 < n) {
                e += 2;
                continue;
            }
            if (d == q0) {
                e++;
                break;
            }
            if (d == L'\r' || d == L'\n') break;  // [keep] an unclosed quote must not flood the rest
            e++;
        }
        if (!(e > p + 1 && t[e - 1] == q0)) {
            fill(p, e, kcInvalid);
            return e;
        }
        const size_t last = e - 1;
        fill(p, e, kcString);
        fill(p, p + 1, kcStringQuote);
        fill(last, e, kcStringQuote);
        for (size_t q = p + 1; q + 1 < last; q++) {
            if (t[q] != L'\\') continue;
            size_t r = q + 2;
            if (q + 2 < last && iswxdigit((wint_t)t[q + 1]) != 0)
                while (r < last && r - q <= 6 && iswxdigit((wint_t)t[r]) != 0) r++;
            fill(q, r, kcEscape);
            q = r - 1;
        }
        return e;
    };
    auto number = [&](size_t p) {
        size_t e = p;
        while (e < n && IsDigitCh(t[e])) e++;
        if (e < n && t[e] == L'.' && e + 1 < n && IsDigitCh(t[e + 1])) {
            e++;
            while (e < n && IsDigitCh(t[e])) e++;
        }
        if (e < n && (t[e] == L'e' || t[e] == L'E')) {
            size_t g = e + 1;
            if (g < n && (t[g] == L'+' || t[g] == L'-')) g++;
            if (g < n && IsDigitCh(t[g])) {
                e = g;
                while (e < n && IsDigitCh(t[e])) e++;
            }
        }
        fill(p, e, kcNumber);
        if (e < n && t[e] == L'%') {
            fill(e, e + 1, kcKeyword);
            return e + 1;
        }
        size_t u = e;
        while (u < n && u - e < 4 && iswalpha((wint_t)t[u]) != 0) u++;
        if (u > e) fill(e, u, kcKeyword);
        return u > e ? u : e;
    };
    auto hex = [&](size_t p) {
        size_t e = p + 1;
        while (e < n && e - p <= 8 && iswxdigit((wint_t)t[e]) != 0) e++;
        if (e == p + 1) return p;
        fill(p, e, kcEntity);
        fill(p, p + 1, kcPunctuation);
        return e;
    };
    auto groupAt = [](const std::wstring_view& w) {
        if (JwIs(w, L"media") || JwIs(w, L"supports") || JwIs(w, L"container") ||
            JwIs(w, L"layer") || JwIs(w, L"document") || JwIs(w, L"scope") ||
            JwIs(w, L"starting-style") || JwIs(w, L"keyframes"))
            return true;
        // [keep] ends_with: the old wcsncmp read 10 chars against a 9-char word, so @-webkit-keyframes never matched
        return w.size() > 9 && w.ends_with(L"keyframes");
    };

    std::vector<char> modes;
    bool group = false;
    bool fontFamily = false;
    bool inAttrSel = false;
    int paren = 0;
    size_t i = 0;
    while (i < n) {
        const WCHAR c = t[i];
        if (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n') {
            i++;
            continue;
        }
        if (c == L'/' && i + 1 < n && t[i + 1] == L'*') {
            size_t e = t.find(L"*/", i + 2);
            e = (e == std::wstring::npos) ? n : e + 2;
            fill(i, e, kcComment);
            i = e;
            continue;
        }
        if (c == L'"' || c == L'\'') {
            i = str(i);
            continue;
        }
        if (c == L'{') {
            modes.push_back(group ? 0 : 1);
            group = false;
            paren = 0;
            i++;
            continue;
        }
        if (c == L'}') {
            if (!modes.empty()) modes.pop_back();
            group = false;
            paren = 0;
            i++;
            continue;
        }
        if (c == L';' || c == L',') {
            fill(i, i + 1, kcSeparator);
            if (c == L';') fontFamily = false;
            group = false;
            i++;
            continue;
        }
        if (c == L'(') {
            paren++;
            i++;
            continue;
        }
        if (c == L')') {
            if (paren > 0) paren--;
            i++;
            continue;
        }
        if (c == L'@') {
            const size_t e = ident(i + 1);
            group = groupAt(std::wstring_view(t.data() + i + 1, e - i - 1));
            fill(i, e, kcPreproc);
            fill(i, i + 1, kcPunctuation);
            i = e;
            continue;
        }

        if (!modes.empty() && modes.back()) {
            if (c == L'#') {
                const size_t e = hex(i);
                i = e > i ? e : i + 1;
                continue;
            }
            if (c == L'!') {
                const size_t q = ws(i + 1);
                const size_t e = ident(q);
                fill(i, e, kcKeyword);
                i = e > q ? e : i + 1;
                continue;
            }
            if (c == L'-' && i + 1 < n && IsDigitCh(t[i + 1])) {
                fill(i, i + 1, kcOperator);
                i++;
                continue;
            }
            if (IsDigitCh(c) || (c == L'.' && i + 1 < n && IsDigitCh(t[i + 1]))) {
                const size_t e = number(i);
                i = e > i ? e : i + 1;
                continue;
            }
            if (IsIdStart(c) || c == L'-') {
                const size_t e = ident(i);
                if (e == i) {
                    i++;
                    continue;
                }
                const std::wstring_view w(t.data() + i, e - i);
                const size_t q = ws(e);
                if (q < n && t[q] == L':') {
                    fill(i, e, kcProperty);
                    fontFamily = JwIs(w, L"font-family");
                    i = e;
                    continue;
                }
                if (q < n && t[q] == L'(') {
                    fill(i, e, (JwIs(w, L"and") || JwIs(w, L"or") || JwIs(w, L"not"))
                                   ? kcOperator
                                   : kcMethodCall);
                    i = e;
                    continue;
                }
                if (JwIs(w, L"-"))
                    fill(i, e, kcOperator);
                else if (CssValueWords().count(w))
                    fill(i, e, JwIs(w, L"none") ? kcConst : kcKeyword);
                else if (fontFamily)
                    fill(i, e, kcString);
                i = e;
                continue;
            }
            i++;
            continue;
        }

        if (IsDigitCh(c) || (c == L'.' && i + 1 < n && IsDigitCh(t[i + 1]))) {
            const size_t e = number(i);
            i = e > i ? e : i + 1;
            continue;
        }
        if (c == L'.') {
            const size_t e = ident(i + 1);
            if (e > i + 1) {
                fill(i, i + 1, kcPunctuation);
                fill(i + 1, e, kcAttribute);
                i = e;
                continue;
            }
            i++;
            continue;
        }
        if (c == L'#') {
            const size_t e = ident(i + 1);
            if (e > i + 1) {
                fill(i, i + 1, kcPunctuation);
                fill(i + 1, e, kcAttribute);
                i = e;
                continue;
            }
            i++;
            continue;
        }
        if (c == L':') {
            size_t p = i + 1;
            if (p < n && t[p] == L':') p++;
            const size_t e = ident(p);
            if (e > p) {
                fill(i, p, kcPunctuation);
                i = e;
                continue;
            }
            i = p;
            continue;
        }
        if (c == L'[') {
            inAttrSel = true;
            i++;
            continue;
        }
        if (c == L']') {
            inAttrSel = false;
            i++;
            continue;
        }
        if (IsIdStart(c) || c == L'-') {
            const size_t e = ident(i);
            if (e == i) {
                i++;
                continue;
            }
            const size_t q = ws(e);
            const std::wstring_view w(t.data() + i, e - i);
            if (q < n && t[q] == L'(') {
                fill(i, e, (JwIs(w, L"and") || JwIs(w, L"or") || JwIs(w, L"not"))
                               ? kcOperator
                               : kcMethodCall);
                i = e;
                continue;
            }
            if (paren > 0) {
                if (q < n && t[q] == L':') {
                    i = e;
                    continue;
                }
                fill(i, e, kcKeyword);
                i = e;
                continue;
            }
            if (inAttrSel)
                fill(i, e, kcAttribute);
            else if (JwIs(w, L"from") || JwIs(w, L"to"))
                fill(i, e, kcKeyword);
            else if (!group)
                fill(i, e, kcTag);
            i = e;
            continue;
        }
        i++;
    }
}

static void TokenizeLang(const LangCfg& L, const std::wstring& t,
                         std::vector<uint8_t>& cls) {
    if (L.flags & fCpp) {
        TokenizeCpp(t, cls, (L.flags & fC) != 0);
        return;
    }
    if (L.flags & fCSharp) {
        TokenizeCsharp(t, cls);
        return;
    }
    if (L.flags & fJson) {
        TokenizeJson(t, cls);
        return;
    }
    if (L.flags & fXml) {
        TokenizeXml(t, cls);
        return;
    }
    if (L.flags & fCss) {
        TokenizeCss(t, cls);
        return;
    }
    if (L.flags & fHtml) {
        TokenizeHtml(t, cls);
        return;
    }
    if (L.flags & (fJs | fTs)) {
        TokenizeJs(t, cls, (L.flags & fTs) != 0);
        return;
    }
    if (L.flags & fPython) {
        TokenizePython(t, cls);
        return;
    }
    if (L.flags & fRust) {
        TokenizeRust(t, cls);
        return;
    }
    if (L.flags & fGo) {
        TokenizeGo(t, cls);
        return;
    }
    if (L.flags & fJava) {
        TokenizeJava(t, cls);
        return;
    }
    cls.assign(t.size(), kcDefault);  // [keep] every language has its own tokenizer; generic pass removed
}

static void PaintPunct(const std::wstring& t, std::vector<uint8_t>& cls, int flags) {
    int depth = 0;
    for (size_t i = 0; i < t.size(); i++) {
        const WCHAR c = t[i];
        if (c == L'\r' || c == L'\n') {
            depth = 0;
            continue;
        }
        if (cls[i] == kcNumber) {
            if (c == L'.' && !(flags & fRust)) cls[i] = kcSeparator;
            continue;
        }
        if ((flags & fPython) && c == L'-' && i + 1 < t.size() && t[i + 1] == L'>') {
            cls[i] = kcSeparator;
            cls[i + 1] = kcSeparator;
            i++;
            continue;
        }
        if (cls[i] != kcDefault) continue;
        if (c == L'(' || c == L'[' || c == L'{') {
            depth++;
            cls[i] = kcSection;
        } else if (c == L')' || c == L']' || c == L'}') {
            if (depth > 0) depth--;
            cls[i] = kcSection;
        } else if ((c == L',' || c == L'.') && (flags & fHtml)) {
            continue;
        } else if (c == L',' || c == L';' || c == L'.') {
            cls[i] = kcSeparator;
        } else if (c == L':' && (flags & fPython)) {
            size_t q = i + 1;
            while (q < t.size() && (t[q] == L' ' || t[q] == L'\t')) q++;
            bool endLine = q >= t.size() || t[q] == L'\r' || t[q] == L'\n' || t[q] == L'#';
            if (!endLine) {
                size_t ls = t.find_last_of(L"\r\n", i);  // [keep] \r-only text; lambda search stays in the line
                ls = (ls == std::wstring::npos) ? 0 : ls + 1;
                if (std::wstring_view(t.data() + ls, i - ls).find(L"lambda") != std::wstring_view::npos) endLine = true;
            }
            cls[i] = endLine ? kcSection : kcSeparator;
        } else if (c == L':') {
            cls[i] = kcSeparator;
        } else if (c == L'=' || c == L'+' || c == L'*' || c == L'/' || c == L'%' ||
                   c == L'!' || c == L'&' || c == L'|' || c == L'?' || c == L'~' ||
                   c == L'^' || c == L'<' || c == L'>' ||
                   (c == L'-' && !(flags & (fCss | fXml | fHtml)))) {
            cls[i] = kcOperator;
        }
    }
}

static void Tokenize(const LangCfg& L, const std::wstring& t, std::vector<uint8_t>& cls) {
    TokenizeLang(L, t, cls);
    if (cls.size() == t.size()) PaintPunct(t, cls, L.flags);
}

static void CollapseBreaks(std::wstring& t) {
    size_t w = 0;
    for (size_t i = 0; i < t.size(); i++) {
        WCHAR ch = t[i];
        if (ch == L'\r' && i + 1 < t.size() && t[i + 1] == L'\n') {
            t[w++] = L'\r';
            i++;
        } else if (ch == L'\n') {
            t[w++] = L'\r';
        } else {
            t[w++] = ch;
        }
    }
    t.resize(w);
}

static LONG ExpectedEditorLength(EditorCtx* c) {
    LONG len = TextLenFast(c->edit);
    if (len > 200000) return len;
    LONG lines = (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0);
    if (lines <= 0) return 0;
    LONG idx = (LONG)SendMessageW(c->edit, EM_LINEINDEX, lines - 1, 0);
    if (idx < 0) return 0;
    return idx + (LONG)SendMessageW(c->edit, EM_LINELENGTH, idx, 0);
}

static bool ReadDocText(EditorCtx* c, LONG len, std::wstring& out, bool lenient = false) {
    const bool big = len > 200000;
    LONG totalLines = 0;
    if (!big) {
        totalLines = (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0);
        if (totalLines < 1) totalLines = 1;
    }
    size_t cap = big ? (size_t)len + (size_t)len / 8 + 4096
                     : (size_t)std::max<LONG>(len, 0) + (size_t)totalLines + 8;
    out.assign(cap, L'\0');
    LRESULT got = SendMessageW(c->edit, WM_GETTEXT, (WPARAM)cap, (LPARAM)&out[0]);
    if (big && got + 8 >= (LRESULT)cap) {  // [keep] short lines: retry at the all-breaks worst case
        cap = 2 * (size_t)len + 4096;
        out.assign(cap, L'\0');
        got = SendMessageW(c->edit, WM_GETTEXT, (WPARAM)cap, (LPARAM)&out[0]);
    }
    if (got < 0) got = 0;
    out.resize(std::min<size_t>((size_t)got, cap - 1));
    out.resize(wcsnlen(out.c_str(), out.size() + 1));
    CollapseBreaks(out);
    if (out.empty() && len > 0) return false;
    if ((LONG)out.size() == len) return true;
    const LONG lastExpected = ExpectedEditorLength(c);
    if (std::abs((long)out.size() - (long)lastExpected) <= 1) return true;
    if (len > (LONG)out.size()) {
        LONG br = 0;
        for (WCHAR ch : out)
            if (ch == L'\r') br++;
        if (std::abs((long)len - (long)out.size() - (long)br) <= 1) return true;
    }
    if (lenient && !out.empty() && std::abs((long)out.size() - (long)len) <= 64) return true;
    if (big) return false;

    out.clear();
    LONG lines = (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0);
    if (lines > 6000) return false;
    std::vector<WCHAR> buf;
    for (LONG v = 0; v < lines; v++) {
        LONG idx = (LONG)SendMessageW(c->edit, EM_LINEINDEX, v, 0);
        if (idx < 0) break;
        if ((LONG)out.size() < idx) out.append((size_t)(idx - (LONG)out.size()), L'\r');
        LONG ll = (LONG)SendMessageW(c->edit, EM_LINELENGTH, idx, 0);
        if (ll <= 0) continue;
        ll = std::min<LONG>(ll, 65000);
        buf.assign((size_t)ll + 2, 0);
        *(WORD*)buf.data() = (WORD)(ll + 1);
        LRESULT lineGot = SendMessageW(c->edit, EM_GETLINE, v, (LPARAM)buf.data());
        if (lineGot > 0) out.append(buf.data(), (size_t)std::min<LRESULT>(lineGot, ll));
    }
    return std::abs((long)out.size() - (long)lastExpected) <= 1;
}

static std::wstring DocName(HWND edit);

static std::wstring FirstLineText(HWND edit) {
    const int len = (int)SendMessageW(edit, EM_LINELENGTH, 0, 0);
    if (len <= 0 || len > 4000) return L"";
    std::wstring buf((size_t)len + 2, L'\0');
    *(WORD*)buf.data() = (WORD)(len + 1);
    const LRESULT got = SendMessageW(edit, EM_GETLINE, 0, (LPARAM)buf.data());
    if (got <= 0) return L"";
    buf.resize((size_t)std::min<LRESULT>(got, len));
    while (!buf.empty() && (buf.back() == L' ' || buf.back() == L'\t')) buf.pop_back();
    return buf;
}

static std::wstring TrimTitleMarks(const std::wstring& v) {
    static const WCHAR kMarks[] = L"* \u25CF\u2022\u26AB";
    std::wstring r = v;
    while (!r.empty() && wcschr(kMarks, r.front())) r.erase(0, 1);
    while (!r.empty() && wcschr(kMarks, r.back())) r.pop_back();
    return r;
}

static bool TitleIsFirstLine(HWND edit, const std::wstring& name) {
    if (!edit || name.empty()) return false;
    const std::wstring first = FirstLineText(edit);
    if (first.empty()) return false;
    return _wcsicmp(TrimTitleMarks(first).c_str(), TrimTitleMarks(name).c_str()) == 0;
}

static std::wstring DocNameFromTitle(const std::wstring& title) {
    std::wstring t = title;
    size_t p = std::wstring::npos;
    for (const WCHAR* sep : {L" - ", L" \u2013 ", L" \u2014 "}) {
        size_t q = t.rfind(sep);
        if (q != std::wstring::npos && (p == std::wstring::npos || q > p)) p = q;
    }
    if (p != std::wstring::npos) t.resize(p);
    while (!t.empty() && (t[0] == L'*' || t[0] == L' ' || t[0] == 0x25CF)) t.erase(0, 1);
    while (!t.empty() && t.back() == L' ') t.pop_back();
    return t;
}

static int DetectLangName(HWND edit, const std::wstring& t) {
    if (TitleIsFirstLine(edit, t)) return -1;
    if (TextLenFast(edit) == 0 && SendMessageW(edit, EM_GETMODIFY, 0, 0))
        return -1;
    size_t dot = t.rfind(L'.');
    if (dot == std::wstring::npos || dot + 1 >= t.size() || t.size() - dot > 9) return -1;
    std::wstring ext = t.substr(dot + 1);
    for (auto& ch : ext) ch = (WCHAR)towlower(ch);

    auto& langs = Langs();
    for (size_t i = 0; i < langs.size(); i++) {
        const WCHAR* q = langs[i].exts;
        while (*q) {
            while (*q == L' ') q++;
            const WCHAR* e = q;
            while (*e && *e != L' ') e++;
            if ((size_t)(e - q) == ext.size() && wcsncmp(q, ext.c_str(), ext.size()) == 0)
                return (int)i;
            q = e;
        }
    }
    return -1;
}

static int DetectLang(HWND edit) {
    // [keep] reuse DocName() for the title parsing
    std::wstring t = DocName(edit);
    return DetectLangName(edit, t);
}

// Shortcuts

enum ScCat { scCatBasic, scCatRich, scCatMulti, scCatCount };

static const WCHAR* const kScCatNames[scCatCount] = {L"Basic Editing", L"Rich Languages Editing",
                                                     L"Multi-cursor Editing"};

static const WCHAR* const kScCatKeys[scCatCount] = {L"Shortcuts.BasicEditing",
                                                    L"Shortcuts.RichLanguagesEditing",
                                                    L"Shortcuts.MultiCursorEditing"};

enum ScCmd {
    scDeleteLine,
    scCutLine,
    scCopyLine,
    scInsertBelow,
    scInsertAbove,
    scMoveUp,
    scMoveDown,
    scCopyUp,
    scCopyDown,
    scToggleLineComment,
    scToggleBlockComment,
    scSelectLine,
    scIndent,
    scOutdent,
    scJumpBracket,
    scScrollUp,
    scScrollDown,
    scGoToLineStart,
    scGoToLineEnd,
    scTrim,
    scCursorAbove,
    scCursorBelow,
    scCount
};

struct ScEntry {
    ScCmd cmd;
    PCWSTR key;
    PCWSTR name;
    int cat;
};

static const ScEntry kScEntries[] = {
    {scDeleteLine, L"DeleteLine", L"Delete Line", scCatBasic},
    {scCutLine, L"CutLine", L"Cut line (empty selection)", scCatBasic},
    {scCopyLine, L"CopyLine", L"Copy line (empty selection)", scCatBasic},
    {scInsertBelow, L"InsertLineBelow", L"Insert Line Below", scCatBasic},
    {scInsertAbove, L"InsertLineAbove", L"Insert Line Above", scCatBasic},
    {scMoveUp, L"MoveLineUp", L"Move Line Up", scCatBasic},
    {scMoveDown, L"MoveLineDown", L"Move Line Down", scCatBasic},
    {scCopyUp, L"CopyLineUp", L"Copy Line Up", scCatBasic},
    {scCopyDown, L"CopyLineDown", L"Copy Line Down", scCatBasic},
    {scToggleLineComment, L"ToggleLineComment", L"Toggle Line Comment", scCatBasic},
    {scSelectLine, L"SelectLine", L"Select Line", scCatBasic},
    {scIndent, L"IndentLine", L"Indent Line", scCatBasic},
    {scOutdent, L"OutdentLine", L"Outdent Line", scCatBasic},
    {scJumpBracket, L"JumpToBracket", L"Jump to Matching Bracket", scCatBasic},
    {scScrollUp, L"ScrollLineUp", L"Scroll Line Up", scCatBasic},
    {scScrollDown, L"ScrollLineDown", L"Scroll Line Down", scCatBasic},
    {scGoToLineStart, L"GoToLineStart", L"Go to Beginning of Line", scCatBasic},
    {scGoToLineEnd, L"GoToLineEnd", L"Go to End of Line", scCatBasic},
    {scToggleBlockComment, L"ToggleBlockComment", L"Toggle Block Comment", scCatRich},
    {scTrim, L"TrimTrailingWhitespace", L"Trim Trailing Whitespace", scCatRich},
    {scCursorAbove, L"InsertCursorAbove", L"Insert Cursor Above", scCatMulti},
    {scCursorBelow, L"InsertCursorBelow", L"Insert Cursor Below", scCatMulti},
};

static_assert((int)(sizeof(kScEntries) / sizeof(kScEntries[0])) == (int)scCount,
              "shortcut table out of sync with ScCmd");

constexpr UINT kScCtrl = 1;
constexpr UINT kScShift = 2;
constexpr UINT kScAlt = 4;
constexpr UINT kScWin = 8;
constexpr size_t kScMaxChars = 32000000;

struct ScStroke {
    UINT mods = 0;
    UINT vk = 0;
    bool ok = false;
};

struct ScBind {
    ScStroke a;
    ScStroke b;
};

static std::mutex g_scMutex;
static ScBind g_scBind[scCount];
static std::wstring g_scText[scCount];

static std::wstring ScLower(std::wstring_view s) {
    std::wstring r(s);
    for (WCHAR& c : r) c = (WCHAR)towlower(c);
    return r;
}

static bool ScModifier(const std::wstring& w, UINT& mods) {
    if (w == L"ctrl" || w == L"control") {
        mods |= kScCtrl;
    } else if (w == L"shift") {
        mods |= kScShift;
    } else if (w == L"alt") {
        mods |= kScAlt;
    } else if (w == L"win" || w == L"windows") {
        mods |= kScWin;
    } else {
        return false;
    }
    return true;
}

static UINT ScVk(const std::wstring& w) {
    if (w.size() == 1) {
        const WCHAR c = w[0];
        if (c >= L'a' && c <= L'z') return (UINT)(c - L'a' + L'A');
        if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) return (UINT)c;
        if (c == L'/') return VK_OEM_2;
        if (c == L'\\') return VK_OEM_5;
        if (c == L'[') return VK_OEM_4;
        if (c == L']') return VK_OEM_6;
        if (c == L'=' || c == L'+') return VK_OEM_PLUS;
        if (c == L'-') return VK_OEM_MINUS;
        if (c == L',') return VK_OEM_COMMA;
        if (c == L'.') return VK_OEM_PERIOD;
        if (c == L';') return VK_OEM_1;
        if (c == L'\'') return VK_OEM_7;
        if (c == L'`') return VK_OEM_3;
        return 0;
    }
    if (w.find_first_not_of(L'\\') == std::wstring::npos) return VK_OEM_5;
    struct ScName {
        PCWSTR name;
        UINT vk;
    };
    static const ScName names[] = {
        {L"space", VK_SPACE},        {L"tab", VK_TAB},           {L"enter", VK_RETURN},
        {L"return", VK_RETURN},      {L"backspace", VK_BACK},    {L"back", VK_BACK},
        {L"delete", VK_DELETE},      {L"del", VK_DELETE},        {L"insert", VK_INSERT},
        {L"ins", VK_INSERT},         {L"escape", VK_ESCAPE},     {L"esc", VK_ESCAPE},
        {L"up", VK_UP},              {L"down", VK_DOWN},         {L"left", VK_LEFT},
        {L"right", VK_RIGHT},        {L"home", VK_HOME},         {L"end", VK_END},
        {L"pageup", VK_PRIOR},       {L"pagedown", VK_NEXT},     {L"numpad0", VK_NUMPAD0},
        {L"numpad1", VK_NUMPAD1},    {L"numpad2", VK_NUMPAD2},   {L"numpad3", VK_NUMPAD3},
        {L"numpad4", VK_NUMPAD4},    {L"numpad5", VK_NUMPAD5},   {L"numpad6", VK_NUMPAD6},
        {L"numpad7", VK_NUMPAD7},    {L"numpad8", VK_NUMPAD8},   {L"numpad9", VK_NUMPAD9},
        {L"numpadmultiply", VK_MULTIPLY}, {L"numpadadd", VK_ADD}, {L"numpadsubtract", VK_SUBTRACT},
        {L"numpaddivide", VK_DIVIDE}, {L"numpaddecimal", VK_DECIMAL},
    };
    for (const ScName& n : names) {
        if (w == n.name) return n.vk;
    }
    if (w.size() >= 2 && w.size() <= 3 && w[0] == L'f') {
        int n = 0;
        for (size_t i = 1; i < w.size(); i++) {
            if (w[i] < L'0' || w[i] > L'9') return 0;
            n = n * 10 + (w[i] - L'0');
        }
        if (n >= 1 && n <= 24) return VK_F1 + (UINT)(n - 1);
    }
    return 0;
}

static bool ScParseStroke(const std::wstring& s, ScStroke& out) {
    out = {};
    std::vector<std::wstring> parts;
    size_t i = 0;
    while (true) {
        size_t j = s.find(L'+', i);
        if (j == std::wstring::npos) j = s.size();
        parts.push_back(ScLower(std::wstring_view(s).substr(i, j - i)));
        if (j >= s.size()) break;
        i = j + 1;
    }
    if (parts.size() < 2) return false;
    const UINT vk = ScVk(parts.back());
    if (!vk) return false;
    UINT mods = 0;
    for (size_t k = 0; k + 1 < parts.size(); k++) {
        if (!ScModifier(parts[k], mods)) return false;
    }
    if (!mods) return false;
    out.mods = mods;
    out.vk = vk;
    out.ok = true;
    return true;
}

static ScBind ScParse(const std::wstring& text) {
    ScBind b;
    std::vector<std::wstring> strokes;
    size_t p = 0;
    while (p < text.size()) {
        while (p < text.size() && iswspace(text[p])) p++;
        size_t q = p;
        while (q < text.size() && !iswspace(text[q])) q++;
        if (q > p) strokes.push_back(text.substr(p, q - p));
        p = q;
    }
    if (strokes.empty() || strokes.size() > 2) return b;
    if (!ScParseStroke(strokes[0], b.a)) return ScBind{};
    if (strokes.size() == 2 && !ScParseStroke(strokes[1], b.b)) return ScBind{};
    return b;
}

// [keep] booleans are stored as numbers, read them with Wh_GetIntSetting
static bool SettingOn(PCWSTR name) {
    return Wh_GetIntSetting(name) != 0;
}

static void LoadShortcuts() {
    g_scEnabled = SettingOn(L"Shortcuts.Enabled");
    ScBind binds[scCount];
    std::wstring texts[scCount];
    for (const ScEntry& e : kScEntries) {
        // [keep] StringSetting frees itself; legacy setting names never shipped
        const std::wstring path = std::wstring(kScCatKeys[e.cat]) + L"." + e.key;
        auto v = WindhawkUtils::StringSetting::make(path.c_str());
        std::wstring t = v.get();
        binds[e.cmd] = ScParse(t);
        texts[e.cmd] = std::move(t);
    }
    std::lock_guard<std::mutex> lk(g_scMutex);
    for (int i = 0; i < scCount; i++) {
        g_scBind[i] = binds[i];
        g_scText[i] = std::move(texts[i]);
    }
}

struct ScDoc {
    std::wstring t;
    size_t s = 0;
    size_t e = 0;
};

struct ScBlock {
    size_t start = 0;
    size_t end = 0;
    size_t cont = 0;
};

struct ScSpan {
    size_t start;
    size_t end;
};

struct ScMap {
    size_t start;
    size_t end;
    size_t newStart;
    size_t pivot;
    long long delta;
};

static bool ScReadDoc(HWND h, ScDoc& d) {
    const LONG len = TextLenFast(h);
    if (len < 0 || (size_t)len > kScMaxChars) return false;
    std::wstring text((size_t)len + 1, L'\0');
    GETTEXTEX gt{};
    gt.cb = (DWORD)(((size_t)len + 1) * sizeof(WCHAR));
    gt.flags = GT_DEFAULT;
    gt.codepage = 1200;
    const LRESULT got = SendMessageW(h, EM_GETTEXTEX, (WPARAM)&gt, (LPARAM)&text[0]);
    if (got < 0) return false;
    text.resize((size_t)got);
    CollapseBreaks(text);
    CHARRANGE cr{};
    SendMessageW(h, EM_EXGETSEL, 0, (LPARAM)&cr);
    LONG s = cr.cpMin;
    LONG e = cr.cpMax;
    if (s < 0) s = 0;
    if (e < 0) e = 0;
    if (s > e) std::swap(s, e);
    d.t = std::move(text);
    d.s = std::min((size_t)s, d.t.size());
    d.e = std::min((size_t)e, d.t.size());
    return true;
}

static size_t ScLineStart(const std::wstring& t, size_t p) {
    if (p > t.size()) p = t.size();
    while (p > 0 && t[p - 1] != L'\r') p--;
    return p;
}

static size_t ScLineEnd(const std::wstring& t, size_t p) {
    if (p > t.size()) p = t.size();
    const size_t i = t.find(L'\r', p);
    return i == std::wstring::npos ? t.size() : i;
}

static ScBlock ScBlockOf(const std::wstring& t, size_t s, size_t e) {
    ScBlock b;
    b.start = ScLineStart(t, s);
    size_t last = e > s ? e - 1 : s;
    if (last < b.start) last = b.start;
    b.end = ScLineEnd(t, last);
    if (b.end < b.start) b.end = b.start;
    b.cont = b.end < t.size() ? b.end + 1 : b.end;
    return b;
}

static std::vector<ScSpan> ScLines(const std::wstring& t, const ScBlock& b) {
    std::vector<ScSpan> v;
    size_t p = b.start;
    while (true) {
        const size_t le = ScLineEnd(t, p);
        v.push_back({p, le});
        if (le >= b.end) break;
        p = le + 1;
    }
    return v;
}

static size_t ScMapOff(const std::vector<ScMap>& m, size_t off) {
    if (m.empty()) return off;
    for (const ScMap& x : m) {
        if (off < x.start) return x.newStart;
        if (off <= x.end) {
            size_t r = x.newStart + (off - x.start);
            if (off > x.pivot) r = (size_t)std::max<long long>(0, (long long)r + x.delta);
            return r;
        }
    }
    const ScMap& x = m.back();
    return (size_t)std::max<long long>(0, (long long)(x.newStart + (off - x.start)) + x.delta);
}

static void ScReplace(HWND h, size_t start, size_t end, const std::wstring& text, size_t selS,
                      size_t selE) {
    CHARRANGE cr{(LONG)start, (LONG)end};
    SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&cr);
    SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)text.c_str());
    cr.cpMin = (LONG)selS;
    cr.cpMax = (LONG)selE;
    SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&cr);
    SendMessageW(h, EM_SCROLLCARET, 0, 0);
}

static std::wstring ScClipText(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size() * 2);
    for (WCHAR ch : s) {
        if (ch == L'\r') out += L"\r\n";
        else out += ch;
    }
    return out;
}

static bool ScSetClipboard(HWND owner, const std::wstring& text) {
    if (!OpenClipboard(owner)) {
        if (!OpenClipboard(nullptr)) return false;
    }
    EmptyClipboard();
    const size_t bytes = (text.size() + 1) * sizeof(WCHAR);
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!mem) {
        CloseClipboard();
        return false;
    }
    void* p = GlobalLock(mem);
    if (p) {
        memcpy(p, text.c_str(), bytes);
        GlobalUnlock(mem);
    }
    if (!SetClipboardData(CF_UNICODETEXT, mem)) {
        GlobalFree(mem);
        CloseClipboard();
        return false;
    }
    CloseClipboard();
    return true;
}

static void ScCommentTokens(HWND h, const WCHAR*& line, const WCHAR*& open, const WCHAR*& close) {
    line = L"//";
    open = L"/*";
    close = L"*/";
    const int lang = DetectLang(h);
    if (lang < 0 || (size_t)lang >= Langs().size()) return;
    const int f = Langs()[(size_t)lang].flags;
    if (f & fPython) {
        line = L"#";
        open = L"\"\"\"";
        close = L"\"\"\"";
    } else if (f & fXml || f & fHtml) {
        line = nullptr;
        open = L"<!--";
        close = L"-->";
    } else if (f & fCss) {
        line = nullptr;
    }
}

static bool ScBracket(WCHAR c, WCHAR& mate, int& dir) {
    if (c == L'(') {
        mate = L')';
        dir = 1;
    } else if (c == L')') {
        mate = L'(';
        dir = -1;
    } else if (c == L'[') {
        mate = L']';
        dir = 1;
    } else if (c == L']') {
        mate = L'[';
        dir = -1;
    } else if (c == L'{') {
        mate = L'}';
        dir = 1;
    } else if (c == L'}') {
        mate = L'{';
        dir = -1;
    } else {
        return false;
    }
    return true;
}

static void ScJumpBracket(HWND h, const ScDoc& d) {
    const std::wstring& t = d.t;
    size_t p = d.s;
    WCHAR ch = 0, mate = 0;
    int dir = 0;
    if (p < t.size() && ScBracket(t[p], mate, dir)) {
        ch = t[p];
    } else if (p > 0 && ScBracket(t[p - 1], mate, dir)) {
        ch = t[p - 1];
        p--;
    } else {
        return;
    }
    constexpr size_t kMax = 1000000;
    size_t steps = 0;
    int depth = 0;
    if (dir > 0) {
        for (size_t i = p; i < t.size() && steps < kMax; i++, steps++) {
            if (t[i] == ch) {
                depth++;
            } else if (t[i] == mate && --depth == 0) {
                CHARRANGE cr{(LONG)i, (LONG)i};
                SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&cr);
                SendMessageW(h, EM_SCROLLCARET, 0, 0);
                return;
            }
        }
        return;
    }
    for (size_t i = p + 1; i-- > 0 && steps < kMax; steps++) {
        if (t[i] == ch) {
            depth++;
        } else if (t[i] == mate && --depth == 0) {
            CHARRANGE cr{(LONG)i, (LONG)i};
            SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&cr);
            SendMessageW(h, EM_SCROLLCARET, 0, 0);
            return;
        }
    }
}

static bool MultiCaretAdd(EditorCtx* c, int dir);
static void MultiCaretClear(EditorCtx* c);

static void ScRun(EditorCtx* c, int cmd) {
    c->selProgUntil = GetTickCount64() + 500;
    HWND h = c->edit;
    if (!h || !IsWindow(h)) return;
    for (const ScEntry& e : kScEntries) {
        if (e.cmd == cmd) {
            c->actText = std::wstring(L"Shortcut: ") + e.name;
            c->actUntil = GetTickCount64() + 4000;
            break;
        }
    }
    if (cmd == scScrollUp || cmd == scScrollDown) {
        SendMessageW(h, EM_LINESCROLL, 0, cmd == scScrollUp ? -1 : 1);
        return;
    }
    if (cmd == scCursorAbove || cmd == scCursorBelow) {
        MultiCaretAdd(c, cmd == scCursorAbove ? -1 : 1);
        return;
    }
    ScDoc d;
    if (!ScReadDoc(h, d)) return;
    const std::wstring& t = d.t;
    const size_t s = d.s;
    const size_t e = d.e;
    const ScBlock b = ScBlockOf(t, s, e);
    switch (cmd) {
        case scDeleteLine: {
            if (b.cont > b.start) {
                ScReplace(h, b.start, b.cont, L"", b.start, b.start);
            } else if (b.start > 0) {
                ScReplace(h, b.start - 1, b.end, L"", b.start - 1, b.start - 1);
            }
            return;
        }
        case scCutLine: {
            if (b.cont > b.start) {
                ScSetClipboard(h, ScClipText(t.substr(b.start, b.cont - b.start)));
                ScReplace(h, b.start, b.cont, L"", b.start, b.start);
            } else if (b.start > 0) {
                ScSetClipboard(h, ScClipText(t.substr(b.start, b.end - b.start)));
                ScReplace(h, b.start - 1, b.end, L"", b.start - 1, b.start - 1);
            } else {
                ScSetClipboard(h, ScClipText(t.substr(b.start, b.end - b.start)));
                ScReplace(h, b.start, b.end, L"", b.start, b.start);
            }
            return;
        }
        case scCopyLine: {
            if (b.cont > b.start) {
                ScSetClipboard(h, ScClipText(t.substr(b.start, b.cont - b.start)));
            } else {
                ScSetClipboard(h, ScClipText(t.substr(b.start, b.end - b.start)));
            }
            return;
        }
        case scInsertBelow: {
            const size_t at = ScLineEnd(t, s);
            ScReplace(h, at, at, L"\r", at + 1, at + 1);
            return;
        }
        case scInsertAbove: {
            const size_t at = ScLineStart(t, s);
            ScReplace(h, at, at, L"\r", at, at);
            return;
        }
        case scMoveUp: {
            if (b.start == 0) return;
            const size_t ps = ScLineStart(t, b.start - 1);
            std::wstring cur = t.substr(b.start, b.end - b.start);
            std::wstring prev = t.substr(ps, b.start - ps);
            if (!prev.empty() && prev.back() == L'\r') prev.pop_back();
            std::wstring nw = cur + L"\r" + prev;
            if (b.cont > b.end) nw += L'\r';
            const long long shift = (long long)(b.start - ps);
            ScReplace(h, ps, b.cont, nw, (size_t)((long long)s - shift),
                      (size_t)((long long)e - shift));
            return;
        }
        case scMoveDown: {
            if (b.cont >= t.size()) return;
            const size_t ne = ScLineEnd(t, b.cont);
            std::wstring cur = t.substr(b.start, b.end - b.start);
            std::wstring next = t.substr(b.cont, ne - b.cont);
            std::wstring nw = next + L"\r" + cur;
            if (ne < t.size()) nw += L'\r';
            const long long shift = (long long)next.size() + 1;
            ScReplace(h, b.start, ne < t.size() ? ne + 1 : ne, nw, s + (size_t)shift,
                      e + (size_t)shift);
            return;
        }
        case scCopyUp: {
            std::wstring blk = t.substr(b.start, b.cont - b.start);
            if (blk.empty()) return;
            if (b.cont == b.end) blk += L'\r';
            ScReplace(h, b.start, b.start, blk, s + blk.size(), e + blk.size());
            return;
        }
        case scCopyDown: {
            std::wstring blk = t.substr(b.start, b.cont - b.start);
            if (blk.empty()) return;
            if (b.cont == b.end) blk = L"\r" + blk;
            ScReplace(h, b.cont, b.cont, blk, s, e);
            return;
        }
        case scSelectLine: {
            const size_t ls = ScLineStart(t, s);
            const size_t lastOff = e > s ? e - 1 : s;
            const size_t le = ScLineEnd(t, lastOff);
            const size_t end = le < t.size() ? le + 1 : le;
            CHARRANGE cr{(LONG)ls, (LONG)end};
            SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&cr);
            SendMessageW(h, EM_SCROLLCARET, 0, 0);
            return;
        }
        case scGoToLineStart: {
            MultiCaretClear(c);
            const size_t pos = ScLineStart(d.t, d.s);
            CHARRANGE cr{(LONG)pos, (LONG)pos};
            SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&cr);
            SendMessageW(h, EM_SCROLLCARET, 0, 0);
            return;
        }
        case scGoToLineEnd: {
            MultiCaretClear(c);
            const size_t pos = ScLineEnd(d.t, d.s);
            CHARRANGE cr{(LONG)pos, (LONG)pos};
            SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&cr);
            SendMessageW(h, EM_SCROLLCARET, 0, 0);
            return;
        }
        case scJumpBracket:
            ScJumpBracket(h, d);
            return;
        case scIndent:
        case scOutdent: {
            const std::vector<ScSpan> lines = ScLines(t, b);
            std::wstring out;
            std::vector<ScMap> map;
            for (const ScSpan& L : lines) {
                size_t ins = L.start;
                while (ins < L.end && (t[ins] == L' ' || t[ins] == L'\t')) ins++;
                std::wstring text(t, L.start, L.end - L.start);
                long long delta = 0;
                if (cmd == scIndent) {
                    if (ins < L.end) {
                        text.insert(0, L"    ");
                        delta = 4;
                    }
                } else {
                    size_t rem = 0;
                    while (rem < 4 && L.start + rem < L.end && t[L.start + rem] == L' ') rem++;
                    if (rem) {
                        text.erase(0, rem);
                        delta = -(long long)rem;
                    }
                }
                map.push_back({L.start, L.end, out.size() + b.start, L.start, delta});
                out.append(text);
                if (L.end < b.cont) out.push_back(L'\r');
            }
            ScReplace(h, b.start, b.cont, out, ScMapOff(map, s), ScMapOff(map, e));
            return;
        }
        case scTrim: {
            ScBlock tb = b;
            if (s == e) {
                tb.start = 0;
                tb.end = t.size();
                tb.cont = t.size();
            }
            const std::vector<ScSpan> lines = ScLines(t, tb);
            std::wstring out;
            std::vector<ScMap> map;
            for (const ScSpan& L : lines) {
                size_t cut = L.end;
                while (cut > L.start && (t[cut - 1] == L' ' || t[cut - 1] == L'\t')) cut--;
                std::wstring text(t, L.start, cut - L.start);
                map.push_back({L.start, L.end, out.size() + tb.start, cut, -(long long)(L.end - cut)});
                out.append(text);
                if (L.end < tb.cont) out.push_back(L'\r');
            }
            ScReplace(h, tb.start, tb.cont, out, ScMapOff(map, s), ScMapOff(map, e));
            return;
        }
        case scToggleLineComment: {
            const WCHAR *tok = nullptr, *open = nullptr, *close = nullptr;
            ScCommentTokens(h, tok, open, close);
            if (!tok || !*tok) return;
            const std::wstring token = tok;
            const std::vector<ScSpan> lines = ScLines(t, b);
            std::vector<size_t> ins(lines.size());
            bool any = false, all = true;
            for (size_t i = 0; i < lines.size(); i++) {
                size_t p = lines[i].start;
                while (p < lines[i].end && (t[p] == L' ' || t[p] == L'\t')) p++;
                ins[i] = p;
                if (p >= lines[i].end) continue;
                any = true;
                if (t.compare(p, token.size(), token) != 0) all = false;
            }
            if (!any) return;
            std::wstring out;
            std::vector<ScMap> map;
            for (size_t i = 0; i < lines.size(); i++) {
                const ScSpan& L = lines[i];
                const size_t p = ins[i];
                std::wstring text(t, L.start, L.end - L.start);
                long long delta = 0;
                if (p < L.end) {
                    if (all) {
                        text.erase(p - L.start, token.size());
                        delta = -(long long)token.size();
                        if (p + token.size() < L.end && t[p + token.size()] == L' ') {
                            text.erase(p - L.start, 1);
                            delta -= 1;
                        }
                    } else {
                        text.insert(p - L.start, token + L" ");
                        delta = (long long)token.size() + 1;
                    }
                }
                map.push_back({L.start, L.end, out.size() + b.start, p, delta});
                out.append(text);
                if (L.end < b.cont) out.push_back(L'\r');
            }
            ScReplace(h, b.start, b.cont, out, ScMapOff(map, s), ScMapOff(map, e));
            return;
        }
        case scToggleBlockComment: {
            const WCHAR *tok = nullptr, *open = nullptr, *close = nullptr;
            ScCommentTokens(h, tok, open, close);
            if (!open || !*open || !close || !*close) return;
            const std::wstring o = open;
            const std::wstring cl = close;
            if (s == e) {
                ScReplace(h, s, e, o + cl, s + o.size(), s + o.size());
                return;
            }
            const std::wstring sel = t.substr(s, e - s);
            if (sel.size() >= o.size() + cl.size() && sel.compare(0, o.size(), o) == 0 &&
                sel.compare(sel.size() - cl.size(), cl.size(), cl) == 0) {
                const std::wstring inner = sel.substr(o.size(), sel.size() - o.size() - cl.size());
                ScReplace(h, s, e, inner, s + inner.size(), s + inner.size());
            } else {
                ScReplace(h, s, e, o + sel + cl, s + o.size() + sel.size() + cl.size(), s + o.size() + sel.size() + cl.size());
            }
            return;
        }
        default:
            return;
    }
}

static bool ScHandleKeyImpl(EditorCtx* c, UINT vk) {
    if (!g_scEnabled) return false;
    switch (vk) {
        case VK_SHIFT: case VK_CONTROL: case VK_MENU: case VK_LSHIFT: case VK_RSHIFT:
        case VK_LCONTROL: case VK_RCONTROL: case VK_LMENU: case VK_RMENU: case VK_LWIN: case VK_RWIN:
        case 0xFF:
            return false;
    }
    const UINT mods = (GetAsyncKeyState(VK_CONTROL) < 0 ? kScCtrl : 0) |
                      (GetAsyncKeyState(VK_SHIFT) < 0 ? kScShift : 0) |
                      (GetAsyncKeyState(VK_MENU) < 0 ? kScAlt : 0) |
                      ((GetAsyncKeyState(VK_LWIN) < 0 || GetAsyncKeyState(VK_RWIN) < 0) ? kScWin : 0);
    ScBind binds[scCount];
    {
        std::lock_guard<std::mutex> lk(g_scMutex);
        for (int i = 0; i < scCount; i++) binds[i] = g_scBind[i];
    }
    const ULONGLONG now = GetTickCount64();
    const int pend = c->scPend;
    c->scPend = -1;
    if (pend >= 0 && pend < scCount && now <= c->scPendUntil) {
        if (pend == scCutLine || pend == scCopyLine) {
            CHARRANGE cr{};
            SendMessageW(c->edit, EM_EXGETSEL, 0, (LPARAM)&cr);
            if (cr.cpMin != cr.cpMax) return false;
        }
        const ScBind& pb = binds[pend];
        if (pb.a.ok && pb.b.ok && pb.b.mods == mods && pb.b.vk == vk) {
            c->scSwallow = now + 50;
            ScRun(c, pend);
            return true;
        }
    }
    for (int i = 0; i < scCount; i++) {
        const ScBind& b = binds[i];
        if (!b.a.ok || b.a.mods != mods || b.a.vk != vk) continue;
        if (i == scCutLine || i == scCopyLine) {
            CHARRANGE cr{};
            SendMessageW(c->edit, EM_EXGETSEL, 0, (LPARAM)&cr);
            if (cr.cpMin != cr.cpMax) continue;
        }
        c->scSwallow = now + 50;
        if (b.b.ok) {
            c->scPend = i;
            c->scPendUntil = now + 2000;
            return true;
        }
        ScRun(c, i);
        return true;
    }
    return false;
}

static bool ScHandleKey(EditorCtx* c, UINT vk) {
    const bool r = ScHandleKeyImpl(c, vk);
    if (r && GetAsyncKeyState(VK_MENU) < 0) {
        INPUT in[2] = {};
        in[0].type = in[1].type = INPUT_KEYBOARD;
        in[0].ki.wVk = in[1].ki.wVk = 0xFF;
        in[1].ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(2, in, sizeof(INPUT));
    }
    return r;
}

static bool ScCatHasItems(int cat) {
    for (const ScEntry& e : kScEntries) {
        if (e.cat == cat && g_scBind[e.cmd].a.ok) return true;
    }
    return false;
}

// Markers

static void HashLines(const std::wstring& t, std::vector<uint64_t>& h) {
    h.clear();
    const uint64_t kBasis = 1469598103934665603ULL;
    uint64_t x = kBasis;
    for (wchar_t ch : t) {
        if (ch == L'\r') {
            h.push_back(x);
            x = kBasis;
            continue;
        }
        x ^= (uint64_t)(uint16_t)ch;
        x *= 1099511628211ULL;
    }
    h.push_back(x);
}

struct LineDiff {
    std::vector<uint8_t> aDel;
    std::vector<uint8_t> bIns;
    // [keep] skip exact-diff retries after a failure (see DiffRange)
    bool skipBigExact = false;
    bool bigExactFailed = false;
};

static void MarkAll(LineDiff& out, int a0, int a1, int b0, int b1) {
    for (int i = a0; i < a1; i++) out.aDel[(size_t)i] = 1;
    for (int j = b0; j < b1; j++) out.bIns[(size_t)j] = 1;
}

static bool MyersRange(const uint64_t* A, int a0, int a1, const uint64_t* B, int b0, int b1,
                       int maxD, LineDiff& out) {
    const int n = a1 - a0, m = b1 - b0;
    const int D = std::min(maxD, n + m);
    const int off = D + 1;
    std::vector<int> V((size_t)(2 * D + 3), 0);
    std::vector<std::vector<int>> trace;
    int found = -1;
    for (int d = 0; d <= D && found < 0; d++) {
        std::vector<int> snap((size_t)(2 * d + 3));
        for (int k = -(d + 1); k <= d + 1; k++) snap[(size_t)(k + d + 1)] = V[(size_t)(off + k)];
        trace.push_back(std::move(snap));
        for (int k = -d; k <= d; k += 2) {
            int x;
            if (k == -d || (k != d && V[(size_t)(off + k - 1)] < V[(size_t)(off + k + 1)]))
                x = V[(size_t)(off + k + 1)];
            else
                x = V[(size_t)(off + k - 1)] + 1;
            int y = x - k;
            while (x < n && y < m && A[a0 + x] == B[b0 + y]) {
                x++;
                y++;
            }
            V[(size_t)(off + k)] = x;
            if (x >= n && y >= m) {
                found = d;
                break;
            }
        }
    }
    if (found < 0) return false;

    int x = n, y = m;
    for (int d = found; d >= 0; d--) {
        const std::vector<int>& v = trace[(size_t)d];
        auto at = [&](int k) { return v[(size_t)(k + d + 1)]; };
        int k = x - y;
        int prevk;
        if (k == -d || (k != d && at(k - 1) < at(k + 1)))
            prevk = k + 1;
        else
            prevk = k - 1;
        int prevx = at(prevk);
        int prevy = prevx - prevk;
        while (x > prevx && y > prevy) {
            x--;
            y--;
        }
        if (d > 0) {
            if (x == prevx)
                out.bIns[(size_t)(b0 + prevy)] = 1;
            else
                out.aDel[(size_t)(a0 + prevx)] = 1;
        }
        x = prevx;
        y = prevy;
    }
    return true;
}

static void DiffRange(const uint64_t* A, int a0, int a1, const uint64_t* B, int b0, int b1,
                      LineDiff& out, int depth) {
    while (a0 < a1 && b0 < b1 && A[a0] == B[b0]) {
        a0++;
        b0++;
    }
    while (a0 < a1 && b0 < b1 && A[a1 - 1] == B[b1 - 1]) {
        a1--;
        b1--;
    }
    if (a0 == a1 || b0 == b1) {
        MarkAll(out, a0, a1, b0, b1);
        return;
    }
    const int n = a1 - a0, m = b1 - b0;
    const int cap = (int)std::clamp<int64_t>(40000000LL / (n + m), 64, 3000);
    // [keep] skip the expensive exact diff after it failed (MarkerTick retries every 32nd run)
    const bool expensive = std::min(cap, n + m) > 1000;
    if (!(expensive && out.skipBigExact)) {
        if (MyersRange(A, a0, a1, B, b0, b1, cap, out)) return;
        if (expensive) out.bigExactFailed = true;
    }

    if (depth < 24) {
        std::unordered_map<uint64_t, int> ua, ub;
        for (int i = a0; i < a1; i++) {
            auto it = ua.find(A[i]);
            if (it == ua.end()) ua[A[i]] = i; else it->second = -1;
        }
        for (int j = b0; j < b1; j++) {
            auto it = ub.find(B[j]);
            if (it == ub.end()) ub[B[j]] = j; else it->second = -1;
        }
        std::vector<std::pair<int, int>> anchors;
        for (int i = a0; i < a1; i++) {
            auto it = ua.find(A[i]);
            if (it->second != i) continue;
            auto jt = ub.find(A[i]);
            if (jt != ub.end() && jt->second >= 0) anchors.push_back({i, jt->second});
        }
        if (!anchors.empty()) {
            std::vector<int> tailJ, tailIdx, prev(anchors.size(), -1);
            for (size_t t = 0; t < anchors.size(); t++) {
                int j = anchors[t].second;
                size_t p = (size_t)(std::lower_bound(tailJ.begin(), tailJ.end(), j) - tailJ.begin());
                if (p > 0) prev[t] = tailIdx[p - 1];
                if (p == tailJ.size()) {
                    tailJ.push_back(j);
                    tailIdx.push_back((int)t);
                } else {
                    tailJ[p] = j;
                    tailIdx[p] = (int)t;
                }
            }
            std::vector<int> chain;
            for (int t = tailIdx.back(); t >= 0; t = prev[(size_t)t]) chain.push_back(t);
            std::reverse(chain.begin(), chain.end());
            int pa = a0, pb = b0;
            for (int t : chain) {
                DiffRange(A, pa, anchors[(size_t)t].first, B, pb, anchors[(size_t)t].second, out,
                          depth + 1);
                pa = anchors[(size_t)t].first + 1;
                pb = anchors[(size_t)t].second + 1;
            }
            DiffRange(A, pa, a1, B, pb, b1, out, depth + 1);
            return;
        }
    }
    MarkAll(out, a0, a1, b0, b1);
}

static void BuildMarkers(const LineDiff& d, int nOld, int nNew, std::vector<uint8_t>& state,
                         std::vector<uint32_t>& del) {
    state.assign((size_t)nNew, 0);
    del.clear();
    int i = 0, j = 0;
    while (i < nOld || j < nNew) {
        bool delA = i < nOld && d.aDel[(size_t)i];
        bool insB = j < nNew && d.bIns[(size_t)j];
        if (!delA && !insB) {
            if (i >= nOld || j >= nNew) break;
            i++;
            j++;
            continue;
        }
        int dc = 0, ic = 0, j0 = j;
        while (i < nOld && d.aDel[(size_t)i]) {
            i++;
            dc++;
        }
        while (j < nNew && d.bIns[(size_t)j]) {
            j++;
            ic++;
        }
        int mod = std::min(dc, ic);
        for (int t = 0; t < ic; t++) state[(size_t)(j0 + t)] = t < mod ? 2 : 1;
        if (dc > ic && (del.empty() || del.back() != (uint32_t)j)) del.push_back((uint32_t)j);
    }
}

static bool IsSavedName(const std::wstring& n) {
    if (n.empty() || _wcsnicmp(n.c_str(), L"untitled", 8) == 0) return false;
    size_t dot = n.rfind(L'.');
    return dot != std::wstring::npos && dot + 1 < n.size();
}

static std::wstring DocName(HWND edit) {
    HWND top = GetAncestor(edit, GA_ROOT);
    if (!top) return L"";
    WCHAR buf[512] = {};
    GetWindowTextW(top, buf, 511);
    return DocNameFromTitle(buf);
}

static const std::wstring& TopTitle(EditorCtx* c) {
    const ULONGLONG now = GetTickCount64();
    if (c->titleAt && now - c->titleAt < 1000) return c->titleText;
    HWND top = GetAncestor(c->edit, GA_ROOT);
    WCHAR buf[512] = {};
    if (top) GetWindowTextW(top, buf, 511);
    c->titleText = buf;
    c->titleAt = now ? now : 1;
    return c->titleText;
}

static void MarkerResetState(EditorCtx* c) {
    c->mkHave = c->mkFrozen = c->mkUserEdit = c->mkReload = c->mkEmptyBase = false;
    c->mkBaseEmpty = false;
    c->mkBaseHash.clear();
    c->mkState.clear();
    c->mkDel.clear();
    c->mkRev = ~0u;
    c->mkDirty = true;
    c->mkExactFailed = false;  // [keep] fresh exact-diff try for a new baseline
}

static void MarkerNameTick(EditorCtx* c, const std::wstring& nm) {
    if (c->mkNameKnown && nm == c->mkName) {
        c->mkPendingName.clear();
        return;
    }
    if (nm != c->mkPendingName) {
        c->mkPendingName = nm;
        return;
    }
    c->mkName = nm;
    c->mkNameKnown = true;
    c->mkPendingName.clear();
    c->mkNameOk = IsSavedName(nm);
    MarkerResetState(c);
}

static void MarkerTick(EditorCtx* c, ULONGLONG now) {
    if (c->mkReload) {
        bool keepName = c->mkNameOk;
        MarkerResetState(c);
        c->mkNameOk = keepName;
    }
    if (!c->mkOn) {
        if (!c->mkState.empty() || !c->mkDel.empty()) {
            c->mkState.clear();
            c->mkDel.clear();
            c->mkDirty = true;
        }
        c->mkRev = ~0u;
        return;
    }
    if (!c->docOk || c->mkRev == c->docRev) return;

    bool freshBase = false;
    if (!c->mkHave) {
        HashLines(c->docText, c->mkBaseHash);
        c->mkBaseEmpty = c->docText.empty();
        c->mkHave = true;
        c->mkFollowUntil = now + kMkFollowMs;
        freshBase = true;
    } else if (!c->mkFrozen) {
        if (c->mkUserEdit || now > c->mkFollowUntil) {
            c->mkFrozen = true;
        } else {
            HashLines(c->docText, c->mkBaseHash);
            c->mkBaseEmpty = c->docText.empty();
            freshBase = true;
        }
    }
    if (c->mkFrozen && c->mkBaseEmpty) {
        c->mkEmptyBase = true;
        c->mkOn = false;
        c->mkState.clear();
        c->mkDel.clear();
        c->mkDirty = true;
        c->mkRev = c->docRev;
        return;
    }
    if (freshBase) {
        std::vector<uint8_t> st(c->mkBaseHash.size(), 0);
        std::vector<uint32_t> del;
        c->mkRev = c->docRev;
        if (st != c->mkState || !c->mkDel.empty()) {
            c->mkState.swap(st);
            c->mkDel.swap(del);
            c->mkDirty = true;
        }
        return;
    }

    std::vector<uint64_t> cur;
    HashLines(c->docText, cur);
    const std::vector<uint64_t>& base = c->mkBaseHash;
    LineDiff d;
    d.aDel.assign(base.size(), 0);
    d.bIns.assign(cur.size(), 0);
    // [keep] remember a failed expensive exact diff instead of redoing it on every edit
    d.skipBigExact = c->mkExactFailed && (++c->mkExactSkips % 32) != 0;
    DiffRange(base.data(), 0, (int)base.size(), cur.data(), 0, (int)cur.size(), d, 0);
    if (d.bigExactFailed)
        c->mkExactFailed = true;
    else if (!d.skipBigExact)
        c->mkExactFailed = false;
    std::vector<uint8_t> st;
    std::vector<uint32_t> del;
    BuildMarkers(d, (int)base.size(), (int)cur.size(), st, del);
    c->mkRev = c->docRev;
    if (st != c->mkState || del != c->mkDel) {
        c->mkState.swap(st);
        c->mkDel.swap(del);
        c->mkDirty = true;
    }
}

static bool DocDirty(EditorCtx* c) {
    HWND top = GetAncestor(c->edit, GA_ROOT);
    if (!top) return true;
    const ULONGLONG now = GetTickCount64();
    if (c->dirtyKnown && now - c->dirtyAt < 400) return c->dirtyVal;
    WCHAR buf[8] = {};
    GetWindowTextW(top, buf, 8);
    bool d = true;
    for (const WCHAR* q = buf; *q; q++) {
        if (*q == L' ') continue;
        d = *q == L'*' || *q == 0x25CF;
        break;
    }
    c->dirtyVal = d;
    c->dirtyAt = now;
    c->dirtyKnown = true;
    return d;
}

static uint64_t DocHashText(const std::wstring& t) {
    uint64_t h = 1469598103934665603ull;
    for (WCHAR ch : t) {
        h ^= (uint64_t)ch;
        h *= 1099511628211ull;
    }
    h ^= (uint64_t)t.size();
    h *= 1099511628211ull;
    return h;
}

static void DiffBaseTick(EditorCtx* c, ULONGLONG now) {
    if (!c->mkOn) return;
    if (!c->mkHave) {
        if (c->dfHave) {
            c->dfHave = false;
            std::wstring().swap(c->dfBase);
            c->dfBaseHash.clear();
            c->dfBaseCls.clear();
            c->dfBaseRev = c->dfCleanRev = ~0u;
            c->pvRev = ~0u;
        }
        return;
    }
    if (!c->dfHave) {
        c->dfBase = c->docText;
        c->dfBaseHash.clear();
        c->dfBaseCls.clear();
        c->dfHave = true;
        c->dfBaseRev = c->dfCleanRev = ~0u;
        c->pvRev = ~0u;
    }
    if (!c->docOk || c->dfBaseRev == c->docRev) return;
    if (DocDirty(c)) {
        c->dfCleanRev = ~0u;
        return;
    }
    if (c->dfCleanRev != c->docRev) {
        c->dfCleanRev = c->docRev;
        c->dfCleanSince = now;
        return;
    }
    if (now - c->dfCleanSince < kDfSettleMs) return;
    c->dfBaseRev = c->docRev;
    if (c->dfBase != c->docText) {
        c->dfBase = c->docText;
        c->dfBaseHash.clear();
        c->dfBaseCls.clear();
        c->pvRev = ~0u;
    }
}

static ULONGLONG ReprintQuietMs(LONG len) {
    if (len <= 200000) return 150;
    ULONGLONG q = 150 + (ULONGLONG)len / 1500;
    return q > 1500 ? 1500 : q;
}

static void RefreshSyntax(EditorCtx* c, LONG len, ULONGLONG now) {
    int se = g_syntaxEpoch.load();
    if (c->synEpochSeen != se) {
        c->synEpochSeen = se;
        if (c->docOk && c->lang >= 0) {
            if (g_syntaxEnabled.load())
                Tokenize(Langs()[(size_t)c->lang], c->docText, c->cls);
            else
                c->cls.clear();
            c->docRev++;
        }
        InvalidateRect(c->edit, nullptr, FALSE);
    }
    if (c->lang == -2 || ++c->synTick % 15 == 0) {
        std::wstring nm = DocNameFromTitle(TopTitle(c));
        MarkerNameTick(c, nm);
        int lg = DetectLangName(c->edit, nm);
        if (lg != c->lang) {
            c->lang = lg;
            c->docStale = true;
            c->docSynLen = -2;
            c->docText.clear();
            c->docLines = 0;
            c->docRows = 0;
            c->rowsSplit = false;
            c->cls.clear();
            c->snap.clear();
            c->docOk = false;
            c->docRev++;
            c->sigValid = false;
            InvalidateRect(c->edit, nullptr, FALSE);
        }
    }
    if (c->lang < 0 && !c->mmActive && !c->mkOn && !c->pvActive) {
        if (!c->docText.empty() || c->docOk) {
            c->docText.clear();
            c->docLines = 0;
            c->docRows = 0;
            c->rowsSplit = false;
            c->cls.clear();
            c->snap.clear();
            c->docOk = false;
            c->docRev++;
        }
        c->docStale = true;
        c->docSynLen = -2;
        return;
    }
    // [keep] read plain files <= 200000 chars during the message too, so the line table is current
    if (c->docStale && !(c->inMsg && len > 200000) &&
        (!c->docOk || len <= 200000 || now - c->synChangeTick > ReprintQuietMs(len))) {
        c->docStale = false;
        std::wstring fresh;
        if (ReadDocText(c, len, fresh, c->docLenient || c->docRetry >= 20)) {
            if (c->docRetry >= 20) c->docLenient = true;
            if (c->docOk && fresh == c->docText) {
                c->docSynLen = len;
                c->docRetry = 0;
                return;
            }
            c->docText.swap(fresh);
            if (c->lang >= 0 && g_syntaxEnabled.load())
                Tokenize(Langs()[(size_t)c->lang], c->docText, c->cls);
            else
                c->cls.clear();
            c->docLines = CountDocLines(c->docText, &c->wrapStart, &c->wrapLen, &c->docRows, &c->rowsSplit);
            c->wrapW = -1;
            c->linesLen = -1;
            c->docOk = true;
            DetectWrap(c);
            if (!c->wrapKnown || !c->wrapOn) c->liveLines = c->docRows > 0 ? c->docRows : c->docLines;
            c->docRev++;
            c->docSynLen = len;
            c->docRetry = 0;
        } else {
            if (!c->docOk) {
                c->docText.clear();
                c->docLines = 0;
                c->docRows = 0;
                c->rowsSplit = false;
                c->cls.clear();
                c->docRev++;
            }
            if (c->docRetry < 60) {
                c->docRetry++;
                c->docStale = true;
                c->synChangeTick = GetTickCount64();
            }
        }
        if (c->lang >= 0) InvalidateRect(c->edit, nullptr, FALSE);
    }
}

static bool ForceLineModel(EditorCtx* c) {
    LONG len = c->liveLen;
    if (len <= 0) return false;
    std::wstring fresh;
    if (!ReadDocText(c, len, fresh, c->docLenient || c->docRetry >= 20)) return false;
    fresh.swap(c->docText);
    if (c->lang >= 0 && g_syntaxEnabled.load())
        Tokenize(Langs()[(size_t)c->lang], c->docText, c->cls);
    else
        c->cls.clear();
    c->docLines = CountDocLines(c->docText, &c->wrapStart, &c->wrapLen, &c->docRows, &c->rowsSplit);
    c->wrapW = -1;
    c->linesLen = -1;
    c->docOk = true;
    c->docStale = false;
    c->docSynLen = len;
    DetectWrap(c);
    if (!c->wrapKnown || !c->wrapOn) c->liveLines = c->docRows > 0 ? c->docRows : c->docLines;
    c->docRetry = 0;
    c->docRev++;
    c->mmBuiltRev = ~0u;
    return true;
}

static void BuildSnapshot(EditorCtx* c) {
    HWND edit = c->edit;
    c->synWinLen = TextLenFast(edit);
    LONG lineCount = c->liveLines;
    LONG first = (LONG)SendMessageW(edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    RECT cr;
    GetClientRect(edit, &cr);
    int dpi = (int)GetDpiForWindow(edit);
    if (dpi <= 0) dpi = 96;
    if (c->snapPitch <= 0) c->snapPitch = MulDiv(18, dpi, 96);
    LONG perScreen = cr.bottom / std::max(c->snapPitch, 8) + 2;
    LONG v0 = std::max<LONG>(0, first - perScreen);
    LONG v1 = std::min<LONG>(lineCount, first + 2 * perScreen);
    if (c->liveLen > 200000) {
        v0 = std::max<LONG>(0, first - 1);
        v1 = std::min<LONG>(lineCount, first + perScreen + 3);
    }

    struct R {
        LONG idx, v;
        int y, x;
        bool rel;
    };
    LONG docEnd = c->docText.empty() ? c->synLen : (LONG)c->docText.size();
    std::vector<R> rows;
    bool fastRows = c->liveLen > 200000 && c->snapPitch > 0 && v1 > v0;
    POINT fastBase{};
    for (LONG v = v0; v < v1; v++) {
        LONG idx = (LONG)SendMessageW(edit, EM_LINEINDEX, v, 0);
        if (idx < 0) break;
        int ry = 0, rx = 0;
        if (fastRows) {
            if (v == v0) {
                if (!PosFromChar(edit, idx, &fastBase)) {
                    fastRows = false;
                    break;
                }
            }
            ry = fastBase.y + (int)(v - v0) * c->snapPitch;
            rx = fastBase.x;
        } else {
            POINT pt{};
            if (!PosFromChar(edit, idx, &pt)) break;
            ry = pt.y;
            rx = pt.x;
        }
        rows.push_back({idx, v, ry, rx, idx > 0 && idx < docEnd});
    }
    if (rows.empty()) {
        c->snap.clear();
        c->snapHash = 0;
        return;
    }

    int pitch = 0;
    for (size_t k = 0; k + 1 < rows.size(); k++) {
        if (rows[k].rel && rows[k + 1].rel && rows[k + 1].v == rows[k].v + 1) {
            int d = rows[k + 1].y - rows[k].y;
            if (d > 0 && (pitch == 0 || d < pitch)) pitch = d;
        }
    }
    if (pitch > 0) c->snapPitch = pitch;
    else pitch = c->snapPitch;

    POINT sp{};
    SendMessageW(edit, EM_GETSCROLLPOS, 0, (LPARAM)&sp);
    for (int k = 0; k < (int)rows.size(); k++) {
        if (rows[(size_t)k].rel) continue;
        int ref = -1;
        for (int d = 1; d < (int)rows.size() && ref < 0; d++) {
            if (k - d >= 0 && rows[(size_t)(k - d)].rel) ref = k - d;
            else if (k + d < (int)rows.size() && rows[(size_t)(k + d)].rel) ref = k + d;
        }
        if (ref >= 0)
            rows[(size_t)k].y = rows[(size_t)ref].y + (k - ref) * pitch;
        else
            rows[(size_t)k].y = MulDiv(16, dpi, 96) + (int)rows[(size_t)k].v * pitch - sp.y;
    }

    c->snap.clear();
    for (size_t k = 0; k < rows.size(); k++) {
        LONG end = (k + 1 < rows.size())
                       ? rows[k + 1].idx
                       : rows[k].idx + (LONG)SendMessageW(edit, EM_LINELENGTH, rows[k].idx, 0);
        c->snap.push_back({rows[k].idx, end, rows[k].y, rows[k].x});
    }
    uint64_t hsh = 1469598103934665603ULL;
    for (const SnapRow& r : c->snap)
        for (int64_t f : {(int64_t)r.idx, (int64_t)r.end, (int64_t)r.y, (int64_t)r.x}) {
            hsh ^= (uint64_t)f;
            hsh *= 1099511628211ULL;
        }
    c->snapHash = hsh;
    c->winText.clear();
    c->winCls.clear();
    c->winStart = 0;
    if ((c->docStale || c->docSynLen != c->synLen) && c->lang >= 0 && g_syntaxEnabled.load()) {
        LONG firstIdx = c->snap.front().idx;
        LONG lastEnd = c->snap.back().end;
        LONG wStart = std::max<LONG>(0, firstIdx - 4096);
        if (lastEnd > wStart && lastEnd - wStart <= 200000) {
            LONG range = lastEnd - wStart;
            LONG extra = 64;
            if (extra < 8) extra = 8;
            if (extra > range + 8) extra = range + 8;
            std::wstring w((size_t)range + (size_t)extra + 64, L'\0');
            TEXTRANGEW tr{};
            tr.chrg.cpMin = wStart;
            tr.chrg.cpMax = lastEnd + extra;
            tr.lpstrText = w.data();
            LONG got = (LONG)SendMessageW(edit, EM_GETTEXTRANGE, 0, (LPARAM)&tr);
            if (got > 0) {
                w.resize(wcsnlen(w.c_str(), w.size()));
                CollapseBreaks(w);
                if ((LONG)w.size() > range) w.resize((size_t)range);
                Tokenize(Langs()[(size_t)c->lang], w, c->winCls);
                if (c->winCls.size() == w.size()) {
                    c->winText.swap(w);
                    c->winStart = wStart;
                } else {
                    c->winCls.clear();
                }
            }
        }
    }
}

// Indent guides

constexpr LONG kGuideCtxRows = 48;
constexpr int kGuideMaxLevels = 64;
constexpr int kGuideReadChars = 256;

static bool GuideDark(EditorCtx* c) {
    CHARFORMAT2W cf{};
    cf.cbSize = sizeof(cf);
    SendMessageW(c->edit, EM_GETCHARFORMAT, SCF_DEFAULT, (LPARAM)&cf);
    bool known = (cf.dwMask & CFM_COLOR) && !(cf.dwEffects & CFE_AUTOCOLOR);
    return IsDarkTheme(c, known, cf.crTextColor);  // [keep] fresh text color, shared theme check
}

static void GuideBuild(EditorCtx* c) {
    GuideModel& g = c->guide;
    HWND edit = c->edit;
    g.rows.clear();
    g.valid = false;
    g.hash = 0;

    LONG lineCount = c->liveLines;
    LONG textLen = TextLenFast(edit);
    if (lineCount <= 0 || textLen <= 0) return;
    LONG first = std::clamp<LONG>((LONG)SendMessageW(edit, EM_GETFIRSTVISIBLELINE, 0, 0), 0,
                                  lineCount - 1);

    RECT cr;
    GetClientRect(edit, &cr);
    int dpi = (int)GetDpiForWindow(edit);
    if (dpi <= 0) dpi = 96;
    if (g.pitch <= 0) g.pitch = MulDiv(18, dpi, 96);
    POINT sp{};
    SendMessageW(edit, EM_GETSCROLLPOS, 0, (LPARAM)&sp);

    struct R {
        LONG idx, v;
        int y, x;
        int lead, xText;
        bool rel, para, blank;
        int indent, levels;
    };
    std::vector<R> rows;

    LONG v0 = std::max<LONG>(0, first - kGuideCtxRows);
    LONG prevIdx = -1, prevLen = 0;
    if (v0 > 0) {
        prevIdx = (LONG)SendMessageW(edit, EM_LINEINDEX, v0 - 1, 0);
        if (prevIdx >= 0) prevLen = (LONG)SendMessageW(edit, EM_LINELENGTH, prevIdx, 0);
    }
    bool pastBottom = false, seenAfter = false;
    LONG extra = 0;
    LONG scanEnd = std::min<LONG>(lineCount, v0 + cr.bottom / 4 + 2 * kGuideCtxRows + 16);
    for (LONG v = v0; v < scanEnd; v++) {
        if (pastBottom && (seenAfter || extra >= kGuideCtxRows)) break;
        LONG idx = (LONG)SendMessageW(edit, EM_LINEINDEX, v, 0);
        if (idx < 0) break;
        POINT pt{};
        if (!PosFromChar(edit, idx, &pt)) break;
        LONG len = (LONG)SendMessageW(edit, EM_LINELENGTH, idx, 0);

        R r{};
        r.idx = idx;
        r.v = v;
        r.y = pt.y;
        r.x = pt.x;
        r.rel = idx > 0 && idx < textLen;
        r.para = idx == 0 ||
                 (prevIdx >= 0 && (idx - prevIdx <= 1 || idx > prevIdx + prevLen));
        r.blank = true;
        if (r.para && len > 0) {
            WCHAR buf[kGuideReadChars + 2];
            LONG want = std::min<LONG>(len, kGuideReadChars);
            *(WORD*)buf = (WORD)(want + 1);
            LRESULT got = SendMessageW(edit, EM_GETLINE, v, (LPARAM)buf);
            if (got > want) got = want;
            int lead = 0;
            while (lead < got && (buf[lead] == L' ' || buf[lead] == L'\t')) lead++;
            r.lead = lead;
            r.blank = lead >= got;
            if (!r.blank && lead > 0) {
                POINT p2{};
                if (PosFromChar(edit, idx + lead, &p2))
                    r.xText = p2.x;
                else
                    r.blank = true;
            }
        }
        rows.push_back(r);
        prevIdx = idx;
        prevLen = len;

        if (r.rel && pt.y >= cr.bottom) {
            pastBottom = true;
            extra++;
            if (r.para && !r.blank) seenAfter = true;
        } else if (pastBottom) {
            extra++;
            if (r.para && !r.blank) seenAfter = true;
        }
    }
    if (rows.empty()) return;

    int pitch = 0;
    for (size_t k = 0; k + 1 < rows.size(); k++) {
        if (rows[k].rel && rows[k + 1].rel && rows[k + 1].v == rows[k].v + 1) {
            int d = rows[k + 1].y - rows[k].y;
            if (d > 0 && (pitch == 0 || d < pitch)) pitch = d;
        }
    }
    if (pitch > 0)
        g.pitch = pitch;
    else
        pitch = g.pitch;
    for (int k = 0; k < (int)rows.size(); k++) {
        if (rows[(size_t)k].rel) continue;
        int ref = -1;
        for (int d = 1; d < (int)rows.size() && ref < 0; d++) {
            if (k - d >= 0 && rows[(size_t)(k - d)].rel)
                ref = k - d;
            else if (k + d < (int)rows.size() && rows[(size_t)(k + d)].rel)
                ref = k + d;
        }
        if (ref >= 0)
            rows[(size_t)k].y = rows[(size_t)ref].y + (k - ref) * pitch;
        else
            rows[(size_t)k].y = MulDiv(16, dpi, 96) + (int)rows[(size_t)k].v * pitch - sp.y;
    }

    int x0 = rows[0].x;
    for (const R& r : rows)
        if (r.rel) {
            x0 = r.x;
            break;
        }
    for (R& r : rows) {
        r.indent = (r.lead > 0 && !r.blank) ? std::max(0, r.xText - x0) : 0;
    }

    const int tol = std::max(2, pitch / 10);
    const int minUnit = std::max(4, pitch * 6 / 10);
    std::vector<int> diffs;
    int prevIndent = -1;
    for (const R& r : rows) {
        if (!r.para || r.blank) continue;
        if (prevIndent >= 0 && r.indent != prevIndent) {
            int d = std::abs(r.indent - prevIndent);
            if (d >= minUnit) diffs.push_back(d);
        }
        prevIndent = r.indent;
    }
    std::sort(diffs.begin(), diffs.end());
    int best = 0, bestCount = 0;
    for (size_t i = 0; i < diffs.size();) {
        size_t j = i + 1;
        while (j < diffs.size() && diffs[j] - diffs[j - 1] <= tol) j++;
        int count = (int)(j - i);
        if (count > bestCount) {
            bestCount = count;
            best = diffs[i + (j - i) / 2];
        }
        i = j;
    }
    if (best >= minUnit && (bestCount >= 2 || g.unitPx <= 0)) {
        g.unitPx = best;
        g.unitPitch = pitch;
    } else if (g.unitPx > 0 && g.unitPitch > 0 && g.unitPitch != pitch) {
        g.unitPx = std::max(1, MulDiv(g.unitPx, pitch, g.unitPitch));
        g.unitPitch = pitch;
    }
    const int unit = g.unitPx;
    if (unit <= 0) return;

    for (R& r : rows)
        if (r.para && !r.blank)
            r.levels = std::min(kGuideMaxLevels, std::max(0, r.indent - tol + unit - 1) / unit);

    const size_t n = rows.size();
    std::vector<int> prevL(n, -1), nextL(n, -1);
    int cur = -1;
    for (size_t i = 0; i < n; i++) {
        if (rows[i].para && !rows[i].blank) cur = rows[i].levels;
        prevL[i] = cur;
    }
    cur = -1;
    for (size_t i = n; i-- > 0;) {
        if (rows[i].para && !rows[i].blank) cur = rows[i].levels;
        nextL[i] = cur;
    }
    for (size_t i = 0; i < n; i++) {
        if (!rows[i].para || !rows[i].blank) continue;
        int pl = prevL[i], nl = nextL[i];
        int lv = 0;
        if (pl >= 0 && nl >= 0)
            lv = std::min(nl, pl + 1);
        else if (pl >= 0)
            lv = pl;
        else if (nl >= 0)
            lv = nl;
        rows[i].levels = lv;
    }

    uint64_t hsh = 1469598103934665603ULL;
    auto mix = [&](int64_t f) {
        hsh ^= (uint64_t)f;
        hsh *= 1099511628211ULL;
    };
    mix(x0);
    mix(unit);
    for (size_t k = 0; k < n; k++) {
        int h = (k + 1 < n && rows[k + 1].y > rows[k].y) ? rows[k + 1].y - rows[k].y : pitch;
        g.rows.push_back({rows[k].y, h, rows[k].levels});
        mix(rows[k].y);
        mix(h);
        mix(rows[k].levels);
    }
    g.x0 = x0;
    g.clientW = cr.right;
    g.clientH = cr.bottom;
    g.scroll = sp;
    g.hash = hsh;
    g.valid = true;
}

static void GuideTick(EditorCtx* c, LONG len, LONG lines) {
    GuideModel& g = c->guide;
    HWND edit = c->edit;
    if (lines <= 0) {
        g.sigValid = false;
        return;
    }
    if (len > 200000 && g.valid && GetTickCount64() - c->synChangeTick < 200) return;
    if (len != g.sigLen || lines != g.sigLines) {
        g.sigLen = len;
        g.sigLines = lines;
        g.sigValid = false;
        g.settle = 8;
    }

    LONG sig[16] = {};
    int n = 0;
    sig[n++] = len;
    sig[n++] = lines;
    LONG first = (LONG)SendMessageW(edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    sig[n++] = first;
    POINT sp{};
    SendMessageW(edit, EM_GETSCROLLPOS, 0, (LPARAM)&sp);
    sig[n++] = sp.x;
    sig[n++] = sp.y;
    RECT cr;
    GetClientRect(edit, &cr);
    sig[n++] = cr.right;
    sig[n++] = cr.bottom;
    sig[n++] = (LONG)GetDpiForWindow(edit);
    LONG i0 = (LONG)SendMessageW(edit, EM_LINEINDEX, first, 0);
    LONG i1 = (LONG)SendMessageW(edit, EM_LINEINDEX, first + 1, 0);
    POINT p{};
    if (i0 >= 0 && PosFromChar(edit, i0 + 1, &p)) {
        sig[n++] = p.x;
        sig[n++] = p.y;
    } else {
        n += 2;
    }
    p = {};
    if (i1 >= 0 && PosFromChar(edit, i1, &p)) sig[n++] = p.y;

    bool changed = !g.sigValid || !std::equal(sig, sig + 16, g.sig);
    bool rebuild = changed || g.settle > 0;
    if (g.settle > 0 && !c->inMsg) g.settle--;
    if (changed) {
        std::copy(sig, sig + 16, g.sig);
        g.sigValid = true;
    }

    bool needPaint = false;
    if (rebuild) {
        uint64_t before = g.hash;
        GuideBuild(c);
        if (g.hash != before) needPaint = true;
    }
    int epoch = g_themeEpoch.load();
    bool epochChanged = epoch != g.themeEpoch;
    if (rebuild || epochChanged || c->tickMs >= kTickSlowMs || ++g.themeTick % 30 == 0) {
        g.themeEpoch = epoch;
        bool d = GuideDark(c);
        if (d != g.dark) {
            g.dark = d;
            needPaint = true;
        }
        if (epochChanged) needPaint = true;
    }
    if (needPaint) InvalidateRect(edit, nullptr, FALSE);
}

static void PreviewTick(EditorCtx* c, ULONGLONG now);
static void XamlStatusTick(EditorCtx* c, ULONGLONG now);
static void PreviewHide(EditorCtx* c);

static void SyntaxTick(EditorCtx* c) {
    if (!IsWindow(c->edit)) return;
    if (!IsWindowVisible(c->edit)) {
        c->shown = false;
        PreviewHide(c);
        return;
    }
    if (!c->shown) {
        c->shown = true;
        c->lang = -2;
        c->synTick = 0;
        c->synSigValid = false;
    }

    SampleDoc(c);
    LONG len = c->liveLen;
    LONG lines = c->liveLines;
    ULONGLONG now = GetTickCount64();
    if (len != c->synLen) {
        c->synLen = len;
        c->synLines = lines;
        c->docStale = true;
        c->synChangeTick = now;
        c->synSigValid = false;
        c->synSettle = 8;
        c->docRetry = 0;
    } else if (lines != c->synLines) {
        c->synLines = lines;
        c->synSigValid = false;
        c->synSettle = 8;
    }

    GuideTick(c, len, lines);

    bool wasStale = c->docStale;
    int oldLang = c->lang;
    c->mkOn = (g_markersEnabled.load() || g_diffEnabled.load()) && c->mkNameOk && !c->mkEmptyBase;
    RefreshSyntax(c, len, now);
    MarkerTick(c, now);
    DiffBaseTick(c, now);
    PreviewTick(c, now);
    XamlStatusTick(c, now);
    if (c->docStale != wasStale || c->lang != oldLang) c->synSigValid = false;
    if (c->lang < 0) return;

    LONG first = (LONG)SendMessageW(c->edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    POINT scroll{};
    SendMessageW(c->edit, EM_GETSCROLLPOS, 0, (LPARAM)&scroll);
    DWORD s = 0, e = 0;
    SendMessageW(c->edit, EM_GETSEL, (WPARAM)&s, (LPARAM)&e);
    RECT cr;
    GetClientRect(c->edit, &cr);
    bool rebuilt = false;
    if (!c->synSigValid || first != c->synFirst || scroll.y != c->synScroll.y ||
        s != c->synSelS || e != c->synSelE || cr.right != c->synW || cr.bottom != c->synH) {
        rebuilt = true;
        bool viewSame = c->synSigValid && first == c->synFirst && scroll.y == c->synScroll.y &&
                        cr.right == c->synW && cr.bottom == c->synH;
        c->synSigValid = true;
        c->synFirst = first;
        c->synScroll = scroll;
        c->synSelS = s;
        c->synSelE = e;
        c->synW = cr.right;
        c->synH = cr.bottom;
        BuildSnapshot(c);
        if (!viewSame) InvalidateRect(c->edit, nullptr, FALSE);
    }

    if (c->synSettle > 0 && !c->inMsg) {
        c->synSettle--;
        if (!rebuilt) {
            uint64_t before = c->snapHash;
            BuildSnapshot(c);
            if (c->snapHash != before) InvalidateRect(c->edit, nullptr, FALSE);
        }
    }
}

// Minimap

struct MmGeo {
    LONG nLines = 1;
    double top = 0, view = 1;
    int pitch = 3, bh = 2;
    int cap = 1;
    int contentPx = 0;
    int sliderPx = 0;
    int sliderTop = 0;
    double mmTop = 0;
    bool haveModel = false;
};

static void ViewRows(EditorCtx* c, LONG& rows, LONG& first, LONG& last) {
    HWND edit = c->edit;
    rows = c->liveLines > 0 ? c->liveLines : 0;
    if (rows <= 0) {
        if (c->docLines > 0 && (!c->wrapOn || c->liveLen > 200000))
            rows = c->docRows > 0 ? c->docRows : c->docLines;
        else
            rows = (LONG)SendMessageW(edit, EM_GETLINECOUNT, 0, 0);
    }
    first = (LONG)SendMessageW(edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    last = first;
    if (rows <= 0) return;
    first = std::clamp<LONG>(first, 0, rows - 1);
    RECT cr;
    GetClientRect(edit, &cr);
    if (c->liveLen > 200000) {
        int pitch = c->snapPitch > 0 ? c->snapPitch : std::max(8, c->fontPx);
        last = std::min<LONG>(rows - 1, first + cr.bottom / pitch + 1);
        return;
    }
    // [keep] cap the search near the screen; widen the cap if every probe is still visible
    const LONG minPitch = std::max<LONG>(4, c->fontPx / 2);
    LONG lo = first;
    LONG hi = std::min<LONG>(rows - 1, first + cr.bottom / minPitch + 1);
    for (;;) {
        const LONG bound = hi;
        while (lo < hi) {
            LONG mid = lo + (hi - lo + 1) / 2;
            LONG idx = (LONG)SendMessageW(edit, EM_LINEINDEX, mid, 0);
            POINT pt{};
            if (idx >= 0 && PosFromChar(edit, idx, &pt) && pt.y < cr.bottom)
                lo = mid;
            else
                hi = mid - 1;
        }
        if (lo < bound || bound >= rows - 1) break;
        hi = std::min<LONG>(rows - 1, bound + (bound - first) + 1);
    }
    last = lo;
}

static bool EditorScrollable(EditorCtx* c) {
    LONG rows, first, last;
    ViewRows(c, rows, first, last);
    return rows > 0 && (first > 0 || last < rows - 1);
}

static void BuildMmLines(EditorCtx* c) {
    c->mmStart.clear();
    c->mmBuiltRev = c->docRev;
    if (!c->docOk) return;
    const std::wstring& t = c->docText;
    c->mmStart.push_back(0);
    for (size_t i = 0; i < t.size(); i++) {
        if (t[i] != L'\r') continue;
        size_t j = i + 1;
        if (j < t.size() && t[j] == L'\n') j++;
        c->mmStart.push_back((uint32_t)j);
    }
}

static LONG MmLineOf(const EditorCtx* c, LONG idx) {
    auto it = std::upper_bound(c->mmStart.begin(), c->mmStart.end(), (uint32_t)std::max<LONG>(idx, 0));
    return std::clamp<LONG>((LONG)(it - c->mmStart.begin()) - 1, 0, (LONG)c->mmStart.size() - 1);
}

static bool MmCompute(EditorCtx* c, int H, MmGeo& g) {
    LONG rows, first, last;
    ViewRows(c, rows, first, last);
    if (rows <= 0 || H <= 0) return false;
    int dpi = (int)GetDpiForWindow(c->edit);
    if (dpi <= 0) dpi = 96;

    g.haveModel = c->docOk && c->mmBuiltRev == c->docRev && !c->mmStart.empty();
    if (g.haveModel) {
        LONG ti = (LONG)SendMessageW(c->edit, EM_LINEINDEX, first, 0);
        LONG bi = (LONG)SendMessageW(c->edit, EM_LINEINDEX, last, 0);
        if (ti < 0) ti = 0;
        if (bi < 0) bi = (LONG)c->docText.size();
        LONG t = MmLineOf(c, ti);
        LONG b = MmLineOf(c, bi);
        g.nLines = (LONG)c->mmStart.size();
        g.top = (double)t;
        g.view = (double)(b - t + 1);
    } else {
        g.nLines = rows;
        g.top = (double)first;
        g.view = (double)(last - first + 1);
    }
    if (c->mmDrag && c->mmDragV > 0) g.view = c->mmDragV;

    g.pitch = std::max(2, MulDiv(3, dpi, 96));
    g.bh = g.pitch - std::max(1, g.pitch / 3);
    g.cap = std::max(1, H / g.pitch);
    double V = std::min<double>(g.view, (double)g.nLines);
    g.contentPx = (int)std::min<LONG>(g.nLines, g.cap) * g.pitch;
    int minSlider = std::min(g.contentPx, MulDiv(10, dpi, 96));
    g.sliderPx = std::clamp((int)std::lround(V * g.pitch), minSlider, g.contentPx);
    double f = g.nLines > V ? std::clamp(g.top / ((double)g.nLines - V), 0.0, 1.0) : 0.0;
    g.mmTop = g.nLines > g.cap ? f * (double)(g.nLines - g.cap) : 0.0;
    g.sliderTop = (int)std::lround(f * (double)(g.contentPx - g.sliderPx));
    return true;
}

static void MmScrollToTopLine(EditorCtx* c, const MmGeo& g, LONG line) {
    line = std::clamp<LONG>(line, 0, g.nLines - 1);
    LONG idx = g.haveModel ? (LONG)c->mmStart[(size_t)line]
                           : (LONG)SendMessageW(c->edit, EM_LINEINDEX, line, 0);
    if (idx < 0) return;
    LONG v = (LONG)SendMessageW(c->edit, EM_LINEFROMCHAR, idx, 0);
    LONG first = (LONG)SendMessageW(c->edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    if (v != first) SendMessageW(c->edit, EM_LINESCROLL, 0, (LPARAM)(v - first));
}

static void MmScrollToEnd(EditorCtx* c) {
    LONG rows = c->liveLines > 0 ? c->liveLines
               : (c->liveLen > 200000 && c->docLines > 0 ? (c->docRows > 0 ? c->docRows : c->docLines) : (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0));
    if (rows <= 0) return;
    RECT cr;
    GetClientRect(c->edit, &cr);
    POINT sp{};
    SendMessageW(c->edit, EM_GETSCROLLPOS, 0, (LPARAM)&sp);
    if (c->mmEndRows == rows && c->mmEndH == cr.bottom && c->mmEndY == sp.y) return;
    SendMessageW(c->edit, WM_VSCROLL, SB_BOTTOM, 0);
    SendMessageW(c->edit, EM_GETSCROLLPOS, 0, (LPARAM)&sp);
    c->mmEndRows = rows;
    c->mmEndH = cr.bottom;
    c->mmEndY = sp.y;
}

// [keep] comment moved here from MmScrollToTopLine
static void MmScrollTo(EditorCtx* c, const MmGeo& g, int yTop) {
    double V = std::min<double>(g.view, (double)g.nLines);
    if ((double)g.nLines <= V) return;
    int travel = g.contentPx - g.sliderPx;
    double f = travel > 0 ? std::clamp((double)yTop / travel, 0.0, 1.0) : 0.0;
    if (f >= 1.0) {
        MmScrollToEnd(c);
        return;
    }
    MmScrollToTopLine(c, g, (LONG)std::lround(f * ((double)g.nLines - V)));
}

static void MmApplyPendingDrag(EditorCtx* c, int H) {
    if (!c->mmDragPending) return;
    c->mmDragPending = false;
    if (!IsWindow(c->edit)) return;
    MmGeo g;
    if (MmCompute(c, H, g)) MmScrollTo(c, g, c->mmDragY - c->mmGrab);
}

static void MmJumpToLine(EditorCtx* c, const MmGeo& g, LONG line) {
    double V = std::min<double>(g.view, (double)g.nLines);
    if ((double)g.nLines <= V) return;
    double top = (double)line - V / 2.0 + 0.5;
    if (top >= (double)g.nLines - V) {
        MmScrollToEnd(c);
        return;
    }
    MmScrollToTopLine(c, g, std::max<LONG>(0, (LONG)std::lround(top)));
}

static int MinimapWidth(int clientW, int dpi) {
    int minW = MulDiv(kMmMinDip, dpi, 96);
    int maxW = MulDiv(kMmMaxDip, dpi, 96);
    int step = std::max(1, MulDiv(kMmStepDip, dpi, 96));
    int w = std::clamp((int)(clientW * kMmWidthRatio + 0.5), minW, maxW);
    return std::max(minW, w / step * step);
}

static void PaneSpan(EditorCtx* c, HWND parent, const RECT& cr, POINT& p, int& spanR, int& spanB) {
    p = {0, 0};
    spanR = spanB = 0;
    MapWindowPoints(c->edit, parent, &p, 1);
    RECT wr;
    if (!c->sbMoved || !GetWindowRect(c->edit, &wr)) return;
    MapWindowPoints(nullptr, parent, (POINT*)&wr, 2);
    spanR = std::max(0, (int)wr.right - (int)(p.x + cr.right));
    spanB = std::max(0, (int)wr.bottom - (int)(p.y + cr.bottom));
}

static int PaneEdge(EditorCtx* c, const RECT& cr) {
    if (!c->pvActive) return -1;
    if (c->mmActive && (c->pvDiffMode || g_mmBeforePreview.load()))
        return (int)cr.right - c->pvW - (c->pvDiffMode ? c->mmW : 0);
    if (c->mmActive) return (int)cr.right - c->mmW - c->pvW;
    return (int)cr.right - c->pvW;
}

static int SbStripW(EditorCtx* c) {
    if (!c->sbMoved || !IsWindow(c->sbVert) || !IsWindowVisible(c->sbVert)) return 0;
    RECT r;
    if (!GetWindowRect(c->sbVert, &r)) return 0;
    return std::max(0, (int)(r.right - r.left));
}

static int PaneShift(EditorCtx* c, const RECT& cr, int left) {
    int edge = PaneEdge(c, cr);
    if (edge < 0 || left < edge) return 0;
    return SbStripW(c);
}

static void MinimapReposition(EditorCtx* c, const RECT& cr) {
    HWND parent = GetParent(c->edit);
    if (!parent || !c->minimap) return;
    POINT p{0, 0};
    int spanR = 0, spanB = 0;
    PaneSpan(c, parent, cr, p, spanR, spanB);
    spanB = 0;
    int right = cr.right;
    if (c->pvActive) {
        if (c->pvDiffMode) right -= c->pvW + c->mmW;
        else if (g_mmBeforePreview.load()) right -= c->pvW;
    }
    if (right != (int)cr.right) spanR = 0;
    int shift = PaneShift(c, cr, right - c->mmW);
    if (c->pvActive && !c->pvDiffMode && !g_mmBeforePreview.load()) shift = 0;
    RECT want = {p.x + right - c->mmW + shift, p.y, p.x + right + spanR, p.y + (int)cr.bottom + spanB};
    if (IsWindowVisible(c->minimap) && EqualRect(&want, &c->mmPlacement)) return;
    c->mmPlacement = want;
    SetWindowPos(c->minimap, HWND_TOP, want.left, want.top, want.right - want.left,
                 want.bottom - want.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    c->mmSigValid = false;
}

static void ActivateMinimap(EditorCtx* c) {
    CaptureOriginals(c);
    c->mmActive = true;
    c->mmW = 0;
    c->mmSigValid = false;
    c->mmBuiltRev = ~0u;
    if (!c->docOk) c->docStale = true;
}

static void DeactivateMinimap(EditorCtx* c) {
    if (c->minimap) {
        if (GetCapture() == c->minimap) ReleaseCapture();
        ShowWindow(c->minimap, SW_HIDE);
    }
    bool was = c->mmActive;
    c->mmActive = false;
    c->mmW = 0;
    c->mmPlacement = {};
    c->mmDrag = c->mmHot = false;
    c->mmDragPending = false;
    c->mmDragV = 0;
    if (was && IsWindow(c->edit)) ReleaseOrReapply(c);
}

static void MinimapTick(EditorCtx* c) {
    RECT cr;
    {
        GetClientRect(c->edit, &cr);
        int dpi = (int)GetDpiForWindow(c->edit);
        if (dpi <= 0) dpi = 96;

        int avail = std::max(0, (int)cr.right - LeftInset(c));
        int mw = MinimapWidth(avail, dpi);
        int need = MulDiv(kMmMinTextDip + (c->mmActive ? 0 : 20), dpi, 96);
        bool show = avail - mw >= need;
        if (show && g_mmOnlyScroll.load()) show = EditorScrollable(c);

        if (show && !c->mmActive) {
            ActivateMinimap(c);
        } else if (!show && c->mmActive) {
            DeactivateMinimap(c);
            return;
        }
        if (!c->mmActive) return;

        if (mw != c->mmW && !(c->mmW > 0 && GetTickCount64() - c->sizeTick < 150)) {
            c->mmW = mw;
            c->insetDirty = true;
            c->mmPlacement = {};
            c->mmSigValid = false;
        }
        MinimapReposition(c, cr);
    }
    {
        RECT mr;
        GetClientRect(c->minimap, &mr);
        int mh = mr.bottom > 0 ? (int)mr.bottom : (int)cr.bottom;

        if (c->mmBuiltRev != c->docRev) BuildMmLines(c);

        MmApplyPendingDrag(c, mh);

        MmGeo g;
        MmSig s;
        if (MmCompute(c, mh, g)) {
            s.top = g.top;
            s.view = g.view;
            s.nLines = g.nLines;
        }
        s.rev = c->docRev;
        s.w = c->mmW;
        s.h = mh;
        s.dark = c->dark;
        s.hot = c->mmHot || c->mmDrag;
        if (!c->mmSigValid || !SigSame(s, c->mmSig)) {
            c->mmSigValid = true;
            c->mmSig = s;
            InvalidateRect(c->minimap, nullptr, FALSE);
        }
    }
}

static bool IsStatusOwner(const EditorCtx* c) {
    HWND top = GetAncestor(c->edit, GA_ROOT);
    std::lock_guard<std::mutex> lk(g_statusMu);
    HWND& own = g_statusEdits[top];
    if (own && own != c->edit && IsWindow(own)) return false;
    own = c->edit;
    return true;
}

static void SetStatusOwner(HWND edit) {
    HWND top = GetAncestor(edit, GA_ROOT);
    if (!top) return;
    std::lock_guard<std::mutex> lk(g_statusMu);
    g_statusEdits[top] = edit;
}

static void ClearStatusOwner(HWND edit) {
    std::lock_guard<std::mutex> lk(g_statusMu);
    for (auto it = g_statusEdits.begin(); it != g_statusEdits.end();) {
        if (it->second == edit)
            it = g_statusEdits.erase(it);
        else
            ++it;
    }
}

static bool SbNear(int a, int b) {
    int d = a - b;
    return d >= -1 && d <= 1;
}

static void SbFindIslands(EditorCtx* c) {
    c->sbVert = nullptr;
    c->sbHorz = nullptr;
    HWND root = GetAncestor(c->edit, GA_ROOT);
    RECT er;
    if (!root || !GetWindowRect(c->edit, &er)) return;
    std::vector<HWND> found;
    EnumChildWindows(
        root,
        [](HWND h, LPARAM lp) -> BOOL {
            WCHAR cls[64];
            if (GetClassNameW(h, cls, 64) && _wcsicmp(cls, L"Microsoft.UI.Content.DesktopChildSiteBridge") == 0)
                ((std::vector<HWND>*)lp)->push_back(h);
            return TRUE;
        },
        (LPARAM)&found);
    for (HWND h : found) {
        RECT r;
        if (!GetWindowRect(h, &r)) continue;
        int w = (int)(r.right - r.left), ht = (int)(r.bottom - r.top);
        if (w <= 0 || ht <= 0) continue;
        if (r.right <= er.left || r.left >= er.right || r.bottom <= er.top || r.top >= er.bottom) continue;
        if (!c->sbVert && w <= 40 && ht >= 100) {
            c->sbVert = h;
            if (!c->sbMoved) {
                c->sbT = w;
                int gap = (int)er.right - (int)r.right;
                if (gap >= 0 && gap <= 40) c->sbRight = gap;
            }
        } else if (!c->sbHorz && ht <= 40 && w >= 100) {
            c->sbHorz = h;
            c->sbShrink = 0;
        }
        if (c->sbVert && c->sbHorz) break;
    }
}

static void SbBarFit(EditorCtx* c, bool split, int bound);

static void SyncScrollBars(EditorCtx* c) {
    if (!IsWindow(c->edit)) return;
    static thread_local bool tl_inSync = false;
    if (tl_inSync) {
        return;
    }
    if (!IsWindowVisible(c->edit) || !IsStatusOwner(c)) return;
    tl_inSync = true;
    struct SyncReset {
        ~SyncReset() { tl_inSync = false; }
    } syncReset;
    RECT er;
    if (!GetWindowRect(c->edit, &er)) return;
    if (!IsWindow(c->sbVert) || !IsWindow(c->sbHorz)) SbFindIslands(c);
    RECT cr;
    GetClientRect(c->edit, &cr);
    POINT p{0, 0};
    MapWindowPoints(c->edit, nullptr, &p, 1);
    int edge = PaneEdge(c, cr);
    bool split = edge > 0 && IsWindow(c->sbVert) && c->sbT > 0;
    int edgeX = split ? (int)p.x + edge : 0;
    if (split) split = edgeX > (int)er.left + 60 && edgeX < (int)er.right - 20;
    int bound = 0;
    if (split) {
        bound = edgeX;
    }

    RECT vr;
    if (IsWindow(c->sbVert) && GetWindowRect(c->sbVert, &vr)) {
        int w = (int)(vr.right - vr.left);
        if (w > 0) {
            int wantLeft = split ? edgeX : (int)er.right - c->sbRight - w;
            if (!SbNear((int)vr.left, wantLeft)) {
                HWND parent = GetParent(c->sbVert);
                POINT pt = {wantLeft, (int)vr.top};
                if (parent) ScreenToClient(parent, &pt);
                SetWindowPos(c->sbVert, nullptr, pt.x, pt.y, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
            }
        }
    }
    SbBarFit(c, split, bound);
    c->sbMoved = split;
}

// Line-Number Gutter

static int HiddenLeft(HWND w) {
    RECT r;
    MONITORINFO mi = {sizeof(mi)};
    if (!GetWindowRect(w, &r) || !GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi)) return 0;
    return (int)std::max<LONG>(0, mi.rcMonitor.left - r.left);
}

static bool NativeLineNumbers(EditorCtx* c) {
    if (!c || !c->edit || !IsWindow(c->edit)) return false;
    DWORD m = (DWORD)SendMessageW(c->edit, EM_GETMARGINS, 0, 0);
    int cur = (int)LOWORD(m);
    int ours = c->captured ? (c->rectFallback ? 0 : LeftInset(c)) : 0;
    int base = cur - ours;
    int dpi = (int)GetDpiForWindow(c->edit);
    if (dpi <= 0) dpi = 96;
    return base > MulDiv(32, dpi, 96);
}

static void GutterTick(EditorCtx* c, bool fontChanged) {
    bool nums = g_enabled.load();
    if (nums != c->numsShown) {
        c->numsShown = nums;
        c->textDirty = true;
        c->gutterW = 0;
        c->gutterKnown = false;
        c->totalLogical = 1;
        c->sigValid = false;
    }
    if (c->mkDirty) {
        c->mkDirty = false;
        c->sigValid = false;
    }

    SampleDoc(c);
    LONG len = c->liveLen;
    LONG lines = c->liveLines;
    ULONGLONG now = GetTickCount64();
    if (len != c->textLen || lines != c->lineCount) {
        c->textLen = len;
        c->lineCount = lines;
        c->textDirty = true;
        c->lastChangeTick = now;
    }
    const bool plainOnly = c->lang < 0 && !c->mmActive && !c->mkOn && !c->pvActive;
    const bool haveDocLines = c->docOk && c->docLines > 0;
    const bool docReady = haveDocLines && !c->docStale && c->docSynLen == len;
    const bool modelReady = docReady || (plainOnly && len > 0 && lines > 0);
    const LONG logical = haveDocLines ? c->docLines : lines;
    if (c->textDirty) {
        // [keep] very large file whose copy is not re-read yet: stay dirty and recount from the copy, not by walking rows
        const bool waitCopy = c->numsShown && len > 200000 && c->docStale && now - c->lastChangeTick <= 1000;
        if (!waitCopy) {  // [keep] the anchors stay valid meanwhile, so repaints do not walk from row 0
            DWORD selS = 0, selE = 0;
            SendMessageW(c->edit, EM_GETSEL, (WPARAM)&selS, (LPARAM)&selE);
            LONG editFrom = (LONG)(selS < selE ? selS : selE);
            LONG delta = c->viewCache.len < 0 ? 0 : len - c->viewCache.len;
            if (delta < 0) delta = -delta;
            if (c->viewCache.pos > editFrom || c->viewCache.pos > len || delta > 2000)
                c->viewCache.valid = false;
            delta = c->caretCache.len < 0 ? 0 : len - c->caretCache.len;
            if (delta < 0) delta = -delta;
            if (c->caretCache.pos > editFrom || c->caretCache.pos > len || delta > 2000)
                c->caretCache.valid = false;
        }
        if (!c->numsShown) {
            c->textDirty = false;
        } else if (!waitCopy && modelReady) {
            // [keep] line count = line table size when the document copy is current (see LineModelUsable)
            c->totalLogical = std::max<LONG>(logical, 1);
            c->gutterKnown = true;
            c->textDirty = false;
        }
        c->sigValid = false;
    }

    c->mkOff = HiddenLeft(c->edit);

    c->nativeNums = NativeLineNumbers(c);
    int w;
    if (c->numsShown) {
        if (c->nativeNums) {
            int dpi = (int)GetDpiForWindow(c->edit);
            if (dpi <= 0) dpi = 96;
            w = (c->mkOn && g_markersEnabled.load()) ? MulDiv(kMkStripDip, dpi, 96) + c->mkOff : 0;
        } else if (!c->gutterKnown && len > 200000 && !plainOnly) {
            w = 0;
        } else {
            int digits = std::max(2, CountDigits(c->totalLogical));
            w = MeasureGutterWidth(c, digits);
        }
    } else {
        int dpi = (int)GetDpiForWindow(c->edit);
        w = MulDiv(kMkStripDip, dpi > 0 ? dpi : 96, 96) + c->mkOff;
    }
    if (w != c->gutterW || fontChanged) {
        c->gutterW = w;
        c->insetDirty = true;
        c->lastPlacement = {};
        c->sigValid = false;
    }

    Reposition(c);

    LONG first = (LONG)SendMessageW(c->edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    POINT scroll{};
    SendMessageW(c->edit, EM_GETSCROLLPOS, 0, (LPARAM)&scroll);
    DWORD s = 0, e = 0;
    SendMessageW(c->edit, EM_GETSEL, (WPARAM)&s, (LPARAM)&e);
    RECT cr;
    GetClientRect(c->edit, &cr);
    if (!c->sigValid || first != c->sFirst || scroll.y != c->sScroll.y || e != c->sSelE ||
        s != c->sSelS || cr.right != c->sW || cr.bottom != c->sH) {
        c->sigValid = true;
        c->sFirst = first;
        c->sScroll = scroll;
        c->sSelS = s;
        c->sSelE = e;
        c->sW = cr.right;
        c->sH = cr.bottom;
        InvalidateRect(c->gutter, nullptr, FALSE);
    }
}

// [keep] adaptive tick rate: fast only while busy, slow backstop otherwise; WakeTick() speeds it up
static void SetTickRate(EditorCtx* c, UINT ms) {
    if (!c->gutter || c->tickMs == ms) return;
    c->tickMs = ms;
    if (ms) {
        if (!SetTimer(c->gutter, kTickTimer, ms, nullptr)) c->tickMs = 0;
    } else {
        KillTimer(c->gutter, kTickTimer);
    }
}

static void WakeTick(EditorCtx* c) {
    c->fastUntil = GetTickCount64() + kTickGraceMs;
    SetTickRate(c, kTickFastMs);
}

static bool TickBusy(EditorCtx* c, ULONGLONG now) {
    if (now - c->sizeTick < 200) return true;
    if (c->mmDrag || c->mmDragPending) return true;
    if (GetCapture() == c->edit) return true;
    if (c->settle > 0 && (c->active || c->mmActive)) return true;
    if (c->synSettle > 0 && c->lang >= 0) return true;
    if (c->mkOn && c->mkHave && !c->mkFrozen && now < c->mkFollowUntil) return true;
    if (c->docStale && (c->lang >= 0 || c->mmActive || c->mkOn)) return true;
    return false;
}

static void SettleTickRate(EditorCtx* c) {
    if (!c->gutter) return;
    ULONGLONG now = GetTickCount64();
    bool fast = now < c->fastUntil;
    if (!fast) {
        HWND top = GetAncestor(c->edit, GA_ROOT);
        bool dormant = !IsWindowVisible(c->edit) || (top && IsIconic(top));
        fast = !dormant && TickBusy(c, now);
    }
    SetTickRate(c, fast ? kTickFastMs : kTickSlowMs);
}

static bool WrapOn(EditorCtx* c) {
    if (c->docOk && c->docLines > 0 && c->wrapLen > 0) return DetectWrap(c);
    if (!LineModelUsable(c)) return c->wrapOn;
    c->wrapKnown = true;
    return c->wrapOn;
}

static void MultiCaretRedraw(EditorCtx* c);

static void FolderSync(EditorCtx* c);

static void Tick(EditorCtx* c) {
    if (c->inTick || !IsWindow(c->edit)) return;
    c->inTick = true;
    struct Guard {
        EditorCtx* c;
        ~Guard() { c->inTick = false; }
    } guard{c};
    // [keep] re-pick the timer rate on every exit of this tick
    struct RateGuard {
        EditorCtx* c;
        ~RateGuard() { SettleTickRate(c); }
    } rateGuard{c};

    // [keep] skip the tick while minimized (IsWindowVisible stays true)
    {
        HWND topWnd = GetAncestor(c->edit, GA_ROOT);
        if (topWnd && IsIconic(topWnd)) return;
    }

    // [keep] at the slow rate run the periodic title/theme checks on every tick
    if (c->tickMs >= kTickSlowMs && !c->inMsg) {
        c->synTick = 14;
        c->tickCount = 29;
    }

    FolderSync(c);
    SyntaxTick(c);

    bool wantGutter = g_enabled.load() || (c->mkOn && g_markersEnabled.load());
    if (wantGutter != c->active) {
        if (wantGutter)
            Activate(c);
        else
            Deactivate(c);
    }
    bool wantMinimap = g_minimapEnabled.load() && c->minimap;
    if (!wantMinimap && c->mmActive) DeactivateMinimap(c);
    if (!c->gutter || (!c->active && !wantMinimap)) {
        SyncScrollBars(c);
        return;
    }

    if (!IsWindowVisible(c->edit)) {
        if (IsWindowVisible(c->gutter)) ShowWindow(c->gutter, SW_HIDE);
        if (c->minimap && IsWindowVisible(c->minimap)) ShowWindow(c->minimap, SW_HIDE);
        c->lastPlacement = {};
        c->mmPlacement = {};
        return;
    }

    bool fontChanged = UpdateFont(c);

    bool wrapNow = WrapOn(c);
    bool wantGap = c->mmActive && wrapNow;
    bool relayout = false;
    if (wrapNow != c->wrapOn) {
        c->wrapOn = wrapNow;
        relayout = true;
    }
    if (wantGap != c->wrapGap) {
        c->wrapGap = wantGap;
        ApplyInset(c);
        c->sigValid = false;
        c->mmSigValid = false;
        relayout = true;
    }
    if (wrapNow && c->pvActive && c->pvDiffMode) {
        LONG visual = c->liveLines > 0 ? c->liveLines
                      : (c->liveLen > 200000 && c->docLines > 0 ? c->docLines : (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0));
        unsigned long long key = ((unsigned long long)(unsigned long)visual << 24) ^ (unsigned long long)(unsigned int)EditorTextWidth(c);
        // [keep] throttle: re-wrapping a large diff on every visual-line change made typing lag
        const ULONGLONG wrapNowMs = GetTickCount64();
        if (key != c->pv.df.edKey && (c->pv.df.logRows.size() < 2000 || wrapNowMs - c->pv.df.wrapAt >= 250)) {
            c->pv.df.edKey = key;
            c->pv.df.wrapAt = wrapNowMs;
            if (c->pv.df.wrapCols > 0) c->pv.df.wrapCols = -1;
            relayout = true;
        }
    }
    if (relayout) {
        HWND dv = c->pv.df.view;
        if (c->pvActive && c->pvDiffMode && dv && IsWindow(dv)) SendMessageW(dv, WM_SIZE, 0, 0);
    }

    int epoch = g_themeEpoch.load();
    if (epoch != c->themeEpoch || ++c->tickCount % 30 == 0) {
        bool epochChanged = epoch != c->themeEpoch;
        c->themeEpoch = epoch;
        bool d = IsDarkTheme(c);
        if (d != c->dark || fontChanged || epochChanged) {
            c->dark = d;
            c->sigValid = false;
            c->mmSigValid = false;
            c->settle = std::max(c->settle, 40);
        }
        if (!c->rectFallback && LeftInset(c) > 0 && !InsetHonored(c, LeftInset(c))) {
            if (++c->insetFailures >= 3) {
                c->rectFallback = true;
                ApplyInset(c);
            }
        } else {
            c->insetFailures = 0;
        }
    }

    if (c->settle > 0 && !c->inMsg) {
        c->settle--;
        c->sigValid = false;
    }

    if (c->active) GutterTick(c, fontChanged);
    if (wantMinimap && !c->inMsg) MinimapTick(c);
    if (c->insetDirty) {
        c->insetDirty = false;
        ApplyInset(c);
    }
    SyncScrollBars(c);
}

// [keep] calibration is per editor now (was shared g_cal* globals)
static void DrawNumbers(EditorCtx* c, HDC dc, int w, const Palette& pal) {
    HWND edit = c->edit;
    LONG lineCount = c->liveLines;
    LONG first = (LONG)SendMessageW(edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    LONG v = first > 0 ? first - 1 : 0;
    RECT cr;
    GetClientRect(edit, &cr);

    LONG idx = (LONG)SendMessageW(edit, EM_LINEINDEX, v, 0);
    if (idx < 0) return;
    LONG breaks = BreaksBefore(c, c->viewCache, idx);

    DWORD cs = 0, ce = 0;
    SendMessageW(edit, EM_GETSEL, (WPARAM)&cs, (LPARAM)&ce);
    if (!c->caretCache.valid) c->caretCache = c->viewCache;
    LONG countedCaretLine = BreaksBefore(c, c->caretCache, (LONG)ce) + 1;

    int padR = MulDiv(10, (int)GetDpiForWindow(edit), 96);
    struct Row {
        LONG idx;
        LONG v;
        int y;
        LONG label;
        bool rel;
        int x;
        LONG line;
    };
    GETTEXTLENGTHEX gtlLive = {GTL_NUMCHARS, 1200};
    LONG liveLen = (LONG)SendMessageW(edit, EM_GETTEXTLENGTHEX, (WPARAM)&gtlLive, 0);
    if (liveLen <= 0) liveLen = c->liveLen;
    LONG docLen = liveLen > 0 ? liveLen : ExpectedEditorLength(c);
    if (docLen <= 0 && lineCount <= 0) return;

    bool modelOk = liveLen > 0 && c->docOk && c->docLines > 0 && c->docSynLen == liveLen &&
                   !c->docText.empty() && idx <= (LONG)c->docText.size();
    if (modelOk) {
        if (c->mmBuiltRev != c->docRev) BuildMmLines(c);
        modelOk = !c->mmStart.empty() && (size_t)c->mmStart.size() == (size_t)c->docLines;
    }

    TEXTMETRICW gtm{};
    GetTextMetricsW(dc, &gtm);
    int fbPitch = (int)(gtm.tmHeight + gtm.tmExternalLeading);
    if (c->calPitchValid && c->calPitch > fbPitch) fbPitch = c->calPitch;
    if (fbPitch <= 0) fbPitch = 16;

    std::vector<Row> rowList;
    bool firstRow = true;
    LONG i = idx;
    for (int n = 0; n < 500 && i >= 0; n++) {
        if (liveLen > 0 && i > liveLen) break;
        POINT pt{};
        bool havePt = PosFromChar(edit, i, &pt);
        if (!havePt) {
            if (rowList.empty()) break;
            pt.x = rowList.back().x;
            pt.y = rowList.back().y + std::max(1, fbPitch);
        }
        if (pt.y > cr.bottom) break;

        LONG line = breaks;
        bool isStart = false;
        if (modelOk && i <= (LONG)c->docText.size()) {
            LONG ml = MmLineOf(c, i);
            if (ml >= 0 && (size_t)ml < c->mmStart.size()) {
                line = ml;
                isStart = (i == (LONG)c->mmStart[(size_t)ml]);
            } else {
                modelOk = false;
            }
        }
        if (modelOk) {
            breaks = line;
        } else {
            isStart = RowStartsParagraphByGap(edit, v, i);
            if (!firstRow && isStart) breaks++;
            line = breaks;
        }
        if (!isStart && !c->wrapOn && !c->rowsSplit) {
            c->wrapKnown = true;
            c->wrapOn = true;
            c->wrapW = -1;
            c->liveLines = 0;
            c->linesLen = -1;
        }
        firstRow = false;

        bool rel = (i > 0 && i < docLen);
        if (rel && !rowList.empty() && pt.y <= rowList.back().y) rel = false;
        rowList.push_back({i, v, pt.y, isStart ? line + 1 : 0, rel, (int)pt.x, line + 1});
        v++;
        if (i >= docLen) break;
        LONG ni = (LONG)SendMessageW(edit, EM_LINEINDEX, v, 0);
        if (ni <= i) {
            LONG ll = (LONG)SendMessageW(edit, EM_LINELENGTH, i, 0);
            if (ll < 0) ll = 0;
            ni = i + std::max<LONG>(ll, 1);
        }
        if (ni <= i) break;
        i = ni;
    }

    int rowPitch = 0;
    if (!rowList.empty()) {
        if (c->calKey != c->fontPx) {
            c->calKey = c->fontPx;
            c->calPitchValid = c->calOriginValid = false;
        }
        POINT sp{};
        SendMessageW(edit, EM_GETSCROLLPOS, 0, (LPARAM)&sp);

        int pitch = 0;
        for (size_t k = 0; k + 1 < rowList.size(); k++) {
            if (rowList[k].rel && rowList[k + 1].rel && rowList[k + 1].v == rowList[k].v + 1) {
                int d = rowList[k + 1].y - rowList[k].y;
                if (d > 0 && (pitch == 0 || d < pitch)) pitch = d;
            }
        }
        if (pitch > 0) {
            c->calPitch = pitch;
            c->calPitchValid = true;
        } else if (c->calPitchValid) {
            pitch = c->calPitch;
        } else {
            TEXTMETRICW t{};
            GetTextMetricsW(dc, &t);
            pitch = t.tmHeight + t.tmExternalLeading;
        }

        rowPitch = pitch;

        if (c->calPitchValid) {
            for (const Row& r : rowList) {
                if (r.rel && r.idx > 0 && r.idx < docLen) {
                    c->calOrigin = r.y - (int)r.v * pitch + sp.y;
                    c->calOriginValid = true;
                    break;
                }
            }
        }

        for (int k = 0; k < (int)rowList.size(); k++) {
            if (rowList[k].rel) continue;
            int ref = -1;
            for (int d = 1; d < (int)rowList.size() && ref < 0; d++) {
                if (k - d >= 0 && rowList[k - d].rel) ref = k - d;
                else if (k + d < (int)rowList.size() && rowList[k + d].rel) ref = k + d;
            }
            if (ref >= 0) {
                rowList[k].y = rowList[ref].y + (k - ref) * pitch;
            } else if (c->calOriginValid) {
                rowList[k].y = c->calOrigin + (int)rowList[k].v * pitch - sp.y;
            } else {
                RECT fr{};
                SendMessageW(edit, EM_GETRECT, 0, (LPARAM)&fr);
                int dpi = (int)GetDpiForWindow(edit);
                int top = fr.top > 0 ? fr.top : MulDiv(16, dpi > 0 ? dpi : 96, 96);
                rowList[k].y = top + (int)rowList[k].v * pitch - sp.y;
            }
        }
    }

    int caretRow = -1;
    for (int k = 0; k < (int)rowList.size(); k++) {
        if (rowList[k].idx <= (LONG)ce) caretRow = k;
        else break;
    }
    if (caretRow >= 0 && caretRow == (int)rowList.size() - 1) {
        LONG li = rowList[caretRow].idx;
        LONG ll = (LONG)SendMessageW(edit, EM_LINELENGTH, li, 0);
        if ((LONG)ce > li + ll) caretRow = -1;
    }
    LONG caretLine = countedCaretLine;
    if (caretRow >= 0) {
        for (int k = caretRow; k >= 0; k--) {
            if (rowList[k].label > 0) {
                caretLine = rowList[k].label;
                break;
            }
        }
    }

    int style = g_highlightStyle.load();
    bool wantUnderline = (style == 1 || style == 3);
    bool wantBold = (style == 2 || style == 3) && c->fontBold;
    bool wantFill = style == 4;
    HGDIOBJ regularFont = GetCurrentObject(dc, OBJ_FONT);
    TEXTMETRICW tm{};
    GetTextMetricsW(dc, &tm);
    int ulThick = std::max(1, MulDiv(1, (int)GetDpiForWindow(edit), 96));
    for (const Row& r : rowList) {
        if (c->nativeNums || r.label <= 0 || !c->numsShown) continue;
        WCHAR b[16];
        int n = wsprintfW(b, L"%ld", r.label);
        bool cur = (r.label == caretLine);
        SIZE sz{};
        if (cur && wantBold) SelectObject(dc, c->fontBold);
        if (cur) GetTextExtentPoint32W(dc, b, n, &sz);
        COLORREF fg = cur ? pal.current : pal.text;
        if (cur && wantFill) {
            RECT fr = {0, r.y, w - 1, r.y + (rowPitch > 0 ? rowPitch : (int)tm.tmHeight)};
            HBRUSH fb = CreateSolidBrush(pal.current);
            FillRect(dc, &fr, fb);
            DeleteObject(fb);
            fg = pal.bg;
        }
        SetTextColor(dc, fg);
        TextOutW(dc, w - padR, r.y, b, n);
        if (cur && wantUnderline) {
            HBRUSH ub = CreateSolidBrush(pal.current);
            RECT ur = {w - padR - sz.cx, r.y + tm.tmAscent + 1, w - padR,
                       r.y + tm.tmAscent + 1 + ulThick};
            FillRect(dc, &ur, ub);
            DeleteObject(ub);
        }
        if (cur && wantBold) SelectObject(dc, regularFont);
    }

    if (c->mkOn && g_markersEnabled.load() && !c->mkState.empty() && rowPitch > 0) {
        int mdpi = (int)GetDpiForWindow(edit);
        if (mdpi <= 0) mdpi = 96;
        const int barW = std::max(2, MulDiv(kMkBarDip, mdpi, 96));
        const COLORREF cols[3] = {0, pal.mkAdd, pal.mkMod};
        for (const Row& r : rowList) {
            size_t li = (size_t)std::max<LONG>(r.line, 1) - 1;
            if (li >= c->mkState.size()) continue;
            uint8_t s = c->mkState[li];
            if (s == 0 || s > 2) continue;
            RECT br = {c->mkOff, r.y, c->mkOff + barW, r.y + rowPitch};
            HBRUSH mb = CreateSolidBrush(cols[s]);
            FillRect(dc, &br, mb);
            DeleteObject(mb);
        }
        if (!c->mkDel.empty()) {
            HBRUSH nb = CreateSolidBrush(pal.mkDel);
            HGDIOBJ oldBrush = SelectObject(dc, nb);
            HGDIOBJ oldPen = SelectObject(dc, GetStockObject(NULL_PEN));
            const int hh = std::max(3, MulDiv(4, mdpi, 96));
            const int hw = std::max(barW + 2, MulDiv(5, mdpi, 96));
            auto notch = [&](int y) {
                POINT pts[3] = {{c->mkOff, y - hh}, {c->mkOff + hw, y}, {c->mkOff, y + hh}};
                Polygon(dc, pts, 3);
            };
            for (const Row& r : rowList) {
                if (r.label <= 0) continue;
                if (std::binary_search(c->mkDel.begin(), c->mkDel.end(),
                                       (uint32_t)std::max<LONG>(r.line - 1, 0)))
                    notch(r.y);
            }
            if (std::binary_search(c->mkDel.begin(), c->mkDel.end(), (uint32_t)c->mkState.size())) {
                for (const Row& r : rowList)
                    if (r.v == lineCount - 1) {
                        notch(r.y + rowPitch);
                        break;
                    }
            }
            SelectObject(dc, oldPen);
            SelectObject(dc, oldBrush);
            DeleteObject(nb);
        }
    }
}

static void PaintGutter(EditorCtx* c, HDC hdc, const RECT& rc) {
    int w = rc.right, h = rc.bottom;
    if (w <= 0 || h <= 0) return;
    const Palette& pal = c->dark ? kDark : kLight;

    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);

    if (!c->numsShown && c->gutter) {
        int key = (c->dark ? 1 : 0) | (g_themeEpoch.load() << 1);
        if (key != c->edBgKey) {
            c->edBgKey = key;
            c->edBg = c->dark ? kEditorGuessDark : kEditorGuessLight;
            if (HDC scr = GetDC(nullptr)) {
                POINT o = {0, 0};
                ClientToScreen(c->gutter, &o);
                int gdpi = (int)GetDpiForWindow(c->gutter);
                int gap = MulDiv(2, gdpi > 0 ? gdpi : 96, 96);
                COLORREF px = GetPixel(scr, o.x + w + gap, o.y + h / 2);
                if (px != CLR_INVALID && px != RGB(0, 0, 0)) c->edBg = px;
                ReleaseDC(nullptr, scr);
            }
        }
    }
    {
        HBRUSH bg = CreateSolidBrush((c->numsShown || c->nativeNums) ? pal.bg : c->edBg);
        FillRect(mem, &rc, bg);
        DeleteObject(bg);
        if (c->numsShown && !c->nativeNums) {
            HBRUSH sep = CreateSolidBrush(pal.separator);
            RECT sr = {w - 1, 0, w, h};
            FillRect(mem, &sr, sep);
            DeleteObject(sep);
        }
    }

    if (c->font && IsWindow(c->edit) &&
        (c->gutterKnown || c->liveLen <= 200000 ||
         (c->lang < 0 && !c->mmActive && !c->mkOn && !c->pvActive))) {
        HGDIOBJ oldFont = SelectObject(mem, c->font);
        SetBkMode(mem, TRANSPARENT);
        SetTextAlign(mem, TA_RIGHT | TA_TOP | TA_NOUPDATECP);
        DrawNumbers(c, mem, w, pal);
        SelectObject(mem, oldFont);
    }

    BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

static LRESULT CALLBACK GutterProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_NCCREATE) {
        auto* cs = (CREATESTRUCTW*)lParam;
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
        return DefWindowProcW(h, msg, wParam, lParam);
    }
    auto* c = (EditorCtx*)GetWindowLongPtrW(h, GWLP_USERDATA);
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_TIMER:
            if (wParam == kTickTimer && c && !g_unloading.load()) Tick(c);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            if (c) PaintGutter(c, dc, rc);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_NCDESTROY:
            KillTimer(h, kTickTimer);
            if (c) c->gutter = nullptr;
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(h, msg, wParam, lParam);
}

static D2D1_COLOR_F SynColor(bool dark, int k);

static bool SynDefaultCustom(bool dark) {
    return (dark ? g_synDark : g_synLight)[kcDefault].load(std::memory_order_relaxed) !=
           (dark ? kSynDarkDefaults : kSynLightDefaults)[kcDefault];
}

struct MmCanvas {
    uint32_t* bits;
    int w, h;
};

static inline uint32_t PxOf(COLORREF c) {
    return ((uint32_t)GetRValue(c) << 16) | ((uint32_t)GetGValue(c) << 8) | (uint32_t)GetBValue(c);
}

static COLORREF MixRgb(COLORREF bg, COLORREF fg, int fgPct) {
    auto m = [&](int a, int b) { return (a * (100 - fgPct) + b * fgPct) / 100; };
    return RGB(m(GetRValue(bg), GetRValue(fg)), m(GetGValue(bg), GetGValue(fg)),
               m(GetBValue(bg), GetBValue(fg)));
}

static void MmFill(MmCanvas& cv, int x0, int y0, int x1, int y1, uint32_t col) {
    x0 = std::max(x0, 0);
    y0 = std::max(y0, 0);
    x1 = std::min(x1, cv.w);
    y1 = std::min(y1, cv.h);
    if (x0 >= x1) return;
    for (int y = y0; y < y1; y++)
        std::fill(cv.bits + (size_t)y * cv.w + x0, cv.bits + (size_t)y * cv.w + x1, col);
}

static void MmBlend(MmCanvas& cv, int x0, int y0, int x1, int y1, uint32_t col, int alpha) {
    x0 = std::max(x0, 0);
    y0 = std::max(y0, 0);
    x1 = std::min(x1, cv.w);
    y1 = std::min(y1, cv.h);
    for (int y = y0; y < y1; y++) {
        uint32_t* row = cv.bits + (size_t)y * cv.w;
        for (int x = x0; x < x1; x++) {
            uint32_t d = row[x];
            uint32_t r = (((d >> 16) & 255) * (255 - alpha) + ((col >> 16) & 255) * alpha) / 255;
            uint32_t g = (((d >> 8) & 255) * (255 - alpha) + ((col >> 8) & 255) * alpha) / 255;
            uint32_t b = ((d & 255) * (255 - alpha) + (col & 255) * alpha) / 255;
            row[x] = (r << 16) | (g << 8) | b;
        }
    }
}

static void MmDrawLine(EditorCtx* c, MmCanvas& cv, uint32_t s, uint32_t e, int y, int bh, int x0,
                       int inner, const uint32_t* clsPx) {
    const std::wstring& t = c->docText;
    const bool haveCls = g_syntaxEnabled.load() && c->cls.size() == t.size();
    int col = 0;
    int runStart = -1;
    uint8_t runCls = kcDefault;
    auto flush = [&](int endCol) {
        if (runStart < 0) return;
        int xa = x0 + (int)((int64_t)runStart * inner / kMmCols);
        int xb = x0 + (int)((int64_t)endCol * inner / kMmCols);
        if (xb <= xa) xb = xa + 1;
        MmFill(cv, xa, y, xb, y + bh, clsPx[runCls]);
        runStart = -1;
    };
    for (uint32_t i = s; i < e && col < kMmCols; i++) {
        WCHAR ch = t[i];
        if (ch == L' ') {
            flush(col);
            col++;
            continue;
        }
        if (ch == L'\t') {
            flush(col);
            col += 4 - (col % 4);
            continue;
        }
        uint8_t k = haveCls ? c->cls[i] : (uint8_t)kcDefault;
        if (runStart >= 0 && k != runCls) flush(col);
        if (runStart < 0) {
            runStart = col;
            runCls = k;
        }
        col++;
    }
    flush(std::min(col, kMmCols));
}

static void PaintMinimap(EditorCtx* c, HDC hdc, const RECT& rc) {
    int w = rc.right, h = rc.bottom;
    if (w <= 0 || h <= 0) return;
    const Palette& pal = c->dark ? kDark : kLight;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    uint32_t* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void**)&bits, nullptr, 0);
    if (!bmp || !bits) {
        if (bmp) DeleteObject(bmp);
        return;
    }
    HDC mem = CreateCompatibleDC(hdc);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);

    MmCanvas cv{bits, w, h};
    MmFill(cv, 0, 0, w, h, PxOf(pal.bg));
    MmFill(cv, 0, 0, 1, h, PxOf(pal.separator));

    MmGeo g;
    if (IsWindow(c->edit) && c->docOk && c->mmBuiltRev != c->docRev) BuildMmLines(c);
    if (IsWindow(c->edit) && MmCompute(c, h, g)) {
        int dpi = (int)GetDpiForWindow(c->edit);
        if (dpi <= 0) dpi = 96;
        COLORREF text = c->textColorKnown ? c->textColor
                                          : (c->dark ? RGB(0xD4, 0xD4, 0xD4) : RGB(0x33, 0x33, 0x33));

        uint32_t clsPx[kcCount];
        for (int k = 0; k < kcCount; k++) {
            COLORREF fg = text;
            if (k != kcDefault || SynDefaultCustom(c->dark)) {
                D2D1_COLOR_F col = SynColor(c->dark, k);
                fg = RGB((int)(col.r * 255 + 0.5f), (int)(col.g * 255 + 0.5f),
                         (int)(col.b * 255 + 0.5f));
            }
            clsPx[k] = PxOf(MixRgb(pal.bg, fg, 72));
        }

        int padL = 1 + MulDiv(4, dpi, 96), padR = MulDiv(4, dpi, 96);
        int inner = std::max(1, w - padL - padR);

        if (g.haveModel) {
            const LONG k0 = (LONG)std::floor(g.mmTop);
            const int yOff = -(int)std::lround((g.mmTop - (double)k0) * g.pitch);
            const uint32_t docLen = (uint32_t)c->docText.size();
            for (LONG k = k0; k < g.nLines; k++) {
                int y = yOff + (int)(k - k0) * g.pitch;
                if (y >= h) break;
                uint32_t s = c->mmStart[(size_t)k];
                uint32_t e = (k + 1 < g.nLines) ? c->mmStart[(size_t)k + 1] - 1 : docLen;
                e = std::min(e, docLen);
                if (e > s) MmDrawLine(c, cv, s, e, y, g.bh, padL, inner, clsPx);
            }
        }

        int alpha = (c->mmDrag || c->mmHot) ? 64 : 40;
        MmBlend(cv, 1, g.sliderTop, w, g.sliderTop + g.sliderPx, PxOf(text), alpha);
    }

    BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}
static LRESULT CALLBACK MinimapProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_NCCREATE) {
        auto* cs = (CREATESTRUCTW*)lParam;
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
        return DefWindowProcW(h, msg, wParam, lParam);
    }
    auto* c = (EditorCtx*)GetWindowLongPtrW(h, GWLP_USERDATA);
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            if (c) PaintMinimap(c, dc, rc);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_LBUTTONDOWN: {
            if (!c || !IsWindow(c->edit)) break;
            WakeTick(c);  // [keep] click/drag needs the fast timer
            SetFocus(c->edit);
            RECT rc;
            GetClientRect(h, &rc);
            MmGeo g;
            if (MmCompute(c, rc.bottom, g)) {
                int y = GET_Y_LPARAM(lParam);
                bool onSlider = y >= g.sliderTop && y < g.sliderTop + g.sliderPx;
                if (!onSlider && g_mmClickLine.load()) {
                    const LONG k0 = (LONG)std::floor(g.mmTop);
                    const int yOff = -(int)std::lround((g.mmTop - (double)k0) * g.pitch);
                    LONG line = k0 + (LONG)(std::max(0, y - yOff) / g.pitch);
                    MmJumpToLine(c, g, std::clamp<LONG>(line, 0, g.nLines - 1));
                    InvalidateRect(h, nullptr, FALSE);
                    return 0;
                }
                c->mmGrab = onSlider ? y - g.sliderTop : g.sliderPx / 2;
                c->mmDrag = true;
                c->mmEndRows = -1;
                c->mmDragV = g.view;
                SetCapture(h);
                MmScrollTo(c, g, y - c->mmGrab);
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (!c) break;
            if (!c->mmTracking) {
                TRACKMOUSEEVENT te{sizeof(te), TME_LEAVE, h, 0};
                if (TrackMouseEvent(&te)) c->mmTracking = true;
            }
            if (!c->mmHot) {
                c->mmHot = true;
                InvalidateRect(h, nullptr, FALSE);
            }
            if (c->mmDrag && (wParam & MK_LBUTTON) && IsWindow(c->edit)) {
                c->mmDragY = GET_Y_LPARAM(lParam);
                c->mmDragPending = true;
                WakeTick(c);  // [keep] apply the drag on the fast timer
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (c && c->mmDrag) {
                RECT rc;
                GetClientRect(h, &rc);
                MmApplyPendingDrag(c, rc.bottom);
                c->mmDrag = false;
                c->mmDragV = 0;
                if (GetCapture() == h) ReleaseCapture();
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_CAPTURECHANGED:
            if (c && c->mmDrag) {
                c->mmDrag = false;
                c->mmDragV = 0;
                c->mmDragPending = false;
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSELEAVE:
            if (c) {
                c->mmTracking = false;
                c->mmHot = false;
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEWHEEL:
            if (c && IsWindow(c->edit)) return SendMessageW(c->edit, WM_MOUSEWHEEL, wParam, lParam);
            break;
        case WM_NCDESTROY:
            if (c) c->minimap = nullptr;
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(h, msg, wParam, lParam);
}

// Preview

enum PvKind { pvNone, pvMarkdown, pvRtf, pvCsv, pvTsv, pvJson, pvXml, pvIni, pvDiff, pvHtml };

struct PvPal {
    COLORREF bg, text, muted, link, code, codeBg;
};
constexpr PvPal kPvDark = {RGB(0x27, 0x27, 0x27), RGB(0xE0, 0xE0, 0xE0), RGB(0x9A, 0x9A, 0x9A),
                           RGB(0x6C, 0xB6, 0xFF), RGB(0xF0, 0xA7, 0x7A), RGB(0x3A, 0x3A, 0x3A)};
constexpr PvPal kPvLight = {RGB(0xF9, 0xF9, 0xF9), RGB(0x20, 0x20, 0x20), RGB(0x6A, 0x6A, 0x6A),
                            RGB(0x0B, 0x63, 0xCE), RGB(0xB0, 0x3A, 0x2E), RGB(0xEB, 0xEB, 0xEB)};
constexpr int kPvMinDip = 640;
constexpr ULONGLONG kPvDebounceMs = 300;
constexpr ULONGLONG kWv2DebounceMs = 1500;
constexpr size_t kPvMaxChars = 300000;
constexpr size_t kWv2MaxChars = 16 * 1024 * 1024;
constexpr size_t kWv2NavigateMax = 2000000;
constexpr WCHAR kWv2VirtualUrl[] = L"https://notepadpro.invalid/preview.html";
constexpr UINT kMsgWv2Env = WM_APP + 0x1D2;
constexpr UINT kMsgWv2Ready = WM_APP + 0x1D3;
constexpr size_t kNpos = std::wstring::npos;

static std::wstring PvTrim(const std::wstring& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == L' ' || s[a] == L'\t')) a++;
    while (b > a && (s[b - 1] == L' ' || s[b - 1] == L'\t')) b--;
    return s.substr(a, b - a);
}

static int PvLine(const std::wstring& s, size_t pos) {
    int n = 1;
    for (size_t i = 0; i < pos && i < s.size(); i++)
        if (s[i] == L'\n' || (s[i] == L'\r' && !(i + 1 < s.size() && s[i + 1] == L'\n'))) n++;
    return n;
}

static void RtfText(std::string& o, const std::wstring& s) {
    for (WCHAR ch : s) {
        if (ch == L'\\' || ch == L'{' || ch == L'}') {
            o += '\\';
            o += (char)ch;
        } else if (ch == L'\t') {
            o += "\\tab ";
        } else if (ch == L'\n') {
            o += "\\line ";
        } else if (ch >= 0x20 && ch < 0x80) {
            o += (char)ch;
        } else if (ch >= 0x80) {
            o += "\\u" + std::to_string((int)(short)ch) + "?";
        }
    }
}

static void RtfColor(std::string& o, COLORREF c) {
    o += "\\red" + std::to_string(GetRValue(c)) + "\\green" + std::to_string(GetGValue(c)) +
         "\\blue" + std::to_string(GetBValue(c)) + ";";
}

static void MdInline(std::string& o, const std::wstring& s);

static void MdLink(std::string& o, const std::wstring& text, const std::wstring& url) {
    o += "{\\v\\u57344?}{\\cf2\\ul ";
    if (text == url)
        RtfText(o, text);
    else
        MdInline(o, text);
    o += "}{\\v\\u57345?";
    RtfText(o, url);
    o += "\\u57346?}";
}

static size_t MdFindClose(const std::wstring& s, size_t from, const WCHAR* d) {
    size_t n = wcslen(d);
    for (size_t i = from; i + n <= s.size(); i++) {
        if (s[i] == L'\\') {
            i++;
            continue;
        }
        if (i > from && s.compare(i, n, d) == 0) return i;
    }
    return kNpos;
}

static bool MdUrlAt(const std::wstring& s, size_t i) {
    return s.compare(i, 7, L"http://") == 0 || s.compare(i, 8, L"https://") == 0;
}

static bool MdPunct(WCHAR c) { return c > 32 && c < 127 && !iswalnum(c); }

static bool MdEntity(const std::wstring& s, size_t i, std::wstring& out, size_t& len) {
    size_t e = s.find(L';', i + 1);
    if (e == kNpos || e - i > 12) return false;
    std::wstring b = s.substr(i + 1, e - i - 1);
    uint32_t cp = 0;
    if (b.size() >= 2 && b[0] == L'#') {
        bool hex = b[1] == L'x' || b[1] == L'X';
        size_t k = hex ? 2 : 1;
        if (b.size() == k || b.size() - k > (hex ? 6u : 7u)) return false;
        for (size_t j = k; j < b.size(); j++) {
            WCHAR c = b[j];
            int d;
            if (c >= L'0' && c <= L'9')
                d = c - L'0';
            else if (hex && c >= L'a' && c <= L'f')
                d = c - L'a' + 10;
            else if (hex && c >= L'A' && c <= L'F')
                d = c - L'A' + 10;
            else
                return false;
            cp = cp * (hex ? 16 : 10) + d;
        }
        if (cp == 0 || cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) cp = 0xFFFD;
    } else {
        static const struct {
            const WCHAR* n;
            WCHAR c;
        } T[] = {{L"amp", L'&'}, {L"lt", L'<'}, {L"gt", L'>'}, {L"quot", L'"'}, {L"apos", L'\''},
                 {L"nbsp", 0xA0}, {L"copy", 0xA9}, {L"reg", 0xAE}, {L"trade", 0x2122}, {L"hellip", 0x2026},
                 {L"mdash", 0x2014}, {L"ndash", 0x2013}, {L"lsquo", 0x2018}, {L"rsquo", 0x2019}, {L"ldquo", 0x201C},
                 {L"rdquo", 0x201D}, {L"laquo", 0xAB}, {L"raquo", 0xBB}, {L"bull", 0x2022}, {L"middot", 0xB7},
                 {L"times", 0xD7}, {L"divide", 0xF7}, {L"deg", 0xB0}, {L"plusmn", 0xB1}, {L"micro", 0xB5},
                 {L"para", 0xB6}, {L"sect", 0xA7}, {L"euro", 0x20AC}, {L"pound", 0xA3}, {L"yen", 0xA5},
                 {L"cent", 0xA2}, {L"larr", 0x2190}, {L"rarr", 0x2192}, {L"uarr", 0x2191}, {L"darr", 0x2193},
                 {L"harr", 0x2194}, {L"hearts", 0x2665}, {L"infin", 0x221E}, {L"ne", 0x2260}, {L"le", 0x2264},
                 {L"ge", 0x2265}, {L"frac12", 0xBD}, {L"frac14", 0xBC}, {L"frac34", 0xBE}, {L"AElig", 0xC6},
                 {L"auml", 0xE4}, {L"ouml", 0xF6}, {L"uuml", 0xFC}, {L"Auml", 0xC4}, {L"Ouml", 0xD6},
                 {L"Uuml", 0xDC}, {L"szlig", 0xDF}, {L"eacute", 0xE9}, {L"egrave", 0xE8}, {L"aacute", 0xE1},
                 {L"agrave", 0xE0}, {L"ccedil", 0xE7}, {L"ntilde", 0xF1}};
        for (const auto& t : T)
            if (b == t.n) cp = t.c;
        if (!cp) return false;
    }
    out.clear();
    if (cp > 0xFFFF && sizeof(WCHAR) == 2) {
        cp -= 0x10000;
        out += (WCHAR)(0xD800 + (cp >> 10));
        out += (WCHAR)(0xDC00 + (cp & 0x3FF));
    } else {
        out += (WCHAR)cp;
    }
    len = e - i + 1;
    return true;
}

static size_t MdTagEnd(const std::wstring& s, size_t i, std::wstring& name, bool& close) {
    name.clear();
    close = false;
    if (s.compare(i, 4, L"<!--") == 0) {
        size_t e = s.find(L"-->", i + 4);
        if (e == kNpos) return 0;
        name = L"!--";
        return e + 3;
    }
    size_t k = i + 1;
    if (k < s.size() && s[k] == L'/') {
        close = true;
        k++;
    }
    if (k >= s.size() || s[k] >= 128 || !iswalpha(s[k])) return 0;
    while (k < s.size() && s[k] < 128 && (iswalnum(s[k]) || s[k] == L'-')) name += (WCHAR)towlower(s[k++]);
    if (k < s.size() && !(iswspace(s[k]) || s[k] == L'>' || s[k] == L'/')) return 0;
    WCHAR q = 0;
    for (; k < s.size(); k++) {
        WCHAR c = s[k];
        if (q) {
            if (c == q) q = 0;
        } else if (c == L'"' || c == L'\'') {
            q = c;
        } else if (c == L'>') {
            return k + 1;
        } else if (c == L'<') {
            return 0;
        }
    }
    return 0;
}

static std::wstring MdAttr(const std::wstring& tag, const std::wstring& key) {
    std::wstring lo = tag;
    for (WCHAR& c : lo) c = (WCHAR)towlower(c);
    size_t p = 0;
    while ((p = lo.find(key + L"=", p)) != kNpos) {
        if (p > 0 && iswspace(lo[p - 1])) break;
        p += key.size();
    }
    if (p == kNpos) return L"";
    p += key.size() + 1;
    if (p >= tag.size()) return L"";
    WCHAR q = tag[p];
    size_t e;
    if (q == L'"' || q == L'\'') {
        e = tag.find(q, p + 1);
        return e == kNpos ? std::wstring() : tag.substr(p + 1, e - p - 1);
    }
    e = p;
    while (e < tag.size() && !iswspace(tag[e]) && tag[e] != L'>') e++;
    return tag.substr(p, e - p);
}

static size_t MdCloseTag(const std::wstring& s, size_t from, const std::wstring& nm, size_t& end) {
    for (size_t p = from; (p = s.find(L"</", p)) != kNpos; p += 2) {
        size_t k = p + 2, j = 0;
        while (j < nm.size() && k < s.size() && (WCHAR)towlower(s[k]) == nm[j]) {
            k++;
            j++;
        }
        if (j != nm.size()) continue;
        while (k < s.size() && iswspace(s[k])) k++;
        if (k < s.size() && s[k] == L'>') {
            end = k + 1;
            return p;
        }
    }
    return kNpos;
}

static const char* MdTagFmt(const std::wstring& n) {
    if (n == L"b" || n == L"strong" || n == L"summary") return "\\b ";
    if (n == L"i" || n == L"em") return "\\i ";
    if (n == L"u" || n == L"ins") return "\\ul ";
    if (n == L"del" || n == L"s" || n == L"strike") return "\\strike ";
    if (n == L"code" || n == L"kbd") return "\\f1\\cf4 ";
    if (n == L"sub") return "\\sub ";
    if (n == L"sup") return "\\super ";
    return nullptr;
}

static size_t MdBracketEnd(const std::wstring& s, size_t from) {
    int d = 0;
    for (size_t i = from; i < s.size(); i++) {
        if (s[i] == L'\\') {
            i++;
        } else if (s[i] == L'[') {
            d++;
        } else if (s[i] == L']') {
            if (!d) return i;
            d--;
        }
    }
    return kNpos;
}

static std::wstring MdLabel(const std::wstring& s) {
    std::wstring r;
    bool sp = false;
    for (WCHAR c : s) {
        if (iswspace(c)) {
            sp = !r.empty();
        } else {
            if (sp) r += L' ';
            sp = false;
            r += (WCHAR)towlower(c);
        }
    }
    return r;
}

static void MdPutCp(std::wstring& out, uint32_t cp) {
    if (cp > 0xFFFF && sizeof(WCHAR) == 2) {
        cp -= 0x10000;
        out += (WCHAR)(0xD800 + (cp >> 10));
        out += (WCHAR)(0xDC00 + (cp & 0x3FF));
    } else {
        out += (WCHAR)cp;
    }
}

static uint32_t MdEmoji(const std::wstring& name) {
    static const struct {
        const WCHAR* n;
        uint32_t c;
    } T[] = {{L"smile", 0x1F604}, {L"smiley", 0x1F603}, {L"grinning", 0x1F600}, {L"laughing", 0x1F606}, {L"joy", 0x1F602},
             {L"wink", 0x1F609}, {L"blush", 0x1F60A}, {L"heart_eyes", 0x1F60D}, {L"sunglasses", 0x1F60E}, {L"thinking", 0x1F914},
             {L"neutral_face", 0x1F610}, {L"confused", 0x1F615}, {L"cry", 0x1F622}, {L"sob", 0x1F62D}, {L"scream", 0x1F631},
             {L"angry", 0x1F620}, {L"sweat_smile", 0x1F605}, {L"innocent", 0x1F607}, {L"sleeping", 0x1F634}, {L"clap", 0x1F44F},
             {L"wave", 0x1F44B}, {L"ok_hand", 0x1F44C}, {L"pray", 0x1F64F}, {L"muscle", 0x1F4AA}, {L"+1", 0x1F44D},
             {L"-1", 0x1F44E}, {L"thumbsup", 0x1F44D}, {L"thumbsdown", 0x1F44E}, {L"raised_hands", 0x1F64C}, {L"eyes", 0x1F440},
             {L"point_right", 0x1F449}, {L"point_left", 0x1F448}, {L"point_up", 0x261D}, {L"point_down", 0x1F447},
             {L"heart", 0x2764}, {L"broken_heart", 0x1F494}, {L"green_heart", 0x1F49A}, {L"blue_heart", 0x1F499},
             {L"yellow_heart", 0x1F49B}, {L"purple_heart", 0x1F49C}, {L"star", 0x2B50}, {L"star2", 0x1F31F}, {L"sparkles", 0x2728},
             {L"fire", 0x1F525}, {L"zap", 0x26A1}, {L"boom", 0x1F4A5}, {L"tada", 0x1F389}, {L"balloon", 0x1F388},
             {L"gift", 0x1F381}, {L"trophy", 0x1F3C6}, {L"medal", 0x1F3C5}, {L"rocket", 0x1F680}, {L"airplane", 0x2708},
             {L"car", 0x1F697}, {L"bug", 0x1F41B}, {L"bulb", 0x1F4A1}, {L"memo", 0x1F4DD}, {L"pencil2", 0x270F},
             {L"book", 0x1F4D6}, {L"books", 0x1F4DA}, {L"bookmark", 0x1F516}, {L"link", 0x1F517}, {L"paperclip", 0x1F4CE},
             {L"pushpin", 0x1F4CC}, {L"lock", 0x1F512}, {L"unlock", 0x1F513}, {L"key", 0x1F511}, {L"mag", 0x1F50D},
             {L"bell", 0x1F514}, {L"mega", 0x1F4E3}, {L"warning", 0x26A0}, {L"no_entry", 0x26D4}, {L"no_entry_sign", 0x1F6AB},
             {L"x", 0x274C}, {L"heavy_check_mark", 0x2714}, {L"white_check_mark", 0x2705}, {L"ballot_box_with_check", 0x2611},
             {L"heavy_plus_sign", 0x2795}, {L"heavy_minus_sign", 0x2796}, {L"question", 0x2753}, {L"exclamation", 0x2757},
             {L"bangbang", 0x203C}, {L"construction", 0x1F6A7}, {L"hammer", 0x1F528}, {L"wrench", 0x1F527}, {L"gear", 0x2699},
             {L"package", 0x1F4E6}, {L"computer", 0x1F4BB}, {L"email", 0x1F4E7}, {L"calendar", 0x1F4C5}, {L"hourglass", 0x231B},
             {L"chart_with_upwards_trend", 0x1F4C8}, {L"bar_chart", 0x1F4CA}, {L"clipboard", 0x1F4CB}, {L"file_folder", 0x1F4C1},
             {L"art", 0x1F3A8}, {L"musical_note", 0x1F3B5}, {L"sunny", 0x2600}, {L"cloud", 0x2601}, {L"umbrella", 0x2614},
             {L"snowflake", 0x2744}, {L"rainbow", 0x1F308}, {L"coffee", 0x2615}, {L"beer", 0x1F37A}, {L"pizza", 0x1F355},
             {L"cake", 0x1F370}, {L"dog", 0x1F436}, {L"cat", 0x1F431}, {L"penguin", 0x1F427}, {L"whale", 0x1F433},
             {L"seedling", 0x1F331}, {L"skull", 0x1F480}, {L"ghost", 0x1F47B}, {L"robot", 0x1F916}, {L"100", 0x1F4AF},
             {L"recycle", 0x267B}, {L"arrow_right", 0x27A1}, {L"arrow_left", 0x2B05}, {L"arrow_up", 0x2B06},
             {L"arrow_down", 0x2B07}, {L"information_source", 0x2139}, {L"red_circle", 0x1F534}};
    std::wstring l = name;
    for (WCHAR& c : l) c = (WCHAR)towlower(c);
    for (const auto& t : T)
        if (l == t.n) return t.c;
    return 0;
}

static thread_local const std::unordered_map<std::wstring, std::wstring>* g_mdRefs = nullptr;  // [keep] thread_local: one per window thread

static thread_local const std::unordered_map<std::wstring, std::wstring>* g_mdFoot = nullptr;  // [keep] thread_local
static thread_local std::vector<std::wstring>* g_mdFootOrder = nullptr;  // [keep] thread_local

static thread_local const std::unordered_set<int>* g_mdOpen = nullptr;  // [keep] thread_local

static void MdInline(std::string& o, const std::wstring& s) {
    std::wstring plain;
    auto flush = [&] {
        RtfText(o, plain);
        plain.clear();
    };
    for (size_t i = 0; i < s.size();) {
        WCHAR ch = s[i];
        if (ch == L'\\' && i + 1 < s.size() && MdPunct(s[i + 1])) {
            plain += s[i + 1];
            i += 2;
            continue;
        }
        if (ch == L'`') {
            size_t n = 1;
            while (i + n < s.size() && s[i + n] == L'`') n++;
            size_t e = i + n;
            while ((e = s.find(L'`', e)) != kNpos) {
                size_t m = 1;
                while (e + m < s.size() && s[e + m] == L'`') m++;
                if (m == n) break;
                e += m;
            }
            if (e != kNpos) {
                flush();
                std::wstring c = s.substr(i + n, e - i - n);
                for (WCHAR& x : c)
                    if (x == L'\n') x = L' ';
                if (c.size() >= 2 && c.front() == L' ' && c.back() == L' ' && c.find_first_not_of(L' ') != kNpos) c = c.substr(1, c.size() - 2);
                o += "{\\f1\\cf4 ";
                RtfText(o, c);
                o += "}";
                i = e + n;
                continue;
            }
            plain.append(n, L'`');
            i += n;
            continue;
        }
        if ((ch == L'*' || ch == L'_' || ch == L'~') && i + 1 < s.size() && s[i + 1] == ch) {
            WCHAR d[3] = {ch, ch, 0};
            size_t e = MdFindClose(s, i + 2, d);
            if (e != kNpos) {
                flush();
                o += ch == L'~' ? "{\\strike " : "{\\b ";
                MdInline(o, s.substr(i + 2, e - i - 2));
                o += "}";
                i = e + 2;
                continue;
            }
        }
        if ((ch == L'*' || ch == L'_') && i + 1 < s.size() && s[i + 1] != L' ' &&
            (ch == L'*' || i == 0 || !iswalnum(s[i - 1]))) {
            WCHAR d[2] = {ch, 0};
            size_t e = MdFindClose(s, i + 1, d);
            if (e != kNpos && s[e - 1] != L' ' &&
                (ch == L'*' || e + 1 >= s.size() || !iswalnum(s[e + 1]))) {
                flush();
                o += "{\\i ";
                MdInline(o, s.substr(i + 1, e - i - 1));
                o += "}";
                i = e + 1;
                continue;
            }
        }
        bool img = ch == L'!' && i + 1 < s.size() && s[i + 1] == L'[';
        if (ch == L'[' || img) {
            size_t b = i + (img ? 2 : 1);
            size_t e = s.find(L']', b);
            if (e != kNpos && e + 1 < s.size() && s[e + 1] == L'(') {
                size_t u = s.find(L')', e + 2);
                if (u != kNpos) {
                    flush();
                    if (img) {
                        o += "{\\i\\cf3 [image: ";
                        RtfText(o, s.substr(b, e - b));
                        o += "]}";
                    } else {
                        std::wstring url = PvTrim(s.substr(e + 2, u - e - 2));
                        if (size_t sp = url.find(L' '); sp != kNpos) url.resize(sp);
                        MdLink(o, s.substr(b, e - b), url);
                    }
                    i = u + 1;
                    continue;
                }
            }
        }
        if (ch == L'[' && i + 2 < s.size() && s[i + 1] == L'^' && g_mdFoot && g_mdFootOrder) {
            size_t e = s.find(L']', i + 2);
            if (e != kNpos && e > i + 2) {
                std::wstring lab = MdLabel(s.substr(i + 2, e - i - 2));
                if (g_mdFoot->count(lab)) {
                    size_t idx = 0;
                    while (idx < g_mdFootOrder->size() && (*g_mdFootOrder)[idx] != lab) idx++;
                    if (idx == g_mdFootOrder->size()) g_mdFootOrder->push_back(lab);
                    flush();
                    o += "{\\super\\cf2 " + std::to_string(idx + 1) + "}";
                    i = e + 1;
                    continue;
                }
            }
        }
        if ((ch == L'[' || img) && g_mdRefs) {
            size_t b = i + (img ? 2 : 1);
            size_t e = MdBracketEnd(s, b);
            if (e != kNpos) {
                std::wstring text = s.substr(b, e - b), label = text;
                size_t fin = e + 1;
                if (e + 1 < s.size() && s[e + 1] == L'[') {
                    size_t e2 = s.find(L']', e + 2);
                    if (e2 != kNpos) {
                        if (e2 > e + 2) label = s.substr(e + 2, e2 - e - 2);
                        fin = e2 + 1;
                    }
                }
                auto it = g_mdRefs->find(MdLabel(label));
                if (it != g_mdRefs->end()) {
                    flush();
                    if (img) {
                        o += "{\\i\\cf3 [image: ";
                        RtfText(o, text);
                        o += "]}";
                    } else {
                        MdLink(o, text, it->second);
                    }
                    i = fin;
                    continue;
                }
            }
        }
        if (ch == L'<') {
            size_t e = s.find(L'>', i + 1);
            if (e != kNpos && MdUrlAt(s, i + 1)) {
                flush();
                std::wstring u = s.substr(i + 1, e - i - 1);
                MdLink(o, u, u);
                i = e + 1;
                continue;
            }
        }
        if (ch == L'<') {
            std::wstring nm;
            bool cl = false;
            size_t e = MdTagEnd(s, i, nm, cl);
            if (e) {
                flush();
                size_t ce = 0;
                if (nm == L"!--") {
                } else if (nm == L"br") {
                    o += "\\line ";
                } else if (!cl && (nm == L"script" || nm == L"style")) {
                    if (MdCloseTag(s, e, nm, ce) != kNpos) e = ce;
                } else if (!cl && nm == L"img") {
                    std::wstring alt = MdAttr(s.substr(i, e - i), L"alt");
                    if (!alt.empty()) {
                        o += "{\\i\\cf3 [image: ";
                        RtfText(o, alt);
                        o += "]}";
                    }
                } else if (!cl && nm == L"a") {
                    std::wstring href = MdAttr(s.substr(i, e - i), L"href");
                    size_t cp = MdCloseTag(s, e, nm, ce);
                    if (!href.empty() && cp != kNpos) {
                        MdLink(o, s.substr(e, cp - e), href);
                        e = ce;
                    }
                } else if (!cl && MdTagFmt(nm)) {
                    size_t cp = MdCloseTag(s, e, nm, ce);
                    if (cp != kNpos) {
                        o += std::string("{") + MdTagFmt(nm);
                        MdInline(o, s.substr(e, cp - e));
                        o += "}";
                        e = ce;
                    }
                }
                i = e;
                continue;
            }
        }
        if (ch == L'h' && MdUrlAt(s, i) && (i == 0 || !iswalnum(s[i - 1]))) {
            size_t e = i;
            while (e < s.size() && !iswspace(s[e]) && s[e] != L'<' && s[e] != L'>' && s[e] != L')') e++;
            while (e > i && wcschr(L".,;:!?'\"", s[e - 1])) e--;
            flush();
            std::wstring u = s.substr(i, e - i);
            MdLink(o, u, u);
            i = e;
            continue;
        }
        if (ch == L':' && i + 2 < s.size()) {
            size_t e = i + 1;
            while (e < s.size() && ((s[e] < 128 && iswalnum(s[e])) || s[e] == L'_' || s[e] == L'+' || s[e] == L'-')) e++;
            if (e > i + 1 && e < s.size() && s[e] == L':') {
                if (uint32_t cp = MdEmoji(s.substr(i + 1, e - i - 1))) {
                    std::wstring eg;
                    MdPutCp(eg, cp);
                    flush();
                    o += "{\\f2 ";
                    RtfText(o, eg);
                    o += "}";
                    i = e + 1;
                    continue;
                }
            }
        }
        if (ch == L'&') {
            std::wstring r;
            size_t len = 0;
            if (MdEntity(s, i, r, len)) {
                plain += r;
                i += len;
                continue;
            }
        }
        plain += ch;
        i++;
    }
    flush();
}

static bool MdIsHr(const std::wstring& t) {
    if (t.size() < 3 || (t[0] != L'-' && t[0] != L'*' && t[0] != L'_')) return false;
    int cnt = 0;
    for (WCHAR ch : t) {
        if (ch == t[0])
            cnt++;
        else if (ch != L' ')
            return false;
    }
    return cnt >= 3;
}

static bool MdIsSep(const std::wstring& line) {
    std::wstring t = PvTrim(line);
    if (t.find(L'-') == kNpos || t.find(L'|') == kNpos) return false;
    for (WCHAR ch : t)
        if (ch != L'|' && ch != L'-' && ch != L':' && ch != L' ') return false;
    return true;
}

static std::vector<std::wstring> MdCells(const std::wstring& line) {
    std::wstring t = PvTrim(line);
    if (!t.empty() && t[0] == L'|') t.erase(0, 1);
    if (!t.empty() && t.back() == L'|' && (t.size() < 2 || t[t.size() - 2] != L'\\')) t.pop_back();
    std::vector<std::wstring> c;
    std::wstring cur;
    for (size_t i = 0; i < t.size(); i++) {
        if (t[i] == L'\\' && i + 1 < t.size() && t[i + 1] == L'|') {
            cur += L'|';
            i++;
        } else if (t[i] == L'|') {
            c.push_back(PvTrim(cur));
            cur.clear();
        } else {
            cur += t[i];
        }
    }
    c.push_back(PvTrim(cur));
    return c;
}

static size_t MdListMarker(const std::wstring& s, size_t at, bool& ordered, std::wstring& num) {
    if (at + 1 < s.size() && (s[at] == L'-' || s[at] == L'*' || s[at] == L'+') && s[at + 1] == L' ') {
        ordered = false;
        return 2;
    }
    size_t i = at;
    while (i < s.size() && iswdigit(s[i]) && i - at < 9) i++;
    if (i > at && i + 1 < s.size() && (s[i] == L'.' || s[i] == L')') && s[i + 1] == L' ') {
        ordered = true;
        num = s.substr(at, i - at) + L".";
        return i + 2 - at;
    }
    return 0;
}

static std::wstring MdLower(std::wstring s) {
    for (WCHAR& c : s) c = (WCHAR)towlower(c);
    return s;
}

static int MdCountDetails(const std::wstring& line, bool close) {
    std::wstring l = MdLower(line), pat = close ? L"</details" : L"<details";
    int n = 0;
    for (size_t p = 0; (p = l.find(pat, p)) != kNpos; p += pat.size()) {
        size_t k = p + pat.size();
        if (k >= l.size() || l[k] == L' ' || l[k] == L'>' || l[k] == L'\t' || l[k] == L'/') n++;
    }
    return n;
}

static int MdSetext(const std::wstring& t) {
    if (t.empty() || (t[0] != L'=' && t[0] != L'-')) return 0;
    for (WCHAR c : t)
        if (c != t[0]) return 0;
    return t[0] == L'=' ? 1 : 2;
}

static bool MdAligns(const std::wstring& line, std::vector<char>& al) {
    al.clear();
    if (line.find(L'-') == kNpos) return false;
    for (const std::wstring& c : MdCells(line)) {
        size_t a = 0, b = c.size();
        bool l = a < b && c[a] == L':';
        if (l) a++;
        bool r = b > a && c[b - 1] == L':';
        if (r) b--;
        if (b <= a) return false;
        for (size_t k = a; k < b; k++)
            if (c[k] != L'-') return false;
        al.push_back(l && r ? 1 : r ? 2 : 0);
    }
    return !al.empty();
}

static bool MdBs(const std::wstring& s) {
    size_t k = 0;
    while (k < s.size() && s[s.size() - 1 - k] == L'\\') k++;
    return k % 2 == 1;
}

static size_t MdSkipWs(const std::wstring& s, size_t p, bool oneNl) {
    while (p < s.size()) {
        if (s[p] == L' ' || s[p] == L'\t') {
            p++;
        } else if (oneNl && s[p] == L'\n') {
            oneNl = false;
            p++;
        } else {
            break;
        }
    }
    return p;
}

static bool MdTitle(const std::wstring& s, size_t p, size_t& e) {
    WCHAR o = s[p], c = o == L'(' ? L')' : o;
    for (size_t k = p + 1; k < s.size(); k++) {
        if (s[k] == L'\\') {
            k++;
        } else if (s[k] == c) {
            e = k + 1;
            return true;
        } else if (o == L'(' && s[k] == L'(') {
            return false;
        }
    }
    return false;
}

static size_t MdParseDef(const std::vector<std::wstring>& L, size_t n, std::wstring& label, std::wstring& url) {
    std::wstring s;
    size_t cnt = 0;
    for (size_t k = n; k < L.size() && cnt < 6 && !PvTrim(L[k]).empty(); k++, cnt++) {
        s += L[k];
        s += L'\n';
    }
    size_t i = 0;
    while (i < s.size() && i < 3 && s[i] == L' ') i++;
    if (i >= s.size() || s[i] != L'[') return 0;
    size_t e = MdBracketEnd(s, i + 1);
    if (e == kNpos || e + 1 >= s.size() || s[e + 1] != L':') return 0;
    label = s.substr(i + 1, e - i - 1);
    if (PvTrim(label).empty() || label[0] == L'^') return 0;
    i = MdSkipWs(s, e + 2, true);
    if (i >= s.size()) return 0;
    size_t d = i;
    std::wstring raw;
    if (s[i] == L'<') {
        size_t g = s.find(L'>', i + 1);
        if (g == kNpos || s.find(L'\n', i) < g) return 0;
        raw = s.substr(i + 1, g - i - 1);
        i = g + 1;
    } else {
        int depth = 0;
        while (i < s.size() && s[i] > L' ') {
            if (s[i] == L'\\' && i + 1 < s.size() && s[i + 1] > L' ') {
                i++;
            } else if (s[i] == L'(') {
                depth++;
            } else if (s[i] == L')' && depth-- == 0) {
                return 0;
            }
            i++;
        }
        if (i == d) return 0;
        raw = s.substr(d, i - d);
    }
    url.clear();
    for (size_t k = 0; k < raw.size(); k++) {
        if (raw[k] == L'\\' && k + 1 < raw.size() && MdPunct(raw[k + 1])) k++;
        url += raw[k];
    }
    size_t afterDest = i, endPos = i;
    size_t p0 = MdSkipWs(s, afterDest, false);
    bool sameLine = p0 < s.size() && s[p0] != L'\n';
    size_t t = MdSkipWs(s, afterDest, true);
    if (t < s.size() && t > afterDest && (s[t] == L'"' || s[t] == L'\'' || s[t] == L'(')) {
        size_t te = 0;
        if (MdTitle(s, t, te)) {
            size_t r = MdSkipWs(s, te, false);
            if (r >= s.size() || s[r] == L'\n')
                endPos = te;
            else if (sameLine)
                return 0;
        } else if (sameLine) {
            return 0;
        }
    } else if (sameLine) {
        return 0;
    }
    return (size_t)std::count(s.begin(), s.begin() + endPos, L'\n') + 1;
}

static std::wstring MdUnquote(const std::wstring& s) {
    size_t i = 0;
    for (;;) {
        size_t j = i;
        while (j < s.size() && j - i < 3 && s[j] == L' ') j++;
        if (j < s.size() && s[j] == L'>') {
            j++;
            if (j < s.size() && s[j] == L' ') j++;
            i = j;
        } else {
            break;
        }
    }
    return s.substr(i);
}

static bool MdInterrupts(const std::wstring& raw);

static int MdLang(const std::wstring& info) {
    std::wstring w;
    for (WCHAR c : info) {
        if (iswspace(c) || c == L'{') break;
        w += (WCHAR)towlower(c);
    }
    static const struct {
        const WCHAR* a;
        const WCHAR* ext;
    } A[] = {{L"c++", L"cpp"}, {L"c#", L"cs"}, {L"csharp", L"cs"}, {L"javascript", L"js"}, {L"node", L"js"},
             {L"nodejs", L"js"}, {L"typescript", L"ts"}, {L"python", L"py"}, {L"python3", L"py"}, {L"py3", L"py"},
             {L"json5", L"json"}, {L"hxx", L"hpp"}};
    for (const auto& a : A)
        if (w == a.a) w = a.ext;
    if (w.empty()) return -1;
    auto& langs = Langs();
    for (size_t i = 0; i < langs.size(); i++) {
        const WCHAR* q = langs[i].exts;
        while (*q) {
            while (*q == L' ') q++;
            const WCHAR* e = q;
            while (*e && *e != L' ') e++;
            if ((size_t)(e - q) == w.size() && wcsncmp(q, w.c_str(), w.size()) == 0) return (int)i;
            q = e;
        }
    }
    return -1;
}

static void MdCollectRefs(const std::vector<std::wstring>& L, std::unordered_map<std::wstring, std::wstring>& refs,
                          std::unordered_map<std::wstring, std::wstring>& foots, std::vector<char>& skip) {
    std::vector<std::wstring> S;
    for (const std::wstring& l : L) S.push_back(MdUnquote(l));
    bool fence = false, para = false;
    WCHAR fc = 0;
    size_t fl = 0;
    for (size_t n = 0; n < S.size(); n++) {
        std::wstring t = PvTrim(S[n]);
        size_t ind = 0;
        int w = 0;
        while (ind < S[n].size() && (S[n][ind] == L' ' || S[n][ind] == L'\t')) w += S[n][ind++] == L'\t' ? 4 : 1;
        if (fence) {
            size_t k = 0;
            while (k < t.size() && t[k] == fc) k++;
            if (k >= fl && k == t.size()) fence = false;
            continue;
        }
        if (t.empty()) {
            para = false;
            continue;
        }
        if (w < 4 && (t[0] == L'`' || t[0] == L'~')) {
            size_t k = 0;
            while (k < t.size() && t[k] == t[0]) k++;
            if (k >= 3 && (t[0] == L'~' || t.find(L'`', k) == kNpos)) {
                fence = true;
                fc = t[0];
                fl = k;
                para = false;
                continue;
            }
        }
        if (!para && w < 4 && t.compare(0, 2, L"[^") == 0) {
            size_t e = t.find(L"]:");
            if (e != kNpos && e > 2 && t.substr(2, e - 2).find_first_of(L" \t[]") == kNpos) {
                std::wstring txt = PvTrim(t.substr(e + 2));
                size_t k = n + 1;
                for (; k < S.size() && !PvTrim(S[k]).empty() && !MdInterrupts(S[k]) && PvTrim(S[k]).compare(0, 2, L"[^") != 0; k++) {
                    txt += L' ';
                    txt += PvTrim(S[k]);
                }
                foots.emplace(MdLabel(t.substr(2, e - 2)), txt);
                for (size_t m = n; m < k; m++) skip[m] = 1;
                n = k - 1;
                continue;
            }
        }
        if (!para && w < 4) {
            std::wstring lab, url;
            if (size_t c = MdParseDef(S, n, lab, url)) {
                refs.emplace(MdLabel(lab), url);
                for (size_t k = 0; k < c; k++) skip[n + k] = 1;
                n += c - 1;
                continue;
            }
        }
        if (w >= 4 && !para) continue;
        para = t[0] != L'#' && !MdIsHr(t);
    }
}

static int MdHtmlKind(const std::wstring& t, bool allow7) {
    if (t.empty() || t[0] != L'<') return 0;
    std::wstring l = t.substr(0, 12);
    for (WCHAR& c : l) c = (WCHAR)towlower(c);
    auto word = [&](const WCHAR* w) {
        size_t n = wcslen(w);
        return l.compare(0, n, w) == 0 && (l.size() == n || l[n] == L' ' || l[n] == L'\t' || l[n] == L'>');
    };
    if (word(L"<script") || word(L"<pre") || word(L"<style")) return 1;
    if (l.compare(0, 4, L"<!--") == 0) return 2;
    if (l.compare(0, 2, L"<?") == 0) return 3;
    if (l.compare(0, 9, L"<![cdata[") == 0) return 5;
    if (t.size() > 2 && t[1] == L'!' && t[2] >= L'A' && t[2] <= L'Z') return 4;
    static const std::wstring kBlk =
        L" address article aside base basefont blockquote body caption center col colgroup dd details dialog dir div "
        L"dl dt fieldset figcaption figure footer form frame frameset h1 h2 h3 h4 h5 h6 head header hr html iframe "
        L"legend li link main menu menuitem nav noframes ol optgroup option p param section source summary table "
        L"tbody td tfoot th thead title tr track ul ";
    size_t k = t.size() > 1 && t[1] == L'/' ? 2 : 1;
    std::wstring nm;
    while (k < t.size() && t[k] < 128 && iswalnum(t[k])) nm += (WCHAR)towlower(t[k++]);
    if (!nm.empty() && kBlk.find(L" " + nm + L" ") != kNpos &&
        (k >= t.size() || t[k] == L' ' || t[k] == L'\t' || t[k] == L'>' || t.compare(k, 2, L"/>") == 0))
        return 6;
    if (allow7) {
        std::wstring n2;
        bool cl;
        size_t e = MdTagEnd(t, 0, n2, cl);
        if (e && n2 != L"script" && n2 != L"style" && n2 != L"pre" && n2 != L"!--" && PvTrim(t.substr(e)).empty())
            return 7;
    }
    return 0;
}

static bool MdHtmlEnds(int k, const std::wstring& line, size_t from) {
    std::wstring l = line;
    if (k == 1)
        for (WCHAR& c : l) c = (WCHAR)towlower(c);
    if (from > l.size()) from = l.size();
    switch (k) {
        case 1:
            return l.find(L"</script>", from) != kNpos || l.find(L"</pre>", from) != kNpos ||
                   l.find(L"</style>", from) != kNpos;
        case 2:
            return l.find(L"-->", from) != kNpos;
        case 3:
            return l.find(L"?>", from) != kNpos;
        case 4:
            return l.find(L'>', from) != kNpos;
        default:
            return l.find(L"]]>", from) != kNpos;
    }
}

static std::wstring MdStripTags(const std::wstring& s, bool vis) {
    std::wstring r;
    for (size_t i = 0; i < s.size();) {
        std::wstring nm;
        bool cl = false;
        size_t e = s[i] == L'<' ? MdTagEnd(s, i, nm, cl) : 0;
        if (e) {
            if (vis && nm == L"img" && !cl && !MdAttr(s.substr(i, e - i), L"alt").empty()) r += L'x';
            i = e;
        } else {
            r += s[i++];
        }
    }
    return r;
}

static std::wstring MdLiteral(const std::wstring& s) {
    std::wstring r;
    for (size_t i = 0; i < s.size();) {
        std::wstring nm;
        bool cl = false;
        size_t e = s[i] == L'<' ? MdTagEnd(s, i, nm, cl) : 0;
        if (!e && s[i] == L'h' && MdUrlAt(s, i) && (i == 0 || !iswalnum(s[i - 1]))) {
            e = i;
            while (e < s.size() && !iswspace(s[e]) && s[e] != L'<' && s[e] != L'>') e++;
        }
        if (e) {
            r.append(s, i, e - i);
            i = e;
            continue;
        }
        if (s[i] && wcschr(L"\\`*_~[]!|", s[i])) r += L'\\';
        r += s[i++];
    }
    return r;
}

static bool MdInterrupts(const std::wstring& raw) {
    std::wstring t = PvTrim(raw);
    if (t.empty()) return true;
    size_t ind = 0;
    while (ind < raw.size() && raw[ind] == L' ') ind++;
    if (ind >= 4) return false;
    if (t[0] == L'>') return true;
    if (t[0] == L'#') {
        size_t k = 0;
        while (k < t.size() && t[k] == L'#') k++;
        if (k <= 6 && (k == t.size() || t[k] == L' ')) return true;
    }
    if (t.compare(0, 3, L"```") == 0 || t.compare(0, 3, L"~~~") == 0 || MdIsHr(t)) return true;
    bool ord = false;
    std::wstring num;
    if (MdListMarker(raw, ind, ord, num)) return true;
    int hk = MdHtmlKind(t, false);
    return hk >= 1 && hk <= 6;
}

// Markdown Preview
static std::string MarkdownToRtf(const std::wstring& doc, const PvPal& pal, int tw, int fs) {
    auto fsz = [&](int pct) { return "\\fs" + std::to_string(std::max(8, fs * pct / 100)); };
    std::vector<std::wstring> Lines;
    {
        std::wstring cur;
        for (size_t i = 0; i < doc.size(); i++) {
            WCHAR ch = doc[i];
            if (ch == L'\r' || ch == L'\n') {
                if (ch == L'\n' && i > 0 && doc[i - 1] == L'\r') continue;
                Lines.push_back(cur);
                cur.clear();
            } else {
                cur += ch;
            }
        }
        Lines.push_back(cur);
    }
    std::unordered_map<std::wstring, std::wstring> refs, foots;
    std::vector<char> Skip(Lines.size(), 0);
    MdCollectRefs(Lines, refs, foots, Skip);
    std::vector<std::wstring> footOrder;
    g_mdRefs = &refs;
    g_mdFoot = &foots;
    g_mdFootOrder = &footOrder;
    std::string o = "{\\rtf1\\ansi\\deff0{\\fonttbl{\\f0 Segoe UI;}{\\f1 Consolas;}{\\f2 Segoe UI Emoji;}{\\f3 Segoe UI Symbol;}}{\\colortbl;";
    for (COLORREF c : {pal.text, pal.link, pal.muted, pal.code, pal.codeBg}) RtfColor(o, c);
    const bool dk = &pal == &kPvDark;
    for (COLORREF c : {dk ? RGB(0x4A, 0x4A, 0x4A) : RGB(0xD0, 0xD7, 0xDE), dk ? RGB(0x44, 0x93, 0xF8) : RGB(0x09, 0x69, 0xDA),
                       dk ? RGB(0x3F, 0xB9, 0x50) : RGB(0x1A, 0x7F, 0x37), dk ? RGB(0xAB, 0x7D, 0xF8) : RGB(0x82, 0x50, 0xDF),
                       dk ? RGB(0xD2, 0x99, 0x22) : RGB(0x9A, 0x67, 0x00), dk ? RGB(0xF8, 0x51, 0x49) : RGB(0xD1, 0x24, 0x2F),
                       dk ? RGB(0x2F, 0x2F, 0x2F) : RGB(0xF0, 0xF0, 0xF0)})
        RtfColor(o, c);
    for (int k = 1; k < kcCount; k++) {
        D2D1_COLOR_F c = SynColor(dk, k);
        RtfColor(o, RGB((int)(c.r * 255 + 0.5f), (int)(c.g * 255 + 0.5f), (int)(c.b * 255 + 0.5f)));
    }
    RtfColor(o, pal.bg);
    {
        D2D1_COLOR_F c = SynColor(dk, kcDefault);
        RtfColor(o, RGB((int)(c.r * 255 + 0.5f), (int)(c.g * 255 + 0.5f), (int)(c.b * 255 + 0.5f)));
    }
    o += "}\\f0" + fsz(100) + "\\cf1 ";

    const int em = fs * 10;
    const std::string bsl = "\\sl360\\slmult1", lsl = "\\sl312\\slmult1", csl = "\\sl300\\slmult1";
    auto ns = [](int v) { return std::to_string(v); };
    const std::string nb = "\\brdrs\\brdrw15\\brdrcf" + std::to_string(12 + (int)kcCount);
    auto inl = [&](const std::wstring& s) {
        std::string r;
        MdInline(r, s);
        return r;
    };
    bool cellMode = false;
    int detailsN = 0;
    int baseLi = 0;
    std::string curCf = "\\cf1";
    auto pd = [&] { return std::string(cellMode ? "\\pard\\intbl\\li" : "\\pard\\li") + ns(baseLi); };
    auto sp = [&](int twips) {
        o += pd() + "\\sa0\\sl0\\f0\\b0" + curCf + "\\highlight0\\fs" + ns(std::max(2, twips / 12)) + "\\par" + fsz(100) + "\n";
    };
    auto oneCell = [&](char side, const std::string& spec, int gaph, bool shade, const std::vector<std::string>& ps) {
        o += "\\trowd\\trgaph" + ns(gaph) + "\\trleft0";
        for (char sd : {'t', 'l', 'b', 'r'}) o += std::string("\\clbrdr") + sd + (sd == side ? spec : nb);
        o += std::string(shade ? "\\clcbpat5" : "") + "\\cellx" + ns(tw) + "\n";
        for (size_t k = 0; k < ps.size(); k++) o += ps[k] + (k + 1 < ps.size() ? "\\par\n" : "\\cell");
        o += "\\row\n";
        sp(40);
    };
    auto rule = [&] {
        if (cellMode) {
            o += pd() + bsl + "\\sa" + ns(em / 2) + " {\\f1\\cf6 ";
            for (int k = 0; k < 16; k++) o += "\\u9472?";
            o += "}\\par\n";
            return;
        }
        oneCell('b', "\\brdrs\\brdrw15\\brdrcf6", 0, false, {"\\pard\\intbl\\sa0\\sb0\\sl-15\\slmult0\\fs2 "});
    };
    static const int kHsz[] = {200, 150, 125, 100, 88, 85};
    auto heading = [&](size_t lvl, const std::wstring& h) {
        o += pd() + "\\sb" + ns(em * 14 / 10) + "\\sa" + ns(lvl <= 2 ? em / 6 : em / 2) + "\\sl300\\slmult1\\keepn\\b" + fsz(kHsz[lvl - 1]) + (lvl == 6 ? "\\cf3 " : " ") + inl(h) + "\\b0" + fsz(100) + (lvl == 6 ? curCf : std::string()) + "\\par\n";
        if (lvl <= 2 && !cellMode) {
            rule();
            sp(em * 3 / 10);
        }
    };
    auto codeText = [&](const std::vector<std::wstring>& ls, int lang, bool& hl) {
        std::vector<std::string> out;
        std::vector<uint8_t> cls;
        size_t total = 0;
        for (const auto& l : ls) total += l.size() + 1;
        hl = lang >= 0 && total <= 20000;
        if (hl) {
            std::wstring all;
            for (const auto& l : ls) {
                all += l;
                all += L'\n';
            }
            Tokenize(Langs()[lang], all, cls);
        }
        size_t pos = 0;
        for (const auto& l : ls) {
            std::string r;
            if (!hl) {
                RtfText(r, l);
            } else {
                for (size_t i = 0; i < l.size();) {
                    uint8_t k = cls[pos + i];
                    size_t j = i + 1;
                    while (j < l.size() && cls[pos + j] == k) j++;
                    if (k == kcDefault && !SynDefaultCustom(dk)) {
                        RtfText(r, l.substr(i, j - i));
                    } else {
                        r += "{\\cf" + ns(k == kcDefault ? 13 + (int)kcCount : 12 + k) + " ";
                        RtfText(r, l.substr(i, j - i));
                        r += "}";
                    }
                    i = j;
                }
            }
            pos += l.size() + 1;
            out.push_back(r);
        }
        return out;
    };
    auto codeBlock = [&](const std::vector<std::wstring>& ls, int lang) {
        bool hl = false;
        std::vector<std::string> txt = codeText(ls, lang, hl);
        const std::string cf = hl ? "\\cf1" : "\\cf4";
        if (cellMode) {
            for (const auto& r : txt) o += pd() + csl + "\\sa0 {\\f1" + fsz(90) + cf + "\\highlight5 " + r + "}\\par\n";
            sp(em * 4 / 10);
            return;
        }
        const int pad = em / 2;
        std::vector<std::string> ps;
        for (size_t k = 0; k < txt.size() || k == 0; k++) {
            std::string p = "\\pard\\intbl" + csl + "\\sb" + ns(k == 0 ? pad : 0) + "\\sa" + ns(k + 1 >= txt.size() ? pad : 0) + "\\f1" + fsz(90) + cf + " ";
            if (k < txt.size()) p += txt[k];
            ps.push_back(p);
        }
        oneCell(0, "", 160, true, ps);
        sp(em * 4 / 10);
    };
    auto emitTable = [&](const std::vector<std::vector<std::wstring>>& rows, const std::vector<char>& al, bool vert) {
        size_t cols = al.size();
        if (cellMode) {
            for (size_t r = 0; r < rows.size(); r++) {
                std::string line;
                for (size_t k = 0; k < cols; k++) {
                    if (k) line += "  \\u9474?  ";
                    if (k < rows[r].size()) line += (r == 0 && !vert) || (vert && k == 0) ? "{\\b " + inl(rows[r][k]) + "}" : inl(rows[r][k]);
                }
                o += pd() + lsl + "\\sa" + ns(em / 5) + " " + line + "\\par\n";
            }
            sp(em * 4 / 10);
            return;
        }
        auto vlen = [](const std::wstring& c) {
            int n = 0;
            for (size_t i = 0; i < c.size(); i++) {
                if (c[i] == L']' && i + 1 < c.size() && c[i + 1] == L'(') {
                    size_t e = c.find(L')', i);
                    if (e == kNpos) break;
                    i = e;
                    continue;
                }
                if (c[i] != L'*' && c[i] != L'`' && c[i] != L'[') n++;
            }
            return n;
        };
        std::vector<int> wt(cols, 6);
        int sum = 0;
        for (const auto& r : rows)
            for (size_t k = 0; k < cols && k < r.size(); k++) wt[k] = std::max(wt[k], std::min(vlen(r[k]), 40));
        for (int v : wt) sum += v;
        std::vector<int> xs(cols);
        int x = 0;
        for (size_t k = 0; k < cols; k++) {
            x += std::max(tw / 12, (int)((long long)tw * wt[k] / sum));
            xs[k] = k + 1 == cols ? tw : std::min(x, tw);
        }
        for (size_t r = 0; r < rows.size(); r++) {
            bool head = r == 0 && !vert;
            o += "\\trowd\\trgaph80\\trleft0";
            for (size_t k = 0; k < cols; k++) {
                for (const char* side : {"t", "l", "b", "r"})
                    o += std::string("\\clbrdr") + side + "\\brdrs\\brdrw10\\brdrcf3";
                if (head || (vert && k == 0))
                    o += "\\clcbpat5";
                else if (!vert && r % 2 == 0)
                    o += "\\clcbpat12";
                o += "\\cellx" + ns(xs[k]);
            }
            for (size_t k = 0; k < cols; k++) {
                o += "\\pard\\intbl" + lsl + "\\sb40\\sa40" + (al[k] == 1 ? "\\qc" : al[k] == 2 ? "\\qr" : "\\ql") + (head || (vert && k == 0) ? "\\b " : " ");
                if (k < rows[r].size()) MdInline(o, rows[r][k]);
                o += head || (vert && k == 0) ? "\\b0\\cell" : "\\cell";
            }
            o += "\\row\n";
        }
        sp(em * 6 / 10);
    };
    auto strip4 = [](const std::wstring& r) {
        size_t k = 0;
        int cols = 0;
        while (k < r.size() && cols < 4 && (r[k] == L' ' || r[k] == L'\t')) cols += r[k++] == L'\t' ? 4 : 1;
        return r.substr(k);
    };

    std::function<void(const std::vector<std::wstring>&, const std::vector<char>&)> run;
    int mdDepth = 0;  // [keep] nesting depth of run(); capped so crafted input can't overflow the stack
    constexpr int kMdMaxDepth = 16;
    auto quoteBlock = [&](std::vector<std::wstring> ql, std::vector<char> qs, std::vector<int> qd) {
        int al = -1;
        if (!ql.empty() && qd[0] == 1) {
            std::wstring t0 = PvTrim(ql[0]);
            size_t e = t0.find(L']');
            if (t0.compare(0, 2, L"[!") == 0 && e != kNpos && (e + 1 == t0.size() || iswspace(t0[e + 1]))) {
                std::wstring ty = t0.substr(2, e - 2);
                for (WCHAR& c : ty) c = (WCHAR)towupper(c);
                static const WCHAR* kTy[] = {L"NOTE", L"TIP", L"IMPORTANT", L"WARNING", L"CAUTION"};
                for (int k = 0; k < 5; k++)
                    if (ty == kTy[k]) al = k;
                if (al >= 0) {
                    std::wstring rest = PvTrim(t0.substr(e + 1));
                    if (rest.empty()) {
                        ql.erase(ql.begin());
                        qs.erase(qs.begin());
                        qd.erase(qd.begin());
                    } else {
                        ql[0] = rest;
                    }
                }
            }
        }
        bool any = false;
        for (const auto& l : ql)
            if (!PvTrim(l).empty()) any = true;
        if (!any && al < 0) return;
        if (al >= 0 && ql.empty()) {
            ql.push_back(L"");
            qs.push_back(0);
            qd.push_back(1);
        }
        const bool wasCell = cellMode;
        const int oldLi = baseLi;
        const std::string oldCf = curCf;
        std::vector<std::pair<int, std::string>> rows;
        for (size_t i = 0; i < ql.size();) {
            size_t j = i;
            while (j < ql.size() && qd[j] == qd[i]) j++;
            std::vector<std::wstring> sl(ql.begin() + i, ql.begin() + j);
            std::vector<char> ss(qs.begin() + i, qs.begin() + j);
            std::string saved;
            saved.swap(o);
            cellMode = true;
            baseLi = wasCell ? oldLi + 360 : 0;
            curCf = al >= 0 ? "\\cf1" : "\\cf3";
            if (rows.empty() && al >= 0) {
                static const char* kLbl[] = {"Note", "Tip", "Important", "Warning", "Caution"};
                o += pd() + bsl + "\\sa" + ns(em / 4) + " {\\b\\cf" + ns(7 + al) + " " + kLbl[al] + "}\\par\n";
            }
            mdDepth++;  // [keep] depth cap
            run(sl, ss);
            mdDepth--;
            std::string body;
            body.swap(o);
            o.swap(saved);
            cellMode = wasCell;
            baseLi = oldLi;
            curCf = oldCf;
            if (!body.empty()) rows.push_back({qd[i], body});
            i = j;
        }
        if (wasCell) {
            for (const auto& r : rows) o += r.second;
            return;
        }
        for (size_t ri = 0; ri < rows.size(); ri++) {
            std::string body = rows[ri].second;
            if (ri + 1 == rows.size()) {
                size_t lp = body.rfind("\\pard");
                size_t sa = lp == std::string::npos ? std::string::npos : body.find("\\sa", lp);
                if (sa != std::string::npos) {
                    size_t e = sa + 3;
                    while (e < body.size() && isdigit((unsigned char)body[e])) e++;
                    body.replace(sa, e - sa, "\\sa0");
                }
            }
            size_t last = body.rfind("\\par");
            if (last != std::string::npos && body.compare(last, 5, "\\pard") != 0) body.replace(last, 4, "\\cell");
            const int bd = std::min(rows[ri].first, 6);
            o += "\\trowd\\trgaph0\\trleft0";
            for (int k = 0; k < bd; k++)
                o += "\\clbrdrt" + nb + "\\clbrdrl\\brdrs\\brdrw30\\brdrcf" + ns(k == 0 && al >= 0 ? 7 + al : 3) + "\\clbrdrb" + nb + "\\clbrdrr" + nb + "\\cellx" + ns(190 * (k + 1));
            o += "\\clbrdrt" + nb + "\\clbrdrl" + nb + "\\clbrdrb" + nb + "\\clbrdrr" + nb + "\\cellx" + ns(std::max(tw, 190 * bd + 600)) + "\n";
            for (int k = 0; k < bd; k++) o += "\\pard\\intbl\\sa0\\cell";
            o += (al >= 0 ? std::string("\\cf1") : std::string("\\cf3")) + " " + body + "\\row\n";
        }
        sp(em * 8 / 10);
    };

    run = [&](const std::vector<std::wstring>& L, const std::vector<char>& skip) {
        std::wstring para, bullet;
        int pk = 0, plvl = 0, hb = 0;
        std::vector<int> stack;
        auto flush = [&] {
            if (!para.empty()) {
                if (pk == 1) {
                    o += pd() + "\\li" + ns(baseLi + 360 + (plvl + 1) * 360) + "\\fi-300" + lsl + "\\sa" + ns(em / 5) + " ";
                    RtfText(o, bullet);
                    o += "\\tab ";
                } else {
                    o += pd() + bsl + "\\sa" + ns(em * 8 / 10) + " ";
                }
                MdInline(o, para);
                o += "\\par\n";
            }
            para.clear();
            pk = 0;
            hb = 0;
        };
        bool fence = false, icode = false;
        WCHAR fch = 0;
        size_t flen = 0, fin = 0, pend = 0;
        int lang = -1;
        std::vector<std::wstring> cb;
        for (size_t n = 0; n < L.size(); n++) {
            if (skip[n]) continue;
            const std::wstring& raw = L[n];
            std::wstring t = PvTrim(raw);
            size_t ind = 0;
            int w = 0;
            while (ind < raw.size() && (raw[ind] == L' ' || raw[ind] == L'\t')) w += raw[ind++] == L'\t' ? 4 : 1;
            if (fence) {
                size_t k = 0;
                while (k < t.size() && t[k] == fch) k++;
                if (k >= flen && k == t.size()) {
                    fence = false;
                    codeBlock(cb, lang);
                    cb.clear();
                } else {
                    size_t s0 = 0;
                    while (s0 < fin && s0 < raw.size() && raw[s0] == L' ') s0++;
                    cb.push_back(raw.substr(s0));
                }
                continue;
            }
            if (icode) {
                if (t.empty()) {
                    pend++;
                    continue;
                }
                if (w >= 4) {
                    for (; pend; pend--) cb.push_back(L"");
                    cb.push_back(strip4(raw));
                    continue;
                }
                icode = false;
                pend = 0;
                codeBlock(cb, -1);
                cb.clear();
            }
            if (!t.empty() && (w < 4 || !stack.empty()) && (t[0] == L'`' || t[0] == L'~')) {
                size_t k = 0;
                while (k < t.size() && t[k] == t[0]) k++;
                if (k >= 3 && (t[0] == L'~' || t.find(L'`', k) == kNpos)) {
                    flush();
                    fence = true;
                    fch = t[0];
                    flen = k;
                    fin = ind;
                    lang = MdLang(PvTrim(t.substr(k)));
                    cb.clear();
                    continue;
                }
            }
            if (t.empty()) {
                bool wasList = pk == 1 && !para.empty();
                flush();
                if (wasList) sp(em * 7 / 10);
                continue;
            }
            if ((w < 4 || !stack.empty()) && t.size() >= 8 && t[0] == L'<' && _wcsnicmp(t.c_str(), L"<details", 8) == 0 &&
                (t.size() == 8 || t[8] == L' ' || t[8] == L'>' || t[8] == L'\t')) {
                flush();
                if (w == 0) stack.clear();
                int depth = 0;
                size_t e = n;
                for (; e < L.size(); e++) {
                    depth += MdCountDetails(L[e], false) - MdCountDetails(L[e], true);
                    if (depth <= 0) break;
                }
                if (e >= L.size()) e = L.size() - 1;
                std::vector<std::wstring> B(L.begin() + n, L.begin() + e + 1);
                std::vector<char> BS(skip.begin() + n, skip.begin() + e + 1);
                bool attrOpen = false;
                {
                    std::wstring lo = MdLower(B[0]);
                    size_t p = lo.find(L"<details"), q = lo.find(L'>', p);
                    if (q != kNpos) {
                        std::wstring tag = lo.substr(p, q - p);
                        size_t po = tag.find(L" open");
                        attrOpen = po != kNpos && (po + 5 >= tag.size() || tag[po + 5] == L' ' || tag[po + 5] == L'=' || tag[po + 5] == L'/');
                        B[0].erase(p, q - p + 1);
                    }
                }
                {
                    std::wstring lo = MdLower(B.back());
                    size_t p = lo.rfind(L"</details"), q = p == kNpos ? kNpos : lo.find(L'>', p);
                    if (q != kNpos) B.back().erase(p, q - p + 1);
                }
                std::wstring sum = L"Details";
                for (auto& ln : B) {
                    std::wstring lo = MdLower(ln);
                    size_t p = lo.find(L"<summary"), q = p == kNpos ? kNpos : lo.find(L'>', p);
                    size_t c = q == kNpos ? kNpos : lo.find(L"</summary>", q);
                    if (c != kNpos) {
                        sum = PvTrim(ln.substr(q + 1, c - q - 1));
                        ln.erase(p, c + 10 - p);
                        break;
                    }
                }
                const int idx = detailsN++;
                const bool open = attrOpen != (g_mdOpen && g_mdOpen->count(idx) > 0);
                o += pd() + bsl + "\\sa" + ns(open ? em / 4 : em * 8 / 10) + " {\\v\\u57347?}{\\f3" + fsz(125) + "\\cf3 " + (open ? "\\u9660?" : "\\u9654?") +
                     "\\u65038?} " + inl(sum) + "{\\v\\u57348?" + ns(idx) + "\\u57349?}\\par\n";
                if (open && mdDepth < kMdMaxDepth) {  // [keep] depth cap
                    mdDepth++;
                    run(B, BS);
                    mdDepth--;
                }
                n = e;
                continue;
            }
            if ((w < 4 || !stack.empty()) && t[0] == L'<') {
                int hk = MdHtmlKind(t, para.empty());
                if (hk) {
                    flush();
                    if (w == 0) stack.clear();
                    size_t e = n, lt = raw.find(L'<');
                    if (hk <= 5) {
                        while (e < L.size() && !MdHtmlEnds(hk, L[e], e == n ? lt + 2 : 0)) e++;
                        if (e >= L.size()) e = L.size() - 1;
                    } else {
                        while (e + 1 < L.size() && !PvTrim(L[e + 1]).empty()) e++;
                    }
                    if (hk == 1 && t.compare(0, 4, L"<pre") == 0) {
                        std::vector<std::wstring> cl;
                        for (size_t k = n; k <= e; k++) cl.push_back(MdStripTags(L[k], false));
                        codeBlock(cl, -1);
                    } else if (hk >= 6) {
                        std::vector<int> as;
                        for (size_t k = n; k <= e; k++) {
                            const std::wstring& ln = L[k];
                            int lineAl = as.empty() ? 0 : as.back(), hN = 0;
                            for (size_t i = 0; i < ln.size();) {
                                std::wstring nm;
                                bool cl = false;
                                size_t te = ln[i] == L'<' ? MdTagEnd(ln, i, nm, cl) : 0;
                                if (!te) {
                                    i++;
                                    continue;
                                }
                                static const std::wstring kCont =
                                    L" div p center section article header footer main nav aside blockquote h1 h2 h3 h4 h5 h6 ";
                                if (kCont.find(L" " + nm + L" ") != kNpos) {
                                    if (cl) {
                                        if (!as.empty()) as.pop_back();
                                    } else {
                                        std::wstring a = MdLower(MdAttr(ln.substr(i, te - i), L"align"));
                                        int v = nm == L"center" || a == L"center" ? 1 : a == L"right" ? 2 : a == L"left" ? 0 : (as.empty() ? 0 : as.back());
                                        as.push_back(v);
                                        lineAl = v;
                                        if (nm.size() == 2 && nm[0] == L'h' && hN == 0) hN = nm[1] - L'0';
                                    }
                                }
                                i = te;
                            }
                            if (PvTrim(MdStripTags(ln, true)).empty()) continue;
                            const std::string qa = lineAl == 1 ? "\\qc" : lineAl == 2 ? "\\qr" : "";
                            if (hN >= 1 && hN <= 6)
                                o += pd() + qa + "\\sb" + ns(em * 14 / 10) + "\\sa" + ns(em / 2) + "\\sl300\\slmult1\\b" + fsz(kHsz[hN - 1]) + " " +
                                     inl(MdLiteral(PvTrim(ln))) + "\\b0" + fsz(100) + "\\par\n";
                            else
                                o += pd() + qa + bsl + "\\sa" + ns(em / 2) + " " + inl(MdLiteral(PvTrim(ln))) + "\\par\n";
                        }
                    }
                    n = e;
                    continue;
                }
            }
            if (w < 4 && pk == 0 && !para.empty()) {
                if (int lv = MdSetext(t)) {
                    stack.clear();
                    heading((size_t)lv, PvTrim(para));
                    para.clear();
                    hb = 0;
                    continue;
                }
            }

            if (t[0] == L'#') {
                size_t k = 0;
                while (k < t.size() && t[k] == L'#') k++;
                if (k <= 6 && (k == t.size() || t[k] == L' ')) {
                    flush();
                    stack.clear();
                    std::wstring h = PvTrim(t.substr(k));
                    while (!h.empty() && h.back() == L'#') h.pop_back();
                    heading(k, PvTrim(h));
                    continue;
                }
            }
            if (MdIsHr(t)) {
                flush();
                stack.clear();
                sp(em * 4 / 10);
                rule();
                sp(em * 4 / 10);
                continue;
            }
            std::vector<char> al;
            if (t.find(L'|') != kNpos && n + 1 < L.size() && MdIsSep(L[n + 1]) && MdAligns(L[n + 1], al) && MdCells(raw).size() == al.size()) {
                flush();
                stack.clear();
                std::vector<std::vector<std::wstring>> rows{MdCells(raw)};
                n += 2;
                while (n < L.size() && !MdInterrupts(L[n])) rows.push_back(MdCells(L[n++]));
                n--;
                emitTable(rows, al, false);
                continue;
            }
            if (t[0] == L'>' && mdDepth < kMdMaxDepth) {  // [keep] depth cap: deeper quotes stay plain text
                flush();
                stack.clear();
                std::vector<std::wstring> ql;
                std::vector<char> qs;
                std::vector<int> qd;
                bool lastPara = false;
                int ld = 1;
                size_t k = n;
                for (; k < L.size(); k++) {
                    std::wstring cur = L[k];
                    int d = 0;
                    bool firstMark = true;
                    for (;;) {
                        size_t j = 0;
                        while (j < cur.size() && (firstMark ? (cur[j] == L' ' || cur[j] == L'\t') : (j < 3 && cur[j] == L' '))) j++;
                        if (j < cur.size() && cur[j] == L'>') {
                            j++;
                            if (j < cur.size() && cur[j] == L' ') j++;
                            cur = cur.substr(j);
                            d++;
                            firstMark = false;
                        } else {
                            break;
                        }
                    }
                    if (d > 0) {
                        ql.push_back(cur);
                        qs.push_back(skip[k]);
                        qd.push_back(std::min(d, 6));
                        ld = std::min(d, 6);
                        std::wstring c = PvTrim(cur);
                        lastPara = !c.empty() && c[0] != L'#' && c[0] != L'`' && c[0] != L'~' && !MdIsHr(c);
                    } else {
                        std::wstring tt = PvTrim(L[k]);
                        if (!tt.empty() && lastPara && !MdInterrupts(L[k])) {
                            ql.push_back(tt);
                            qs.push_back(skip[k]);
                            qd.push_back(ld);
                        } else {
                            break;
                        }
                    }
                }
                n = k - 1;
                quoteBlock(ql, qs, qd);
                continue;
            }
            bool ord = false;
            std::wstring num;
            if (size_t mk = MdListMarker(raw, ind, ord, num)) {
                flush();
                while (!stack.empty() && w < stack.back()) stack.pop_back();
                if (stack.empty() || w > stack.back()) stack.push_back(w);
                plvl = (int)stack.size() - 1;
                bullet = ord ? num : (plvl % 2 ? L"\u25E6" : L"\u2022");
                para = PvTrim(raw.substr(ind + mk));
                if (para.size() >= 4 && para[0] == L'[' && (para[1] == L' ' || para[1] == L'x' || para[1] == L'X') && para[2] == L']' &&
                    (para[3] == L' ' || para[3] == L'\t')) {
                    bullet = para[1] == L' ' ? L"\u2610" : L"\u2611";
                    para = PvTrim(para.substr(4));
                }
                pk = 1;
                hb = raw.size() >= 2 && raw.compare(raw.size() - 2, 2, L"  ") == 0;
                if (!hb && MdBs(raw)) hb = 2;
                continue;
            }
            if (para.empty() && stack.empty() && w >= 4) {
                icode = true;
                pend = 0;
                cb.clear();
                cb.push_back(strip4(raw));
                continue;
            }
            if (!para.empty()) {
                if (hb == 2 && para.back() == L'\\') para.pop_back();
                para += hb ? L"\n" : L" ";
                para += t;
            } else {
                if (w == 0) stack.clear();
                flush();
                para = t;
            }
            hb = raw.size() >= 2 && raw.compare(raw.size() - 2, 2, L"  ") == 0;
            if (!hb && MdBs(raw)) hb = 2;
        }
        if (fence || icode) codeBlock(cb, fence ? lang : -1);
        flush();
    };

    size_t n0 = 0;
    if (!Lines.empty() && PvTrim(Lines[0]) == L"---") {
        size_t e = 1;
        while (e < Lines.size() && e < 80 && PvTrim(Lines[e]) != L"---") e++;
        if (e < Lines.size() && e < 80) {
            std::vector<std::vector<std::wstring>> kv;
            bool ok = e > 1 && e - 1 <= 12;
            for (size_t k = 1; k < e && ok; k++) {
                const std::wstring& ln = Lines[k];
                if (PvTrim(ln).empty()) continue;
                size_t c = ln.find(L':');
                if (c == 0 || c == kNpos) {
                    ok = false;
                    break;
                }
                std::wstring key = ln.substr(0, c), val = PvTrim(ln.substr(c + 1));
                for (WCHAR ch : key)
                    if (!iswalnum(ch) && ch != L'_' && ch != L'-' && ch != L'.') ok = false;
                if (c + 1 < ln.size() && ln[c + 1] != L' ') ok = false;
                if (val == L"|" || val == L">" || val == L"|-" || val == L">-" || (!val.empty() && wcschr(L"&*!%@`", val[0]))) ok = false;
                if (val.size() >= 2 && (val[0] == L'"' || val[0] == L'\'') && val.back() == val[0]) val = val.substr(1, val.size() - 2);
                kv.push_back({key, val});
            }
            if (ok && !kv.empty()) {
                emitTable(kv, std::vector<char>(2, 0), true);
            } else {
                std::vector<std::wstring> cl(Lines.begin() + 1, Lines.begin() + e);
                codeBlock(cl, -1);
            }
            n0 = e + 1;
        }
    }
    {
        std::vector<std::wstring> rest(Lines.begin() + n0, Lines.end());
        std::vector<char> rs(Skip.begin() + n0, Skip.end());
        run(rest, rs);
    }
    if (!footOrder.empty()) {
        rule();
        sp(em * 3 / 10);
        for (size_t k = 0; k < footOrder.size() && k < 200; k++) {
            auto it = foots.find(footOrder[k]);
            if (it == foots.end()) continue;
            o += pd() + "\\li360\\fi-360" + lsl + "\\sa" + ns(em / 5) + fsz(90) + " {\\cf2 " + ns((int)k + 1) + ".}\\tab ";
            MdInline(o, it->second);
            o += "\\par" + fsz(100) + "\n";
        }
    }
    g_mdRefs = nullptr;
    g_mdFoot = nullptr;
    g_mdFootOrder = nullptr;
    o += "}";
    return o;
}

static WCHAR DetectDelim(const std::wstring& s) {
    size_t cm = 0, sc = 0, tb = 0;
    bool q = false;
    for (WCHAR ch : s) {
        if (ch == L'\r' || ch == L'\n') break;
        if (ch == L'"')
            q = !q;
        else if (!q) {
            if (ch == L',')
                cm++;
            else if (ch == L';')
                sc++;
            else if (ch == L'\t')
                tb++;
        }
    }
    return tb > cm && tb > sc ? L'\t' : (sc > cm ? L';' : L',');
}

// CSV/TSV Preview
static void ParseCsv(const std::wstring& s, WCHAR delim, std::vector<std::vector<std::wstring>>& rows) {
    std::vector<std::wstring> row;
    std::wstring f;
    bool q = false;
    auto endRow = [&] {
        row.push_back(f);
        f.clear();
        if (!(row.size() == 1 && row[0].empty())) rows.push_back(row);
        row.clear();
    };
    for (size_t i = 0; i < s.size(); i++) {
        WCHAR ch = s[i];
        if (q) {
            if (ch == L'"') {
                if (i + 1 < s.size() && s[i + 1] == L'"') {
                    f += L'"';
                    i++;
                } else {
                    q = false;
                }
            } else {
                f += (ch == L'\r' || ch == L'\n') ? L' ' : ch;
            }
        } else if (ch == L'"' && f.empty()) {
            q = true;
        } else if (ch == delim) {
            row.push_back(f);
            f.clear();
        } else if (ch == L'\r' || ch == L'\n') {
            if (ch == L'\n' && i > 0 && s[i - 1] == L'\r') continue;
            endRow();
        } else {
            f += ch;
        }
    }
    if (!f.empty() || !row.empty()) endRow();
}

struct JP {
    const std::wstring& s;
    std::vector<PvNode>& n;
    size_t i = 0;
    int depth = 0;
    bool err = false;
};

static void JWs(JP& p) {
    while (p.i < p.s.size() && (iswspace(p.s[p.i]) || p.s[p.i] == 0xFEFF)) p.i++;
}

static bool JString(JP& p, std::wstring& o) {
    p.i++;
    while (p.i < p.s.size()) {
        WCHAR ch = p.s[p.i++];
        if (ch == L'"') return true;
        if (ch == L'\\' && p.i < p.s.size()) {
            WCHAR e = p.s[p.i++];
            if (e == L'n' || e == L'r' || e == L't') {
                o += L' ';
            } else if (e == L'u') {
                if (p.i + 4 <= p.s.size()) {
                    o += (WCHAR)wcstoul(p.s.substr(p.i, 4).c_str(), nullptr, 16);
                    p.i += 4;
                }
            } else if (e != L'b' && e != L'f') {
                o += e;
            }
        } else {
            o += (ch == L'\r' || ch == L'\n') ? L' ' : ch;
        }
    }
    return false;
}

static int JValue(JP& p, const std::wstring& label) {
    JWs(p);
    if (p.i >= p.s.size() || p.depth > 100) {
        p.err = true;
        return -1;
    }
    int me = (int)p.n.size();
    p.n.emplace_back();
    std::wstring pre = label.empty() ? L"" : label + L": ";
    WCHAR ch = p.s[p.i];
    if (ch == L'{' || ch == L'[') {
        bool obj = ch == L'{';
        WCHAR close = obj ? L'}' : L']';
        p.i++;
        p.depth++;
        JWs(p);
        if (p.i < p.s.size() && p.s[p.i] == close) {
            p.i++;
        } else {
            for (;;) {
                JWs(p);
                std::wstring key;
                if (obj) {
                    if (p.i >= p.s.size() || p.s[p.i] != L'"' || !JString(p, key)) {
                        p.err = true;
                        return -1;
                    }
                    JWs(p);
                    if (p.i >= p.s.size() || p.s[p.i] != L':') {
                        p.err = true;
                        return -1;
                    }
                    p.i++;
                } else {
                    key = L"[" + std::to_wstring(p.n[(size_t)me].kids.size()) + L"]";
                }
                int k = JValue(p, key);
                if (k < 0) return -1;
                p.n[(size_t)me].kids.push_back(k);
                JWs(p);
                if (p.i < p.s.size() && p.s[p.i] == L',') {
                    p.i++;
                    continue;
                }
                if (p.i < p.s.size() && p.s[p.i] == close) {
                    p.i++;
                    break;
                }
                p.err = true;
                return -1;
            }
        }
        p.depth--;
        p.n[(size_t)me].text = label + (label.empty() ? L"" : L"  ") + (obj ? L"{" : L"[") +
                               std::to_wstring(p.n[(size_t)me].kids.size()) + (obj ? L"}" : L"]");
    } else if (ch == L'"') {
        std::wstring v;
        if (!JString(p, v)) {
            p.err = true;
            return -1;
        }
        if (v.size() > 400) v.resize(400), v += L"\u2026";
        p.n[(size_t)me].text = pre + L"\"" + v + L"\"";
    } else {
        size_t j = p.i;
        while (j < p.s.size() && !iswspace(p.s[j]) && p.s[j] != L',' && p.s[j] != L'}' && p.s[j] != L']') j++;
        std::wstring tok = p.s.substr(p.i, j - p.i);
        if (tok.empty() || !(tok == L"true" || tok == L"false" || tok == L"null" || tok[0] == L'-' || iswdigit(tok[0]))) {
            p.err = true;
            return -1;
        }
        p.i = j;
        p.n[(size_t)me].text = pre + tok;
    }
    return me;
}

// JSON Preview
static void ParseJson(const std::wstring& s, std::vector<PvNode>& n, std::vector<int>& roots) {
    JP p{s, n};
    int r = JValue(p, L"(root)");
    if (r >= 0) {
        JWs(p);
        if (p.i < s.size()) p.err = true;
    }
    if (p.err || r < 0) {
        bool blank = true;
        for (WCHAR ch : s)
            if (!iswspace(ch) && ch != 0xFEFF) blank = false;
        n.clear();
        if (blank) return;
        n.emplace_back();
        n[0].text = L"JSON error near line " + std::to_wstring(PvLine(s, p.i));
        roots.push_back(0);
        return;
    }
    roots.push_back(r);
}

static std::wstring XmlDecode(const std::wstring& s) {
    std::wstring o;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == L'&') {
            size_t e = s.find(L';', i);
            if (e != kNpos && e - i <= 10) {
                std::wstring en = s.substr(i + 1, e - i - 1);
                if (en == L"lt") {
                    o += L'<';
                } else if (en == L"gt") {
                    o += L'>';
                } else if (en == L"amp") {
                    o += L'&';
                } else if (en == L"quot") {
                    o += L'"';
                } else if (en == L"apos") {
                    o += L'\'';
                } else if (en.size() > 1 && en[0] == L'#') {
                    unsigned long v = en[1] == L'x' ? wcstoul(en.c_str() + 2, nullptr, 16)
                                                    : wcstoul(en.c_str() + 1, nullptr, 10);
                    if (v > 0 && v < 0x10000) {
                        o += (WCHAR)v;
                    } else if (v >= 0x10000 && v < 0x110000) {
                        v -= 0x10000;
                        o += (WCHAR)(0xD800 + (v >> 10));
                        o += (WCHAR)(0xDC00 + (v & 0x3FF));
                    }
                } else {
                    o += s.substr(i, e - i + 1);
                }
                i = e;
                continue;
            }
        }
        o += s[i];
    }
    return o;
}

static std::wstring XmlCollapse(const std::wstring& s) {
    std::wstring o;
    bool sp = false;
    for (WCHAR ch : s) {
        if (iswspace(ch)) {
            sp = !o.empty();
        } else {
            if (sp) o += L' ';
            sp = false;
            o += ch;
        }
    }
    if (o.size() > 400) o.resize(400), o += L"\u2026";
    return o;
}

static int XmlElement(const std::wstring& s, size_t& i, std::vector<PvNode>& n, int depth, bool& err) {
    if (depth > 200) {
        err = true;
        return -1;
    }
    size_t st = ++i;
    while (i < s.size() && !iswspace(s[i]) && s[i] != L'/' && s[i] != L'>') i++;
    std::wstring name = s.substr(st, i - st);
    std::wstring text = L"<" + name;
    bool self = false;
    for (;;) {
        while (i < s.size() && iswspace(s[i])) i++;
        if (i >= s.size()) {
            err = true;
            return -1;
        }
        if (s[i] == L'>') {
            i++;
            break;
        }
        if (s[i] == L'/') {
            if (i + 1 < s.size() && s[i + 1] == L'>') {
                i += 2;
                self = true;
                break;
            }
            err = true;
            return -1;
        }
        size_t a = i;
        while (i < s.size() && s[i] != L'=' && !iswspace(s[i]) && s[i] != L'>' && s[i] != L'/') i++;
        std::wstring an = s.substr(a, i - a), av;
        while (i < s.size() && iswspace(s[i])) i++;
        if (i < s.size() && s[i] == L'=') {
            i++;
            while (i < s.size() && iswspace(s[i])) i++;
            if (i >= s.size() || (s[i] != L'"' && s[i] != L'\'')) {
                err = true;
                return -1;
            }
            WCHAR q = s[i++];
            size_t e = s.find(q, i);
            if (e == kNpos) {
                err = true;
                return -1;
            }
            av = XmlDecode(s.substr(i, e - i));
            i = e + 1;
        }
        text += L" " + an + L"=\"" + av + L"\"";
    }
    text += self ? L" />" : L">";
    int me = (int)n.size();
    n.emplace_back();
    n[(size_t)me].text = text;
    if (self) return me;
    auto leaf = [&](const std::wstring& t) {
        n.emplace_back();
        n.back().text = t;
        n[(size_t)me].kids.push_back((int)n.size() - 1);
    };
    bool lastText = false;
    for (;;) {
        if (i >= s.size()) {
            err = true;
            return -1;
        }
        if (s[i] == L'<') {
            if (s.compare(i, 4, L"<!--") == 0) {
                size_t e = s.find(L"-->", i + 4);
                if (e == kNpos) {
                    err = true;
                    return -1;
                }
                leaf(L"<!-- " + XmlCollapse(s.substr(i + 4, e - i - 4)) + L" -->");
                i = e + 3;
                lastText = false;
            } else if (s.compare(i, 9, L"<![CDATA[") == 0) {
                size_t e = s.find(L"]]>", i + 9);
                if (e == kNpos) {
                    err = true;
                    return -1;
                }
                std::wstring tx = XmlCollapse(s.substr(i + 9, e - i - 9));
                if (!tx.empty()) {
                    leaf(tx);
                    lastText = true;
                }
                i = e + 3;
            } else if (s.compare(i, 2, L"<?") == 0) {
                size_t e = s.find(L"?>", i);
                if (e == kNpos) {
                    err = true;
                    return -1;
                }
                i = e + 2;
            } else if (s.compare(i, 2, L"</") == 0) {
                size_t e = s.find(L'>', i);
                if (e == kNpos || PvTrim(s.substr(i + 2, e - i - 2)) != name) {
                    err = true;
                    return -1;
                }
                i = e + 1;
                break;
            } else {
                int k = XmlElement(s, i, n, depth + 1, err);
                if (k < 0) return -1;
                n[(size_t)me].kids.push_back(k);
                lastText = false;
            }
            continue;
        }
        size_t e = s.find(L'<', i);
        if (e == kNpos) {
            err = true;
            return -1;
        }
        std::wstring tx = XmlCollapse(XmlDecode(s.substr(i, e - i)));
        i = e;
        if (!tx.empty()) {
            leaf(tx);
            lastText = true;
        }
    }
    if (n[(size_t)me].kids.size() == 1 && lastText) {
        n[(size_t)me].text += L"  " + n.back().text;
        n[(size_t)me].kids.clear();
        n.pop_back();
    }
    return me;
}

// XML Preview
static void ParseXml(const std::wstring& s, std::vector<PvNode>& n, std::vector<int>& roots) {
    size_t i = 0;
    bool err = false;
    while (!err) {
        while (i < s.size() && (iswspace(s[i]) || s[i] == 0xFEFF)) i++;
        if (i >= s.size()) break;
        if (s[i] != L'<') {
            err = true;
        } else if (s.compare(i, 4, L"<!--") == 0 || s.compare(i, 2, L"<?") == 0) {
            size_t e = s.find(s[i + 1] == L'!' ? L"-->" : L"?>", i);
            if (e == kNpos)
                err = true;
            else
                i = e + (s[i + 1] == L'!' ? 3 : 2);
        } else if (s.compare(i, 2, L"<!") == 0) {
            int dpt = 0;
            size_t j = i;
            for (; j < s.size(); j++) {
                if (s[j] == L'[')
                    dpt++;
                else if (s[j] == L']')
                    dpt--;
                else if (s[j] == L'>' && dpt <= 0)
                    break;
            }
            if (j >= s.size())
                err = true;
            else
                i = j + 1;
        } else {
            int k = XmlElement(s, i, n, 0, err);
            if (k >= 0) roots.push_back(k);
        }
    }
    if (err) {
        n.clear();
        roots.clear();
        n.emplace_back();
        n[0].text = L"XML error near line " + std::to_wstring(PvLine(s, i));
        roots.push_back(0);
    }
}

// INI Preview
static void ParseIni(const std::wstring& s, std::vector<PvNode>& n, std::vector<int>& roots) {
    int cur = -1;
    auto node = [&](const std::wstring& t) {
        n.emplace_back();
        n.back().text = t;
        return (int)n.size() - 1;
    };
    for (size_t i = 0; i <= s.size();) {
        size_t e = i;
        while (e < s.size() && s[e] != L'\r' && s[e] != L'\n') e++;
        std::wstring ln = PvTrim(s.substr(i, e - i));
        i = e + 1;
        if (ln.empty() || ln[0] == L';' || ln[0] == L'#') continue;
        if (ln[0] == L'[') {
            size_t r = ln.find(L']');
            cur = node(r == kNpos ? ln : ln.substr(0, r + 1));
            roots.push_back(cur);
            continue;
        }
        if (cur < 0) {
            cur = node(L"(no section)");
            roots.push_back(cur);
        }
        size_t eq = ln.find(L'=');
        if (eq == kNpos) eq = ln.find(L':');
        int k = node(eq == kNpos ? ln : PvTrim(ln.substr(0, eq)) + L" = " + PvTrim(ln.substr(eq + 1)));
        n[(size_t)cur].kids.push_back(k);
    }
}

static bool ExtIn(const std::wstring& e, const WCHAR* list) {
    const WCHAR* q = list;
    while (*q) {
        while (*q == L' ') q++;
        const WCHAR* x = q;
        while (*x && *x != L' ') x++;
        if ((size_t)(x - q) == e.size() && wcsncmp(q, e.c_str(), e.size()) == 0) return true;
        q = x;
    }
    return false;
}

static int PreviewKind(const std::wstring& nm) {
    size_t dot = nm.rfind(L'.');
    if (dot == kNpos || dot + 1 >= nm.size() || nm.size() - dot > 12) return pvNone;
    std::wstring e = nm.substr(dot + 1);
    for (auto& ch : e) ch = (WCHAR)towlower(ch);
    static const struct {
        const WCHAR* exts;
        int kind;
    } kinds[] = {{L"md markdown mdown mkd", pvMarkdown},
                 {L"rtf", pvRtf},
                 {L"csv", pvCsv},
                 {L"tsv tab", pvTsv},
                 {L"json geojson webmanifest", pvJson},
                 {L"xml xsd xsl xslt csproj vcxproj props targets config plist", pvXml},
                 {L"ini cfg inf desktop", pvIni},
                 {L"html htm xhtml", pvHtml}};
    for (const auto& k : kinds)
        if (ExtIn(e, k.exts)) return k.kind;
    return pvNone;
}

static bool IsPreviewHost(HWND w) {
    WCHAR cls[40];
    return GetClassNameW(w, cls, 40) && wcscmp(cls, kPreviewClass) == 0;
}

struct PvStream {
    const char* p;
    size_t n;
};

static DWORD CALLBACK PvStreamCb(DWORD_PTR ck, LPBYTE buf, LONG cb, LONG* pcb) {
    auto* st = (PvStream*)ck;
    size_t k = std::min<size_t>((size_t)cb, st->n);
    memcpy(buf, st->p, k);
    st->p += k;
    st->n -= k;
    *pcb = (LONG)k;
    return 0;
}

static void PvSetTheme(HWND h, bool dark) {
    SetWindowTheme(h, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);  // [keep] direct import
}

static void PvOpen(const std::wstring& url) {
    if (url.compare(0, 7, L"http://") && url.compare(0, 8, L"https://") && url.compare(0, 7, L"mailto:")) return;
    ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);  // [keep] direct import
}

static bool PvRichProbe(HWND h) {
    static const char kProbe[] = "{\\rtf1\\ansi{\\b x}}";
    PvStream st{kProbe, sizeof(kProbe) - 1};
    EDITSTREAM es{};
    es.dwCookie = (DWORD_PTR)&st;
    es.pfnCallback = PvStreamCb;
    SendMessageW(h, EM_STREAMIN, SF_RTF, (LPARAM)&es);
    CHARRANGE cr = {0, 1};
    SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&cr);
    CHARFORMAT2W cf{};
    cf.cbSize = sizeof(cf);
    SendMessageW(h, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
    bool ok = (cf.dwMask & CFM_BOLD) && (cf.dwEffects & CFE_BOLD);
    SendMessageW(h, WM_SETTEXT, 0, (LPARAM)L"");
    return ok;
}

// [keep] >0 while the preview's rich edit handles a message, so indent guides skip its EndDraw
static thread_local int tl_inPreviewRich = 0;

static LRESULT CALLBACK PvRichSubclassProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR) {
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(h, PvRichSubclassProc, id);
        return DefSubclassProc(h, msg, wParam, lParam);
    }
    tl_inPreviewRich++;
    LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
    tl_inPreviewRich--;
    return r;
}

static void PvCreateChildren(EditorCtx* c) {
    PvData& d = c->pv;
    if (d.rich || !c->preview) return;
    LoadLibraryExW(L"Msftedit.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    d.rich = CreateWindowExW(0, L"RichEditD2DPT", L"",
                             WS_CHILD | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | ES_NOHIDESEL,
                             0, 0, 0, 0, c->preview, nullptr, g_hInst, nullptr);
    if (d.rich) {
        SendMessageW(d.rich, EM_SETTEXTMODE, TM_RICHTEXT, 0);
        if (!PvRichProbe(d.rich)) {
            DestroyWindow(d.rich);
            d.rich = nullptr;
        }
    }
    if (!d.rich) d.rich = CreateWindowExW(0, L"RICHEDIT50W", L"",
                             WS_CHILD | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | ES_NOHIDESEL,
                             0, 0, 0, 0, c->preview, nullptr, g_hInst, nullptr);
    if (d.rich) SetWindowSubclass(d.rich, PvRichSubclassProc, kPvRichSubclassId, 0);  // [keep] guides skip the preview
    d.list = CreateWindowExW(0, L"SysListView32", L"", WS_CHILD | LVS_REPORT | LVS_OWNERDATA | LVS_SHOWSELALWAYS,
                             0, 0, 0, 0, c->preview, nullptr, g_hInst, nullptr);
    d.tree = CreateWindowExW(0, L"SysTreeView32", L"",
                             WS_CHILD | TVS_HASBUTTONS | TVS_HASLINES | TVS_LINESATROOT | TVS_SHOWSELALWAYS,
                             0, 0, 0, 0, c->preview, nullptr, g_hInst, nullptr);
    if (g_diffClassOk.load())
        d.df.view = CreateWindowExW(0, kDiffClass, L"", WS_CHILD | WS_VSCROLL | WS_HSCROLL | WS_CLIPSIBLINGS,
                                    0, 0, 0, 0, c->preview, nullptr, g_hInst, c);
    if (d.rich) {
        SendMessageW(d.rich, EM_SETEVENTMASK, 0, ENM_LINK | ENM_MOUSEEVENTS);
        SendMessageW(d.rich, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(14, 14));
    }
    if (d.list)
        ListView_SetExtendedListViewStyle(d.list, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    RECT rc;
    GetClientRect(c->preview, &rc);
    SendMessageW(c->preview, WM_SIZE, SIZE_RESTORED, MAKELPARAM(rc.right, rc.bottom));
}

static void PvTheme(EditorCtx* c) {
    PvData& d = c->pv;
    const PvPal& p = c->pvDark ? kPvDark : kPvLight;
    if (d.list) {
        ListView_SetBkColor(d.list, p.bg);
        ListView_SetTextBkColor(d.list, p.bg);
        ListView_SetTextColor(d.list, p.text);
        PvSetTheme(d.list, c->pvDark);
    }
    if (d.tree) {
        TreeView_SetBkColor(d.tree, p.bg);
        TreeView_SetTextColor(d.tree, p.text);
        TreeView_SetLineColor(d.tree, p.muted);
        PvSetTheme(d.tree, c->pvDark);
    }
    if (d.rich) PvSetTheme(d.rich, c->pvDark);
    if (d.df.view) PvSetTheme(d.df.view, c->pvDark);
}

static void PvShow(PvData& d, HWND which) {
    for (HWND h : {d.rich, d.list, d.tree, d.df.view})
        if (h) ShowWindow(h, h == which ? SW_SHOWNA : SW_HIDE);
}

static bool PvFontSync(EditorCtx* c) {
    CHARFORMAT2W cf{};
    cf.cbSize = sizeof(cf);
    SendMessageW(c->edit, EM_GETCHARFORMAT, SCF_DEFAULT, (LPARAM)&cf);
    UINT num = 0, den = 0;
    SendMessageW(c->edit, EM_GETZOOM, (WPARAM)&num, (LPARAM)&den);
    if (!num || !den) num = den = 1;
    int dpi = (int)GetDpiForWindow(c->edit);
    if (dpi <= 0) dpi = 96;
    int px = std::max(6, (int)((double)(cf.yHeight > 0 ? cf.yHeight : 220) * dpi * num / (1440.0 * den) + 0.5));
    const WCHAR* face = cf.szFaceName[0] ? cf.szFaceName : L"Consolas";
    if (c->pvFont && px == c->pvFontPx && wcscmp(face, c->pvFace) == 0) return false;
    HFONT f = CreateFontW(-px, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                          CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, face);
    for (HWND h : {c->pv.tree, c->pv.list})
        if (h) SendMessageW(h, WM_SETFONT, (WPARAM)f, TRUE);
    if (c->pv.tree) TreeView_SetItemHeight(c->pv.tree, (SHORT)-1);
    if (c->pvFont) DeleteObject(c->pvFont);
    c->pvFont = f;
    c->pvFontPx = px;
    wcsncpy(c->pvFace, face, LF_FACESIZE - 1);
    return true;
}

static void PvLinksByText(PvData& d) {
    d.links.clear();
    GETTEXTLENGTHEX gl = {GTL_NUMCHARS, 1200};
    LONG len = (LONG)SendMessageW(d.rich, EM_GETTEXTLENGTHEX, (WPARAM)&gl, 0);
    if (len <= 0) return;
    std::wstring t((size_t)len + 1, L'\0');
    GETTEXTEX gt{};
    gt.cb = (DWORD)((len + 1) * sizeof(WCHAR));
    gt.flags = GT_DEFAULT;
    gt.codepage = 1200;
    LRESULT got = SendMessageW(d.rich, EM_GETTEXTEX, (WPARAM)&gt, (LPARAM)&t[0]);
    t.resize((size_t)std::max<LRESULT>(0, got));
    CHARFORMAT2W cf{};
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_LINK;
    cf.dwEffects = CFE_LINK;
    for (size_t i = 0; i < t.size();) {
        size_t a = t.find((WCHAR)0xE000, i);
        if (a == kNpos) break;
        size_t b = t.find((WCHAR)0xE001, a + 1);
        size_t e = b == kNpos ? kNpos : t.find((WCHAR)0xE002, b + 1);
        if (e == kNpos) break;
        LONG s = (LONG)a + 1, f = (LONG)b;
        d.links.push_back({s, f, t.substr(b + 1, e - b - 1)});
        CHARRANGE cr = {s, f};
        SendMessageW(d.rich, EM_EXSETSEL, 0, (LPARAM)&cr);
        SendMessageW(d.rich, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
        i = e + 1;
    }
}

static LONG PvFindCh(HWND h, WCHAR ch, LONG from) {
    WCHAR pat[2] = {ch, 0};
    FINDTEXTEXW ft{};
    ft.chrg.cpMin = from;
    ft.chrg.cpMax = -1;
    ft.lpstrText = pat;
    return (LONG)SendMessageW(h, EM_FINDTEXTEXW, 1, (LPARAM)&ft);
}

static void PvLinks(PvData& d) {
    d.links.clear();
    CHARFORMAT2W cf{};
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_LINK;
    cf.dwEffects = CFE_LINK;
    LONG from = 0;
    for (;;) {
        LONG a = PvFindCh(d.rich, (WCHAR)0xE000, from);
        if (a < 0) break;
        LONG b = PvFindCh(d.rich, (WCHAR)0xE001, a + 1);
        if (b < 0) break;
        LONG e = PvFindCh(d.rich, (WCHAR)0xE002, b + 1);
        if (e < 0) break;
        std::wstring url((size_t)(e - b), L'\0');
        TEXTRANGEW tr{{b + 1, e}, &url[0]};
        LONG got = (LONG)SendMessageW(d.rich, EM_GETTEXTRANGE, 0, (LPARAM)&tr);
        url.resize((size_t)std::max<LONG>(0, got));
        d.links.push_back({a + 1, b, url});
        CHARRANGE cr = {a + 1, b};
        SendMessageW(d.rich, EM_EXSETSEL, 0, (LPARAM)&cr);
        SendMessageW(d.rich, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
        from = e + 1;
    }
    d.toggles.clear();
    for (LONG from2 = 0;;) {
        LONG a = PvFindCh(d.rich, (WCHAR)0xE003, from2);
        if (a < 0) break;
        LONG b = PvFindCh(d.rich, (WCHAR)0xE004, a + 1);
        if (b < 0) break;
        LONG e = PvFindCh(d.rich, (WCHAR)0xE005, b + 1);
        if (e < 0) break;
        std::wstring num((size_t)(e - b), L'\0');
        TEXTRANGEW tr{{b + 1, e}, &num[0]};
        SendMessageW(d.rich, EM_GETTEXTRANGE, 0, (LPARAM)&tr);
        d.toggles.push_back({a + 1, b, _wtoi(num.c_str())});
        from2 = e + 1;
    }
    if (d.links.empty()) PvLinksByText(d);
}

static void PvLoadRtf(PvData& d, const std::string& rtf, COLORREF bg, bool keep) {
    POINT sp{};
    if (keep) SendMessageW(d.rich, EM_GETSCROLLPOS, 0, (LPARAM)&sp);
    SendMessageW(d.rich, WM_SETREDRAW, FALSE, 0);
    SendMessageW(d.rich, EM_SETBKGNDCOLOR, 0, (LPARAM)bg);
    PvStream st{rtf.data(), rtf.size()};
    EDITSTREAM es{};
    es.dwCookie = (DWORD_PTR)&st;
    es.pfnCallback = PvStreamCb;
    SendMessageW(d.rich, EM_STREAMIN, SF_RTF, (LPARAM)&es);
    PvLinks(d);
    SendMessageW(d.rich, EM_SETSEL, 0, 0);
    SendMessageW(d.rich, EM_SETSCROLLPOS, 0, (LPARAM)&sp);
    SendMessageW(d.rich, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(d.rich, nullptr, TRUE);
}

static void PvLoadList(PvData& d) {
    ListView_SetItemCount(d.list, 0);
    while (ListView_DeleteColumn(d.list, 0)) {
    }
    size_t cols = 0;
    for (size_t r = 0; r < d.rows.size() && r < 200; r++) cols = std::max(cols, d.rows[r].size());
    cols = std::min<size_t>(cols, 64);
    int maxW = MulDiv(360, std::max(96, (int)GetDpiForWindow(d.list)), 96);
    for (size_t k = 0; k < cols; k++) {
        std::wstring name = d.rows.empty() || k >= d.rows[0].size() ? L"" : d.rows[0][k];
        LVCOLUMNW col{};
        col.mask = LVCF_TEXT | LVCF_WIDTH;
        col.cx = 100;
        col.pszText = (LPWSTR)name.c_str();
        ListView_InsertColumn(d.list, (int)k, &col);
    }
    ListView_SetItemCount(d.list, d.rows.empty() ? 0 : (int)d.rows.size() - 1);
    for (size_t k = 0; k < cols; k++) {
        ListView_SetColumnWidth(d.list, (int)k, LVSCW_AUTOSIZE_USEHEADER);
        if (ListView_GetColumnWidth(d.list, (int)k) > maxW) ListView_SetColumnWidth(d.list, (int)k, maxW);
    }
    InvalidateRect(d.list, nullptr, TRUE);
}

static void PvAddKids(PvData& d, HTREEITEM parent, const std::vector<int>& ids) {
    for (int id : ids) {
        TVINSERTSTRUCTW is{};
        is.hParent = parent;
        is.hInsertAfter = TVI_LAST;
        is.item.mask = TVIF_TEXT | TVIF_CHILDREN | TVIF_PARAM;
        is.item.pszText = (LPWSTR)d.nodes[(size_t)id].text.c_str();
        is.item.cChildren = d.nodes[(size_t)id].kids.empty() ? 0 : 1;
        is.item.lParam = id;
        TreeView_InsertItem(d.tree, &is);
    }
}

static void PvLoadTree(PvData& d) {
    SendMessageW(d.tree, WM_SETREDRAW, FALSE, 0);
    PvAddKids(d, TVI_ROOT, d.roots);
    int n = 0;
    for (HTREEITEM h = TreeView_GetRoot(d.tree); h && n < 30; h = TreeView_GetNextSibling(d.tree, h), n++)
        TreeView_Expand(d.tree, h, TVE_EXPAND);
    SendMessageW(d.tree, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(d.tree, nullptr, TRUE);
}

// HTML Preview

static void Wv2Build(EditorCtx* c);

static std::wstring PvHtmlSource(EditorCtx* c) {
    LONG len = TextLenFast(c->edit);
    if (len <= 0 || (size_t)len > kWv2MaxChars) return std::wstring();
    std::wstring t((size_t)len + 1, L'\0');
    GETTEXTEX gt{};
    gt.cb = (DWORD)((len + 1) * sizeof(WCHAR));
    gt.flags = GT_DEFAULT;
    gt.codepage = 1200;
    SendMessageW(c->edit, EM_GETTEXTEX, (WPARAM)&gt, (LPARAM)&t[0]);
    t.resize(wcsnlen(t.c_str(), (size_t)len + 1));
    return t;
}

static bool Wv2UriAllowed(const std::wstring& uri) {
    if (uri.empty()) return true;
    if (uri.size() == wcslen(kWv2VirtualUrl) && _wcsicmp(uri.c_str(), kWv2VirtualUrl) == 0) return true;
    size_t colon = uri.find(L':');
    if (colon == std::wstring::npos) return false;
    std::wstring scheme = uri.substr(0, colon);
    for (auto& ch : scheme) ch = (WCHAR)towlower(ch);
    return scheme == L"about" || scheme == L"data" || scheme == L"blob";
}

static bool Wv2NetAllowed(const std::wstring& uri) {
    size_t colon = uri.find(L':');
    if (colon == std::wstring::npos || colon < 2) return false;
    std::wstring scheme = uri.substr(0, colon);
    for (auto& ch : scheme) ch = (WCHAR)towlower(ch);
    return g_wv2Remote.load() && (scheme == L"http" || scheme == L"https");  // [keep] blocked unless opted in
}

static std::wstring Wv2UserDataFolder() {
    // [keep] mod storage is shared by all users, so keep one profile per user SID
    WCHAR path[MAX_PATH]{};
    if (!Wh_GetModStoragePath(path, ARRAYSIZE(path))) return std::wstring();
    std::wstring dir = std::wstring(path) + L"\\WebView2";
    CreateDirectoryW(dir.c_str(), nullptr);
    std::wstring sidDir;
    HANDLE token = nullptr;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        DWORD size = 0;
        GetTokenInformation(token, TokenUser, nullptr, 0, &size);
        std::vector<BYTE> buf(size);
        PWSTR sid = nullptr;
        if (size && GetTokenInformation(token, TokenUser, buf.data(), size, &size) &&
            ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buf.data())->User.Sid, &sid)) {
            sidDir = dir + L"\\" + sid;
            LocalFree(sid);
        }
        CloseHandle(token);
    }
    if (!sidDir.empty()) CreateDirectoryW(sidDir.c_str(), nullptr);
    return sidDir;
}


static const GUID kWv2IidUnknown = {0x00000000, 0x0000, 0x0000,
                                    {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kWv2IidStream = {0x0000000c, 0x0000, 0x0000,
                                   {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kWv2IidEnv = {0x4e8a3389, 0xc9d8, 0x4bd2,
                                {0xb6, 0xb5, 0x12, 0x4f, 0xee, 0x6c, 0xc1, 0x4d}};
static const GUID kWv2IidCtrl = {0x6c4819f3, 0xc9b7, 0x4260,
                                 {0x81, 0x27, 0xc9, 0xf5, 0xbd, 0xe7, 0xf6, 0x8c}};
static const GUID kWv2IidCtrl2 = {0xc979903e, 0xd4ca, 0x4228,
                                  {0x92, 0xeb, 0x47, 0xee, 0x3f, 0xa9, 0x6e, 0xab}};
static const GUID kWv2IidSettings3 = {0xfdb5ab74, 0xaf33, 0x4854,
                                       {0x84, 0xf0, 0x0a, 0x63, 0x1d, 0xeb, 0x5e, 0xba}};
static const GUID kWv2IidNav = {0x9adbe429, 0xf36d, 0x432b,
                                {0x9d, 0xdc, 0xf8, 0x88, 0x1f, 0xbd, 0x76, 0xe3}};
static const GUID kWv2IidNewWin = {0xd4c185fe, 0xc81c, 0x4989,
                                   {0x97, 0xaf, 0x2d, 0x3f, 0xa7, 0xab, 0x56, 0x51}};
static const GUID kWv2IidPerm = {0x15e1c6a3, 0xc72a, 0x4df3,
                                 {0x91, 0xd7, 0xd0, 0x97, 0xfb, 0xec, 0x6b, 0xfd}};
static const GUID kWv2IidRes = {0xab00b74c, 0x15f1, 0x4646,
                                {0x80, 0xe8, 0xe7, 0x63, 0x41, 0xd2, 0x5d, 0x71}};

static COREWEBVIEW2_COLOR Wv2Color(bool dark) {
    COLORREF bg = (dark ? kPvDark : kPvLight).bg;
    COREWEBVIEW2_COLOR col{};
    col.A = 255;
    col.R = GetRValue(bg);
    col.G = GetGValue(bg);
    col.B = GetBValue(bg);
    return col;
}

static std::wstring Wv2ThemeCss(bool dark) {
    COLORREF bg = (dark ? kPvDark : kPvLight).bg;
    COLORREF fg = (dark ? kPvDark : kPvLight).text;
    WCHAR bgHex[16]{}, fgHex[16]{};
    swprintf(bgHex, 16, L"#%02X%02X%02X", GetRValue(bg), GetGValue(bg), GetBValue(bg));
    swprintf(fgHex, 16, L"#%02X%02X%02X", GetRValue(fg), GetGValue(fg), GetBValue(fg));
    std::wstring css = L"<style>:root{color-scheme:";
    css += dark ? L"dark" : L"light";
    css += L"}body{background:";
    css += bgHex;
    css += L";color:";
    css += fgHex;
    css += L"}</style>";
    return css;
}

static bool Wv2PageStylesColors(const std::wstring& html) {
    for (size_t i = 0; i < html.size(); i++) {
        const WCHAR ch = html[i] | 0x20;
        if (ch == L'c' && _wcsnicmp(html.c_str() + i, L"color", 5) == 0) return true;
        if (ch == L'b' && _wcsnicmp(html.c_str() + i, L"background", 10) == 0) return true;
    }
    return false;
}

static std::wstring Wv2ThemeDoc(const std::wstring& html, bool dark) {
    std::wstring css = Wv2ThemeCss(dark);
    size_t pos = 0;
    if (!html.empty() && (WCHAR)html[0] == 0xFEFF) pos = 1;
    for (size_t i = pos; i + 9 <= html.size(); i++) {
        if (html[i] != L'<') continue;
        if (_wcsnicmp(html.c_str() + i, L"<!doctype", 9) != 0) continue;
        size_t gt = html.find(L'>', i);
        if (gt == std::wstring::npos) break;
        return html.substr(0, gt + 1) + css + html.substr(gt + 1);
    }
    return html.substr(0, pos) + css + html.substr(pos);
}


static void Wv2Fail(const std::shared_ptr<Wv2State>& st, const WCHAR* msg) {
    if (!st || st->dead.load()) return;
    st->error = msg ? msg : L"WebView2 is unavailable.";
    st->failed = true;
    if (st->host && IsWindow(st->host)) PostMessageW(st->host, kMsgWv2Ready, 0, 0);
}

static void Wv2Message(EditorCtx* c, const std::wstring& text) {
    PvData& d = c->pv;
    if (!d.rich) return;
    SetWindowTextW(d.rich, text.c_str());
    CHARFORMAT2W cf{};
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_COLOR;
    cf.crTextColor = (c->pvDark ? kPvDark : kPvLight).text;
    SendMessageW(d.rich, EM_SETCHARFORMAT, SCF_ALL, (LPARAM)&cf);
    PvShow(d, d.rich);
}

static void Wv2Layout(EditorCtx* c) {
    auto st = c->wv2;
    if (!st || !st->ctrl || st->dead.load()) return;
    if (!c->preview || !IsWindow(c->preview)) return;
    RECT rc;
    GetClientRect(c->preview, &rc);
    int w = (int)rc.right, ht = (int)rc.bottom;
    int gap = std::min(c->pvGap, std::max(0, ht));
    RECT b{1, gap, std::max(1, w - 1), std::max(gap, ht)};
    st->ctrl->put_Bounds(b);
}

static void Wv2Show(EditorCtx* c, bool show) {
    auto st = c->wv2;
    if (!st || !st->ctrl || st->dead.load()) return;
    st->ctrl->put_IsVisible(show ? TRUE : FALSE);
}

static void Wv2ApplyTheme(EditorCtx* c) {
    auto st = c->wv2;
    if (!st || !st->ctrl || st->dead.load()) return;
    st->dark = c->pvDark;
    ICoreWebView2Controller2* c2 = nullptr;
    if (SUCCEEDED(st->ctrl->QueryInterface(kWv2IidCtrl2, (void**)&c2)) && c2) {
        c2->put_DefaultBackgroundColor(Wv2Color(c->pvDark && !st->authored));
        c2->Release();
    }
}

static void Wv2ShowError(EditorCtx* c) {
    Wv2Show(c, false);
    auto st = c->wv2;
    std::wstring msg = st && !st->error.empty() ? st->error
                                                : std::wstring(L"The HTML preview could not be initialized.");
    msg += L"\r\n\r\nHTML previews need the Microsoft Edge WebView2 runtime and WebView2Loader.dll. Install or repair them, then reopen the preview.";
    Wv2Message(c, msg);
}

class Wv2MemStream : public IStream {
    LONG ref = 1;
    std::vector<uint8_t> data;
    ULONGLONG pos = 0;

public:
    explicit Wv2MemStream(const std::vector<uint8_t>& d) : data(d) { g_wv2Live++; }  // [keep] live object count
    virtual ~Wv2MemStream() { g_wv2Live--; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID r, void** p) override {
        if (!p) return E_POINTER;
        if (IsEqualIID(r, kWv2IidUnknown) || IsEqualIID(r, kWv2IidStream)) {
            *p = static_cast<IStream*>(this);
            AddRef();
            return S_OK;
        }
        *p = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return (ULONG)InterlockedIncrement(&ref); }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG n = InterlockedDecrement(&ref);
        if (n == 0) delete this;
        return (ULONG)n;
    }
    HRESULT STDMETHODCALLTYPE Read(void* pv, ULONG cb, ULONG* read) override {
        ULONGLONG avail = pos < data.size() ? (ULONGLONG)data.size() - pos : 0;
        ULONG n = (ULONG)std::min<ULONGLONG>(cb, avail);
        if (n && pv) memcpy(pv, data.data() + (size_t)pos, n);
        pos += n;
        if (read) *read = n;
        return n == cb ? S_OK : S_FALSE;
    }
    HRESULT STDMETHODCALLTYPE Write(const void*, ULONG, ULONG*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Seek(LARGE_INTEGER move, DWORD origin, ULARGE_INTEGER* newPos) override {
        LONGLONG base = origin == STREAM_SEEK_SET ? 0
                        : origin == STREAM_SEEK_CUR ? (LONGLONG)pos
                                                   : (LONGLONG)data.size();
        LONGLONG np = base + move.QuadPart;
        if (np < 0) return STG_E_INVALIDFUNCTION;
        pos = (ULONGLONG)np;
        if (newPos) newPos->QuadPart = pos;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetSize(ULARGE_INTEGER) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CopyTo(IStream*, ULARGE_INTEGER, ULARGE_INTEGER*, ULARGE_INTEGER*) override {
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE Commit(DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE Revert() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE LockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE UnlockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Stat(STATSTG* st, DWORD) override {
        if (!st) return E_POINTER;
        memset(st, 0, sizeof(*st));
        st->type = STGTY_STREAM;
        st->cbSize.QuadPart = data.size();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Clone(IStream** out) override {
        if (!out) return E_POINTER;
        auto* s = new Wv2MemStream(data);
        s->pos = pos;
        *out = s;
        return S_OK;
    }
};

static IStream* Wv2MakeStream(const std::vector<uint8_t>& bytes) {
    return new Wv2MemStream(bytes);
}

template <class I>
struct Wv2Handler : I {
    virtual ~Wv2Handler() { g_wv2Live--; }  // [keep] live object count
    LONG ref = 1;
    GUID iid{};
    explicit Wv2Handler(const GUID& id) : iid(id) { g_wv2Live++; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID r, void** p) override {
        if (!p) return E_POINTER;
        if (IsEqualIID(r, iid) || IsEqualIID(r, kWv2IidUnknown)) {
            *p = static_cast<I*>(this);
            AddRef();
            return S_OK;
        }
        *p = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return (ULONG)InterlockedIncrement(&ref); }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG n = InterlockedDecrement(&ref);
        if (n == 0) delete this;
        return (ULONG)n;
    }
};

struct Wv2EnvHandler : Wv2Handler<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler> {
    using Base = Wv2Handler<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>;
    std::shared_ptr<Wv2State> st;
    explicit Wv2EnvHandler(std::shared_ptr<Wv2State> s) : Base(kWv2IidEnv), st(std::move(s)) {}
    HRESULT STDMETHODCALLTYPE Invoke(HRESULT hr, ICoreWebView2Environment* env) override {
        if (!st || st->dead.load()) return S_OK;
        if (FAILED(hr) || !env) {
            Wv2Fail(st, L"The Microsoft Edge WebView2 runtime could not be started.");
            return S_OK;
        }
        st->env = env;
        st->env->AddRef();
        if (st->host && IsWindow(st->host)) PostMessageW(st->host, kMsgWv2Env, 0, 0);
        return S_OK;
    }
};

struct Wv2CtrlHandler : Wv2Handler<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler> {
    using Base = Wv2Handler<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>;
    std::shared_ptr<Wv2State> st;
    explicit Wv2CtrlHandler(std::shared_ptr<Wv2State> s) : Base(kWv2IidCtrl), st(std::move(s)) {}
    HRESULT STDMETHODCALLTYPE Invoke(HRESULT hr, ICoreWebView2Controller* ctrl) override {
        if (!st || st->dead.load()) return S_OK;
        if (FAILED(hr) || !ctrl) {
            Wv2Fail(st, L"The HTML preview browser could not be created.");
            return S_OK;
        }
        st->ctrl = ctrl;
        st->ctrl->AddRef();
        if (st->host && IsWindow(st->host)) PostMessageW(st->host, kMsgWv2Ready, 0, 0);
        return S_OK;
    }
};

struct Wv2NavHandler : Wv2Handler<ICoreWebView2NavigationStartingEventHandler> {
    using Base = Wv2Handler<ICoreWebView2NavigationStartingEventHandler>;
    bool frames;
    explicit Wv2NavHandler(bool f = false) : Base(kWv2IidNav), frames(f) {}
    HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2*, ICoreWebView2NavigationStartingEventArgs* args) override {
        if (!args) return S_OK;
        LPWSTR uri = nullptr;
        args->get_Uri(&uri);
        if (uri) {
            std::wstring u(uri);
            bool ok = Wv2UriAllowed(u) || (frames && Wv2NetAllowed(u));
            if (!ok) args->put_Cancel(TRUE);
            CoTaskMemFree(uri);
        }
        return S_OK;
    }
};

struct Wv2NewWinHandler : Wv2Handler<ICoreWebView2NewWindowRequestedEventHandler> {
    using Base = Wv2Handler<ICoreWebView2NewWindowRequestedEventHandler>;
    Wv2NewWinHandler() : Base(kWv2IidNewWin) {}
    HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2*, ICoreWebView2NewWindowRequestedEventArgs* args) override {
        if (args) args->put_Handled(TRUE);
        return S_OK;
    }
};

struct Wv2PermHandler : Wv2Handler<ICoreWebView2PermissionRequestedEventHandler> {
    using Base = Wv2Handler<ICoreWebView2PermissionRequestedEventHandler>;
    Wv2PermHandler() : Base(kWv2IidPerm) {}
    HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2*, ICoreWebView2PermissionRequestedEventArgs* args) override {
        if (args) args->put_State(COREWEBVIEW2_PERMISSION_STATE_DENY);
        return S_OK;
    }
};

struct Wv2ResHandler : Wv2Handler<ICoreWebView2WebResourceRequestedEventHandler> {
    using Base = Wv2Handler<ICoreWebView2WebResourceRequestedEventHandler>;
    std::shared_ptr<Wv2State> st;
    explicit Wv2ResHandler(std::shared_ptr<Wv2State> s) : Base(kWv2IidRes), st(std::move(s)) {}
    HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2*, ICoreWebView2WebResourceRequestedEventArgs* args) override {
        if (!args || !st || st->dead.load()) return S_OK;
        ICoreWebView2WebResourceRequest* req = nullptr;
        if (FAILED(args->get_Request(&req)) || !req) return S_OK;
        LPWSTR uri = nullptr;
        req->get_Uri(&uri);
        if (uri) {
            std::wstring u(uri);
            if (u.size() == wcslen(kWv2VirtualUrl) && _wcsicmp(u.c_str(), kWv2VirtualUrl) == 0) {
                IStream* stream = Wv2MakeStream(st->bytes);
                ICoreWebView2WebResourceResponse* resp = nullptr;
                if (st->env && SUCCEEDED(st->env->CreateWebResourceResponse(
                                    stream, 200, L"OK",
                                    L"Content-Type: text/html; charset=utf-8\r\nCache-Control: no-store", &resp)) &&
                    resp) {
                    args->put_Response(resp);
                    resp->Release();
                }
                if (stream) stream->Release();
            } else if (!Wv2NetAllowed(u) && !Wv2UriAllowed(u)) {
                std::vector<uint8_t> empty;
                IStream* stream = Wv2MakeStream(empty);
                ICoreWebView2WebResourceResponse* resp = nullptr;
                if (st->env && SUCCEEDED(st->env->CreateWebResourceResponse(
                                    stream, 403, L"Forbidden",
                                    L"Content-Type: text/plain; charset=utf-8", &resp)) &&
                    resp) {
                    args->put_Response(resp);
                    resp->Release();
                }
                if (stream) stream->Release();
            }
            CoTaskMemFree(uri);
        }
        req->Release();
        return S_OK;
    }
};

// [keep] minimal ICoreWebView2_4 / DownloadStarting declarations (vtable order and IIDs from WebView2.h)
static const GUID kWv2IidWeb4 = {0x20d02d59, 0x6df2, 0x42dc, {0xbd, 0x06, 0xf9, 0x8a, 0x69, 0x4b, 0x13, 0x02}};
static const GUID kWv2IidDl = {0xefedc989, 0xc396, 0x41ca, {0x83, 0xf7, 0x07, 0xf8, 0x45, 0xa5, 0x57, 0x24}};
struct Wv2Web4 : ICoreWebView2 {
    virtual HRESULT STDMETHODCALLTYPE m_ResponseReceivedAdd(void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_ResponseReceivedRemove(void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_NavigateWithRequest(void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_DomLoadedAdd(void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_DomLoadedRemove(void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_CookieManager(void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_Environment(void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_TrySuspend(void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_Resume() = 0;
    virtual HRESULT STDMETHODCALLTYPE m_IsSuspended(BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_SetVHost(LPCWSTR, LPCWSTR, int) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_ClearVHost(LPCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_FrameCreatedAdd(void*, EventRegistrationToken*) = 0;
    virtual HRESULT STDMETHODCALLTYPE m_FrameCreatedRemove(EventRegistrationToken) = 0;
    virtual HRESULT STDMETHODCALLTYPE add_DownloadStarting(IUnknown* h, EventRegistrationToken* t) = 0;
    virtual HRESULT STDMETHODCALLTYPE remove_DownloadStarting(EventRegistrationToken t) = 0;
};
struct Wv2DlArgs : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE get_DownloadOperation(void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Cancel(BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Cancel(BOOL) = 0;
};
struct Wv2DlIface : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2*, Wv2DlArgs*) = 0;
};
struct Wv2DlHandler : Wv2Handler<Wv2DlIface> {
    using Base = Wv2Handler<Wv2DlIface>;
    Wv2DlHandler() : Base(kWv2IidDl) {}
    HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2*, Wv2DlArgs* a) override {
        if (a) a->put_Cancel(TRUE);
        return S_OK;
    }
};

static void Wv2Configure(const std::shared_ptr<Wv2State>& st) {
    ICoreWebView2Settings* settings = nullptr;
    if (SUCCEEDED(st->web->get_Settings(&settings)) && settings) {
        settings->put_IsScriptEnabled(g_wv2Remote.load() ? TRUE : FALSE);  // [keep] scripts opt-in
        settings->put_IsWebMessageEnabled(FALSE);
        settings->put_AreDefaultScriptDialogsEnabled(FALSE);
        settings->put_AreDevToolsEnabled(FALSE);
        settings->put_AreHostObjectsAllowed(FALSE);
        settings->put_AreDefaultContextMenusEnabled(FALSE);
        settings->put_IsStatusBarEnabled(FALSE);
        settings->put_IsBuiltInErrorPageEnabled(FALSE);
        settings->put_IsZoomControlEnabled(FALSE);
        ICoreWebView2Settings3* s3 = nullptr;
        if (SUCCEEDED(settings->QueryInterface(kWv2IidSettings3, (void**)&s3)) && s3) {
            s3->put_AreBrowserAcceleratorKeysEnabled(FALSE);
            s3->Release();
        }
        settings->Release();
    }
    auto* nav = new Wv2NavHandler();
    st->web->add_NavigationStarting(nav, &st->tokNav);
    nav->Release();
    auto* frame = new Wv2NavHandler(true);
    st->web->add_FrameNavigationStarting(frame, &st->tokFrame);
    frame->Release();
    auto* nw = new Wv2NewWinHandler();
    st->web->add_NewWindowRequested(nw, &st->tokNew);
    nw->Release();
    auto* perm = new Wv2PermHandler();
    st->web->add_PermissionRequested(perm, &st->tokPerm);
    perm->Release();
    auto* res = new Wv2ResHandler(st);
    st->web->add_WebResourceRequested(res, &st->tokRes);
    res->Release();
    Wv2Web4* w4 = nullptr;
    if (SUCCEEDED(st->web->QueryInterface(kWv2IidWeb4, (void**)&w4)) && w4) {
        auto* dl = new Wv2DlHandler();
        w4->add_DownloadStarting(dl, &st->tokDl);
        dl->Release();
        w4->Release();
    } else {
        Wh_Log(L"WebView2: ICoreWebView2_4 unavailable, downloads are not blocked");  // [keep] make a failed QI visible
    }
    st->web->AddWebResourceRequestedFilter(L"*", COREWEBVIEW2_WEB_RESOURCE_CONTEXT_ALL);
}

static void Wv2Render(EditorCtx* c, const std::wstring& html) {
    auto st = c->wv2;
    if (!st || !st->web || st->dead.load()) return;
    {
        // [keep] re-apply the setting before each navigation so open previews follow it
        ICoreWebView2Settings* se = nullptr;
        if (SUCCEEDED(st->web->get_Settings(&se)) && se) {
            se->put_IsScriptEnabled(g_wv2Remote.load() ? TRUE : FALSE);
            se->Release();
        }
    }
    std::wstring doc = st->authored ? html : Wv2ThemeDoc(html, c->pvDark);
    int len = (int)std::min<size_t>(doc.size(), 0x7FFFFFFF);
    int need = WideCharToMultiByte(CP_UTF8, 0, doc.c_str(), len, nullptr, 0, nullptr, nullptr);
    bool large = need > (int)kWv2NavigateMax;
    if (!large) {
        st->bytes.clear();
        st->web->NavigateToString(doc.c_str());
    } else {
        bool hasBom = !doc.empty() && (WCHAR)doc[0] == 0xFEFF;
        size_t off = hasBom ? 0 : 3;
        st->bytes.resize((size_t)need + off);
        if (off == 3) {
            st->bytes[0] = 0xEF;
            st->bytes[1] = 0xBB;
            st->bytes[2] = 0xBF;
        }
        if (need > 0)
            WideCharToMultiByte(CP_UTF8, 0, doc.c_str(), len, (char*)st->bytes.data() + off, need, nullptr,
                                nullptr);
        st->web->Navigate(kWv2VirtualUrl);
    }
    Wv2Layout(c);
}

static std::wstring Wv2EnvVar(const WCHAR* name) {
    WCHAR path[MAX_PATH]{};
    DWORD n = GetEnvironmentVariableW(name, path, MAX_PATH);
    return (n > 0 && n < MAX_PATH) ? std::wstring(path, n) : std::wstring();
}

static HMODULE Wv2TryLoader(const std::wstring& path) {
    if (path.empty()) return nullptr;
    return LoadLibraryW(path.c_str());
}

static HMODULE Wv2LoadLoader() {
    // [keep] reuse a loader Notepad already has, else absolute paths under Program Files only
    HMODULE m = nullptr;
    if (GetModuleHandleExW(0, L"WebView2Loader.dll", &m) && m) return m;
    const std::wstring pfs[] = {Wv2EnvVar(L"ProgramFiles"), Wv2EnvVar(L"ProgramFiles(x86)")};
    for (auto& pf : pfs) {
        if (pf.empty()) continue;
        const std::wstring roots[] = {pf + L"\\Microsoft OneDrive", pf + L"\\Microsoft\\EdgeWebView\\Application"};
        for (auto& root : roots) {
            WIN32_FIND_DATAW fd{};
            HANDLE h = FindFirstFileW((root + L"\\*").c_str(), &fd);
            if (h == INVALID_HANDLE_VALUE) continue;
            do {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
                std::wstring base = root + L"\\" + fd.cFileName;
                m = Wv2TryLoader(base + L"\\EBWebView\\x64\\WebView2Loader.dll");
                if (!m) m = Wv2TryLoader(base + L"\\WebView2Loader.dll");
                if (m) {
                    FindClose(h);
                    return m;
                }
            } while (FindNextFileW(h, &fd));
            FindClose(h);
        }
    }
    return nullptr;
}

static void Wv2Enable(EditorCtx* c) {
    if (g_unloading.load() || !c->preview || !IsWindow(c->preview)) return;
    if (!c->wv2) {
        auto st = std::make_shared<Wv2State>();
        st->host = c->preview;
        st->dark = c->pvDark;
        c->wv2 = st;
    }
    auto st = c->wv2;
    if (st->ready || st->failed || st->envStarted) return;
    st->envStarted = true;
    st->loader = Wv2LoadLoader();
    if (!st->loader) {
        Wv2Fail(st, L"WebView2Loader.dll was not found.");
        return;
    }
    typedef HRESULT(STDAPICALLTYPE * PFNCREATE)(
        PCWSTR, PCWSTR, ICoreWebView2EnvironmentOptions*,
        ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*);
    PFNCREATE fn = (PFNCREATE)GetProcAddress(st->loader, "CreateCoreWebView2EnvironmentWithOptions");
    if (!fn) {
        Wv2Fail(st, L"WebView2Loader.dll could not be used.");
        return;
    }
    auto* handler = new Wv2EnvHandler(st);
    HRESULT hr = fn(nullptr, Wv2UserDataFolder().c_str(), nullptr, handler);
    handler->Release();
    if (FAILED(hr)) Wv2Fail(st, L"The Microsoft Edge WebView2 runtime could not be started.");
}

static void Wv2StartController(EditorCtx* c) {
    auto st = c->wv2;
    if (!st || st->dead.load() || st->ctrlStarted || st->failed) return;
    if (!st->env || !c->preview || !IsWindow(c->preview)) return;
    st->ctrlStarted = true;
    auto* h = new Wv2CtrlHandler(st);
    HRESULT hr = st->env->CreateCoreWebView2Controller(c->preview, h);
    h->Release();
    if (FAILED(hr)) Wv2Fail(st, L"The HTML preview browser could not be created.");
}

static void Wv2Ready(EditorCtx* c) {
    auto st = c->wv2;
    if (!st || st->dead.load()) return;
    if (st->failed) {
        Wv2ShowError(c);
        return;
    }
    if (!st->ctrl) {
        Wv2StartController(c);
        return;
    }
    if (st->ready) {
        if (c->pvKind != pvHtml || !c->pvActive) {
            Wv2Show(c, false);
            return;
        }
        Wv2ApplyTheme(c);
        Wv2Layout(c);
        Wv2Show(c, true);
        return;
    }
    if (!st->web) {
        if (FAILED(st->ctrl->get_CoreWebView2(&st->web)) || !st->web) {
            Wv2Fail(st, L"The HTML preview browser could not be initialized.");
            Wv2ShowError(c);
            return;
        }
    }
    Wv2Configure(st);
    st->ctrl->put_IsVisible(FALSE);
    Wv2ApplyTheme(c);
    st->ready = true;
    Wv2Layout(c);
    if (c->pvKind == pvHtml) Wv2Build(c);
}

static void Wv2Build(EditorCtx* c) {
    if (!c->pvActive || c->pvKind != pvHtml) {
        Wv2Show(c, false);
        return;
    }
    Wv2Enable(c);
    auto st = c->wv2;
    if (!st) return;
    if (st->failed) {
        Wv2ShowError(c);
        return;
    }
    if (!st->ready) {
        Wv2Message(c, L"Loading HTML preview...");
        Wv2Show(c, false);
        return;
    }
    std::wstring html = PvHtmlSource(c);
    st->authored = Wv2PageStylesColors(html);
    PvShow(c->pv, nullptr);
    Wv2Show(c, false);
    Wv2ApplyTheme(c);
    Wv2Render(c, html);
    Wv2Show(c, true);
    Wv2Layout(c);
}

static void Wv2Destroy(EditorCtx* c) {
    auto st = c->wv2;
    if (!st) return;
    st->dead = true;
    if (st->web) {
        st->web->remove_NavigationStarting(st->tokNav);
        st->web->remove_FrameNavigationStarting(st->tokFrame);
        st->web->remove_NewWindowRequested(st->tokNew);
        st->web->remove_PermissionRequested(st->tokPerm);
        st->web->remove_WebResourceRequested(st->tokRes);
        Wv2Web4* w4 = nullptr;
        if (SUCCEEDED(st->web->QueryInterface(kWv2IidWeb4, (void**)&w4)) && w4) {
            w4->remove_DownloadStarting(st->tokDl);
            w4->Release();
        }
        st->web->Release();
        st->web = nullptr;
    }
    if (st->ctrl) {
        st->ctrl->Close();
        st->ctrl->Release();
        st->ctrl = nullptr;
    }
    if (st->env) {
        st->env->Release();
        st->env = nullptr;
    }
    Wv2FreeLoader(st->loader);  // [keep] freed after the live-object wait in Wh_ModUninit
    st->loader = nullptr;
    st->bytes.clear();
    c->wv2.reset();
}
static const std::wstring& PvSource(EditorCtx* c) {
    if (c->docOk && c->docSynLen == c->synLen) return c->docText;
    LONG len = c->synLen;
    if (len <= 0 || (size_t)len > kPvMaxChars) {
        c->pvText.clear();
        return c->pvText;
    }
    c->pvText.assign((size_t)len + 1, L'\0');
    GETTEXTEX gt{};
    gt.cb = (DWORD)((len + 1) * sizeof(WCHAR));
    gt.flags = GT_DEFAULT;
    gt.codepage = 1200;
    SendMessageW(c->edit, EM_GETTEXTEX, (WPARAM)&gt, (LPARAM)&c->pvText[0]);
    c->pvText.resize(wcsnlen(c->pvText.c_str(), (size_t)len + 1));
    CollapseBreaks(c->pvText);
    return c->pvText;
}

// Unsaved Changes

struct DfPal {
    COLORREF add, addWord, del, delWord, addBar, delBar;
};
constexpr DfPal kDfDark = {RGB(0x1B, 0x3B, 0x26), RGB(0x2A, 0x6E, 0x3E), RGB(0x45, 0x20, 0x25),
                           RGB(0x84, 0x2E, 0x36), RGB(0x3F, 0xB9, 0x50), RGB(0xF8, 0x51, 0x49)};
constexpr DfPal kDfLight = {RGB(0xDA, 0xF5, 0xDF), RGB(0xA6, 0xE8, 0xB4), RGB(0xFD, 0xE1, 0xDE),
                            RGB(0xF7, 0xB3, 0xAD), RGB(0x2E, 0xA0, 0x43), RGB(0xD7, 0x3A, 0x3A)};
constexpr int kDfTab = 4;
constexpr size_t kDfInlineMax = 1000;

static bool DfDiffOnly() {
    return g_dfDiffOnly.load() && !g_dfFollow.load();
}

static void DfSplit(const std::wstring& t, std::vector<std::pair<size_t, size_t>>& out) {
    size_t st = 0;
    for (size_t i = 0; i < t.size(); i++)
        if (t[i] == L'\r') {
            out.push_back({st, i - st});
            st = i + 1;
        }
    out.push_back({st, t.size() - st});
}

static int DfCols(const std::wstring& s) {
    int col = 0;
    for (WCHAR ch : s) col += ch == L'\t' ? kDfTab - col % kDfTab : 1;
    return col;
}

static void DfInline(DfRow& del, DfRow& add) {
    const std::wstring& a = del.text;
    const std::wstring& b = add.text;
    if (a.size() > kDfInlineMax || b.size() > kDfInlineMax) return;
    size_t lim = std::min(a.size(), b.size());
    size_t p = 0;
    while (p < lim && a[p] == b[p]) p++;
    size_t sfx = 0;
    while (sfx < lim - p && a[a.size() - 1 - sfx] == b[b.size() - 1 - sfx]) sfx++;
    if ((p + sfx) * 10 < std::max(a.size(), b.size()) * 3) return;
    if (a.size() > p + sfx) del.words.push_back({(int)p, (int)(a.size() - sfx)});
    if (b.size() > p + sfx) add.words.push_back({(int)p, (int)(b.size() - sfx)});
}

static void DfBuild(EditorCtx* c, const std::wstring& cur) {
    DfData& f = c->pv.df;
    f.rows.clear();
    f.logRows.clear();
    f.logSrc.clear();
    f.wrapCols = 0;
    f.srcRow.clear();
    f.srcStart.clear();
    f.added = f.removed = f.maxCols = f.maxW = f.msg = 0;
    f.syncLine = -1;
    if (!c->dfHave) {
        f.msg = 1;
        return;
    }
    if (cur.empty() && c->synLen > 0) {
        f.msg = 2;
        return;
    }
    const std::wstring& base = c->dfBase;
    f.curCls.clear();
    if (g_syntaxEnabled.load() && c->lang >= 0 && (size_t)c->lang < Langs().size()) {
        if (c->cls.size() == cur.size())
            f.curCls = c->cls;
        else
            Tokenize(Langs()[(size_t)c->lang], cur, f.curCls);
        if (c->dfBaseCls.size() != base.size() || c->dfBaseClsLang != c->lang) {
            Tokenize(Langs()[(size_t)c->lang], base, c->dfBaseCls);
            c->dfBaseClsLang = c->lang;
        }
    } else {
        c->dfBaseCls.clear();
        c->dfBaseClsLang = -3;
    }
    if (c->dfBaseHash.empty()) HashLines(base, c->dfBaseHash);
    const std::vector<uint64_t>& ha = c->dfBaseHash;
    std::vector<uint64_t> hb;
    HashLines(cur, hb);
    LineDiff d;
    d.aDel.assign(ha.size(), 0);
    d.bIns.assign(hb.size(), 0);
    DiffRange(ha.data(), 0, (int)ha.size(), hb.data(), 0, (int)hb.size(), d, 0);

    std::vector<std::pair<size_t, size_t>> la, lb;
    DfSplit(base, la);
    DfSplit(cur, lb);
    f.rows.reserve(lb.size() + 16);
    f.srcRow.assign(lb.size(), 0);
    f.srcStart.resize(lb.size());
    for (size_t j = 0; j < lb.size(); j++) f.srcStart[j] = lb[j].first;

    std::vector<size_t> dels, adds;
    auto flush = [&]() {
        for (size_t k = 0; k < dels.size() && k < adds.size(); k++) DfInline(f.rows[dels[k]], f.rows[adds[k]]);
        dels.clear();
        adds.clear();
    };
    auto push = [&](uint8_t kind, const std::wstring& src, const std::pair<size_t, size_t>& ln,
                    int num) -> size_t {
        DfRow r;
        r.kind = kind;
        r.base = kind == 2;
        r.off = ln.first;
        r.num = num;
        r.text.assign(src, ln.first, ln.second);
        for (WCHAR& ch : r.text)
            if (ch < 0x20 && ch != L'\t') ch = L' ';
        f.maxCols = std::max(f.maxCols, DfCols(r.text));
        f.rows.push_back(std::move(r));
        return f.rows.size() - 1;
    };

    size_t i = 0, j = 0;
    while (i < la.size() || j < lb.size()) {
        if (i < la.size() && d.aDel[i]) {
            dels.push_back(push(2, base, la[i], (int)i + 1));
            f.removed++;
            i++;
        } else if (j < lb.size() && d.bIns[j]) {
            size_t idx = push(1, cur, lb[j], (int)j + 1);
            f.srcRow[j] = (int)idx;
            adds.push_back(idx);
            f.added++;
            j++;
        } else {
            flush();
            if (j < lb.size()) {
                f.srcRow[j] = (int)push(0, cur, lb[j], (int)j + 1);
                j++;
            }
            if (i < la.size()) i++;
        }
    }
    flush();
    if (DfDiffOnly() && (f.added || f.removed)) {
        const size_t n = f.rows.size();
        std::vector<char> keep(n, 0);
        for (size_t k = 0; k < n; k++) {
            if (f.rows[k].kind == 0) continue;
            size_t a = k > 3 ? k - 3 : 0;
            size_t b = std::min(n, k + 4);
            for (size_t q = a; q < b; q++) keep[q] = 1;
        }
        std::vector<DfRow> out;
        std::vector<int> idx(n, -1);
        out.reserve(n);
        size_t k = 0;
        while (k < n) {
            if (keep[k]) {
                idx[k] = (int)out.size();
                out.push_back(f.rows[k]);
                k++;
                continue;
            }
            size_t e = k;
            while (e < n && !keep[e]) e++;
            DfRow gap;
            gap.kind = 3;
            const size_t skipped = e - k;
            gap.text = skipped == 1 ? L"1 unmodified line"
                                    : std::to_wstring(skipped) + L" unmodified lines";
            idx[k] = (int)out.size();
            out.push_back(std::move(gap));
            k = e;
        }
        for (size_t j = 0; j < f.srcRow.size(); j++) {
            int r = f.srcRow[j];
            f.srcRow[j] = r >= 0 && (size_t)r < n ? std::max(idx[(size_t)r], 0) : 0;
        }
        f.rows.swap(out);
        f.maxCols = 0;
        for (const DfRow& r : f.rows) f.maxCols = std::max(f.maxCols, DfCols(r.text));
    }
    f.logRows = f.rows;
    f.logSrc = f.srcRow;
    f.maxW = 0;
    {
        HWND h = f.view && IsWindow(f.view) ? f.view : c->edit;
        HDC dc = h ? GetDC(h) : nullptr;
        if (dc) {
            HGDIOBJ old = SelectObject(dc, c->pvFont ? (HGDIOBJ)c->pvFont : GetStockObject(DEFAULT_GUI_FONT));
            std::wstring t;
            for (const DfRow& r : f.rows) {
                if (DfCols(r.text) < f.maxCols) continue;
                t.clear();
                int col = 0;
                for (WCHAR ch : r.text) {
                    if (ch == L'\t') {
                        int n = kDfTab - col % kDfTab;
                        t.append((size_t)n, L' ');
                        col += n;
                    } else {
                        t += ch;
                        col++;
                    }
                }
                SIZE sz{};
                GetTextExtentPoint32W(dc, t.c_str(), (int)t.size(), &sz);
                if (sz.cx > f.maxW) f.maxW = sz.cx;
            }
            SelectObject(dc, old);
            ReleaseDC(h, dc);
        }
    }
}

static void DfMetrics(HWND h, EditorCtx* c) {
    DfData& f = c->pv.df;
    HDC dc = GetDC(h);
    HGDIOBJ old = SelectObject(dc, c->pvFont ? (HGDIOBJ)c->pvFont : GetStockObject(DEFAULT_GUI_FONT));
    TEXTMETRICW tm{};
    GetTextMetricsW(dc, &tm);
    SelectObject(dc, old);
    ReleaseDC(h, dc);
    int lh = 0;
    if (IsWindow(c->edit)) {
        LONG cnt = (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0);
        LONG first = (LONG)SendMessageW(c->edit, EM_GETFIRSTVISIBLELINE, 0, 0);
        LONG a = std::min<LONG>(first + 1, std::max<LONG>(cnt - 2, 0));
        LONG ia = (LONG)SendMessageW(c->edit, EM_LINEINDEX, (WPARAM)a, 0);
        LONG ib = (LONG)SendMessageW(c->edit, EM_LINEINDEX, (WPARAM)(a + 1), 0);
        POINT pa{}, pb{};
        if (cnt > 1 && ia >= 0 && ib > ia && PosFromChar(c->edit, ia, &pa) && PosFromChar(c->edit, ib, &pb) &&
            pb.y > pa.y)
            lh = pb.y - pa.y;
    }
    if (lh > 0)
        f.rowH = lh;
    else if (f.rowH <= 0)
        f.rowH = std::max(8, (int)tm.tmHeight);
    f.charW = std::max(4, (int)tm.tmAveCharWidth);
    f.gutW = 4 + 2 * f.charW;
    f.numW = 0;
    if (DfDiffOnly() && g_enabled.load()) {
        int maxNum = 1;
        for (const DfRow& r : f.logRows) maxNum = std::max(maxNum, r.num);
        int digits = 1;
        for (int n = maxNum; n >= 10; n /= 10) digits++;
        f.numW = 8 + digits * f.charW + 1;
        f.gutW = f.numW + 3 + f.charW + 2;
    }
}

static void DfSplitRow(const DfRow& r, int cols, int lrow, std::vector<DfRow>& out, const std::vector<size_t>* cuts) {
    const std::wstring& t = r.text;
    const size_t n = t.size();
    bool first = true;
    auto emit = [&](size_t a, size_t b) {
        DfRow p;
        p.kind = r.kind;
        p.base = r.base;
        p.off = r.off + a;
        p.text = t.substr(a, b - a);
        p.lrow = lrow;
        p.num = first ? r.num : 0;
        p.cont = !first;
        for (const auto& w : r.words) {
            int wa = std::max(w.first, (int)a);
            int wb = std::min(w.second, (int)b);
            if (wa < wb) p.words.emplace_back(wa - (int)a, wb - (int)a);
        }
        out.push_back(std::move(p));
        first = false;
    };
    if (n == 0) {
        emit(0, 0);
        return;
    }
    std::vector<size_t> bounds;
    bounds.push_back(0);
    if (cuts)
        for (size_t k : *cuts)
            if (k > bounds.back() && k < n) bounds.push_back(k);
    bounds.push_back(n);
    for (size_t bi = 0; bi + 1 < bounds.size(); bi++) {
        size_t start = bounds[bi];
        const size_t segEnd = bounds[bi + 1];
        while (start < segEnd) {
            int col = 0;
            size_t i = start;
            size_t brk = 0;
            bool haveBrk = false;
            while (i < segEnd) {
                int w = t[i] == L'\t' ? kDfTab - col % kDfTab : 1;
                if (col + w > cols && i > start) break;
                col += w;
                if (t[i] == L' ' || t[i] == L'\t' || (t[i] == L'-' && i > start && iswalnum(t[i - 1]))) {
                    brk = i + 1;
                    haveBrk = true;
                }
                i++;
            }
            size_t end = i;
            if (i < segEnd && haveBrk && brk > start) end = brk;
            emit(start, end);
            start = end;
        }
    }
}

static void DfWrap(EditorCtx* c, int cols) {
    DfData& f = c->pv.df;
    if (cols == f.wrapCols) return;
    int oldLog = 0;
    if (!f.rows.empty()) {
        int t = std::clamp(f.top, 0, (int)f.rows.size() - 1);
        oldLog = f.wrapCols != 0 ? f.rows[(size_t)t].lrow : t;
    }
    f.wrapCols = cols;
    f.syncLine = -1;
    if (f.logRows.empty()) return;
    if (cols <= 0) {
        f.rows = f.logRows;
        f.srcRow = f.logSrc;
        f.top = oldLog;
        return;
    }
    std::vector<LONG> starts;
    if (c->wrapOn && LineModelUsable(c)) {
        LONG vis = (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0);
        if (vis > 0 && vis <= 200000) {
            starts.reserve((size_t)vis);
            for (LONG v = 0; v < vis; v++) starts.push_back((LONG)SendMessageW(c->edit, EM_LINEINDEX, (WPARAM)v, 0));
        }
    }
    const int edCols = std::max(1, std::min(cols, EditorTextWidth(c) / std::max(1, f.charW)));
    std::vector<int> first(f.logRows.size());
    f.rows.clear();
    f.rows.reserve(f.logRows.size() + f.logRows.size() / 4);
    std::vector<size_t> cuts;
    for (size_t i = 0; i < f.logRows.size(); i++) {
        const DfRow& row = f.logRows[i];
        first[i] = (int)f.rows.size();
        cuts.clear();
        if (row.kind == 3) {
            f.rows.push_back(row);
            continue;
        }
        const bool fromEditor = !row.base && !starts.empty();
        if (fromEditor) {
            const size_t lo = row.off;
            const size_t hi = row.off + row.text.size();
            auto it = std::upper_bound(starts.begin(), starts.end(), (LONG)lo);
            for (; it != starts.end() && (size_t)*it < hi; ++it) cuts.push_back((size_t)*it - lo);
        }
        DfSplitRow(row, fromEditor ? cols : edCols, (int)i, f.rows, fromEditor ? &cuts : nullptr);
    }
    f.srcRow.resize(f.logSrc.size());
    for (size_t j = 0; j < f.logSrc.size(); j++) f.srcRow[j] = first[(size_t)f.logSrc[j]];
    f.top = oldLog < (int)first.size() ? first[(size_t)oldLog] : 0;
}

static int DfMmReserve(EditorCtx* c) {
    return c->dfMm && c->pvActive && c->pvDiffMode && c->mmActive && c->mmW > 0 ? c->mmW : 0;
}

static int DfRightGap(EditorCtx* c) {
    if (!c->wrapGap || !c->mmActive) return 0;
    int dpi = IsWindow(c->edit) ? (int)GetDpiForWindow(c->edit) : 96;
    return MulDiv(10, dpi > 0 ? dpi : 96, 96);
}

static void DfLayout(HWND h, EditorCtx* c) {
    DfData& f = c->pv.df;
    DfMetrics(h, c);
    for (int pass = 0; pass < 3; pass++) {
        RECT rc;
        GetClientRect(h, &rc);
        int viewW = std::max(1, (int)rc.right - f.gutW - DfMmReserve(c) - DfRightGap(c));
        const bool wrap = c->wrapOn && !f.logRows.empty();
        DfWrap(c, wrap ? std::max(1, viewW / std::max(1, f.charW)) : 0);
        int page = std::max(1, (int)rc.bottom / f.rowH);
        f.page = page;
        int total = (int)f.rows.size();
        f.top = std::clamp(f.top, 0, std::max(0, total - page));
        int contentW = 0;
        if (!wrap) contentW = f.maxW > 0 ? f.maxW + f.charW : (f.maxCols + 2) * f.charW;
        f.xOff = std::clamp(f.xOff, 0, std::max(0, contentW - viewW));
        SCROLLINFO si{sizeof(si)};
        si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
        si.nMin = 0;
        si.nMax = std::max(0, total - 1);
        si.nPage = (UINT)page;
        si.nPos = f.top;
        SetScrollInfo(h, SB_VERT, &si, TRUE);
        si.nMax = std::max(0, contentW - 1);
        si.nPage = (UINT)viewW;
        si.nPos = f.xOff;
        SetScrollInfo(h, SB_HORZ, &si, TRUE);
    }
}

static void DfScrollTo(HWND h, EditorCtx* c, int top, int x) {
    DfData& f = c->pv.df;
    int ot = f.top, ox = f.xOff;
    f.top = top;
    f.xOff = x;
    DfLayout(h, c);
    if (f.top != ot || f.xOff != ox) {
        InvalidateRect(h, nullptr, FALSE);
        if (c->dfMm) InvalidateRect(c->dfMm, nullptr, FALSE);
    }
}

static void PaneWheelX(EditorCtx* c, UINT msg, int delta) {
    DfData& f = c->pv.df;
    if (!f.view || !IsWindow(f.view) || f.charW <= 0 || delta == 0) return;
    f.hwheel += msg == WM_MOUSEWHEEL ? -delta : delta;
    const int steps = f.hwheel / WHEEL_DELTA;
    f.hwheel -= steps * WHEEL_DELTA;
    if (!steps) return;
    f.xManual = true;
    DfScrollTo(f.view, c, f.top, f.xOff + steps * f.charW * 4);
}

static void DfSyncScroll(EditorCtx* c, bool force) {
    DfData& f = c->pv.df;
    if (!f.view || f.rows.empty() || f.srcStart.empty()) return;
    LONG first = (LONG)SendMessageW(c->edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    LONG idx = (LONG)SendMessageW(c->edit, EM_LINEINDEX, (WPARAM)std::max<LONG>(first, 0), 0);
    if (idx < 0) return;
    int line = (int)(std::upper_bound(f.srcStart.begin(), f.srcStart.end(), (size_t)idx) - f.srcStart.begin()) - 1;
    line = std::clamp(line, 0, (int)f.srcRow.size() - 1);
    int target = f.srcRow[(size_t)line];
    while (target + 1 < (int)f.rows.size() && f.rows[(size_t)target + 1].cont &&
           f.rows[(size_t)target + 1].off <= (size_t)idx)
        target++;
    int y = 0;
    {
        POINT pt{};
        LONG cnt = (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0);
        LONG idx1 = cnt > first + 1 ? (LONG)SendMessageW(c->edit, EM_LINEINDEX, (WPARAM)(first + 1), 0) : -1;
        if (idx1 > idx && PosFromChar(c->edit, idx1, &pt))
            y = (int)pt.y - f.rowH;
        else if (PosFromChar(c->edit, idx, &pt))
            y = (int)pt.y;
    }
    int x = f.xOff;
    if (!f.xManual && g_hScroll) {
        POINT sp{};
        SendMessageW(c->edit, EM_GETSCROLLPOS, 0, (LPARAM)&sp);
        x = (int)sp.x;
    }
    if (!force && target == f.syncLine && y == f.syncY && x == f.syncX) return;
    f.syncLine = target;
    f.syncY = y;
    f.syncX = x;
    f.yOff = y;
    DfScrollTo(f.view, c, target, x);
    InvalidateRect(f.view, nullptr, FALSE);
    if (c->dfMm) InvalidateRect(c->dfMm, nullptr, FALSE);
}

static COLORREF DfSynRgb(bool dark, int k, COLORREF text) {
    if (k == kcDefault && !SynDefaultCustom(dark)) return text;
    D2D1_COLOR_F col = SynColor(dark, k);
    return RGB((int)(col.r * 255 + 0.5f), (int)(col.g * 255 + 0.5f), (int)(col.b * 255 + 0.5f));
}

static void DfPaint(HWND h, EditorCtx* c) {
    PAINTSTRUCT ps;
    HDC wdc = BeginPaint(h, &ps);
    RECT rc;
    GetClientRect(h, &rc);
    if (rc.right > 0 && rc.bottom > 0) {
        DfData& f = c->pv.df;
        if (f.rowH <= 0) DfMetrics(h, c);
        const bool dark = c->pvDark;
        const PvPal& pv = dark ? kPvDark : kPvLight;
        const DfPal& pal = dark ? kDfDark : kDfLight;
        const bool rowNum = DfDiffOnly() && g_enabled.load();
        const int rightGap = DfMmReserve(c) + DfRightGap(c);
        if (f.xOff > 0 && !(c->wrapOn && !f.logRows.empty())) {
            const int contentW = f.maxW > 0 ? f.maxW + f.charW : (f.maxCols + 2) * f.charW;
            const int maxX = std::max(0, contentW - std::max(1, (int)rc.right - f.gutW - rightGap));
            if (f.xOff > maxX) {
                f.xOff = maxX;
                InvalidateRect(h, nullptr, FALSE);
            }
        }
        HDC dc = CreateCompatibleDC(wdc);
        HBITMAP bmp = CreateCompatibleBitmap(wdc, rc.right, rc.bottom);
        HGDIOBJ oldBmp = SelectObject(dc, bmp);
        HGDIOBJ oldFont = SelectObject(dc, c->pvFont ? (HGDIOBJ)c->pvFont : GetStockObject(DEFAULT_GUI_FONT));
        SetBkMode(dc, TRANSPARENT);
        auto fill = [&](int l, int t, int r, int b, COLORREF col) {
            RECT q = {l, t, r, b};
            HBRUSH br = CreateSolidBrush(col);
            FillRect(dc, &q, br);
            DeleteObject(br);
        };
        fill(0, 0, rc.right, rc.bottom, pv.bg);

        if (f.msg) {
            const WCHAR* m = f.msg == 2 ? L"Couldn't read this document yet."
                                        : L"No saved version to compare yet. Open or save this file to see its unsaved changes here.";
            RECT mr = {f.charW * 2, 0, std::max(f.charW * 3, (int)rc.right - f.charW * 2), rc.bottom};
            RECT calc = mr;
            DrawTextW(dc, m, -1, &calc, DT_WORDBREAK | DT_CENTER | DT_CALCRECT);
            int hgt = calc.bottom - calc.top;
            mr.top = std::max(0, ((int)rc.bottom - hgt) / 2);
            mr.bottom = mr.top + hgt;
            SetTextColor(dc, pv.muted);
            DrawTextW(dc, m, -1, &mr, DT_WORDBREAK | DT_CENTER);
        } else {
            COLORREF clsCol[kcCount];
            for (int k = 0; k < kcCount; k++) clsCol[k] = DfSynRgb(dark, k, pv.text);
            for (int r = f.top; r < (int)f.rows.size(); r++) {
                int y = f.yOff + (r - f.top) * f.rowH;
                if (y >= rc.bottom) break;
                const DfRow& row = f.rows[(size_t)r];
                if (row.kind == 3) {
                    fill(0, y, rc.right, y + f.rowH, MixRgb(pv.bg, pv.text, 12));
                    RECT lr = {f.charW, y, std::max(f.charW * 3, (int)rc.right - f.charW), y + f.rowH};
                    SetTextColor(dc, pv.muted);
                    DrawTextW(dc, row.text.c_str(), (int)row.text.size(), &lr,
                              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                    continue;
                }
                COLORREF bg = row.kind == 1 ? pal.add : pal.del;
                COLORREF wordBg = row.kind == 1 ? pal.addWord : pal.delWord;
                if (row.kind) fill(0, y, rc.right, y + f.rowH, bg);

                const std::vector<uint8_t>& ca = row.base ? c->dfBaseCls : f.curCls;
                const bool haveCls = !ca.empty() && row.off + row.text.size() <= ca.size();
                int x = f.gutW - f.xOff;
                int col = 0;
                auto seg = [&](size_t a, size_t b, bool word, uint8_t k) {
                    std::wstring t;
                    for (size_t q = a; q < b; q++) {
                        if (row.text[q] == L'\t') {
                            int n = kDfTab - col % kDfTab;
                            t.append((size_t)n, L' ');
                            col += n;
                        } else {
                            t += row.text[q];
                            col++;
                        }
                    }
                    SIZE sz{};
                    GetTextExtentPoint32W(dc, t.c_str(), (int)t.size(), &sz);
                    if (x + sz.cx > f.gutW && x < rc.right) {
                        if (word) fill(x, y, x + sz.cx, y + f.rowH, wordBg);
                        SetTextColor(dc, clsCol[k < kcCount ? k : kcDefault]);
                        TextOutW(dc, x, y, t.c_str(), (int)t.size());
                    }
                    x += sz.cx;
                };
                auto clsAt = [&](size_t i) -> uint8_t { return haveCls ? ca[row.off + i] : (uint8_t)kcDefault; };
                auto inWord = [&](size_t i) {
                    for (const auto& w : row.words)
                        if ((int)i >= w.first && (int)i < w.second) return true;
                    return false;
                };
                const size_t n = row.text.size();
                if (rightGap > 0) IntersectClipRect(dc, f.gutW, y, std::max(f.gutW, (int)rc.right - rightGap), y + f.rowH);
                for (size_t a = 0; a < n;) {
                    uint8_t k = clsAt(a);
                    bool wd = inWord(a);
                    size_t b = a + 1;
                    while (b < n && clsAt(b) == k && inWord(b) == wd) b++;
                    seg(a, b, wd, k);
                    a = b;
                }
                if (rightGap > 0) SelectClipRgn(dc, nullptr);

                if (rowNum) {
                    fill(0, y, f.gutW, y + f.rowH, pv.bg);
                    if (row.kind == 1 || row.kind == 2) fill(f.numW, y, f.gutW, y + f.rowH, bg);
                } else {
                    fill(0, y, f.gutW, y + f.rowH, row.kind ? bg : pv.bg);
                }
                if (row.kind == 1 || row.kind == 2) {
                    COLORREF strong = row.kind == 1 ? pal.addBar : pal.delBar;
                    int barL = rowNum ? f.numW : 0;
                    fill(barL, y, barL + 3, y + f.rowH, strong);
                    RECT sr = {barL + 3, y, f.gutW, y + f.rowH};
                    SetTextColor(dc, strong);
                    if (!row.cont) DrawTextW(dc, row.kind == 1 ? L"+" : L"-", 1, &sr, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                }
                if (rowNum && !row.cont) {
                    std::wstring s = std::to_wstring(row.num);
                    RECT nr = {0, y, std::max(1, f.numW - 4), y + f.rowH};
                    SetTextColor(dc, pv.muted);
                    DrawTextW(dc, s.c_str(), (int)s.size(), &nr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
                }
            }
            if (rowNum) fill(f.numW - 1, 0, f.numW, rc.bottom, MixRgb(pv.bg, pv.text, 35));
        }
        BitBlt(wdc, 0, 0, rc.right, rc.bottom, dc, 0, 0, SRCCOPY);
        SelectObject(dc, oldFont);
        SelectObject(dc, oldBmp);
        DeleteObject(bmp);
        DeleteDC(dc);
    }
    EndPaint(h, &ps);
}

struct DmGeo {
    int n, view, pitch, bh, cap, contentPx, sliderPx, sliderTop;
    double mmTop;
};

static bool DmCompute(EditorCtx* c, int H, DmGeo& g) {
    const DfData& f = c->pv.df;
    if (f.rows.empty() || H <= 0) return false;
    int dpi = IsWindow(c->edit) ? (int)GetDpiForWindow(c->edit) : 96;
    if (dpi <= 0) dpi = 96;
    g.n = (int)f.rows.size();
    g.view = std::max(1, f.page);
    g.pitch = std::max(2, MulDiv(3, dpi, 96));
    g.bh = g.pitch - std::max(1, g.pitch / 3);
    g.cap = std::max(1, H / g.pitch);
    double V = std::min<double>(g.view, g.n);
    g.contentPx = std::min(g.n, g.cap) * g.pitch;
    int minSlider = std::min(g.contentPx, MulDiv(10, dpi, 96));
    g.sliderPx = std::clamp((int)std::lround(V * g.pitch), minSlider, g.contentPx);
    double fr = g.n > V ? std::clamp((double)f.top / ((double)g.n - V), 0.0, 1.0) : 0.0;
    g.mmTop = g.n > g.cap ? fr * (double)(g.n - g.cap) : 0.0;
    g.sliderTop = (int)std::lround(fr * (double)(g.contentPx - g.sliderPx));
    return true;
}

static void DmScrollTo(EditorCtx* c, const DmGeo& g, int yTop) {
    double V = std::min<double>(g.view, g.n);
    int travel = g.contentPx - g.sliderPx;
    double fr = travel > 0 ? std::clamp((double)yTop / travel, 0.0, 1.0) : 0.0;
    int top = g.n > V ? (int)std::lround(fr * ((double)g.n - V)) : 0;
    if (c->pv.df.view) DfScrollTo(c->pv.df.view, c, top, c->pv.df.xOff);
}

static void DmDrawRow(EditorCtx* c, MmCanvas& cv, const DfRow& row, int y, int bh, int x0, int inner,
                      const uint32_t* clsPx) {
    const std::vector<uint8_t>& ca = row.base ? c->dfBaseCls : c->pv.df.curCls;
    const bool haveCls = !ca.empty() && row.off + row.text.size() <= ca.size();
    int col = 0, runStart = -1;
    uint8_t runCls = kcDefault;
    auto flush = [&](int endCol) {
        if (runStart < 0) return;
        int xa = x0 + (int)((int64_t)runStart * inner / kMmCols);
        int xb = x0 + (int)((int64_t)endCol * inner / kMmCols);
        if (xb <= xa) xb = xa + 1;
        MmFill(cv, xa, y, xb, y + bh, clsPx[runCls]);
        runStart = -1;
    };
    for (size_t i = 0; i < row.text.size() && col < kMmCols; i++) {
        WCHAR ch = row.text[i];
        if (ch == L' ') {
            flush(col);
            col++;
            continue;
        }
        if (ch == L'\t') {
            flush(col);
            col += 4 - (col % 4);
            continue;
        }
        uint8_t k = haveCls ? ca[row.off + i] : (uint8_t)kcDefault;
        if (k >= kcCount) k = kcDefault;
        if (runStart >= 0 && k != runCls) flush(col);
        if (runStart < 0) {
            runStart = col;
            runCls = k;
        }
        col++;
    }
    flush(std::min(col, kMmCols));
}

static void PaintDiffMinimap(EditorCtx* c, HDC hdc, const RECT& rc) {
    int w = rc.right, h = rc.bottom;
    if (w <= 0 || h <= 0) return;
    const bool dark = c->pvDark;
    const Palette& pal = dark ? kDark : kLight;
    const DfPal& dp = dark ? kDfDark : kDfLight;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    uint32_t* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void**)&bits, nullptr, 0);
    if (!bmp || !bits) {
        if (bmp) DeleteObject(bmp);
        return;
    }
    HDC mem = CreateCompatibleDC(hdc);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);
    MmCanvas cv{bits, w, h};
    MmFill(cv, 0, 0, w, h, PxOf(pal.bg));
    MmFill(cv, 0, 0, 1, h, PxOf(pal.separator));

    DmGeo g;
    const DfData& f = c->pv.df;
    if (DmCompute(c, h, g)) {
        int dpi = IsWindow(c->edit) ? (int)GetDpiForWindow(c->edit) : 96;
        if (dpi <= 0) dpi = 96;
        COLORREF text = dark ? RGB(0xD4, 0xD4, 0xD4) : RGB(0x33, 0x33, 0x33);
        uint32_t clsPx[kcCount];
        for (int k = 0; k < kcCount; k++) clsPx[k] = PxOf(MixRgb(pal.bg, DfSynRgb(dark, k, text), 72));
        const uint32_t addBand = PxOf(MixRgb(pal.bg, dp.addBar, 32));
        const uint32_t delBand = PxOf(MixRgb(pal.bg, dp.delBar, 32));
        const uint32_t addBarPx = PxOf(dp.addBar);
        const uint32_t delBarPx = PxOf(dp.delBar);

        int padL = 1 + MulDiv(4, dpi, 96), padR = MulDiv(4, dpi, 96);
        int inner = std::max(1, w - padL - padR);
        const int k0 = (int)std::floor(g.mmTop);
        const int yOff = -(int)std::lround((g.mmTop - (double)k0) * g.pitch);
        for (int k = k0; k < g.n; k++) {
            int y = yOff + (k - k0) * g.pitch;
            if (y >= h) break;
            const DfRow& row = f.rows[(size_t)k];
            if (row.kind == 3) continue;
            if (row.kind == 1 || row.kind == 2) {
                MmFill(cv, 1, y, w, y + g.pitch, row.kind == 1 ? addBand : delBand);
                MmFill(cv, 1, y, 3, y + g.pitch, row.kind == 1 ? addBarPx : delBarPx);
            }
            if (!row.text.empty()) DmDrawRow(c, cv, row, y, g.bh, padL, inner, clsPx);
        }
        int alpha = c->dfMmDrag ? 64 : 40;
        MmBlend(cv, 1, g.sliderTop, w, g.sliderTop + g.sliderPx, PxOf(text), alpha);
    }
    BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

static LRESULT CALLBACK DiffMmProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_NCCREATE) {
        auto* cs = (CREATESTRUCTW*)lParam;
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
        return DefWindowProcW(h, msg, wParam, lParam);
    }
    auto* c = (EditorCtx*)GetWindowLongPtrW(h, GWLP_USERDATA);
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            if (c) PaintDiffMinimap(c, dc, rc);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_LBUTTONDOWN: {
            if (!c) break;
            RECT rc;
            GetClientRect(h, &rc);
            DmGeo g;
            if (DmCompute(c, rc.bottom, g)) {
                int y = GET_Y_LPARAM(lParam);
                bool onSlider = y >= g.sliderTop && y < g.sliderTop + g.sliderPx;
                c->dfMmGrab = onSlider ? y - g.sliderTop : g.sliderPx / 2;
                c->dfMmDrag = true;
                SetCapture(h);
                DmScrollTo(c, g, y - c->dfMmGrab);
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSEMOVE:
            if (c && c->dfMmDrag && (wParam & MK_LBUTTON)) {
                RECT rc;
                GetClientRect(h, &rc);
                DmGeo g;
                if (DmCompute(c, rc.bottom, g)) DmScrollTo(c, g, GET_Y_LPARAM(lParam) - c->dfMmGrab);
            }
            return 0;
        case WM_LBUTTONUP:
            if (c && c->dfMmDrag) {
                c->dfMmDrag = false;
                if (GetCapture() == h) ReleaseCapture();
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_CAPTURECHANGED:
            if (c && c->dfMmDrag) {
                c->dfMmDrag = false;
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEWHEEL:
            if (c && c->pv.df.view) {
                DfData& f = c->pv.df;
                if (g_hScroll && (GetKeyState(VK_SHIFT) < 0)) {
                    PaneWheelX(c, msg, (int)GET_WHEEL_DELTA_WPARAM(wParam));
                } else {
                    f.wheel += GET_WHEEL_DELTA_WPARAM(wParam);
                    int steps = f.wheel / WHEEL_DELTA;
                    f.wheel -= steps * WHEEL_DELTA;
                    if (steps) DfScrollTo(f.view, c, f.top - steps * 3, f.xOff);
                }
            }
            return 0;
        case WM_NCDESTROY:
            if (c) c->dfMm = nullptr;
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(h, msg, wParam, lParam);
}

static void DfMmHide(EditorCtx* c) {
    if (c->dfMm && IsWindowVisible(c->dfMm)) ShowWindow(c->dfMm, SW_HIDE);
    c->dfMmPlacement = {};
}

static void DfMmTick(EditorCtx* c, const RECT& cr) {
    HWND parent = GetParent(c->edit);
    HWND view = c->pv.df.view;
    if (!c->dfMm || !parent || !view || !IsWindow(view) || !IsWindowVisible(view) || !c->pvActive || !c->pvDiffMode ||
        !c->mmActive || c->mmW <= 0) {
        DfMmHide(c);
        return;
    }
    RECT vc;
    GetClientRect(view, &vc);
    if (vc.right < c->mmW * 2 || vc.bottom <= 0) {
        DfMmHide(c);
        return;
    }
    POINT tl{vc.right - c->mmW, vc.top};
    POINT br{vc.right, vc.bottom};
    MapWindowPoints(view, parent, &tl, 1);
    MapWindowPoints(view, parent, &br, 1);
    RECT want = {tl.x, tl.y, br.x, br.y};
    if (IsWindowVisible(c->dfMm) && EqualRect(&want, &c->dfMmPlacement)) return;
    c->dfMmPlacement = want;
    SetWindowPos(c->dfMm, HWND_TOP, want.left, want.top, want.right - want.left, want.bottom - want.top,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(c->dfMm, nullptr, FALSE);
}

// Status Bar
// [keep] Hooks on DesktopWindowXamlSource Content/SiteBridge find the status bar and scrollbar islands; they run on the window's thread, so editors queue work for g_xamlMsg.


namespace xu {

namespace mux = winrt::Microsoft::UI::Xaml;
using Source = mux::Hosting::DesktopWindowXamlSource;
using Part = std::pair<std::wstring, int>;
using Item = std::vector<Part>;

struct Island {
    winrt::weak_ref<Source> src;
    HWND top = nullptr;
    int kind = 0;
};

struct BarMargin {
    winrt::weak_ref<mux::Controls::Primitives::ScrollBar> bar;
    mux::Thickness orig{};
};

struct BarPad {
    int left = 0, right = 0;
};

struct Status {
    bool want = false, dark = false;
    int show = kSbAll;
    std::vector<Item> left, right;
    std::wstring key, lkey;
    LONG width = 0;
};

struct HiddenItem {
    winrt::weak_ref<mux::FrameworkElement> fe;
    mux::Visibility orig = mux::Visibility::Visible;
};

struct SbCol {
    mux::Controls::ColumnDefinition cd{nullptr};
    mux::GridLength orig{};
    double min = 0;
};

struct Win {
    // [keep] requested by editor threads, under g_mu
    Status req;
    ULONGLONG reqAt = 0;
    std::unordered_map<HWND, BarPad> barDip;
    bool posted = false;
    ULONGLONG menuAt = 0;
    // [keep] the window's thread only
    mux::Controls::TextBlock tb{nullptr};
    mux::Controls::TextBlock tl{nullptr};
    std::wstring key;
    std::wstring lkey;
    bool shown = false;
    bool lshown = false;
    double lx = -1;
    int show = kSbAll;
    std::vector<HiddenItem> hidden;
    std::vector<SbCol> cols;
    ULONGLONG retryAt = 0, fitAt = 0, layoutAt = 0;
    LONG fitW = -1;
    std::unordered_map<HWND, BarMargin> bars;
};

std::mutex g_mu;
std::unordered_map<void*, HWND> g_seen;  // [keep] source -> top-level window
std::unordered_map<HWND, Island> g_islands;  // [keep] by island window
// [keep] by top-level window; strong XAML refs, so never destroyed at exit (DropWindow releases them, Shutdown resets it)
[[clang::no_destroy]] std::optional<std::unordered_map<HWND, Win>> g_wins{std::in_place};
std::atomic<int> g_hookState{0};  // [keep] 0 not tried, 1 hooked, 2 failed, 3 hooking

using GetPtr_t = HRESULT(STDMETHODCALLTYPE*)(void*, void**);
GetPtr_t g_getContentOrig = nullptr;
GetPtr_t g_getBridgeOrig = nullptr;

void Note(void* self) {
    static thread_local bool busy = false;
    if (busy || g_unloading.load()) return;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        if (g_seen.count(self)) return;
    }
    busy = true;
    try {
        Source src{nullptr};
        winrt::copy_from_abi(src, self);
        auto bridge = src.SiteBridge();
        mux::UIElement content{nullptr};
        if (bridge) content = src.Content();
        if (content) {
            HWND h = (HWND)(uintptr_t)bridge.WindowId().Value;
            HWND top = GetAncestor(h, GA_ROOT);
            auto cls = winrt::get_class_name(content);
            int kind = 0;
            if (cls == L"NotepadXamlUI.StatusBar") kind = 1;
            else if (cls == L"NotepadXamlUI.MainMenuBar") kind = 2;
            bool keep = kind == 1 || kind == 2 || cls == L"NotepadXamlUI.ScrollBar";
            auto weak = keep ? winrt::make_weak(src) : winrt::weak_ref<Source>{};
            std::lock_guard<std::mutex> lk(g_mu);
            g_seen[self] = top;
            if (keep) g_islands[h] = {std::move(weak), top, kind};
            if (kind == 2 && g_xamlMsg) PostMessageW(top, g_xamlMsg, 0, 0);
        }
    } catch (...) {
    }
    busy = false;
}

HRESULT STDMETHODCALLTYPE GetContentHook(void* self, void** out) {
    HRESULT hr = g_getContentOrig(self, out);
    Note(self);
    return hr;
}

HRESULT STDMETHODCALLTYPE GetBridgeHook(void* self, void** out) {
    HRESULT hr = g_getBridgeOrig(self, out);
    Note(self);
    return hr;
}

bool EnsureHooks(HWND top) {
    int st = g_hookState.load();
    if (st || g_unloading.load()) return st == 1;
    // [keep] Notepad has set up XAML on this thread once the window has island windows
    HWND island = FindWindowExW(top, nullptr, L"Microsoft.UI.Content.DesktopChildSiteBridge", nullptr);
    if (!island || GetWindowThreadProcessId(island, nullptr) != GetCurrentThreadId()) return false;
    if (!g_hookState.compare_exchange_strong(st, 3)) return st == 1;
    int result = 2;
    try {
        // [keep] vtable slots of IDesktopWindowXamlSource: 6 get_Content, 11 get_SiteBridge
        Source src;
        void** vt = *(void***)winrt::get_abi(src);
        void* getContent = vt[6];
        void* getBridge = vt[11];
        src.Close();
        if (Wh_SetFunctionHook(getContent, (void*)GetContentHook, (void**)&g_getContentOrig) &&
            Wh_SetFunctionHook(getBridge, (void*)GetBridgeHook, (void**)&g_getBridgeOrig)) {
            Wh_ApplyHookOperations();
            result = 1;
        }
    } catch (...) {
    }
    g_hookState = result;
    if (result != 1) Wh_Log(L"Could not hook DesktopWindowXamlSource");
    return result == 1;
}

// [keep] under g_mu
void Post(HWND top, Win& w) {
    if (w.posted || !g_xamlMsg || g_unloading.load()) return;
    w.posted = PostMessageW(top, g_xamlMsg, 0, 0) != FALSE;
}

void RequestStatus(HWND top, Status s, ULONGLONG now) {
    std::lock_guard<std::mutex> lk(g_mu);
    auto it = g_wins->find(top);
    if (it == g_wins->end()) {
        if (!s.want && s.right.empty() && s.left.empty() && s.show == kSbAll) return;
        it = g_wins->try_emplace(top).first;
    }
    Win& w = it->second;
    // [keep] while shown, the window rechecks the fit every 1.5 s
    const bool quiet = !s.want && s.right.empty() && s.left.empty();
    if (w.req.want == s.want && w.req.show == s.show && w.req.key == s.key && w.req.lkey == s.lkey &&
        (quiet ? (s.show == kSbAll || now - w.reqAt < 1500)
               : (s.width == w.req.width && now - w.reqAt < 1500)))
        return;
    w.req = std::move(s);
    w.reqAt = now;
    Post(top, w);
}

void RequestMenu(HWND top, ULONGLONG now) {
    std::lock_guard<std::mutex> lk(g_mu);
    auto it = g_wins->find(top);
    if (it == g_wins->end()) it = g_wins->try_emplace(top).first;
    Win& w = it->second;
    if (now < w.menuAt) return;
    w.menuAt = now + 3000;
    Post(top, w);
}

void RequestMenuLayout(HWND top) {
    RECT cr{};
    if (!GetClientRect(top, &cr)) return;
    std::lock_guard<std::mutex> lk(g_mu);
    for (auto i = g_seen.begin(); i != g_seen.end();)
        i = i->second == top ? g_seen.erase(i) : std::next(i);
    PostMessageW(top, WM_SIZE, IsZoomed(top) ? SIZE_MAXIMIZED : SIZE_RESTORED, MAKELPARAM(cr.right, cr.bottom));
}

void RequestBarMargin(HWND island, int leftDip, int rightDip) {
    HWND top = GetAncestor(island, GA_ROOT);
    if (!top) return;
    std::lock_guard<std::mutex> lk(g_mu);
    auto it = g_wins->find(top);
    if (it == g_wins->end()) {
        if (leftDip <= 0 && rightDip <= 0) return;
        it = g_wins->try_emplace(top).first;
    }
    it->second.barDip[island] = {leftDip, rightDip};
    Post(top, it->second);
}

// [keep] WM_SIZE makes Notepad report its islands to the hooks again; the sync posted after it retries
void RequestLayout(Win& w, HWND top, ULONGLONG now) {
    if (now < w.layoutAt || IsIconic(top)) return;
    w.layoutAt = now + 3000;
    RECT cr{};
    if (!GetClientRect(top, &cr)) return;
    std::lock_guard<std::mutex> lk(g_mu);
    for (auto i = g_seen.begin(); i != g_seen.end();) i = i->second == top ? g_seen.erase(i) : std::next(i);
    PostMessageW(top, WM_SIZE, IsZoomed(top) ? SIZE_MAXIMIZED : SIZE_RESTORED, MAKELPARAM(cr.right, cr.bottom));
    Post(top, w);
}

std::vector<HWND> IslandWindows(HWND top, int kind) {
    std::vector<HWND> out;
    std::lock_guard<std::mutex> lk(g_mu);
    for (auto& kv : g_islands)
        if (kv.second.top == top && kv.second.kind == kind && IsWindow(kv.first)) out.push_back(kv.first);
    return out;
}

mux::UIElement IslandRoot(HWND top, HWND island, int kind) {
    Source src{nullptr};
    {
        std::lock_guard<std::mutex> lk(g_mu);
        for (auto& kv : g_islands) {
            if (kv.second.top != top || kv.second.kind != kind) continue;
            if (island && kv.first != island) continue;
            if (!IsWindow(kv.first)) continue;
            src = kv.second.src.get();
            if (src) break;
        }
    }
    if (!src) return nullptr;
    return src.Content();
}

mux::FrameworkElement FindNamed(const mux::DependencyObject& root, const wchar_t* name, int maxDepth) {
    std::vector<mux::DependencyObject> level{root};
    for (int depth = 0; depth <= maxDepth && !level.empty(); depth++) {
        std::vector<mux::DependencyObject> next;
        for (const auto& e : level) {
            auto fe = e.try_as<mux::FrameworkElement>();
            if (fe && fe.Name() == name) return fe;
            int n = mux::Media::VisualTreeHelper::GetChildrenCount(e);
            for (int i = 0; i < n; i++) next.push_back(mux::Media::VisualTreeHelper::GetChild(e, i));
        }
        level = std::move(next);
    }
    return nullptr;
}

winrt::Windows::UI::Color RoleColor(int role, bool dark) {
    static const COLORREF darkC[4] = {RGB(0xE5, 0xB8, 0x4B), RGB(0x5F, 0xD0, 0x7A), RGB(0xFF, 0x7B, 0x72),
                                       RGB(0x3D, 0x3D, 0x3D)};
    static const COLORREF lightC[4] = {RGB(0xA0, 0x6A, 0x00), RGB(0x1A, 0x7F, 0x37), RGB(0xCF, 0x22, 0x2E),
                                        RGB(0xEA, 0xEA, 0xEA)};
    COLORREF c = (dark ? darkC : lightC)[role < 0 || role > 3 ? 0 : role];
    return {0xFF, GetRValue(c), GetGValue(c), GetBValue(c)};
}

double TextWidth(const std::wstring& text) {
    HDC dc = GetDC(nullptr);
    HFONT f = CreateFontW(-12, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_TT_PRECIS,
                          CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                          L"Segoe UI Variable Text");
    HGDIOBJ old = SelectObject(dc, f);
    SIZE sz{};
    GetTextExtentPoint32W(dc, text.c_str(), (int)text.size(), &sz);
    SelectObject(dc, old);
    DeleteObject(f);
    ReleaseDC(nullptr, dc);
    return (double)sz.cx;
}

double FormattingW(const mux::Controls::Grid& grid) {
    auto fi = FindNamed(grid, L"FormattingItem", 1);
    if (fi && fi.Visibility() == mux::Visibility::Visible) return fi.ActualWidth();
    return 0;
}

bool Fits(const mux::Controls::Grid& grid, double textW) {
    const double need = textW + 8 + 12;
    const double formatting = FormattingW(grid);
    auto cols = grid.ColumnDefinitions();
    if (cols.Size() >= 7)
        return cols.GetAt(4).ActualWidth() + cols.GetAt(5).ActualWidth() + cols.GetAt(6).ActualWidth() - formatting >=
               need;
    return (grid.ActualWidth() - 868) + (200 - formatting) >= need;
}

void SetShown(Win& w, bool show) {
    if (!w.tb || w.shown == show) return;
    w.tb.Visibility(show ? mux::Visibility::Visible : mux::Visibility::Collapsed);
    w.shown = show;
}

void SetShownLeft(Win& w, bool show) {
    if (!w.tl || w.lshown == show) return;
    w.tl.Visibility(show ? mux::Visibility::Visible : mux::Visibility::Collapsed);
    w.lshown = show;
}

void Detach(mux::Controls::TextBlock& tb) {
    if (!tb) return;
    try {
        if (auto panel = mux::Media::VisualTreeHelper::GetParent(tb).try_as<mux::Controls::Panel>()) {
            uint32_t i = 0;
            if (panel.Children().IndexOf(tb, i)) panel.Children().RemoveAt(i);
        }
    } catch (...) {
    }
    tb = nullptr;
}

void Remove(Win& w) {
    if (w.tb) {
        Detach(w.tb);
        w.shown = false;
        w.key.clear();
    }
    if (w.tl) {
        Detach(w.tl);
        w.lshown = false;
        w.lkey.clear();
        w.lx = -1;
    }
}

bool NameHas(const std::wstring& name, const wchar_t* part) {
    const size_t n = wcslen(part);
    if (!n || name.size() < n) return false;
    for (size_t i = 0; i + n <= name.size(); i++) {
        size_t k = 0;
        while (k < n && towlower(name[i + k]) == towlower(part[k])) k++;
        if (k == n) return true;
    }
    return false;
}

int SbItemBit(const std::wstring& name) {
    static const struct {
        const wchar_t* key;
        int bit;
    } keys[] = {
        {L"LineColumn", kSbLineColumn},   {L"LineCol", kSbLineColumn},    {L"LnCol", kSbLineColumn},
        {L"Column", kSbLineColumn},       {L"Cursor", kSbLineColumn},     {L"Position", kSbLineColumn},
        {L"LineNumber", kSbLineColumn},   {L"Character", kSbCharacters},  {L"Char", kSbCharacters},
        {L"Selection", kSbCharacters},    {L"Formatting", kSbFormatting},
        {L"Zoom", kSbZoom},               {L"LineEnding", kSbEol},        {L"EndOfLine", kSbEol},
        {L"Eol", kSbEol},                 {L"NewLine", kSbEol},           {L"LineBreak", kSbEol},
        {L"Encoding", kSbEncoding},
    };
    for (const auto& k : keys)
        if (NameHas(name, k.key)) return k.bit;
    return 0;
}

bool SbText(const mux::DependencyObject& root) {
    std::vector<mux::DependencyObject> level{root};
    for (int depth = 0; depth < 3 && !level.empty(); depth++) {
        std::vector<mux::DependencyObject> next;
        for (const auto& e : level) {
            if (auto tb = e.try_as<mux::Controls::TextBlock>())
                if (!tb.Text().empty()) return true;
            int n = mux::Media::VisualTreeHelper::GetChildrenCount(e);
            for (int i = 0; i < n; i++) next.push_back(mux::Media::VisualTreeHelper::GetChild(e, i));
        }
        level = std::move(next);
    }
    return false;
}

bool SbSeparator(const mux::FrameworkElement& fe) {
    const std::wstring name = fe.Name().c_str();
    if (NameHas(name, L"Separator") || NameHas(name, L"Divider")) return true;
    return false;
}

void RestoreHidden(Win& w) {
    for (auto& r : w.hidden) {
        try {
            if (auto fe = r.fe.get()) fe.Visibility(r.orig);
        } catch (...) {
        }
    }
    w.hidden.clear();
    for (auto& c : w.cols) {
        try {
            c.cd.MinWidth(c.min);
            c.cd.Width(c.orig);
        } catch (...) {
        }
    }
    w.cols.clear();
    w.show = kSbAll;
}

void HideLeadingSeparator(Win& win, const mux::UIElement& item) {
    auto root = item.try_as<mux::FrameworkElement>();
    if (!root) return;
    std::vector<mux::DependencyObject> level{root};
    for (int depth = 0; depth < 3 && !level.empty(); depth++) {
        std::vector<mux::DependencyObject> next;
        for (const auto& e : level) {
            auto fe = e.try_as<mux::FrameworkElement>();
            if (fe && fe != root && !SbText(e)) {
                const double w = fe.ActualWidth(), h = fe.ActualHeight();
                if ((w > 0 && w <= 6 && h > 10) || SbSeparator(fe)) {
                    if (fe.Visibility() != mux::Visibility::Collapsed) {
                        win.hidden.push_back({winrt::make_weak(fe), fe.Visibility()});
                        fe.Visibility(mux::Visibility::Collapsed);
                    }
                    return;
                }
            }
            const int n = mux::Media::VisualTreeHelper::GetChildrenCount(e);
            for (int k = 0; k < n; k++) next.push_back(mux::Media::VisualTreeHelper::GetChild(e, k));
        }
        level = std::move(next);
    }
}

void ApplyHide(Win& w, const mux::Controls::Grid& grid, int show) {
    bool alive = true;
    for (auto& r : w.hidden) {
        auto fe = r.fe.get();
        if (!fe || fe.Visibility() != mux::Visibility::Collapsed) alive = false;
    }
    if (show == w.show && alive) {
        bool zero = true;
        for (auto& c : w.cols) {
            if (!c.cd) continue;
            if (c.cd.Width().Value > 0.001 || c.cd.MinWidth() > 0.001) zero = false;
        }
        if (zero) return;
    }
    RestoreHidden(w);
    if (show == kSbAll) return;
    std::vector<mux::UIElement> kids;
    auto children = grid.Children();
    for (uint32_t i = 0; i < children.Size(); i++) kids.push_back(children.GetAt(i));
    std::vector<int> bits(kids.size(), 0);
    std::vector<bool> sep(kids.size(), false), txt(kids.size(), false);
    for (size_t i = 0; i < kids.size(); i++) {
        auto fe = kids[i].try_as<mux::FrameworkElement>();
        if (!fe) continue;
        std::wstring name = fe.Name().c_str();
        if (name == L"WindhawkDiffStatus") continue;
        bits[i] = SbItemBit(name);
        if (bits[i]) continue;
        txt[i] = SbText(kids[i]);
        const double w = fe.ActualWidth(), h = fe.ActualHeight();
        if (!txt[i] && w > 0 && w <= 6 && h > 10)
            sep[i] = true;
        else
            sep[i] = SbSeparator(fe);
    }
    std::vector<bool> hide(kids.size(), false);
    for (size_t i = 0; i < kids.size(); i++) hide[i] = (bits[i] & ~show) != 0;
    for (size_t i = 0; i < kids.size(); i++) {
        if (!sep[i]) continue;
        bool adjacent = false;
        for (size_t j = i; j-- > 0;)
            if (bits[j]) {
                adjacent = hide[j];
                break;
            }
        if (!adjacent)
            for (size_t j = i + 1; j < kids.size(); j++)
                if (bits[j]) {
                    adjacent = hide[j];
                    break;
                }
        if (adjacent) hide[i] = true;
    }
    for (size_t i = 0; i < kids.size(); i++) {
        if (!bits[i] || hide[i]) continue;
        bool first = true, gone = false;
        for (size_t j = 0; j < i; j++) {
            if (!bits[j]) continue;
            if (hide[j]) {
                gone = true;
                continue;
            }
            first = false;
            break;
        }
        if (first && gone) HideLeadingSeparator(w, kids[i]);
    }
    auto defs = grid.ColumnDefinitions();
    const int nc = (int)defs.Size();
    std::vector<bool> busy(nc, false);
    for (size_t i = 0; i < kids.size(); i++) {
        if (hide[i]) continue;
        auto fe = kids[i].try_as<mux::FrameworkElement>();
        if (!fe || fe.Visibility() != mux::Visibility::Visible) continue;
        if (!bits[i] && !sep[i] && !txt[i] && fe.Name() != L"WindhawkDiffStatus") continue;
        const int c = mux::Controls::Grid::GetColumn(fe);
        const int s = mux::Controls::Grid::GetColumnSpan(fe);
        for (int k = c; k < c + s && k < nc; k++)
            if (k >= 0) busy[k] = true;
    }
    for (int k = 4; k <= 6 && k < nc; k++) busy[k] = true;
    std::vector<bool> zeroed(nc, false);
    for (size_t i = 0; i < kids.size(); i++) {
        if (!hide[i]) continue;
        auto fe = kids[i].try_as<mux::FrameworkElement>();
        if (!fe) continue;
        if (fe.Visibility() != mux::Visibility::Collapsed) {
            w.hidden.push_back({winrt::make_weak(fe), fe.Visibility()});
            fe.Visibility(mux::Visibility::Collapsed);
        }
        const int c = mux::Controls::Grid::GetColumn(fe);
        const int s = mux::Controls::Grid::GetColumnSpan(fe);
        for (int k = c; k < c + s && k < nc; k++) {
            if (k < 0 || busy[k] || zeroed[k]) continue;
            auto cd = defs.GetAt(k);
            w.cols.push_back({cd, cd.Width(), cd.MinWidth()});
            cd.MinWidth(0);
            cd.Width(mux::GridLength(0));
            zeroed[k] = true;
        }
    }
    for (int k = 0; k < nc; k++) {
        if (busy[k] || zeroed[k]) continue;
        int left = -1;
        for (int m = k - 1; m >= 0; m--)
            if (busy[m] || zeroed[m]) {
                left = m;
                break;
            }
        if (left < 0 || !zeroed[left]) continue;
        auto cd = defs.GetAt(k);
        w.cols.push_back({cd, cd.Width(), cd.MinWidth()});
        cd.MinWidth(0);
        cd.Width(mux::GridLength(0));
        zeroed[k] = true;
    }
    w.show = show;
}

void FillItems(const mux::Controls::TextBlock& tb, const std::vector<Item>& items, size_t n, bool dark,
               bool lead = false) {
    auto inlines = tb.Inlines();
    inlines.Clear();
    if (lead && n) {
        mux::Documents::Run sep;
        sep.Text(L"\u00A0\u00A0\u00A0\u00A0|\u00A0\u00A0\u00A0\u00A0");
        sep.Foreground(mux::Media::SolidColorBrush(RoleColor(3, dark)));
        inlines.Append(sep);
    }
    for (size_t i = 0; i < n; i++) {
        if (i) {
            mux::Documents::Run sep;
            sep.Text(L"\u00A0\u00A0\u00A0\u00A0|\u00A0\u00A0\u00A0\u00A0");
            sep.Foreground(mux::Media::SolidColorBrush(RoleColor(3, dark)));
            inlines.Append(sep);
        }
        for (const auto& p : items[i]) {
            mux::Documents::Run run;
            run.Text(p.first);
            run.Foreground(mux::Media::SolidColorBrush(RoleColor(p.second, dark)));
            inlines.Append(run);
        }
    }
}

std::wstring ItemsText(const std::vector<Item>& items, size_t n) {
    std::wstring s;
    for (size_t i = 0; i < n; i++) {
        if (i) s += L"\u00A0\u00A0\u00A0\u00A0|\u00A0\u00A0\u00A0\u00A0";
        for (const auto& p : items[i]) s += p.first;
    }
    return s;
}

double BandLeft(const mux::Controls::Grid& grid) {
    auto cols = grid.ColumnDefinitions();
    double left = 0;
    for (int i = 0; i < 4 && i < (int)cols.Size(); i++) left += cols.GetAt(i).ActualWidth();
    return left;
}

double LeftAvail(const mux::Controls::Grid& grid, double rightW) {
    auto cols = grid.ColumnDefinitions();
    if (cols.Size() < 7) return 0;
    const double star =
        cols.GetAt(4).ActualWidth() + cols.GetAt(5).ActualWidth() + cols.GetAt(6).ActualWidth();
    return star - FormattingW(grid) - rightW - 32;
}

void ApplyStatus(Win& w, HWND top, const Status& s, ULONGLONG now) {
    if (s.right.empty() && s.left.empty() && s.show == kSbAll && w.show == kSbAll) {
        SetShown(w, false);
        SetShownLeft(w, false);
        w.fitAt = 0;
        return;
    }
    if (!EnsureHooks(top)) return;
    auto root = IslandRoot(top, nullptr, 1);
    if (!root) {
        RequestLayout(w, top, now);
        return;
    }
    // [keep] NotepadXamlUI.StatusBar > Grid > Grid#RootGrid
    mux::Controls::Grid grid{nullptr};
    if (auto found = FindNamed(root, L"RootGrid", 2)) grid = found.try_as<mux::Controls::Grid>();
    if (!grid) return;
    ApplyHide(w, grid, s.show);
    if (w.tb && mux::Media::VisualTreeHelper::GetParent(w.tb) != grid) {
        w.tb = nullptr;
        w.shown = false;
        w.key.clear();
    }
    if (w.tl && mux::Media::VisualTreeHelper::GetParent(w.tl) != grid) {
        w.tl = nullptr;
        w.lshown = false;
        w.lkey.clear();
        w.lx = -1;
    }
    const double fmtW = FormattingW(grid);
    const bool leadSep = fmtW > 0 || BandLeft(grid) > 0.5;
    double rightW = 0;
    if (s.right.empty()) {
        SetShown(w, false);
        w.fitAt = 0;
    } else {
        if (!w.tb) {
            if (now < w.retryAt) return;
            w.retryAt = now + 3000;
            mux::Controls::TextBlock tb;
            tb.Name(L"WindhawkDiffStatus");
            mux::Controls::Grid::SetColumn(tb, 4);
            mux::Controls::Grid::SetColumnSpan(tb, 3);
            tb.HorizontalAlignment(mux::HorizontalAlignment::Right);
            tb.VerticalAlignment(mux::VerticalAlignment::Center);
            tb.Margin({0, 0, 8, 0});
            tb.IsHitTestVisible(false);
            tb.FontSize(12);
            grid.Children().Append(tb);
            w.tb = tb;
            w.shown = true;
        }
        if (s.key != w.key) {
            FillItems(w.tb, s.right, s.right.size(), s.dark);
            w.key = s.key;
        }
        w.fitAt = now;
        w.fitW = s.width;
        rightW = TextWidth(ItemsText(s.right, s.right.size()));
        SetShown(w, Fits(grid, rightW));
        if (!w.shown) rightW = 0;
    }
    if (s.left.empty()) {
        SetShownLeft(w, false);
        return;
    }
    if (!w.tl) {
        mux::Controls::TextBlock tl;
        tl.Name(L"WindhawkProStatus");
        mux::Controls::Grid::SetColumn(tl, 4);
        mux::Controls::Grid::SetColumnSpan(tl, 3);
        tl.HorizontalAlignment(mux::HorizontalAlignment::Left);
        tl.VerticalAlignment(mux::VerticalAlignment::Center);
        tl.Margin({fmtW + 12, 0, 0, 0});
        tl.IsHitTestVisible(false);
        tl.FontSize(12);
        grid.Children().Append(tl);
        w.tl = tl;
        w.lshown = true;
        w.lx = fmtW + 12;
    }
    const double lx = fmtW + 12;
    if (lx != w.lx) {
        w.tl.Margin({lx, 0, 0, 0});
        w.lx = lx;
    }
    const double avail = LeftAvail(grid, rightW);
    const double leadW = leadSep ? TextWidth(L"\u00A0\u00A0\u00A0\u00A0|\u00A0\u00A0\u00A0\u00A0") : 0;
    size_t n = s.left.size();
    while (n > 0 && (avail <= 0 || TextWidth(ItemsText(s.left, n)) + leadW > avail)) n--;
    if (n == 0) {
        SetShownLeft(w, false);
        return;
    }
    const std::wstring key =
        ItemsText(s.left, n) + (leadSep ? L"|s" : L"|n") + (s.dark ? L"|d" : L"|l");
    if (key != w.lkey) {
        FillItems(w.tl, s.left, n, s.dark, leadSep);
        w.lkey = key;
    }
    SetShownLeft(w, true);
}

// [keep] end margins of the horizontal scrollbar in `island`; both 0 restore the original. False while not reachable
bool ApplyBarMargin(Win& w, HWND top, HWND island, BarPad pad, ULONGLONG now) {
    auto it = w.bars.find(island);
    if (pad.left <= 0 && pad.right <= 0) {
        if (it == w.bars.end()) return true;
        if (auto bar = it->second.bar.get()) bar.Margin(it->second.orig);
        w.bars.erase(it);
        return true;
    }
    if (!EnsureHooks(top)) return false;
    mux::Controls::Primitives::ScrollBar bar{nullptr};
    if (it != w.bars.end()) bar = it->second.bar.get();
    if (!bar) {
        auto root = IslandRoot(top, island, 0);
        if (!root) {
            RequestLayout(w, top, now);
            return false;
        }
        if (auto fe = FindNamed(root, L"HorizontalScrollBar", 6))
            bar = fe.try_as<mux::Controls::Primitives::ScrollBar>();
        if (!bar) return false;
        if (it == w.bars.end())
            w.bars[island] = {winrt::make_weak(bar), bar.Margin()};
        else
            it->second.bar = winrt::make_weak(bar);
    }
    bar.Margin({(double)pad.left, 0, (double)pad.right, 0});
    return true;
}

// [keep] runs on the window's thread for g_xamlMsg
void Sync(HWND top) {
    Win* wp = nullptr;
    Status s;
    std::unordered_map<HWND, BarPad> dips;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        auto it = g_wins->find(top);
        if (it == g_wins->end()) return;
        wp = &it->second;
        wp->posted = false;
        s = wp->req;
        dips.swap(wp->barDip);
    }
    Win& w = *wp;
    ULONGLONG now = GetTickCount64();
    for (auto& kv : dips) {
        bool ok = false;
        try {
            ok = ApplyBarMargin(w, top, kv.first, kv.second, now);
        } catch (...) {
        }
        if (ok) continue;
        std::lock_guard<std::mutex> lk(g_mu);
        w.barDip.try_emplace(kv.first, kv.second);
    }
    try {
        ApplyStatus(w, top, s, now);
    } catch (...) {
        Wh_Log(L"Unsaved Changes status text: %08X", (unsigned)winrt::to_hresult().value);
    }
}

// [keep] forgets a window's islands; with `restore`, also takes the status text and scrollbar margins back out
void DropWindow(HWND top, bool restore) {
    Win w;
    bool found = false;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        auto it = g_wins->find(top);
        if (it != g_wins->end()) {
            w = std::move(it->second);
            g_wins->erase(it);
            found = true;
        }
        for (auto i = g_islands.begin(); i != g_islands.end();) i = i->second.top == top ? g_islands.erase(i) : std::next(i);
        for (auto i = g_seen.begin(); i != g_seen.end();) i = i->second == top ? g_seen.erase(i) : std::next(i);
    }
    if (!found || !restore) return;
    Remove(w);
    RestoreHidden(w);
    for (auto& kv : w.bars) {
        try {
            if (auto bar = kv.second.bar.get()) bar.Margin(kv.second.orig);
        } catch (...) {
        }
    }
}

void Shutdown() {
    std::vector<HWND> tops;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        for (auto& kv : *g_wins) tops.push_back(kv.first);
    }
    for (HWND top : tops)
        if (IsWindow(top)) RunFromWindowThread(top, [](void* p) { DropWindow((HWND)p, true); }, top);
    std::lock_guard<std::mutex> lk(g_mu);
    g_wins.reset();
    g_islands.clear();
    g_seen.clear();
}

}

static void SetActivity(EditorCtx* c, const WCHAR* label, int n) {
    c->actText =
        std::wstring(label) + L": " + std::to_wstring(n) + (n == 1 ? L" character" : L" characters");
    c->actUntil = GetTickCount64() + 4000;
}

static void SetActivitySaved(EditorCtx* c) {
    c->actText = L"Saved";
    c->actUntil = GetTickCount64() + 4000;
}

static std::wstring SelText(EditorCtx* c, DWORD a, DWORD b) {
    if (b <= a) return {};
    const int la = (int)SendMessageW(c->edit, EM_LINEFROMCHAR, (WPARAM)a, 0);
    const int lb0 = (int)SendMessageW(c->edit, EM_LINEFROMCHAR, (WPARAM)b, 0);
    const int start = (int)SendMessageW(c->edit, EM_LINEINDEX, (WPARAM)b, 0);
    int lb = lb0;
    if (lb > la && start >= 0 && start == (int)b) lb--;
    const unsigned chars = (unsigned)(b - a);
    std::wstring t;
    if (lb > la) t = std::to_wstring(lb - la + 1) + L" lines, ";
    t += std::to_wstring(chars) + (chars == 1 ? L" character selected" : L" characters selected");
    return t;
}

static std::wstring MatchText(EditorCtx* c) {
    DWORD a = 0, b = 0;
    SendMessageW(c->edit, EM_GETSEL, (WPARAM)&a, (LPARAM)&b);
    if (b <= a || b - a > 200) {
        c->matchText.clear();
        return {};
    }
    if (a == c->matchS && b == c->matchE && c->docRev == c->matchRev) return c->matchText;
    c->matchS = a;
    c->matchE = b;
    c->matchRev = c->docRev;
    c->matchText.clear();
    if (!c->docOk || c->docText.empty()) return {};
    TEXTRANGEW tr{};
    tr.chrg.cpMin = (LONG)a;
    tr.chrg.cpMax = (LONG)b;
    std::wstring needle((size_t)(b - a) + 1, 0);
    tr.lpstrText = needle.data();
    SendMessageW(c->edit, EM_GETTEXTRANGE, 0, (LPARAM)&tr);
    needle.resize(wcslen(needle.c_str()));
    if (needle.empty() || needle.find_first_of(L"\r\n") != std::wstring::npos) return {};
    const std::wstring& hay = c->docText;
    int n = 0, at = 0;
    size_t i = 0;
    while (i + needle.size() <= hay.size() && n < 9999) {
        size_t k = 0;
        while (k < needle.size() && towlower(hay[i + k]) == towlower(needle[k])) k++;
        if (k == needle.size()) {
            n++;
            if (i == (size_t)a) at = n;
            i += needle.size();
        } else {
            i++;
        }
    }
    if (n == 0) return {};
    if (n == 1) {
        c->matchText = L"1 match";
        return c->matchText;
    }
    c->matchText = (at > 0 ? std::to_wstring(at) + L" of " : L"") + std::to_wstring(n) + L" matches";
    return c->matchText;
}

static std::wstring IndentText(EditorCtx* c) {
    const std::wstring& t = c->docText;
    if (t.empty()) return {};
    bool tab = false;
    std::unordered_map<int, int> counts;
    size_t i = 0;
    int lines = 0;
    LONG tabLine = -1, refLine = -1;
    while (i < t.size() && lines < 5000) {
        if (t[i] == L'\t' && tabLine < 0) tabLine = lines;
        if (refLine < 0 && i + 1 < t.size() && t[i] != L'\t' && t[i + 1] != L'\t' && t[i] != L'\r' &&
            t[i + 1] != L'\r' && t[i] != L'\n' && t[i + 1] != L'\n')
            refLine = lines;
        size_t j = i;
        int sp = 0;
        while (j < t.size() && (t[j] == L' ' || t[j] == L'\t')) {
            if (t[j] == L'\t')
                tab = true;
            else
                sp++;
            j++;
        }
        if (j < t.size() && t[j] != L'\r' && t[j] != L'\n' && sp > 0) counts[sp]++;
        size_t e = t.find_first_of(L"\r\n", j);
        if (e == std::wstring::npos) break;
        i = e + 1;
        lines++;
    }
    int step = 0;
    for (const auto& kv : counts) {
        int a = step, b = kv.first;
        while (b) {
            const int r = a % b;
            a = b;
            b = r;
        }
        step = a;
    }
    if (step <= 1) {
        step = 0;
        for (const auto& kv : counts) step = step == 0 ? kv.first : std::min(step, kv.first);
    }
    if (step > 0) return L"Spaces: " + std::to_wstring(step);
    if (!tab) return {};
    int cols = 4;
    int tabPx = 0, colPx = 0;
    if (tabLine >= 0 && refLine >= 0) {
        const LONG ti = (LONG)SendMessageW(c->edit, EM_LINEINDEX, tabLine, 0);
        const LONG ri = (LONG)SendMessageW(c->edit, EM_LINEINDEX, refLine, 0);
        POINT a{}, b{}, p{}, q{};
        if (ti >= 0 && ri >= 0 && PosFromChar(c->edit, ti, &a) && PosFromChar(c->edit, ti + 1, &b) &&
            PosFromChar(c->edit, ri, &p) && PosFromChar(c->edit, ri + 1, &q)) {
            tabPx = b.x - a.x;
            colPx = q.x - p.x;
            if (tabPx > 0 && colPx > 0)
                cols = std::max(1, std::min(16, (int)std::lround((double)tabPx / (double)colPx)));
        }
    }
    return L"Tab Size: " + std::to_wstring(cols);
}

static std::wstring LangText(HWND edit, int lang) {
    static const WCHAR* const kNames[] = {L"C/C++", L"Java", L"C#", L"JavaScript", L"TypeScript",
                                          L"Python", L"JSON", L"XML", L"CSS"};
    if (lang >= 0 && (size_t)lang < sizeof(kNames) / sizeof(kNames[0])) return kNames[lang];
    std::wstring t = DocName(edit);
    if (TitleIsFirstLine(edit, t)) return L"Plain Text";
    size_t dot = t.rfind(L'.');
    std::wstring ext = dot == std::wstring::npos ? std::wstring() : t.substr(dot + 1);
    for (auto& ch : ext) ch = (WCHAR)towlower(ch);
    if (ext.empty() || ext == L"txt" || ext == L"log") return L"Plain Text";
    if (ext == L"md" || ext == L"markdown" || ext == L"mdown") return L"Markdown";
    if (ext == L"csv") return L"CSV";
    if (ext == L"tsv") return L"TSV";
    if (ext == L"ini" || ext == L"inf") return L"INI";
    if (ext == L"rtf") return L"RTF";
    for (auto& ch : ext) ch = (WCHAR)towupper(ch);
    return ext;
}

static void XamlStatusTick(EditorCtx* c, ULONGLONG now) {
    if (!IsWindowVisible(c->edit) || !IsStatusOwner(c)) return;
    if (GetTickCount64() - c->sizeTick < 150) return;
    HWND top = GetAncestor(c->edit, GA_ROOT);
    if (!top) return;
    auto* mtop = (TopCtx*)GetPropW(top, kPropTop);
    if (!mtop || !mtop->menu) xu::RequestMenu(top, now);
    DWORD selA = 0, selB = 0;
    SendMessageW(c->edit, EM_GETSEL, (WPARAM)&selA, (LPARAM)&selB);
    if (selA != c->selSeenS || selB != c->selSeenE) {
        c->selSeenS = selA;
        c->selSeenE = selB;
        const bool recentUndo = c->undoAt && now - c->undoAt < 1500;
        const bool progSel = now < c->selProgUntil;
        c->sbMatch = !c->selUser && !recentUndo && !progSel;
    }
    c->selUser = false;
    xu::Status s;
    s.show = g_sbShown.load();
    const int pro = g_sbPro.load();
    s.want = c->pvActive && c->pvDiffMode && !c->pv.df.msg;
    s.dark = s.want ? c->pvDark : c->dark;
    if (s.want && (s.show & kSbUnsavedChanges)) {
        const DfData& f = c->pv.df;
        xu::Item it;
        if (f.added || f.removed) {
            it.push_back({L"Unsaved changes: ", 0});
            it.push_back({L"+" + std::to_wstring(f.added), 1});
            it.push_back({L" / ", 0});
            it.push_back({L"-" + std::to_wstring(f.removed), 2});
            it.push_back({L" lines", 0});
        } else {
            it.push_back({L"No unsaved changes", 0});
        }
        s.right.push_back(std::move(it));
    }
    if ((pro & kSbProFind) && c->sbMatch) {
        std::wstring t = MatchText(c);
        if (!t.empty()) s.left.push_back({{t, 0}});
    }
    {
        const bool dirty = DocDirty(c);
        if (!dirty) {
            const bool transition = c->wasDirty;
            const bool wasUndo = c->undoAt && now - c->undoAt < 1500;
            const LONG len = c->liveLen;
            const bool lenMatch = c->cleanKnown && len == c->cleanLen;
            const bool bigDefer = len > 200000 && (c->inMsg || now - c->synChangeTick < 300);
            if (len > 200000 && !c->cleanKnown && !transition) {
                c->cleanHash = 0;
                c->cleanLen = len;
                c->cleanKnown = true;
            }
            if ((transition || !c->cleanKnown || len != c->cleanLen) && !bigDefer &&
                !(len > 200000 && wasUndo && lenMatch)) {
                std::wstring text;
                if (ReadDocText(c, len, text, true)) {
                    const uint64_t h = DocHashText(text);
                    if (transition && !wasUndo && !(lenMatch && c->cleanHash && h == c->cleanHash))
                        SetActivitySaved(c);
                    c->cleanHash = h;
                    c->cleanLen = len;
                    c->cleanKnown = true;
                } else {
                    if (transition && !wasUndo && !lenMatch) SetActivitySaved(c);
                    c->cleanHash = 0;
                    c->cleanLen = len;
                    c->cleanKnown = true;
                }
            }
        }
        c->wasDirty = dirty;
    }
    if (pro & kSbProSelection) {
        std::wstring t = SelText(c, selA, selB);
        if (!t.empty()) s.left.push_back({{t, 0}});
    }
    if ((pro & kSbProActivity) && now < c->actUntil && !c->actText.empty())
        s.left.push_back({{c->actText, 0}});
    if (pro & kSbProIndent) {
        if (c->indentRev != c->docRev) {
            c->indentRev = c->docRev;
            c->indentText = IndentText(c);
        }
        if (!c->indentText.empty()) s.right.push_back({{c->indentText, 0}});
    }
    if (pro & kSbProLanguage) {
        if (c->langTextFor != c->lang) {
            c->langTextFor = c->lang;
            c->langText = LangText(c->edit, c->lang);
        }
        if (!c->langText.empty()) s.right.push_back({{c->langText, 0}});
    }
    auto keyOf = [](const std::vector<xu::Item>& items) {
        std::wstring k;
        for (size_t i = 0; i < items.size(); i++) {
            if (i) k += L"\u00A0\u00A0\u00A0\u00A0|\u00A0\u00A0\u00A0\u00A0";
            for (const auto& p : items[i]) k += p.first;
        }
        return k;
    };
    s.key = keyOf(s.right) + (s.dark ? L"|d" : L"|l");
    s.lkey = keyOf(s.left);
    RECT tc{};
    GetClientRect(top, &tc);
    s.width = tc.right;
    xu::RequestStatus(top, std::move(s), now);
}

static void XamlStatusHide(EditorCtx* c) {
    HWND top = GetAncestor(c->edit, GA_ROOT);
    if (!top || !IsStatusOwner(c)) return;
    xu::Status s;
    s.show = g_sbShown.load();
    xu::RequestStatus(top, std::move(s), GetTickCount64());
}

static void SbBarFit(EditorCtx* c, bool split, int bound) {
    RECT r;
    if (!IsWindow(c->sbHorz) || !GetWindowRect(c->sbHorz, &r)) return;
    if (r.right <= r.left || r.bottom <= r.top) return;
    int curW = (int)(r.right - r.left);
    RECT er;
    int edW = GetWindowRect(c->edit, &er) ? (int)(er.right - er.left) : 0;
    ULONGLONG now = GetTickCount64();
    const bool barShown = IsWindowVisible(c->sbHorz) != 0;
    int dpi = (int)GetDpiForWindow(c->edit);
    if (dpi <= 0) dpi = 96;
    int leftPx = c->fdW > 0 && c->folder && IsWindowVisible(c->folder) ? c->fdW : 0;
    if (edW > 0 &&
        (!c->sbOffOk ||
         (leftPx == 0 && ((c->sbShrink == 0 && c->sbDip <= 0 && now >= c->sbSettleAt) ||
                          (barShown && curW != c->sbSetW))))) {
        c->sbOff = curW - edW;
        c->sbOffOk = true;
    }
    int fullW = c->sbOffOk && edW > 0 ? std::max(40, edW + c->sbOff) : curW;
    int natL = (int)r.left;
    if (c->sbSetL != 0 && SbNear((int)r.left, c->sbSetL)) natL -= c->sbLShift;
    int natR = natL + fullW;
    int want = 0;
    if (split) {
        want = natR - (bound + 2);
        if (want > fullW - 40 || want < 4) want = 0;
    }
    int left = natL + leftPx;
    int width = natR - want - left;
    if (width < 40) return;
    if (width >= fullW) c->sbShrink = 0;
    int dip = MulDiv(want + leftPx, 96, dpi);
    // [keep] SetWindowPos alone leaves half the scrollbar behind the pane, so the XAML Margin is needed
    bool needMargin = dip != c->sbDip || (dip > 0 && now >= c->sbAgain);
    if (!needMargin && curW == width && SbNear((int)r.left, left)) {
        c->sbShrink = want;
        return;
    }
    if (needMargin) {
        xu::RequestBarMargin(c->sbHorz, 0, dip);
        c->sbDip = dip;
        c->sbAgain = now + 3000;
        c->sbSettleAt = now + 600;
    }
    if (curW != width || !SbNear((int)r.left, left)) {
        HWND parent = GetParent(c->sbHorz);
        POINT pt = {left, r.top};
        if (parent) ScreenToClient(parent, &pt);
        c->sbSettleAt = now + 600;
        c->sbSetW = width;
        c->sbSetL = left;
        c->sbLShift = leftPx;
        UINT flags = SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING;
        if (GetWindowThreadProcessId(c->sbHorz, nullptr) != GetCurrentThreadId()) flags |= SWP_ASYNCWINDOWPOS;
        SetWindowPos(c->sbHorz, nullptr, pt.x, pt.y, width, (int)(r.bottom - r.top), flags);
    }
    c->sbShrink = want;
}

static LRESULT CALLBACK DiffProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_NCCREATE) {
        auto* cs = (CREATESTRUCTW*)lParam;
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
        return DefWindowProcW(h, msg, wParam, lParam);
    }
    auto* c = (EditorCtx*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!c) return DefWindowProcW(h, msg, wParam, lParam);
    DfData& f = c->pv.df;
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
            DfPaint(h, c);
            return 0;
        case WM_SIZE:
            DfLayout(h, c);
            InvalidateRect(h, nullptr, FALSE);
            if (c->dfMm) InvalidateRect(c->dfMm, nullptr, FALSE);
            return 0;
        case WM_VSCROLL:
        case WM_HSCROLL: {
            const bool vert = msg == WM_VSCROLL;
            SCROLLINFO si{sizeof(si)};
            si.fMask = SIF_ALL;
            GetScrollInfo(h, vert ? SB_VERT : SB_HORZ, &si);
            int pos = si.nPos;
            int line = vert ? 1 : f.charW * 4;
            switch (LOWORD(wParam)) {
                case SB_LINEUP: pos -= line; break;
                case SB_LINEDOWN: pos += line; break;
                case SB_PAGEUP: pos -= (int)si.nPage; break;
                case SB_PAGEDOWN: pos += (int)si.nPage; break;
                case SB_THUMBTRACK:
                case SB_THUMBPOSITION: pos = si.nTrackPos; break;
                case SB_TOP: pos = 0; break;
                case SB_BOTTOM: pos = INT_MAX / 2; break;
            }
            if (vert) {
                DfScrollTo(h, c, pos, f.xOff);
            } else {
                DfScrollTo(h, c, f.top, pos);
                f.xManual = true;
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (g_hScroll && (GetKeyState(VK_SHIFT) < 0)) {
                PaneWheelX(c, msg, (int)GET_WHEEL_DELTA_WPARAM(wParam));
            } else {
                f.wheel += GET_WHEEL_DELTA_WPARAM(wParam);
                int steps = f.wheel / WHEEL_DELTA;
                f.wheel -= steps * WHEEL_DELTA;
                if (steps) DfScrollTo(h, c, f.top - steps * 3, f.xOff);
            }
            return 0;
        }
        case WM_MOUSEHWHEEL: {
            if (!g_hScroll) return DefWindowProcW(h, msg, wParam, lParam);
            PaneWheelX(c, msg, (int)GET_WHEEL_DELTA_WPARAM(wParam));
            return 0;
        }
        case WM_NCDESTROY:
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            f.view = nullptr;
            break;
    }
    return DefWindowProcW(h, msg, wParam, lParam);
}

static void PreviewBuild(EditorCtx* c, int kind) {
    PvData& d = c->pv;
    PvCreateChildren(c);
    if (kind == pvHtml) {
        if (d.rich || d.list || d.tree) PvTheme(c);
        Wv2Build(c);
        return;
    }
    if (!d.rich || !d.list || !d.tree) return;
    PvFontSync(c);
    PvTheme(c);
    Wv2Show(c, false);
    const std::wstring& t = PvSource(c);
    const PvPal& pal = c->pvDark ? kPvDark : kPvLight;
    if (kind == pvMarkdown) {
        int dpi = (int)GetDpiForWindow(c->edit);
        int tw = std::max(1500, MulDiv(c->pvW - 70, 1440, dpi > 0 ? dpi : 96));
        int fs = std::max(12, (int)(c->pvFontPx * 144.0 / (dpi > 0 ? dpi : 96) + 0.5));
        g_mdOpen = &d.flip;
        PvLoadRtf(d, MarkdownToRtf(t, pal, tw, fs), pal.bg, c->pvKeep);
        g_mdOpen = nullptr;  // [keep] don't leave a pointer into this tab's state
        PvShow(d, d.rich);
    // RTF Preview
    } else if (kind == pvRtf) {
        std::string r;
        for (WCHAR ch : t) {
            if (ch < 0x80)
                r += (char)ch;
            else
                r += "\\u" + std::to_string((int)(short)ch) + "?";
        }
        size_t at = r.find_first_not_of(" \t\r\n");
        bool ok = at != std::string::npos && r.compare(at, 5, "{\\rtf") == 0;
        PvLoadRtf(d, ok ? r : std::string("{\\rtf1 This file is not a valid RTF document.}"), kPvLight.bg,
                  c->pvKeep);
        PvShow(d, d.rich);
    } else if (kind == pvDiff) {
        if (!d.df.view) return;
        DfBuild(c, t);
        DfLayout(d.df.view, c);
        PvShow(d, d.df.view);
        if (g_dfFollow.load()) DfSyncScroll(c, true);
        InvalidateRect(d.df.view, nullptr, FALSE);
    } else if (kind == pvCsv || kind == pvTsv) {
        d.rows.clear();
        ParseCsv(t, kind == pvTsv ? L'\t' : DetectDelim(t), d.rows);
        PvLoadList(d);
        PvShow(d, d.list);
    } else {
        TreeView_DeleteAllItems(d.tree);
        d.nodes.clear();
        d.roots.clear();
        if (kind == pvJson)
            ParseJson(t, d.nodes, d.roots);
        else if (kind == pvXml)
            ParseXml(t, d.nodes, d.roots);
        else
            ParseIni(t, d.nodes, d.roots);
        PvLoadTree(d);
        PvShow(d, d.tree);
    }
}

constexpr UINT kPvToggle = WM_APP + 0x1D1;

static void PvLayoutChildren(EditorCtx* c);

static LRESULT CALLBACK PreviewProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_NCCREATE) {
        auto* cs = (CREATESTRUCTW*)lParam;
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
        return DefWindowProcW(h, msg, wParam, lParam);
    }
    auto* c = (EditorCtx*)GetWindowLongPtrW(h, GWLP_USERDATA);
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            bool dark = c && c->pvDark;
            HBRUSH b = CreateSolidBrush((dark ? kPvDark : kPvLight).bg);
            FillRect(dc, &rc, b);
            DeleteObject(b);
            RECT line = {0, 0, 1, rc.bottom};
            b = CreateSolidBrush((dark ? kDark : kLight).separator);
            FillRect(dc, &line, b);
            DeleteObject(b);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_SIZE: {
            if (!c) break;
            PvLayoutChildren(c);
            return 0;
        }
        case kMsgWv2Env:
            if (c) Wv2StartController(c);
            return 0;
        case kMsgWv2Ready:
            if (c) Wv2Ready(c);
            return 0;
        case kPvToggle: {
            if (!c) break;
            if (!c->pv.flip.erase((int)wParam)) c->pv.flip.insert((int)wParam);
            bool keep = c->pvKeep;
            c->pvKeep = true;
            PreviewBuild(c, pvMarkdown);
            c->pvKeep = keep;
            return 0;
        }
        case WM_NOTIFY: {
            if (!c) break;
            auto* nh = (NMHDR*)lParam;
            PvData& d = c->pv;
            if (nh->hwndFrom == d.rich && nh->code == EN_LINK) {
                auto* el = (ENLINK*)lParam;
                if (el->msg == WM_LBUTTONUP)
                    for (const PvLink& l : d.links)
                        if (el->chrg.cpMin >= l.a && el->chrg.cpMin < l.b) {
                            PvOpen(l.url);
                            break;
                        }
            } else if (nh->hwndFrom == d.rich && nh->code == EN_MSGFILTER) {
                auto* mf = (MSGFILTER*)lParam;
                if (mf->msg == WM_LBUTTONUP && !d.toggles.empty()) {
                    POINTL pt = {(LONG)(short)LOWORD(mf->lParam), (LONG)(short)HIWORD(mf->lParam)};
                    LONG ci = (LONG)SendMessageW(d.rich, EM_CHARFROMPOS, 0, (LPARAM)&pt);
                    for (const PvToggle& tg : d.toggles)
                        if (ci >= tg.a && ci < tg.b) {
                            PostMessageW(h, kPvToggle, (WPARAM)tg.id, 0);
                            break;
                        }
                }
            } else if (nh->hwndFrom == d.list && nh->code == LVN_GETDISPINFOW) {
                auto* di = (NMLVDISPINFOW*)lParam;
                size_t r = (size_t)di->item.iItem + 1, col = (size_t)di->item.iSubItem;
                if (di->item.mask & LVIF_TEXT)
                    di->item.pszText = (LPWSTR)(r < d.rows.size() && col < d.rows[r].size()
                                                    ? d.rows[r][col].c_str()
                                                    : L"");
            } else if (nh->hwndFrom == d.tree && nh->code == TVN_ITEMEXPANDINGW) {
                auto* nt = (NMTREEVIEWW*)lParam;
                int id = (int)nt->itemNew.lParam;
                if (nt->action == TVE_EXPAND && id >= 0 && (size_t)id < d.nodes.size() &&
                    !d.nodes[(size_t)id].done) {
                    d.nodes[(size_t)id].done = true;
                    PvAddKids(d, nt->itemNew.hItem, d.nodes[(size_t)id].kids);
                }
            }
            return 0;
        }
        case WM_NCDESTROY:
            if (c) c->preview = nullptr;
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(h, msg, wParam, lParam);
}

static void PreviewHide(EditorCtx* c) {
    if (c->preview && IsWindowVisible(c->preview)) ShowWindow(c->preview, SW_HIDE);
    c->pvPlacement = {};
    DfMmHide(c);
    XamlStatusHide(c);
}

static void PreviewDeactivate(EditorCtx* c) {
    Wv2Show(c, false);
    if (c->preview) ShowWindow(c->preview, SW_HIDE);
    bool was = c->pvActive;
    c->pvActive = false;
    c->pvDiffMode = false;
    c->pvGap = 0;
    c->mmPlacement = {};
    DfMmHide(c);
    XamlStatusHide(c);
    c->pvW = 0;
    c->pvKind = 0;
    c->pvRev = ~0u;
    c->pvPlacement = {};
    c->pv.rows.clear();
    c->pv.nodes.clear();
    c->pv.roots.clear();
    c->pv.df.rows.clear();
    c->pv.df.logRows.clear();
    c->pv.df.logSrc.clear();
    c->pv.df.wrapCols = 0;
    c->pv.df.srcRow.clear();
    c->pv.df.srcStart.clear();
    c->pv.df.syncLine = -1;
    std::wstring().swap(c->pvText);
    if (was && IsWindow(c->edit)) ReleaseOrReapply(c);
}

static int EditorTopMargin(EditorCtx* c) {
    if (!IsWindow(c->edit)) return -1;
    LONG cnt = (LONG)SendMessageW(c->edit, EM_GETLINECOUNT, 0, 0);
    LONG first = (LONG)SendMessageW(c->edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    if (cnt < 2) return -1;
    LONG a = std::min<LONG>(first + 1, std::max<LONG>(cnt - 2, 0));
    LONG ia = (LONG)SendMessageW(c->edit, EM_LINEINDEX, (WPARAM)a, 0);
    LONG ib = (LONG)SendMessageW(c->edit, EM_LINEINDEX, (WPARAM)(a + 1), 0);
    POINT pa{}, pb{};
    if (ia < 0 || ib <= ia || !PosFromChar(c->edit, ia, &pa) || !PosFromChar(c->edit, ib, &pb) || pb.y <= pa.y)
        return -1;
    int lh = (int)(pb.y - pa.y);
    POINT sp{};
    SendMessageW(c->edit, EM_GETSCROLLPOS, 0, (LPARAM)&sp);
    return std::clamp((int)pa.y + (int)sp.y - (int)a * lh, 0, lh * 4);
}

static void PvLayoutChildren(EditorCtx* c) {
    if (!c->preview) return;
    RECT rc;
    GetClientRect(c->preview, &rc);
    int w = rc.right, ht = rc.bottom, gap = std::min(c->pvGap, std::max(0, ht));
    for (HWND k : {c->pv.rich, c->pv.list, c->pv.tree, c->pv.df.view})
        if (k) MoveWindow(k, 1, gap, std::max(0, w - 1), std::max(0, ht - gap), TRUE);
    Wv2Layout(c);
}

// Folder Tree
struct FdNode {
    std::wstring name;
    std::wstring path;
    bool dir = false;
    bool loaded = false;
    bool link = false;
};

struct FdEntry {
    std::wstring name;
    std::wstring path;
    bool dir = false;
    bool kids = false;
    bool link = false;
};

struct FdData {
    HWND tree = nullptr;
    HIMAGELIST icons = nullptr;
    HFONT font = nullptr;
    std::vector<FdNode> nodes;
    std::vector<int> freeNodes;
    std::unordered_map<std::wstring, int> iconMap;
    int folderIcon = -1;
    std::wstring root;
    bool darkKnown = false;
    bool dark = false;
    bool drag = false;
    int dragX = 0;
    int dragW = 0;
    int busy = 0;
    bool syncing = false;
    int hwheel = 0;
    int menu = 0;
    ULONGLONG menuAt = 0;
    int openGen = -1;
};

static std::wstring FolderRootGet() {
    std::lock_guard<std::mutex> lk(g_folderMu);
    return g_folderRoot;
}

static void FolderRootSet(const std::wstring& root) {
    std::lock_guard<std::mutex> lk(g_folderMu);
    if (g_folderRoot == root) return;
    g_folderRoot = root;
    g_folderOpen.clear();
    g_folderOpenGen.fetch_add(1);
}

static bool FolderOpenHas(const std::wstring& path) {
    std::lock_guard<std::mutex> lk(g_folderMu);
    return g_folderOpen.count(path) != 0;
}

static void FolderOpenSet(const std::wstring& path, bool open) {
    std::lock_guard<std::mutex> lk(g_folderMu);
    const bool changed = open ? g_folderOpen.insert(path).second : g_folderOpen.erase(path) != 0;
    if (changed) g_folderOpenGen.fetch_add(1);
}

static int FolderOpenGen() {
    return g_folderOpenGen.load();
}

static std::wstring FdJoin(const std::wstring& dir, const std::wstring& name) {
    if (!dir.empty() && (dir.back() == L'\\' || dir.back() == L'/')) return dir + name;
    return dir + L"\\" + name;
}

static std::wstring FdBaseName(const std::wstring& path) {
    std::wstring s = path;
    while (s.size() > 1 && (s.back() == L'\\' || s.back() == L'/')) s.pop_back();
    size_t k = s.find_last_of(L"\\/");
    if (k == std::wstring::npos) return s;
    return s.substr(k + 1);
}

static int FdIconAdd(FdData& d, HICON icon) {
    int idx = ImageList_AddIcon(d.icons, icon);
    DestroyIcon(icon);
    return idx;
}

static void FdIconsInit(FdData& d, int dpi) {
    int size = MulDiv(16, dpi, 96);
    d.icons = ImageList_Create(size, size, ILC_COLOR32 | ILC_MASK, 2, 8);
    if (!d.icons) return;
    SHFILEINFOW fi{};
    if (SHGetFileInfoW(L"folder", FILE_ATTRIBUTE_DIRECTORY, &fi, sizeof(fi),
                       SHGFI_ICON | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES) && fi.hIcon)
        d.folderIcon = FdIconAdd(d, fi.hIcon);
}

static int FdIconFor(FdData& d, const std::wstring& name, bool dir) {
    if (!d.icons) return -1;
    if (dir) return d.folderIcon;
    std::wstring ext;
    size_t dot = name.find_last_of(L'.');
    if (dot != std::wstring::npos && dot + 1 < name.size()) {
        ext.assign(name, dot);
        for (WCHAR& ch : ext) ch = (WCHAR)towlower(ch);
    }
    auto it = d.iconMap.find(ext);
    if (it != d.iconMap.end()) return it->second;
    int idx = -1;
    SHFILEINFOW fi{};
    std::wstring probe = L"file" + ext;
    if (SHGetFileInfoW(probe.c_str(), FILE_ATTRIBUTE_NORMAL, &fi, sizeof(fi),
                       SHGFI_ICON | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES) && fi.hIcon)
        idx = FdIconAdd(d, fi.hIcon);
    d.iconMap[ext] = idx;
    return idx;
}

static HTREEITEM FdInsertItem(FdData& d, HTREEITEM parent, PCWSTR text, LPARAM data, int icon) {
    TVINSERTSTRUCTW ti{};
    ti.hParent = parent;
    ti.hInsertAfter = TVI_LAST;
    ti.item.mask = TVIF_TEXT | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
    ti.item.pszText = const_cast<PWSTR>(text);
    ti.item.lParam = data;
    ti.item.iImage = icon;
    ti.item.iSelectedImage = icon;
    return TreeView_InsertItem(d.tree, &ti);
}

static void FdAddDummy(FdData& d, HTREEITEM parent) {
    TVINSERTSTRUCTW ti{};
    ti.hParent = parent;
    ti.hInsertAfter = TVI_LAST;
    ti.item.mask = TVIF_TEXT | TVIF_PARAM;
    ti.item.pszText = const_cast<PWSTR>(L"");
    ti.item.lParam = -1;
    TreeView_InsertItem(d.tree, &ti);
}

static HTREEITEM FdAddNode(FdData& d, HTREEITEM parent, const std::wstring& path,
                           const std::wstring& name, bool dir, bool kids, bool link = false) {
    FdNode n;
    n.name = name;
    n.path = path;
    n.dir = dir;
    n.link = link;
    int idx;
    if (!d.freeNodes.empty()) {
        idx = d.freeNodes.back();
        d.freeNodes.pop_back();
        d.nodes[(size_t)idx] = n;
    } else {
        d.nodes.push_back(n);
        idx = (int)d.nodes.size() - 1;
    }
    int icon = FdIconFor(d, name, dir);
    HTREEITEM item = FdInsertItem(d, parent, name.c_str(), idx, icon);
    if (dir && kids) FdAddDummy(d, item);
    return item;
}

static int FdItemIndex(FdData& d, HTREEITEM item);

static void FdReleaseNodes(FdData& d, HTREEITEM item) {
    int idx = FdItemIndex(d, item);
    if (idx > 0 && (size_t)idx < d.nodes.size()) d.freeNodes.push_back(idx);
    for (HTREEITEM ch = TreeView_GetChild(d.tree, item); ch; ch = TreeView_GetNextSibling(d.tree, ch))
        FdReleaseNodes(d, ch);
}

static void FdDeleteChildren(FdData& d, HTREEITEM item) {
    HTREEITEM ch = nullptr;
    while ((ch = TreeView_GetChild(d.tree, item)) != nullptr) {
        FdReleaseNodes(d, ch);
        TreeView_DeleteItem(d.tree, ch);
    }
}

static void FdLoadChildren(FdData& d, HTREEITEM item, int index) {
    if (index < 0 || (size_t)index >= d.nodes.size()) return;
    if (!d.nodes[(size_t)index].dir || d.nodes[(size_t)index].loaded) return;
    d.nodes[(size_t)index].loaded = true;
    std::wstring dir = d.nodes[(size_t)index].path;

    FdDeleteChildren(d, item);

    std::vector<FdEntry> list;
    WIN32_FIND_DATAW fd{};
    std::wstring pattern = FdJoin(dir, L"*");
    HANDLE h = FindFirstFileW(pattern.c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
            FdEntry e;
            e.name = fd.cFileName;
            e.path = FdJoin(dir, e.name);
            e.dir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
            e.kids = e.dir;
            e.link = (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
            list.push_back(std::move(e));
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    std::sort(list.begin(), list.end(), [](const FdEntry& a, const FdEntry& b) {
        if (a.dir != b.dir) return a.dir > b.dir;
        return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
    });
    for (const FdEntry& e : list) FdAddNode(d, item, e.path, e.name, e.dir, e.kids, e.link);
}

static void FdSetRoot(FdData& d, const std::wstring& root) {
    if (!d.tree) return;
    TreeView_DeleteAllItems(d.tree);
    d.nodes.clear();
    d.freeNodes.clear();
    d.iconMap.clear();
    d.root = root;
    if (root.empty()) return;
    std::wstring name = FdBaseName(root);
    if (name.empty()) name = root;
    FdNode n;
    n.name = name;
    n.path = root;
    n.dir = true;
    d.nodes.push_back(n);
    int icon = FdIconFor(d, name, true);
    HTREEITEM item = FdInsertItem(d, TVI_ROOT, name.c_str(), 0, icon);
    FdLoadChildren(d, item, 0);
    TreeView_Expand(d.tree, item, TVE_EXPAND);
    TreeView_SelectItem(d.tree, item);
}

static int FdItemIndex(FdData& d, HTREEITEM item) {
    if (!item || !d.tree) return -1;
    TVITEMW ti{};
    ti.mask = TVIF_PARAM;
    ti.hItem = item;
    if (!TreeView_GetItem(d.tree, &ti)) return -1;
    return (int)ti.lParam;
}

static void FdRefresh(FdData& d, HTREEITEM item) {
    int idx = FdItemIndex(d, item);
    if (idx < 0 || (size_t)idx >= d.nodes.size()) return;
    if (!d.nodes[(size_t)idx].dir) {
        item = TreeView_GetParent(d.tree, item);
        idx = FdItemIndex(d, item);
        if (idx < 0) return;
    }
    d.nodes[(size_t)idx].loaded = false;
    FdDeleteChildren(d, item);
    FdLoadChildren(d, item, idx);
    TreeView_Expand(d.tree, item, TVE_EXPAND);
}

static void FdApplyOpen(FdData& d, HTREEITEM item, int depth) {
    if (!item || depth > 64) return;
    int idx = FdItemIndex(d, item);
    if (idx < 0 || (size_t)idx >= d.nodes.size() || !d.nodes[(size_t)idx].dir) return;
    const bool open = FolderOpenHas(d.nodes[(size_t)idx].path);
    const bool shown = (TreeView_GetItemState(d.tree, item, TVIS_EXPANDED) & TVIS_EXPANDED) != 0;
    if (open && !shown)
        TreeView_Expand(d.tree, item, TVE_EXPAND);
    else if (!open && shown)
        TreeView_Expand(d.tree, item, TVE_COLLAPSE);
    if (!open) return;
    for (HTREEITEM ch = TreeView_GetChild(d.tree, item); ch; ch = TreeView_GetNextSibling(d.tree, ch))
        FdApplyOpen(d, ch, depth + 1);
}

static void FdOpenFile(const std::wstring& path) {
    std::wstring args = L"\"" + path + L"\"";
    ShellExecuteW(nullptr, L"open", L"notepad.exe", args.c_str(), nullptr, SW_SHOWNORMAL);
}

static void FdReveal(const std::wstring& path) {
    std::wstring args = L"/select,\"" + path + L"\"";
    ShellExecuteW(nullptr, L"open", L"explorer.exe", args.c_str(), nullptr, SW_SHOWNORMAL);
}

static void FdActivate(FdData& d, HTREEITEM item) {
    int idx = FdItemIndex(d, item);
    if (idx < 0 || (size_t)idx >= d.nodes.size()) return;
    if (!d.nodes[(size_t)idx].dir)
        FdOpenFile(d.nodes[(size_t)idx].path);
    else
        TreeView_Expand(d.tree, item, TVE_TOGGLE);
}

static void FolderSyncTop(HWND top);
static void WakeTop(HWND top);

static void FolderClose(EditorCtx* c) {
    if (!c) return;
    HWND parent = IsWindow(c->edit) ? GetParent(c->edit) : nullptr;
    HWND focus = GetFocus();
    bool hadFocus = focus && c->folder && (focus == c->folder || IsChild(c->folder, focus));
    RECT gone = c->fdPlacement;
    if (g_folderEnabled.load()) {
        g_folderEnabled = false;
        Wh_SetIntValue(L"FolderTreeVisible", 0);
    }
    c->fdRoot.clear();
    c->fdPlacement = {};
    if (c->folder) {
        ShowWindow(c->folder, SW_HIDE);
        auto* d = (FdData*)c->fdData;
        if (!d || d->busy == 0) {
            DestroyWindow(c->folder);
            c->folder = nullptr;
        }
    }
    if (c->fdW) {
        c->fdW = 0;
        if (IsWindow(c->edit)) ReleaseOrReapply(c);
        c->sigValid = false;
    }
    if (hadFocus && IsWindow(c->edit)) SetFocus(c->edit);
    if (parent && gone.right > gone.left) InvalidateRect(parent, &gone, TRUE);
}

static HTREEITEM FdFindItem(FdData& d, HTREEITEM parent, int want, int depth) {
    if (depth > 64) return nullptr;
    for (HTREEITEM it = TreeView_GetChild(d.tree, parent); it;
         it = TreeView_GetNextSibling(d.tree, it)) {
        if (FdItemIndex(d, it) == want) return it;
        if (HTREEITEM hit = FdFindItem(d, it, want, depth + 1)) return hit;
    }
    return nullptr;
}

static HWND FdMenuOwner(EditorCtx* c) {
    const DWORD tid = GetCurrentThreadId();
    HWND best = nullptr;
    for (HWND w = c->folder; w; w = GetParent(w)) {
        if (GetWindowThreadProcessId(w, nullptr) != tid) break;
        best = w;
    }
    if (!best && c->edit && GetWindowThreadProcessId(c->edit, nullptr) == tid) best = c->edit;
    return best;
}

static void FdExpandRecursive(FdData& d, HTREEITEM item, int depth = 0, int* budget = nullptr) {
    int local = 2000;
    if (!budget) budget = &local;
    if (!item || !d.tree || depth > 16 || *budget <= 0) return;
    --*budget;
    int idx = FdItemIndex(d, item);
    if (idx >= 0 && (size_t)idx < d.nodes.size() && d.nodes[(size_t)idx].dir)
        FolderOpenSet(d.nodes[(size_t)idx].path, true);
    TreeView_Expand(d.tree, item, TVE_EXPAND);
    for (HTREEITEM ch = TreeView_GetChild(d.tree, item); ch; ch = TreeView_GetNextSibling(d.tree, ch)) {
        int cidx = FdItemIndex(d, ch);
        if (cidx >= 0 && (size_t)cidx < d.nodes.size() && d.nodes[(size_t)cidx].dir && !d.nodes[(size_t)cidx].link)
            FdExpandRecursive(d, ch, depth + 1, budget);
    }
}

static void FdCollapseChildren(FdData& d, HTREEITEM item) {
    if (!item || !d.tree) return;
    for (HTREEITEM ch = TreeView_GetChild(d.tree, item); ch; ch = TreeView_GetNextSibling(d.tree, ch)) {
        int idx = FdItemIndex(d, ch);
        if (idx >= 0 && (size_t)idx < d.nodes.size() && d.nodes[(size_t)idx].dir) {
            FdCollapseChildren(d, ch);
            FolderOpenSet(d.nodes[(size_t)idx].path, false);
            TreeView_Expand(d.tree, ch, TVE_COLLAPSE);
        }
    }
}

static void FdMenu(EditorCtx* c, FdData& d, HTREEITEM item, POINT pt) {
    if (!item) return;
    int idx = FdItemIndex(d, item);
    if (idx < 0 || (size_t)idx >= d.nodes.size()) return;
    TreeView_SelectItem(d.tree, item);
    const bool dir = d.nodes[(size_t)idx].dir;
    const std::wstring path = d.nodes[(size_t)idx].path;
    HMENU m = CreatePopupMenu();
    if (!m) return;
    if (dir) {
        AppendMenuW(m, MF_STRING, 1, L"Expand recursively");
        AppendMenuW(m, MF_STRING, 5, L"Collapse children");
    } else {
        AppendMenuW(m, MF_STRING, 1, L"Open");
    }
    AppendMenuW(m, MF_STRING, 2, L"Reveal in File Explorer");
    AppendMenuW(m, MF_STRING, 3, L"Refresh Folder");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 4, L"Unload Root Folder");
    d.menu++;
    HWND owner = FdMenuOwner(c);
    if (!owner) owner = GetAncestor(c->edit, GA_ROOT);
    HWND top = GetAncestor(c->edit, GA_ROOT);
    if (top) SetForegroundWindow(top);
    UINT cmd = (UINT)TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_LEFTALIGN, pt.x, pt.y,
                                    0, owner, nullptr);
    if (top) PostMessageW(top, WM_NULL, 0, 0);
    d.menu--;
    d.menuAt = GetTickCount64();
    DestroyMenu(m);
    if (cmd == 0) return;
    if ((size_t)idx >= d.nodes.size() || d.nodes[(size_t)idx].path != path) return;
    if (FdItemIndex(d, item) != idx) {
        HTREEITEM hit = FdFindItem(d, TVI_ROOT, idx, 0);
        if (!hit) return;
        item = hit;
    }
    if (cmd == 1) {
        if (dir)
            FdExpandRecursive(d, item);
        else
            FdOpenFile(path);
    } else if (cmd == 5) {
        if (dir) {
            int idx = FdItemIndex(d, item);
            if (idx >= 0 && (size_t)idx < d.nodes.size())
                FolderOpenSet(d.nodes[(size_t)idx].path, true);
            TreeView_Expand(d.tree, item, TVE_EXPAND);
            FdCollapseChildren(d, item);
        }
    } else if (cmd == 2) {
        FdReveal(path);
    } else if (cmd == 3) {
        FdRefresh(d, item);
    } else if (cmd == 4) {
        HWND top = GetAncestor(c->edit, GA_ROOT);
        FolderClose(c);
        FolderRootSet(L"");
        Wh_SetStringValue(L"FolderTreeRoot", L"");
        g_folderEnabled = false;
        Wh_SetIntValue(L"FolderTreeVisible", 0);
        FolderSyncTop(top);
        WakeTop(top);
    }
}

static void FolderReposition(EditorCtx* c) {
    if (!c->folder) return;
    HWND parent = GetParent(c->edit);
    if (!parent) return;
    RECT cr;
    GetClientRect(c->edit, &cr);
    POINT p{0, 0};
    MapWindowPoints(c->edit, parent, &p, 1);
    int bottom = (int)(p.y + cr.bottom);
    RECT wr;
    if (GetWindowRect(c->edit, &wr)) {
        MapWindowPoints(nullptr, parent, (POINT*)&wr, 2);
        bottom = std::max(bottom, (int)wr.bottom);
    }
    RECT want = {p.x, p.y, p.x + c->fdW, bottom};
    bool visible = IsWindowVisible(c->folder);
    if (visible && EqualRect(&want, &c->fdPlacement)) {
        if (GetTickCount64() - c->fdTopAt < 500) return;
        SetWindowPos(c->folder, HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        c->fdTopAt = GetTickCount64();
        return;
    }
    c->fdPlacement = want;
    SetWindowPos(c->folder, HWND_TOP, want.left, want.top, want.right - want.left,
                 want.bottom - want.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    c->fdTopAt = GetTickCount64();
}

static void FdScrollHoriz(HWND tree, int steps) {
    if (!tree || steps == 0) return;
    SCROLLINFO si{};
    si.cbSize = sizeof(si);
    si.fMask = SIF_ALL;
    if (!GetScrollInfo(tree, SB_HORZ, &si)) return;
    int amount = steps * 48;
    int newPos = (int)si.nPos + amount;
    int maxPos = (int)si.nMax - (int)si.nPage + 1;
    if (maxPos < 0) maxPos = 0;
    if (newPos < 0) newPos = 0;
    if (newPos > maxPos) newPos = maxPos;
    if (newPos == (int)si.nPos) return;
    SendMessageW(tree, WM_HSCROLL, MAKEWPARAM(SB_THUMBPOSITION, newPos), 0);
}

static LRESULT CALLBACK FdTreeSubclassProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR ref) {
    auto* d = (FdData*)ref;
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(h, FdTreeSubclassProc, id);
        return DefSubclassProc(h, msg, wParam, lParam);
    }
    if (msg == WM_MOUSEWHEEL && d && g_hScroll && (GetKeyState(VK_SHIFT) < 0)) {
        int delta = (int)GET_WHEEL_DELTA_WPARAM(wParam);
        d->hwheel += -delta;
        int steps = d->hwheel / WHEEL_DELTA;
        d->hwheel -= steps * WHEEL_DELTA;
        if (steps) FdScrollHoriz(h, steps);
        return 0;
    }
    if (msg == WM_MOUSEHWHEEL && d && g_hScroll) {
        int delta = (int)GET_WHEEL_DELTA_WPARAM(wParam);
        d->hwheel += delta;
        int steps = d->hwheel / WHEEL_DELTA;
        d->hwheel -= steps * WHEEL_DELTA;
        if (steps) FdScrollHoriz(h, steps);
        return 0;
    }
    return DefSubclassProc(h, msg, wParam, lParam);
}

static LRESULT CALLBACK FolderProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
    constexpr WCHAR kPropFd[] = L"WhNotepadPro.FdTree";
    if (msg == WM_NCCREATE) {
        auto* cs = (CREATESTRUCTW*)lParam;
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
        return DefWindowProcW(h, msg, wParam, lParam);
    }
    auto* c = (EditorCtx*)GetWindowLongPtrW(h, GWLP_USERDATA);
    auto* d = c ? (FdData*)c->fdData : nullptr;
    switch (msg) {
        case WM_CREATE: {
            if (!c) break;
            auto* nd = new FdData();
            c->fdData = nd;
            int dpi = (int)GetDpiForWindow(h);
            if (dpi <= 0) dpi = 96;
            nd->font = CreateFontW(-MulDiv(9, dpi, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                   DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                   CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
            FdIconsInit(*nd, dpi);
            nd->tree = CreateWindowExW(0, WC_TREEVIEWW, L"",
                                       WS_CHILD | WS_VISIBLE | WS_TABSTOP | TVS_HASBUTTONS |
                                           TVS_HASLINES | TVS_LINESATROOT | TVS_SHOWSELALWAYS,
                                       0, 0, 0, 0, h, nullptr, g_hInst, nullptr);
            
            if (nd->tree) {
                SetPropW(nd->tree, kPropFd, (HANDLE)nd);
                if (nd->font) SendMessageW(nd->tree, WM_SETFONT, (WPARAM)nd->font, TRUE);
                if (nd->icons)
                    SendMessageW(nd->tree, TVM_SETIMAGELIST, TVSIL_NORMAL, (LPARAM)nd->icons);
                SendMessageW(nd->tree, TVM_SETITEMHEIGHT, (WPARAM)MulDiv(20, dpi, 96), 0);
                SetWindowSubclass(nd->tree, FdTreeSubclassProc, kFdTreeSubclassId, (DWORD_PTR)nd);
            }
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_SIZE: {
            if (!d || !d->tree) break;
            int dpi = (int)GetDpiForWindow(h);
            if (dpi <= 0) dpi = 96;
            int pad = MulDiv(2, dpi, 96), edge = MulDiv(5, dpi, 96);
            RECT rc;
            GetClientRect(h, &rc);
            MoveWindow(d->tree, pad, pad, std::max(0, (int)rc.right - pad - edge),
                       std::max(0, (int)rc.bottom - pad * 2), TRUE);
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            bool dark = c && c->dark;
            HBRUSH bg = CreateSolidBrush(dark ? kFolderDarkBg : kFolderLightBg);
            FillRect(dc, &rc, bg);
            DeleteObject(bg);
            RECT line = {(int)rc.right - 1, 0, (int)rc.right, (int)rc.bottom};
            HBRUSH sep = CreateSolidBrush((dark ? kDark : kLight).separator);
            FillRect(dc, &line, sep);
            DeleteObject(sep);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_SETCURSOR: {
            if (LOWORD(lParam) == HTCLIENT && !g_unloading.load()) {
                RECT rc;
                GetClientRect(h, &rc);
                POINT p{};
                GetCursorPos(&p);
                ScreenToClient(h, &p);
                int dpi = (int)GetDpiForWindow(h);
                if (dpi <= 0) dpi = 96;
                int edge = MulDiv(5, dpi, 96);
                if (p.x >= (int)rc.right - edge) {
                    SetCursor(LoadCursorW(nullptr, IDC_SIZEWE));
                    return TRUE;
                }
            }
            break;
        }
        case WM_LBUTTONDOWN: {
            if (!c || !d) break;
            RECT rc;
            GetClientRect(h, &rc);
            int dpi = (int)GetDpiForWindow(h);
            if (dpi <= 0) dpi = 96;
            int edge = MulDiv(5, dpi, 96);
            if (GET_X_LPARAM(lParam) >= (int)rc.right - edge) {
                POINT p = {GET_X_LPARAM(lParam), 0};
                ClientToScreen(h, &p);
                d->drag = true;
                d->dragX = p.x;
                d->dragW = c->fdW;
                SetCapture(h);
                return 0;
            }
            break;
        }
        case WM_MOUSEMOVE: {
            if (!c || !d || !d->drag || GetCapture() != h) break;
            POINT p{};
            GetCursorPos(&p);
            int dpi = (int)GetDpiForWindow(h);
            if (dpi <= 0) dpi = 96;
            int w = d->dragW + (p.x - d->dragX);
            w = std::clamp(w, MulDiv(140, dpi, 96), MulDiv(600, dpi, 96));
            int dip = MulDiv(w, 96, dpi);
            if (dip != g_folderWidth.load()) {
                HWND top = GetAncestor(c->edit, GA_ROOT);
                g_folderWidth = dip;
                FolderSyncTop(top);
                WakeTop(top);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (!d || !d->drag) break;
            d->drag = false;
            if (GetCapture() == h) ReleaseCapture();
            Wh_SetIntValue(L"FolderTreeWidth", g_folderWidth.load());
            return 0;
        }
        case WM_CAPTURECHANGED:
            if (d) d->drag = false;
            break;
        case WM_NOTIFY: {
            auto* nh = (NMHDR*)lParam;
            if (!nh) break;
            auto* own = (FdData*)GetPropW(nh->hwndFrom, kPropFd);
            if (own && own->tree == nh->hwndFrom) d = own;
            if (!c || !d || !d->tree) break;
            if (nh->hwndFrom != d->tree) break;
            if (nh->code == TVN_ITEMEXPANDINGW) {
                auto* nt = (NMTREEVIEWW*)lParam;
                if (nt->action == TVE_EXPAND) {
                    int idx = FdItemIndex(*d, nt->itemNew.hItem);
                    if (idx >= 0) FdLoadChildren(*d, nt->itemNew.hItem, idx);
                }
            } else if (nh->code == TVN_ITEMEXPANDEDW) {
                auto* nt = (NMTREEVIEWW*)lParam;
                if (!d->syncing) {
                    int idx = FdItemIndex(*d, nt->itemNew.hItem);
                    if (idx >= 0 && (size_t)idx < d->nodes.size() && d->nodes[(size_t)idx].dir)
                        FolderOpenSet(d->nodes[(size_t)idx].path, nt->action == TVE_EXPAND);
                }
            } else if (nh->code == NM_DBLCLK) {
                POINT pt{};
                GetCursorPos(&pt);
                ScreenToClient(d->tree, &pt);
                TVHITTESTINFO ht{};
                ht.pt = pt;
                HTREEITEM item = TreeView_HitTest(d->tree, &ht);
                if (item && (ht.flags & (TVHT_ONITEMLABEL | TVHT_ONITEMICON))) FdActivate(*d, item);
            } else if (nh->code == TVN_KEYDOWN) {
                auto* nk = (NMTVKEYDOWN*)lParam;
                if (nk->wVKey == VK_RETURN) FdActivate(*d, TreeView_GetSelection(d->tree));
            } else if (nh->code == NM_RCLICK) {
                POINT pt{};
                GetCursorPos(&pt);
                POINT cp = pt;
                ScreenToClient(d->tree, &cp);
                TVHITTESTINFO ht{};
                ht.pt = cp;
                HTREEITEM item = TreeView_HitTest(d->tree, &ht);
                if (item && (ht.flags & TVHT_ONITEM)) {
                    d->busy++;
                    FdMenu(c, *d, item, pt);
                    if (auto* nd = (FdData*)c->fdData) nd->busy = std::max(0, nd->busy - 1);
                }
            }
            return 0;
        }
        case WM_CONTEXTMENU: {
            if (!c || !d || !d->tree || (HWND)wParam != d->tree) break;
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            HTREEITEM item = nullptr;
            if (pt.x == -1 && pt.y == -1) {
                item = TreeView_GetSelection(d->tree);
                RECT rc{};
                if (item && TreeView_GetItemRect(d->tree, item, &rc, TRUE)) {
                    POINT p = {rc.left, rc.bottom};
                    ClientToScreen(d->tree, &p);
                    pt = p;
                } else {
                    item = nullptr;
                }
            } else {
                if (GetTickCount64() - d->menuAt < 150) return 0;
                POINT cp = pt;
                ScreenToClient(d->tree, &cp);
                TVHITTESTINFO ht{};
                ht.pt = cp;
                item = TreeView_HitTest(d->tree, &ht);
                if (item && !(ht.flags & TVHT_ONITEM)) item = nullptr;
            }
            if (item) {
                d->busy++;
                FdMenu(c, *d, item, pt);
                if (auto* nd = (FdData*)c->fdData) nd->busy = std::max(0, nd->busy - 1);
            }
            return 0;
        }
        case WM_NCDESTROY: {
            if (c) {
                if (c->fdData == (void*)d) c->fdData = nullptr;
                if (c->folder == h) c->folder = nullptr;
            }
            if (d) {
                if (GetCapture() == h) ReleaseCapture();
                if (d->font) DeleteObject(d->font);
                if (d->icons) ImageList_Destroy(d->icons);
                delete d;
            }
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
        }
    }
    return DefWindowProcW(h, msg, wParam, lParam);
}

static void FolderSync(EditorCtx* c) {
    if (!c || !IsWindow(c->edit)) return;
    std::wstring root = FolderRootGet();
    bool enabled = g_folderEnabled.load() && g_folderClassOk.load() && !root.empty();
    if (!enabled) {
        if (c->folder || c->fdW) FolderClose(c);
        return;
    }
    if (!IsWindowVisible(c->edit)) {
        if (c->folder && IsWindowVisible(c->folder)) {
            ShowWindow(c->folder, SW_HIDE);
        }
        return;
    }
    if (!c->folder) {
        HWND parent = GetParent(c->edit);
        if (!parent) return;
        c->folder = CreateWindowExW(WS_EX_NOPARENTNOTIFY, kFolderClass, L"",
                                    WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, 0, 0, 0, 0,
                                    parent, nullptr, g_hInst, c);
        if (!c->folder) return;
        c->fdPlacement = {};
    }
    auto* d = (FdData*)c->fdData;
    if (!d || !d->tree || GetParent(d->tree) != c->folder) {
        if (c->fdHeal < 4) {
            c->fdHeal++;
            c->fdRoot.clear();
            c->fdPlacement = {};
            if (c->folder) {
                DestroyWindow(c->folder);
                c->folder = nullptr;
            }
        }
        return;
    }
    c->fdHeal = 0;
    int dpi = (int)GetDpiForWindow(c->edit);
    if (dpi <= 0) dpi = 96;
    int wantW = MulDiv(g_folderWidth.load(), dpi, 96);
    if (wantW != c->fdW) {
        CaptureOriginals(c);
        c->fdW = wantW;
        c->fdPlacement = {};
        ApplyInset(c);
        c->sigValid = false;
    }
    if (c->fdRoot != root) {
        c->fdRoot = root;
        FdSetRoot(*d, root);
    }
    const int openGen = FolderOpenGen();
    if (d->tree && d->openGen != openGen && d->menu == 0 && GetCapture() != d->tree &&
        IsWindowVisible(d->tree)) {
        d->openGen = openGen;
        d->syncing = true;
        for (HTREEITEM it = TreeView_GetChild(d->tree, TVI_ROOT); it;
             it = TreeView_GetNextSibling(d->tree, it))
            FdApplyOpen(*d, it, 0);
        d->syncing = false;
    }
    if (!d->darkKnown || d->dark != c->dark) {
        const PvPal& pal = c->dark ? kPvDark : kPvLight;
        if (d->tree) {
            TreeView_SetBkColor(d->tree, c->dark ? kFolderDarkBg : kFolderLightBg);
            TreeView_SetTextColor(d->tree, pal.text);
            SetWindowTheme(d->tree, c->dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
        }
        d->darkKnown = true;
        d->dark = c->dark;
        InvalidateRect(c->folder, nullptr, TRUE);
    }
    FolderReposition(c);
}

static void FolderSyncTop(HWND top) {
    if (!top) return;
    std::vector<EditorCtx*> list;
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        for (EditorCtx* e : g_editors)
            if (e->edit && GetAncestor(e->edit, GA_ROOT) == top) list.push_back(e);
    }
    for (EditorCtx* e : list) FolderSync(e);
}

static bool PickFolder(HWND top, std::wstring& out) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    bool uninit = SUCCEEDED(hr);
    IFileOpenDialog* dlg = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(FileOpenDialog), nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(&dlg))) &&
        dlg) {
        DWORD opts = 0;
        if (SUCCEEDED(dlg->GetOptions(&opts)))
            dlg->SetOptions(opts | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
        dlg->SetTitle(L"Open Folder");
        IShellItem* item = nullptr;
        if (SUCCEEDED(dlg->Show(top)) && SUCCEEDED(dlg->GetResult(&item)) && item) {
            PWSTR path = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
                out = path;
                CoTaskMemFree(path);
            }
            item->Release();
        }
        dlg->Release();
    }
    if (uninit) CoUninitialize();
    return !out.empty();
}

static void PreviewReposition(EditorCtx* c, const RECT& cr) {
    HWND parent = GetParent(c->edit);
    if (!parent) return;
    POINT p{0, 0};
    int spanR = 0, spanB = 0;
    PaneSpan(c, parent, cr, p, spanR, spanB);
    int right = cr.right;
    if (c->mmActive && !c->pvDiffMode && !g_mmBeforePreview.load()) right -= c->mmW;
    if (right != (int)cr.right) spanR = 0;
    int paneW = c->pvW + (c->pvDiffMode && c->mmActive ? c->mmW : 0);
    int shift = PaneShift(c, cr, right - paneW);
    RECT want = {p.x + right - paneW + shift, p.y, p.x + right + spanR, p.y + (int)cr.bottom + spanB};
    if (IsWindowVisible(c->preview) && EqualRect(&want, &c->pvPlacement)) return;
    c->pvPlacement = want;
    SetWindowPos(c->preview, HWND_TOP, want.left, want.top, want.right - want.left, want.bottom - want.top,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    if (c->dfMm && c->pvDiffMode && IsWindowVisible(c->dfMm))
        SetWindowPos(c->dfMm, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

static void PreviewTick(EditorCtx* c, ULONGLONG now) {
    int re = g_wv2RemoteEpoch.load();
    if (re != c->wv2RemoteSeen) {
        c->wv2RemoteSeen = re;
        if (c->pvKind == pvHtml) {
            c->pvRev = ~0u;
            c->pvDue = 0;
        }
    }
    int mode = (DfDiffOnly() ? 1 : 0) | (g_enabled.load() ? 2 : 0);
    if (mode != c->dfModeSeen) {
        c->dfModeSeen = mode;
        c->pvRev = ~0u;
        c->pvDue = 0;
    }
    int kind = pvNone, dpi = 96;
    RECT cr = {};
    std::wstring nm;
    const bool diff = g_diffEnabled.load();
    if ((g_previewEnabled.load() || diff) && c->preview && !g_unloading.load()) {
        GetClientRect(c->edit, &cr);
        dpi = (int)GetDpiForWindow(c->edit);
        if (dpi <= 0) dpi = 96;
        const size_t maxChars = diff ? kMkMaxChars : kPvMaxChars;
        if (cr.right - LeftInset(c) >= MulDiv(kPvMinDip, dpi, 96)) {
            nm = DocName(c->edit);
            int want = diff ? (int)pvDiff : PreviewKind(nm);
            if (want == pvHtml || (size_t)std::max<LONG>(c->synLen, 0) <= maxChars) kind = want;
        }
    }
    if (kind == pvNone) {
        if (c->pvActive) {
            PreviewDeactivate(c);
        }
        if (c->wv2) Wv2Destroy(c);
        return;
    }
    const bool dm = kind == pvDiff;
    int step = std::max(1, MulDiv(16, dpi, 96));
    int avail = std::max(0, (int)cr.right - LeftInset(c));
    int w = (avail - (c->mmActive ? c->mmW * (dm ? 2 : 1) : 0)) / 2 / step * step;
    w = std::max(0, w);
    bool moveMm = dm != c->pvDiffMode;
    const bool modeChanged = moveMm;
    c->pvDiffMode = dm;
    if (!c->pvActive) {
        moveMm = true;
        CaptureOriginals(c);
        c->pvActive = true;
        c->pvW = w;
        c->pvRev = ~0u;
        if (!c->docOk) c->docStale = true;
        ApplyInset(c);
    } else if (w != c->pvW || modeChanged) {
        bool widthChanged = w != c->pvW;
        c->pvW = w;
        if (kind == pvMarkdown && widthChanged) c->pvRev = ~0u;
        ApplyInset(c);
    }
    {
        int gap = 0;
        if (kind == pvMarkdown || kind == pvIni || kind == pvJson || kind == pvRtf || kind == pvXml) {
            int m = EditorTopMargin(c);
            gap = m >= 0 ? m : c->pvGap;
        }
        if (gap != c->pvGap) {
            c->pvGap = gap;
            PvLayoutChildren(c);
        }
    }
    if (moveMm) c->mmPlacement = {};
    if (moveMm && c->mmActive && c->minimap) MinimapReposition(c, cr);
    PreviewReposition(c, cr);
    DfMmTick(c, cr);
    if (c->pv.tree && PvFontSync(c)) c->pvRev = ~0u;

    bool dark = GuideDark(c);
    if (kind != c->pvKind || nm != c->pvName) {
        c->pvKind = kind;
        c->pvName = nm;
        c->pvKeep = false;
        c->pvRev = ~0u;
    }
    if (c->wv2 && kind != pvHtml) Wv2Destroy(c);
    if (dark != c->pvDark) {
        c->pvDark = dark;
        c->pvRev = ~0u;
        InvalidateRect(c->preview, nullptr, FALSE);
    }
    if (c->docRev == c->pvRev) {
        if (kind == pvDiff && g_dfFollow.load()) DfSyncScroll(c, false);
        return;
    }
    if (c->pvDue == 0)
        c->pvDue = c->pvRev == ~0u ? now : now + (kind == pvHtml ? kWv2DebounceMs : kPvDebounceMs) + (ULONGLONG)std::max<LONG>(c->synLen, 0) / 500;
    if (now < c->pvDue) return;
    PreviewBuild(c, kind);
    c->pvKeep = true;
    c->pvRev = c->docRev;
    c->pvDue = 0;
}

static void ToggleEnabled() {
    bool n = !g_enabled.load();
    g_enabled = n;
    Wh_SetIntValue(L"Enabled", n ? 1 : 0);
}

static void ToggleMinimap() {
    bool n = !g_minimapEnabled.load();
    g_minimapEnabled = n;
    Wh_SetIntValue(L"MinimapEnabled", n ? 1 : 0);
}

static void ToggleSyntax() {
    bool n = !g_syntaxEnabled.load();
    g_syntaxEnabled = n;
    Wh_SetIntValue(L"SyntaxEnabled", n ? 1 : 0);
    g_syntaxEpoch++;
}

static void TogglePreview() {
    bool n = !g_previewEnabled.load();
    g_previewEnabled = n;
    Wh_SetIntValue(L"PreviewEnabled", n ? 1 : 0);
    if (n) {
        g_diffEnabled = false;
        Wh_SetIntValue(L"DiffEnabled", 0);
    }
}

static void ToggleDiff() {
    bool n = !g_diffEnabled.load();
    g_diffEnabled = n;
    Wh_SetIntValue(L"DiffEnabled", n ? 1 : 0);
    if (n) {
        g_previewEnabled = false;
        Wh_SetIntValue(L"PreviewEnabled", 0);
    }
}

static void LoadPaneFlags() {
    bool p = Wh_GetIntValue(L"PreviewEnabled", 0) != 0;
    bool d = Wh_GetIntValue(L"DiffEnabled", 0) != 0;
    if (p && d) d = false;
    g_previewEnabled = p;
    g_diffEnabled = d;
}

struct SbMenuItem {
    UINT id;
    int bit;
    bool pro;
    PCWSTR name;
};
static const SbMenuItem kSbMenuItems[] = {
    {kSysCmdSbId, kSbLineColumn, false, L"Line/Column"},
    {kSysCmdSbId + 0x10, kSbCharacters, false, L"Characters"},
    {kSysCmdSbId + 0x20, kSbFormatting, false, L"Formatting"},
    {kSysCmdSbId + 0x30, kSbProFind, true, L"Find Matches \u2726"},
    {kSysCmdSbId + 0x40, kSbProSelection, true, L"Selection \u2726"},
    {kSysCmdSbId + 0x50, kSbProActivity, true, L"Last Action \u2726"},
    {kSysCmdSbId + 0x60, kSbUnsavedChanges, false, L"Unsaved Changes \u2726"},
    {kSysCmdSbId + 0x70, kSbProIndent, true, L"Indent \u2726"},
    {kSysCmdSbId + 0x80, kSbProLanguage, true, L"Language \u2726"},
    {kSysCmdSbId + 0x90, kSbZoom, false, L"Zoom"},
    {kSysCmdSbId + 0xA0, kSbEol, false, L"End of Line"},
    {kSysCmdSbId + 0xB0, kSbEncoding, false, L"Encoding"},
};

// Menu Bar

namespace mux = winrt::Microsoft::UI::Xaml;

using XamlFlyoutItems = winrt::Windows::Foundation::Collections::IVector<mux::Controls::MenuFlyoutItemBase>;

struct XamlMenuState {
    mux::Controls::Button pro{nullptr};
    mux::Controls::Button scBtn{nullptr};
    winrt::weak_ref<mux::Controls::Panel> panel;
    winrt::weak_ref<mux::FrameworkElement> bar;
    winrt::event_token barTok{};
    winrt::event_token proTok{};
    winrt::event_token unTok{};
    mux::Controls::MenuFlyoutSubItem hl{nullptr};
    mux::Controls::MenuFlyoutSubItem click{nullptr};
    mux::Controls::MenuFlyoutSubItem panes{nullptr};
    std::vector<std::pair<UINT, mux::Controls::ToggleMenuFlyoutItem>> toggles;
};

static XamlMenuState* MenuOf(HWND top) {
    auto* t = (TopCtx*)GetPropW(top, kPropTop);
    return t ? t->menu : nullptr;
}

static bool ProCmd(HWND top, UINT id);

static bool XamlMenuOn(UINT id) {
    switch (id) {
        case kSysCmdId: return g_enabled.load();
        case kSysCmdMinimapId: return g_minimapEnabled.load();
        case kSysCmdPreviewId: return g_previewEnabled.load();
        case kSysCmdDiffId: return g_diffEnabled.load();
        case kSysCmdFolderTreeId: return g_folderEnabled.load();
        case kSysCmdIndentId: return g_indentEnabled.load();
        case kSysCmdMarkersId: return g_markersEnabled.load();
        case kSysCmdSyntaxId: return g_syntaxEnabled.load();
        case kSysCmdHScrollId: return g_hScroll.load();
        case kSysCmdMaximizeId: return g_maximizeOnOpen.load();
        case kSysCmdMmBarId: return g_mmOnlyScroll.load();
        case kSysCmdDfFollowId: return g_dfFollow.load();
        case kSysCmdDfOnlyId: return g_dfDiffOnly.load();
        case kSysCmdHlNoneId: return g_highlightStyle.load() == 0;
        case kSysCmdHlUnderlineId: return g_highlightStyle.load() == 1;
        case kSysCmdHlBoldId: return g_highlightStyle.load() == 2;
        case kSysCmdHlBothId: return g_highlightStyle.load() == 3;
        case kSysCmdHlFillId: return g_highlightStyle.load() == 4;
        case kSysCmdMmLineId: return g_mmClickLine.load();
        case kSysCmdMmPercentId: return !g_mmClickLine.load();
        case kSysCmdPaneMmId: return g_mmBeforePreview.load();
        case kSysCmdPanePvId: return !g_mmBeforePreview.load();
        default:
            for (const SbMenuItem& m : kSbMenuItems)
                if (m.id == id) return ((m.pro ? g_sbPro.load() : g_sbShown.load()) & m.bit) != 0;
            return false;
    }
}

static bool PreviewAvailable(HWND top) {
    std::lock_guard<std::mutex> lk(g_mutex);
    for (EditorCtx* e : g_editors) {
        if (GetAncestor(e->edit, GA_ROOT) != top) continue;
        return PreviewKind(DocName(e->edit)) != pvNone;
    }
    return false;
}

static bool XamlMenuEnabled(HWND top, UINT id) {
    switch (id) {
        case kSysCmdFolderTreeId: return !FolderRootGet().empty();
        case kSysCmdMmBarId: return g_minimapEnabled.load();
        case kSysCmdPreviewId: return g_previewEnabled.load() || PreviewAvailable(top);
        case kSysCmdDfFollowId: return g_diffEnabled.load();
        case kSysCmdDfOnlyId: return g_diffEnabled.load() && !g_dfFollow.load();
        default: return true;
    }
}

static void SyncXamlMenu(HWND top) {
    auto* ms = MenuOf(top);
    if (!ms) return;
    for (auto& p : ms->toggles) {
        try {
            p.second.IsChecked(XamlMenuOn(p.first));
            p.second.IsEnabled(XamlMenuEnabled(top, p.first));
        } catch (...) {
        }
    }
    try {
        if (ms->hl) ms->hl.IsEnabled(g_enabled.load());
        if (ms->click) ms->click.IsEnabled(g_minimapEnabled.load());
        if (ms->panes) ms->panes.IsEnabled(g_previewEnabled.load());
    } catch (...) {
    }
}

static void AddXamlToggle(XamlFlyoutItems const& items, HWND top,
                          std::vector<std::pair<UINT, mux::Controls::ToggleMenuFlyoutItem>>& toggles,
                          const wchar_t* text, UINT id) {
    mux::Controls::ToggleMenuFlyoutItem it;
    it.Text(text);
    it.IsChecked(XamlMenuOn(id));
    it.Click([top, id](auto&&, auto&&) {
        try {
            ProCmd(top, id);
            SyncXamlMenu(top);
        } catch (...) {
        }
    });
    items.Append(it);
    toggles.push_back({id, it});
}

static void AddXamlAction(XamlFlyoutItems const& items, HWND top, const wchar_t* text, UINT id) {
    mux::Controls::MenuFlyoutItem it;
    it.Text(text);
    it.Click([top, id](auto&&, auto&&) {
        try {
            ProCmd(top, id);
        } catch (...) {
        }
    });
    items.Append(it);
}

static void AddXamlSeparator(XamlFlyoutItems const& items) {
    items.Append(mux::Controls::MenuFlyoutSeparator{});
}

static void PlaceMenuButtons(mux::FrameworkElement const& bar, mux::Controls::Button const& pro,
                             mux::Controls::Button const& sc) {
    if (!bar || !pro || !sc) return;
    auto panel = mux::Media::VisualTreeHelper::GetParent(pro).try_as<mux::UIElement>();
    if (!panel) return;
    const double x = bar.TransformToVisual(panel).TransformPoint({0, 0}).X + bar.ActualWidth();
    auto pm = pro.Margin();
    if (pm.Left != x) {
        pm.Left = x;
        pro.Margin(pm);
    }
    const double sx = x + pro.ActualWidth() + 2;
    auto sm = sc.Margin();
    if (sm.Left != sx) {
        sm.Left = sx;
        sc.Margin(sm);
    }
}

static mux::Controls::Button MakeMenuButton(const wchar_t* text, mux::Controls::MenuFlyout fly) {
    mux::Controls::Button btn;
    btn.Content(winrt::box_value(winrt::hstring(text)));
    btn.MinHeight(32);
    btn.Padding({12, 0, 12, 0});
    btn.BorderThickness({0, 0, 0, 0});
    btn.Background(mux::Media::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
    btn.VerticalAlignment(mux::VerticalAlignment::Center);
    btn.HorizontalAlignment(mux::HorizontalAlignment::Left);
    try {
        fly.Placement(mux::Controls::Primitives::FlyoutPlacementMode::BottomEdgeAlignedLeft);
    } catch (...) {
    }
    btn.Flyout(fly);
    return btn;
}

static void FillScItems(mux::Controls::MenuFlyout const& sc) {
    struct Cat {
        const WCHAR* name;
        std::vector<std::pair<std::wstring, std::wstring>> rows;
    };
    std::vector<Cat> cats;
    {
        std::lock_guard<std::mutex> lk(g_scMutex);
        for (int cat = 0; cat < scCatCount; cat++) {
            const bool clickItem = cat == scCatMulti && g_mcClick;
            if (!ScCatHasItems(cat) && !clickItem) continue;
            Cat c{kScCatNames[cat], {}};
            for (const ScEntry& e : kScEntries) {
                if (e.cat != cat || !g_scBind[e.cmd].a.ok) continue;
                c.rows.push_back({e.name, g_scText[e.cmd]});
            }
            if (clickItem) c.rows.push_back({L"Insert Cursor at Click", L"Ctrl+Click"});
            cats.push_back(std::move(c));
        }
    }
    auto scItems = sc.Items();
    while (scItems.Size() > 0) scItems.RemoveAt(scItems.Size() - 1);
    for (auto& c : cats) {
        mux::Controls::MenuFlyoutSubItem sub;
        sub.Text(c.name);
        for (auto& r : c.rows) {
            mux::Controls::MenuFlyoutItem entry;
            entry.Text(winrt::hstring(r.first));
            entry.KeyboardAcceleratorTextOverride(winrt::hstring(r.second));
            entry.IsEnabled(false);
            sub.Items().Append(entry);
        }
        scItems.Append(sub);
    }
}

static void RemoveXamlMenu(HWND top) {
    auto* t = (TopCtx*)GetPropW(top, kPropTop);
    if (!t || !t->menu) return;
    XamlMenuState* ms = t->menu;
    t->menu = nullptr;
    try {
        if (ms->unTok.value && ms->pro) ms->pro.Unloaded(ms->unTok);
        if (ms->barTok.value) {
            if (auto bar = ms->bar.get()) bar.SizeChanged(ms->barTok);
        }
        if (ms->proTok.value && ms->pro) ms->pro.SizeChanged(ms->proTok);
        if (auto panel = ms->panel.get()) {
            for (mux::Controls::Button* b : {&ms->pro, &ms->scBtn}) {
                if (!*b) continue;
                uint32_t i = 0;
                if (panel.Children().IndexOf(*b, i)) panel.Children().RemoveAt(i);
            }
        }
    } catch (...) {
    }
    delete ms;
}

static void RequestMenuLayout(HWND top) {
    auto* t = (TopCtx*)GetPropW(top, kPropTop);
    if (!t) return;
    if (xu::g_hookState.load() == 2 || IsIconic(top)) return;
    const ULONGLONG now = GetTickCount64();
    if (now < t->menuLayoutAt || t->menuLayoutTries >= 5) return;
    t->menuLayoutAt = now + 1000;
    t->menuLayoutTries++;
    xu::RequestMenuLayout(top);
}

static bool BuildXamlMenu(HWND top) {
    auto* t = (TopCtx*)GetPropW(top, kPropTop);
    if (!t) return false;
    if (!xu::EnsureHooks(top)) {
        RequestMenuLayout(top);
        return false;
    }
    if (t->menu && t->menu->pro) {
        if (auto panel = t->menu->panel.get()) {
            uint32_t i = 0;
            if (panel.Children().IndexOf(t->menu->pro, i) && panel.Children().IndexOf(t->menu->scBtn, i)) {
                PlaceMenuButtons(t->menu->bar.get(), t->menu->pro, t->menu->scBtn);
                return true;
            }
        }
        RemoveXamlMenu(top);
    }
    mux::FrameworkElement bar{nullptr};
    for (HWND w : xu::IslandWindows(top, 2)) {
        try {
            auto root = xu::IslandRoot(top, w, 2);
            if (!root) continue;
            auto found = xu::FindNamed(root, L"MenuBar", 8);
            if (found && found.IsLoaded()) {
                bar = found;
                break;
            }
        } catch (...) {
        }
    }
    if (!bar) {
        RequestMenuLayout(top);
        return false;
    }
    mux::Controls::Grid grid{nullptr};
    mux::Controls::Panel panel{nullptr};
    try {
        auto parent = mux::Media::VisualTreeHelper::GetParent(bar);
        grid = parent.try_as<mux::Controls::Grid>();
        panel = parent.try_as<mux::Controls::Panel>();
    } catch (...) {
    }
    if (!grid || !panel) {
        RequestMenuLayout(top);
        return false;
    }

    XamlMenuState m;
    mux::Controls::MenuFlyout proFly;
    auto items = proFly.Items();

    AddXamlAction(items, top, kMenuTextOpenFolder, kSysCmdFolderOpenId);
    AddXamlToggle(items, top, m.toggles, kMenuTextFolderTree, kSysCmdFolderTreeId);
    AddXamlSeparator(items);
    AddXamlToggle(items, top, m.toggles, kMenuText, kSysCmdId);

    mux::Controls::MenuFlyoutSubItem hl;
    hl.Text(L"Current line highlight style");
    AddXamlToggle(hl.Items(), top, m.toggles, L"None", kSysCmdHlNoneId);
    AddXamlToggle(hl.Items(), top, m.toggles, L"Underline", kSysCmdHlUnderlineId);
    AddXamlToggle(hl.Items(), top, m.toggles, L"Bold", kSysCmdHlBoldId);
    AddXamlToggle(hl.Items(), top, m.toggles, L"Underline and bold", kSysCmdHlBothId);
    AddXamlToggle(hl.Items(), top, m.toggles, L"Filled", kSysCmdHlFillId);
    items.Append(hl);
    m.hl = hl;
    AddXamlSeparator(items);
    AddXamlToggle(items, top, m.toggles, kMenuTextMinimap, kSysCmdMinimapId);
    AddXamlToggle(items, top, m.toggles, L"Show only with scrollbar", kSysCmdMmBarId);

    mux::Controls::MenuFlyoutSubItem click;
    click.Text(L"Minimap click behavior");
    AddXamlToggle(click.Items(), top, m.toggles, L"Jump to line", kSysCmdMmLineId);
    AddXamlToggle(click.Items(), top, m.toggles, L"Jump to percentage", kSysCmdMmPercentId);
    items.Append(click);
    m.click = click;
    AddXamlSeparator(items);
    AddXamlToggle(items, top, m.toggles, kMenuTextPreview, kSysCmdPreviewId);

    mux::Controls::MenuFlyoutSubItem panes;
    panes.Text(L"Pane order");
    AddXamlToggle(panes.Items(), top, m.toggles, L"Editor > Minimap > Preview", kSysCmdPaneMmId);
    AddXamlToggle(panes.Items(), top, m.toggles, L"Editor > Preview > Minimap", kSysCmdPanePvId);
    items.Append(panes);
    m.panes = panes;
    AddXamlSeparator(items);
    AddXamlToggle(items, top, m.toggles, kMenuTextDiff, kSysCmdDiffId);
    AddXamlToggle(items, top, m.toggles, L"Scroll with the editor", kSysCmdDfFollowId);
    AddXamlToggle(items, top, m.toggles, L"Show only changed lines", kSysCmdDfOnlyId);
    AddXamlSeparator(items);

    mux::Controls::MenuFlyoutSubItem more;
    more.Text(L"More");
    AddXamlToggle(more.Items(), top, m.toggles, L"Indent Guides", kSysCmdIndentId);
    AddXamlToggle(more.Items(), top, m.toggles, L"Markers", kSysCmdMarkersId);
    AddXamlToggle(more.Items(), top, m.toggles, kMenuTextSyntax, kSysCmdSyntaxId);
    AddXamlToggle(more.Items(), top, m.toggles, L"Horizontal Scrolling", kSysCmdHScrollId);
    AddXamlToggle(more.Items(), top, m.toggles, L"Maximize on Open", kSysCmdMaximizeId);
    items.Append(more);

    mux::Controls::MenuFlyoutSubItem sb;
    sb.Text(L"Status Bar");
    for (const SbMenuItem& sbi : kSbMenuItems) AddXamlToggle(sb.Items(), top, m.toggles, sbi.name, sbi.id);
    items.Append(sb);

    mux::Controls::MenuFlyout scFly;
    FillScItems(scFly);

    m.pro = MakeMenuButton(L"Pro", proFly);
    m.scBtn = MakeMenuButton(L"Shortcuts", scFly);
    try {
        if (auto c = bar.try_as<mux::Controls::Control>()) {
            const double fs = c.FontSize();
            if (fs > 0) {
                m.pro.FontSize(fs);
                m.scBtn.FontSize(fs);
            }
        }
    } catch (...) {
    }

    try {
        const int span = std::max<int>(1, (int)grid.ColumnDefinitions().Size());
        const int row = mux::Controls::Grid::GetRow(bar);
        for (mux::Controls::Button* b : {&m.pro, &m.scBtn}) {
            mux::Controls::Grid::SetColumn(*b, 0);
            mux::Controls::Grid::SetColumnSpan(*b, span);
            mux::Controls::Grid::SetRow(*b, row);
        }
    } catch (...) {
    }
    m.panel = winrt::make_weak(panel);
    m.bar = winrt::make_weak(bar);
    t->menu = new XamlMenuState(std::move(m));
    XamlMenuState& ms = *t->menu;
    panel.Children().Append(ms.pro);
    panel.Children().Append(ms.scBtn);

    winrt::weak_ref<mux::FrameworkElement> wbar = ms.bar;
    winrt::weak_ref<mux::Controls::Button> wpro = winrt::make_weak(ms.pro);
    winrt::weak_ref<mux::Controls::Button> wsc = winrt::make_weak(ms.scBtn);
    try {
        ms.proTok = ms.pro.SizeChanged([wbar, wpro, wsc](auto&&, auto&&) {
            try {
                PlaceMenuButtons(wbar.get(), wpro.get(), wsc.get());
            } catch (...) {
            }
        });
        ms.barTok = bar.SizeChanged([wbar, wpro, wsc](auto&&, auto&&) {
            try {
                PlaceMenuButtons(wbar.get(), wpro.get(), wsc.get());
            } catch (...) {
            }
        });
    } catch (...) {
    }
    try {
        ms.unTok = ms.pro.Unloaded([top](auto&&, auto&&) {
            if (!g_unloading.load() && g_xamlMsg) PostMessageW(top, g_xamlMsg, 0, 0);
        });
    } catch (...) {
    }
    try {
        proFly.Opening([top](auto&&, auto&&) {
            try {
                SyncXamlMenu(top);
            } catch (...) {
            }
        });
    } catch (...) {
    }
    winrt::weak_ref<mux::Controls::MenuFlyout> wfly = winrt::make_weak(scFly);
    try {
        scFly.Opening([wfly](auto&&, auto&&) {
            try {
                if (auto f = wfly.get()) FillScItems(f);
            } catch (...) {
            }
        });
    } catch (...) {
    }
    PlaceMenuButtons(bar, ms.pro, ms.scBtn);
    t->menuLayoutAt = 0;
    t->menuLayoutTries = 0;
    SyncXamlMenu(top);
    return true;
}

static void WakeTop(HWND top) {
    std::lock_guard<std::mutex> lk(g_mutex);
    for (EditorCtx* e : g_editors) {
        if (GetAncestor(e->edit, GA_ROOT) != top) continue;
        if (!e->gutter) continue;
        InvalidateRect(e->gutter, nullptr, FALSE);
        WakeTick(e);
    }
}

static bool ProCmd(HWND top, UINT id) {
    for (const SbMenuItem& m : kSbMenuItems) {
        if (m.id != id) continue;
        if (m.pro) {
            g_sbPro = g_sbPro.load() ^ m.bit;
            Wh_SetIntValue(L"StatusProShow", g_sbPro.load());
        } else {
            g_sbShown = g_sbShown.load() ^ m.bit;
            Wh_SetIntValue(L"StatusShow", g_sbShown.load());
        }
        WakeTop(top);
        return true;
    }
    switch (id) {
        case kSysCmdIndentId: {
            const bool n = !g_indentEnabled.load();
            g_indentEnabled = n;
            Wh_SetIntValue(L"IndentGuides", n ? 1 : 0);
            break;
        }
        case kSysCmdMarkersId: {
            const bool n = !g_markersEnabled.load();
            g_markersEnabled = n;
            Wh_SetIntValue(L"Markers", n ? 1 : 0);
            break;
        }
        case kSysCmdHlNoneId:
            g_highlightStyle = 0;
            Wh_SetIntValue(L"HighlightStyle", 0);
            break;
        case kSysCmdHlUnderlineId:
            g_highlightStyle = 1;
            Wh_SetIntValue(L"HighlightStyle", 1);
            break;
        case kSysCmdHlBoldId:
            g_highlightStyle = 2;
            Wh_SetIntValue(L"HighlightStyle", 2);
            break;
        case kSysCmdHlBothId:
            g_highlightStyle = 3;
            Wh_SetIntValue(L"HighlightStyle", 3);
            break;
        case kSysCmdHlFillId:
            g_highlightStyle = 4;
            Wh_SetIntValue(L"HighlightStyle", 4);
            break;
        case kSysCmdMmBarId: {
            const bool n = !g_mmOnlyScroll.load();
            g_mmOnlyScroll = n;
            Wh_SetIntValue(L"MinimapOnlyWithScrollbar", n ? 1 : 0);
            break;
        }
        case kSysCmdMmLineId:
            g_mmClickLine = true;
            Wh_SetIntValue(L"MinimapClickLine", 1);
            break;
        case kSysCmdMmPercentId:
            g_mmClickLine = false;
            Wh_SetIntValue(L"MinimapClickLine", 0);
            break;
        case kSysCmdPaneMmId:
            g_mmBeforePreview = true;
            Wh_SetIntValue(L"MinimapBeforePreview", 1);
            break;
        case kSysCmdPanePvId:
            g_mmBeforePreview = false;
            Wh_SetIntValue(L"MinimapBeforePreview", 0);
            break;
        case kSysCmdDfFollowId: {
            const bool n = !g_dfFollow.load();
            g_dfFollow = n;
            Wh_SetIntValue(L"DiffFollow", n ? 1 : 0);
            break;
        }
        case kSysCmdDfOnlyId: {
            const bool n = !g_dfDiffOnly.load();
            g_dfDiffOnly = n;
            Wh_SetIntValue(L"DiffOnly", n ? 1 : 0);
            break;
        }
        case kSysCmdId:
            ToggleEnabled();
            break;
        case kSysCmdSyntaxId:
            ToggleSyntax();
            break;
        case kSysCmdHScrollId: {
            const bool n = !g_hScroll.load();
            g_hScroll = n;
            Wh_SetIntValue(L"HorizontalScroll", n ? 1 : 0);
            break;
        }
        case kSysCmdMaximizeId: {
            const bool n = !g_maximizeOnOpen.load();
            g_maximizeOnOpen = n;
            Wh_SetIntValue(L"MaximizeOnOpen", n ? 1 : 0);
            break;
        }
        case kSysCmdMinimapId:
            ToggleMinimap();
            break;
        case kSysCmdPreviewId:
            TogglePreview();
            break;
        case kSysCmdDiffId:
            ToggleDiff();
            break;
        case kSysCmdFolderOpenId: {
            std::wstring path;
            if (PickFolder(top, path)) {
                FolderRootSet(path);
                g_folderEnabled = true;
                Wh_SetStringValue(L"FolderTreeRoot", path.c_str());
                Wh_SetIntValue(L"FolderTreeVisible", 1);
            }
            break;
        }
        case kSysCmdFolderTreeId: {
            if (FolderRootGet().empty()) break;
            bool n = !g_folderEnabled.load();
            g_folderEnabled = n;
            Wh_SetIntValue(L"FolderTreeVisible", n ? 1 : 0);
            break;
        }
        default:
            return false;
    }
    FolderSyncTop(top);
    WakeTop(top);
    return true;
}

void AttachEditor(HWND edit);

static BOOL CALLBACK DiscoverProc(HWND h, LPARAM) {
    WCHAR cls[64];
    if (GetClassNameW(h, cls, 64) && IsRichEditName(cls) &&
        GetWindowThreadProcessId(h, nullptr) == GetCurrentThreadId()) {
        AttachEditor(h);
    }
    return TRUE;
}

static void ResetSbRetry(HWND top) {
    std::lock_guard<std::mutex> lk(g_mutex);
    for (EditorCtx* e : g_editors) {
        if (GetAncestor(e->edit, GA_ROOT) != top) continue;
        e->sbAgain = 0;
    }
}

static EditorCtx* EditorForFocus();
static void DropKbHookIfIdle();
static void RemoveKbHooks(DWORD onlyTid);

static LRESULT CALLBACK TopSubclassProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam,
                                        UINT_PTR, DWORD_PTR ref) {
    auto* t = (TopCtx*)ref;
    if (g_xamlMsg && msg == g_xamlMsg) {
        if (!g_unloading.load()) {
            try {
                xu::Sync(h);
            } catch (...) {
            }
            bool built = false;
            try {
                built = BuildXamlMenu(h);
            } catch (...) {
            }
            if (built) {
                KillTimer(h, kMenuTimer);  // [keep] mounted: no polling
                t->menuUntil = 0;
            } else {
                if (!t->menuUntil) t->menuUntil = GetTickCount64() + 5000;
                SetTimer(h, kMenuTimer, 250, nullptr);  // [keep] slow poll until mounted
            }
        }
        return 0;
    }
    switch (msg) {
        case WM_TIMER:
            if (wParam == kMenuTimer) {
                if (g_unloading.load()) {
                    KillTimer(h, kMenuTimer);
                    return 0;
                }
                bool mounted = false;
                try {
                    mounted = BuildXamlMenu(h);
                } catch (...) {
                }
                if (mounted || GetTickCount64() >= t->menuUntil) {
                    KillTimer(h, kMenuTimer);
                    t->menuUntil = 0;
                }
                return 0;
            }
            break;
        case WM_SIZE:
            if (wParam == SIZE_MINIMIZED) {
                t->iconic = true;
            } else if (t->iconic) {
                t->iconic = false;
                ResetSbRetry(h);
            }
            break;
        case WM_ACTIVATE:
            if (LOWORD(wParam) != WA_INACTIVE) {
                RemovePropW(h, kPropNewTop);
                ResetSbRetry(h);
                g_enabled = Wh_GetIntValue(L"Enabled", 1) != 0;
                g_minimapEnabled = Wh_GetIntValue(L"MinimapEnabled", 1) != 0;
                bool syn = Wh_GetIntValue(L"SyntaxEnabled", 1) != 0;
                if (syn != g_syntaxEnabled.load()) {
                    g_syntaxEnabled = syn;
                    g_syntaxEpoch++;
                }
                LoadPaneFlags();
            }
            break;
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
        case WM_DWMCOLORIZATIONCOLORCHANGED:
            g_themeEpoch++;
            break;
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            HWND under = WindowFromPoint(pt);
            EditorCtx* ec = under ? EditorForFocus() : nullptr;
            if (ec && ec->preview && ec->pv.df.view && IsWindow(ec->pv.df.view) && IsChild(ec->preview, under) &&
                under != ec->pv.rich &&
                (msg == WM_MOUSEHWHEEL ||
                 (GetKeyState(VK_SHIFT) < 0 && g_hScroll))) {
                SendMessageW(ec->pv.df.view, msg, wParam, lParam);
                return 0;
            }
            break;
        }
        case WM_SHOWWINDOW:
            if (wParam && g_maximizeOnOpen.load() && !IsZoomed(h) && GetPropW(h, kPropNewTop)) {
                RemovePropW(h, kPropNewTop);
                ShowWindow(h, SW_MAXIMIZE);
                return 0;
            }
            if (wParam) RemovePropW(h, kPropNewTop);
            break;
        case WM_NCDESTROY: {
            RemoveXamlMenu(h);
            xu::DropWindow(h, false);
            RemoveWindowSubclass(h, TopSubclassProc, kTopSubclassId);
            RemovePropW(h, kPropTop);
            RemovePropW(h, kPropNewTop);
            {
                std::lock_guard<std::mutex> lk(g_mutex);
                g_tops.erase(std::remove(g_tops.begin(), g_tops.end(), t), g_tops.end());
            }
            DropKbHookIfIdle();
            delete t;
            return DefSubclassProc(h, msg, wParam, lParam);
        }
    }
    return DefSubclassProc(h, msg, wParam, lParam);
}

static LRESULT CALLBACK KbHookProc(int nCode, WPARAM wParam, LPARAM lParam);

// [keep] one thread-specific keyboard hook per thread that owns a window/editor
static void InstallKbHook() {
    const DWORD tid = GetCurrentThreadId();
    std::lock_guard<std::mutex> lk(g_kbMutex);
    for (auto& p : g_kbHooks)
        if (p.first == tid) return;
    if (HHOOK h = SetWindowsHookExW(WH_KEYBOARD, KbHookProc, nullptr, tid))
        g_kbHooks.emplace_back(tid, h);
}

static void DropKbHookIfIdle() {
    const DWORD tid = GetCurrentThreadId();
    bool other = false;
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        for (auto* o : g_tops)
            if (IsWindow(o->hwnd) && GetWindowThreadProcessId(o->hwnd, nullptr) == tid) other = true;
    }
    if (!other) RemoveKbHooks(tid);
}

static void RemoveKbHooks(DWORD onlyTid) {
    std::lock_guard<std::mutex> lk(g_kbMutex);
    for (size_t i = 0; i < g_kbHooks.size();) {
        if (!onlyTid || g_kbHooks[i].first == onlyTid) {
            UnhookWindowsHookEx(g_kbHooks[i].second);
            g_kbHooks.erase(g_kbHooks.begin() + i);
        } else {
            i++;
        }
    }
}

static void AttachTop(HWND top) {
    if (!top || GetPropW(top, kPropTop)) return;
    auto* t = new TopCtx{top};
    if (!SetWindowSubclass(top, TopSubclassProc, kTopSubclassId, (DWORD_PTR)t)) {
        delete t;
        return;
    }
    SetPropW(top, kPropTop, (HANDLE)t);
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        g_tops.push_back(t);
    }
    InstallKbHook();
    EnumChildWindows(top, DiscoverProc, 0);
    if (g_maximizeOnOpen.load() && IsWindowVisible(top) && !IsZoomed(top) && GetPropW(top, kPropNewTop)) {
        RemovePropW(top, kPropNewTop);
        ShowWindow(top, SW_MAXIMIZE);
    }
}

static void DetachTop(TopCtx* t) {
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        auto it = std::find(g_tops.begin(), g_tops.end(), t);
        if (it == g_tops.end()) return;
        g_tops.erase(it);
    }
    HWND top = t->hwnd;
    if (IsWindow(top)) {
        KillTimer(top, kMenuTimer);  // [keep] stop the re-mount timer
        RemoveXamlMenu(top);  // [keep] remove the menu even if g_wins has no entry
        xu::DropWindow(top, true);
        RemoveWindowSubclass(top, TopSubclassProc, kTopSubclassId);
        RemovePropW(top, kPropTop);
        RemovePropW(top, kPropNewTop);
    }
    DropKbHookIfIdle();
    delete t;
}

static LRESULT CALLBACK EditSubclassProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam,
                                         UINT_PTR, DWORD_PTR ref);

static void DetachEditor(EditorCtx* c, bool windowDestroyed) {
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        auto it = std::find(g_editors.begin(), g_editors.end(), c);
        if (it == g_editors.end()) return;
        g_editors.erase(it);
    }
    ClearStatusOwner(c->edit);
    if (c->gutter) {
        KillTimer(c->gutter, kTickTimer);
        SetWindowLongPtrW(c->gutter, GWLP_USERDATA, 0);
        DestroyWindow(c->gutter);
        c->gutter = nullptr;
    }
    if (c->minimap) {
        if (GetCapture() == c->minimap) ReleaseCapture();
        SetWindowLongPtrW(c->minimap, GWLP_USERDATA, 0);
        DestroyWindow(c->minimap);
        c->minimap = nullptr;
    }
    if (c->dfMm) {
        if (GetCapture() == c->dfMm) ReleaseCapture();
        SetWindowLongPtrW(c->dfMm, GWLP_USERDATA, 0);
        DestroyWindow(c->dfMm);
        c->dfMm = nullptr;
    }
    if (c->folder) {
        DestroyWindow(c->folder);
        c->folder = nullptr;
    }
    c->fdW = 0;
    c->fdPlacement = {};
    Wv2Destroy(c);
    if (c->preview) {
        SetWindowLongPtrW(c->preview, GWLP_USERDATA, 0);
        DestroyWindow(c->preview);
        c->preview = nullptr;
    }
    if (c->edit && IsWindow(c->edit)) KillTimer(c->edit, kMcTimer);
    if (!windowDestroyed && IsWindow(c->edit)) {
        Deactivate(c);
        DeactivateMinimap(c);
        PreviewDeactivate(c);
        SyncScrollBars(c);
        RemoveWindowSubclass(c->edit, EditSubclassProc, kEditSubclassId);
        RemovePropW(c->edit, kPropEditor);
    }
    if (c->font) DeleteObject(c->font);
    if (c->fontBold) DeleteObject(c->fontBold);
    if (c->pvFont) DeleteObject(c->pvFont);
    delete c;
}

static void TickNow(EditorCtx* c) {
    // [keep] message-driven ticks also speed the timer up
    WakeTick(c);
    bool prev = c->inMsg;
    c->inMsg = true;
    FolderSync(c);
    if (c->active || c->mmActive)
        Tick(c);
    else
        SyntaxTick(c);
    SyncScrollBars(c);
    c->inMsg = prev;
}

static int EditorStepX(EditorCtx* c) {
    HWND h = c->edit;
    int w = 0;
    if (h && IsWindow(h)) {
        HDC dc = GetDC(h);
        if (dc) {
            HGDIOBJ old = SelectObject(dc, c->font ? c->font : (HFONT)GetStockObject(SYSTEM_FONT));
            if (old) {
                SIZE sz{};
                if (GetTextExtentPoint32W(dc, L"000", 3, &sz) && sz.cx > 0) w = sz.cx;
                SelectObject(dc, old);
            }
            ReleaseDC(h, dc);
        }
    }
    if (w <= 0) {
        int dpi = h ? (int)GetDpiForWindow(h) : 0;
        w = MulDiv(24, dpi > 0 ? dpi : 96, 96);
    }
    return w;
}

static int EditorMaxX(EditorCtx* c) {
    HWND h = c->edit;
    RECT cr{};
    GetClientRect(h, &cr);
    const LONG len = TextLenFast(h);
    SCROLLINFO si{sizeof(si)};
    si.fMask = SIF_RANGE | SIF_PAGE;
    if (GetScrollInfo(h, SB_HORZ, &si) && si.nMax > si.nMin && si.nPage > 0) {
        c->hMaxX = std::max(0, (int)si.nMax - (int)si.nPage);
        c->hMaxW = cr.right;
        c->hMaxLen = len;
        c->hMaxAt = GetTickCount64();
        return c->hMaxX;
    }
    if (c->hMaxAt && cr.right == c->hMaxW && len == c->hMaxLen) return c->hMaxX;
    POINT save{};
    SendMessageW(h, EM_GETSCROLLPOS, 0, (LPARAM)&save);
    SendMessageW(h, WM_SETREDRAW, FALSE, 0);
    SendMessageW(h, WM_HSCROLL, SB_RIGHT, 0);
    POINT end{};
    SendMessageW(h, EM_GETSCROLLPOS, 0, (LPARAM)&end);
    POINT back{save.x, save.y};
    SendMessageW(h, EM_SETSCROLLPOS, 0, (LPARAM)&back);
    SendMessageW(h, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(h, nullptr, FALSE);
    c->hMaxX = end.x < 900000 ? (int)end.x : -1;
    c->hMaxW = cr.right;
    c->hMaxLen = len;
    c->hMaxAt = GetTickCount64();
    return c->hMaxX;
}

static bool EditorScrollX(EditorCtx* c, int dx) {
    HWND h = c->edit;
    if (!h || !IsWindow(h) || dx == 0) return false;
    POINT sp{};
    SendMessageW(h, EM_GETSCROLLPOS, 0, (LPARAM)&sp);
    const int before = sp.x;
    const int maxX = EditorMaxX(c);
    int target = sp.x + dx;
    if (maxX >= 0 && target > maxX) target = maxX;
    if (target < 0) target = 0;
    POINT to{target, sp.y};
    if (target != sp.x) SendMessageW(h, EM_SETSCROLLPOS, 0, (LPARAM)&to);
    POINT now{};
    SendMessageW(h, EM_GETSCROLLPOS, 0, (LPARAM)&now);
    if (now.x == before && target != before) {
        SendMessageW(h, EM_LINESCROLL, dx > 0 ? 3 : -3, 0);
        SendMessageW(h, EM_GETSCROLLPOS, 0, (LPARAM)&now);
    }
    if (now.x == before) return false;
    c->pv.df.xManual = false;
    c->sigValid = false;
    c->synSigValid = false;
    TickNow(c);
    return true;
}

// Auto-close Pairs

static bool AutoPairCloseChar(WCHAR ch, WCHAR& close) {
    switch (ch) {
        case L'(': close = L')'; return true;
        case L'[': close = L']'; return true;
        case L'{': close = L'}'; return true;
        case L'"': close = L'"'; return true;
        case L'\'': close = L'\''; return true;
    }
    return false;
}

static WCHAR CharAtPos(HWND h, LONG pos) {
    if (pos < 0) return 0;
    WCHAR buf[3] = {};
    TEXTRANGEW tr{{pos, pos + 1}, buf};
    SendMessageW(h, EM_GETTEXTRANGE, 0, (LPARAM)&tr);
    return buf[0];
}

static bool AutoPairChar(EditorCtx* c, WCHAR ch) {
    HWND h = c->edit;
    if (!h || !IsWindow(h)) return false;
    CHARRANGE cr{};
    SendMessageW(h, EM_EXGETSEL, 0, (LPARAM)&cr);
    const bool isCloser = ch == L')' || ch == L']' || ch == L'}' || ch == L'"' || ch == L'\'';
    if (isCloser && cr.cpMin == cr.cpMax && CharAtPos(h, cr.cpMax) == ch) {
        CHARRANGE over{cr.cpMax + 1, cr.cpMax + 1};
        SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&over);
        return true;
    }
    WCHAR close = 0;
    if (!AutoPairCloseChar(ch, close)) return false;
    if ((ch == L'"' || ch == L'\'') && cr.cpMin == cr.cpMax) {
        const WCHAR prev = CharAtPos(h, cr.cpMin - 1);
        if (iswalnum(prev) || prev == L'_') return false;
    }
    std::wstring ins(1, ch);
    if (cr.cpMin != cr.cpMax) {
        std::vector<WCHAR> sel((size_t)(cr.cpMax - cr.cpMin) + 1, 0);
        SendMessageW(h, EM_GETSELTEXT, 0, (LPARAM)sel.data());
        ins += sel.data();
        ins += close;
        SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)ins.c_str());
        CHARRANGE cr2{cr.cpMin + 1, cr.cpMax + 1};
        SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&cr2);
    } else {
        ins += close;
        SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)ins.c_str());
        CHARRANGE cr2{cr.cpMin + 1, cr.cpMin + 1};
        SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&cr2);
    }
    c->textDirty = c->docStale = true;
    c->settle = 8;
    c->synSettle = 8;
    c->mkUserEdit = true;
    c->selUser = false;
    c->selProgUntil = GetTickCount64() + 500;
    TickNow(c);
    return true;
}

static void MultiCaretSync(EditorCtx* c) {
    std::sort(c->mc.begin(), c->mc.end());
    c->mc.erase(std::unique(c->mc.begin(), c->mc.end()), c->mc.end());
    if (c->mc.size() > 32) c->mc.resize(32);
}

static void McStartBlink(EditorCtx* c) {
    if (!c || !c->edit || !IsWindow(c->edit)) return;
    UINT ms = GetCaretBlinkTime();
    if (ms < 10) ms = 530;
    c->mcBlinkMs = ms;
    c->mcBlinkOn = true;
    KillTimer(c->edit, kMcTimer);
    SetTimer(c->edit, kMcTimer, ms, nullptr);
}

static void McStopBlink(EditorCtx* c) {
    if (!c) return;
    if (c->edit && IsWindow(c->edit)) KillTimer(c->edit, kMcTimer);
    c->mcBlinkOn = true;
}

static void MultiCaretRedraw(EditorCtx* c) {
    if (c && c->edit && IsWindow(c->edit)) {
        InvalidateRect(c->edit, nullptr, FALSE);
        UpdateWindow(c->edit);
    }
}

static void MultiCaretClear(EditorCtx* c) {
    if (c->mc.empty()) return;
    c->mc.clear();
    McStopBlink(c);
    if (c->mcCaretHidden && c->edit && IsWindow(c->edit)) { ShowCaret(c->edit); c->mcCaretHidden = false; }
    MultiCaretRedraw(c);
}

static bool MultiCaretAdd(EditorCtx* c, int dir) {
    HWND h = c->edit;
    if (!h || !IsWindow(h)) return false;
    CHARRANGE cr{};
    SendMessageW(h, EM_EXGETSEL, 0, (LPARAM)&cr);
    if (cr.cpMin != cr.cpMax) return false;
    POINT pt{};
    if (!PosFromChar(h, cr.cpMax, &pt)) return false;
    LONG base = cr.cpMax;
    for (LONG p : c->mc) {
        if (dir < 0 ? p < base : p > base) base = p;
    }
    const LONG lines = (LONG)SendMessageW(h, EM_GETLINECOUNT, 0, 0);
    LONG line = (LONG)SendMessageW(h, EM_LINEFROMCHAR, base, 0);
    if (line < 0) return false;
    for (LONG n = 0; n < lines; n++) {
        const LONG target = line + dir;
        if (target < 0 || target >= lines) return false;
        line = target;
        const LONG ls = (LONG)SendMessageW(h, EM_LINEINDEX, target, 0);
        if (ls < 0) return false;
        const LONG le = ls + (LONG)SendMessageW(h, EM_LINELENGTH, ls, 0);
        LONG at = le;
        for (LONG i = ls; i <= le; i++) {
            POINT q{};
            if (!PosFromChar(h, i, &q)) continue;
            if (q.x >= pt.x) {
                at = i;
                break;
            }
        }
        if (at == cr.cpMax) continue;
        bool dup = false;
        for (LONG p : c->mc) {
            if (p == at) {
                dup = true;
                break;
            }
        }
        if (dup) continue;
        c->mc.push_back(at);
        MultiCaretSync(c);
        McStartBlink(c);
        if (c->edit && IsWindow(c->edit)) { HideCaret(c->edit); c->mcCaretHidden = true; }
        MultiCaretRedraw(c);
        return true;
    }
    return false;
}

static void MultiCaretToggle(EditorCtx* c, int x, int y) {
    HWND h = c->edit;
    if (!h || !IsWindow(h)) return;
    const LONG len = TextLenFast(h);
    POINT pt{x, y};
    LONG at = (LONG)SendMessageW(h, EM_CHARFROMPOS, 0, (LPARAM)&pt);
    if (at > len) at = (LONG)LOWORD((DWORD)at);
    if (at < 0 || at > len) return;
    CHARRANGE cr{};
    SendMessageW(h, EM_EXGETSEL, 0, (LPARAM)&cr);
    if (at == cr.cpMax) return;
    for (size_t i = 0; i < c->mc.size(); i++) {
        if (c->mc[i] != at) continue;
        c->mc.erase(c->mc.begin() + (int)i);
        if (c->mc.empty()) {
            McStopBlink(c);
            if (c->mcCaretHidden && c->edit && IsWindow(c->edit)) { ShowCaret(c->edit); c->mcCaretHidden = false; }
        }
        MultiCaretRedraw(c);
        return;
    }
    c->mc.push_back(at);
    MultiCaretSync(c);
    McStartBlink(c);
    if (c->edit && IsWindow(c->edit)) { HideCaret(c->edit); c->mcCaretHidden = true; }
    MultiCaretRedraw(c);
}

static void MultiCaretFinish(EditorCtx* c, std::vector<LONG>& next, size_t pi) {
    HWND h = c->edit;
    const LONG keep = next[pi];
    next.erase(next.begin() + (int)pi);
    std::sort(next.begin(), next.end());
    next.erase(std::unique(next.begin(), next.end()), next.end());
    if (next.size() > 32) next.resize(32);
    c->mc = next;
    CHARRANGE s{keep, keep};
    SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&s);
    c->textDirty = c->docStale = true;
    c->settle = 8;
    c->synSettle = 8;
    c->mkUserEdit = true;
    c->selUser = false;
    c->selProgUntil = GetTickCount64() + 500;
    TickNow(c);
    if (!c->mc.empty()) {
        McStartBlink(c);
        if (c->edit && IsWindow(c->edit)) { HideCaret(c->edit); c->mcCaretHidden = true; }
    } else {
        McStopBlink(c);
        if (c->mcCaretHidden && c->edit && IsWindow(c->edit)) { ShowCaret(c->edit); c->mcCaretHidden = false; }
    }
    MultiCaretRedraw(c);
}

struct McEditGroup {
    IUnknown* doc = nullptr;
    explicit McEditGroup(HWND h) {
        IUnknown* ole = nullptr;
        if (!SendMessageW(h, EM_GETOLEINTERFACE, 0, (LPARAM)&ole) || !ole) return;
        static const GUID kIidTextDocument = {0x8CC497C0, 0xA1DF, 0x11CE, {0x80, 0x98, 0x00, 0xAA, 0x00, 0x47, 0xBE, 0x5D}};
        ole->QueryInterface(kIidTextDocument, (void**)&doc);
        ole->Release();
        if (doc) Call(20);
    }
    ~McEditGroup() {
        if (!doc) return;
        Call(21);
        doc->Release();
    }
    McEditGroup(const McEditGroup&) = delete;
    McEditGroup& operator=(const McEditGroup&) = delete;
    void Call(int slot) {
        using Fn = HRESULT(STDMETHODCALLTYPE*)(void*);
        ((Fn)(*(void***)doc)[slot])(doc);
    }
};

static bool MultiCaretType(EditorCtx* c, WCHAR ch) {
    if (c->mc.empty()) return false;
    HWND h = c->edit;
    if (!h || !IsWindow(h)) return false;
    CHARRANGE cr{};
    SendMessageW(h, EM_EXGETSEL, 0, (LPARAM)&cr);
    if (cr.cpMin != cr.cpMax) return false;
    std::vector<LONG> pts = c->mc;
    pts.push_back(cr.cpMax);
    std::sort(pts.begin(), pts.end());
    pts.erase(std::unique(pts.begin(), pts.end()), pts.end());
    size_t pi = 0;
    for (size_t i = 0; i < pts.size(); i++) {
        if (pts[i] == cr.cpMax) {
            pi = i;
            break;
        }
    }
    const std::wstring ins(1, ch);
    {
        McEditGroup grp(h);
        for (size_t i = pts.size(); i-- > 0;) {
            CHARRANGE s{pts[i], pts[i]};
            SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&s);
            SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)ins.c_str());
        }
    }
    std::vector<LONG> next;
    for (size_t i = 0; i < pts.size(); i++) next.push_back(pts[i] + 1 + (LONG)i);
    MultiCaretFinish(c, next, pi);
    return true;
}

static bool MultiCaretKey(EditorCtx* c, UINT vk) {
    if (c->mc.empty()) return false;
    if (vk != VK_RETURN && vk != VK_BACK && vk != VK_DELETE) return false;
    HWND h = c->edit;
    if (!h || !IsWindow(h)) return false;
    CHARRANGE cr{};
    SendMessageW(h, EM_EXGETSEL, 0, (LPARAM)&cr);
    if (cr.cpMin != cr.cpMax) return false;
    const LONG len = TextLenFast(h);
    std::vector<LONG> pts = c->mc;
    pts.push_back(cr.cpMax);
    std::sort(pts.begin(), pts.end());
    pts.erase(std::unique(pts.begin(), pts.end()), pts.end());
    size_t pi = 0;
    for (size_t i = 0; i < pts.size(); i++) {
        if (pts[i] == cr.cpMax) {
            pi = i;
            break;
        }
    }
    std::vector<LONG> next(pts.size(), 0);
    McEditGroup grp(h);
    if (vk == VK_RETURN) {
        const std::wstring ins(1, L'\r');
        for (size_t i = pts.size(); i-- > 0;) {
            CHARRANGE s{pts[i], pts[i]};
            SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&s);
            SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)ins.c_str());
        }
        for (size_t i = 0; i < pts.size(); i++) next[i] = pts[i] + 1 + (LONG)i;
    } else {
        struct McDel {
            LONG s, e;
        };
        std::vector<McDel> del;
        for (LONG p : pts) {
            if (vk == VK_BACK) {
                if (p > 0) del.push_back({p - 1, p});
            } else if (p < len) {
                del.push_back({p, p + 1});
            }
        }
        std::sort(del.begin(), del.end(), [](const McDel& a, const McDel& b) { return a.s > b.s; });
        std::vector<McDel> merged;
        for (const McDel& r : del) {
            if (!merged.empty() && r.e >= merged.back().s) {
                if (r.s < merged.back().s) merged.back().s = r.s;
            } else {
                merged.push_back(r);
            }
        }
        for (const McDel& r : merged) {
            CHARRANGE s{r.s, r.e};
            SendMessageW(h, EM_EXSETSEL, 0, (LPARAM)&s);
            SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)L"");
        }
        for (size_t i = 0; i < pts.size(); i++) {
            LONG n = 0;
            for (const McDel& r : merged)
                if (r.s < pts[i]) n += r.e - r.s;
            next[i] = pts[i] - n;
        }
    }
    MultiCaretFinish(c, next, pi);
    return true;
}

static LRESULT CALLBACK EditSubclassProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam,
                                         UINT_PTR, DWORD_PTR ref) {
    auto* c = (EditorCtx*)ref;
    if (msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN) {
        if (ScHandleKey(c, (UINT)wParam)) return 0;
        if (MultiCaretKey(c, (UINT)wParam)) return 0;
    }
    if (msg == WM_CHAR && GetTickCount64() <= c->scSwallow) return 0;
    if (msg == WM_CHAR && wParam >= 0x20 && wParam < 0x10000 &&
        (GetKeyState(VK_CONTROL) >= 0 || GetKeyState(VK_MENU) < 0)) {
        if (MultiCaretType(c, (WCHAR)wParam)) return 0;
        if (g_autoPairs && AutoPairChar(c, (WCHAR)wParam)) return 0;
    }
    const bool ctrlClick = g_scEnabled && g_mcClick;
    if (msg == WM_LBUTTONDOWN && ctrlClick && (GetAsyncKeyState(VK_CONTROL) < 0)) {
        MultiCaretToggle(c, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        c->actText = L"Shortcut: Insert Cursor at Click";
        c->actUntil = GetTickCount64() + 4000;
        return 0;
    }
    if (msg == WM_KEYDOWN || msg == WM_CHAR || msg == WM_MOUSEWHEEL || msg == WM_LBUTTONDOWN) SetStatusOwner(h);
    if (msg == WM_CHAR || msg == WM_LBUTTONDOWN || msg == WM_LBUTTONUP || msg == WM_LBUTTONDBLCLK ||
        (msg == WM_MOUSEMOVE && (wParam & MK_LBUTTON))) {
        c->selUser = true; c->selProgUntil = 0;
    }
    if (msg == WM_LBUTTONDOWN && !(ctrlClick && (GetAsyncKeyState(VK_CONTROL) < 0))) MultiCaretClear(c);
    if ((msg == WM_MOUSEWHEEL || msg == WM_MOUSEHWHEEL) && c->pv.df.view && IsWindow(c->pv.df.view) && c->preview) {
        POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        HWND under = WindowFromPoint(pt);
        const bool overPane = under && under != c->pv.rich && IsChild(c->preview, under) != 0;
        const bool wantX =
            msg == WM_MOUSEHWHEEL || (GetKeyState(VK_SHIFT) < 0 && g_hScroll);
        if (overPane && wantX) {
            SendMessageW(c->pv.df.view, msg, wParam, lParam);
            return 0;
        }
    }
    if (msg == WM_MOUSEWHEEL && g_hScroll && (GetKeyState(VK_SHIFT) < 0)) {
        const int steps = GET_WHEEL_DELTA_WPARAM(wParam) / WHEEL_DELTA;
        if (steps) EditorScrollX(c, -steps * EditorStepX(c));
        return 0;
    }
    switch (msg) {
        case WM_PAINT: {
            tl_paintSigDone = false;
            LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
            return r;
        }
        case WM_NCDESTROY: {
            RemoveWindowSubclass(h, EditSubclassProc, kEditSubclassId);
            RemovePropW(h, kPropEditor);
            LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
            DetachEditor(c, true);
            return r;
        }
        case WM_KEYDOWN: {
            if (wParam == VK_ESCAPE || wParam == VK_LEFT || wParam == VK_RIGHT || wParam == VK_UP ||
                wParam == VK_DOWN || wParam == VK_HOME || wParam == VK_END || wParam == VK_PRIOR ||
                wParam == VK_NEXT)
                MultiCaretClear(c);
            if (wParam != VK_F3) { c->selUser = true; c->selProgUntil = 0; }
            if (GetKeyState(VK_CONTROL) < 0 && (wParam == 'Z' || wParam == 'Y')) c->undoAt = GetTickCount64();
            if (wParam == VK_DELETE || GetKeyState(VK_CONTROL) < 0) {
                c->textDirty = c->docStale = true;
                c->settle = 8;
                c->synSettle = 8;
                c->synChangeTick = GetTickCount64();
            }
            if (wParam == VK_RETURN || wParam == VK_BACK || wParam == VK_DELETE) {
                c->settle = 8;
                c->mkUserEdit = true;
                c->synChangeTick = GetTickCount64();
                c->dirtyVal = true;
                c->dirtyAt = GetTickCount64();
                c->dirtyKnown = true;
            }
            LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
            if (TextLenFast(h) > 200000) {
                c->synSigValid = false;
                WakeTick(c);
            } else {
                TickNow(c);
            }
            return r;
        }
        case WM_CHAR:
        case WM_PASTE:
        case WM_CUT:
        case WM_CLEAR:
        case WM_UNDO:
        case EM_UNDO:
        case EM_REDO:
        case WM_SETTEXT:
        case EM_REPLACESEL:
        case EM_SETTEXTEX:
        case EM_STREAMIN:
        case WM_IME_COMPOSITION: {
            const bool act = msg == WM_UNDO || msg == EM_UNDO || msg == EM_REDO || msg == WM_PASTE ||
                             msg == WM_CUT || msg == WM_CLEAR;
            if (msg == WM_PASTE || msg == WM_CUT || msg == WM_CLEAR || msg == WM_UNDO || msg == EM_UNDO ||
                msg == EM_REDO || msg == WM_SETTEXT || msg == EM_SETTEXTEX || msg == EM_STREAMIN ||
                msg == WM_IME_COMPOSITION)
                MultiCaretClear(c);
            if (msg == WM_UNDO || msg == EM_UNDO || msg == EM_REDO) c->undoAt = GetTickCount64();
            const LONG len0 = act ? TextLenFast(h) : 0;
            c->textDirty = c->docStale = true;
            c->settle = 8;
            c->synSettle = 8;
            c->synChangeTick = GetTickCount64();
            if (msg == WM_SETTEXT || msg == EM_SETTEXTEX || msg == EM_STREAMIN) {
                c->mkReload = true;
                c->gutterKnown = false;
                c->totalLogical = 1;
            } else {
                c->mkUserEdit = true;
                c->dirtyVal = true;
                c->dirtyAt = GetTickCount64();
                c->dirtyKnown = true;
            }
            LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
            if (act) {
                const LONG len1 = TextLenFast(h);
                const int n = (int)(len1 > len0 ? len1 - len0 : len0 - len1);
                const WCHAR* label = msg == EM_REDO     ? L"Redo"
                                     : msg == WM_PASTE  ? L"Paste"
                                     : msg == WM_CUT    ? L"Cut"
                                     : msg == WM_CLEAR  ? L"Clear"
                                                        : L"Undo";
                if (n > 0) SetActivity(c, label, n);
            }
            if (msg == WM_SETTEXT || msg == EM_SETTEXTEX || msg == EM_STREAMIN) {
                c->dirtyVal = false;
                c->dirtyAt = GetTickCount64();
                c->dirtyKnown = true;
                c->titleAt = 0;
                WakeTick(c);
                return r;
            }
            if (TextLenFast(h) > 200000) {
                c->synSigValid = false;
                WakeTick(c);
            } else {
                TickNow(c);
            }
            return r;
        }
        case WM_VSCROLL:
        case WM_MOUSEWHEEL:
        case EM_LINESCROLL:
        case EM_SCROLL:
        case EM_SETSCROLLPOS:
        case EM_SETZOOM: {
            LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
            c->sigValid = false;
            c->synSigValid = false;
            TickNow(c);
            return r;
        }
        case EM_SETTARGETDEVICE: {
            LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
            c->wrapW = -1;
            c->wrapCacheRev = ~0u;
            c->liveLines = 0;
            c->linesLen = -1;
            c->sigValid = false;
            c->synSigValid = false;
            if (wParam == 0) {
                c->wrapOn = (lParam == 0);
                c->wrapKnown = true;
                c->wrapCheckAt = GetTickCount64();
            } else {
                c->wrapKnown = false;
            }
            TickNow(c);
            return r;
        }
        case WM_SIZE:
        case WM_MOVE:
        case WM_WINDOWPOSCHANGED:
        case WM_SHOWWINDOW: {
            LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
            if (msg == WM_SIZE) c->sizeTick = GetTickCount64();
            if ((c->active || c->mmActive || c->pvActive) && c->rectFallback && msg == WM_SIZE)
                ApplyRect(c, LeftInset(c), RightInset(c));
            TickNow(c);
            return r;
        }
        // [keep] selection moves also wake the timer (else a click shows up only on the next slow tick)
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
        case EM_SETSEL:
        case EM_EXSETSEL: {
            LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
            WakeTick(c);
            return r;
        }
        case WM_KILLFOCUS: {
            MultiCaretClear(c);
            return DefSubclassProc(h, msg, wParam, lParam);
        }
        case WM_SETFOCUS: {
            SetStatusOwner(h);
            c->sbMatch = false;
            LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
            if (!c->mc.empty() && c->edit && IsWindow(c->edit)) {
                HideCaret(c->edit);
                c->mcCaretHidden = true;
            } else if (c->mcCaretHidden && c->edit && IsWindow(c->edit)) {
                ShowCaret(c->edit);
                c->mcCaretHidden = false;
            }
            WakeTick(c);
            return r;
        }
        case WM_MOUSEMOVE: {
            LRESULT r = DefSubclassProc(h, msg, wParam, lParam);
            if (wParam & MK_LBUTTON) WakeTick(c);
            return r;
        }
        case WM_TIMER: {
            if (wParam == kMcTimer && c && !c->mc.empty()) {
                c->mcBlinkOn = !c->mcBlinkOn;
                MultiCaretRedraw(c);
                return 0;
            }
            break;
        }
    }
    return DefSubclassProc(h, msg, wParam, lParam);
}

void AttachEditor(HWND edit) {
    if (g_unloading.load() || GetPropW(edit, kPropEditor)) return;
    if (!(GetWindowLongPtrW(edit, GWL_STYLE) & ES_MULTILINE)) return;
    HWND parent = GetParent(edit);
    if (!parent || IsPreviewHost(parent)) return;

    auto* c = new EditorCtx();
    c->edit = edit;
    c->uiThread = GetCurrentThreadId();
    if (!SetWindowSubclass(edit, EditSubclassProc, kEditSubclassId, (DWORD_PTR)c)) {
        delete c;
        return;
    }
    SetPropW(edit, kPropEditor, (HANDLE)c);
    InstallKbHook();  // [keep] hook the editor's own thread
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        g_editors.push_back(c);
    }

    // [keep] only created if the class registered; uses the mod's module handle
    if (g_gutterClassOk.load())
        c->gutter = CreateWindowExW(WS_EX_NOPARENTNOTIFY, kGutterClass, L"",
                                    WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 0, 0, parent, nullptr,
                                    g_hInst, c);
    // [keep] start fast for a warm-up; Tick() then picks the rate
    c->fastUntil = GetTickCount64() + kTickStartMs;
    SetTickRate(c, kTickFastMs);

    // [keep] skipped if the minimap class did not register
    if (g_minimapClassOk.load())
        c->minimap = CreateWindowExW(WS_EX_NOPARENTNOTIFY, kMinimapClass, L"",
                                     WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 0, 0, parent, nullptr,
                                     g_hInst, c);
    if (g_previewClassOk.load())
        c->preview = CreateWindowExW(WS_EX_NOPARENTNOTIFY, kPreviewClass, L"", WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
                                     0, 0, 0, 0, parent, nullptr, g_hInst, c);

    HWND top = GetAncestor(edit, GA_ROOT);
    if (g_diffMmClassOk.load())
        c->dfMm = CreateWindowExW(WS_EX_NOPARENTNOTIFY, kDiffMmClass, L"", WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 0, 0,
                                  parent, nullptr, g_hInst, c);
    if (top && top != edit) {
        WCHAR cls[32];
        if (GetClassNameW(top, cls, 32) && _wcsicmp(cls, L"Notepad") == 0) AttachTop(top);
    }
}

using GlyphFn = void(STDMETHODCALLTYPE*)(void*, D2D1_POINT_2F, const DWRITE_GLYPH_RUN*, void*,
                                         DWRITE_MEASURING_MODE);

struct ModRange {
    uintptr_t base, end;
    bool riched;
};
struct FaceMap {
    IDWriteFontFace* face;  // [keep] typed (was void*)
    std::unordered_map<UINT16, WCHAR> rev;
};
static std::mutex g_synMutex;
static std::vector<ModRange> g_ranges;
static std::vector<FaceMap*> g_faces;

static bool CallerIsRiched(void* ra) {
    uintptr_t a = (uintptr_t)ra;
    std::lock_guard<std::mutex> lk(g_synMutex);
    for (const auto& r : g_ranges)
        if (a >= r.base && a < r.end) return r.riched;
    HMODULE hm = nullptr;
    bool riched = false;
    uintptr_t base = a, end = a + 1;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)ra, &hm) &&
        hm) {
        auto dos = (PIMAGE_DOS_HEADER)hm;
        auto nt = (PIMAGE_NT_HEADERS)((BYTE*)hm + dos->e_lfanew);
        base = (uintptr_t)hm;
        end = base + nt->OptionalHeader.SizeOfImage;
        WCHAR path[MAX_PATH] = {};
        GetModuleFileNameW(hm, path, MAX_PATH);
        const WCHAR* b = wcsrchr(path, L'\\');
        riched = _wcsicmp(b ? b + 1 : path, L"riched20.dll") == 0;
    }
    g_ranges.push_back({base, end, riched});
    return riched;
}

// [keep] typed COM calls instead of raw vtable slots
static bool DecodeRun(const DWRITE_GLYPH_RUN* run, std::wstring& S) {
    std::lock_guard<std::mutex> lk(g_synMutex);
    IDWriteFontFace* face = run->fontFace;
    FaceMap* fm = nullptr;
    for (FaceMap* f : g_faces)
        if (f->face == face) {
            fm = f;
            break;
        }
    if (!fm) {
        if (g_faces.size() >= 16) {
            g_faces.front()->face->Release();
            delete g_faces.front();
            g_faces.erase(g_faces.begin());
        }
        fm = new FaceMap();
        fm->face = face;
        face->AddRef();
        std::vector<UINT32> cps;
        for (UINT32 cp = 0x20; cp <= 0x7E; cp++) cps.push_back(cp);
        for (UINT32 cp = 0xA0; cp <= 0x17F; cp++) cps.push_back(cp);
        std::vector<UINT16> gl(cps.size(), 0);
        if (SUCCEEDED(face->GetGlyphIndices(cps.data(), (UINT32)cps.size(), gl.data()))) {
            for (size_t i = 0; i < cps.size(); i++)
                if (gl[i]) fm->rev.emplace(gl[i], (WCHAR)cps[i]);
        }
        g_faces.push_back(fm);
    }
    S.assign(run->glyphCount, L'\0');
    UINT32 unknown = 0;
    for (UINT32 i = 0; i < run->glyphCount; i++) {
        auto it = fm->rev.find(run->glyphIndices[i]);
        if (it == fm->rev.end()) {
            S[i] = 0xFFFF;
            unknown++;
        } else {
            S[i] = it->second;
        }
    }
    return unknown * 2 <= run->glyphCount;
}

static D2D1_COLOR_F SynColor(bool dark, int k) {
    const uint32_t v = (dark ? g_synDark : g_synLight)[k].load(std::memory_order_relaxed);
    D2D1_COLOR_F col;
    col.r = ((v >> 16) & 0xFF) / 255.0f;
    col.g = ((v >> 8) & 0xFF) / 255.0f;
    col.b = (v & 0xFF) / 255.0f;
    col.a = 1.0f;
    return col;
}

static thread_local LONG tl_synDrift = 0;

static EditorCtx* CurrentEditor() {
    DWORD tid = GetCurrentThreadId();
    std::lock_guard<std::mutex> lk(g_mutex);
    tl_synDrift = 0;
    for (EditorCtx* c : g_editors) {
        if (c->uiThread != tid || !c->shown) continue;
        if (c->lang < 0) continue;
        if (c->snap.empty()) continue;
        if (c->cls.size() != c->docText.size()) continue;
        LONG drift = c->docSynLen - c->synLen;
        if (drift < 0) drift = -drift;
        if (drift > 4096) continue;
        tl_synDrift = drift;
        return c;
    }
    return nullptr;
}

static LONG FindInRow(const EditorCtx* c, const SnapRow& r, const std::wstring& S, double estCol) {
    LONG n = (LONG)S.size();
    LONG end = std::min<LONG>(r.end, (LONG)c->docText.size());
    LONG best = -1;
    double bestD = 1e18;
    LONG start = std::max<LONG>(r.idx - tl_synDrift, 0);
    // [keep] rows over 4096 chars search only a +-1024 window around the estimated column
    constexpr LONG kFindFullRowMax = 4096;
    constexpr LONG kFindWindow = 1024;
    if (end - start > kFindFullRowMax) {
        LONG center = (LONG)std::clamp<double>((double)r.idx + estCol, (double)start, (double)end);
        start = std::max<LONG>(start, center - kFindWindow);
        end = std::min<LONG>(end, center + kFindWindow + n);
    }
    for (LONG p = start; p + n <= end; p++) {
        bool ok = true;
        for (LONG k = 0; k < n; k++) {
            WCHAR s = S[(size_t)k];
            if (s != 0xFFFF && s != c->docText[(size_t)(p + k)]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            double d = std::fabs((double)(p - r.idx) - estCol);
            if (d < bestD) {
                bestD = d;
                best = p;
            }
        }
    }
    return best;
}

static LONG FindInRowPrefix(const EditorCtx* c, const SnapRow& r, const std::wstring& S, double estCol,
                            LONG& outLen) {
    LONG n = (LONG)S.size();
    LONG end = std::min<LONG>(r.end, (LONG)c->docText.size());
    LONG start = std::max<LONG>(r.idx - tl_synDrift, 0);
    constexpr LONG kFindFullRowMax = 4096;
    constexpr LONG kFindWindow = 1024;
    if (end - start > kFindFullRowMax) {
        LONG center = (LONG)std::clamp<double>((double)r.idx + estCol, (double)start, (double)end);
        start = std::max<LONG>(start, center - kFindWindow);
        end = std::min<LONG>(end, center + kFindWindow + n);
    }
    LONG best = -1;
    LONG bestLen = 0;
    double bestD = 1e18;
    for (LONG p = start; p < end; p++) {
        LONG m = 0;
        LONG lim = std::min<LONG>(n, end - p);
        while (m < lim) {
            WCHAR s = S[(size_t)m];
            if (s != 0xFFFF && s != c->docText[(size_t)(p + m)]) break;
            m++;
        }
        if (m < 2) continue;
        double d = std::fabs((double)(p - r.idx) - estCol);
        if (m > bestLen || (m == bestLen && d < bestD)) {
            bestLen = m;
            bestD = d;
            best = p;
        }
    }
    outLen = bestLen;
    return best;
}

static bool TryColorRun(void* self, D2D1_POINT_2F o, const DWRITE_GLYPH_RUN* run, void* brush,
                        DWRITE_MEASURING_MODE mode, GlyphFn orig) {
    EditorCtx* c = CurrentEditor();
    if (!c) return false;
    if (!g_syntaxEnabled.load()) return false;

    std::wstring S;
    if (!DecodeRun(run, S)) return false;
    const LONG n = (LONG)S.size();
    if (!tl_paintSigDone) {
        tl_paintSigDone = true;
        LONG vFirst = (LONG)SendMessageW(c->edit, EM_GETFIRSTVISIBLELINE, 0, 0);
        POINT vSc{};
        SendMessageW(c->edit, EM_GETSCROLLPOS, 0, (LPARAM)&vSc);
        DWORD vS = 0, vE = 0;
        SendMessageW(c->edit, EM_GETSEL, (WPARAM)&vS, (LPARAM)&vE);
        LONG vLen = TextLenFast(c->edit);
        if (!c->synSigValid || vLen != c->synWinLen || vFirst != c->synFirst || vSc.y != c->synScroll.y ||
            vS != c->synSelS || vE != c->synSelE) {
            c->synFirst = vFirst;
            c->synScroll = vSc;
            c->synSelS = vS;
            c->synSelE = vE;
            c->synSigValid = true;
            BuildSnapshot(c);
        }
    }

    // [keep] typed COM calls instead of vtable slots 52 / 31
    auto* rt = static_cast<ID2D1RenderTarget*>(self);
    float dpiX = 96.f, dpiY = 96.f;
    rt->GetDpi(&dpiX, &dpiY);
    D2D1_MATRIX_3X2_F mt = {.m11=1.f, .m12=0.f, .m21=0.f, .m22=1.f, .dx=0.f, .dy=0.f};
    rt->GetTransform(&mt);
    double scale = dpiX > 0 ? dpiX / 96.0 : 1.0;
    double xPx = (o.x * mt._11 + o.y * mt._21 + mt._31) * scale;
    double yPx = (o.x * mt._12 + o.y * mt._22 + mt._32) * scale;
    double advPx = run->glyphAdvances[0] * scale;

    if (!c->offValid) {
        c->baseOff = 0.85 * run->fontEmSize * scale;
        c->offValid = true;
    }

    const std::vector<SnapRow>& rows = c->snap;
    double target = yPx - c->baseOff;
    int k = -1;
    double bestDy = 1e18;
    for (int i = 0; i < (int)rows.size(); i++) {
        double d = std::fabs(rows[(size_t)i].y - target);
        if (d < bestDy) {
            bestDy = d;
            k = i;
        }
    }
    const bool staleDoc = c->docStale || c->docSynLen != c->synLen;
    const bool useWin = staleDoc && !c->winText.empty() && c->winCls.size() == c->winText.size();
    bool fromWin = useWin;
    LONG found = -1;
    int foundRow = -1;
    bool trusted = false;
    LONG have = n;
    if (useWin) {
        if (k >= 0 && bestDy <= c->snapPitch * 1.5) {
            const SnapRow& r = rows[(size_t)k];
            LONG w0 = std::max<LONG>(r.idx - c->winStart, 0);
            LONG w1 = std::min<LONG>(r.end - c->winStart, (LONG)c->winText.size());
            double estCol = advPx > 0 ? (xPx - r.x) / advPx : 0.0;
            LONG center = (LONG)std::lround((double)w0 + estCol);
            if (w1 > w0) {
                LONG lo = w0, hi = w1;
                if (w1 - w0 > 4096) {
                    lo = std::max<LONG>(w0, center - 1024);
                    hi = std::min<LONG>(w1, center + 1024 + n);
                }
                LONG bestP = -1, bestLen = 0;
                double bestD = 1e18;
                for (LONG p = lo; p + n <= hi; p++) {
                    bool ok = true;
                    for (LONG j = 0; j < n; j++) {
                        WCHAR s = S[(size_t)j];
                        if (s != 0xFFFF && s != c->winText[(size_t)(p + j)]) {
                            ok = false;
                            break;
                        }
                    }
                    if (ok) {
                        double d = std::fabs((double)(p - w0) - estCol);
                        if (d < bestD) {
                            bestD = d;
                            bestP = p;
                            bestLen = n;
                        }
                    }
                }
                if (bestP < 0) {
                    for (LONG p = lo; p < hi; p++) {
                        LONG m = 0;
                        LONG lim = std::min<LONG>(n, hi - p);
                        while (m < lim) {
                            WCHAR s = S[(size_t)m];
                            if (s != 0xFFFF && s != c->winText[(size_t)(p + m)]) break;
                            m++;
                        }
                        if (m == 0) continue;
                        double d = std::fabs((double)(p - w0) - estCol);
                        if (m > bestLen || (m == bestLen && d < bestD)) {
                            bestLen = m;
                            bestD = d;
                            bestP = p;
                        }
                    }
                }
                if (bestP >= 0 && bestLen == n) {
                    found = bestP;
                    foundRow = k;
                    have = bestLen;
                    trusted = (bestD <= 1.0);
                }
            }
        }
    }
    if (!fromWin || found < 0) {
    fromWin = false;
    if (found < 0 && k >= 0 && bestDy <= c->snapPitch * 1.5) {
        static const int kOrder[5] = {0, -1, 1, -2, 2};
        int matches = 0;
        for (int oi = 0; oi < 5; oi++) {
            int r = k + kOrder[oi];
            if (r < 0 || r >= (int)rows.size()) continue;
            double estCol = advPx > 0 ? (xPx - rows[(size_t)r].x) / advPx : 0.0;
            LONG p = FindInRow(c, rows[(size_t)r], S, estCol);
            if (p >= 0) {
                matches++;
                if (found < 0) {
                    found = p;
                    foundRow = r;
                }
                if (oi == 0) break;
            }
        }
        trusted = (foundRow == k) || (matches == 1 && n >= 4);
    }

    if (found < 0) {
        int matches = 0;
        double bestD = 1e18;
        LONG bestP = -1;
        int bestRow = -1;
        for (int r = 0; r < (int)rows.size(); r++) {
            double estCol = advPx > 0 ? (xPx - rows[(size_t)r].x) / advPx : 0.0;
            LONG p = FindInRow(c, rows[(size_t)r], S, estCol);
            if (p >= 0) {
                matches++;
                double d = std::fabs(rows[(size_t)r].y - target);
                if (d < bestD) {
                    bestD = d;
                    bestP = p;
                    bestRow = r;
                }
            }
        }
        if (matches > 0 && (n >= 4 || matches == 1)) {
            found = bestP;
            foundRow = bestRow;
        }
        trusted = (matches == 1 && n >= 4);
    }
    if (found < 0 && k >= 0) {
        static const int kOrderP[5] = {0, -1, 1, -2, 2};
        LONG bestLen = 0;
        double bestD = 1e18;
        for (int oi = 0; oi < 5; oi++) {
            int r = k + kOrderP[oi];
            if (r < 0 || r >= (int)rows.size()) continue;
            double estCol = advPx > 0 ? (xPx - rows[(size_t)r].x) / advPx : 0.0;
            LONG len = 0;
            LONG p = FindInRowPrefix(c, rows[(size_t)r], S, estCol, len);
            if (p < 0 || len < 2) continue;
            double d = std::fabs((double)(p - rows[(size_t)r].idx) - estCol);
            if (d > (double)n + 64.0) continue;
            if (len > bestLen || (len == bestLen && d < bestD)) {
                bestLen = len;
                bestD = d;
                found = p;
                foundRow = r;
                have = len;
                trusted = false;
            }
        }
    }
    if (found < 0 && k >= 0 && bestDy <= c->snapPitch * 1.5) {
        LONG delta = c->synLen - c->docSynLen;
        double estCol = advPx > 0 ? (xPx - rows[(size_t)k].x) / advPx : 0.0;
        LONG p = rows[(size_t)k].idx + (LONG)std::lround(estCol);
        LONG q = p - delta;
        if (q >= 0 && (size_t)q < c->cls.size()) {
            found = q;
            foundRow = k;
            have = std::min<LONG>(n, (LONG)c->cls.size() - q);
            trusted = false;
        }
    }
    }
    if (found < 0) return false;
    if (trusted) c->baseOff = yPx - rows[(size_t)foundRow].y;

    const std::vector<uint8_t>& clsv = fromWin ? c->winCls : c->cls;
    LONG docFound = fromWin ? c->winStart + found : found;
    DWORD selS = 0, selE = 0;
    SendMessageW(c->edit, EM_GETSEL, (WPARAM)&selS, (LPARAM)&selE);
    if (selS != selE && docFound < (LONG)selE && docFound + have > (LONG)selS) return false;
    if (clsv.empty() || (size_t)found >= clsv.size()) return false;
    have = std::min<LONG>(have, (LONG)clsv.size() - found);  // [keep] partial matches stay inside cls

    bool any = false;
    const bool defCustom = SynDefaultCustom(c->dark);
    for (LONG i = 0; i < have; i++)
        if (defCustom || clsv[(size_t)(found + i)] != kcDefault) {
            any = true;
            break;
        }
    if (!any) return false;

    ID2D1SolidColorBrush* brushes[kcCount] = {};  // [keep] typed (was void*)
    bool dark = c->dark;
    float x = o.x;
    LONG i = 0;
    while (i < have) {
        uint8_t kc = clsv[(size_t)std::min<LONG>(found + i, (LONG)clsv.size() - 1)];
        LONG j = i + 1;
        while (j < have && clsv[(size_t)std::min<LONG>(found + j, (LONG)clsv.size() - 1)] == kc) j++;

        void* useBrush = brush;
        if (kc != kcDefault || defCustom) {
            if (!brushes[kc]) {
                D2D1_COLOR_F col = SynColor(dark, kc);
                ID2D1SolidColorBrush* b = nullptr;
                if (SUCCEEDED(rt->CreateSolidColorBrush(col, &b)) && b) brushes[kc] = b;
            }
            if (brushes[kc]) useBrush = brushes[kc];
        }

        DWRITE_GLYPH_RUN sub = *run;
        sub.glyphCount = (UINT32)(j - i);
        sub.glyphIndices = run->glyphIndices + i;
        sub.glyphAdvances = run->glyphAdvances + i;
        sub.glyphOffsets = run->glyphOffsets ? run->glyphOffsets + i : nullptr;
        D2D1_POINT_2F so = {x, o.y};
        orig(self, so, &sub, useBrush, mode);

        for (LONG q = i; q < j; q++) x += run->glyphAdvances[q];
        i = j;
    }
    if (have < n) {
        DWRITE_GLYPH_RUN sub = *run;
        sub.glyphCount = (UINT32)(n - have);
        sub.glyphIndices = run->glyphIndices + have;
        sub.glyphAdvances = run->glyphAdvances + have;
        sub.glyphOffsets = run->glyphOffsets ? run->glyphOffsets + have : nullptr;
        D2D1_POINT_2F so = {x, o.y};
        orig(self, so, &sub, brush, mode);
    }
    for (ID2D1SolidColorBrush* b : brushes)
        if (b) b->Release();
    return true;
}

static thread_local bool tl_inHook = false;

static void HandleGlyphRun(void* self, D2D1_POINT_2F o, const DWRITE_GLYPH_RUN* run, void* brush,
                           DWRITE_MEASURING_MODE mode, GlyphFn orig, void* ra) {
    if (!tl_inHook && run && run->fontFace && run->glyphIndices && run->glyphAdvances &&
        run->glyphCount > 0 && run->glyphCount <= 4096 && !run->isSideways &&
        !(run->bidiLevel & 1) && !g_unloading.load() && CallerIsRiched(ra)) {
        tl_inHook = true;
        bool handled = TryColorRun(self, o, run, brush, mode, orig);
        tl_inHook = false;
        if (handled) return;
    }
    orig(self, o, run, brush, mode);
}

using EndDrawFn = HRESULT(STDMETHODCALLTYPE*)(void*, D2D1_TAG*, D2D1_TAG*);

constexpr COLORREF kGuideColorDark = RGB(0x46, 0x46, 0x46);
constexpr COLORREF kGuideColorLight = RGB(0xD8, 0xD8, 0xD8);

static EditorCtx* GuideEditor() {
    DWORD tid = GetCurrentThreadId();
    EditorCtx* found = nullptr;
    std::lock_guard<std::mutex> lk(g_mutex);
    for (EditorCtx* c : g_editors) {
        if (c->uiThread != tid || !c->shown || !IsWindow(c->edit) || !IsWindowVisible(c->edit))
            continue;
        if (found) return nullptr;
        found = c;
    }
    if (!found || !found->guide.valid || found->guide.rows.empty()) return nullptr;
    return found;
}

static EditorCtx* MultiCaretEditor() {
    DWORD tid = GetCurrentThreadId();
    EditorCtx* found = nullptr;
    std::lock_guard<std::mutex> lk(g_mutex);
    for (EditorCtx* c : g_editors) {
        if (c->uiThread != tid || !c->shown || !IsWindow(c->edit) || !IsWindowVisible(c->edit))
            continue;
        if (c->mc.empty()) continue;
        if (found) return nullptr;
        found = c;
    }
    return found;
}

static thread_local bool tl_inGuide = false;

static void DrawIndentGuides(void* self) {
    if (tl_inGuide || tl_inPreviewRich > 0) return;  // [keep] never draw guides over the preview pane
    EditorCtx* c = GuideEditor();
    if (!c) return;
    if (!g_indentEnabled.load() || c->lang < 0) return;
    tl_inGuide = true;
    struct Reset {
        ~Reset() { tl_inGuide = false; }
    } reset;

    const GuideModel& g = c->guide;
    if (g.unitPx <= 0) return;
    int maxLevels = 0;
    for (const GuideRow& r : g.rows) maxLevels = std::max(maxLevels, r.levels);
    if (maxLevels <= 0) return;

    auto* rt = static_cast<ID2D1RenderTarget*>(self);
    float dpiX = 96.f, dpiY = 96.f;
    rt->GetDpi(&dpiX, &dpiY);
    if (dpiX <= 0.f || dpiY <= 0.f) return;
    const double sx = 96.0 / dpiX, sy = 96.0 / dpiY;
    const int lw = std::max(1, (int)(dpiX / 96.0 + 0.5));

    POINT sp{};
    SendMessageW(c->edit, EM_GETSCROLLPOS, 0, (LPARAM)&sp);
    const int dx = g.scroll.x - sp.x;
    const int dy = g.scroll.y - sp.y;

    COLORREF cref = g.dark ? kGuideColorDark : kGuideColorLight;
    D2D1_COLOR_F col;
    col.r = GetRValue(cref) / 255.0f;
    col.g = GetGValue(cref) / 255.0f;
    col.b = GetBValue(cref) / 255.0f;
    col.a = 1.0f;
    ID2D1SolidColorBrush* br = nullptr;
    if (FAILED(rt->CreateSolidColorBrush(col, &br)) || !br) return;

    D2D1_MATRIX_3X2_F oldT = {.m11=1.f, .m12=0.f, .m21=0.f, .m22=1.f, .dx=0.f, .dy=0.f};
    rt->GetTransform(&oldT);
    D2D1_ANTIALIAS_MODE oldAA = rt->GetAntialiasMode();
    const D2D1_MATRIX_3X2_F ident = {.m11=1.f, .m12=0.f, .m21=0.f, .m22=1.f, .dx=0.f, .dy=0.f};
    rt->SetTransform(&ident);
    rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED);

    auto fill = [&](int x, int top, int bottom) {
        D2D1_RECT_F r = {(float)(x * sx), (float)(top * sy), (float)((x + lw) * sx),
                         (float)(bottom * sy)};
        rt->FillRectangle(&r, br);
    };
    for (int k = 0; k < maxLevels; k++) {
        const int x = g.x0 + dx + k * g.unitPx;
        if (x < 0 || x + lw > g.clientW) continue;
        bool open = false;
        int segTop = 0, segBottom = 0;
        for (const GuideRow& r : g.rows) {
            const int top = r.y + dy, bottom = top + r.h;
            const bool has = r.levels > k && bottom > 0 && top < g.clientH;
            if (has && open && top <= segBottom + 1) {
                segBottom = std::max(segBottom, bottom);
                continue;
            }
            if (open) {
                fill(x, segTop, segBottom);
                open = false;
            }
            if (has) {
                segTop = top;
                segBottom = bottom;
                open = true;
            }
        }
        if (open) fill(x, segTop, segBottom);
    }

    rt->SetAntialiasMode(oldAA);
    rt->SetTransform(&oldT);
    br->Release();
}

static void DrawMultiCarets(void* self) {
    EditorCtx* c = MultiCaretEditor();
    if (!c) return;
    static thread_local bool inMc = false;
    if (inMc) return;
    inMc = true;
    struct Reset { ~Reset() { inMc = false; } } reset;

    HWND e = c->edit;
    RECT cl{};
    GetClientRect(e, &cl);
    if (cl.right <= 0 || cl.bottom <= 0) return;

    auto* rt = static_cast<ID2D1RenderTarget*>(self);
    float dpiX = 96.f, dpiY = 96.f;
    rt->GetDpi(&dpiX, &dpiY);
    if (dpiX <= 0.f || dpiY <= 0.f) return;
    const double sx = 96.0 / dpiX, sy = 96.0 / dpiY;

    const int dpi = (int)GetDpiForWindow(e);
    const int cw = dpi > 120 ? 2 : 1;
    const int fallback = c->fontPx > 0 ? c->fontPx : 16;
    const LONG lines = (LONG)SendMessageW(e, EM_GETLINECOUNT, 0, 0);

    if (!c->mcBlinkOn) return;

    std::vector<LONG> positions = c->mc;
    {
        CHARRANGE cr{};
        SendMessageW(e, EM_EXGETSEL, 0, (LPARAM)&cr);
        if (cr.cpMin == cr.cpMax) {
            bool dup = false;
            for (LONG pp : positions) if (pp == cr.cpMax) { dup = true; break; }
            if (!dup) positions.push_back(cr.cpMax);
        }
    }

    COLORREF cref = c->textColorKnown ? c->textColor : GetSysColor(COLOR_WINDOWTEXT);
    D2D1_COLOR_F col;
    col.r = GetRValue(cref) / 255.0f;
    col.g = GetGValue(cref) / 255.0f;
    col.b = GetBValue(cref) / 255.0f;
    col.a = 1.0f;
    ID2D1SolidColorBrush* br = nullptr;
    if (FAILED(rt->CreateSolidColorBrush(col, &br)) || !br) return;

    D2D1_MATRIX_3X2_F oldT = {.m11=1.f, .m12=0.f, .m21=0.f, .m22=1.f, .dx=0.f, .dy=0.f};
    rt->GetTransform(&oldT);
    D2D1_ANTIALIAS_MODE oldAA = rt->GetAntialiasMode();
    const D2D1_MATRIX_3X2_F ident = {.m11=1.f, .m12=0.f, .m21=0.f, .m22=1.f, .dx=0.f, .dy=0.f};
    rt->SetTransform(&ident);
    rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED);

    for (LONG p : positions) {
        POINT pt{};
        if (!PosFromChar(e, p, &pt)) continue;
        if (pt.x < 0 || pt.y < 0 || pt.x >= cl.right || pt.y >= cl.bottom) continue;
        int hgt = 0;
        const LONG line = (LONG)SendMessageW(e, EM_LINEFROMCHAR, p, 0);
        if (line >= 0) {
            POINT q{};
            LONG probe = -1;
            bool below = false;
            if (line + 1 < lines) {
                probe = (LONG)SendMessageW(e, EM_LINEINDEX, line + 1, 0);
                below = true;
            } else if (line > 0) {
                probe = (LONG)SendMessageW(e, EM_LINEINDEX, line - 1, 0);
            }
            if (probe >= 0 && PosFromChar(e, probe, &q)) hgt = below ? q.y - pt.y : pt.y - q.y;
        }
        if (hgt <= 0 || hgt > fallback * 4) hgt = fallback;
        if (pt.y + hgt > cl.bottom) hgt = cl.bottom - pt.y;
        if (hgt <= 0) continue;
        D2D1_RECT_F r = {(float)(pt.x * sx), (float)(pt.y * sy),
                         (float)((pt.x + cw) * sx), (float)((pt.y + hgt) * sy)};
        rt->FillRectangle(&r, br);
    }

    rt->SetAntialiasMode(oldAA);
    rt->SetTransform(&oldT);
    br->Release();
}

static std::vector<void*> g_hooked;

static void HookSlot(void** vtbl, int slot, void* hook, void** orig) {
    void* target = vtbl[slot];
    for (void* h : g_hooked)
        if (h == target) return;
    if (Wh_SetFunctionHook(target, hook, orig)) g_hooked.push_back(target);
}

template <int V>
struct GlyphHook {
    static inline GlyphFn orig = nullptr;
    static inline EndDrawFn origEnd = nullptr;
    static void STDMETHODCALLTYPE hook(void* self, D2D1_POINT_2F o, const DWRITE_GLYPH_RUN* run,
                                       void* brush, DWRITE_MEASURING_MODE m) {
        HandleGlyphRun(self, o, run, brush, m, orig, __builtin_return_address(0));
    }
    static HRESULT STDMETHODCALLTYPE endHook(void* self, D2D1_TAG* t1, D2D1_TAG* t2) {
        void* ra = __builtin_return_address(0);
        if (self && !g_unloading.load() && CallerIsRiched(ra)) {
            DrawIndentGuides(self);
            DrawMultiCarets(self);
        }
        return origEnd(self, t1, t2);
    }
    static void Install(void* comObject) {
        void** vtbl = *(void***)comObject;
        HookSlot(vtbl, 29, (void*)hook, (void**)&orig);
        HookSlot(vtbl, 49, (void*)endHook, (void**)&origEnd);
    }
};

static void InstallD2DHooks() {
    // [keep] load from System32 only (not KnownDLLs, so a local copy could win)
    HMODULE d2d = LoadLibraryExW(L"d2d1.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!d2d) {
        return;
    }
    using CreateFactory_t = HRESULT(WINAPI*)(D2D1_FACTORY_TYPE, REFIID, const D2D1_FACTORY_OPTIONS*,
                                             void**);
    auto createFactory = (CreateFactory_t)GetProcAddress(d2d, "D2D1CreateFactory");
    if (!createFactory) return;

    ID2D1Factory1* f1 = nullptr;
    if (FAILED(createFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1), nullptr,
                             (void**)&f1)) ||
        !f1) {
        return;
    }

    D2D1_RENDER_TARGET_PROPERTIES rp{};
    rp.type = D2D1_RENDER_TARGET_TYPE_DEFAULT;
    rp.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
    rp.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
    rp.usage = D2D1_RENDER_TARGET_USAGE_NONE;
    rp.minLevel = D2D1_FEATURE_LEVEL_DEFAULT;

    HMODULE d3d = LoadLibraryExW(L"d3d11.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);  // [keep] System32 only
    using D3D11CreateDevice_t = HRESULT(WINAPI*)(IDXGIAdapter*, D3D_DRIVER_TYPE, HMODULE, UINT,
                                                 const D3D_FEATURE_LEVEL*, UINT, UINT,
                                                 ID3D11Device**, D3D_FEATURE_LEVEL*,
                                                 ID3D11DeviceContext**);
    auto createDev = d3d ? (D3D11CreateDevice_t)GetProcAddress(d3d, "D3D11CreateDevice") : nullptr;
    ID3D11Device* dev = nullptr;
    if (createDev) {
        if (FAILED(createDev(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                             D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION, &dev,
                             nullptr, nullptr)) ||
            !dev) {
            dev = nullptr;
            createDev(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                      nullptr, 0, D3D11_SDK_VERSION, &dev, nullptr, nullptr);
        }
    }
    if (dev) {
        IDXGIDevice* dxgi = nullptr;
        if (SUCCEEDED(dev->QueryInterface(__uuidof(IDXGIDevice), (void**)&dxgi)) && dxgi) {
            ID2D1Device* d2dDev = nullptr;
            if (SUCCEEDED(f1->CreateDevice(dxgi, &d2dDev)) && d2dDev) {
                ID2D1DeviceContext* ctx = nullptr;
                if (SUCCEEDED(d2dDev->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &ctx)) &&
                    ctx) {
                    GlyphHook<0>::Install(ctx);
                    ctx->Release();
                }
                d2dDev->Release();
            }
            dxgi->Release();
        }

        D3D11_TEXTURE2D_DESC td{};
        td.Width = td.Height = 16;
        td.MipLevels = td.ArraySize = 1;
        td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_DEFAULT;
        td.BindFlags = D3D11_BIND_RENDER_TARGET;
        ID3D11Texture2D* tex = nullptr;
        if (SUCCEEDED(dev->CreateTexture2D(&td, nullptr, &tex)) && tex) {
            IDXGISurface* surf = nullptr;
            if (SUCCEEDED(tex->QueryInterface(__uuidof(IDXGISurface), (void**)&surf)) && surf) {
                ID2D1RenderTarget* srt = nullptr;
                if (SUCCEEDED(f1->CreateDxgiSurfaceRenderTarget(surf, &rp, &srt)) && srt) {
                    GlyphHook<3>::Install(srt);
                    srt->Release();
                }
                surf->Release();
            }
            tex->Release();
        }
        dev->Release();
    }

    ID2D1DCRenderTarget* dc = nullptr;
    if (SUCCEEDED(f1->CreateDCRenderTarget(&rp, &dc)) && dc) {
        GlyphHook<1>::Install(dc);
        dc->Release();
    }

    HWND tmp = CreateWindowExW(0, L"STATIC", L"", 0, 0, 0, 16, 16, HWND_MESSAGE, nullptr, nullptr,
                               nullptr);
    if (tmp) {
        D2D1_HWND_RENDER_TARGET_PROPERTIES hp{};
        hp.hwnd = tmp;
        hp.pixelSize = {16, 16};
        ID2D1HwndRenderTarget* hrt = nullptr;
        if (SUCCEEDED(f1->CreateHwndRenderTarget(&rp, &hp, &hrt)) && hrt) {
            GlyphHook<2>::Install(hrt);
            hrt->Release();
        }
        DestroyWindow(tmp);
    }

    f1->Release();
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD style, int x,
                                 int y, int w, int h, HWND parent, HMENU menu,
                                 HINSTANCE inst, LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst,
                                         param);
    if (hwnd && cls && !IS_INTRESOURCE(cls) && !g_unloading.load()) {
        if (!(style & WS_CHILD) && _wcsicmp(cls, L"Notepad") == 0) {
            SetPropW(hwnd, kPropNewTop, (HANDLE)1);
            AttachTop(hwnd);
        }
        else if ((style & WS_CHILD) && IsRichEditName(cls))
            AttachEditor(hwnd);
    }
    return hwnd;
}

static bool ParseHexColor(const WCHAR* text, uint32_t& out) {
    if (!text) return false;
    const WCHAR* s = text;
    while (*s == L' ' || *s == L'\t') s++;
    if (*s == L'#') s++;
    uint32_t v = 0;
    int i = 0;
    for (; i < 6; i++) {
        const WCHAR ch = s[i];
        int d = 0;
        if (ch >= L'0' && ch <= L'9') d = ch - L'0';
        else if (ch >= L'a' && ch <= L'f') d = ch - L'a' + 10;
        else if (ch >= L'A' && ch <= L'F') d = ch - L'A' + 10;
        else return false;
        v = (v << 4) | (uint32_t)d;
    }
    while (s[i] == L' ' || s[i] == L'\t') i++;
    if (s[i] != L'\0') return false;
    out = v;
    return true;
}

static void LoadSyntaxColors() {
    for (int i = 0; i < kcCount; i++) {
        const std::wstring darkPath = std::wstring(L"SyntaxColors.Dark.") + kSynClassKeys[i];
        auto darkValue = WindhawkUtils::StringSetting::make(darkPath.c_str());
        uint32_t darkColor = 0;
        bool darkSet = ParseHexColor(darkValue.get(), darkColor);
        g_synDark[i] = darkSet ? darkColor : kSynDarkDefaults[i];
        const std::wstring lightPath = std::wstring(L"SyntaxColors.Light.") + kSynClassKeys[i];
        auto lightValue = WindhawkUtils::StringSetting::make(lightPath.c_str());
        uint32_t lightColor = 0;
        bool lightSet = ParseHexColor(lightValue.get(), lightColor);
        g_synLight[i] = lightSet ? lightColor : kSynLightDefaults[i];
    }
}

static void LoadSettings() {
    g_hScroll = Wh_GetIntValue(L"HorizontalScroll", 1) != 0;
    g_autoPairs = SettingOn(L"Editor.AutoClosePairs");
    {
        bool r = SettingOn(L"PreviewSettings.HtmlRemoteContent");
        if (g_wv2Remote.exchange(r) != r) g_wv2RemoteEpoch++;  // [keep] open HTML previews rebuild on change
    }  // [keep] remote content and scripts are opt-in
    g_mcClick = SettingOn(L"Shortcuts.MultiCursorEditing.InsertCursorAtClick");
    g_maximizeOnOpen = Wh_GetIntValue(L"MaximizeOnOpen", 0) != 0;
    int hs = Wh_GetIntValue(L"HighlightStyle", 0);
    if (hs < 0 || hs > 4) hs = 0;
    g_highlightStyle = hs;
    g_mmOnlyScroll = Wh_GetIntValue(L"MinimapOnlyWithScrollbar", 0) != 0;
    g_indentEnabled = Wh_GetIntValue(L"IndentGuides", 1) != 0;
    g_markersEnabled = Wh_GetIntValue(L"Markers", 1) != 0;
    g_mmClickLine = Wh_GetIntValue(L"MinimapClickLine", 1) != 0;
    g_mmBeforePreview = Wh_GetIntValue(L"MinimapBeforePreview", 1) != 0;
    g_dfFollow = Wh_GetIntValue(L"DiffFollow", 1) != 0;
    g_dfDiffOnly = Wh_GetIntValue(L"DiffOnly", 0) != 0;
    g_sbShown = Wh_GetIntValue(L"StatusShow", kSbAll) & kSbAll;
    g_sbPro = Wh_GetIntValue(L"StatusProShow", 0) & kSbProAll;
    g_folderEnabled = Wh_GetIntValue(L"FolderTreeVisible", 0) != 0;
    g_folderWidth = std::clamp(Wh_GetIntValue(L"FolderTreeWidth", 220), 140, 600);
    std::vector<WCHAR> buf(32768);
    size_t n = Wh_GetStringValue(L"FolderTreeRoot", buf.data(), buf.size());
    std::wstring root(buf.data(), n);
    if (root.empty()) g_folderEnabled = false;
    FolderRootSet(root);
    LoadSyntaxColors();
}

static EditorCtx* EditorForWindow(HWND w) {
    for (int i = 0; i < 8 && w; i++) {
        if (auto* c = (EditorCtx*)GetPropW(w, kPropEditor)) return c;
        w = GetParent(w);
    }
    return nullptr;
}

// [keep] only act when this thread's focus is the editor (no foreground/child-enum fallback, same process only)
static EditorCtx* EditorForFocus() {
    return EditorForWindow(GetFocus());
}

static LRESULT CALLBACK KbHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && !g_unloading.load() && !(lParam & 0x80000000)) {
        if (auto* c = EditorForFocus()) {
            if (ScHandleKey(c, (UINT)wParam)) return 1;
            if ((GetKeyState(VK_CONTROL) & 0x8000) && (wParam == 'Z' || wParam == 'Y'))
                c->undoAt = GetTickCount64();
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

BOOL Wh_ModInit() {
    InstallD2DHooks();
    LoadSettings();
    LoadShortcuts();
    g_enabled = Wh_GetIntValue(L"Enabled", 1) != 0;
    g_minimapEnabled = Wh_GetIntValue(L"MinimapEnabled", 1) != 0;
    g_syntaxEnabled = Wh_GetIntValue(L"SyntaxEnabled", 1) != 0;
    LoadPaneFlags();
    g_runMsg = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    g_xamlMsg = RegisterWindowMessageW(L"Windhawk_XamlSync_" WH_MOD_ID);

    // [keep] register classes with the mod's module and remember success; falls back to the exe's handle
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCWSTR)&Wh_ModInit, &g_hInst) ||
        !g_hInst) {
        g_hInst = GetModuleHandleW(nullptr);
    }

    WNDCLASSW wc{};
    wc.lpfnWndProc = GutterProc;
    wc.hInstance = g_hInst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kGutterClass;
    g_gutterClassOk = RegisterClassW(&wc) != 0;

    WNDCLASSW mc{};
    mc.lpfnWndProc = MinimapProc;
    mc.hInstance = g_hInst;
    mc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    mc.lpszClassName = kMinimapClass;
    g_minimapClassOk = RegisterClassW(&mc) != 0;

    WNDCLASSW pc{};
    pc.lpfnWndProc = PreviewProc;
    pc.hInstance = g_hInst;
    pc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    pc.lpszClassName = kPreviewClass;
    g_previewClassOk = RegisterClassW(&pc) != 0;

    WNDCLASSW fc{};
    fc.lpfnWndProc = FolderProc;
    fc.hInstance = g_hInst;
    fc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    fc.lpszClassName = kFolderClass;
    g_folderClassOk = RegisterClassW(&fc) != 0;

    WNDCLASSW dc{};
    dc.lpfnWndProc = DiffProc;
    dc.hInstance = g_hInst;
    dc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    dc.lpszClassName = kDiffClass;
    g_diffClassOk = RegisterClassW(&dc) != 0;

    WNDCLASSW dm{};
    dm.lpfnWndProc = DiffMmProc;
    dm.hInstance = g_hInst;
    dm.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    dm.lpszClassName = kDiffMmClass;
    g_diffMmClassOk = RegisterClassW(&dm) != 0;

    // [keep] typed SetFunctionHook instead of void* casts
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    return TRUE;
}

static BOOL CALLBACK EnumTopProc(HWND h, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    WCHAR cls[32];
    if (pid == GetCurrentProcessId() && GetClassNameW(h, cls, 32) &&
        _wcsicmp(cls, L"Notepad") == 0) {
        RunFromWindowThread(h, [](void* p) { AttachTop((HWND)p); }, h);
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    LoadShortcuts();
    g_themeEpoch++;
}

void Wh_ModAfterInit() {
    EnumWindows(EnumTopProc, 0);
}

void Wh_ModUninit() {
    g_unloading = true;
    RemoveKbHooks(0);  // [keep] unhook every per-thread hook
    {
        std::lock_guard<std::mutex> lk(g_synMutex);
        for (FaceMap* f : g_faces) {
            f->face->Release();  // [keep] typed COM call
            delete f;
        }
        g_faces.clear();
    }

    // [keep] copy HWNDs under the lock, look contexts up via GetPropW on the window's thread (unload race)
    std::vector<HWND> editors;
    std::vector<HWND> tops;
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        for (EditorCtx* c : g_editors) editors.push_back(c->edit);
        for (TopCtx* t : g_tops) tops.push_back(t->hwnd);
    }
    for (HWND h : editors) {
        if (IsWindow(h))
            RunFromWindowThread(
                h,
                [](void* p) {
                    if (auto* c = (EditorCtx*)GetPropW((HWND)p, kPropEditor)) DetachEditor(c, false);
                },
                h);
    }
    for (HWND h : tops) {
        if (IsWindow(h))
            RunFromWindowThread(
                h,
                [](void* p) {
                    if (auto* t = (TopCtx*)GetPropW((HWND)p, kPropTop)) DetachTop(t);
                },
                h);
    }
    // [keep] wait (bounded) for WebView2 to release our COM objects, then free the loaders
    for (int i = 0; i < 12000 && g_wv2Live.load() > 0; i++) Sleep(10);
    {
        std::lock_guard<std::mutex> lk(g_wv2LoaderMu);
        for (HMODULE m : g_wv2Loaders) FreeLibrary(m);
        g_wv2Loaders.clear();
    }
    xu::Shutdown();
    // [keep] unregister only the classes this instance registered, with the same module handle
    if (g_gutterClassOk.load()) UnregisterClassW(kGutterClass, g_hInst);
    if (g_minimapClassOk.load()) UnregisterClassW(kMinimapClass, g_hInst);
    if (g_previewClassOk.load()) UnregisterClassW(kPreviewClass, g_hInst);
    if (g_folderClassOk.load()) UnregisterClassW(kFolderClass, g_hInst);
    if (g_diffClassOk.load()) UnregisterClassW(kDiffClass, g_hInst);
    if (g_diffMmClassOk.load()) UnregisterClassW(kDiffMmClass, g_hInst);
}
