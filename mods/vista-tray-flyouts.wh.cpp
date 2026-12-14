// ==WindhawkMod==
// @id              vista-tray-flyouts
// @name            Windows Vista-styled Systray Tooltips
// @description     Pop-up flyouts for system tray icons styled as Windows Vista. 
// @version         1.1.0
// @author          chartersamster
// @github          https://github.com/notalocalmoderator
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -luuid -lgdi32 -lmsimg32 -luser32 -lshcore -lpowrprof -lshlwapi -lruntimeobject -ladvapi32
// @description     Hover tooltips for system tray icons from Windows Vista
// @version         1.0.0
// @author          chartersamster
// @github          https://github.com/notalocalmoderator
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -luuid -lgdi32 -lmsimg32 -luser32 -lshcore -lpowrprof -lshlwapi -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows Vista Taskbar Tray Tooltips

In Windows Vista, whether you hovered over the battery, network, and volume icon or the clock, it would show you these nice pop-up tooltips that displayed their corresponding icons instead of the normal text-based ones, which were removed in Windows 7.
This mod replicates this functionality.

## Previews 

**Themed as Windows Vista**

![Network flyout](https://raw.githubusercontent.com/NotaLocalModerator/windhawk-mod-assets/refs/heads/main/vista-tray-flyouts/networkflyout.png)

![Volume flyout](https://raw.githubusercontent.com/NotaLocalModerator/windhawk-mod-assets/refs/heads/main/vista-tray-flyouts/volumeflyout.png)

![Battery flyout](https://raw.githubusercontent.com/NotaLocalModerator/windhawk-mod-assets/refs/heads/main/vista-tray-flyouts/batteryflyout.png)

![Calendar flyout](https://raw.githubusercontent.com/NotaLocalModerator/windhawk-mod-assets/refs/heads/main/vista-tray-flyouts/calendarflyout.png)


**Themed based on the system theme (will vary for different setups)**

![Network flyout](https://raw.githubusercontent.com/NotaLocalModerator/windhawk-mod-assets/refs/heads/main/vista-tray-flyouts/networkflyoutalt.png)

![Volume flyout](https://raw.githubusercontent.com/NotaLocalModerator/windhawk-mod-assets/refs/heads/main/vista-tray-flyouts/volumeflyoutalt.png)

![Battery flyout](https://raw.githubusercontent.com/NotaLocalModerator/windhawk-mod-assets/refs/heads/main/vista-tray-flyouts/batteryflyoutalt.png)

![Calendar flyout](https://raw.githubusercontent.com/NotaLocalModerator/windhawk-mod-assets/refs/heads/main/vista-tray-flyouts/calendarflyoutalt.png)

## Notes

* On Windows 11, the combined network/volume/battery button is recognized by its class and automation ID, so the flyouts work in any display language. On other taskbar layouts (Windows 10 and earlier, or third-party taskbars) the network, volume and battery icons are recognized by words in their accessibility names, and those names are localized. On a non-English Windows, change the three *icon keywords* settings so they match the accessibility names in your display language (for example `netzwerk` and `akku` on German Windows). The clock flyout does not depend on the language.
* This mod is tested on Windows 11 25H2, but may work to a varying degree on Windows 10 and earlier. Feel free to try it on later versions of Windows, but this mod may not be supported by them.
* The flyouts can use the Windows Vista icons that come with the mod (the default) or the icons of your current system theme. The system icons are plain icons, so for example the battery icon doesn't show the charge level.
In Windows Vista, whether you hovered over the battery, network, and volume icon or the clock, it would show you these nice flyouts that displayed their corresponding icons instead of the traditional "text-only" ones, which were removed in Windows 7.
This mod replicates this functionality.

**Network flyout**

![Network flyout](https://raw.githubusercontent.com/notalocalmoderator/windhawk-mod-assets/refs/heads/main/networkflyout.png)

**Volume flyout**

![Volume flyout](https://raw.githubusercontent.com/notalocalmoderator/windhawk-mod-assets/refs/heads/main/volumeflyout.png)

**Battery flyout (for laptops)**

![Battery flyout](https://raw.githubusercontent.com/notalocalmoderator/windhawk-mod-assets/refs/heads/main/batteryflyout.png)

**Calendar flyout**

![Calendar flyout](https://raw.githubusercontent.com/notalocalmoderator/windhawk-mod-assets/refs/heads/main/calendarflyout.png)

## Notes

* **Display language:** On Windows 11 the combined network/volume/battery button is recognized by its class and automation ID, so the flyouts work in any display language. On other taskbar layouts (Windows 10 and earlier, or third-party taskbars) the network, volume and battery icons are recognized by words in their accessibility names, and those names are localized. On a non-English Windows, change the three *icon keywords* settings so they match the accessibility names in your display language (for example `netzwerk` and `akku` on German Windows). The clock flyout does not depend on the language.
* This mod is tested on Windows 11 25H2, but may work to a varying degree on Windows 10 and earlier. Feel free to try it on later versions of Windows, but this mod may not be supported by them.
* This isn't a full 1:1 recreation, so expect some inaccurate elements.

## Credits
* Don't be mad, but some of the code is written by **Anthropic Claude** (Yes, this AI was in this work, I don't have some knowledge of writing C++ code yet)
* **Microsoft** for Windows Vista and its icons of course
* **gilnett**'s [Hide Taskbar Tooltips](https://windhawk.net/mods/hide-taskbar-tooltips) mod, for the approach to suppressing the native tooltips of the Windows 11 taskbar
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showDelay: 400
  $name: Hover delay (ms)
  $description: How long the cursor must rest on an icon before the flyout appears. Set to 400ms by default.
- fadeAnimation: false
  $name: Enable fading animation
  $description: Vista didn't have fading animations for these tooltips, but you can enable them if you find it ugly.
- networkFlyout: true
  $name: Show network flyout
  $description: Display the network tooltip.
- volumeFlyout: true
  $name: Show volume flyout
  $description: Display the volume tooltip.
- batteryFlyout: true
  $name: Show battery flyout (only for laptops)
  $description: Display the battery tooltip for laptop computers.
- clockFlyout: true
  $name: Show calendar flyout
  $description: Display the clock/calendar tooltip.
- clockShowTime: false
  $name: Show the time in the calendar flyout
  $description: Vista only showed the date. Enable to add a live time line.
- clockDateFormat: "dddd, MMMM dd, yyyy"
  $name: Clock flyout date format
  $description: Windows date format pattern (Vista's en-US long date by default). Leave empty to use your system's long date format.
- iconTheme: system
  $name: Icon theme
  $description: Display the icons from Windows Vista/7 or to match the current system theme.
  $options:
  - vista: Windows Vista/7
  - system: Current system theme (default)
- networkAccessText: win7
  $name: Network flyout "connection state" text
  $description: Select whether to use the dialogues from Windows 7 and later or from Windows Vista.
  $options:
  - vista: "Access: [blank] (Windows Vista)"
  - win7: "[blank] access (Windows 7+, default)"
- networkKeywords: "network,wi-fi,wifi,ethernet,internet"
  $name: Network icon keywords
  $description: Comma separated, lowercase words found in the accessibility name of the network icon. Only used where the icon can't be recognized by its class or ID (for example on Windows 10). The words must match the accessibility names in your Windows display language, for example netzwerk on German Windows.
- volumeKeywords: "volume,speakers,speaker,headphones,headset,muted"
  $name: Volume icon keywords
  $description: Comma separated, lowercase words found in the accessibility name of the volume icon. Only used where the icon can't be recognized by its class or ID (for example on Windows 10). The words must match the accessibility names in your Windows display language.
- batteryKeywords: "battery"
  $name: Battery icon keywords
  $description: Comma separated, lowercase words found in the accessibility name of the battery icon. Only used where the icon can't be recognized by its class or ID (for example on Windows 10). The words must match the accessibility names in your Windows display language, for example akku on German Windows.

*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_utils.h>
#include <shellscalingapi.h>
#include <powrprof.h>
#include <shlwapi.h>
#include <uiautomation.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <netlistmgr.h>
#include <propsys.h>
#include <propidl.h>
#include <wincodec.h>
#include <inspectable.h>
#include <roapi.h>
#include <winstring.h>
#include <wrl/client.h>
#include <wrl/wrappers/corewrappers.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwctype>
#include <string>
#include <vector>

using Microsoft::WRL::ComPtr;
using Microsoft::WRL::Wrappers::HStringReference;

// ---------------------------------------------------------------------------
// Embedded Vista icons (PNG, base64). Extracted from pnidui.dll (network),
// mmres.dll (playback devices), SndVolSSO.dll (muted badge), batmeter.dll
// (battery meter + plug) and timedate.cpl (calendar).
// ---------------------------------------------------------------------------

static const char kB64_NET32[] =
    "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"
    "726+81JEXZCmhH+0in9/hvp4lbLrgB1k2z2/fWjPc7t+NxMocIAQYM5Oxmy7+w97IBLUH5waOVZ+5+DhQqZU9i9ZsWLNlo3Xrcsm"
    "8vN5uwBtkxC2KXQrXNG8iHRUUPB5VAdUWDwIR/MERtIs2utVN6z7wr7Opvampx97pDi78SSgChRmQXOn5U/t2NkJ/Nh13V25XG75"
    "9uef1r313T8cF4ZaRgLXxjDiULegOQohHakngDc/wJDdzi/lTbR7HSVVaIlKpTLR3BId27d374E3/vrq/nXr18fDnV3T165d5X6k"
    "e0FE8fsW37T+cl8ktLIq22vN82JLzEZ/a80uk0wlMY6O0NDeQkdzJ35FM++ev+U20zGVhsZIRNO0lqaWtp62ju6W13e/tNYKhZ/5"
    "+ufX3/ixbkabvv+15okjw/1SSPvssk2XXaH6xLpENa13DC3g5tiVZxVLHiu4FdmuVsby2cxoITud1kTgrlK1+BvNF7r1mzdsGfhE"
    "r2YAGzdeuSbTL18Qf+7oS1d95drV8xYuWO0LBJZ2dXf1x2JRuZhINCnhxvemU1P5W66/bsMnDvhXZfuOncsm0+lYY0Pjs6np7MGx"
    "qVS2t7PtyE++e/tPP/zu3wA2tgps6RRcnwAAAABJRU5ErkJggg==";

static const char kB64_NET48[] =
    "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";

static const char kB64_DEV48[] =
    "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";

static const char kB64_MUTEBADGE[] =
    "iVBORw0KGgoAAAANSUhEUgAAABUAAAAUCAYAAABiS3YzAAADHElEQVR42u2Uy2tcZRjGf9/JZCYzk3PONJMxMZSkkTbVuCq6FMQL"
    "4koUrRS8UImoYHUjurFg3YiL2EUFEYxx10WJtNZFBTUtYmya2qatmGiM2owkdpiJmTmZW+b2uJhkyKVR/wCf1cPHw4/3473A/9qk"
    "I2vm81b6x1yGrweYS4bRfBu67DA34jD8cYj+/wo8uQb91mZItpG62qTOVqmvU+oISrGwZKP5HWgwyMjNIGbNSJIx5hRwdSbCI3vc"
    "2D7KZbx0mlwzZCtQAUwTBAx0AynBUIXFw3nab1qiJAEnh8Jc1s42qSsiz0ZfhlCHQT5Qi0F7LPReCI3b6BcXnbPRM82k1rOsdUD6"
    "m7APGvZRWiGdTiMDD/osHuvu4rd4nExxhUkvyz1nLzBy6y6WamAED/iI9lh8uqVKSToWYk47AkrZaKwVeTZKR5FuadG1V1/UZh3f"
    "26NxG31mo/1+BNzRgFarNUnSJYe8ogHNhFGnhQ703aaEi2ZdVIyg0af2b4AmJsY1E0GjNnozgIBPGtBsNqdSqay4ixQxuuIgCxSP"
    "xzX1ztuaddGkgzIx9M3TTzSgRS+jBRdN2OhoGAHxBvTPG0ml055mbLSyGgpaRtVqVZI0+tormnbq78kgOnvgUUlSpVhUPoK+d9Bg"
    "CwLUaJTn5VjO5okbCsaCFgM9RhQKBQDuGzxGYuAQfgM/++D2M6c4/fIL5BbmCcbayQsWN3c/4y2T8bKMlUgu1UAGBpphamqqEbz3"
    "6PvcOPgSYeCa4P7jH9H0/JMsJlP8JfixCsAfGyZg7Pykdlt8dclBP7WiHxz0el/vlo6feOuwJmw06tYzF230QQi1m/rXG5UCZDJZ"
    "Zmssn6gwXbDA1OCNpd85d+cuEhfOU/IyVHI5Hn5ugN3d3TTXICeI1+CLUn27tqzput2/+m6QQ3dZRGNN0GuB07ETIn7whSEUZuni"
    "OL9W4XoNvq7AhysbWWabK3XkWT+ph5qJugaiBvyryYogIViowZkynC5v5Zh/Olm9FiN3Wzy+NwAx1YFJwXQVvqvU/b8xtlM/MAzM"
    "rc6hVv22+hvehs7aAkmz+QAAAABJRU5ErkJggg==";

static const char kB64_CAL32[] =
    "iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAACn0lEQVR42u2XTUwTURDHf+/tNhICCQb5iBqBxA9ADXpB8eKBxHg3"
    "7sl48+AF8ezReBa9kIhHTr3LbQ/GJiYmRhMqCoIfCVFIidRKZXfb3eehdPu6aaEIKSYyyWbn/2Y6M++92Zkp/O8kAF4nZxRAKrNW"
    "N8dXLw0KAJFIJNTAhYs0mQbL6Qyu6+A5LjEpWPuVIed5+L4f/tAPgi2NG4axpc6nhQUsyxImQJNp8HQ+BcCqkweKBlrApPDsIl0J"
    "VkJeKu3oV51c3XNAohSe5+1ZEpoA6+u/udlzeFPFR++XQn60r5MxDd/p6yyTR/Hd/k4ezixVPgHP88B1MaXAlKIUmYb1dQAjgqPy"
    "CNz6BBzXQSmF0gSBUhX5WvC26oBt26q1tZX+M2epZmY7O6qF3iWTzM3Olj5DIQT3p7+FCiO9HTyZWQTAkTFGejt4/GG5TK7j0ZNt"
    "jM2lQnzreBsT86mq+tdk5ApU5AgbDIkjYzXtJpPzaYyZZHKlYhWTogy7gSrDHIgE4HoeaP5+6soRZ1E+nfMJUKQ1mdxY1yldJQBh"
    "27Zqam7myOmBXb3nbNapKlv//qU8BwDuvV0MFR6cO1oR//AKuxgf7OL2q6+hfHywi+svFsi7hYI2OdTDjZefQ3kUT3SL8ivQqeik"
    "+I6u67tbcfMhLjr/q0qoO1lx82SzTmi86EDHuvMdzwPFHGjpPlW3+l8xBza7s93Geg7IvR7J9jyAfzMH4pdPYD3/WDOeHOrZ2UAS"
    "pXykjHpeflOsD61SCPwgQAiBUgpDSgKlwn5jmqWB1bbt8xUDCCKTb3QSDoLy5qX3ssJUIQprG0GoQsvFAJRfsjU8PPxGPJuaUofa"
    "2zEbGuv2v+DYwWaS09NYliUEQDweV/XOfsuyBPu0T8Afju1xho1CB1sAAAAASUVORK5CYII=";

static const char kB64_CAL48[] =
    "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"
    "QmCC";

static const char kB64_BAT40[] =
    "iVBORw0KGgoAAAANSUhEUgAABGAAAAAoCAYAAACxSoy7AABLJUlEQVR42u29ebAl133f9zlLd9/t7W/erMBgI0CCIAlu4CaJkqyy"
    "bFmyynZiLZRj2a7ITrzISVWq5LhcsR25UqlyyUpsV2JVLCeyREm2yhZFSaREmeIKYiWxzgCzY5a3L3e/vZwlf3TftwwGxAzw+mEo"
    "9GXdwvDOnfc+9/Q9v3P6e36/709473mjj3/yT/73+0fD7OejWjDVqLfu0VofXV/fPN9ud6wO+n/pX/7Lf3WRt/BR8VV8FV/FV/FV"
    "fBVfxVfxVXwVX8VX8VV8Fd/bj++7PvyuYNjPmlNzNXP8+Inhr/7m59349dHANBtT2jabjeHn/+hpe1BjIN6IAPPrv/5b4qmnnm0e"
    "OXzk8UceefjBo8eOoLVGKkGn0+XpJ5/n0Uef+rp1az/w7/7dr8QHfWErvoqv4qv4Kr6Kr+Kr+Cq+iq/iq/gqvoqv4nv78v3Vv/SJ"
    "vzgamL83SNLHenH6L77yjRdXdr/ei9NvDkbpL3zl8RevHtRY6Jt942c/+wfiK195fCFJ0g+GYfiwUtE7jxw9/M4PfuhhWq0mAIN+"
    "TDy0DAdgMh4RavJf//W/8ffOeu9fkEI8+W//7f+5UtYHqfgqvoqv4qv4Kr6Kr+Kr+Cq+iq/iq/gqvoqv4gM4Wpd/+ef/9//qkz/5"
    "d36Lta3BBLAyfv2f/fNPffJTf/vT0aCXzAIHJsC8bgbML/zCvxKnTl8+8cD99/yVw4fnP9XpdN+xsHAomJubJksNf/aHvo80S9lY"
    "22RpcZOVlTZXry5x7doVjE0YDmOEwKVZ9miSpp/OsuwLD9x/x/mf+7n/0e/HBxjzTbSaPzox0fzUoUOzH6z4Kr6Kr+Kr+Cq+iq/i"
    "q/gqvoqv4qv4Kr6K7+3L93M/9d2/8fN/+3t+7Mf/0R+8cHGt8+NPP3v2xe3X/+4nf+wn/tHnLy6uD3786988/cRtI8D8zN/8uUcm"
    "Jyf+3g/+6e/50TvvPNaan59FSglArRZSr9ex1tHt9Nnc7BCPUhAwGiUsXlnhwvnLTE7VUYHg4iuXOxcvXfljJdX/cezY7Fd+/uf/"
    "oXuzH2DM99C7H/ih97//wZkTJ45WfBVfxVfxVXwVX8VX8VV8FV/FV/FVfBVfxfc25vu5n/ru3/j5//aRH/vx//VLz11c6/7E08+e"
    "PbX9+t/66I/9xD/943OLG8Of/PrTp548KAHmdUuQhJA/PTsz9a577rmzOTnZwlqHUpJaLcQ7j8kMOtDMzE4yMzvJcJiwttZmfbXL"
    "1lafmdlpjhydY25+Ch2o5pmXzz2YCfXPX375lb8CnH7TClLB94EPPDS9sDBX8VV8FV/FV/FVfBVfxVfxVXwVX8VX8VV8FV/FB6MR"
    "eIR1yV7O4QicFzbrc5CP1xVg7n/Hff/dJz/5CHGcEoYZU1NNlJKkqWU4GDIYjkhjw2iUYqylXqsRhJpDC5PMzN1PFAWkScYLL5zi"
    "W996Vh87dvz+y1euDIyxR/bjAo/5RqOYbnfAwsIsYahJU0u/12cwjMkSQxxnZMYQhRE6UExM1rjnHccJtAQPp06d5trion7HO+67"
    "//RLZ96WfL3egEOHZoiigCwz9LoDhsOEJDEkSUpmDGEYEWhFa7LGve84jtYCvODFiq/iq/gqvoqv4qv4Kr6Kr+Kr+Cq+iq/iu534"
    "hkO8S02zed91wkwC1ph68+59Kb3aNwEGQOsaly4tMj8/Ag7TaEQ45zDOoZSm3lDU6iGZsUghEVKQpY5RP+bSK9e4fPkqZ86cwVrL"
    "saMLXFu81swM0b59CF1jY2MZ5wRRVKPZjDDGMozTXBjKDMZaMmOQUiIVIDzWZiyvbLF4bYmLly4QRREnjp9AKfk25FvBOUkYRrRa"
    "NbLM5HxxQpYajLFkmUEJiZIgpCezGUsrmyxeW+bixQtEtZATx++o+Cq+iu+A+dbWl9AuZDaax7YEaeZJY0cSZ6RphjEGkxmUUGgh"
    "UELiDCwurbO8uMb5S2dQNckdx++srm/FV/FVfBXffvKtL2F9RFBfYMLJgs8xjDOyIj5nmUFKlafoS0VqBdeWN1laWufipZepBXDi"
    "RBWfK76Kr+Kr+G729//SL/26+Jmf+QkP4NMezvkZ4F7g1Pg93gyxzk0C7wKeuq0EGKUUUmq63YQoGpBlFmsdw9GI0XBEliVY57HG"
    "IiU45+n1+ly9ssyFi1dY39ik1Wxw7NgJtFbjH+v260MopfBe0u+nbG0NMcZhrWU4igu+FOfzdKckGeE6jm63z7Wry1y8dJWNzS1a"
    "zQaHDs0yNzf7tuSDMd8IYzzWGobDEaPRCGMyrHUYY0mSGNexe/g2N7doNhscWqj4blc+7wX9fsLW1pAsG/MNGQ1HpMbgnMVmhng0"
    "xLrx92+Ji5eusbm5SatV9vy4vfny65sU8xe8dcQjQzzIyFKDK+LfMB7Rs33anS5Xry5x/tJlNjY3aE00WViYK40vEDUudq9wTV/l"
    "6OgwmgA7cpiRwRmPt5AZQ5ZktF3GRneLK4vXuHjlMovri8zUZ/jIPR9monCkr+ZvxVfxVfH5OzE+ZwasdYxGhsHIkBbx2WSOYRLj"
    "2kO6nS5Xry5y6eIrbG5uMFFyfPayxnDrIl0uYGdOYL1mFDuGI0dqPNaBNY4kG+DMFt3OFkvXrnD5lVdYX7lMvXWIyZPvKm3/vF/z"
    "o+Kr+Cq+g+fbr/j8J238giAM//J//Te+5+L5pX/54IN/+p2d7qPUGwt3Tdbv/p0f/gv/GIAfuPdjdLpnqDXmjs5Mv/tX/uqn/vGv"
    "ZFmcrK8vf/HLX/8PfzNJhlfeUgFGSk293sQ5gfeKJIHBYESns8XKyhorK+v0uj3iOCGKAur1kDRNWFvfoNvtMzU5yeTkFEpFKAUg"
    "wO9fpo+Umlpthy9NYTCI6XTat8S3MH8IqdTbki+KmnjPdXwdVlbWWF3N+UajmCgK9/D1egOmpiZotaZYmF+o+G5Tvnq9hfcCCDBG"
    "MBwmdDr9bb5+r/8qvvWNTYbDPvPzMznfoYPkS+l0+qyurLG6unFDvrWNDUYHxJdf35wvyxzdQYeN9gbLq8usrK3R7fWJ45yvUY8w"
    "acbWRpdhPGL+0CzN5iSHSpy/s/XDfGX4Bb41+Brv42NM2AmCUYhZ84xWUuJOQjxKUDWgZujYNquDZfq6Tef4Okn3XiQfq+ZvxVfx"
    "VfH5JvkGO+PX6+/dvyR5fB6+BfHZZI7BoEO3vc7q8hJrq2v0e73t+FyvRyTGsr7RJYljFhZmaTTKjc9R4yiDZ/8Z0dHLGP9nSN0k"
    "g55mec2ztOro9FJGcUYtdNTDFJuuM+xcpZasc4e+io++D6E+ytRU87adH0qGTE1NVXwVX8V3wHz7sX7ooHbbj5+Utxaf/+7f/V/+"
    "ZhTU//t3P/Sed7orj22//v3f9zGmpmcAGJ59fPv1P/NDn0RJTZqY6Nc//ZmP3nn8vT8opfwV51z6FgkwAiEEQSAxJkPKDK0DokhR"
    "r0VMtFokSYrWgtEoRimJ1gHWgVJh/mdrSdMEaKCDGkKIffwI+8nncc69TfkExmQIYQo+Tb1Wo9VqkiQJSgnCKCAINErpbT6lYqy1"
    "ZFnFdzvztVoR4JiY0NRqIbXaBI16SLNZ49DCDEkckyTJdgp0miYc2lqg1+tt/4yD4ms0arTqAdONJnPNae5YOEYcxyRxilISKQWj"
    "JGGjvUWn18aLQtQtkU9pT6gVM5M1TJCyZC/xTPMpzh15mdW5JXpuk9jHaBnSFFNMmXnmhoc5snkHh9NjDNppqXw1pThnXuBM60UG"
    "NQvOk+kBzqUIBX7KYxKHsAIvwHmHazmcsQz6bVr2cDV/K76Kr4rPr8tXb9So1QMazRbNiRnmjxwniWPi7fgsSeIR85tb9PpthMij"
    "c5l8Wnl0oJicqhPpEUH6Mg35VWai57h36iqisQFugFAhPpoh1Ufp3nGSpdG7GNoTbG6WG591ENIQV2iYb+EyQ1M6JswKjWzIFIq+"
    "8gy0x6TgM7DeMakdTljaPUMvaXNoWiOVum3nx9zsiYqv4qv43gK+/Vg/mvXWbT1+ngZK61viU6LxMx/4wHve+bFPPMzX/niLf/JH"
    "z3DnOx/mT/3Ad9NoNgB4TA74J1++yIn7P8pD736A5547w/PPnsU7WplJJrz3NeCtEmCKD6IExrjtPyslkEoglSQINGEQ4JwrWkyJ"
    "3MtEKoRQeO/x3m8PnPf773OzL3zFz3o78wnhd/GBUpIgCAiDAF/zCAlCyF18GufAe/cW8SkCHRBoTRSFKCURQiKEKMZS4Zw/ED5r"
    "HeCQEmRRxyiEQEmFkpIw0IiiBduYwbn8c5XNFwQa7w1KCYJA4b1FB5IwDKhFEVL4otRQbAfORiPDe4e1rvTvnw4UCklT19BKcSk9"
    "xwvDZ7mYnWdDLNMLOsQqRsmABhO09DRTYp5D+jgT8VS+cS6RL5QaJ1OeGn6DPxx9npVgiWTGYI9ZTKioBwvUtMM5MJljLdlkvbvB"
    "+avP877BR5nNTiCYKY1PSoEMwdcdfsIhJxWxTHDtGL2h8EOP64GPAUuewJmCiAUiFkhRxZeKr4rPVXx+LT6FR6GCBlpKTHIaufkE"
    "9c3T6N4iPt3E2xFCB/hgilTOM9E6zkZ0H4NkNv9ulMgndYASQ+j8AVn3PxOoVZqTGeG0IRARWh1FSod3YJwltRsM+xtMX3iCjv5+"
    "XoofKDc+K4EQHilAh5bpKYkOR7T8kJpW9Iee7lAwSsF4cBbSVDBKBV0JAr8tEN2u8aXiq/jeyvWjbL43u36Uybcf68ft/v0b6y63"
    "wleLwoc+9omH6XYGvPcDH+G9H/jI9t85m9+PP/LxT/LIxz/JS6cv8MQTL3Ll8iKbW22892Zl9dyVW9FJShNghGB7APYKUH77xXzQ"
    "5PZ7pRTFe/OB3bn4+//YDz5Exbebb8/3XAiEFNs93PMAuItv9w8olc8XfxaMz9WEFEil0FqjlMT74oa0GM8xb7l8RaaEEmitclEt"
    "DGg0IoxpogNJmqZIKXDOF53E0u3FQ2lV+vhBvkmXQhHKCJA48kUscCGRt0iffyOlH5G4jFRkOJHk/75EPi0Uxie8OHyBpzqPc8Gd"
    "ZyVYo9NoE6s+mcpwyoIXSKPRWUhj0GBqqcUDvfdxx+geItsoja+uGjwZP8Xn/Wc5VT9D/VCTidYsUa1BTSuUCJAIPB5LRmoT4rkh"
    "ncMbPHn667zr8oc4Lk6UeH09UigCFRJFEbKuuCe6l4FrszXaQHiJN0W0MeCNxzuPFR6JQuYrXxVfKr4qPr+F8Tn/s0LIGl5qnNQ4"
    "GWJEgpUWL0F4jxMjLBmIDHEA8VkIBW6E6z5GHH8VzHnqfonWxDqq0UOLBCkyvJBYEZD5GoO4RX1xms3go3TkgxjbKo9PNRH9LyO6"
    "/x4lX2Z6dppoYhYdNpFagdT5XZPzYFO8jZlMBsy2Nnn55c9xdmigebI8PkCiQYBQNcJQombeTRSvEAzXCL0i9GAECA/WgvUerC+u"
    "saS8q7s/8aXiq/jeyvWjXL43v36UPX7g8/giFSKMcF5ibRGPkxomMkiRrx9WjLBxCjpFuPQ74vv3RvSDwWC09v/80m8dAhj0hyRJ"
    "ineezFhMZgDIstwA3RgL3tPv9en0etaYbMvYNGYf/XDesABzo8eNhKjx5Nm9F9jzPn9wXZ4qvrImUn6as4PkD5RvZyILlJIopdFa"
    "41zeYx4ogrUq/r9n1/FbKUxSiuL3KbRWeK+p1SJarQZCQL0ekmX5Rsp7TxSFeO+KdMA03+CXPn4SgcJ7RzvbZDldZj1dp2s6jNyQ"
    "lAyFQosAlMRqj0QjbHHzocrji2SN86PT/N7oM3xVfh01FzA1OU+jNUktnCWUERKJw5L4mDgb0h/2WJq5QvvCFvKq5B77YGl8NWp8"
    "OfkCjzW/yvHD9zN/6ChGOhyg8oHB4nE4PBAojWo0sIHlau80jQszfOyhT5Z4ffMSBO/z5cIawxF5mM1MsJqtEGRBnvliwVvwjvxm"
    "xPltDbiKLxVfFZ/fqvjs8Ug8Gu8dLl3HDxaR3VX0oE2U9AlsmnuUyBCRaTKvyESE8RrvRe6vVxafaiAGT+MG/x6XfZmJ+Qb16UNE"
    "9RlUsABBLujjHd6M8GmftN9hSp7hwtIyg1hh5AdL4/OyQe/8v+Pw/JNEd7yT5vwRpCxS/ZTKA553eQBUHiFCtPUwM8f60su0V69w"
    "+FDZ82PnZ1trUPoerLBYs4i1EmfBuSIsO3BF5vOr7mBu1/hS8VV8b+X6USLfvqwfJY+fR+KFysvL2xuI1WX02ipRews5HOCyDKk1"
    "hBEahbUCIwJiFB5Q8jb//r0BbxprXPLuh+7nYx9/LxsbHQSC0Sij0+0xHAzzdtjtPu12j05nQKfdZmkJ+sOBi+N4BU8GZLeFAJOb"
    "6LwxkcFvp4mVK2i8Gb6yN6d/ovl82Xxi+7lXiQ6IogDvQ5QCKfOSrTTNCMOgCNw239+XyJcvBPlCMU6f01qjdUCgA5x1eOe3M5xs"
    "LaJRr5MkGUGg8thcIp+1Duss3azLtVGbF/rP8lz8DBfdOTaCVQZBl1QkSAIatJh2c8wHRzjiTnI4O0YjbaFrpWXiEdiIp4aP81+i"
    "zzF3/E7mjhzLTxPwCASmiIEekELTCidphi3q0xNcvPQCR3t3ck/0rhInh8B7EA1PJCNSElKSfJNs60SE4CD1MSNGZGKAHXbpvjyA"
    "U9kBzI/ix/tcUBEeMgwW8xonG37Xv+HA+G7f+FLxvX3is0JIhdYBWodonRXx0aOK+FyrRdQPND6DcxaXbWH6a9juN5Htx6h3TlEf"
    "LSJNG+lThFa4YIJEHWGydhdL5gE20rsZppOEJcZn42oMzv4SU60vUDtxPzPHjyK1yJUCPGTJdlwRCEQwSW2qRW2qyctnnqOz/CLR"
    "8Q+UOj+kyZAGvK9BmgCjXMySdbyv51qzG4IfIIYDhkttzlzq8NyzsCUVhw9SPPWAy3I1/LVuzHZr4zsT+faNLxVfxfdWrh8l8l2/"
    "vxe79vdaBxjnkH5nf1+zEfXGdetHiXzWOpy1uG4Ht9xGnH2e4NS3mDh/iqmVq8jeFjId4cMabnqebPYwnZljXJs7yerMMYZRi7AW"
    "3Nbfv7L1g52xtADCmKzvd4r231oB5sYiaDFhdilVzo1r3/x2XRl4rLU467f/VSk3H2+Sb5fO9jbm87tUSIkUElWkhuVpgbJ4r9hO"
    "C/O+fL5chZZorfYo0VGUpwFKmaviQox5DM1mnSzLyLIUKWWpfLk7d15nqaTKDwOVx0mPF/nfa5GnAAI4IajrhCRKSbUY3zeXxies"
    "ZGj7PNp5mt9Pf4deo0cw0yBohkzUjjEdnERqkRs+ZymjJOZ89wIvh89yn3gP9688zF3cUxqfyzwX47NkcwlREOFIGZIikNRpEBAC"
    "kJDkAgd9rOnRPdfDnRrhVh3+jjLnR55dEqARDmI/4i6O0O6vcWX1ZaJegO2CH3mcAWccLvbURyFkYT6fS56/+bzM44V/rc+w+73F"
    "ojaOO1X8q+Lz2yE+5wJ5iFQglEcoQAcIZ/K4jQcl0EFKVMsN8suOz9ZJfLpJtvolxOi3iGoxrZkG0ZEagboHFWikEHjnMCbBZAOG"
    "7dPUz36NUH6MS+578NxfGp9xHpI2sgZe1Mn7Jo/yrMhwAkQt/8WFwMFogF3ucO7yBs89B8vCcefxEufH7mvj4vzpFxheu8ra1efo"
    "DgK6QximHlO0fI5TTxx7rIUgcOXOX3blsb/GL9qTqDZ+WxGz7a4DuNs1/lV83wl8b3z9KJNvP9aPMvn2rB9KIT2IyCOMRzgQSoPO"
    "1w+8Bwu6lhA1UnQqdg7Hylo/hML31nFPPIF9/PMENqXVbBIcnkYfns65hcB7h8kyTJIy273K1KnHqd39fs7e8yE42ryt58cb0Q+W"
    "lpb+8LlnTv/1a1dXGA5ShoMhozjxSZoilGc0SkiTGJOkIs0yMu98vzsU1lqTmviStWZJCPFWCzBjE92dP48Hc1ep3nU3KzvPPa8B"
    "+6+x7Q/f+MThreR71Xh5B4jS+fIgI7aNkoXIjZN0oNFBQBhqvLdIKXGO7fQ/KcFaXzqflAKt5bYJl1KKMMzVcWOCIjiC96KYyHVa"
    "rQZZlpGmivG9aVl8QkIgNXVdQwAXR+d4ofccFwfnWE+X6dkOiYhRIqBOi1Y4zXRrjnl/nOZwAm/LHb/QRTw9eIzPRL/F1vyAyYVZ"
    "dL2O0gFSSQQSgUDiUbWIqNnATE/QOxbx8hMvoq/VucvfUxqfMWZ7EZZekvqULiv4QUbSriMH4PrgEkdmLdYYfJwitxyqp1jeWIET"
    "Jc5fPEI4AkJCH+BSQTNqkiQ95EhAIhAxiJFAGIE0Ch877EghrcY7W/L8zfm2g4nw26LR3nh3vQBTPEvmu6n4J8TOTcdtH5+p4vN3"
    "UHzOTRM1KqjnG7zBKdzGE6jN09R7i9TSTbAjhNb4YIpEzBPpE+jWvXTjKbKs3PEzrkb/3C8zM/NlapMxs0fmCOo1pCqMHYUgN4ID"
    "7QJwDRrTKfNHNOnXHuPstQnC+v2l8Vlj8c4gAZwB24XeRUZbI9r9FoOBpJ9AklmsNZjMEA8M7a6h1wPTNOXOD+9xSLwAL0Js6pCy"
    "hcnqpAkkmSDJPEkiyRwYK0lTiI3AiWRcwVkin9s1k/1elWWXeL47Po/jdf6eHYHodo3PFd+bWz/K5NuP9aNMvv1YP0rlEyACjarX"
    "80qYK+eQp54hOncatXyVye4mxCMII9zULOnUPM3JQ6zM30G3Pomx5c7fTIeELz5J7Uv/icgnTB4+RNBoIPTu9SO/9so5Iu9pTE0y"
    "2QqJXvwGyzEkR++5zeevu+X4fP7CC7/wwDvv++tTM9M0JxzdjS7NNBVxkoF3xEFKPBwxlDFKJ9jhSDg7IImHi5deefpXwK+fPHnX"
    "Wy3AiO2Bu1Ea0e5NvrUW7ynclPOnc+TpUaWlEO0PXxlfvRvx7Vb/9qqCvgguu/lyB+iD4Rsr33LHnToMqNfzFmd57aPHWo8xGfV6"
    "RJLUSJJ0u81kWXz54lGo41KidQ0dBKggQKuIRCZkMtueqIEKMaElqxtirXDjVOmy+JA4n3Jq8DxPdR7noruQm8jOFyayOsPuMpEN"
    "soBGv8Hk0gT3Bw9xrH8STVAan3KKy1zgTP1FTk4/xMTkFBQlPqCQ+dYag8EIAyrDyxgzSmmvr9Jrb0KrvPFzxXc9JEQ7hbOCE+o4"
    "w3iTra1NVFditxx+KCATeVVmotCpQrsY532p13c8d6WXSKcQFjD5n5UPED5ESQcq90303iMVjPMODorv251AeO+h8BjwhdGALTJf"
    "yubLHfZ3BKEbxmdXLLDeF878bidD5wDi35jv+vh8/UZiZx3J1zPrHNaaKj4X8VlKidJ1VBAhwwiR1cGleTm18wgc0g4Jap563aC0"
    "wpccn/PUlhjbfZw0/jLCXKTBEhOT66hmDyUSFGMTWU3qawzjCRaXptgIHmGDB4Dp0vgsAbL/LcLaefThhwibs0gJSAeBAhEUX8ei"
    "bCXNEKMRvV7C1Ys9NlY2aR4rMT47h3PjDbLAGw/yBOlwie7SFp0BbA1gEAuME2QuFz2yLMivu7cHEv98sa3NY4zGyxCvI1QQogOP"
    "Lr5mwuYxT1iX31C5suMzr51Cv5PuMj7O2Zmte0rQyyLcp/hc8b259aNkvje9fpTIt2f9UBKlaigVIGWA0DVIUnyWd+3BOYQOCTJL"
    "LTOoROGtK3f8lERkMe70t7Cnn0CtXKG1tcZUZwPZ76DTGGkN3ims65INVxmu1Zk8802W7v0Aqwt3gwxK47M6YPTFz1I79030Bz9G"
    "MDWNFCK/9EEAqrjVdyYvqEkzRDJExAM2LyyypdZo3Obzd5wBcyuPp5/5wot/6nv/m999+OEHf/jEicMkxiCRGOswaYYxln5nQK/T"
    "p9MdcO78K/Tb7a2VjUt/FCf9tVar1fnEJz5RWl3WTQkwY8HCWlf81+Kc3/XMX89FlnyQx+/J/20ecIraqv3X194EX97iahwQ/YHw"
    "7W71JaTYbrulZG7g5IXfbrMmpcQYUzqf9+POSxRquURrSRjmfeUhN8Da4bckSYMsMyild3wkSuLLXbolWuaGelumzWq6xnq6Rsd1"
    "GDIgJcnrRwkQWuLqIIymHtcwptzxC3zI6fg0n48/y1fl11BzIZOTczRaE0xfbyLrChPZUY/lmau0L2zyof53c79/T2l8JnMsx8vo"
    "uiIkIGbEBHXiLKaXtqmZEIwgsQmxTzB+iB32GZ2PkWcdnZUu/nh542dMPh+V1yirkJnkLnk3m65Ox3dRMkCEDm/BKRDa46XDWJfn"
    "7VhX7vxwbjs9ciebz22fYnlnC1Ejt0XwxRx3xcnlwfIVnpPsnLKNFzK2T1fddgkSB8A3jsPWjuPgt4/Pztni9YOLz7ufO6c0sjgJ"
    "3InPdlcXBpB4Z3e1cnx7xmcpBA6FkDo/rc+2YLiE7K4QDLYgGRCYJL+ZFwHKaZxW+GaNUdzAZKZUPksN2X8aP/o1rPkSE/PNb2Mi"
    "Gxcmsm2m5RnOLS7T7v95TPhIqfHPW4Py4L2EtA+igUn6pOkQY5tF6cwI70b40ZDhap+LV4ecPQs9yr2+xlhMfn6AJ8A5garfD40G"
    "InoW7SNqeJzO2ygHFlTs6QsHMtvJwipx/u78/F2pJeTmu+P4d32GCeP9oHMHyHfdTfn4f3syE4v/Mi5BKk+gfOPxeeeGypYokO/X"
    "+lEu35tfP8rk24/1o0w+KQROSITO9/e+20GsraBXVwoT2T5RmuKFxIchodRgBV4FDGv1IoO6xPVDh6izz6O++jvIU0/QmJogmp8j"
    "OHoIGRyHICy6rDl8GuNHI2yny8yVM7S6qwzf9f0M7/tgefHZenS/g04GOcdoCFENP+hhBz2cCnBe4NMEnyW44ZB0q01/fZWz67B+"
    "j+TO2zy+5Ifot/6QgjOvXF5MF47Ohd56Rib1CPDC44THKcg8GGdEp99js71+KR51nwO6vV6vtOyXmxZg8oHz2+KGtQZrTTFINr/Z"
    "cLtuRnalT45TK63zu+q69vfxZvjGi6Dd9kAoh2/82cdfwjzdzxe1jpoo1AjC/L0+L8kIgoAgCIqTHVEqn/e+6G8vGBvpbRvJKk2g"
    "AtAUWUz5hU3iJmlq0VphjCmZL//ZfdPj6miT08PneS55jkvuHJuFiWwiEhSahp9g0s5xqHGUE+okh9rHCIb1UvmiLOSp4WP8UePz"
    "zB+/ozCRlXjyFNM9JrJS04omaUa5iewrV15kvn+MdzTfU9742Xz+hYQIB5lJmQ0X2Oz1ubZ0nrATYrc8fggYkfsDxhBmNZzNsL7c"
    "+THm2y5SdIbUJmQ2y8WFwsS42E/nJ+bOb5tTHxzfrg3+damSewWOnb+v+HaLz7cSn3dOEA86PjtXxGct0GpXfPb5e8fxOQwD0jQX"
    "iA8yPoNASIXSGqUCtLK4XfHZe098gPHZeQEYvNkiG6xi+88g2o/T6J6iMVpC2txEFimxwQSZPkK/eTcr4kHW/Em6rlkqX2rqJGf/"
    "b2am/5ja8bGJrHwNE1kQwQS1qWZuInv+OTpLL9I4+UiJ8yMXcIUgN2e1KfhJhlc6LF86vyvDBIzNN4xJBsYIvACtXMnzN98AC5GL"
    "MM5aEDHO5a1WnXdFZt1Ohp3ftd+ztmy+vP2rEDvC87a4sUvIwO82K99+dVeJxW3MV5JA9Mbj887NvXW3I99160eJfPuyfpTI96r1"
    "Q+xaP3SA0hZdCEnb60dy3fpR5vj5gqvfxS1vwPlT6FPPMHHhNFMrVxG9TVSa4MMadmqObPYwvbnjLB26m5Wpo3RUrVS+JIhwv/tp"
    "Fl7+BtE976B1/DhS7V4/0m21QQiJaLaQtTpTUw16v//74Gfw936gvPmBQVGUqaYZIh5Aa4J0bZXht57Iyy9TSG2eAJMBQw9OghQQ"
    "CHfbx5c3KkK3WhNPfPOpZ16em598zzveea83A89gMBIIR5YZkiRm2O1x5fIS7c0OK6vnn1vfvPg1YJGSH/rWAszOQjAOOEVW284i"
    "4TxuO4VoZ/HIB96WJsDsTf/b5XMgBFKNs0ny3UN+GrNjRJWXIdnSFrmxgCCl3K6ttDY3nIrCgEajhpKQJAHWWWyh/rVaDay1jEaj"
    "V9XE7TefUhoQ2yU+UklQ4KTDSY+SilRm+WRyDoegHhjSWoaUkGVpuXxe03M9vtF7mt9Lfodes0sw2yRohrRqx5i6zkQ2Tkac757n"
    "TPgs79Lv44HV99PwjdL4TOo4NziHWchNZC0pHoklb+UcEQGvbSJ77dQi/kMlfv/yhAe00wQuzzIJbEhoIwJXR8sAEXh8kG+wpfDb"
    "qYDCy10Bslw+dp1hWiwWV9T97u7YU5zo7O5OV/Hd1nw3is/5CeHtEp/FrraX+TM3AQxpNGrIXfHZ2BvFZw4sPssiPkslchNZLfJa"
    "b58hxieYQqFDS3RA8dmhUXYDv/llsv5/oFYbMTHbJDpav4GJbIzJRgw7p6md+Tr18Lu4ZL8HW2J8zozHj9qo1thEtuj5qxxoDaL+"
    "miayzz8Ly6nj7jvLnB8S63Vh1BpiLUhZx+sGRAppQwIHoQTpQVqPiD0D4fEizcuDfLl8e3+0wG/3s9+l+bLn/xZznNL3L2+Wb3s/"
    "ezvzlS5Av7n9/UHwvan1o1SBfB/WjxL59qwfKjfflREI6xC2MJnNMiiEVu8FumYIG2mxfmTlXl+lUJ0txOkn8N/4fSKXEb2OiWzS"
    "ucrki4/TeMeHOHfvh3G1Zml8mfWotVWC9jpED4Ex+UYZ8hKfIMonahrnz+EAv7ZOd/kqzy8aXjnqmCv5AMQpjQ8CvA6wKkTpCBs1"
    "MK3JXCRPMrD5dFbeE6SeofNYneJKPuB/K/WDVy6f/vz01OH3fP1rz9xnLPX77rnDe2cZjWLanS6bax2uXV7j6rUrLC5dfHQw2HwU"
    "uOy9T24LAWY8aGPTHLddL7tj6rS9aPidlKLxxdy9AO/+mfv1GJ8miOva+SklCbQiCEKCIMM6W/Rmt9uGT1pLsuy1fub+8eWmV/nv"
    "yw2nNEEQUKuFWJMbAglZ3Mzb/G4qLz1yaC1JU1Mun/RooairGkIILozOcmrwApeG51nPVujTIVYjpFbUfIuWmmZazLPACRr9JolT"
    "pfJFRHwlfoLfDv4jW4f6TCzM3YSJbEb/WI0Xn3qeYKnBgjpeGl+WmW1jM+kEsRtxXM7T7W+x3L5EbRjiBmBit60A+1GG3HLojrpB"
    "XeR+z4+x11C+SRHGIZRAOAlO4K1A+DwW2mI2S583u7gRT3l8r7cE7G4h8drxpOK7vfjG3RfGv1sIkEqiA32bxGeP1nnnhZ34HFKL"
    "DLaoPR/HZ1vUm2dZ3r5YKUl2HeR+80npETJA6ka+qRmcgs2nCbZO0xos0Uw28XYIMsDpCRI5Ty88webkfXQGE3ivS+Vz1NHdr6KT"
    "XyaaGDF39NuZyIbgmjSmJzl0WPPNRx/l3OIkYvZkefHZGLwrWrI7A7YNbo7R2hrt9SsMhjUGCcQ3MJHt9sAoU/L89TvTUsh8jyUk"
    "zkvceJe6x7AQdjXWeNWsL43v9d99U69XfLfO9ypT8n3lc9ft73d91/x1+3vrbuCpVy7ffqwfZfO92fWjTD4pPCLQyFo9v6yXzyJf"
    "ep76hZcIV67iO5v4eARBiJ2YIZmapzu1wPrCXWw1G7g4KZXPhTXC008S/fFvEdmEycMLN2UiO9UKqJ/6GisptD9+rDQ+Yy0yGSFN"
    "kgtVox5MTWMWr5JcPEvmBMZ4sszlh+jGEMcpaRIzGkGWuZLn71igzbsKuUIQdFLipMIJj1fFIZYossgFeFmsJf6g40uuH0ghCmKx"
    "Uzjq/a57+jevH3zz2S92Hnrwu35D63By1B/+pWemZxekRidpnrXU6/TZ2NhI1tYXn7+29NIv9Qcb37rrrrs6HMDj5gQYZ/cYiI0D"
    "oSCv3ZMid64WY9OfXeU9UgqsFddZUu2vyjbu4CGl2K63HPeQr0U1srrB49GBxFlDZgzO5b3knbOMRmJXM6xy+JRSCFEIQiogECGR"
    "iwiDiFBH1IKE1KVYLAZDHNQgkvgGBIEiSdJS+SQSJywvjU7xZO8xXvGXWA3X6TTbjII+RmU4WZjIWo1OA+r9BlPLLd4RPMRC+0Sp"
    "fCKLeLT3VV4+9iInp9/NxOTkTZnIZqOEjeVlXv7mS3z0w99fGt9YqAh8biJrrWRCt8iSHmZrQNpNMO38cBVTmMjGCp0plI+vs2sr"
    "Y37IG2zo8kVBeLGrbH7cCmLvDfrB893ao+K7vflyEUFsP5VShDqgFkZk9Rp4hw5kfvNrDM5RxGdXxGcOID6Log2mBhliqaNsHWnq"
    "CJ8gRH5CiDToaERUVzSsQGlFlpYbn0EhSPH9JzHxl1HmIi25zNTMJmqiixYJUuyYyGa+xmB0msXlJ1ivf5gVfx/QKI0vs4r44m8x"
    "P3uO4PC7X8dE1mybyPZ7Ca+c77C2usHCbHnj56zN863HIc44EHXSvqe7NKAzHLDVh0GSm8iawkQ2LUxkpfAlzw+1t0Wn9zsZEl7s"
    "WDD4m2nVcwB81wePG3mOVnzfMXzbosuu3yG8QBX+hLv397uFv7xN8fVIb/P1Q2vQATaIUDpC6BqyliCyDKxBGIMKRoReUvcCFSiy"
    "kvf3XkpkliFefhZ/+gmC1WvU2muo7gaq381NZJ3Bo7C9PmmywXDzMqvnn+XqPe9jaebOUvkyUcP9l89y7Oy30B/4NiaytjCRNTsm"
    "smvnr7EZriJL5LPG4pUCFeRFqs6DrmNSw2h1hTRzJKnfLvExHkYeMqFyz8Ky1w8h937HvQdXZHlu1/Lsmrj+4Pd/Nw57hcKynQUz"
    "znZ2NwyRb5TvhVNfe+HBd378X8fxIN7aOvy3WhOtidFoRKfTYTjqdF46++gfDgZbv+2c+SKwdfHixbI6Bt2iALOrN/eOmZPcYxyb"
    "tzLTBEYXee2+UKDVtrO2lBIhx2qx2serW/AJ8p72RQ/53HU5wGQh1tYQyhNoibUZWWaL1MQ8TTEINCYzu7ph7T/feNEIVIiQgk7W"
    "Zt2ssZGt0/EdhnJAqlKc8EivECiwEulDGkmDQKlS+UIfcSZ9kT9If5evq6+h5kMmp+ZoNCeYeQ0T2cGox8rMVdrn23yg/3Emiy4R"
    "ZfBliclLaOpil4lsgzhL6O8xkU0ZkWD8ADfoMzyfoM4XNa9lXl837pKjUV6hMolUCu1CQnJHdwKHj3LTJ68A4TDO52JHyXzCvbpL"
    "jsPhbjaYvQV8t6YgVHy3Mx+Fp5RSeic+29wA0No6UoEOFNaaIptMFmuFyF8vPT4Xa4cOc0PAbBM5XEb1VokGbUTSp5amGO9xaFI0"
    "KgqQvoHWTVKtS+Vz1FDDZ5HJryHMV5g81KA+fYiwNjaRDclNZG1hIjsgHbSZVmc4v7jMlvlhrPpIaXxplosqyoH3KjeRpY5JBqTZ"
    "CGMbr2kie+4sdJTjcInj553HIwvtIi/xUTqEoI6ohWhCIu9xQb55NhZknJv0ITN2NXgvh+9VXczGAri/qRv03UdIB8N3qwJvxfdm"
    "+SgzPu8qTR0LLuOYGOza34sb7O/zNsKqXL59WD8oe/3QChUU60e3jdpYI1hfo97eRA/71JIUi8epkLoMCFEoHTFqNkh1uePngxry"
    "3Euor/0O+vSTNKYnqM3NERxdQAYn9pjIUpjImm6X2csv0+qsMnznJxkUJrLlrB+OWreDjgsT2eEQ6teZyLrrTGQ32/Q3Vjm7Biv3"
    "wdEyx488I9ErjZcaKwO8CrBRHd+azr0I0xRpiqwNB1nqSZ3Hq9GeXXYpfNK/eifvbtAS+Nvs/0rlc3vNoF9LV76+1DA3qs7nV56p"
    "88b4/oe//w/E3NzE2XZn+Venpw//9D333jPRbm/R7/UxxjEadX/bOfMksHUQpUc3LcDsSW4S45IjUQQ2TRAGhGFIvRaB9yijsDrD"
    "e0hTs935aKwQew9a7/zan/qpnxJf//rXxSc+8Qn/q7/6q7e8RI35pBIoqbYXhjzVyRGGmiwLcNZA4DFSolXeOcUVzvzjDJOxQFgG"
    "Xy5aeQa+x7Vki9Oj53k+eZ5L/hyb4SqDsEvSSlAioO5bTGazLMRHubNzD4faR9EuLJUvdBHfih/ni43PM3/iDZjIDo9wf+O9pfFZ"
    "ZxFARIR0gsykzIWH2er3WVq6QNgNMVvgBx4M+EzgY0HN1HAu3XNyUwaf8zvNI/NAY/NU3cLxW9jCMHYcjIqbZrwvVOBy+fh2+3dx"
    "nfY9BhHj7lMVX8X35vjGmYlBkKeGIzRB6AiygCALclO2Ij7n9epy2zgxj89JyfFZ5DcXtoOP16D3LWT3CRq9wkQ2a6PYMZFNa0fo"
    "R3ezFrybNXkXHVcrlc/4GvG5f8P8zJeoHX8H08d2m8i660xkRW4iO9mk9u4mZ849R2/lFPU7P1Je/HMOUZi07jGRvXoDE1lH0aYY"
    "jJHF98OWG5/Hd5iFkJGbeLs9ZrG+aJVZdGgvXmePP0dZfP7W/9GOJuML7a3i+xPNNw7jpawfYu/+XspcuAhCXezvQ/CezCi0Nrv2"
    "92b735XJ95rrhwkITIB1eVa7sTLPQBGvXj/K5Ms/v4dhD1Y2kRdeJHz5WYILp5lcvorsbiLTBMIIOzVLMnuE/txxVg/fw8r0Mdoq"
    "LJXPBCHm936do2dyE9mJb2MiS2EiG9TqTE026P3+55BMIwoBpqz9vZdFNkSaIZIBTL6GiazfbSIrUBK0cKWOnydvVDBuh+KdI2/J"
    "uWMgO+4qOV4/cH7P2lHq/L2F99/wRUHJ47fzit9dBX9dZe1eEUbsxKRCtXmj8flf/OL/Nl7Jn/sLP/KzzM/PMTHRZHFxic2tNQAD"
    "jA5SfLkpAWYsvOzuH6+UxHuFMZIoCmg2a4BH6byWMcsyhFDbru+56axFIPO0sp2fW8uXFtwrr7ziPv3pT/uTJ0/acd/tm73gQgi0"
    "CpAy72WvlcQhEVLgZJ55LKREyYDMZRhhQSpsmLdfVUXp0nVC4P7yCc3Id3ms91RuIlvvEcw00K2IVu0Y08FJhBY4a0myhDiOudA/"
    "z5mrz/Eu9X4eyN5HnVZpfDa7sYmsK0xkwxuZyNoenW0T2WX4UHnjZ4se8coFaKtRiUd6iUxCdNZAGI0WHq+K1uLKI0KPyTzSqW3D"
    "rLL4dhvobQvQYxNUdmoW/a4N1t6qt4Pnu7VIWvFVfG+cLz+9pCjxUXgUQqrCQFaA1gibgs9wWIQOCEOwNY9S5cdnRIBw6/jNPybr"
    "/0dq9fjmTGTPfp2a/m5M+N1YmqXxGesgaaOsv2UT2eeeheXUc/ed5Y1ffoquChPZCOtAygY+aCIijXIhgfNEKq9KkhZk4hkkHi8T"
    "rCt/fuxVJAXeG7y3eHHdLfL1JRViryHqwfDdrG+IqPjeJnx7PX/2mQ9RZLzs7O+VUkRRQL1Ry0UQrXbt7+X2/n40GuUGmSXyvWr9"
    "kLl5hbAgLCAUqBRvMpwxCBSB9UTe5euHlOWOn9bI/hbyqcfh0c9R8xlRq0lwaBp9aBq5y0TWZhkmTkk615g69Tj1Bx7h7D0fwkbN"
    "0vgyB+H6GzORfWEx45WjjtkSx885j0XhdViYyEYoFWFrTWxrKr8pTzIwHilAe9CpZ+Q8VifbJrJl8d3QxskWHXx2kj2Kxi83OADz"
    "HDzfTT3EgfDt2Wpe35nzVceHfjt7bWykPR5fuQ/x2XtotVo0mk0mWxPjcqc3PIKlCjDjsctrL1URAEUhsAQYE+QZJs4hJXk5jwmK"
    "NMH8oZQkTVKUktsXY319WQP14kNb770VQpirV6/Kz3zmM/5Hf/RH3c1d3DEfeU2oqiOF4MLoHKcHL3ApPs96ukLPd0j0CFGYyE7o"
    "aWb0YY6oE9T6TURhIjvW8febL/I1noi/zO+G/4nl+U0mj8wRRA1UsNtENv82yXpErdnCTGX0j7Q58+Rp6lcnWNDHS+PLsnGmkkA4"
    "Qexijsl5+oNNlrcuEb2GiazacujurvTJkvjGU8PhyHxWBAy/c0IkbjbclMRHxVfxVXyvxZdnJmqk2jGRdVtPo9ov0egvUS9MZL3U"
    "WDVBouYZRnfQ1u+kPZzAWFkqn6VJ0P3PhMkvE07EzB2d/zYmssEuE1nFNx/9GucXJ2DmZHnx2ThE5pCe/OTNdsDN3rSJrNW25Pjs"
    "d2q5XYwzEnRejuS9xAuZKy/jPd9uLwm/y0i6zPmxfbGH7HGzvYWjw4qv4ntL+Yq37zefUvnuc+/+XmNMSBSZwtz2tfb3eYZJmXxa"
    "SWSoEFEuNPtXziHPPE904WX08jUmO5v4eIjTIXZimnT6EP2ZI2wsnKTdaGGQpfLZsE72hV9m4cyjRC79tiay2jmiCU9jeqIwkf0q"
    "KzFsfezPl8aXGUeQxLmJrLUQ92FyGrN45XVNZIcjMMaVOn54l4tqQiCyDJfJQheQOCFx0uOV2LEyGZvIjr1DnC+XLzcZZTtbKBCv"
    "muDiFn7e24/vtYSX8XmIQMj8WXQB2RZvxgIxnn3RD7yzNFstRqOYWqO2W3S6aReuAxNgxoOYu3vn/9VSI6UkdBGBDgl0jUSnpDYh"
    "9RnGZ8RBgopCpJNorYmDmDAIkTIf0NFoEAEtwJGn/2Te+8wYkw0GA/uZz3wm3xffJJ+SCovl1Oh5nu49ySvuImvhBp1Wm5HuY5XB"
    "KoPwEmEVOgloDBtMr0xwX/Ae5jePU6NWGp8wki91v8iFu88wN3OS1tRUccMEIFHFpcjIyDAIleFVgukY2strvPjMi3zoQ99dGl/u"
    "ag/ahvjUIoaeZlTD9ELcuiEdgO95/MjjMxBGILMAP9Bou2MgVhaf3zWJrTcI3pjpaMVX8VV8B88HCnyC6z+BTb6CNpeIxDJqaiM3"
    "kSXdZSIbkPoaw9FLLC0/ST38CMvRvUC9ND7jJO0Lv8OhuQsEhx96DRNZAaT57i/NEKOYXtdy+UKXldUNFmYoNT4LRL7pNDE+EaAi"
    "0sFeE9lhLEhd7mOSZpLUBHiRbZsAlnd9d58MpmAlXuY3bq440doWWlzRfdf7vQkBB8qn8n7O4naZHxVfxXdzAnkp+2elkLIo9VEa"
    "AoEKIqSuIXUNUUsRaW4kK7IMFcYEMqQuik5EI1kqH0ohTIp4+RnE6ScJV69R76yjb2Qi2++TZpsMty6zeu4ZFu99P4szd5TKlwmF"
    "Pvci4cXT6Pd88LVNZJ0pamgsIo3x6YiVV66xXl9FlcjnnMMrDUrj0xQUMBNiUntTJrJlf/9yp4NdAkImwO7qHLRr/diuoPb+VbfN"
    "5fORd0Eyijdi6vS25XuVCPMa4sguL6qdEqSdS7wv8VkIdKgRsSQINW9B4sutCzBKSZQUBFLnJrLpFuvZBptmg67vMmRIqmKsdyAk"
    "UmiUDwhkRFPVkYg8Da/IIcqytE7elsGSl/TJnWvkieP4pkdFCAhcyHlzii+Y3+Mr8muouZCpqTnqzQlmo1kCGSEROByJjxmluYns"
    "8sxVOue6PNz+GJN+alth22++LLXb6WkBIYkd0VJ1YhPTT2NqWQ1vILEJsY+xfogfDhmcj/GXsu1Nall81rsbp8+9xknMnhaFktL5"
    "3Lh2sOKr+Cq+7zw+UUOPnkG2P42wX2HyULMwkZ1FBYdf00R2Sr3MxaVlNs0PY+QjpfEZY/BZVmSYKMj6IOqYuE+aDjG2WZjIxoWJ"
    "7Ijhap8LVwacOQttKVkocfzyVOc8zdoZi000qh5C0NwxkcXjNCgP1npUAjYpTGSLevTS+Ha3iIRdXdTG7Wpv4scdKN8b2C1VfBXf"
    "W8lX3ICUwZebyApUGCAF+O4WcnODYGOdWmcLNRhQSxOM9VilSXVAKAKGQY1hs759l1UWnwtCgnOnCL7+WYLTT9GYniB6PRPZTpfZ"
    "K6eZ6CzTf+B7Gdz3wdL4jLWIfg+VjvI6iXgIYVSYyPZzE1lfmMimCW40Imm36W6ucXYTVjLFsRLHz1uLlQqvFD4z2EDjhX6Viaww"
    "PheCvCdL2TaRdd6Xen1zUcXtkQIKI669e5fX2eMcGN8bLFh52/Jdl/1yIxHGu1wodM4Vn+UGndn2IT4rKb1A4L1HyX00HC5HgBHb"
    "Ro2+MJFdzNqcGr3IC+nzXPLn2QpWGARdEpEgCaj7JlPZLAvxce7q38uh9jFEGqCkylOMAGuzCKgVAzgeBVs8zS1pdkKgbchvbv4a"
    "Lx1+ltbxWeaPH0ehtru8mO0f6ZFCMxlNMhFNUJucZPHCOeb7r/CO1kPbk3u/+azd+UIJB6kZMacOsdnvs7h0gbAT4rY8fgDeCHzm"
    "8bEgMhHWxzs16iXx+VsoIrw+DuZdjCu+iq/iq/huzGdcxOjMv+HQ/FeoHb+f6WNHvo2JrEQEk9QmG7mJ7Pnn6K6conHHI6XxZZlH"
    "mFF+8+FHYIbgJxhe6b7aRNZC5scmsuNFPSn9+u6c+OVrMd7hrdsxkfW5GXi+kcnN7LB7M6QOhO/m73cpmkvs2XdXfBVfxXcDvl0C"
    "0X7zCZkfTzLoIfpbyAuniV56hujSy0ytXkV2t5BZDEGEnZwlmTtCf/Y4a0fvZXXqGJkMSuXLVIj97G9y/MJjhHffR+v4MaRSr28i"
    "O9Wg97nPIdwM3PvB8viMz7NwshjSBDF00GztMpFlx0SW3SayEGYQ2LTU8Rs3hsiXj6KtfZGKeL2JrGeviaxixwy6PL7X37+81t9W"
    "fN8ZfN671xBhdhS1XIDZ+ftx+dH2nnXf9YO39qFv9o2KgL7b4rHe03wu/T36rR7BXBPdDG9oIpvECRf75zmzmJvI3p+8j/n4ME7l"
    "Kl2j3pwAgl3KlSmuhBNC2B/7sR+zt/JBrLE4B6aREgYR1mV4abCAJCAiBCAlZsQQwxBn+3TO9DEvjzh/9jLf9362DX/2m8+5nA/A"
    "ZRZiiUISxhFB0kBZjZAOVO627T3IEJzxeKkx2yV95fB577f5dpqk+N3Z4fmmf/zcVkzBKSq+iq/iq/he82GsxaYZwsrcMPZ1TWSH"
    "2KUO5y5v8fxzsBwr7rmjzPGzIHSer5Fl2EwjVQ2vCxNZHxJ4TyTzDBNlPTKGofToWrJ9UFfm9d17VCXw1uCdzVtQij33j9t/FgJ0"
    "CML4A+YrNvBuF8jYk+gm+JzzuuKr+Cq+vXzjN+w7n9KI/gbq6ScRj32ehrBEzQbB4Wn00RmkLkxkbWEim8QkvatMnX6S+jseIb7r"
    "A7iwURqfcR7d76DiAYRR3kptfEoehDc0kXUbm3RWrvHMesbFY5pDZY6fM/iglj9Tgw0ClAgKE9npwkQ2Rdpc1LA2N5IdWU+tlqCv"
    "swQq4/vnUSBVvh+QEozFG7t9+OKdR+aNOne+lx7qGgLhD5ZPiF21KH5bXJPsnNlUfN85fDt7VLdHZHlVSrbPs33dWBTcvn/OOxRa"
    "68vie0vqkPTNDRzUqfOl+Pf57eg3iQ87mkdm0LUaQRCSSwl5HrsCdL1OMBnTr0E8MDw7eBJNxII5gdUxAA8++O7vf+rprz5VfBVc"
    "oVylQHry5Mlb/PKBzTxKQRZkCC8YuQHH5Dy9wRYrWxcJByEMwCQGYxzOWtwogy2DH5jtGvksM6XweQdK5acZrpgI+Lym30mPEx6n"
    "PCiPt7tOpQvvx7L58KLiq/gqvoqvFL4082gzIBQW71PynvFzDFfXaK9dYTAqTGRTi/UOl1lG/YytrqHXBaviUvmch0jkdi9GgLN5"
    "q9O8u0Y+TkoXNchulxu/K/QsV/L6gSAUPueT4zs4hZAghUfikcojhd+5nxvfxLmdevm3lE/mT+Ffn885GwBhxVfxVXw7fDsC0f7y"
    "ubDO8Au/zeFzj1H3GZNHDxM0G4ixCfnYSNYXJrK+RWNykqlWjfqLX2ZxZOh87EdL48usR/U7qGEPrEEMOzA1TXbtKumFM2ROkNnc"
    "RNY5h7WWUZIRJzFJD2walzp+3udGHELkrZGdyH+X1yE+quGtA6HwJsM7h7AelXqEHP/7cq9v/l3KewU5KfIFTIjcJDiIENYhAgHS"
    "QMEnbb6P8O4t5FMV358Evp2n35Xh4rbTsUUR7MZbqZ3379TKCwHOun3nY1eTudtSgHEORKa5KM5wZup5HjryXTQnZhEeTGxITYZ0"
    "Mv//GJywWJ/g4xgVCtbXllhbXGSgRwhl8B5mpmc+XChYo+LZE0IMTp48aS5evOhu5UOMSwUH6YjYxgglqPkmhziEtJbleAkzMtih"
    "g6HHpeAyUKlGJgEDN6AZNHHeoVCl8IFgkI4YuiGqoag1JqgFDYI0RDUU0slc0Hc+t0LI3FjPI9vKKr6Kr+Kr+L5j+bxzBHMPEWfP"
    "MqMNoh6Bm0XYNrY3Ih7EdPowHEFqILOQpILMarwypFlSKp8AeklGnMJkLSCcbAARYaSpR5rMKYx3uGLjkmW534pxuadinKQHwGcK"
    "Pk042UDQIOpGNOoa6xWG/NRImpwPA3abL7s9+Lg5PudcUPFVfBXfDt9YICqDL1WSiYsvMnftZex7Pkw4P58LL66oYRx7JTiXK0KZ"
    "RWQxJENWzl9lmSXqHyuPzzqPyzKEzRDeQRTC1BysrGIGQ1LjSFJDavIMcmsdibFkQlKTIGy54+cR+DRFZAk60KiJCVSjgYpqqFod"
    "5RxWG1SqEdYgTAYmxXroCEhM2XxyD59utZDNJrreIKg3cc6hggzSDGcN0mQIa3HkfJk1FV/F98bj365W0jvZL2OFmVf5+uyqtsZ7"
    "jzGWLDN5u/t95rtOhLn9BJjBoEctrHE4PcrR1ZMMN0bEE0sIJbCZwaUelWnIPJlNSU2KTRNsOiJNLPXTE0zHh4iOBQyyEVrnXZSA"
    "AdAGNrXW3Wx8/HCLj8Ggx0Rjig/YD3Hx/Dn6q33svOBaa5FhsoXrWdzAY/sOP/LY2OFHjmToMH2H2KwxG80z0ZhglMbl8DWn+IC/"
    "nfkmK76Kr+Kr+Mrhq80wCO/gzOYkU+faLCQz1PUWad/SEy1GgcSEDuscmbDEzpE4Ty9zjAJotqZK5ZtszNI98YO8uHaOOdFjIRXU"
    "5RLxRpfuUNOPoT/0jGJPnDnixBLHnmFq6UtozE4fMB/U5QrxRm+Hb1Twpd/5fEIIV/FVfBXfDt9YICqDL5gKEWHAKEsZra9BlqC1"
    "zj1ChMArnXc0S1NcPMIO+sSdDv31Va7GYKdmSuVrtWbh+HG67TOwvo73Du00JjUkM4fInCdLM2yakhqDyVJMHJNZqLcc01ONcvma"
    "s7BwiO56DTY2cj7rMZsbpM6RekitwxpHZhxpZjHWYJynFsHsVPOt4dvaJHH2dflmKr6K703wRUEAZLu8YHayXHa6JIntLJlxuZIx"
    "uQDcbDaZnZ3FGLPvfMXDMG5KfDsJMFcuv3J1enryxKGPTPORte+l/VzMN659BXssJpuyOGkhc7jYY0cOYpCxRA0lcjRJGCvumLmP"
    "hx/4KPccv4MzZ88yOzNFv7/1dWAR6N51113DN6habfO9/73v5uPZJ+k9P+IbV79CdrTDual1kA6RSVzicbHHJwIVaxiCH6mcb+o+"
    "vutd38vM/BTnL1woj898kt7zQ75x9atkRzucn1rHK4fIVM438lDwiaHAjeTB8tlP0nsu5zPHOpyfXMcrj8wUNvG4oYcM1EghhgF+"
    "JAkTzR1T9/KJiq/iq/gqvtfge/i978Ye+XOc2eiz/PhvsPBSl4nGOhJLlgYkqSdOHKmRpKkkziSpl6TeM7kwywP3fqLc8XtfndH8"
    "93Hq2it884mvcmgPX1jweVIDaaoLPrHN9657v+uA+XpMNDb+RPJNTjQ7QRB1K76Kr+Lb4dPkAlEZfO97uIn4nj/Lxcun4MpltlZC"
    "AgFYizUGaywmS8kyQ2I8MRKjNSKoc+KhQzQ+/n6WGuXxvfd9daI/95fppJsky9fY2moT+HMI73E+LzkySUZmM0bWM/ISFzURWrGw"
    "oLnvQx9gs2y+H/lxOqZNsnyN9lYb7c9/Gz6Fq7dyvsOa+z78wYqv4vsTy/eedz+A1DVAIoREyh0Tmp3yJ4GUIu/IphRhGBIEIbVa"
    "yNGjC9xx/DhXrl7ZV77rBBjLAT9eV4Dp99v/+sUXTv3j6alW9L6H383dJ3+GH9r8QVb6K1zZXOTaxiLrnXWGoxHGGKTXNOsN5uZn"
    "OTFzgnsW7ubkwh1oQk69cJbLV64xMz3xleeff+x/FkKsnTx50r6ZwdvFpx944D710z/w0/zQ4AdZGaxweXORxT18FukVzajB3GzO"
    "d+/CPRyZPowm5PzZV7j0ypWS+f4aPzT4M7c5359lZbDClc1rXNu4xnpng8FohDUW5RWNqMHc3Cwnpk9w78LdHJk+UvFVfBVfxfc6"
    "fPeqD3/sU6zdeYJO+yL97grD/haJGWBtitcCVVM0wwbzzRkmZhaYnLmX6ZmHcBzn3NnLJfM9oOa/72dZX/kwna2K7xb51AMPPKDf"
    "JJ+/eOmyS5LBL5469dTnhBBbFV/FV/HlfJvrPc5fuEBpfB/+U7p+8iScegp/7QLp2gqmvYUdDnBpXiITBpp6vY6enCGcP4I4cTf2"
    "/veRzJxkZqNkvnc9omszs0xePo27doF0bZVsawPb7+GSET4zaAGTUY3Z1jTR/ALiznsx97+f2cP34Su+iq/ie8v47n/gXu3Iy7jx"
    "HmstSuWljWPTXa0VUtaYmppgcrLFoUNzTEw1qUd1Lpzft/h8fSNzT96Y7MAFGOFfpzWeEGLqp//q3/mH0zOH/sadd5yYffDB+3ng"
    "nfchpCcxKUkWk5iELDNkJsvNprxAeAlOg/Osr25w8eJllpZWMufS3/0Xv/hP/1qr1er3er03/YGv45t68MH73cm77tDOW2G9xfiU"
    "zOW1Y5nJsJnJnZSNwFuJlor2VoeLFy+zuLhc8e3ic1iMy/mMNWTGYDOLsQ5hBN5JtKj4Kr6Kr+K7Bb6Tx3VmOsLZLt52wSUgbOF+"
    "L7FeY1xEapp4V6O91av4vnP4zMmTJ4LMtOUt8PkLF17xi4vLw83Nlf/r//3//tU/q/gqvorvLeK780QgB1syHGwRxm10GqOsxTmP"
    "kZJEBgx0g65qkoQNttpvBd+mDAZbRKMOOh2hXMEnBImKGAYNeqrJKKj4Kr6K73biu/PkicBZK31hqmttRpoakiQhTVMyk7NKoQij"
    "gG67u698f/FHfvalH/+pn5zudvqtZ5/5Jl/+0hc3Tp/94qeMSZ/33nduKwGmGMTZj3/8+7/74fc98velDD84MzM1cfjwIebn55ie"
    "mqRWi9A6xHtHlqX0B0Pa7Q5bWx1WV9fp9fopmOeeevrRn3/00S9+1Xu/ua8f4tV8zSNHFpL5+TkxOTGhwjBQUirpvcdaw3AU0+v1"
    "/NZWxy8vr4per59VfBVfxVfxVXwHzddSQRAoKbUEV/AlFd93Pt9ofn7OTU60ZBAEgVJaee+UtcYNR4np9Xpuc7PNyspa1O32htYm"
    "Tz7z7BO/WPFVfBXfdwJf121udm4jPqW897fx+FV8FV/F9+3ii3NWOWfdcJSYbrfrtrbKiS9/8Ud+9td//Kd+8o5up6+f+dZT6o+/"
    "+IXNM+e/+g+MTc947/u3nQADIKUMvPfHDh06fPcP/um/8KmpqdmHpdJ3WOum0jSLsiwTAEEQ+DAMEqVkx1lzpdPZfOYP/vA//9ra"
    "2spFIcSicy4r44NUfBVfxVfxVXwVX8VX8VV8FV/FV/FVfBVfxVfxXSfA/E8/8Vc+9YFOu5d865tPBP/lj/7g2rlL3/i31qZXvPfD"
    "21KAGT/uvvtueenSpRlgGpgEWkCNvCc35L24Y6APdIH2XXfdtbUPJjkVX8VX8VV8FV/FV/FVfBVfxVfxVXwVX8VX8VV835GP/x9h"
    "ePvl+mR9SwAAAABJRU5ErkJggg==";


// ---------------------------------------------------------------------------
// Constants
// ---------------------------------------------------------------------------

static const CLSID kClsidNLM  = {0xDCB00C01, 0x570F, 0x4A9B, {0x8D, 0x69, 0x19, 0x9F, 0xDB, 0xA5, 0x72, 0x3B}};
static const CLSID kClsidMMDE = {0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
static const CLSID kClsidUIA  = {0xFF48DBA4, 0x60EF, 0x4201, {0xAA, 0x87, 0x54, 0x10, 0x3E, 0xEF, 0x59, 0x4E}};
static const CLSID kClsidWIC  = {0xCACAF262, 0x9370, 0x4615, {0xA1, 0x3B, 0x9F, 0x55, 0x39, 0xDA, 0x4C, 0x0A}};
// GUID_WICPixelFormat32bppPBGRA
static const GUID kPixFmtPBGRA = {0x6FDDC324, 0x4E03, 0x4BFE, {0xB1, 0x85, 0x3D, 0x77, 0x76, 0x8D, 0xC9, 0x10}};

static const PROPERTYKEY kPKeyDeviceDesc =
    {{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 2};
static const PROPERTYKEY kPKeyIfaceFriendlyName =
    {{0x026e516e, 0xb814, 0x414b, {0x83, 0xcd, 0x85, 0x6d, 0x6f, 0xef, 0x48, 0x22}}, 2};
// PKEY_AudioEndpoint_FormFactor and PKEY_DeviceClass_IconPath
static const PROPERTYKEY kPKeyFormFactor =
    {{0x1da5d803, 0xd492, 0x4edd, {0x8c, 0x23, 0xe0, 0xc0, 0xff, 0xee, 0x7f, 0x0e}}, 0};
static const PROPERTYKEY kPKeyIconPath =
    {{0x259abffc, 0x50a7, 0x47ce, {0xaf, 0x08, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66}}, 12};

// Colours sampled from real Vista flyouts.
static const COLORREF kColBlack = RGB(0, 0, 0);
static const COLORREF kColBlue = RGB(30, 57, 91);
static const COLORREF kColGray = RGB(76, 76, 76);
static const COLORREF kColBorder = RGB(118, 118, 118);
static const COLORREF kColLink = RGB(0, 102, 165);  // plan name in the battery flyout

// The message-loop timer runs fast only while the cursor is over the taskbar or a flyout is
// visible/fading, and slowly otherwise (see UpdateTimerRate).
static const UINT kTimerFastMs = 40;
static const UINT kTimerIdleMs = 250;

static const int kFadeStep = 85;  // alpha change per fast (kTimerFastMs) tick

static const wchar_t kClassName[] = L"WindhawkVistaTrayFlyout";
#define WM_RELOAD_SETTINGS (WM_APP + 1)

enum IconKind { ICON_NET = 0, ICON_VOL = 1, ICON_BAT = 2, ICON_CAL = 3 };

enum AssetId {
    A_NET32, A_NET48, A_DEV48, A_MUTEBADGE, A_CAL32, A_CAL48, A_BAT40, A_COUNT
};

// ---------------------------------------------------------------------------
// Types and globals
// ---------------------------------------------------------------------------

enum Kind { K_NONE = 0, K_NET, K_VOL, K_BAT, K_CLOCK };

struct Target {
    Kind kind = K_NONE;
    RECT rect = {0, 0, 0, 0};
};

struct NetRow {
    std::wstring name;
    std::wstring access;
};

struct Content {
    Kind kind = K_NONE;
    std::wstring l1;                // title / first line
    std::vector<std::wstring> sub;  // further lines
    std::vector<NetRow> nets;
    int pct = 0;         // battery percentage
    bool ac = false;     // battery: plugged in
    bool muted = false;  // volume: muted
    int dev = 0;         // volume: frame of the playback device icon
    std::wstring plan;     // battery: name of the active power plan
    std::wstring devIcon;  // volume: icon path of the playback device (system icon theme)

    std::wstring Key() const {
        std::wstring k = std::to_wstring((int)kind) + L"|" + l1 + L"|" + std::to_wstring(pct) +
                         (ac ? L"a" : L"b") + (muted ? L"m" : L"u") + std::to_wstring(dev) + L"|" + plan + L"|" + devIcon;

    std::wstring Key() const {
        std::wstring k = std::to_wstring((int)kind) + L"|" + l1 + L"|" + std::to_wstring(pct) +
                         (ac ? L"a" : L"b") + (muted ? L"m" : L"u") + std::to_wstring(dev);
        for (const auto& t : sub) k += L"|" + t;
        for (const auto& n : nets) k += L"|" + n.name + L"/" + n.access;
        return k;
    }
};

struct Item {
    RECT rc;
    std::wstring text;
    int font;  // 0 = normal (9pt), 1 = title (11pt), 2 = small (8pt)
    COLORREF col;
};

struct Icon {
    int kind;
    RECT rc;
};

struct Layout {
    int w = 0, h = 0;
    std::vector<Item> items;
    std::vector<Icon> icons;
};

struct Settings {
    int delay = 400;
    bool fade = true;
    bool net = true, vol = true, bat = true, clock = true, clockTime = false;
    bool sysIcons = false;  // icon theme: the current system theme instead of the Vista icons
    bool netWin7 = false;   // network flyout wording of Windows 7 instead of Windows Vista
    std::vector<std::wstring> netKw, volKw, batKw;
    std::wstring dateFmt;
} g_set;

struct Bitmap {
    int w = 0, h = 0;
    std::vector<uint32_t> px;  // premultiplied BGRA
};

struct Asset {
    const char* b64 = nullptr;
    Bitmap bmp;
    bool tried = false;
    bool ok = false;
};

static Asset g_assets[A_COUNT];

static HANDLE g_thread = nullptr;
static HANDLE g_ready = nullptr;
static volatile HWND g_hwnd = nullptr;
static volatile LONG g_suppress = 0;  // 1 while the cursor rests on one of our icons

static IUIAutomation* g_uia = nullptr;
static IUIAutomationTreeWalker* g_walker = nullptr;

static HFONT g_fNorm = nullptr, g_fBig = nullptr, g_fSmall = nullptr;
static int g_fontDpi = 0;
static int g_dpi = 96;

// Off-screen 32-bit surface that is pushed to the layered window.
static HDC g_dibDC = nullptr;
static HBITMAP g_dib = nullptr;
static HGDIOBJ g_dibOld = nullptr;
static uint32_t* g_bits = nullptr;
static int g_dibW = 0, g_dibH = 0;
static POINT g_winPos = {0, 0};
static SIZE g_winSize = {0, 0};
static int g_alpha = 0;

static Layout g_layout;
static Content g_content;
static std::wstring g_key;
static bool g_visible = false;
static bool g_fadingOut = false;
static bool g_dismissed = false;
static bool g_failed = false;
static Target g_target, g_hover;
static POINT g_lastPt = {-1, -1};
static POINT g_anchor = {0, 0};
static DWORD g_lastHitTick = 0, g_hoverStart = 0, g_lastRefresh = 0;
static UINT g_timerMs = kTimerFastMs;  // current rate of the window timer

static int Sc(int v) { return MulDiv(v, g_dpi, 96); }
static int Max(int a, int b) { return a > b ? a : b; }
static int Min(int a, int b) { return a < b ? a : b; }
static float Clamp01(float v) { return v < 0.f ? 0.f : (v > 1.f ? 1.f : v); }

// ---------------------------------------------------------------------------
// Embedded assets: base64 + WIC PNG decoding
// ---------------------------------------------------------------------------

static void InitAssets() {
    g_assets[A_NET32].b64 = kB64_NET32;
    g_assets[A_NET48].b64 = kB64_NET48;
    g_assets[A_DEV48].b64 = kB64_DEV48;
    g_assets[A_MUTEBADGE].b64 = kB64_MUTEBADGE;
    g_assets[A_CAL32].b64 = kB64_CAL32;
    g_assets[A_CAL48].b64 = kB64_CAL48;
    g_assets[A_BAT40].b64 = kB64_BAT40;
}

static std::vector<unsigned char> B64Decode(const char* s) {
    static int8_t table[256];
    static bool init = false;
    if (!init) {
        memset(table, 0xFF, sizeof(table));
        const char* a = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        for (int i = 0; i < 64; i++) table[(unsigned char)a[i]] = (int8_t)i;
        init = true;
    }
    std::vector<unsigned char> out;
    uint32_t acc = 0;
    int bits = 0;
    for (const char* p = s; *p; ++p) {
        int v = table[(unsigned char)*p];
        if (v < 0) continue;
        acc = (acc << 6) | (uint32_t)v;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back((unsigned char)((acc >> bits) & 0xFF));
        }
    }
    return out;
}

static bool DecodePng(std::vector<unsigned char>& data, Bitmap& out) {
    bool ok = false;
    IWICImagingFactory* f = nullptr;
    IWICStream* st = nullptr;
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* fr = nullptr;
    IWICFormatConverter* conv = nullptr;

    if (SUCCEEDED(CoCreateInstance(kClsidWIC, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f))) && f &&
        SUCCEEDED(f->CreateStream(&st)) && st &&
        SUCCEEDED(st->InitializeFromMemory((BYTE*)data.data(), (DWORD)data.size())) &&
        SUCCEEDED(f->CreateDecoderFromStream(st, nullptr, WICDecodeMetadataCacheOnDemand, &dec)) && dec &&
        SUCCEEDED(dec->GetFrame(0, &fr)) && fr && SUCCEEDED(f->CreateFormatConverter(&conv)) && conv &&
        SUCCEEDED(conv->Initialize(fr, kPixFmtPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0,
                                   WICBitmapPaletteTypeCustom))) {
        UINT w = 0, h = 0;
        conv->GetSize(&w, &h);
        if (w && h) {
            out.w = (int)w;
            out.h = (int)h;
            out.px.resize((size_t)w * h);
            ok = SUCCEEDED(conv->CopyPixels(nullptr, w * 4, w * h * 4, (BYTE*)out.px.data()));
        }
    }
    if (conv) conv->Release();
    if (fr) fr->Release();
    if (dec) dec->Release();
    if (st) st->Release();
    if (f) f->Release();
    return ok;
}

static const Bitmap* GetAsset(int id) {
    Asset& a = g_assets[id];
    if (!a.tried) {
        a.tried = true;
        if (a.b64) {
            std::vector<unsigned char> raw = B64Decode(a.b64);
            a.ok = !raw.empty() && DecodePng(raw, a.bmp);
        }
    }
    return a.ok ? &a.bmp : nullptr;
}

// ---------------------------------------------------------------------------
// Icons of the current system theme
// ---------------------------------------------------------------------------
// Used instead of the embedded Vista icons when the "system" icon theme is chosen. Every icon has
// a list of candidate sources that are tried in order. When none of them loads, the Vista icon is
// drawn instead.

static const int kSysIconPx = 48;  // loaded at this size and scaled when drawn

static Bitmap g_sysBmp[4];  // by IconKind
static bool g_sysTried[4] = {};
static bool g_sysOk[4] = {};
static std::wstring g_sysVolSpec;  // playback device icon the cached volume bitmap belongs to

static void FreeSystemIcons() {
    for (int i = 0; i < 4; i++) {
        g_sysBmp[i] = Bitmap();
        g_sysTried[i] = false;
        g_sysOk[i] = false;
    }
    g_sysVolSpec.clear();
}

// HICON to premultiplied BGRA. The icon is drawn once on black and once on white; the difference
// is the alpha channel (also for icons that only have a mask), so nothing depends on how GDI
// treats the alpha channel of its destination.
static bool HiconToBitmap(HICON icon, int size, Bitmap& out) {
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    HDC screen = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(screen);
    ReleaseDC(nullptr, screen);
    if (!dc) return false;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        DeleteDC(dc);
        return false;
    }
    HGDIOBJ old = SelectObject(dc, dib);

    const size_t n = (size_t)size * size;
    std::vector<uint32_t> onBlack(n), onWhite(n);
    memset(bits, 0x00, n * 4);
    DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);
    GdiFlush();
    memcpy(onBlack.data(), bits, n * 4);
    memset(bits, 0xFF, n * 4);
    DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);
    GdiFlush();
    memcpy(onWhite.data(), bits, n * 4);

    SelectObject(dc, old);
    DeleteObject(dib);
    DeleteDC(dc);

    out.w = out.h = size;
    out.px.assign(n, 0);
    bool any = false;
    for (size_t i = 0; i < n; i++) {
        uint32_t b = onBlack[i], w = onWhite[i];
        int diff = (((int)((w >> 16) & 255) - (int)((b >> 16) & 255)) +
                    ((int)((w >> 8) & 255) - (int)((b >> 8) & 255)) + ((int)(w & 255) - (int)(b & 255))) / 3;
        int a = 255 - diff;
        if (a <= 0) continue;
        if (a > 255) a = 255;
        // What was drawn on black is already premultiplied.
        uint32_t r = (uint32_t)Min((int)((b >> 16) & 255), a);
        uint32_t g = (uint32_t)Min((int)((b >> 8) & 255), a);
        uint32_t bl = (uint32_t)Min((int)(b & 255), a);
        out.px[i] = ((uint32_t)a << 24) | (r << 16) | (g << 8) | bl;
        any = true;
    }
    return any;
}

// Loads an icon given as "path,index" (an index below zero is a resource ID) into a bitmap.
static bool LoadIconSpec(const std::wstring& spec, Bitmap& out) {
    std::wstring path = spec;
    int index = 0;
    size_t comma = spec.rfind(L',');
    if (comma != std::wstring::npos) {
        path = spec.substr(0, comma);
        index = _wtoi(spec.c_str() + comma + 1);
    }
    while (!path.empty() && (path.front() == L'@' || path.front() == L'"' || path.front() == L' ')) path.erase(0, 1);
    while (!path.empty() && (path.back() == L'"' || path.back() == L' ')) path.pop_back();
    if (path.empty()) return false;

    wchar_t expanded[2 * MAX_PATH] = {};
    DWORD len = ExpandEnvironmentStringsW(path.c_str(), expanded, ARRAYSIZE(expanded));
    if (!len || len > ARRAYSIZE(expanded)) return false;

    HICON icon = nullptr;
    UINT got = PrivateExtractIconsW(expanded, index, kSysIconPx, kSysIconPx, &icon, nullptr, 1, 0);
    if (got == 0 || got == (UINT)-1 || !icon) return false;
    bool ok = HiconToBitmap(icon, kSysIconPx, out);
    DestroyIcon(icon);
    return ok;
}

// The default icon registered for a shell object, such as the Network folder or a Control Panel
// item. This is where icon packs and themes put their replacements.
static std::wstring ClsidDefaultIcon(PCWSTR clsid) {
    std::wstring key = std::wstring(L"CLSID\\") + clsid + L"\\DefaultIcon";
    wchar_t buf[2 * MAX_PATH] = {};
    DWORD cb = sizeof(buf) - sizeof(wchar_t);
    if (RegGetValueW(HKEY_CLASSES_ROOT, key.c_str(), nullptr, RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, buf,
                     &cb) != ERROR_SUCCESS)
        return L"";
    return buf;
}

static const Bitmap* GetSystemIcon(int kind) {
    if (kind < 0 || kind > 3) return nullptr;

    // The volume icon follows the default playback device.
    if (kind == ICON_VOL && g_content.devIcon != g_sysVolSpec) {
        g_sysVolSpec = g_content.devIcon;
        g_sysTried[kind] = false;
    }

    if (!g_sysTried[kind]) {
        g_sysTried[kind] = true;
        g_sysOk[kind] = false;

        std::vector<std::wstring> specs;
        switch (kind) {
            case ICON_NET:
                specs.push_back(ClsidDefaultIcon(L"{F02C1A0D-BE21-4350-88B0-7367FC96EF3C}"));  // Network
                specs.push_back(ClsidDefaultIcon(L"{208D2C60-3AEA-1069-A2D7-08002B30309D}"));  // Network (legacy)
                break;
            case ICON_VOL:
                specs.push_back(g_content.devIcon);
                specs.push_back(ClsidDefaultIcon(L"{F2DDFC82-8F12-4CDD-B7DC-D4FE1425AA4D}"));  // Sound
                specs.push_back(L"%SystemRoot%\\System32\\mmres.dll,-3010");
                break;
            case ICON_BAT:
                specs.push_back(ClsidDefaultIcon(L"{025A5937-A6BE-4686-A844-36FE4BEC8B6D}"));  // Power Options
                specs.push_back(L"%SystemRoot%\\System32\\powercpl.dll,0");
                break;
            case ICON_CAL:
                specs.push_back(ClsidDefaultIcon(L"{E2E7934B-DCE5-43C4-9576-7FE4F75E7480}"));  // Date and Time
                specs.push_back(L"%SystemRoot%\\System32\\timedate.cpl,0");
                break;
        }
        for (const auto& s : specs) {
            if (s.empty()) continue;
            Bitmap bmp;
            if (LoadIconSpec(s, bmp)) {
                g_sysBmp[kind] = std::move(bmp);
                g_sysOk[kind] = true;
                break;
            }
        }
    }
    return g_sysOk[kind] ? &g_sysBmp[kind] : nullptr;
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

static std::vector<std::wstring> ParseKeywords(PCWSTR key) {
    std::vector<std::wstring> out;
    auto s = WindhawkUtils::StringSetting::make(key);
    std::wstring cur;
    for (const wchar_t* p = s.get();; ++p) {
        if (*p == L',' || *p == 0) {
            size_t a = cur.find_first_not_of(L' ');
            size_t b = cur.find_last_not_of(L' ');
            if (a != std::wstring::npos) {
                std::wstring k = cur.substr(a, b - a + 1);
                for (auto& ch : k) ch = (wchar_t)towlower(ch);
                out.push_back(k);
            }
            cur.clear();
            if (!*p) break;
        } else {
            cur += *p;
        }
    }
    return out;
}

static std::wstring GetStr(PCWSTR key) {
    auto s = WindhawkUtils::StringSetting::make(key);
    std::wstring r = s.get();
    size_t a = r.find_first_not_of(L' ');
    size_t b = r.find_last_not_of(L' ');
    return a == std::wstring::npos ? L"" : r.substr(a, b - a + 1);
}

static void LoadSettings() {
    g_set.delay = Wh_GetIntSetting(L"showDelay");
    if (g_set.delay < 0) g_set.delay = 0;
    g_set.fade = Wh_GetIntSetting(L"fadeAnimation") != 0;
    g_set.net = Wh_GetIntSetting(L"networkFlyout") != 0;
    g_set.vol = Wh_GetIntSetting(L"volumeFlyout") != 0;
    g_set.bat = Wh_GetIntSetting(L"batteryFlyout") != 0;
    g_set.clock = Wh_GetIntSetting(L"clockFlyout") != 0;
    g_set.clockTime = Wh_GetIntSetting(L"clockShowTime") != 0;
    g_set.netKw = ParseKeywords(L"networkKeywords");
    g_set.volKw = ParseKeywords(L"volumeKeywords");
    g_set.batKw = ParseKeywords(L"batteryKeywords");
    g_set.dateFmt = GetStr(L"clockDateFormat");
    g_set.sysIcons = GetStr(L"iconTheme") == L"system";
    g_set.netWin7 = GetStr(L"networkAccessText") == L"win7";
    FreeSystemIcons();  // re-read the system icons, they may have changed
    g_key.clear();  // force a re-render with the new settings
}

// ---------------------------------------------------------------------------
// Data sources
// ---------------------------------------------------------------------------

static bool BuildNetwork(Content& c) {
    c.kind = K_NET;
    INetworkListManager* mgr = nullptr;
    if (FAILED(CoCreateInstance(kClsidNLM, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&mgr))) || !mgr) return false;

    IEnumNetworks* en = nullptr;
    if (SUCCEEDED(mgr->GetNetworks(NLM_ENUM_NETWORK_CONNECTED, &en)) && en) {
        INetwork* n = nullptr;
        ULONG got = 0;
        while (c.nets.size() < 4 && en->Next(1, &n, &got) == S_OK && got == 1) {
            BSTR nm = nullptr;
            NLM_CONNECTIVITY cn = NLM_CONNECTIVITY_DISCONNECTED;
            n->GetName(&nm);
            n->GetConnectivity(&cn);

            NetRow row;
            row.name = nm ? nm : L"Network";
            bool internet = (cn & (NLM_CONNECTIVITY_IPV4_INTERNET | NLM_CONNECTIVITY_IPV6_INTERNET)) != 0;
            bool local = (cn & (NLM_CONNECTIVITY_IPV4_LOCALNETWORK | NLM_CONNECTIVITY_IPV6_LOCALNETWORK |
                                NLM_CONNECTIVITY_IPV4_SUBNET | NLM_CONNECTIVITY_IPV6_SUBNET)) != 0;
            if (g_set.netWin7) {
                // Windows 7: "Internet access"
                row.access = internet ? L"Internet access" : (local ? L"No Internet access" : L"No network access");
            } else {
                // Windows Vista: "Access:  Local and Internet"
                row.access = std::wstring(L"Access:  ") +
                             (internet ? L"Local and Internet" : (local ? L"Local only" : L"No network access"));
            }
            if (cn & (NLM_CONNECTIVITY_IPV4_INTERNET | NLM_CONNECTIVITY_IPV6_INTERNET))
                row.access = L"Local and Internet";
            else if (cn & (NLM_CONNECTIVITY_IPV4_LOCALNETWORK | NLM_CONNECTIVITY_IPV6_LOCALNETWORK |
                           NLM_CONNECTIVITY_IPV4_SUBNET | NLM_CONNECTIVITY_IPV6_SUBNET))
                row.access = L"Local only";
            else
                row.access = L"No network access";
            c.nets.push_back(row);

            if (nm) SysFreeString(nm);
            n->Release();
            n = nullptr;
        }
        en->Release();
    }
    mgr->Release();

    c.l1 = c.nets.empty() ? L"Not connected" : L"Currently connected to:";
    return true;
}

// Frame order of the DEV48 strip (icons from mmres.dll):
// 0 speakers, 1 headphones, 2 line level, 3 digital audio, 4 microphone,
// 5 handset, 6 display (HDMI), 7 sound card, 8 camera/array, 9 round speaker
static int DevFrameFromMmresId(int id) {
    switch (id) {
        case 3010: case 3019: case 3030: case 3050: return 0;
        case 3011: case 3015: case 3031: case 3051: return 1;
        case 3012: return 2;
        case 3013: return 3;
        case 3014: case 3021: return 4;
        case 3016: return 5;
        case 3017: return 6;
        case 3018: return 7;
        case 3020: return 8;
        case 3004: return 9;
    }
    return -1;
}

// EndpointFormFactor values
static int DevFrameFromFormFactor(ULONG ff) {
    switch (ff) {
        case 0: return 9;         // remote network device
        case 1: return 0;         // speakers
        case 2: return 2;         // line level
        case 3: return 1;         // headphones
        case 4: return 4;         // microphone
        case 5: return 1;         // headset
        case 6: return 5;         // handset
        case 7: case 8: return 3; // digital passthrough / S/PDIF
        case 9: return 6;         // HDMI / display audio
    }
    return 0;
}

static bool BuildVolume(Content& c) {
    c.kind = K_VOL;
    bool ok = false;
    IMMDeviceEnumerator* en = nullptr;
    IMMDevice* dev = nullptr;
    IAudioEndpointVolume* vol = nullptr;
    IPropertyStore* ps = nullptr;

    if (SUCCEEDED(CoCreateInstance(kClsidMMDE, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en))) && en &&
        SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, &dev)) && dev) {
        if (SUCCEEDED(dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, (void**)&vol)) && vol) {
            float level = 0.f;
            BOOL muted = FALSE;
            vol->GetMasterVolumeLevelScalar(&level);
            vol->GetMute(&muted);
            int pct = (int)(level * 100.0f + 0.5f);
            c.muted = muted != FALSE;
            c.l1 = muted ? L"Volume: Muted" : L"Volume: " + std::to_wstring(pct);
            ok = true;
        }
        if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &ps)) && ps) {
            PROPVARIANT pv;
            PropVariantInit(&pv);
            if (SUCCEEDED(ps->GetValue(kPKeyDeviceDesc, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal)
                c.sub.push_back(pv.pwszVal);
            PropVariantClear(&pv);
            PropVariantInit(&pv);
            if (SUCCEEDED(ps->GetValue(kPKeyIfaceFriendlyName, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal)
                c.sub.push_back(pv.pwszVal);
            PropVariantClear(&pv);

            // Device icon: prefer the mmres.dll icon the endpoint itself reports,
            // otherwise derive it from the endpoint form factor.
            int frame = -1;
            ULONG formFactor = 1;
            PropVariantInit(&pv);
            if (SUCCEEDED(ps->GetValue(kPKeyFormFactor, &pv)) && pv.vt == VT_UI4) formFactor = pv.ulVal;
            PropVariantClear(&pv);
            PropVariantInit(&pv);
            if (SUCCEEDED(ps->GetValue(kPKeyIconPath, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) {
                c.devIcon = pv.pwszVal;
                std::wstring ip = pv.pwszVal;
                for (auto& ch : ip) ch = (wchar_t)towlower(ch);
                size_t comma = ip.rfind(L',');
                if (ip.find(L"mmres") != std::wstring::npos && comma != std::wstring::npos) {
                    int id = _wtoi(ip.c_str() + comma + 1);
                    if (id < 0) id = -id;
                    frame = DevFrameFromMmresId(id);
                }
            }
            PropVariantClear(&pv);
            c.dev = frame >= 0 ? frame : DevFrameFromFormFactor(formFactor);
        }
    }
    if (ps) ps->Release();
    if (vol) vol->Release();
    if (dev) dev->Release();
    if (en) en->Release();
    return ok;
}

// Friendly name of the active power plan ("Balanced", "High performance", ...).
static std::wstring GetPowerPlanName() {
    GUID* scheme = nullptr;
    if (PowerGetActiveScheme(nullptr, &scheme) != ERROR_SUCCESS || !scheme) return L"";
    std::wstring name;
    DWORD sz = 0;
    PowerReadFriendlyName(nullptr, scheme, nullptr, nullptr, nullptr, &sz);
    if (sz >= 2) {
        std::vector<wchar_t> buf(sz / 2 + 2, 0);
        DWORD sz2 = sz;
        if (PowerReadFriendlyName(nullptr, scheme, nullptr, nullptr, (PUCHAR)buf.data(), &sz2) == ERROR_SUCCESS)
            name = buf.data();
    }
    LocalFree(scheme);

    // Built-in plans can come back as an indirect string ("@%SystemRoot%\...,-14").
    if (!name.empty() && name[0] == L'@') {
        wchar_t out[256] = {};
        if (SUCCEEDED(SHLoadIndirectString(name.c_str(), out, 256, nullptr))) name = out;
    }
    return name;
}

static bool BuildBattery(Content& c) {
    c.kind = K_BAT;
    SYSTEM_POWER_STATUS sps = {};
    if (!GetSystemPowerStatus(&sps)) return false;
    if (sps.BatteryFlag == 128 || sps.BatteryLifePercent == 255) return false;  // no battery / unknown

    c.pct = sps.BatteryLifePercent;
    c.ac = sps.ACLineStatus == 1;
    bool charging = (sps.BatteryFlag & 8) != 0;
    std::wstring pct = std::to_wstring(c.pct) + L"%";

    if (c.ac) {
        // "41% available (plugged in, charging)"
        if (charging) c.l1 = pct + L" available (plugged in, charging)";
        else if (c.pct >= 100) c.l1 = pct + L" available (plugged in)";
        else c.l1 = pct + L" available (plugged in, not charging)";
    } else if (sps.BatteryLifeTime != (DWORD)-1) {
        // "2 hr 15 min (87%) remaining"
        DWORD s = sps.BatteryLifeTime;
        DWORD hh = s / 3600, mm = (s % 3600) / 60;
        std::wstring t;
        if (hh) t += std::to_wstring(hh) + L" hr ";
        t += std::to_wstring(mm) + L" min (" + pct + L") remaining";
        c.l1 = t;
    } else {
        c.l1 = pct + L" remaining";
    }

    c.plan = GetPowerPlanName();
    c.l1 = L"Battery: " + std::to_wstring(c.pct) + L"%";

    if (c.ac) {
        if (charging) c.sub.push_back(L"Plugged in, charging");
        else if (c.pct >= 100) c.sub.push_back(L"Fully charged");
        else c.sub.push_back(L"Plugged in, not charging");
    } else {
        if (sps.BatteryLifeTime != (DWORD)-1) {
            DWORD s = sps.BatteryLifeTime;
            DWORD hh = s / 3600, mm = (s % 3600) / 60;
            std::wstring t;
            if (hh) t += std::to_wstring(hh) + L" hr ";
            t += std::to_wstring(mm) + L" min remaining";
            c.sub.push_back(t);
        }
        c.sub.push_back(L"On battery power");
    }

    std::wstring plan = GetPowerPlanName();
    if (!plan.empty()) c.sub.push_back(L"Power plan: " + plan);  // always the bottom line
    return true;
}

static bool BuildClock(Content& c) {
    c.kind = K_CLOCK;
    SYSTEMTIME st;
    GetLocalTime(&st);
    wchar_t buf[128] = {};
    int n;
    if (!g_set.dateFmt.empty())
        n = GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, g_set.dateFmt.c_str(), buf, 128, nullptr);
    else
        n = GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, buf, 128, nullptr);
    if (!n) return false;
    c.l1 = buf;
    if (g_set.clockTime) {
        wchar_t tb[64] = {};
        if (GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, nullptr, tb, 64)) c.sub.push_back(tb);
    }
    return true;
}

// ---------------------------------------------------------------------------
// Hit testing with UI Automation
// ---------------------------------------------------------------------------

static std::wstring Lower(std::wstring s) {
    for (auto& ch : s) ch = (wchar_t)towlower(ch);
    return s;
}

static bool ContainsAny(const std::wstring& s, const std::vector<std::wstring>& kws) {
    for (const auto& k : kws)
        if (!k.empty() && s.find(k) != std::wstring::npos) return true;
    return false;
}

static void GetInfo(IUIAutomationElement* el, std::wstring& name, std::wstring& cls, std::wstring& id, RECT& r) {
    BSTR b = nullptr;
    if (SUCCEEDED(el->get_CurrentName(&b)) && b) { name = b; SysFreeString(b); }
    b = nullptr;
    if (SUCCEEDED(el->get_CurrentClassName(&b)) && b) { cls = b; SysFreeString(b); }
    b = nullptr;
    if (SUCCEEDED(el->get_CurrentAutomationId(&b)) && b) { id = b; SysFreeString(b); }
    el->get_CurrentBoundingRectangle(&r);
}

// True when the system reports a battery (same test as BuildBattery uses).
static bool HasBattery() {
    SYSTEM_POWER_STATUS sps = {};
    return GetSystemPowerStatus(&sps) && sps.BatteryFlag != 128;
}

// Picks the icon under the cursor on a button that holds several icons side by side
// (Windows 11 combined button: network, volume, battery from left to right).
static Kind PickKind(const Kind* order, int n, POINT pt, const RECT& r) {
    if (n <= 0) return K_NONE;
    Kind k = order[0];
    if (n > 1) {
        int w = r.right - r.left;
        if (w <= 0) return K_NONE;
        int idx = (int)((long long)(pt.x - r.left) * n / w);
        if (idx < 0) idx = 0;
        if (idx >= n) idx = n - 1;
        k = order[idx];
    }
    if (k == K_NET && !g_set.net) return K_NONE;
    if (k == K_VOL && !g_set.vol) return K_NONE;
    if (k == K_BAT && !g_set.bat) return K_NONE;
    return k;
}

static Kind Classify(const std::wstring& nameL, const std::wstring& cls, const std::wstring& idL, POINT pt,
                     const RECT& r) {
    if (cls == L"TrayClockWClass" || idL == L"clockbutton") return g_set.clock ? K_CLOCK : K_NONE;

    Kind order[3];
    int n = 0;

    // Windows 11 combined button (SystemTray.OmniButton#ControlCenterButton). It is recognized by
    // class / automation ID, which don't depend on the display language. Which icons it holds is
    // derived from the system: network and volume are always there, battery only on machines that
    // have one.
    if (_wcsicmp(cls.c_str(), L"SystemTray.OmniButton") == 0 || idL == L"controlcenterbutton") {
        order[n++] = K_NET;
        order[n++] = K_VOL;
        if (HasBattery()) order[n++] = K_BAT;
        return PickKind(order, n, pt, r);
    }

    // Other layouts (Windows 10 and earlier, third-party taskbars): fall back to keywords that
    // must match the localized accessibility name of the icon.
    if (ContainsAny(nameL, g_set.netKw)) order[n++] = K_NET;
    if (ContainsAny(nameL, g_set.volKw)) order[n++] = K_VOL;
    if (ContainsAny(nameL, g_set.batKw)) order[n++] = K_BAT;
    return PickKind(order, n, pt, r);
}

static Target HitTest(POINT pt) {
    Target t;
    if (!g_uia) return t;
    IUIAutomationElement* el = nullptr;
    if (FAILED(g_uia->ElementFromPoint(pt, &el)) || !el) return t;

    for (int depth = 0; depth < 4 && el; depth++) {
        std::wstring name, cls, id;
        RECT r = {0, 0, 0, 0};
        GetInfo(el, name, cls, id, r);
        Kind k = Classify(Lower(name), cls, Lower(id), pt, r);
        if (k != K_NONE) {
            t.kind = k;
            t.rect = r;
            el->Release();
            return t;
        }
        IUIAutomationElement* parent = nullptr;
        if (g_walker) g_walker->GetParentElement(el, &parent);
        el->Release();
        el = parent;
    }
    if (el) el->Release();
    return t;
}

static bool CursorOverTaskbar(HWND tray, POINT pt) {
    RECT rc;
    if (GetWindowRect(tray, &rc) && PtInRect(&rc, pt)) return true;
    HWND sec = nullptr;
    while ((sec = FindWindowExW(nullptr, sec, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr) {
        if (GetWindowRect(sec, &rc) && PtInRect(&rc, pt)) return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// Software rasterizer (anti-aliased shapes / bitmaps written straight into the DIB)
// ---------------------------------------------------------------------------

struct Rgb {
    float r, g, b;
};

static Rgb ToRgb(COLORREF c) { return {(float)GetRValue(c), (float)GetGValue(c), (float)GetBValue(c)}; }
static Rgb Mix(Rgb a, Rgb b, float t) { return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t}; }
static float BorderPx() { float v = g_dpi / 96.0f; return v < 1.f ? 1.f : v; }

static float SdRRect(float px, float py, float cx, float cy, float hx, float hy, float r) {
    float qx = fabsf(px - cx) - (hx - r);
    float qy = fabsf(py - cy) - (hy - r);
    float ox = qx > 0 ? qx : 0, oy = qy > 0 ? qy : 0;
    float mx = qx > qy ? qx : qy;
    float inside = mx < 0 ? mx : 0;
    return sqrtf(ox * ox + oy * oy) + inside - r;
}

// o = {a, r, g, b}, premultiplied, 0..255
static void PutPM(int x, int y, const float* o) {
    if (x < 0 || y < 0 || x >= g_dibW || y >= g_dibH || o[0] <= 0.f) return;
    uint32_t& p = g_bits[(size_t)y * g_dibW + x];
    float ia = 1.0f - o[0] / 255.0f;
    float dr = o[1] + (float)((p >> 16) & 255) * ia;
    float dg = o[2] + (float)((p >> 8) & 255) * ia;
    float db = o[3] + (float)(p & 255) * ia;
    if (dr > 255.f) dr = 255.f;
    if (dg > 255.f) dg = 255.f;
    if (db > 255.f) db = 255.f;
    p = (p & 0xFF000000u) | ((uint32_t)(dr + 0.5f) << 16) | ((uint32_t)(dg + 0.5f) << 8) | (uint32_t)(db + 0.5f);
}

// Bilinear, alpha-composited blit of a sub-rectangle of a premultiplied bitmap.
static void Blit(const Bitmap& b, int sx, int sy, int sw, int sh, float dx, float dy, float dw, float dh) {
    if (dw <= 0.f || dh <= 0.f || sw <= 0 || sh <= 0) return;
    auto T = [&](int tx, int ty, float* o) {
        if (tx < 0) tx = 0;
        if (tx >= sw) tx = sw - 1;
        if (ty < 0) ty = 0;
        if (ty >= sh) ty = sh - 1;
        uint32_t p = b.px[(size_t)(sy + ty) * b.w + (sx + tx)];
        o[0] = (float)(p >> 24);
        o[1] = (float)((p >> 16) & 255);
        o[2] = (float)((p >> 8) & 255);
        o[3] = (float)(p & 255);
    };
    int x0 = (int)floorf(dx), x1 = (int)ceilf(dx + dw), y0 = (int)floorf(dy), y1 = (int)ceilf(dy + dh);
    for (int y = y0; y < y1; y++) {
        for (int x = x0; x < x1; x++) {
            float px = x + 0.5f, py = y + 0.5f;
            if (px < dx || px >= dx + dw || py < dy || py >= dy + dh) continue;
            float u = (px - dx) * sw / dw - 0.5f, v = (py - dy) * sh / dh - 0.5f;
            int ix = (int)floorf(u), iy = (int)floorf(v);
            float fx = u - ix, fy = v - iy;
            float a[4], bb[4], c[4], d[4], o[4];
            T(ix, iy, a);
            T(ix + 1, iy, bb);
            T(ix, iy + 1, c);
            T(ix + 1, iy + 1, d);
            for (int k = 0; k < 4; k++)
                o[k] = (a[k] * (1 - fx) + bb[k] * fx) * (1 - fy) + (c[k] * (1 - fx) + d[k] * fx) * fy;
            PutPM(x, y, o);
        }
    }
}

// --- Vista icons from the embedded assets ----------------------------------

static int BatteryFrame(int pct) {
    // batmeter.dll strip: 0-9 green, 10-18 yellow, 19-25 red (each growing fill level)
    if (pct > 20) {
        int i = (pct + 5) / 10 - 1;
        return i < 0 ? 0 : (i > 9 ? 9 : i);
    }
    if (pct > 10) return pct >= 16 ? 11 : 10;
    return pct >= 6 ? 20 : 19;
}

// Red "muted" badge in the lower-right corner of the volume icon.
static void DrawMuteBadge(float x, float y, int px) {
    const Bitmap* m = GetAsset(A_MUTEBADGE);
    if (!m) return;
    float bw = 0.44f * px, bh = bw * m->h / m->w;
    Blit(*m, 0, 0, m->w, m->h, x + px - bw, y + px - bh, bw, bh);
}

// Draws the icon of the current system theme. Returns false when it isn't available.
static bool DrawSystemIcon(int kind, float x, float y, int px) {
    const Bitmap* b = GetSystemIcon(kind);
    if (!b) return false;
    Blit(*b, 0, 0, b->w, b->h, x, y, (float)px, (float)px);
    if (kind == ICON_VOL && g_content.muted) DrawMuteBadge(x, y, px);  // system icons don't show it
    return true;
}

static void DrawVistaIcon(int kind, float x, float y, int px) {
    switch (kind) {
        case ICON_NET: {
            const Bitmap* b = GetAsset(px <= 36 ? A_NET32 : A_NET48);
            if (b) Blit(*b, 0, 0, b->w, b->h, x, y, (float)px, (float)px);
            break;
        }
        case ICON_CAL: {
            const Bitmap* b = GetAsset(px <= 36 ? A_CAL32 : A_CAL48);
            if (b) Blit(*b, 0, 0, b->w, b->h, x, y, (float)px, (float)px);
            break;
        }
        case ICON_VOL: {
            const Bitmap* b = GetAsset(A_DEV48);
            if (!b || b->w < 10 * 48) break;
            int f = g_content.dev;
            if (f < 0 || f > 9) f = 0;
            Blit(*b, f * 48, 0, 48, 48, x, y, (float)px, (float)px);
            if (g_content.muted) DrawMuteBadge(x, y, px);
            if (g_content.muted) {  // red "muted" badge in the lower-right corner
                const Bitmap* m = GetAsset(A_MUTEBADGE);
                if (m) {
                    float bw = 0.44f * px, bh = bw * m->h / m->w;
                    Blit(*m, 0, 0, m->w, m->h, x + px - bw, y + px - bh, bw, bh);
                }
            }
            break;
        }
        case ICON_BAT: {
            const Bitmap* b = GetAsset(A_BAT40);
            if (!b || b->w < 28 * 40) break;
            Blit(*b, BatteryFrame(g_content.pct) * 40, 0, 40, 40, x, y, (float)px, (float)px);
            if (g_content.ac)  // plug overlay (last frame of the strip), same frame as the battery
                Blit(*b, 27 * 40, 0, 40, 40, x, y, (float)px, (float)px);
            if (g_content.ac)  // plug overlay (last frame of the strip)
                Blit(*b, 27 * 40, 0, 40, 40, x + 0.30f * px, y + 0.22f * px, 0.8f * px, 0.8f * px);
            break;
        }
    }
}

static void DrawIconAt(const Icon& ic, int m) {
    int size = ic.rc.right - ic.rc.left;
    GdiFlush();  // the icons are written straight into the DIB, after GDI has drawn the background
    float x = (float)(ic.rc.left + m), y = (float)(ic.rc.top + m);
    if (g_set.sysIcons && DrawSystemIcon(ic.kind, x, y, size)) return;
    DrawVistaIcon(ic.kind, x, y, size);
    DrawVistaIcon(ic.kind, (float)(ic.rc.left + m), (float)(ic.rc.top + m), size);
}

// ---------------------------------------------------------------------------
// Layout (Vista metrics measured from real flyouts, at 96 dpi)
// ---------------------------------------------------------------------------

static void MakeFonts() {
    if (g_fNorm && g_fontDpi == g_dpi) return;
    if (g_fNorm) DeleteObject(g_fNorm);
    if (g_fBig) DeleteObject(g_fBig);
    if (g_fSmall) DeleteObject(g_fSmall);
    LOGFONTW lf = {};
    wcscpy(lf.lfFaceName, L"Segoe UI");
    lf.lfCharSet = DEFAULT_CHARSET;
    lf.lfQuality = CLEARTYPE_QUALITY;
    lf.lfWeight = FW_NORMAL;
    lf.lfHeight = -MulDiv(9, g_dpi, 72);
    g_fNorm = CreateFontIndirectW(&lf);
    lf.lfHeight = -MulDiv(11, g_dpi, 72);
    g_fBig = CreateFontIndirectW(&lf);
    lf.lfHeight = -MulDiv(9, g_dpi, 72);
    g_fSmall = CreateFontIndirectW(&lf);
    g_fontDpi = g_dpi;
}

static HFONT FontFor(int font) { return font == 1 ? g_fBig : (font == 2 ? g_fSmall : g_fNorm); }

static SIZE TextSize(HDC dc, HFONT f, const std::wstring& s) {
    HGDIOBJ old = SelectObject(dc, f);
    RECT rc = {0, 0, 0, 0};
    DrawTextW(dc, s.c_str(), -1, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(dc, old);
    SIZE z = {rc.right - rc.left, rc.bottom - rc.top};
    return z;
}

static void AddItem(HDC dc, Layout& L, int x, int y, const std::wstring& s, int font, COLORREF col) {
    SIZE z = TextSize(dc, FontFor(font), s);
    Item it;
    it.rc = {x, y, x + z.cx, y + z.cy};
    it.text = s;
    it.font = font;
    it.col = col;
    L.items.push_back(it);
}

static void AddIcon(Layout& L, int kind, int x, int y, int s) {
    Icon ic;
    ic.kind = kind;
    ic.rc = {x, y, x + s, y + s};
    L.icons.push_back(ic);
}

struct LineSpec {
    std::wstring text;
    int font;
    COLORREF col;
};

// Icon on the left, a block of text lines on the right (volume, battery, clock).
static void MeasureIconLines(HDC dc, Layout& L, int iconKind, int iconPx, int gap, int top, int bottom, int rpad,
                             const std::vector<LineSpec>& lines) {
    int ix = Sc(8);
    std::vector<SIZE> sz;
    int th = 0, tw = 0;
    for (const auto& ln : lines) {
        SIZE z = TextSize(dc, FontFor(ln.font), ln.text);
        sz.push_back(z);
        th += z.cy;
        tw = Max(tw, z.cx);
    }
    int rowh = Max(iconPx, th);
    AddIcon(L, iconKind, ix, top + (rowh - iconPx) / 2, iconPx);
    int tx = ix + iconPx + gap, ty = top + (rowh - th) / 2;
    for (size_t i = 0; i < lines.size(); i++) {
        AddItem(dc, L, tx, ty, lines[i].text, lines[i].font, lines[i].col);
        ty += sz[i].cy;
    }
    L.w = tx + tw + rpad;
    L.h = top + rowh + bottom;
}

static void Measure(HDC dc, const Content& c, Layout& L) {
    L = Layout();

    if (c.kind == K_NET) {
        // Network reference: 79px tall with one network; header at (12,7), icon at (8,35), text at x=52.
        int padTop = Sc(7), hx = Sc(12), ix = Sc(8), icon = Sc(32), tx = Sc(52);
        SIZE hs = TextSize(dc, g_fNorm, c.l1);
        AddItem(dc, L, hx, padTop, c.l1, 0, kColGray);
        int maxr = hx + hs.cx;
        if (c.nets.empty()) {
            L.w = maxr + Sc(12);
            L.h = padTop + hs.cy + Sc(9);
            return;
        }
        int y = padTop + hs.cy + Sc(9);
        for (size_t i = 0; i < c.nets.size(); ++i) {
            const std::wstring& acc = c.nets[i].access;
            std::wstring acc = L"Access:  " + c.nets[i].access;
            SIZE a = TextSize(dc, g_fNorm, c.nets[i].name);
            SIZE b = TextSize(dc, g_fNorm, acc);
            int rowh = Max(Sc(3) + icon, a.cy + b.cy);
            AddIcon(L, ICON_NET, ix, y + Sc(3), icon);
            AddItem(dc, L, tx, y, c.nets[i].name, 0, kColBlack);
            AddItem(dc, L, tx, y + a.cy, acc, 0, kColGray);
            maxr = Max(maxr, tx + Max(a.cx, b.cx));
            y += rowh;
            if (i + 1 < c.nets.size()) y += Sc(4);
        }
        L.w = maxr + Sc(13);
        L.h = y + Sc(12);
    } else if (c.kind == K_VOL) {
    } else if (c.kind == K_VOL || c.kind == K_BAT) {
        // Volume reference: 48px icon at x=8, text at x=66, 71px tall, 11pt blue title.
        std::vector<LineSpec> lines;
        lines.push_back({c.l1, 1, kColBlue});
        for (const auto& t : c.sub) lines.push_back({t, 0, kColGray});
        MeasureIconLines(dc, L, ICON_VOL, Sc(48), Sc(10), Sc(10), Sc(9), Sc(13), lines);
    } else if (c.kind == K_BAT) {
        // Battery reference: 71px tall, 32px icon at (10,10), status text at (50,9), and below it
        // "Current power plan:" at (12,51) followed by the plan name in link blue.
        int ix = Sc(10), iy = Sc(10), icon = Sc(32), tx = Sc(50), ty = Sc(9);
        SIZE s1 = TextSize(dc, g_fNorm, c.l1);
        AddIcon(L, ICON_BAT, ix, iy, icon);
        AddItem(dc, L, tx, ty, c.l1, 0, kColGray);
        int right = tx + s1.cx;
        int bottom = iy + icon + Sc(10);
        if (!c.plan.empty()) {
            std::wstring label = L"Current power plan:";
            SIZE ls = TextSize(dc, g_fNorm, label), ps = TextSize(dc, g_fNorm, c.plan);
            int lx = Sc(12), ly = Sc(51), px = lx + ls.cx + Sc(7);
            AddItem(dc, L, lx, ly, label, 0, kColBlack);
            AddItem(dc, L, px, ly, c.plan, 0, kColLink);
            right = Max(right, px + ps.cx);
            bottom = ly + ls.cy + Sc(4);
        }
        L.w = right + Sc(13);
        L.h = bottom;
        if (c.kind == K_VOL) MeasureIconLines(dc, L, ICON_VOL, Sc(48), Sc(10), Sc(10), Sc(9), Sc(13), lines);
        else MeasureIconLines(dc, L, ICON_BAT, Sc(40), Sc(10), Sc(10), Sc(9), Sc(13), lines);
    } else if (c.kind == K_CLOCK) {
        // Clock reference: 44px tall, 32px calendar icon at x=8, black 8pt text at x=51.
        std::vector<LineSpec> lines;
        lines.push_back({c.l1, 2, kColGray});
        for (const auto& t : c.sub) lines.push_back({t, 2, kColGray});
        MeasureIconLines(dc, L, ICON_CAL, Sc(32), Sc(11), Sc(6), Sc(6), Sc(10), lines);
    }
}

// ---------------------------------------------------------------------------
// Rendering into the layered window
// ---------------------------------------------------------------------------

static void FreeDib() {
    if (g_dibDC) {
        if (g_dibOld) SelectObject(g_dibDC, g_dibOld);
        DeleteDC(g_dibDC);
    }
    if (g_dib) DeleteObject(g_dib);
    g_dibDC = nullptr;
    g_dib = nullptr;
    g_dibOld = nullptr;
    g_bits = nullptr;
    g_dibW = g_dibH = 0;
}

static bool EnsureDib(int W, int H) {
    if (g_dib && W == g_dibW && H == g_dibH) return true;
    FreeDib();
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;  // top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC screen = GetDC(nullptr);
    g_dibDC = CreateCompatibleDC(screen);
    ReleaseDC(nullptr, screen);
    void* bits = nullptr;
    g_dib = CreateDIBSection(g_dibDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!g_dib || !bits) {
        FreeDib();
        return false;
    }
    g_dibOld = SelectObject(g_dibDC, g_dib);
    g_bits = (uint32_t*)bits;
    g_dibW = W;
    g_dibH = H;
    return true;
}

static void BoxBlur(std::vector<float>& a, int W, int H, int r) {
    std::vector<float> t(a.size());
    float inv = 1.0f / (float)(2 * r + 1);
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            float s = 0;
            for (int k = -r; k <= r; k++) {
                int xx = x + k;
                if (xx >= 0 && xx < W) s += a[(size_t)y * W + xx];
            }
            t[(size_t)y * W + x] = s * inv;
        }
    }
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            float s = 0;
            for (int k = -r; k <= r; k++) {
                int yy = y + k;
                if (yy >= 0 && yy < H) s += t[(size_t)yy * W + x];
            }
            a[(size_t)y * W + x] = s * inv;
        }
    }
}

// Turns the opaque-looking surface into a premultiplied per-pixel-alpha image:
// square box, 1px Vista border, soft drop shadow.
static void PostProcess(int W, int H, int m, int w, int h) {
    float bw = BorderPx();
    float hx = w * 0.5f, hy = h * 0.5f, cx = m + hx, cy = m + hy;
    float so = (float)Sc(2);

    std::vector<float> shadow((size_t)W * H);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            shadow[(size_t)y * W + x] = Clamp01(0.5f - SdRRect(x + 0.5f - so, y + 0.5f - so, cx, cy, hx, hy, 0.f));
    int br = Max(1, Sc(2));
    BoxBlur(shadow, W, H, br);
    BoxBlur(shadow, W, H, br);

    Rgb border = ToRgb(kColBorder);

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            size_t i = (size_t)y * W + x;
            float d = SdRRect(x + 0.5f, y + 0.5f, cx, cy, hx, hy, 0.f);  // square corners
            float cov = Clamp01(0.5f - d);
            float s = shadow[i] * 0.32f;
            float A = cov + s * (1.0f - cov);

            float r = 0, g = 0, b = 0;
            if (cov > 0.f) {
                uint32_t p = g_bits[i];
                Rgb c = {(float)((p >> 16) & 255), (float)((p >> 8) & 255), (float)(p & 255)};
                c = Mix(c, border, Clamp01(d + bw + 0.5f));
                r = c.r * cov;
                g = c.g * cov;
                b = c.b * cov;
            }
            uint32_t a8 = (uint32_t)(A * 255.0f + 0.5f);
            g_bits[i] = (a8 << 24) | ((uint32_t)(r + 0.5f) << 16) | ((uint32_t)(g + 0.5f) << 8) | (uint32_t)(b + 0.5f);
        }
    }
}

static bool Render() {
    int m = Sc(8);
    int w = g_layout.w, h = g_layout.h;
    int W = w + 2 * m, H = h + 2 * m;
    if (!EnsureDib(W, H)) return false;
    memset(g_bits, 0, (size_t)W * H * 4);
    HDC dc = g_dibDC;

    // Vista tooltip background: white -> (229,229,241), sampled from a real flyout
    TRIVERTEX v[2];
    v[0] = {m, m, 0xFF00, 0xFF00, 0xFF00, 0};
    v[1] = {m + w, m + h, 0xE500, 0xE500, 0xF100, 0};
    GRADIENT_RECT gr = {0, 1};
    GradientFill(dc, v, 2, &gr, 1, GRADIENT_FILL_RECT_V);
    GdiFlush();

    for (const auto& ic : g_layout.icons) DrawIconAt(ic, m);

    SetBkMode(dc, TRANSPARENT);
    for (const auto& it : g_layout.items) {
        HGDIOBJ of = SelectObject(dc, FontFor(it.font));
        SetTextColor(dc, it.col);
        RECT rc = {it.rc.left + m, it.rc.top + m, it.rc.right + m, it.rc.bottom + m};
        DrawTextW(dc, it.text.c_str(), -1, &rc, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOPREFIX);
        SelectObject(dc, of);
    }
    GdiFlush();

    PostProcess(W, H, m, w, h);
    return true;
}

static void Present(int alpha) {
    HWND h = g_hwnd;
    if (!h || !g_dibDC) return;
    if (alpha < 0) alpha = 0;
    if (alpha > 255) alpha = 255;
    POINT dst = g_winPos, src = {0, 0};
    SIZE sz = g_winSize;
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, (BYTE)alpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(h, nullptr, &dst, &sz, g_dibDC, &src, 0, &bf, ULW_ALPHA);
}

// ---------------------------------------------------------------------------
// Flyout window management
// ---------------------------------------------------------------------------

static void Place(const RECT& r, POINT pt, int w, int h, int& x, int& y) {
    HMONITOR mon = MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    RECT m = mi.rcMonitor;

    int cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2;
    int dl = cx - m.left, dr = m.right - cx, dt = cy - m.top, db = m.bottom - cy;
    int mn = Min(Min(dl, dr), Min(dt, db));

    int gap = Sc(6);
    if (mn == db) { x = pt.x - w / 2; y = r.top - h - gap; }
    else if (mn == dt) { x = pt.x - w / 2; y = r.bottom + gap; }
    else if (mn == dl) { x = r.right + gap; y = pt.y - h / 2; }
    else { x = r.left - w - gap; y = pt.y - h / 2; }

    if (x > m.right - w - gap) x = m.right - w - gap;
    if (x < m.left + gap) x = m.left + gap;
    if (y > m.bottom - h - gap) y = m.bottom - h - gap;
    if (y < m.top + gap) y = m.top + gap;
}

static void ReallyHide() {
    HWND h = g_hwnd;
    if (g_visible && h) ShowWindow(h, SW_HIDE);
    g_visible = false;
    g_fadingOut = false;
    g_alpha = 0;
    g_key.clear();
}

// instant = true skips the fade-out (used when switching icons or clicking).
static void HideFlyout(bool instant) {
    if (!g_visible) return;
    if (g_set.fade && !instant) {
        g_fadingOut = true;  // OnTimer fades it out, then hides the window
        return;
    }
    ReallyHide();
}

static bool ShowFlyout(const Target& t, POINT pt, bool first) {
    Content c;
    bool ok = false;
    switch (t.kind) {
        case K_NET: ok = BuildNetwork(c); break;
        case K_VOL: ok = BuildVolume(c); break;
        case K_BAT: ok = BuildBattery(c); break;
        case K_CLOCK: ok = BuildClock(c); break;
        default: break;
    }
    g_lastRefresh = GetTickCount();
    if (!ok) return false;

    std::wstring key = c.Key();
    if (!first && g_visible && key == g_key) return true;
    g_key = key;
    g_content = c;

    // Use the DPI of the monitor the target is on (secondary taskbars can have another scale).
    UINT dpiX = 96, dpiY = 96;
    HMONITOR mon = MonitorFromRect(&t.rect, MONITOR_DEFAULTTONEAREST);
    if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) || !dpiX) dpiX = 96;
    g_dpi = (int)dpiX;
    MakeFonts();

    HDC dc = GetDC(g_hwnd);
    Measure(dc, c, g_layout);
    ReleaseDC(g_hwnd, dc);

    int x = 0, y = 0;
    Place(t.rect, pt, g_layout.w, g_layout.h, x, y);
    g_anchor = pt;

    int m = Sc(8);
    g_winPos.x = x - m;
    g_winPos.y = y - m;
    g_winSize.cx = g_layout.w + 2 * m;
    g_winSize.cy = g_layout.h + 2 * m;
    if (!Render()) return false;

    if (!g_visible) {
        g_alpha = g_set.fade ? 0 : 255;
        Present(g_alpha);
        SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_visible = true;
        g_fadingOut = false;
    } else {
        Present(g_alpha);
    }
    return true;
}

static bool SameTarget(const Target& a, const Target& b) {
    return a.kind == b.kind && a.rect.left == b.rect.left && a.rect.top == b.rect.top &&
           a.rect.right == b.rect.right && a.rect.bottom == b.rect.bottom;
}

// ---------------------------------------------------------------------------
// Windows 11 native tooltips (XAML ToolTip)
// ---------------------------------------------------------------------------
// The Windows 11 taskbar doesn't use tooltips_class32 windows. Its tooltips are XAML ToolTip
// objects that open an Xaml_WindowedPopupClass window, so the SetWindowPos / ShowWindow hooks
// further down never see them. Instead ToolTip::put_IsOpen is hooked and refuses to open a
// tooltip while the cursor rests on one of our icons. The function is found through the vtable of
// a ToolTip created on the taskbar's UI thread, the approach of the hide-taskbar-tooltips mod.

static const GUID kIidToolTip =
    {0x7DE5D75F, 0x4415, 0x429F, {0xB5, 0x23, 0x69, 0x9B, 0xDB, 0x8C, 0x30, 0xDB}};
static const GUID kIidToolTipFactory =
    {0x89839403, 0xB538, 0x49E3, {0xA4, 0x30, 0x3A, 0xC0, 0x37, 0xDC, 0x6F, 0xE0}};

// Windows.UI.Xaml.Controls.IToolTip: after the six IInspectable slots come get/put
// HorizontalOffset and get/put IsOpen, so put_IsOpen is slot 9.
static const int kToolTipPutIsOpenSlot = 9;

struct IToolTipFactoryAbi : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE CreateInstance(IInspectable* baseInterface, IInspectable** innerInterface,
                                                     IInspectable** value) = 0;
};

typedef HRESULT(__stdcall* ToolTipPutIsOpen_t)(void* pThis, boolean value);
static ToolTipPutIsOpen_t ToolTipPutIsOpen_Original = nullptr;
static volatile LONG g_xamlHookDone = 0;

static HRESULT __stdcall ToolTipPutIsOpen_Hook(void* pThis, boolean value) {
    if (value && g_suppress) return S_OK;  // keep the native tooltip from opening
    return ToolTipPutIsOpen_Original ? ToolTipPutIsOpen_Original(pThis, value) : S_OK;
}

static bool IsWindows11OrGreater() {
    OSVERSIONINFOEXW osvi = {};
    osvi.dwOSVersionInfoSize = sizeof(osvi);
    osvi.dwBuildNumber = 22000;
    DWORDLONG mask = VerSetConditionMask(0, VER_BUILDNUMBER, VER_GREATER_EQUAL);
    return VerifyVersionInfoW(&osvi, VER_BUILDNUMBER, mask) != FALSE;
}

// Runs a function on the thread that owns a window: a WH_CALLWNDPROC hook is installed on that
// thread and a registered message is sent to the window, so the hook sees it on the right thread.
typedef void(WINAPI* RunFromWindowThreadProc_t)(void* param);

struct RunFromWindowThreadParam {
    RunFromWindowThreadProc_t proc;
    void* procParam;
};

static UINT GetRunFromWindowThreadMessage() {
    static const UINT message = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    return message;
}

static LRESULT CALLBACK RunFromWindowThreadHook(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp->message == GetRunFromWindowThreadMessage()) {
            auto* param = reinterpret_cast<RunFromWindowThreadParam*>(cwp->lParam);
            if (param && param->proc) param->proc(param->procParam);
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc, void* procParam) {
    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (!threadId) return false;
    if (threadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunFromWindowThreadHook, nullptr, threadId);
    if (!hook) return false;
    RunFromWindowThreadParam param = {proc, procParam};
    // No timeout on purpose: the hook procedure must not outlive this stack frame or the mod.
    SendMessageW(hWnd, GetRunFromWindowThreadMessage(), 0, reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

// Runs on the taskbar's UI thread.
static void WINAPI HookXamlToolTipOnUiThread(void*) {
    if (g_xamlHookDone) return;

    ComPtr<IToolTipFactoryAbi> factory;
    if (FAILED(RoGetActivationFactory(HStringReference(L"Windows.UI.Xaml.Controls.ToolTip").Get(),
                                      kIidToolTipFactory, &factory)) ||
        !factory)
        return;

    ComPtr<IInspectable> inner, instance;
    if (FAILED(factory->CreateInstance(nullptr, &inner, &instance)) || !instance) return;

    ComPtr<IUnknown> toolTip;
    if (FAILED(instance->QueryInterface(kIidToolTip, &toolTip)) || !toolTip) return;

    void** vtable = *reinterpret_cast<void***>(toolTip.Get());
    if (!vtable || !vtable[kToolTipPutIsOpenSlot]) return;
    auto target = reinterpret_cast<ToolTipPutIsOpen_t>(vtable[kToolTipPutIsOpenSlot]);

    if (!WindhawkUtils::SetFunctionHook(target, ToolTipPutIsOpen_Hook, &ToolTipPutIsOpen_Original)) {
        Wh_Log(L"Failed to hook ToolTip::put_IsOpen");
        return;
    }
    Wh_ApplyHookOperations();
    InterlockedExchange(&g_xamlHookDone, 1);
    Wh_Log(L"Hooked ToolTip::put_IsOpen");
}

// The taskbar's XAML may not be ready right after Explorer starts, so a failed attempt is retried
// a few times.
static const int kXamlHookMaxTries = 12;
static const DWORD kXamlHookRetryMs = 5000;
static bool g_xamlHookEnabled = false;  // Windows 11 only
static int g_xamlHookTries = 0;
static DWORD g_xamlHookLastTry = 0;

static void TryHookXamlToolTips(HWND tray) {
    if (!g_xamlHookEnabled || g_xamlHookDone || g_xamlHookTries >= kXamlHookMaxTries) return;
    DWORD now = GetTickCount();
    if (g_xamlHookTries > 0 && now - g_xamlHookLastTry < kXamlHookRetryMs) return;
    g_xamlHookTries++;
    g_xamlHookLastTry = now;
    if (!RunFromWindowThread(tray, HookXamlToolTipOnUiThread, nullptr))
        Wh_Log(L"Couldn't run the ToolTip hook on the taskbar thread");
    if (!g_xamlHookDone && g_xamlHookTries >= kXamlHookMaxTries)
        Wh_Log(L"Giving up on hooking XAML tooltips");
}

// Fast ticks are only needed while the cursor is over the taskbar or a flyout is visible or
// fading; the rest of the time a slow tick is enough to notice the cursor entering the taskbar.
// SetTimer with an existing ID replaces that timer.
static void UpdateTimerRate(bool overTaskbar) {
    HWND h = g_hwnd;
    if (!h) return;
    bool busy = overTaskbar || g_visible || g_fadingOut;
    UINT want = busy ? kTimerFastMs : kTimerIdleMs;
    if (want != g_timerMs && SetTimer(h, 1, want, nullptr)) g_timerMs = want;
}

// overTaskbar is set to whether the cursor was over a taskbar on this tick.
static void OnTimerTick(bool& overTaskbar) {
    // Fade-out runs independently of everything else.
    if (g_fadingOut) {
        g_alpha -= kFadeStep;
        if (!g_set.fade || g_alpha <= 0) ReallyHide();
        else Present(g_alpha);
    }

    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!tray) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(tray, &pid);
    if (pid != GetCurrentProcessId()) return;  // another explorer.exe process

    TryHookXamlToolTips(tray);

    POINT pt;
    GetCursorPos(&pt);
    DWORD now = GetTickCount();

    overTaskbar = CursorOverTaskbar(tray, pt);
    if (overTaskbar) {
        bool moved = pt.x != g_lastPt.x || pt.y != g_lastPt.y;
        if (moved || now - g_lastHitTick >= 300) {
            g_target = HitTest(pt);
            g_lastPt = pt;
            g_lastHitTick = now;
        }
    } else {
        g_target = Target();
    }

    if (g_target.kind == K_NONE) {
        HideFlyout(false);  // fades out when the animation is enabled
        g_hover = Target();
        g_dismissed = false;
        g_failed = false;
        InterlockedExchange(&g_suppress, 0);
        return;
    }

    InterlockedExchange(&g_suppress, g_failed ? 0 : 1);

    if (!SameTarget(g_target, g_hover)) {
        g_hover = g_target;
        g_hoverStart = now;
        g_dismissed = false;
        g_failed = false;
        HideFlyout(true);
    }

    if ((GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON)) & 0x8000) {
        g_dismissed = true;
        HideFlyout(true);
    }
    if (g_dismissed) return;

    if (!g_visible) {
        if (now - g_hoverStart >= (DWORD)g_set.delay) {
            if (!ShowFlyout(g_target, pt, true)) {
                // Nothing to show (e.g. no battery): let the native tooltip through.
                g_dismissed = true;
                g_failed = true;
                InterlockedExchange(&g_suppress, 0);
            }
        }
    } else {
        if (g_alpha < 255) {
            g_alpha = g_set.fade ? Min(255, g_alpha + kFadeStep) : 255;
            Present(g_alpha);
        }
        if (now - g_lastRefresh >= 400) ShowFlyout(g_target, g_anchor, false);
    }
}

static void OnTimer() {
    bool overTaskbar = false;
    OnTimerTick(overTaskbar);  // has several early returns, so the rate is updated here
    UpdateTimerRate(overTaskbar);
}

static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_TIMER:
            OnTimer();
            return 0;
        case WM_RELOAD_SETTINGS:
            LoadSettings();
            return 0;
        case WM_THEMECHANGED:
        case WM_SETTINGCHANGE:
            FreeSystemIcons();  // the system icons may have changed
            g_key.clear();
            break;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_CLOSE:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            KillTimer(h, 1);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI ThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_xamlHookEnabled = IsWindows11OrGreater();
    InitAssets();
    LoadSettings();

    if (SUCCEEDED(CoCreateInstance(kClsidUIA, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_uia))) && g_uia) {
        g_uia->get_ControlViewWalker(&g_walker);
    } else {
        Wh_Log(L"Failed to create UI Automation client");
    }

    WNDCLASSEXW wc = {sizeof(wc)};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClassName;
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT, kClassName, L"",
        WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, wc.hInstance, nullptr);
    g_hwnd = hwnd;
    SetEvent(g_ready);

    if (hwnd) {
        g_timerMs = kTimerFastMs;
        SetTimer(hwnd, 1, g_timerMs, nullptr);
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    g_hwnd = nullptr;
    FreeDib();
    if (g_walker) { g_walker->Release(); g_walker = nullptr; }
    if (g_uia) { g_uia->Release(); g_uia = nullptr; }
    UnregisterClassW(kClassName, wc.hInstance);
    if (g_fNorm) { DeleteObject(g_fNorm); g_fNorm = nullptr; }
    if (g_fBig) { DeleteObject(g_fBig); g_fBig = nullptr; }
    if (g_fSmall) { DeleteObject(g_fSmall); g_fSmall = nullptr; }
    CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Native tooltip suppression (classic tooltips_class32 windows; the Windows 11 XAML tooltips
// are handled by the ToolTip::put_IsOpen hook above)
// ---------------------------------------------------------------------------

typedef decltype(&SetWindowPos) SetWindowPos_t;
typedef decltype(&ShowWindow) ShowWindow_t;
static SetWindowPos_t SetWindowPos_Original;
static ShowWindow_t ShowWindow_Original;

static bool IsNativeTooltip(HWND h) {
    wchar_t cls[32] = {};
    if (!GetClassNameW(h, cls, 32)) return false;
    return _wcsicmp(cls, L"tooltips_class32") == 0;
}

static BOOL WINAPI SetWindowPos_Hook(HWND h, HWND after, int x, int y, int cx, int cy, UINT flags) {
    if (g_suppress && (flags & SWP_SHOWWINDOW) && IsNativeTooltip(h)) return TRUE;
    return SetWindowPos_Original(h, after, x, y, cx, cy, flags);
}

static BOOL WINAPI ShowWindow_Hook(HWND h, int cmd) {
    if (g_suppress && cmd != SW_HIDE && IsNativeTooltip(h)) return FALSE;
    return ShowWindow_Original(h, cmd);
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);

    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
    WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Original);

    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    HWND h = g_hwnd;
    if (h) PostMessageW(h, WM_RELOAD_SETTINGS, 0, 0);
}

void Wh_ModUninit() {
    InterlockedExchange(&g_suppress, 0);
    if (g_thread) {
        // Wait without a timeout: returning while the thread still runs code from this mod would
        // let Windhawk unmap the mod under it. g_ready is set right after CreateWindowExW, whether
        // or not the window was created.
        WaitForSingleObject(g_ready, INFINITE);
        HWND h = g_hwnd;
        if (h) PostMessageW(h, WM_CLOSE, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_ready) {
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
}
