// ==WindhawkMod==
// @id              taskbar-pin-folders
// @name            Taskbar Pin Folders
// @description     Drag pinned taskbar apps together to make XAML folders on Windows 11, with integrated macOS-like Dock hover animation.
// @version         0.11.14
// @author          Benson5650
// @github          https://github.com/Benson5650
// @include         explorer.exe
// @architecture    amd64
// @license         GPL-3.0-only
// @compilerOptions -lcomctl32 -lruntimeobject -lole32 -loleaut32 -lshcore
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Pin Folders

Group apps already pinned to the Windows 11 taskbar. When you open a folder,
its app icons appear inline next to the folder.

![Dragging pinned apps together, then expanding and collapsing a taskbar folder](https://raw.githubusercontent.com/Benson5650/windhawk-mods/b9163501cf4270c770acaf27f91b4d28fb98f010/mod-demo-media/pin-folders-demo.gif)

## Create and use a folder

1. Drag one pinned app onto another pinned app and hold until the target
   highlights, then drop.
2. Click the folder to expand its apps. Click an app to open it, or click the
   folder again to collapse it.
3. Right-click the folder to rename it (**重新命名**), choose a Windows folder
   icon, a four-app preview or a local PNG/JPEG image (**資料夾圖示**), or dissolve
   the group (**解散資料夾**). A folder can hold up to 12 apps.

## Dock hover animation

The Dock animation is integrated for compatibility with inline taskbar folders.
Hover effects follow the app positions as folders expand and collapse.

Use **Enable macOS-like Dock hover animation** to control the integrated
magnification and bounce. If you enable it, disable the standalone Taskbar
Dock Animation mod to avoid two animations affecting the same icons.

## Compatibility

Windows 11 on AMD64. The folder menu is currently in Traditional Chinese.
Folder controls are unavailable in the Windows taskbar overflow menu.
Behavior near the overflow boundary and coexistence with other mods that
transform taskbar icons are unverified.

## 繁體中文

將一個已釘選的 App 拖到另一個已釘選的 App 上，等目標亮起後放開。點擊資料夾即可在工作列上展開成員，再點一次收合。右鍵可以重新命名、切換資料夾圖示或解散群組。整合 Dock 動畫是為了讓懸停效果配合資料夾展開與收合時的圖示位置。感謝 Ph0en1x-dev 開發原版 Taskbar Dock Animation。若使用獨立版，請只開其中一套懸停動畫。

## Credits

- Taskbar XAML host access follows [Taskbar tray system icon tweaks by m417z](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-tray-system-icon-tweaks.wh.cpp).
- Folder-aware hover animation adapts [Taskbar Dock Animation by Ph0en1x-dev](https://github.com/ramensoftware/windhawk-mods/blob/d23ad55f18703e56934a130555304dbdb78b4dee/mods/taskbar-dock-animation.wh.cpp). The source includes its MIT notice. Thanks to Ph0en1x-dev for the original animation.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- EnableDockAnimation: true
  $name: Enable macOS-like Dock hover animation
  $name:zh-TW: 啟用類似 macOS 的 Dock 懸停動畫
  $description: Built-in folder-aware Dock magnification & bounce animation (disable standalone taskbar-dock-animation when enabled).
- AnimationType: 0
  $name: Animation Curve
  $description: Choose the feel of the scaling (0 = Cosine (Smooth), 1 = Linear, 2 = Exponential (Snappy))
- MaxScale: 118
  $name: Maximum scale (%)
  $description: How large an icon can grow (e.g., 118 = +18%, range 101-220)
- EffectRadius: 100
  $name: Effect radius (px)
  $description: Distance from the cursor where the animation is applied
- SpacingFactor: 50
  $name: Spacing sensitivity (%)
  $description: How much neighboring icons move apart during animation (default 50%)
- BounceDelay: 350
  $name: Bounce start delay (ms)
  $description: How long to wait after the cursor stops before starting the idle "breathing" animation
- FocusDuration: 150
  $name: Focus animation duration (ms)
  $description: Duration of the fade-in and fade-out animation (default 150ms)
- MirrorForTopTaskbar: false
  $name: Mirror animation for top taskbar
  $description: Enable this if your taskbar is at the top of the screen to make icons animate downwards.
- DisableVerticalBounce: false
  $name: Disable vertical "bounce" animation
  $description: Disables the up/down "breathing" animation. Useful for vertical taskbars.
- TaskbarLabelsMode: false
  $name: Taskbar Labels Compatibility
  $description: Enable this if your taskbar shows window titles (rectangular icons) to fix animation centering.
- ExcludeSystemButtonsMode: 2
  $name: Exclude system buttons
  $description: 0=Animate all, 1=Exclude Start, 2=Exclude Start/Search/TaskView/Widgets, 3=Animate apps only
- LerpSpeed: 60
  $name: Smoothing (Lerp speed)
  $description: Higher = snappier, lower = smoother. 0 = disabled (direct)
- DisableBounce: false
  $name: Disable bounce effect
  $description: Disables the idle "breathing" bounce entirely
*/
// ==/WindhawkModSettings==

// Taskbar XAML host access follows m417z's GPL-3.0 Taskbar tray system icon tweaks.
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-tray-system-icon-tweaks.wh.cpp
// Taskbar Pin Folders is distributed under GPL-3.0-only.
// https://www.gnu.org/licenses/gpl-3.0.html

/*
Third-party notice for the Dock hover animation

Adapted from Taskbar Dock Animation by Ph0en1x-dev. Windhawk v1.9.2 is
the closest identified upstream revision:
https://github.com/ramensoftware/windhawk-mods/blob/d23ad55f18703e56934a130555304dbdb78b4dee/mods/taskbar-dock-animation.wh.cpp

The animation is integrated for compatibility with inline taskbar folders.
It follows the folder layout and manages the transforms it applies. Thanks to
Ph0en1x-dev for creating the original animation. The adapted portions retain the
following MIT notice under Windhawk's default submission terms.

MIT License

Copyright (c) 2025-2026 Ph0en1x-dev

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and
associated documentation files (the "Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the
following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial
portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT
LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO
EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
USE OR OTHER DEALINGS IN THE SOFTWARE.
*/

/*
Taskbar host integration and folder-aware animation adaptations prepared for publication on 2026-12-01.

GNU GENERAL PUBLIC LICENSE
Version 3, 29 June 2007

Copyright © 2007 Free Software Foundation, Inc. <https://fsf.org/>

Everyone is permitted to copy and distribute verbatim copies of this license document, but changing it is not allowed.

Preamble

The GNU General Public License is a free, copyleft license for software and other kinds of works.

The licenses for most software and other practical works are designed to take away your freedom to share and change the works. By contrast, the GNU General Public License is intended to guarantee your freedom to share and change all versions of a program--to make sure it remains free software for all its users. We, the Free Software Foundation, use the GNU General Public License for most of our software; it applies also to any other work released this way by its authors. You can apply it to your programs, too.

When we speak of free software, we are referring to freedom, not price. Our General Public Licenses are designed to make sure that you have the freedom to distribute copies of free software (and charge for them if you wish), that you receive source code or can get it if you want it, that you can change the software or use pieces of it in new free programs, and that you know you can do these things.

To protect your rights, we need to prevent others from denying you these rights or asking you to surrender the rights. Therefore, you have certain responsibilities if you distribute copies of the software, or if you modify it: responsibilities to respect the freedom of others.

For example, if you distribute copies of such a program, whether gratis or for a fee, you must pass on to the recipients the same freedoms that you received. You must make sure that they, too, receive or can get the source code. And you must show them these terms so they know their rights.

Developers that use the GNU GPL protect your rights with two steps: (1) assert copyright on the software, and (2) offer you this License giving you legal permission to copy, distribute and/or modify it.

For the developers' and authors' protection, the GPL clearly explains that there is no warranty for this free software. For both users' and authors' sake, the GPL requires that modified versions be marked as changed, so that their problems will not be attributed erroneously to authors of previous versions.

Some devices are designed to deny users access to install or run modified versions of the software inside them, although the manufacturer can do so. This is fundamentally incompatible with the aim of protecting users' freedom to change the software. The systematic pattern of such abuse occurs in the area of products for individuals to use, which is precisely where it is most unacceptable. Therefore, we have designed this version of the GPL to prohibit the practice for those products. If such problems arise substantially in other domains, we stand ready to extend this provision to those domains in future versions of the GPL, as needed to protect the freedom of users.

Finally, every program is threatened constantly by software patents. States should not allow patents to restrict development and use of software on general-purpose computers, but in those that do, we wish to avoid the special danger that patents applied to a free program could make it effectively proprietary. To prevent this, the GPL assures that patents cannot be used to render the program non-free.

The precise terms and conditions for copying, distribution and modification follow.

TERMS AND CONDITIONS

0. Definitions.

“This License” refers to version 3 of the GNU General Public License.

“Copyright” also means copyright-like laws that apply to other kinds of works, such as semiconductor masks.

“The Program” refers to any copyrightable work licensed under this License. Each licensee is addressed as “you”. “Licensees” and “recipients” may be individuals or organizations.

To “modify” a work means to copy from or adapt all or part of the work in a fashion requiring copyright permission, other than the making of an exact copy. The resulting work is called a “modified version” of the earlier work or a work “based on” the earlier work.

A “covered work” means either the unmodified Program or a work based on the Program.

To “propagate” a work means to do anything with it that, without permission, would make you directly or secondarily liable for infringement under applicable copyright law, except executing it on a computer or modifying a private copy. Propagation includes copying, distribution (with or without modification), making available to the public, and in some countries other activities as well.

To “convey” a work means any kind of propagation that enables other parties to make or receive copies. Mere interaction with a user through a computer network, with no transfer of a copy, is not conveying.

An interactive user interface displays “Appropriate Legal Notices” to the extent that it includes a convenient and prominently visible feature that (1) displays an appropriate copyright notice, and (2) tells the user that there is no warranty for the work (except to the extent that warranties are provided), that licensees may convey the work under this License, and how to view a copy of this License. If the interface presents a list of user commands or options, such as a menu, a prominent item in the list meets this criterion.

1. Source Code.
The “source code” for a work means the preferred form of the work for making modifications to it. “Object code” means any non-source form of a work.

A “Standard Interface” means an interface that either is an official standard defined by a recognized standards body, or, in the case of interfaces specified for a particular programming language, one that is widely used among developers working in that language.

The “System Libraries” of an executable work include anything, other than the work as a whole, that (a) is included in the normal form of packaging a Major Component, but which is not part of that Major Component, and (b) serves only to enable use of the work with that Major Component, or to implement a Standard Interface for which an implementation is available to the public in source code form. A “Major Component”, in this context, means a major essential component (kernel, window system, and so on) of the specific operating system (if any) on which the executable work runs, or a compiler used to produce the work, or an object code interpreter used to run it.

The “Corresponding Source” for a work in object code form means all the source code needed to generate, install, and (for an executable work) run the object code and to modify the work, including scripts to control those activities. However, it does not include the work's System Libraries, or general-purpose tools or generally available free programs which are used unmodified in performing those activities but which are not part of the work. For example, Corresponding Source includes interface definition files associated with source files for the work, and the source code for shared libraries and dynamically linked subprograms that the work is specifically designed to require, such as by intimate data communication or control flow between those subprograms and other parts of the work.

The Corresponding Source need not include anything that users can regenerate automatically from other parts of the Corresponding Source.

The Corresponding Source for a work in source code form is that same work.

2. Basic Permissions.
All rights granted under this License are granted for the term of copyright on the Program, and are irrevocable provided the stated conditions are met. This License explicitly affirms your unlimited permission to run the unmodified Program. The output from running a covered work is covered by this License only if the output, given its content, constitutes a covered work. This License acknowledges your rights of fair use or other equivalent, as provided by copyright law.

You may make, run and propagate covered works that you do not convey, without conditions so long as your license otherwise remains in force. You may convey covered works to others for the sole purpose of having them make modifications exclusively for you, or provide you with facilities for running those works, provided that you comply with the terms of this License in conveying all material for which you do not control copyright. Those thus making or running the covered works for you must do so exclusively on your behalf, under your direction and control, on terms that prohibit them from making any copies of your copyrighted material outside their relationship with you.

Conveying under any other circumstances is permitted solely under the conditions stated below. Sublicensing is not allowed; section 10 makes it unnecessary.

3. Protecting Users' Legal Rights From Anti-Circumvention Law.
No covered work shall be deemed part of an effective technological measure under any applicable law fulfilling obligations under article 11 of the WIPO copyright treaty adopted on 20 December 1996, or similar laws prohibiting or restricting circumvention of such measures.

When you convey a covered work, you waive any legal power to forbid circumvention of technological measures to the extent such circumvention is effected by exercising rights under this License with respect to the covered work, and you disclaim any intention to limit operation or modification of the work as a means of enforcing, against the work's users, your or third parties' legal rights to forbid circumvention of technological measures.

4. Conveying Verbatim Copies.
You may convey verbatim copies of the Program's source code as you receive it, in any medium, provided that you conspicuously and appropriately publish on each copy an appropriate copyright notice; keep intact all notices stating that this License and any non-permissive terms added in accord with section 7 apply to the code; keep intact all notices of the absence of any warranty; and give all recipients a copy of this License along with the Program.

You may charge any price or no price for each copy that you convey, and you may offer support or warranty protection for a fee.

5. Conveying Modified Source Versions.
You may convey a work based on the Program, or the modifications to produce it from the Program, in the form of source code under the terms of section 4, provided that you also meet all of these conditions:

     a) The work must carry prominent notices stating that you modified it, and giving a relevant date.

     b) The work must carry prominent notices stating that it is released under this License and any conditions added under section 7. This requirement modifies the requirement in section 4 to “keep intact all notices”.

     c) You must license the entire work, as a whole, under this License to anyone who comes into possession of a copy. This License will therefore apply, along with any applicable section 7 additional terms, to the whole of the work, and all its parts, regardless of how they are packaged. This License gives no permission to license the work in any other way, but it does not invalidate such permission if you have separately received it.

     d) If the work has interactive user interfaces, each must display Appropriate Legal Notices; however, if the Program has interactive interfaces that do not display Appropriate Legal Notices, your work need not make them do so.

A compilation of a covered work with other separate and independent works, which are not by their nature extensions of the covered work, and which are not combined with it such as to form a larger program, in or on a volume of a storage or distribution medium, is called an “aggregate” if the compilation and its resulting copyright are not used to limit the access or legal rights of the compilation's users beyond what the individual works permit. Inclusion of a covered work in an aggregate does not cause this License to apply to the other parts of the aggregate.

6. Conveying Non-Source Forms.
You may convey a covered work in object code form under the terms of sections 4 and 5, provided that you also convey the machine-readable Corresponding Source under the terms of this License, in one of these ways:

     a) Convey the object code in, or embodied in, a physical product (including a physical distribution medium), accompanied by the Corresponding Source fixed on a durable physical medium customarily used for software interchange.

     b) Convey the object code in, or embodied in, a physical product (including a physical distribution medium), accompanied by a written offer, valid for at least three years and valid for as long as you offer spare parts or customer support for that product model, to give anyone who possesses the object code either (1) a copy of the Corresponding Source for all the software in the product that is covered by this License, on a durable physical medium customarily used for software interchange, for a price no more than your reasonable cost of physically performing this conveying of source, or (2) access to copy the Corresponding Source from a network server at no charge.

     c) Convey individual copies of the object code with a copy of the written offer to provide the Corresponding Source. This alternative is allowed only occasionally and noncommercially, and only if you received the object code with such an offer, in accord with subsection 6b.

     d) Convey the object code by offering access from a designated place (gratis or for a charge), and offer equivalent access to the Corresponding Source in the same way through the same place at no further charge. You need not require recipients to copy the Corresponding Source along with the object code. If the place to copy the object code is a network server, the Corresponding Source may be on a different server (operated by you or a third party) that supports equivalent copying facilities, provided you maintain clear directions next to the object code saying where to find the Corresponding Source. Regardless of what server hosts the Corresponding Source, you remain obligated to ensure that it is available for as long as needed to satisfy these requirements.

     e) Convey the object code using peer-to-peer transmission, provided you inform other peers where the object code and Corresponding Source of the work are being offered to the general public at no charge under subsection 6d.

A separable portion of the object code, whose source code is excluded from the Corresponding Source as a System Library, need not be included in conveying the object code work.

A “User Product” is either (1) a “consumer product”, which means any tangible personal property which is normally used for personal, family, or household purposes, or (2) anything designed or sold for incorporation into a dwelling. In determining whether a product is a consumer product, doubtful cases shall be resolved in favor of coverage. For a particular product received by a particular user, “normally used” refers to a typical or common use of that class of product, regardless of the status of the particular user or of the way in which the particular user actually uses, or expects or is expected to use, the product. A product is a consumer product regardless of whether the product has substantial commercial, industrial or non-consumer uses, unless such uses represent the only significant mode of use of the product.

“Installation Information” for a User Product means any methods, procedures, authorization keys, or other information required to install and execute modified versions of a covered work in that User Product from a modified version of its Corresponding Source. The information must suffice to ensure that the continued functioning of the modified object code is in no case prevented or interfered with solely because modification has been made.

If you convey an object code work under this section in, or with, or specifically for use in, a User Product, and the conveying occurs as part of a transaction in which the right of possession and use of the User Product is transferred to the recipient in perpetuity or for a fixed term (regardless of how the transaction is characterized), the Corresponding Source conveyed under this section must be accompanied by the Installation Information. But this requirement does not apply if neither you nor any third party retains the ability to install modified object code on the User Product (for example, the work has been installed in ROM).

The requirement to provide Installation Information does not include a requirement to continue to provide support service, warranty, or updates for a work that has been modified or installed by the recipient, or for the User Product in which it has been modified or installed. Access to a network may be denied when the modification itself materially and adversely affects the operation of the network or violates the rules and protocols for communication across the network.

Corresponding Source conveyed, and Installation Information provided, in accord with this section must be in a format that is publicly documented (and with an implementation available to the public in source code form), and must require no special password or key for unpacking, reading or copying.

7. Additional Terms.
“Additional permissions” are terms that supplement the terms of this License by making exceptions from one or more of its conditions. Additional permissions that are applicable to the entire Program shall be treated as though they were included in this License, to the extent that they are valid under applicable law. If additional permissions apply only to part of the Program, that part may be used separately under those permissions, but the entire Program remains governed by this License without regard to the additional permissions.

When you convey a copy of a covered work, you may at your option remove any additional permissions from that copy, or from any part of it. (Additional permissions may be written to require their own removal in certain cases when you modify the work.) You may place additional permissions on material, added by you to a covered work, for which you have or can give appropriate copyright permission.

Notwithstanding any other provision of this License, for material you add to a covered work, you may (if authorized by the copyright holders of that material) supplement the terms of this License with terms:

     a) Disclaiming warranty or limiting liability differently from the terms of sections 15 and 16 of this License; or

     b) Requiring preservation of specified reasonable legal notices or author attributions in that material or in the Appropriate Legal Notices displayed by works containing it; or

     c) Prohibiting misrepresentation of the origin of that material, or requiring that modified versions of such material be marked in reasonable ways as different from the original version; or

     d) Limiting the use for publicity purposes of names of licensors or authors of the material; or

     e) Declining to grant rights under trademark law for use of some trade names, trademarks, or service marks; or

     f) Requiring indemnification of licensors and authors of that material by anyone who conveys the material (or modified versions of it) with contractual assumptions of liability to the recipient, for any liability that these contractual assumptions directly impose on those licensors and authors.

All other non-permissive additional terms are considered “further restrictions” within the meaning of section 10. If the Program as you received it, or any part of it, contains a notice stating that it is governed by this License along with a term that is a further restriction, you may remove that term. If a license document contains a further restriction but permits relicensing or conveying under this License, you may add to a covered work material governed by the terms of that license document, provided that the further restriction does not survive such relicensing or conveying.

If you add terms to a covered work in accord with this section, you must place, in the relevant source files, a statement of the additional terms that apply to those files, or a notice indicating where to find the applicable terms.

Additional terms, permissive or non-permissive, may be stated in the form of a separately written license, or stated as exceptions; the above requirements apply either way.

8. Termination.
You may not propagate or modify a covered work except as expressly provided under this License. Any attempt otherwise to propagate or modify it is void, and will automatically terminate your rights under this License (including any patent licenses granted under the third paragraph of section 11).

However, if you cease all violation of this License, then your license from a particular copyright holder is reinstated (a) provisionally, unless and until the copyright holder explicitly and finally terminates your license, and (b) permanently, if the copyright holder fails to notify you of the violation by some reasonable means prior to 60 days after the cessation.

Moreover, your license from a particular copyright holder is reinstated permanently if the copyright holder notifies you of the violation by some reasonable means, this is the first time you have received notice of violation of this License (for any work) from that copyright holder, and you cure the violation prior to 30 days after your receipt of the notice.

Termination of your rights under this section does not terminate the licenses of parties who have received copies or rights from you under this License. If your rights have been terminated and not permanently reinstated, you do not qualify to receive new licenses for the same material under section 10.

9. Acceptance Not Required for Having Copies.
You are not required to accept this License in order to receive or run a copy of the Program. Ancillary propagation of a covered work occurring solely as a consequence of using peer-to-peer transmission to receive a copy likewise does not require acceptance. However, nothing other than this License grants you permission to propagate or modify any covered work. These actions infringe copyright if you do not accept this License. Therefore, by modifying or propagating a covered work, you indicate your acceptance of this License to do so.

10. Automatic Licensing of Downstream Recipients.
Each time you convey a covered work, the recipient automatically receives a license from the original licensors, to run, modify and propagate that work, subject to this License. You are not responsible for enforcing compliance by third parties with this License.

An “entity transaction” is a transaction transferring control of an organization, or substantially all assets of one, or subdividing an organization, or merging organizations. If propagation of a covered work results from an entity transaction, each party to that transaction who receives a copy of the work also receives whatever licenses to the work the party's predecessor in interest had or could give under the previous paragraph, plus a right to possession of the Corresponding Source of the work from the predecessor in interest, if the predecessor has it or can get it with reasonable efforts.

You may not impose any further restrictions on the exercise of the rights granted or affirmed under this License. For example, you may not impose a license fee, royalty, or other charge for exercise of rights granted under this License, and you may not initiate litigation (including a cross-claim or counterclaim in a lawsuit) alleging that any patent claim is infringed by making, using, selling, offering for sale, or importing the Program or any portion of it.

11. Patents.
A “contributor” is a copyright holder who authorizes use under this License of the Program or a work on which the Program is based. The work thus licensed is called the contributor's “contributor version”.

A contributor's “essential patent claims” are all patent claims owned or controlled by the contributor, whether already acquired or hereafter acquired, that would be infringed by some manner, permitted by this License, of making, using, or selling its contributor version, but do not include claims that would be infringed only as a consequence of further modification of the contributor version. For purposes of this definition, “control” includes the right to grant patent sublicenses in a manner consistent with the requirements of this License.

Each contributor grants you a non-exclusive, worldwide, royalty-free patent license under the contributor's essential patent claims, to make, use, sell, offer for sale, import and otherwise run, modify and propagate the contents of its contributor version.

In the following three paragraphs, a “patent license” is any express agreement or commitment, however denominated, not to enforce a patent (such as an express permission to practice a patent or covenant not to sue for patent infringement). To “grant” such a patent license to a party means to make such an agreement or commitment not to enforce a patent against the party.

If you convey a covered work, knowingly relying on a patent license, and the Corresponding Source of the work is not available for anyone to copy, free of charge and under the terms of this License, through a publicly available network server or other readily accessible means, then you must either (1) cause the Corresponding Source to be so available, or (2) arrange to deprive yourself of the benefit of the patent license for this particular work, or (3) arrange, in a manner consistent with the requirements of this License, to extend the patent license to downstream recipients. “Knowingly relying” means you have actual knowledge that, but for the patent license, your conveying the covered work in a country, or your recipient's use of the covered work in a country, would infringe one or more identifiable patents in that country that you have reason to believe are valid.

If, pursuant to or in connection with a single transaction or arrangement, you convey, or propagate by procuring conveyance of, a covered work, and grant a patent license to some of the parties receiving the covered work authorizing them to use, propagate, modify or convey a specific copy of the covered work, then the patent license you grant is automatically extended to all recipients of the covered work and works based on it.

A patent license is “discriminatory” if it does not include within the scope of its coverage, prohibits the exercise of, or is conditioned on the non-exercise of one or more of the rights that are specifically granted under this License. You may not convey a covered work if you are a party to an arrangement with a third party that is in the business of distributing software, under which you make payment to the third party based on the extent of your activity of conveying the work, and under which the third party grants, to any of the parties who would receive the covered work from you, a discriminatory patent license (a) in connection with copies of the covered work conveyed by you (or copies made from those copies), or (b) primarily for and in connection with specific products or compilations that contain the covered work, unless you entered into that arrangement, or that patent license was granted, prior to 28 March 2007.

Nothing in this License shall be construed as excluding or limiting any implied license or other defenses to infringement that may otherwise be available to you under applicable patent law.

12. No Surrender of Others' Freedom.
If conditions are imposed on you (whether by court order, agreement or otherwise) that contradict the conditions of this License, they do not excuse you from the conditions of this License. If you cannot convey a covered work so as to satisfy simultaneously your obligations under this License and any other pertinent obligations, then as a consequence you may not convey it at all. For example, if you agree to terms that obligate you to collect a royalty for further conveying from those to whom you convey the Program, the only way you could satisfy both those terms and this License would be to refrain entirely from conveying the Program.

13. Use with the GNU Affero General Public License.
Notwithstanding any other provision of this License, you have permission to link or combine any covered work with a work licensed under version 3 of the GNU Affero General Public License into a single combined work, and to convey the resulting work. The terms of this License will continue to apply to the part which is the covered work, but the special requirements of the GNU Affero General Public License, section 13, concerning interaction through a network will apply to the combination as such.

14. Revised Versions of this License.
The Free Software Foundation may publish revised and/or new versions of the GNU General Public License from time to time. Such new versions will be similar in spirit to the present version, but may differ in detail to address new problems or concerns.

Each version is given a distinguishing version number. If the Program specifies that a certain numbered version of the GNU General Public License “or any later version” applies to it, you have the option of following the terms and conditions either of that numbered version or of any later version published by the Free Software Foundation. If the Program does not specify a version number of the GNU General Public License, you may choose any version ever published by the Free Software Foundation.

If the Program specifies that a proxy can decide which future versions of the GNU General Public License can be used, that proxy's public statement of acceptance of a version permanently authorizes you to choose that version for the Program.

Later license versions may give you additional or different permissions. However, no additional obligations are imposed on any author or copyright holder as a result of your choosing to follow a later version.

15. Disclaimer of Warranty.
THERE IS NO WARRANTY FOR THE PROGRAM, TO THE EXTENT PERMITTED BY APPLICABLE LAW. EXCEPT WHEN OTHERWISE STATED IN WRITING THE COPYRIGHT HOLDERS AND/OR OTHER PARTIES PROVIDE THE PROGRAM “AS IS” WITHOUT WARRANTY OF ANY KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE. THE ENTIRE RISK AS TO THE QUALITY AND PERFORMANCE OF THE PROGRAM IS WITH YOU. SHOULD THE PROGRAM PROVE DEFECTIVE, YOU ASSUME THE COST OF ALL NECESSARY SERVICING, REPAIR OR CORRECTION.

16. Limitation of Liability.
IN NO EVENT UNLESS REQUIRED BY APPLICABLE LAW OR AGREED TO IN WRITING WILL ANY COPYRIGHT HOLDER, OR ANY OTHER PARTY WHO MODIFIES AND/OR CONVEYS THE PROGRAM AS PERMITTED ABOVE, BE LIABLE TO YOU FOR DAMAGES, INCLUDING ANY GENERAL, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES ARISING OUT OF THE USE OR INABILITY TO USE THE PROGRAM (INCLUDING BUT NOT LIMITED TO LOSS OF DATA OR DATA BEING RENDERED INACCURATE OR LOSSES SUSTAINED BY YOU OR THIRD PARTIES OR A FAILURE OF THE PROGRAM TO OPERATE WITH ANY OTHER PROGRAMS), EVEN IF SUCH HOLDER OR OTHER PARTY HAS BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.

17. Interpretation of Sections 15 and 16.
If the disclaimer of warranty and limitation of liability provided above cannot be given local legal effect according to their terms, reviewing courts shall apply local law that most closely approximates an absolute waiver of all civil liability in connection with the Program, unless a warranty or assumption of liability accompanies a copy of the Program in return for a fee.

END OF TERMS AND CONDITIONS

How to Apply These Terms to Your New Programs

If you develop a new program, and you want it to be of the greatest possible use to the public, the best way to achieve this is to make it free software which everyone can redistribute and change under these terms.

To do so, attach the following notices to the program. It is safest to attach them to the start of each source file to most effectively state the exclusion of warranty; and each file should have at least the “copyright” line and a pointer to where the full notice is found.

     <one line to give the program's name and a brief idea of what it does.>
     Copyright (C) <year>  <name of author>

     This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

     This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more details.

     You should have received a copy of the GNU General Public License along with this program.  If not, see <https://www.gnu.org/licenses/>.

Also add information on how to contact you by electronic and paper mail.

If the program does terminal interaction, make it output a short notice like this when it starts in an interactive mode:

     <program>  Copyright (C) <year>  <name of author>
     This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'.
     This is free software, and you are welcome to redistribute it under certain conditions; type `show c' for details.

The hypothetical commands `show w' and `show c' should show the appropriate parts of the General Public License. Of course, your program's commands might be different; for a GUI interface, you would use an “about box”.

You should also get your employer (if you work as a programmer) or school, if any, to sign a “copyright disclaimer” for the program, if necessary. For more information on this, and how to apply and follow the GNU GPL, see <https://www.gnu.org/licenses/>.

The GNU General Public License does not permit incorporating your program into proprietary programs. If your program is a subroutine library, you may consider it more useful to permit linking proprietary applications with the library. If this is what you want to do, use the GNU Lesser General Public License instead of this License. But first, please read <https://www.gnu.org/philosophy/why-not-lgpl.html>.
*/

#include <windhawk_utils.h>
#include <shcore.h>
#include <winstring.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwctype>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include <chrono>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>

namespace {
using namespace std::string_view_literals;
namespace Comp = winrt::Windows::UI::Composition;
namespace Hosting = winrt::Windows::UI::Xaml::Hosting;
using namespace winrt::Windows::Foundation;
using winrt::Windows::Foundation::Numerics::float2;
using winrt::Windows::Foundation::Numerics::float3;
using namespace winrt::Windows::UI::Xaml;
using winrt::Windows::UI::Xaml::Automation::AutomationProperties;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Controls::Primitives;
using winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs;
using winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs;
using namespace winrt::Windows::UI::Xaml::Media;
using winrt::Windows::Storage::Streams::IRandomAccessStream;
using Id = std::wstring;
using Folder = std::vector<Id>;

constexpr GUID kViewBuild{0xf0063490, 0x8704, 0x4ee4,
                          {0xaf, 0x8d, 0x32, 0x8e, 0xdf, 0xb4, 0x7b, 0xc5}};
constexpr GUID kBandBuild{0xbc84517f, 0x4650, 0x3e70,
                          {0x6d, 0xc8, 0xb7, 0x9b, 0x52, 0x45, 0x22, 0xfc}};
constexpr GUID kItemsRepeaterInterface{0x0bd894f2, 0xedfc, 0x5ddf,
                                       {0xa1, 0x66, 0x2d, 0xb1, 0x4b, 0xbf, 0xdf, 0x35}};
constexpr size_t kMaxMembers = 12;
constexpr size_t kMaxFolders = 32;
constexpr ULONGLONG kDwellMs = 170;

using GesturePoint = void(WINAPI*)(void*, Point);
using GestureEnd = void(WINAPI*)(void*);
using ButtonPointerPressed = void(WINAPI*)(void*, const void*);
using MoveGroup = void(WINAPI*)(const void*, const void*, unsigned);
using HandleClick = void(WINAPI*)(void* const*, const IInspectable&);
// MSVC LTCG in Taskbar.View.dll elides the unused ContextRequestedEventArgs&
// parameter at call sites of TaskListButtonHandlers::HandleContextRequested (0x7a01ac)
// and TaskbarResources::OnTaskListButtonContextRequested (0x2cc484), leaving garbage in
// RDX/R8. Forward it opaquely and NEVER dereference it.
using HandleContext = void(WINAPI*)(const UIElement&, const void*);
using ResourcesContext = void(WINAPI*)(void*, const UIElement&, const void*);
using FindModel = void*(WINAPI*)(void**, const UIElement&);
using GetString = void*(WINAPI*)(const void*, winrt::hstring*);
using GetIcon = void*(WINAPI*)(const void*, IRandomAccessStream*);
using GetFlag = bool(WINAPI*)(const void*);
using GetHost = void*(WINAPI*)(void*, void**);
using ReleaseHost = void(WINAPI*)(void*);
using BandSitePermitAutoHide = BOOL(WINAPI*)(void*);
using ViewCoordinatorShouldExpand = bool(WINAPI*)(void*, HWND, bool);
using ViewCoordinatorUpdateExpanded = void(WINAPI*)(void*, HWND, int);
using GetBadgeData = void*(WINAPI*)(const void*, void**);
using GetBadgeUint = uint32_t(WINAPI*)(void* const*);

GesturePoint g_startOriginal, g_updateOriginal;
GestureEnd g_endOriginal;
ButtonPointerPressed g_buttonPointerPressedOriginal;
MoveGroup g_moveGroupOriginal;
const void* g_dragMoveReturnAddress;
const Id* g_committingFolder;
HandleClick g_clickOriginal;
HandleContext g_contextOriginal;
ResourcesContext g_resourcesContextOriginal;
FindModel g_findModel;
GetString g_getId, g_getName;
GetIcon g_getIcon;
GetFlag g_isPinned, g_isRunning;
GetHost g_getHost;
ReleaseHost g_releaseHost;
BandSitePermitAutoHide g_bandSitePermitAutoHideOriginal;
ViewCoordinatorShouldExpand g_shouldTaskbarBeExpandedOriginal;
ViewCoordinatorUpdateExpanded g_updateIsExpanded;
void* g_viewCoordinator;
GetBadgeData g_getBadgeData;
GetBadgeUint g_getBadgeKind;
GetBadgeUint g_getBadgeNumber;
GetBadgeUint g_getBadgeGlyph;
const void* g_bandVtable;

using TaskbarFramePointerFn = int(WINAPI*)(void*, void*);
TaskbarFramePointerFn g_framePointerMovedOriginal;
TaskbarFramePointerFn g_framePointerExitedOriginal;

HWND g_tray;
std::atomic<DWORD> g_uiThread;
UINT g_refreshMessage;
UINT g_editorMessage;
UINT g_settingsMessage;
UINT_PTR g_timer;
std::atomic<bool> g_stopping;
HANDLE g_stopEvent;
HANDLE g_worker;
XamlRoot g_root{nullptr};

enum class IconStyle { Windows, Android, Custom };
struct FolderAppearance {
    Id name;
    IconStyle style{IconStyle::Android};
    Id path;
    bool operator==(const FolderAppearance&) const = default;
};
struct StoredFolder {
    unsigned number{};
    Folder members;
    FolderAppearance appearance;
};
std::vector<StoredFolder> g_folders;
unsigned g_nextFolderNumber{1};

struct Task {
    FrameworkElement element{nullptr};
    winrt::com_ptr<::IUnknown> model;
    Id id;
    bool running{};

    // Both offsets are tied to the verified Taskbar.View build below.
    const void* Implementation() const {
        return reinterpret_cast<const BYTE*>(model.get()) - 8;
    }
};

struct BadgeSummary {
    unsigned count{};
    bool hasDot{};
    bool operator==(const BadgeSummary&) const = default;
};

struct OverlayHost {
    Panel parent{nullptr};
    Canvas backCanvas{nullptr};
    Canvas frontCanvas{nullptr};
    winrt::weak_ref<FrameworkElement> mainRepeater;
    int64_t repeaterVisToken{0};
} g_overlay;

struct ModifiedTask {
    FrameworkElement element{nullptr};
    void* buttonUnknown{nullptr};
    Id id;
    bool isSpacer{};
    IInspectable oldOpacity{nullptr};
    Comp::Visual spacerContentVisual{nullptr};
    bool oldSpacerContentVisible{};
    ToolTip spacerTooltip{nullptr};
    IInspectable oldSpacerTooltip{nullptr};
    IInspectable oldSpacerTooltipContent{nullptr};
    bool createdSpacerTooltip{};
    winrt::event_token spacerEnteredToken{};
    winrt::event_token spacerExitedToken{};
    winrt::event_token spacerPressedToken{};
    winrt::event_token spacerReleasedToken{};
    winrt::event_token spacerCanceledToken{};
    winrt::event_token spacerCaptureLostToken{};
    bool isHidden{};
    IInspectable oldVisibility{nullptr};
    bool hasLeftMargin{};
    IInspectable oldMargin{nullptr};
    double originalMarginLeft{};
};

enum class FolderHeaderMode { CollapsedIcon, ExpandedIcon, CollapsedBar };
constexpr double kBarHeaderWidth = 14.0;

struct FolderWidget {
    unsigned folderNumber{};
    Folder members;
    Folder memberVisualOrder;
    Folder inlineIds;
    Folder gridIds;
    bool expanded{};
    FolderHeaderMode headerMode{FolderHeaderMode::CollapsedIcon};
    FolderAppearance appearance;

    Grid headerButton{nullptr};
    Border hoverPill{nullptr};
    ElementTheme lastHoverTheme{ElementTheme::Default};
    Border headerOutlineBorder{nullptr};
    Grid anchorHost{nullptr};
    FrameworkElement folderIcon{nullptr};
    FrameworkElement prevFolderIcon{nullptr};
    Border barAccentPill{nullptr};
    double folderIconSize{28.0};
    Border badgeBorder{nullptr};
    TextBlock badgeText{nullptr};
    BadgeSummary lastBadge;
    ElementTheme lastBadgeTheme{ElementTheme::Default};
    bool lastBadgeCompact{};
    bool badgeInitialized{};
    bool badgeFadingOut{};
    ULONGLONG folderIconTransitionEndTick{};
    bool missingIcons{};
    ULONGLONG lastIconRetryTick{};
    unsigned iconRetries{};
    bool pointerPressed{};

    Border capsuleBorder{nullptr};
    Border capsuleDivider{nullptr};
    Grid capsuleShapeHost{nullptr};
    Comp::ContainerVisual capsuleRootVisual{nullptr};
    Comp::ShapeVisual capsuleShapeVisual{nullptr};
    Comp::CompositionRoundedRectangleGeometry capRectGeom{nullptr};
    Comp::CompositionSpriteShape capRectShape{nullptr};
    Comp::CompositionColorBrush capFillBrush{nullptr};
    Comp::CompositionColorBrush capStrokeBrush{nullptr};
    Comp::SpriteVisual capsuleDividerVisual{nullptr};
    Comp::CompositionColorBrush capDivBrush{nullptr};
    Comp::CompositionPropertySet capProps{nullptr};
    std::vector<void*> capBoundMemberKeys;
    void* capBoundLeftNeighborKey{nullptr};
    bool capBoundHasLeftNeighbor{};
    bool capExpressionsActive{};
    bool capCollapseRightLimited{};
    void* headerBoundAnchorKey{nullptr};
    bool headerBoundActive{};
    bool headerMorphActive{};
    ElementTheme lastCapsuleTheme{ElementTheme::Default};

    winrt::event_token pointerEnteredToken{};
    winrt::event_token pointerExitedToken{};
    winrt::event_token pointerPressedToken{};
    winrt::event_token pointerReleasedToken{};
    winrt::event_token pointerCaptureLostToken{};
    winrt::event_token pointerCanceledToken{};
    winrt::event_token contextToken{};
    ToolTip tooltip{nullptr};
    Id lastFolderName;

    double slotWidth{44.0};
    double slotHeight{48.0};
    double slotGap{4.0};
    double headerWidth{44.0};
    double addedLeftMargin{0.0};
    double repeaterLeftInset{0.0};
    bool hasRepeaterLeftInset{};
    double lastHeaderLeft{-1e9};
    double lastHeaderTop{-1e9};

    winrt::weak_ref<FrameworkElement> leftNeighbor;
    bool leftNeighborValid{};
    bool anchoredToRepeaterStart{};
    ULONGLONG anchorLockUntilTick{};

    FrameworkElement primaryTaskElement{nullptr};
    Id primaryTaskId;
    bool primaryIsSpacer{};
    std::vector<FrameworkElement> inlineElements;
    std::vector<FrameworkElement> collapsingElements;
    std::vector<ModifiedTask> modifiedTasks;

    struct CollapseGhost {
        FrameworkElement element{nullptr};
        double startLeft{};
        double startRight{};
        double initScale{1.0};
        double initTx{0.0};
        double width{44.0};
        double height{48.0};
    };
    std::vector<CollapseGhost> collapseGhosts;
    FrameworkElement headerCollapseGhost{nullptr};
    ULONGLONG collapseHoldEndTick{};
    ULONGLONG collapseGhostEndTick{};
    ULONGLONG headerMorphEndTick{};
    ULONGLONG capsuleFadeOutEndTick{};
    double toggleMouseX{-1e9};
    bool toggleLeftFreeze{};

    bool collapsing{};
    bool hasExpandClips{};
    ULONGLONG collapsingStartTick{};
    ULONGLONG expandingHoldEndTick{};
    ULONGLONG expandingEndTick{};
    uint64_t animGeneration{};
    Comp::CompositionScopedBatch collapseBatch{nullptr};
    winrt::event_token collapseBatchToken{};
};
std::vector<FolderWidget> g_widgets;
std::unordered_set<unsigned> g_expandedFolders;
bool g_inApplyFolders{};
unsigned g_pendingOrderSyncFolder{0};
ULONGLONG g_pendingOrderSyncStartTick{0};
ULONGLONG g_pendingOrderSyncUntilTick{0};
unsigned g_dropLayoutSourceFolder{};
unsigned g_dropLayoutTargetFolder{};
ULONGLONG g_dropLayoutUntil{};

struct DockSettings {
    bool enableDockAnimation{true};
    int animationType{0};
    double maxScale{1.18};
    int effectRadius{100};
    double spacingFactor{0.50};
    int bounceDelay{350};
    double focusDuration{150.0};
    bool mirrorAnimation{false};
    bool disableVerticalBounce{false};
    bool taskbarLabelsMode{false};
    int excludeSystemButtonsMode{2};
    double lerpSpeed{60.0};
    bool disableBounce{false};
};
DockSettings g_dockSettings;

struct DockIconAnimState {
    double waveScale{1.0};
    double waveTranslateX{0.0};
};

struct DockIconInfo {
    winrt::weak_ref<FrameworkElement> element;
    void* key{nullptr};
    double originalCenterX{0.0};
    double elementWidth{0.0};
    DockIconAnimState state;
};

struct DockHostSignature {
    int count{-1};
    double width{-1.0};
    uint64_t orderHash{0};
};

struct DockContext {
    bool isInitialized{false};
    winrt::weak_ref<FrameworkElement> taskbarFrame;
    winrt::weak_ref<FrameworkElement> iconHost;
    std::vector<DockIconInfo> icons;
    DockHostSignature lastSig;
    std::chrono::steady_clock::time_point lastDirtyCheck{};
    ULONGLONG retryRefreshAfterTick{};
};

struct DockTransform {
    winrt::weak_ref<FrameworkElement> element;
    TransformGroup group{nullptr};
    IInspectable originalLocalTransform{nullptr};
};

struct DockEngineState {
    std::map<void*, DockContext> contexts;
    std::unordered_map<void*, DockTransform> transforms;
    winrt::event_token renderingToken{};
    bool isRenderingHooked{false};
    void* activeContextKey{nullptr};
    bool isMouseInside{false};
    bool isBouncing{false};
    bool dirty{false};
    double lastMouseX{-1.0};
    double intensity{0.0};
    std::chrono::steady_clock::time_point lastRenderTime{};
    std::chrono::steady_clock::time_point lastSignificantMoveTime{};
    std::chrono::steady_clock::time_point bounceStartTime{};
} g_dock;

struct DragTarget {
    Id id;
    unsigned folderNumber{};
    bool isFolder{};
    bool isExpandedFolderBox{};
    RECT area{};
    RECT initialArea{};
    FrameworkElement element{nullptr};
    Border background{nullptr};
};
struct DragShiftedMargin {
    unsigned folderNumber{};
    FrameworkElement leftNeighbor{nullptr};
    IInspectable leftNeighborOldMargin{nullptr};
    FrameworkElement firstInline{nullptr};
    IInspectable firstInlineExpandedMargin{nullptr};
};
struct DragMemberSlot {
    Id id;
    FrameworkElement element{nullptr};
    double left{};
    double width{};
};
struct DragFolderSnapshot {
    unsigned folderNumber{};
    double initialHeaderLeft{};
    double initialMembersMaxX{};
    double initialAnchorX{};
    FrameworkElement anchor{nullptr};
    std::vector<DragMemberSlot> members;
    std::vector<double> centers;
};
enum class DragOutlineMode { None, TargetPending, TargetArmed, FolderReorder, FolderEject };
struct Drag {
    void* source{};
    FrameworkElement draggedElement{nullptr};
    Id id;
    bool horizontal{true};
    double scale{1.0};
    POINT startCursor{};
    POINT pressCursor{};
    int initialSourceCenterX{};
    int initialSourceCenterY{};
    bool hasDragCenter{};
    double initialRepeaterX{};
    double overlayScreenX{};
    bool inwardEdgeIsStart{};
    unsigned sourceFolderNumber{};
    unsigned draggingCollapsedFolder{};
    double draggedFolderStartLeft{};
    double draggedFolderStartTop{};
    RECT sourceFolderRect{};
    RECT initialSourceFolderRect{};
    Border sourceFolderCapsule{nullptr};
    bool ejecting{};
    bool ejectingOnLeft{};
    std::vector<DragShiftedMargin> dragMargins;
    std::vector<DragFolderSnapshot> folderSnapshots;
    std::vector<DragTarget> targets;
    std::vector<FrameworkElement> previewElements;
    unsigned previewFolder{};
    size_t previewSlot{};
    double previewLocalDelta{};
    size_t insertionSlot{};
    Id candidate;
    ULONGLONG entered{};
    ULONGLONG released{};
    Border outline{nullptr};
    DragOutlineMode outlineMode{DragOutlineMode::None};
    IInspectable outlineBrush{nullptr};
    IInspectable outlineThickness{nullptr};
    IInspectable outlineBackground{nullptr};
    bool armed{};
    bool cancelled{};
};
Drag g_drag;

struct EditorFlyout {
    Flyout view{nullptr};
    Button saveButton{nullptr};
    winrt::event_token saveToken{};
    winrt::event_token closedToken{};
} g_editor;
struct FolderMenu {
    MenuFlyout view{nullptr};
    winrt::event_token closedToken{};
    std::vector<std::pair<MenuFlyoutItem, winrt::event_token>> clickHandlers;
} g_menu;
enum class Editor { Name, IconPath };
struct PendingEditor {
    winrt::weak_ref<FrameworkElement> anchor;
    unsigned number{};
    Editor type{};
} g_pendingEditor;

bool MatchBuild(HMODULE module, const GUID& guid) {
    if (!module) return false;
    const auto base = reinterpret_cast<const BYTE*>(module);
    const auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    const auto nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;
    const auto dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG];
    const auto entries = reinterpret_cast<const IMAGE_DEBUG_DIRECTORY*>(base + dir.VirtualAddress);
    for (size_t i = 0; dir.VirtualAddress && i < dir.Size / sizeof(*entries); ++i) {
        const auto& entry = entries[i];
        if (entry.Type != IMAGE_DEBUG_TYPE_CODEVIEW || entry.SizeOfData < 24 ||
            !entry.AddressOfRawData) continue;
        const auto data = base + entry.AddressOfRawData;
        return !memcmp(data, "RSDS", 4) && !memcmp(data + 4, &guid, sizeof(guid)) &&
               data[20] == 1 && data[21] == 0 && data[22] == 0 && data[23] == 0;
    }
    return false;
}

template <typename Function>
Function VerifiedAddress(HMODULE module, size_t rva, std::string_view prefix) {
    auto code = reinterpret_cast<const char*>(module) + rva;
    return memcmp(code, prefix.data(), prefix.size()) == 0
               ? reinterpret_cast<Function>(const_cast<char*>(code)) : nullptr;
}

bool ValidId(std::wstring_view id) {
    return !id.empty() && id.size() <= 256 &&
           id.find_first_of(L"\t\r\n") == std::wstring_view::npos;
}

auto FindFolder(std::vector<StoredFolder>& folders, const Id& id) {
    return std::ranges::find_if(folders, [&](const StoredFolder& folder) {
        return std::ranges::find(folder.members, id) != folder.members.end();
    });
}

std::wstring_view TakeField(std::wstring_view& remaining, wchar_t delimiter) {
    const auto index = remaining.find(delimiter);
    const auto field = remaining.substr(0, index);
    remaining.remove_prefix(index == remaining.npos ? remaining.size() : index + 1);
    return field;
}

bool ValidText(std::wstring_view value, size_t limit) {
    return value.size() <= limit &&
           std::ranges::none_of(value, [](wchar_t character) { return character < L' '; });
}

unsigned ParseNumber(std::wstring_view text) {
    if (text.empty() || text.size() > 9) return 0;
    unsigned number = 0;
    for (wchar_t ch : text) {
        if (ch < L'0' || ch > L'9') return 0;
        number = number * 10 + (ch - L'0');
    }
    return number;
}

IconStyle ParseIconStyle(std::wstring_view value) {
    if (value == L"windows") return IconStyle::Windows;
    if (value == L"custom") return IconStyle::Custom;
    return IconStyle::Android;
}

std::wstring_view IconStyleName(IconStyle style) {
    switch (style) {
        case IconStyle::Windows: return L"windows";
        case IconStyle::Custom: return L"custom";
        default: return L"android";
    }
}

Id FolderName(const StoredFolder& folder) {
    if (!folder.appearance.name.empty()) return folder.appearance.name;
    return L"資料夾 " + std::to_wstring(folder.number);
}

bool SaveFolders(std::vector<StoredFolder> folders, unsigned next = g_nextFolderNumber) {
    std::wstring storage = std::to_wstring(next) + L'\n';
    for (const auto& folder : folders) {
        storage += std::to_wstring(folder.number) + L'\t';
        storage += IconStyleName(folder.appearance.style);
        storage += L'\t';
        storage += folder.appearance.name;
        storage += L'\t';
        storage += folder.appearance.path;
        for (const auto& member : folder.members) storage += L'\t' + member;
        storage += L'\n';
    }
    if (!Wh_SetStringValue(L"folderStateV2", storage.c_str())) return false;
    g_folders = std::move(folders);
    g_nextFolderNumber = next;
    return true;
}

bool g_legacyFoldersLoaded;
void LoadFolders() {
    std::wstring storage(140000, L'\0');
    auto length = Wh_GetStringValue(L"folderStateV2", storage.data(), storage.size());
    const bool legacy = length == 0;
    if (legacy) length = Wh_GetStringValue(L"folders", storage.data(), storage.size());
    std::wstring_view remaining(storage.data(), length);

    FolderAppearance legacyAppearance;
    if (legacy) {
        const auto style = WindhawkUtils::StringSetting::make(L"iconStyle");
        if (style.get() && *style.get()) legacyAppearance.style = ParseIconStyle(style.get());
        const auto path = WindhawkUtils::StringSetting::make(L"customIconPath");
        if (path.get() && ValidText(path.get(), 1024)) legacyAppearance.path = path.get();
    } else {
        g_nextFolderNumber = std::max(1u, ParseNumber(TakeField(remaining, L'\n')));
    }

    while (!remaining.empty() && g_folders.size() < kMaxFolders) {
        auto line = TakeField(remaining, L'\n');
        StoredFolder folder;
        if (legacy) {
            folder.number = g_nextFolderNumber;
            folder.appearance = legacyAppearance;
        } else {
            folder.number = ParseNumber(TakeField(line, L'\t'));
            if (!folder.number || folder.number >= 999999999 ||
                std::ranges::find(g_folders, folder.number, &StoredFolder::number) != g_folders.end()) continue;
            folder.appearance.style = ParseIconStyle(TakeField(line, L'\t'));
            const auto name = TakeField(line, L'\t');
            const auto path = TakeField(line, L'\t');
            if (ValidText(name, 64)) folder.appearance.name = name;
            if (ValidText(path, 1024)) folder.appearance.path = path;
        }
        while (!line.empty() && folder.members.size() < kMaxMembers) {
            Id id(TakeField(line, L'\t'));
            if (ValidId(id) && std::ranges::find(folder.members, id) == folder.members.end() &&
                FindFolder(g_folders, id) == g_folders.end()) {
                folder.members.push_back(std::move(id));
            }
        }
        if (folder.members.size() < 2) continue;
        g_nextFolderNumber = std::max(g_nextFolderNumber, folder.number + 1);
        g_folders.push_back(std::move(folder));
    }
    g_legacyFoldersLoaded = legacy && !g_folders.empty();
}

bool CanMerge(const Id& source, const Id& target) {
    if (source == target) return false;
    const auto from = FindFolder(g_folders, source);
    const auto to = FindFolder(g_folders, target);
    if (from != g_folders.end() && from == to) return false;
    if (from == g_folders.end() && to == g_folders.end()) {
        return g_folders.size() < kMaxFolders && g_nextFolderNumber < 999999999;
    }
    const auto sourceCount = from == g_folders.end() ? 1 : from->members.size();
    const auto targetCount = to == g_folders.end() ? 1 : to->members.size();
    return sourceCount + targetCount <= kMaxMembers;
}

struct MemberState {
    Id id;
    bool running{};
};
struct InlinePartition {
    Folder inlineIds;
    Folder gridIds;
};

InlinePartition PartitionFolderMembers(const std::vector<MemberState>& present, bool expanded) {
    InlinePartition result;
    for (const auto& item : present) {
        if (item.running || expanded) {
            result.inlineIds.push_back(item.id);
        } else {
            result.gridIds.push_back(item.id);
        }
    }
    return result;
}

double ResolveStationaryFolderLeft(double repeaterLeft, bool hasPrevVisible, double prevRight, double gap) {
    return hasPrevVisible ? (prevRight + gap) : repeaterLeft;
}

struct VisualBoundsX {
    double left{};
    double right{};
};

bool ResolveVisualLeftNeighbor(const std::vector<VisualBoundsX>& nonWidgetBounds,
                               double expectedSlotLeft, double& outRight) {
    bool found = false;
    double bestRight = -1e18;
    for (const auto& b : nonWidgetBounds) {
        if (b.left >= expectedSlotLeft - 2.0) continue;
        if (!found || b.right > bestRight) {
            bestRight = b.right;
            found = true;
        }
    }
    if (found) outRight = bestRight;
    return found;
}

double DockCalculateScale(double distance, double radius, double maxScale, int animationType) {
    if (radius <= 0.0 || distance > radius) return 1.0;
    const double t = distance / radius;
    double factor = 0.0;
    switch (animationType) {
        case 1:  // Linear
            factor = 1.0 - t;
            break;
        case 2:  // Exponential
            factor = std::pow(1.0 - t, 3.0);
            break;
        case 0:  // Cosine
        default:
            factor = (std::cos(t * 3.14159265358979323846) + 1.0) * 0.5;
            break;
    }
    if (factor < 0.0) factor = 0.0;
    return (maxScale - 1.0) * factor + 1.0;
}

struct DockWaveResult {
    std::vector<double> scales;
    std::vector<double> shifts;
    size_t closestIndex{static_cast<size_t>(-1)};
    double minDistance{};
};

DockWaveResult DockComputeWaveTargets(const std::vector<double>& anchorXs,
                                      const std::vector<double>& widths,
                                      double mouseX, double radius, double maxScale,
                                      double spacingFactor, int animationType, bool labelsMode,
                                      size_t pinnedAnchorIndex = static_cast<size_t>(-1)) {
    const size_t n = anchorXs.size();
    DockWaveResult res;
    res.scales.resize(n, 1.0);
    res.shifts.resize(n, 0.0);
    res.minDistance = radius + 1.0;
    std::vector<double> extraWidths(n, 0.0);
    double totalExpansion = 0.0;
    for (size_t i = 0; i < n; ++i) {
        double dist = 0.0;
        if (labelsMode) {
            const double startX = anchorXs[i];
            const double endX = startX + widths[i];
            if (mouseX < startX) dist = startX - mouseX;
            else if (mouseX > endX) dist = mouseX - endX;
        } else {
            dist = std::abs(mouseX - anchorXs[i]);
        }
        res.scales[i] = DockCalculateScale(dist, radius, maxScale, animationType);
        extraWidths[i] = (res.scales[i] - 1.0) * widths[i] * spacingFactor;
        totalExpansion += extraWidths[i];
        if (dist < res.minDistance) {
            res.minDistance = dist;
            res.closestIndex = i;
        }
    }
    double centerOffset = totalExpansion * 0.5;
    if (pinnedAnchorIndex < n) {
        double beforePinned = 0.0;
        for (size_t i = 0; i < pinnedAnchorIndex; ++i) beforePinned += extraWidths[i];
        centerOffset = beforePinned + extraWidths[pinnedAnchorIndex] * 0.5;
    }
    double cumulativeShift = 0.0;
    for (size_t i = 0; i < n; ++i) {
        const double selfShift = extraWidths[i] * 0.5;
        res.shifts[i] = cumulativeShift + selfShift - centerOffset;
        cumulativeShift += extraWidths[i];
    }
    return res;
}

double ResolveMinimumSlotGap(const std::vector<double>& sortedXs, double slotWidth, double fallbackGap) {
    bool found = false;
    double minGap = fallbackGap;
    for (size_t i = 1; i < sortedXs.size(); ++i) {
        const double raw = sortedXs[i] - (sortedXs[i - 1] + slotWidth);
        if (raw >= -1.0 && raw <= 12.0) {
            const double g = raw < 0.25 ? 0.0 : raw;
            if (!found || g < minGap) {
                minGap = g;
                found = true;
            }
        }
    }
    return found ? minGap : fallbackGap;
}

enum class ToggleAction {
    Expand,
    CollapseImmediate,
    CollapseFromMidExpand,
    CollapseFromRest,
    ResumeFromCollapse
};

ToggleAction ClassifyToggleAction(bool expanded, bool collapsing,
                                  bool inExpandHold, bool inExpandSlide) {
    if (collapsing) return ToggleAction::ResumeFromCollapse;
    if (!expanded) return ToggleAction::Expand;
    if (inExpandHold) return ToggleAction::CollapseImmediate;
    if (inExpandSlide) return ToggleAction::CollapseFromMidExpand;
    return ToggleAction::CollapseFromRest;
}

bool RemoveMemberFromStoredFolders(std::vector<StoredFolder>& folders,
                                   const Id& memberId,
                                   unsigned folderNumber,
                                   bool& outDissolved) {
    outDissolved = false;
    auto it = std::ranges::find(folders, folderNumber, &StoredFolder::number);
    if (it == folders.end()) return false;
    const auto erased = std::erase(it->members, memberId);
    if (!erased) return false;
    if (it->members.size() < 2) {
        folders.erase(it);
        outDissolved = true;
    }
    return true;
}

bool CanMoveMemberBetweenStoredFolders(const std::vector<StoredFolder>& folders,
                                       const Id& memberId,
                                       unsigned sourceFolderNumber,
                                       unsigned targetFolderNumber,
                                       size_t maxMembers) {
    if (!sourceFolderNumber || !targetFolderNumber || sourceFolderNumber == targetFolderNumber) return false;
    auto src = std::ranges::find(folders, sourceFolderNumber, &StoredFolder::number);
    auto dst = std::ranges::find(folders, targetFolderNumber, &StoredFolder::number);
    if (src == folders.end() || dst == folders.end()) return false;
    if (std::ranges::find(src->members, memberId) == src->members.end()) return false;
    if (std::ranges::find(dst->members, memberId) != dst->members.end()) return false;
    return dst->members.size() < maxMembers;
}

bool ReorderStoredFolderMembers(std::vector<StoredFolder>& folders,
                                unsigned folderNumber,
                                const Folder& visibleVisualOrder) {
    auto it = std::ranges::find(folders, folderNumber, &StoredFolder::number);
    if (it == folders.end() || visibleVisualOrder.size() < 2) return false;
    Folder orderedVisible;
    for (const auto& id : visibleVisualOrder) {
        if (std::ranges::find(it->members, id) != it->members.end() &&
            std::ranges::find(orderedVisible, id) == orderedVisible.end()) {
            orderedVisible.push_back(id);
        }
    }
    if (orderedVisible.size() < 2) return false;
    std::vector<size_t> visibleIndices;
    visibleIndices.reserve(orderedVisible.size());
    for (size_t i = 0; i < it->members.size(); ++i) {
        if (std::ranges::find(orderedVisible, it->members[i]) != orderedVisible.end()) {
            visibleIndices.push_back(i);
        }
    }
    if (visibleIndices.size() != orderedVisible.size()) return false;
    Folder updated = it->members;
    for (size_t k = 0; k < visibleIndices.size(); ++k) {
        updated[visibleIndices[k]] = orderedVisible[k];
    }
    if (updated == it->members) return false;
    it->members = std::move(updated);
    return true;
}

bool IsAxisOutsideBounds(int left, int top, int right, int bottom,
                         int ptX, int ptY, bool horizontal, int slop) {
    if (horizontal) return ptX < left - slop || ptX > right + slop;
    return ptY < top - slop || ptY > bottom + slop;
}

struct CapsuleBoxMetrics {
    double left{};
    double top{};
    double width{};
    double height{};
    double dividerOffset{};
    bool showDivider{};
};

CapsuleBoxMetrics ComputeCapsuleBoxMetrics(double minX, double minY,
                                           double maxX, double maxY,
                                           double dividerX) {
    CapsuleBoxMetrics m;
    m.left = minX + 1.0;
    m.top = minY + 3.0;
    m.width = (std::max)(1.0, (maxX - minX) - 2.0);
    m.height = (std::max)(1.0, (maxY - minY) - 6.0);
    m.dividerOffset = dividerX - m.left - 1.0;
    m.showDivider = m.dividerOffset > 6.0 && m.dividerOffset < m.width - 8.0;
    return m;
}

// [PURE_DRAG_LOGIC_BEGIN]

bool FolderTaskChangesComplete(bool wantSpacer, size_t spacerCount,
                               size_t expectedHiddenCount, size_t hiddenCount) {
    return spacerCount == static_cast<size_t>(wantSpacer) && hiddenCount == expectedHiddenCount;
}
bool IsDragCenterEjecting(int axisStart, int axisEnd, int center,
                         int endPullIn, int startPullIn) {
    return center > axisEnd - endPullIn || center < axisStart + startPullIn;
}

bool IsPointerEjectingInward(int crossStart, int crossEnd, int press, int pointer,
                             bool inwardEdgeIsStart, int edgeInset, int minTravel) {
    if (inwardEdgeIsStart) return pointer <= crossStart + edgeInset && press - pointer >= minTravel;
    return pointer >= crossEnd - edgeInset && pointer - press >= minTravel;
}

size_t FindFolderInsertionSlot(const std::vector<double>& centers, double dragCenter,
                               double step, size_t previousSlot) {
    if (previousSlot > centers.size()) {
        return static_cast<size_t>(std::upper_bound(centers.begin(), centers.end(), dragCenter) - centers.begin());
    }
    // Keep the gap while the pointer stays between its two visible neighbors.
    // Members after the gap have already moved a slot to the right.
    while (previousSlot > 0 && dragCenter < centers[previousSlot - 1]) --previousSlot;
    while (previousSlot < centers.size() && dragCenter >= centers[previousSlot] + step) ++previousSlot;
    return previousSlot;
}

double ResolveInsertionAnchorShift(double repeaterShift, bool sourceStartsBefore, double step) {
    return repeaterShift - (sourceStartsBefore ? step : 0.0);
}

double FolderPreviewMemberLeft(double initialLeft, double folderDelta, double step,
                               size_t memberIndex, size_t insertionSlot) {
    return initialLeft + folderDelta + (memberIndex >= insertionSlot ? step : 0.0);
}

struct FolderDropPosition {
    std::wstring before;
    std::wstring after;
};

FolderDropPosition FolderInsertionPosition(const std::vector<std::wstring>& visible, size_t slot) {
    slot = (std::min)(slot, visible.size());
    return {slot < visible.size() ? visible[slot] : std::wstring{},
            slot > 0 ? visible[slot - 1] : std::wstring{}};
}

void InsertFolderMember(std::vector<std::wstring>& members, const std::wstring& id,
                        const std::vector<std::wstring>& visible, size_t slot) {
    std::vector<std::wstring> present;
    size_t presentSlot = 0;
    for (size_t i = 0; i < visible.size(); ++i) {
        if (std::ranges::find(members, visible[i]) == members.end() ||
            std::ranges::find(present, visible[i]) != present.end()) continue;
        present.push_back(visible[i]);
        if (i < slot) ++presentSlot;
    }
    // Update the order of the visible entries while keeping unavailable entries in place.
    size_t next = 0;
    for (auto& member : members) {
        if (std::ranges::find(present, member) != present.end()) member = present[next++];
    }
    const auto position = FolderInsertionPosition(present, presentSlot);
    auto insertAt = std::ranges::find(members, position.before);
    if (insertAt == members.end() && !position.after.empty()) {
        const auto after = std::ranges::find(members, position.after);
        if (after != members.end()) insertAt = after + 1;
    }
    members.insert(insertAt, id);
}

double ExpandSlideWithinSlot(double memberLeft, double occupiedRight, double desiredSlide) {
    return std::clamp(memberLeft - occupiedRight, 0.0, desiredSlide);
}

double CapsuleSpan(double headerLeft, double headerWidth, double membersRight) {
    return (std::max)(headerWidth, membersRight - headerLeft);
}

bool HitCollapsedMidpointJoinZone(int initLeft, int initTop, int initRight, int initBottom,
                                  int dragCenterX, int dragCenterY,
                                  int initialSourceCenterX, int initialSourceCenterY,
                                  bool horizontal, int stepPx, int crossPadPx, int extraHystPx) {
    const int crossStart = horizontal ? initTop : initLeft;
    const int crossEnd = horizontal ? initBottom : initRight;
    const int dragCross = horizontal ? dragCenterY : dragCenterX;
    if (dragCross < crossStart - crossPadPx || dragCross > crossEnd + crossPadPx) return false;

    const int axisStart = horizontal ? initLeft : initTop;
    const int axisEnd = horizontal ? initRight : initBottom;
    const int slotSize = axisEnd - axisStart;
    const int effectiveStep = stepPx > 0 ? stepPx : slotSize;
    if (effectiveStep < 8) return false;

    const double targetInitCenter = 0.5 * static_cast<double>(axisStart + axisEnd);
    const int sourceAxis = horizontal ? initialSourceCenterX : initialSourceCenterY;
    const bool startedOnRight = static_cast<double>(sourceAxis) > targetInitCenter;
    const double midpointAxis = targetInitCenter +
                                (startedOnRight ? 0.5 : -0.5) * static_cast<double>(effectiveStep);
    const double halfWidth = static_cast<double>(effectiveStep) * 0.22 + static_cast<double>(extraHystPx);
    const double dragAxis = static_cast<double>(horizontal ? dragCenterX : dragCenterY);
    return std::abs(dragAxis - midpointAxis) <= halfWidth;
}

struct SimSlot {
    std::wstring id;
    int listIdx{};
};

void ApplySimMove(std::vector<SimSlot>& slots, const std::wstring& id, int targetListIdx) {
    auto it = std::ranges::find(slots, id, &SimSlot::id);
    if (it == slots.end()) return;
    const int fromIdx = it->listIdx;
    if (fromIdx == targetListIdx) return;
    if (fromIdx < targetListIdx) {
        for (auto& s : slots) {
            if (s.listIdx > fromIdx && s.listIdx <= targetListIdx) --s.listIdx;
        }
    } else {
        for (auto& s : slots) {
            if (s.listIdx >= targetListIdx && s.listIdx < fromIdx) ++s.listIdx;
        }
    }
    it->listIdx = targetListIdx;
}

bool PlanEjectPlacementMove(const std::vector<SimSlot>& slots,
                            const std::vector<std::wstring>& remainingMembers,
                            const std::wstring& ejectedId, bool ejectOnLeft,
                            int& outTargetListIdx) {
    int minIdx = (std::numeric_limits<int>::max)();
    int maxIdx = -1;
    for (const auto& m : remainingMembers) {
        auto it = std::ranges::find(slots, m, &SimSlot::id);
        if (it == slots.end() || it->listIdx < 0) continue;
        if (it->listIdx < minIdx) minIdx = it->listIdx;
        if (it->listIdx > maxIdx) maxIdx = it->listIdx;
    }
    if (maxIdx < 0 || minIdx > maxIdx) return false;
    auto ejIt = std::ranges::find(slots, ejectedId, &SimSlot::id);
    if (ejIt == slots.end() || ejIt->listIdx < 0) return false;
    if (ejectOnLeft) {
        if (ejIt->listIdx >= minIdx) {
            outTargetListIdx = minIdx;
            return true;
        }
        return false;
    }
    if (ejIt->listIdx <= maxIdx) {
        outTargetListIdx = maxIdx;
        return true;
    }
    return false;
}

// Given the live list index of a folder's contiguous tail and the live list index of its next
// member, computes the MoveGroup destination index so all members sit contiguously after the anchor.
bool NextContiguousGatherStep(int tailRep, int tailListIdx, int memberRep,
                              int& outMoveToListIdx, int& outNextTailRep, int& outNextTailListIdx) {
    if (memberRep < 0 || tailRep < 0 || tailListIdx < 0) return false;
    if (memberRep == tailRep + 1) {
        outNextTailRep = tailRep + 1;
        outNextTailListIdx = tailListIdx + 1;
        return false;
    }
    if (memberRep < tailRep) {
        outMoveToListIdx = tailListIdx;
        outNextTailRep = tailRep;
        outNextTailListIdx = tailListIdx;
        return true;
    }
    outNextTailRep = tailRep + 1;
    outNextTailListIdx = tailListIdx + 1;
    outMoveToListIdx = outNextTailListIdx;
    return true;
}

struct PlannedGatherMove {
    std::wstring id;
    int targetListIdx{};
};

std::vector<PlannedGatherMove> PlanContiguousFolderGatherMoves(
    std::vector<SimSlot>& slots,
    const std::vector<std::wstring>& folderMembers,
    const std::vector<std::wstring>& existingWidgetMembers,
    bool isCollapsedSpacer,
    const std::wstring& spacerId,
    const std::vector<std::wstring>& spacerVisualOrder,
    const std::wstring& movedId) {
    std::vector<PlannedGatherMove> moves;
    auto idxOf = [&](const std::wstring& id) -> int {
        auto it = std::ranges::find(slots, id, &SimSlot::id);
        return it != slots.end() ? it->listIdx : -1;
    };
    struct Present {
        std::wstring id;
        int listIdx{-1};
        bool existed{};
    };
    std::vector<Present> present;
    present.reserve(folderMembers.size());
    for (const auto& m : folderMembers) {
        const int li = idxOf(m);
        if (li < 0) continue;
        const bool ex = std::ranges::find(existingWidgetMembers, m) != existingWidgetMembers.end();
        present.push_back({m, li, ex});
    }
    if (present.size() < 2) return moves;

    std::stable_sort(present.begin(), present.end(),
                     [](const Present& a, const Present& b) { return a.listIdx < b.listIdx; });
    const bool alreadyContiguous =
        (present.back().listIdx - present.front().listIdx + 1 == static_cast<int>(present.size()));

    std::wstring anchorId;
    std::vector<std::wstring> gatherOrder;
    if (isCollapsedSpacer && !spacerId.empty() && idxOf(spacerId) >= 0) {
        if (alreadyContiguous && present.front().id == spacerId) return moves;
        anchorId = spacerId;
        const auto& orderSrc = (!spacerVisualOrder.empty() &&
                                spacerVisualOrder.size() == folderMembers.size())
                                   ? spacerVisualOrder
                                   : folderMembers;
        auto appendById = [&](const std::wstring& id) {
            if (id == anchorId || idxOf(id) < 0) return;
            if (std::ranges::find(gatherOrder, id) == gatherOrder.end()) {
                gatherOrder.push_back(id);
            }
        };
        for (const auto& id : orderSrc) appendById(id);
        for (const auto& pm : present) appendById(pm.id);
    } else {
        // Expanded / CollapsedBar / brand-new folder: if all members are ALREADY contiguous,
        // preserve the user's exact drop or reorder slot with zero extra MoveGroup calls.
        if (alreadyContiguous) return moves;

        size_t anchorIdx = 0;
        if (existingWidgetMembers.empty()) {
            for (size_t i = 0; i < present.size(); ++i) {
                if (present[i].id != movedId) {
                    anchorIdx = i;
                    break;
                }
            }
        } else {
            for (size_t i = 0; i < present.size(); ++i) {
                if (present[i].existed) {
                    anchorIdx = i;
                    break;
                }
            }
        }
        anchorId = present[anchorIdx].id;
        for (size_t i = 0; i < present.size(); ++i) {
            if (i == anchorIdx) continue;
            gatherOrder.push_back(present[i].id);
        }
    }

    int tailListIdx = idxOf(anchorId);
    if (tailListIdx < 0) return moves;
    for (const auto& memId : gatherOrder) {
        const int memListIdx = idxOf(memId);
        int moveToListIdx = -1;
        int nextTailRep = tailListIdx;
        int nextTailListIdx = tailListIdx;
        const bool needMove = NextContiguousGatherStep(tailListIdx, tailListIdx, memListIdx,
                                                       moveToListIdx, nextTailRep, nextTailListIdx);
        if (needMove && moveToListIdx >= 0) {
            ApplySimMove(slots, memId, moveToListIdx);
            moves.push_back({memId, moveToListIdx});
        }
        tailListIdx = nextTailListIdx;
    }
    return moves;
}

struct VisSlot {
    std::wstring id;
    int listIdx{};
    bool visible{};
    unsigned folderNumber{};
};

template <typename Slot>
int ResolveFolderInsertionIndex(const std::vector<Slot>& slots, const std::wstring& movedId,
                                const FolderDropPosition& position) {
    const auto moved = std::ranges::find(slots, movedId, &Slot::id);
    if (moved == slots.end()) return -1;
    const auto before = std::ranges::find(slots, position.before, &Slot::id);
    const auto after = std::ranges::find(slots, position.after, &Slot::id);
    if (before != slots.end()) return before->listIdx - (moved->listIdx < before->listIdx);
    if (after != slots.end()) return after->listIdx + (moved->listIdx > after->listIdx);
    return -1;
}

// Windows 11 TaskListDragOperation::GetDropPlaceholder (0x79a9e0) computes the destination
// directly in dense model-index space (0..N-1), NOT visible-slot space. However, hidden
// Visibility::Collapsed folder members still get 0px arranged rects at the folder's seam,
// so Windows can land `rawListIndex` strictly inside a foreign folder's hidden gap, on the
// wrong side of a folder we just ejected from, or just past a dragged collapsed spacer's own
// hidden tail. Keep normal dense indices untouched and only snap those hidden-seam edge cases.
int ResolveDropListIndex(const std::vector<VisSlot>& beforeSlots,
                         const std::wstring& movedId,
                         int rawListIndex,
                         unsigned movedFolderNumber,
                         bool isDraggingCollapsedSpacer,
                         unsigned ejectedFromFolder,
                         bool ejectOnLeft) {
    std::vector<VisSlot> sorted = beforeSlots;
    std::stable_sort(sorted.begin(), sorted.end(),
                     [](const VisSlot& a, const VisSlot& b) { return a.listIdx < b.listIdx; });
    int origIdx = -1;
    std::vector<VisSlot> rem;
    rem.reserve(sorted.size());
    for (size_t i = 0; i < sorted.size(); ++i) {
        if (sorted[i].id == movedId) {
            origIdx = static_cast<int>(i);
            continue;
        }
        rem.push_back(sorted[i]);
    }
    int ins = std::clamp(rawListIndex, 0, static_cast<int>(rem.size()));

    // 1. If dragging a collapsed folder spacer and Windows only crossed its own hidden tail
    //    (0px seam right after the spacer), retreat to origIdx to avoid a pointless self-swap.
    if (isDraggingCollapsedSpacer && movedFolderNumber != 0 &&
        ins > 0 && rem[static_cast<size_t>(ins - 1)].folderNumber == movedFolderNumber &&
        !rem[static_cast<size_t>(ins - 1)].visible) {
        int k = ins;
        while (k > 0 && rem[static_cast<size_t>(k - 1)].folderNumber == movedFolderNumber &&
               !rem[static_cast<size_t>(k - 1)].visible) {
            --k;
        }
        if (origIdx >= 0 && origIdx == k) {
            ins = k;
        }
    }

    // 2. If we just ejected movedId out of a folder (e.g. CollapsedBar with hidden siblings),
    //    snap any drop that landed inside or on the wrong seam of that folder straight to the
    //    intended eject side in one single native MoveGroup.
    if (ejectedFromFolder != 0) {
        int minF = static_cast<int>(rem.size());
        int maxF = -1;
        for (size_t i = 0; i < rem.size(); ++i) {
            if (rem[i].folderNumber == ejectedFromFolder) {
                const int idx = static_cast<int>(i);
                if (idx < minF) minF = idx;
                if (idx > maxF) maxF = idx;
            }
        }
        if (maxF >= minF) {
            if (ejectOnLeft && ins > minF && ins <= maxF + 1) {
                ins = minF;
            } else if (!ejectOnLeft && ins >= minF && ins <= maxF) {
                ins = maxF + 1;
            }
        }
    }

    // 3. Never split a foreign folder at a hidden Visibility::Collapsed 0px seam.
    if (ins > 0 && ins < static_cast<int>(rem.size())) {
        const unsigned fL = rem[static_cast<size_t>(ins - 1)].folderNumber;
        const unsigned fR = rem[static_cast<size_t>(ins)].folderNumber;
        if (fL != 0 && fL == fR && fL != movedFolderNumber) {
            const bool leftVis = rem[static_cast<size_t>(ins - 1)].visible;
            const bool rightVis = rem[static_cast<size_t>(ins)].visible;
            if (!rightVis && leftVis) {
                while (ins < static_cast<int>(rem.size()) &&
                       rem[static_cast<size_t>(ins)].folderNumber == fL &&
                       !rem[static_cast<size_t>(ins)].visible) {
                    ++ins;
                }
            } else if (!leftVis && rightVis) {
                while (ins > 0 &&
                       rem[static_cast<size_t>(ins - 1)].folderNumber == fL &&
                       !rem[static_cast<size_t>(ins - 1)].visible) {
                    --ins;
                }
            } else if (!leftVis && !rightVis) {
                bool visOnLeft = false;
                for (int k = ins - 1; k >= 0 && rem[static_cast<size_t>(k)].folderNumber == fL; --k) {
                    if (rem[static_cast<size_t>(k)].visible) { visOnLeft = true; break; }
                }
                if (visOnLeft) {
                    while (ins < static_cast<int>(rem.size()) &&
                           rem[static_cast<size_t>(ins)].folderNumber == fL &&
                           !rem[static_cast<size_t>(ins)].visible) {
                        ++ins;
                    }
                } else {
                    while (ins > 0 &&
                           rem[static_cast<size_t>(ins - 1)].folderNumber == fL &&
                           !rem[static_cast<size_t>(ins - 1)].visible) {
                        --ins;
                    }
                }
            }
        }
    }
    return ins;
}

struct RawRepEntry {
    std::wstring id;
    int repIdx{-1};
    bool visible{};
    unsigned folderNumber{};
};

void AssignDenseListIndices(const std::vector<RawRepEntry>& raw,
                            std::vector<SimSlot>& outSim,
                            std::vector<VisSlot>& outVis) {
    outSim.clear();
    outVis.clear();
    std::vector<const RawRepEntry*> valid;
    valid.reserve(raw.size());
    for (const auto& e : raw) {
        if (e.repIdx >= 0 && !e.id.empty()) {
            valid.push_back(&e);
        }
    }
    std::stable_sort(valid.begin(), valid.end(),
                     [](const RawRepEntry* a, const RawRepEntry* b) { return a->repIdx < b->repIdx; });
    outSim.reserve(valid.size());
    outVis.reserve(valid.size());
    for (size_t i = 0; i < valid.size(); ++i) {
        const int li = static_cast<int>(i);
        outSim.push_back({valid[i]->id, li});
        outVis.push_back({valid[i]->id, li, valid[i]->visible, valid[i]->folderNumber});
    }
}

void ComputeClampedLocalGrabOffset(double localPressX, double localPressY,
                                   double width, double height,
                                   double& outLocalDx, double& outLocalDy) {
    const double halfW = (std::max)(4.0, width * 0.5);
    const double halfH = (std::max)(4.0, height * 0.5);
    outLocalDx = std::clamp(localPressX - width * 0.5, -halfW, halfW);
    outLocalDy = std::clamp(localPressY - height * 0.5, -halfH, halfH);
}

struct AdjustedDragStart {
    float x{};
    float y{};
    bool applied{};
};

AdjustedDragStart ComputeAdjustedDragStartPoint(double curCenterX, double curCenterY,
                                                double localDx, double localDy,
                                                float rawStartX, float rawStartY,
                                                double maxCorrectionDip = 64.0) {
    const double adjX = curCenterX + localDx;
    const double adjY = curCenterY + localDy;
    if (std::abs(static_cast<double>(rawStartX) - adjX) > maxCorrectionDip ||
        std::abs(static_cast<double>(rawStartY) - adjY) > maxCorrectionDip) {
        return {rawStartX, rawStartY, false};
    }
    return {static_cast<float>(adjX), static_cast<float>(adjY), true};
}

struct AutoHideGuardState {
    bool dragging{};
    bool folderMenuOpen{};
    bool folderEditorOpen{};
    bool folderAnimating{};
    bool activeTaskbarPopup{};
    bool fgIsNormalApp{};
    bool sawPopupSinceContext{};
    uint64_t nowTick{};
    uint64_t contextRequestTick{};
    uint64_t contextGraceUntilTick{};
};

bool ShouldHoldTaskbarAutoHide(const AutoHideGuardState& s,
                               bool& outClearContextTracking) {
    outClearContextTracking = false;
    if (s.dragging || s.folderMenuOpen || s.folderEditorOpen || s.folderAnimating) {
        return true;
    }
    if (s.activeTaskbarPopup) {
        return true;
    }
    // Once a right-click Jump List / context menu has opened and subsequently closed,
    // release the auto-hide hold immediately instead of waiting out the async grace window.
    if (s.sawPopupSinceContext) {
        outClearContextTracking = true;
        return false;
    }
    if (s.nowTick < s.contextGraceUntilTick) {
        if (s.fgIsNormalApp && s.nowTick >= s.contextRequestTick + 220) {
            outClearContextTracking = true;
            return false;
        }
        return true;
    }
    return false;
}

bool ShouldAnchorWidgetToPrimary(bool primaryIsSpacer, bool selfTransitioning) {
    (void)primaryIsSpacer;
    // Any non-transitioning folder keeps a constant left margin on its primaryTaskElement,
    // so anchoring both headerButton and capsule lnDelta to primaryTaskElement lets the entire
    // folder glide smoothly as one rigid unit via TaskbarElementAnimator whenever another folder
    // expands, collapses, or reflows.
    return !selfTransitioning;
}

bool ShouldGuardInlineAgainstHeaderX(bool widgetExpanding, double itemX, double headerX) {
    if (!widgetExpanding) return false;
    return itemX <= 1.0 || itemX < headerX - 4.0;
}

double ComputeDockHeaderTargetScale(bool isCollapsedBar, bool headerTransitioning, double rawTargetScale) {
    if (isCollapsedBar || headerTransitioning) return 1.0;
    return rawTargetScale;
}

enum class DockButtonKind { App, Start, Search, TaskView, Widgets, Weather, SystemOther };

std::wstring DockToLower(std::wstring s) {
    for (auto& ch : s) {
        if (ch >= L'A' && ch <= L'Z') ch = static_cast<wchar_t>(ch + (L'a' - L'A'));
    }
    return s;
}

DockButtonKind DockClassifyButtonStrings(const std::wstring& cn, const std::wstring& feName,
                                         const std::wstring& aid, const std::wstring& nm) {
    const std::wstring cnL = DockToLower(cn);
    if (cnL == L"taskbar.tasklistbutton" ||
        (cnL.size() >= 15 && cnL.rfind(L".tasklistbutton") == cnL.size() - 15)) {
        return DockButtonKind::App;
    }
    const std::wstring hay = DockToLower(cn + L"|" + feName + L"|" + aid + L"|" + nm);
    auto has = [&](std::wstring_view needle) { return hay.find(needle) != std::wstring::npos; };
    if (has(L"appid:")) return DockButtonKind::App;
    if (has(L"startbutton") || has(L"start")) return DockButtonKind::Start;
    if (has(L"searchbutton") || has(L"search")) return DockButtonKind::Search;
    if (has(L"taskviewbutton") || has(L"task view") || has(L"taskview")) return DockButtonKind::TaskView;
    if (has(L"widgetsbutton") || has(L"widgets")) return DockButtonKind::Widgets;
    if (has(L"weather")) return DockButtonKind::Weather;
    return DockButtonKind::SystemOther;
}

int ResolveFolderHeaderModeKind(bool expanded, bool hasInline, bool hasNonRunning) {
    (void)hasNonRunning;
    if (!hasInline) return 0; // CollapsedIcon
    if (expanded) return 1;   // ExpandedIcon
    return 2;                 // CollapsedBar
}

struct PureMarginPair {
    double left{};
    double right{};
};

struct PureDragMarginSwap {
    size_t leftNeighborIdx{};
    size_t firstInlineIdx{};
    double addedLeftMargin{};
};

std::vector<PureMarginPair> ComputeNetDragMargins(
    const std::vector<PureMarginPair>& origMargins,
    const std::vector<PureDragMarginSwap>& swaps) {
    std::vector<double> dLeft(origMargins.size(), 0.0);
    std::vector<double> dRight(origMargins.size(), 0.0);
    for (const auto& sw : swaps) {
        if (sw.firstInlineIdx < origMargins.size()) dLeft[sw.firstInlineIdx] -= sw.addedLeftMargin;
        if (sw.leftNeighborIdx < origMargins.size()) dRight[sw.leftNeighborIdx] += sw.addedLeftMargin;
    }
    std::vector<PureMarginPair> out = origMargins;
    for (size_t i = 0; i < out.size(); ++i) {
        out[i].left = (std::max)(0.0, origMargins[i].left + dLeft[i]);
        out[i].right = (std::max)(0.0, origMargins[i].right + dRight[i]);
    }
    return out;
}
// [PURE_DRAG_LOGIC_END]

struct DragFolderFrame {
    double headerLeft{};
    double maxX{};
};

DragFolderFrame ComputeDragFolderFrame(double anchorHeaderLeft, double headerWidth, double baseMaxX,
                                       double membersMinX, double membersMaxX, bool hasMembers,
                                       double step, bool isArmedTarget, bool dragStartedOnRight,
                                       bool dragStartedOnLeft, bool canOpenRightSlot, bool canOpenLeftSlot,
                                       bool isEjectingSource, bool ejectOnLeft, bool isReorderSource) {
    const double anchorHeaderRight = anchorHeaderLeft + headerWidth;
    if (isEjectingSource) {
        if (ejectOnLeft && hasMembers) {
            const double hl = membersMinX - headerWidth;
            return {hl, (std::max)(membersMaxX, hl + headerWidth)};
        }
        return {anchorHeaderLeft, hasMembers ? (std::max)(membersMaxX, anchorHeaderRight) : anchorHeaderRight};
    }
    if (isArmedTarget) {
        if (dragStartedOnRight) {
            const double maxX = canOpenRightSlot
                ? (std::max)(membersMaxX, baseMaxX + step)
                : (std::max)(membersMaxX, baseMaxX);
            return {anchorHeaderLeft, (std::max)(maxX, anchorHeaderRight)};
        }
        if (dragStartedOnLeft) {
            if (hasMembers && membersMinX < anchorHeaderRight - 8.0) {
                const double hl = membersMinX - headerWidth;
                return {hl, (std::max)(membersMaxX, (std::max)(baseMaxX, hl + headerWidth))};
            }
            if (canOpenLeftSlot) {
                const double hl = anchorHeaderLeft - step;
                return {hl, (std::max)(membersMaxX, (std::max)(baseMaxX, hl + headerWidth))};
            }
        }
        return {anchorHeaderLeft, (std::max)(membersMaxX, (std::max)(baseMaxX, anchorHeaderRight))};
    }
    if (isReorderSource) {
        return {anchorHeaderLeft, (std::max)(membersMaxX, (std::max)(baseMaxX, anchorHeaderRight))};
    }
    if (hasMembers && std::abs(membersMinX - anchorHeaderRight) > 8.0) {
        const double hl = membersMinX - headerWidth;
        return {hl, (std::max)(membersMaxX, hl + headerWidth)};
    }
    return {anchorHeaderLeft, hasMembers ? (std::max)(membersMaxX, anchorHeaderRight) : anchorHeaderRight};
}

FolderHeaderMode ClassifyFolderHeaderMode(bool expanded, bool hasInline, bool hasNonRunning) {
    switch (ResolveFolderHeaderModeKind(expanded, hasInline, hasNonRunning)) {
        case 0: return FolderHeaderMode::CollapsedIcon;
        case 1: return FolderHeaderMode::ExpandedIcon;
        default: return FolderHeaderMode::CollapsedBar;
    }
}

double ResolveHeaderWidthForMode(FolderHeaderMode mode, double slotWidth, double barWidth) {
    return mode == FolderHeaderMode::CollapsedBar ? barWidth : slotWidth;
}

std::wstring BuildLiveCapsuleRightExpression(size_t memberCount) {
    if (memberCount == 0) return L"p.liveHdrR";
    std::wstring expr = L"p.m" + std::to_wstring(memberCount - 1) + L"R";
    for (size_t i = memberCount - 1; i-- > 0;) {
        expr = L"Max(p.m" + std::to_wstring(i) + L"R, " + expr + L")";
    }
    return L"Max(p.liveHdrR, " + expr + L")";
}

XamlRoot PrimaryRoot() {
    auto bandWindow = reinterpret_cast<HWND>(GetPropW(g_tray, L"TaskbandHWND"));
    if (!bandWindow) return nullptr;
    auto band = reinterpret_cast<void**>(GetWindowLongPtrW(bandWindow, 0));
    MEMORY_BASIC_INFORMATION region{};
    if (!band || !VirtualQuery(band, &region, sizeof(region)) ||
        region.State != MEM_COMMIT || (region.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return nullptr;
    const auto end = reinterpret_cast<uintptr_t>(region.BaseAddress) + region.RegionSize;
    const auto count = (end - reinterpret_cast<uintptr_t>(band)) / sizeof(*band);
    for (size_t i = 0; i < std::min(count, size_t{20}); ++i) {
        if (band[i] != g_bandVtable) continue;
        void* host[2]{};
        g_getHost(band + i, host);
        FrameworkElement element{nullptr};
        if (host[0]) {
            auto xaml = *reinterpret_cast<::IUnknown**>(static_cast<BYTE*>(host[0]) + 0x10);
            if (xaml) xaml->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
        }
        if (host[1]) g_releaseHost(host[1]);
        return element ? element.XamlRoot() : nullptr;
    }
    return nullptr;
}

bool RemoveMemberFromFolder(const Id& memberId, unsigned folderNumber) {
    auto folders = g_folders;
    bool dissolved = false;
    if (!RemoveMemberFromStoredFolders(folders, memberId, folderNumber, dissolved)) return false;
    if (!SaveFolders(std::move(folders))) return false;
    if (dissolved) g_expandedFolders.erase(folderNumber);
    return true;
}

bool CanMoveMemberToFolder(const Id& memberId, unsigned sourceFolderNumber, unsigned targetFolderNumber) {
    return CanMoveMemberBetweenStoredFolders(g_folders, memberId, sourceFolderNumber, targetFolderNumber, kMaxMembers);
}

bool Merge(const Id& source, const Id& target, const Folder& visibleOrder, size_t slot) {
    if (!CanMerge(source, target)) return false;
    auto folders = g_folders;
    auto from = FindFolder(folders, source);
    auto to = FindFolder(folders, target);
    if (to == folders.end() && from != folders.end()) {
        from->members.insert(from->members.begin(), target);
        return SaveFolders(std::move(folders));
    }
    if (to == folders.end()) {
        const auto next = g_nextFolderNumber;
        folders.push_back({next, {target, source}, {}});
        return SaveFolders(std::move(folders), next + 1);
    }
    if (from == folders.end()) {
        InsertFolderMember(to->members, source, visibleOrder, slot);
    } else {
        to->members.insert(to->members.end(), from->members.begin(), from->members.end());
        folders.erase(from);
    }
    return SaveFolders(std::move(folders));
}

bool MoveMemberToFolder(const Id& memberId, unsigned sourceFolderNumber, unsigned targetFolderNumber,
                        const Folder& visibleOrder, size_t slot) {
    if (!CanMoveMemberToFolder(memberId, sourceFolderNumber, targetFolderNumber)) return false;
    auto folders = g_folders;
    auto src = std::ranges::find(folders, sourceFolderNumber, &StoredFolder::number);
    auto dst = std::ranges::find(folders, targetFolderNumber, &StoredFolder::number);
    std::erase(src->members, memberId);
    InsertFolderMember(dst->members, memberId, visibleOrder, slot);
    const bool sourceDissolved = src->members.size() < 2;
    if (sourceDissolved) folders.erase(src);
    if (!SaveFolders(std::move(folders))) return false;
    if (sourceDissolved) g_expandedFolders.erase(sourceFolderNumber);
    return true;
}

bool ReorderFolderMembers(unsigned folderNumber, const Folder& visibleVisualOrder) {
    auto folders = g_folders;
    if (!ReorderStoredFolderMembers(folders, folderNumber, visibleVisualOrder)) return false;
    return SaveFolders(std::move(folders));
}

bool IsPointOutsideFolderAxis(const RECT& folderRect, POINT pt, bool horizontal, int slop) {
    return IsAxisOutsideBounds(folderRect.left, folderRect.top, folderRect.right, folderRect.bottom,
                               pt.x, pt.y, horizontal, slop);
}

FrameworkElement FindNamed(const DependencyObject& node, std::wstring_view name) {
    auto element = node.try_as<FrameworkElement>();
    if (element && element.Name() == name) return element;
    for (int i = 0; i < VisualTreeHelper::GetChildrenCount(node); ++i) {
        if (auto child = FindNamed(VisualTreeHelper::GetChild(node, i), name)) return child;
    }
    return nullptr;
}

Task ReadTask(const FrameworkElement& element, bool requirePinned = true) {
    if (!element || winrt::get_class_name(element) != L"Taskbar.TaskListButton") return {};
    Task task{element};
    g_findModel(task.model.put_void(), element.as<UIElement>());
    if (!task.model) return {};
    auto group = static_cast<const BYTE*>(task.Implementation()) + 0xb8;
    if (!*reinterpret_cast<void* const*>(group)) return {};
    if (requirePinned && !g_isPinned(group)) return {};
    winrt::hstring id;
    g_getId(group, &id);
    if (!ValidId(id)) return {};
    task.id = id;
    task.running = g_isRunning(group);
    return task;
}

bool UntransformedBoundsIn(const FrameworkElement& element,
                           const FrameworkElement& relativeTo,
                           Rect& outBounds) {
    if (!element || !relativeTo || element.Visibility() != Visibility::Visible) return false;
    const double w = element.ActualWidth();
    const double h = element.ActualHeight();
    if (w <= 0 || h <= 0) return false;
    try {
        auto pt = element.TransformToVisual(relativeTo).TransformPoint({0.f, 0.f});
        const auto uiTrans = element.Translation();
        pt.X -= uiTrans.x;
        pt.Y -= uiTrans.y;
        if (auto rt = element.RenderTransform()) {
            const auto origin = element.RenderTransformOrigin();
            const float ox = static_cast<float>(origin.X * w);
            const float oy = static_cast<float>(origin.Y * h);
            const auto mapped = rt.TransformPoint({-ox, -oy});
            pt.X -= (ox + mapped.X);
            pt.Y -= (oy + mapped.Y);
        }
        outBounds = {pt.X, pt.Y, static_cast<float>(w), static_cast<float>(h)};
        return true;
    } catch (...) {
        return false;
    }
}

void CollectTasks(const DependencyObject& node, std::vector<Task>& tasks) {
    if (winrt::get_class_name(node) == L"Taskbar.TaskListButton") {
        auto task = ReadTask(node.try_as<FrameworkElement>());
        if (!task.id.empty()) tasks.push_back(std::move(task));
        return;
    }
    for (int i = 0; i < VisualTreeHelper::GetChildrenCount(node); ++i) {
        CollectTasks(VisualTreeHelper::GetChild(node, i), tasks);
    }
}

std::vector<Task> Tasks() {
    std::vector<Task> tasks;
    if (g_root && g_root.Content()) {
        if (auto repeater = FindNamed(g_root.Content(), L"TaskbarFrameRepeater")) {
            CollectTasks(repeater, tasks);
            struct RankedTask {
                Task task;
                bool hasBounds{};
                double x{};
                size_t origIdx{};
            };
            std::vector<RankedTask> ranked;
            ranked.reserve(tasks.size());
            for (size_t i = 0; i < tasks.size(); ++i) {
                Rect r{};
                const bool ok = UntransformedBoundsIn(tasks[i].element, repeater, r);
                ranked.push_back({std::move(tasks[i]), ok, ok ? static_cast<double>(r.X) : 0.0, i});
            }
            std::stable_sort(ranked.begin(), ranked.end(),
                             [](const RankedTask& a, const RankedTask& b) {
                                 if (a.hasBounds != b.hasBounds) return a.hasBounds;
                                 if (a.hasBounds) return a.x < b.x;
                                 return a.origIdx < b.origIdx;
                             });
            tasks.clear();
            for (auto& rt : ranked) tasks.push_back(std::move(rt.task));
        }
    }
    return tasks;
}

auto FindTask(const std::vector<Task>& tasks, const Id& id) {
    return std::ranges::find(tasks, id, &Task::id);
}

void RestoreProperty(const DependencyObject& element,
                     const DependencyProperty& property, const IInspectable& value) {
    if (value == DependencyProperty::UnsetValue()) {
        element.ClearValue(property);
    } else {
        element.SetValue(property, value);
    }
}

bool CanRestore(const IInspectable& value) {
    return value == DependencyProperty::UnsetValue() || value.try_as<IPropertyValue>();
}

void RestoreSpacerContent(ModifiedTask& task) {
    if (!task.spacerContentVisual) return;
    try {
        task.spacerContentVisual.IsVisible(task.oldSpacerContentVisible);
    } catch (...) {}
    task.spacerContentVisual = nullptr;
}

void KeepSpacerHidden(ModifiedTask& task, bool refreshContent, bool forceOpacity = false) {
    if (refreshContent) {
        try {
            auto content = FindNamed(task.element, L"IconPanel");
            // Alternate templates still have a visual branch containing the native icon.
            if (!content) {
                content = FindNamed(task.element, L"Icon");
                while (content) {
                    auto parent = VisualTreeHelper::GetParent(content).try_as<FrameworkElement>();
                    if (!parent || parent == task.element) break;
                    content = parent;
                }
            }
            auto visual = content ? Hosting::ElementCompositionPreview::GetElementVisual(content)
                                  : Comp::Visual{nullptr};
            if (visual != task.spacerContentVisual) {
                RestoreSpacerContent(task);
                if (visual) {
                    task.oldSpacerContentVisible = visual.IsVisible();
                    task.spacerContentVisual = visual;
                }
            }
        } catch (...) {}
    }
    // Guard the native artwork independently of drag and VisualStateManager opacity.
    // Composition visibility here leaves the XAML button and its template laid out.
    try {
        if (task.spacerContentVisual && task.spacerContentVisual.IsVisible()) {
            task.spacerContentVisual.IsVisible(false);
        }
    } catch (...) {}
    try {
        if (task.oldOpacity && task.element.Opacity() != 0.0) task.element.Opacity(0.0);
        auto visual = Hosting::ElementCompositionPreview::GetElementVisual(task.element);
        if (forceOpacity || visual.Opacity() != 0.0f) {
            try { visual.StopAnimation(L"Opacity"); } catch (...) {}
            visual.Opacity(0.0f);
        }
    } catch (...) {}
}

void KeepWidgetSpacerHidden(FolderWidget& widget, bool refreshContent, bool forceOpacity = false) {
    if (!widget.primaryIsSpacer) return;
    auto spacer = std::ranges::find(widget.modifiedTasks, true, &ModifiedTask::isSpacer);
    if (spacer != widget.modifiedTasks.end() && spacer->element == widget.primaryTaskElement) {
        KeepSpacerHidden(*spacer, refreshContent, forceOpacity);
    }
}

void RemoveFromPanel(const Panel& panel, const UIElement& child) {
    if (!panel || !child) return;
    uint32_t idx = 0;
    if (panel.Children().IndexOf(child, idx)) {
        panel.Children().RemoveAt(idx);
    }
}

void ResetCompositionVisual(const UIElement& element, float targetOpacity = 1.0f) {
    if (!element) return;
    try {
        auto visual = Hosting::ElementCompositionPreview::GetElementVisual(element);
        // Never stop "Offset" here: WinUI ItemsRepeater/TaskbarElementAnimator owns Visual.Offset
        // and stopping it mid-flight permanently freezes items at an intermediate X coordinate.
        try { visual.StopAnimation(L"Scale"); } catch (...) {}
        try { visual.StopAnimation(L"Opacity"); } catch (...) {}
        try { visual.StopAnimation(L"Translation"); } catch (...) {}
        try { visual.Clip(nullptr); } catch (...) {}
        try { visual.Opacity(targetOpacity); } catch (...) {}
        try { visual.Scale({1.0f, 1.0f, 1.0f}); } catch (...) {}
        try {
            float3 existing{};
            if (visual.Properties().TryGetVector3(L"Translation", existing) ==
                Comp::CompositionGetValueStatus::Succeeded) {
                visual.Properties().InsertVector3(L"Translation", {0.f, 0.f, 0.f});
            }
        } catch (...) {}
    } catch (...) {}
}

void RestoreModifiedTasks(std::vector<ModifiedTask>& items) {
    for (auto& item : items) {
        if (!item.element) continue;
        if (item.hasLeftMargin) {
            RestoreProperty(item.element, FrameworkElement::MarginProperty(), item.oldMargin);
            item.element.InvalidateMeasure();
            item.element.InvalidateArrange();
        }
        if (item.isSpacer) {
            if (item.spacerEnteredToken) {
                try { item.element.PointerEntered(item.spacerEnteredToken); } catch (...) {}
            }
            if (item.spacerExitedToken) {
                try { item.element.PointerExited(item.spacerExitedToken); } catch (...) {}
            }
            if (item.spacerPressedToken) {
                try { item.element.PointerPressed(item.spacerPressedToken); } catch (...) {}
            }
            if (item.spacerReleasedToken) {
                try { item.element.PointerReleased(item.spacerReleasedToken); } catch (...) {}
            }
            if (item.spacerCanceledToken) {
                try { item.element.PointerCanceled(item.spacerCanceledToken); } catch (...) {}
            }
            if (item.spacerCaptureLostToken) {
                try { item.element.PointerCaptureLost(item.spacerCaptureLostToken); } catch (...) {}
            }
            try {
                if (item.createdSpacerTooltip) {
                    if (item.oldSpacerTooltip) {
                        RestoreProperty(item.element, ToolTipService::ToolTipProperty(), item.oldSpacerTooltip);
                    } else {
                        item.element.ClearValue(ToolTipService::ToolTipProperty());
                    }
                } else if (item.spacerTooltip && item.oldSpacerTooltipContent) {
                    RestoreProperty(item.spacerTooltip, ContentControl::ContentProperty(),
                                    item.oldSpacerTooltipContent);
                }
            } catch (...) {}
            RestoreSpacerContent(item);
            try {
                if (item.oldOpacity) {
                    RestoreProperty(item.element, UIElement::OpacityProperty(), item.oldOpacity);
                }
                auto visual = Hosting::ElementCompositionPreview::GetElementVisual(item.element);
                visual.Opacity(static_cast<float>(item.element.Opacity()));
            } catch (...) {}
            continue;
        }
        if (item.isHidden && item.element.Visibility() == Visibility::Collapsed) {
            RestoreProperty(item.element, UIElement::VisibilityProperty(), item.oldVisibility);
        }
        ResetCompositionVisual(item.element, 1.0f);
    }
    items.clear();
}

void DockMarkDirty();
void DockResetIdleBounce();
TransformGroup DockOwnedTransform(const FrameworkElement& element);
void DockResetElementTransforms(const FrameworkElement& element);
void SyncOverlayGeometry();

void CancelCollapseBatch(FolderWidget& w) {
    ++w.animGeneration;
    if (w.collapseBatch && w.collapseBatchToken) {
        try { w.collapseBatch.Completed(w.collapseBatchToken); } catch (...) {}
    }
    w.collapseBatch = nullptr;
    w.collapseBatchToken = {};
    w.collapsing = false;
    w.collapsingElements.clear();
}

void DestroyWidget(FolderWidget& w) {
    ++w.animGeneration;
    CancelCollapseBatch(w);
    if (w.headerButton) {
        if (w.pointerEnteredToken) {
            try { w.headerButton.PointerEntered(w.pointerEnteredToken); } catch (...) {}
        }
        if (w.pointerExitedToken) {
            try { w.headerButton.PointerExited(w.pointerExitedToken); } catch (...) {}
        }
        if (w.pointerPressedToken) {
            try { w.headerButton.PointerPressed(w.pointerPressedToken); } catch (...) {}
        }
        if (w.pointerReleasedToken) {
            try { w.headerButton.PointerReleased(w.pointerReleasedToken); } catch (...) {}
        }
        if (w.pointerCaptureLostToken) {
            try { w.headerButton.PointerCaptureLost(w.pointerCaptureLostToken); } catch (...) {}
        }
        if (w.pointerCanceledToken) {
            try { w.headerButton.PointerCanceled(w.pointerCanceledToken); } catch (...) {}
        }
        if (w.contextToken) {
            try { w.headerButton.ContextRequested(w.contextToken); } catch (...) {}
        }
        try { ToolTipService::SetToolTip(w.headerButton, nullptr); } catch (...) {}
        DockResetElementTransforms(w.headerButton);
        ResetCompositionVisual(w.headerButton);
        RemoveFromPanel(g_overlay.frontCanvas, w.headerButton);
    }
    if (w.hoverPill) ResetCompositionVisual(w.hoverPill);
    if (w.anchorHost) ResetCompositionVisual(w.anchorHost);
    for (auto& g : w.collapseGhosts) {
        if (g.element) {
            ResetCompositionVisual(g.element, 1.0f);
            RemoveFromPanel(g_overlay.frontCanvas, g.element);
        }
    }
    w.collapseGhosts.clear();
    if (w.headerCollapseGhost) {
        ResetCompositionVisual(w.headerCollapseGhost, 1.0f);
        RemoveFromPanel(g_overlay.frontCanvas, w.headerCollapseGhost);
        w.headerCollapseGhost = nullptr;
    }
    w.collapseGhostEndTick = 0;
    if (w.folderIcon) ResetCompositionVisual(w.folderIcon);
    if (w.prevFolderIcon) {
        ResetCompositionVisual(w.prevFolderIcon);
        RemoveFromPanel(w.anchorHost, w.prevFolderIcon);
        w.prevFolderIcon = nullptr;
    }
    if (w.barAccentPill) ResetCompositionVisual(w.barAccentPill);
    if (w.badgeBorder) ResetCompositionVisual(w.badgeBorder);
    if (w.capRectShape) {
        try { w.capRectShape.StopAnimation(L"Offset"); } catch (...) {}
    }
    if (w.capRectGeom) {
        try { w.capRectGeom.StopAnimation(L"Size"); } catch (...) {}
    }
    if (w.capsuleDividerVisual) {
        try { w.capsuleDividerVisual.StopAnimation(L"Opacity"); } catch (...) {}
    }
    if (w.capsuleRootVisual) {
        try { w.capsuleRootVisual.StopAnimation(L"Opacity"); } catch (...) {}
    }
    if (w.capsuleShapeHost) {
        try { Hosting::ElementCompositionPreview::SetElementChildVisual(w.capsuleShapeHost, nullptr); } catch (...) {}
        RemoveFromPanel(g_overlay.backCanvas, w.capsuleShapeHost);
    }
    if (w.capsuleBorder) {
        ResetCompositionVisual(w.capsuleBorder);
        RemoveFromPanel(g_overlay.backCanvas, w.capsuleBorder);
    }
    RestoreModifiedTasks(w.modifiedTasks);
    DockMarkDirty();
}

void RestoreAllWidgets() {
    for (auto& w : g_widgets) DestroyWidget(w);
    g_widgets.clear();
}

void UnbindOverlayVisual(const FrameworkElement& el) {
    if (!el) return;
    try {
        auto vis = Hosting::ElementCompositionPreview::GetElementVisual(el);
        try { vis.StopAnimation(L"TransformMatrix"); } catch (...) {}
        try { vis.StopAnimation(L"Opacity"); } catch (...) {}
        try { vis.Opacity(1.0f); } catch (...) {}
    } catch (...) {}
}

void ClearOverlayHost() {
    if (g_overlay.repeaterVisToken) {
        if (auto rep = g_overlay.mainRepeater.get()) {
            try {
                rep.UnregisterPropertyChangedCallback(UIElement::VisibilityProperty(),
                                                      g_overlay.repeaterVisToken);
            } catch (...) {}
        }
    }
    UnbindOverlayVisual(g_overlay.backCanvas);
    UnbindOverlayVisual(g_overlay.frontCanvas);
    if (g_overlay.parent) {
        RemoveFromPanel(g_overlay.parent, g_overlay.backCanvas);
        RemoveFromPanel(g_overlay.parent, g_overlay.frontCanvas);
    }
    g_overlay = {};
    DockMarkDirty();
}

FolderWidget* FindWidget(unsigned folderNumber) {
    auto it = std::ranges::find(g_widgets, folderNumber, &FolderWidget::folderNumber);
    return it != g_widgets.end() ? &*it : nullptr;
}

FolderWidget* FindWidgetByHeader(const FrameworkElement& element) {
    if (!element) return nullptr;
    auto it = std::ranges::find(g_widgets, element, &FolderWidget::headerButton);
    return it != g_widgets.end() ? &*it : nullptr;
}

FolderWidget* FindWidgetByTaskElement(const FrameworkElement& element) {
    if (!element) return nullptr;
    for (auto& w : g_widgets) {
        for (const auto& mt : w.modifiedTasks) {
            if (mt.element == element) return &w;
        }
        for (const auto& el : w.inlineElements) {
            if (el == element) return &w;
        }
    }
    return nullptr;
}

void* CanonicalUnknown(const DependencyObject& obj) {
    if (!obj) return nullptr;
    winrt::com_ptr<::IUnknown> unk;
    reinterpret_cast<::IUnknown*>(winrt::get_abi(obj))
        ->QueryInterface(__uuidof(::IUnknown), unk.put_void());
    return unk.get();
}

FrameworkElement MakeTooltipContent(const Id& text);
FrameworkElement FindRepeaterItem(const FrameworkElement& el, const FrameworkElement& mainRepeater);

FolderWidget* FindCollapsedSpacerWidget(const DependencyObject& node, bool walkParents = false) {
    if (!node) return nullptr;
    DependencyObject cur = node;
    while (cur) {
        if (auto el = cur.try_as<FrameworkElement>()) {
            void* key = CanonicalUnknown(el);
            for (auto& w : g_widgets) {
                if (!w.primaryIsSpacer || w.headerMode != FolderHeaderMode::CollapsedIcon ||
                    !w.primaryTaskElement) {
                    continue;
                }
                if (w.primaryTaskElement == el ||
                    (key && CanonicalUnknown(w.primaryTaskElement) == key)) {
                    return &w;
                }
            }
        }
        if (!walkParents) break;
        cur = VisualTreeHelper::GetParent(cur);
    }
    return nullptr;
}

int GetRepeaterElementIndex(const FrameworkElement& mainRepeater, const FrameworkElement& taskElement) {
    if (!mainRepeater || !taskElement) return -1;
    try {
        auto item = FindRepeaterItem(taskElement, mainRepeater);
        if (!item) return -1;
        winrt::com_ptr<::IUnknown> repAbi;
        reinterpret_cast<::IUnknown*>(winrt::get_abi(mainRepeater))
            ->QueryInterface(kItemsRepeaterInterface, repAbi.put_void());
        if (!repAbi) return -1;
        // IItemsRepeater::GetElementIndex is vtable slot 19 on WinUI 2 CBS Microsoft.UI.Xaml.winmd.
        using GetElementIndexFn = HRESULT(WINAPI*)(void*, void*, INT32*);
        auto methods = *reinterpret_cast<void***>(repAbi.get());
        auto getIndex = reinterpret_cast<GetElementIndexFn>(methods[19]);
        auto uiEl = item.as<UIElement>();
        INT32 idx = -1;
        if (FAILED(getIndex(repAbi.get(), winrt::get_abi(uiEl), &idx))) return -1;
        return static_cast<int>(idx);
    } catch (...) {
        return -1;
    }
}

void RefreshSpacerTooltip(ModifiedTask& mt, const Id& folderName) {
    if (!mt.isSpacer || !mt.element) return;
    try {
        if (!mt.spacerTooltip) {
            mt.oldSpacerTooltip = mt.element.ReadLocalValue(ToolTipService::ToolTipProperty());
            if (auto existingTip = ToolTipService::GetToolTip(mt.element).try_as<ToolTip>()) {
                mt.spacerTooltip = existingTip;
                mt.oldSpacerTooltipContent = existingTip.ReadLocalValue(ContentControl::ContentProperty());
                mt.createdSpacerTooltip = false;
            } else {
                ToolTip tip;
                ToolTipService::SetToolTip(mt.element, tip);
                mt.spacerTooltip = tip;
                mt.createdSpacerTooltip = true;
            }
        }
        if (mt.spacerTooltip) {
            mt.spacerTooltip.Content(MakeTooltipContent(folderName));
        }
    } catch (...) {}
}

FrameworkElement FindFirstTaskListButton(const DependencyObject& node) {
    if (!node) return nullptr;
    if (winrt::get_class_name(node) == L"Taskbar.TaskListButton") {
        return node.try_as<FrameworkElement>();
    }
    const int count = VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i) {
        if (auto hit = FindFirstTaskListButton(VisualTreeHelper::GetChild(node, i))) {
            return hit;
        }
    }
    return nullptr;
}

bool EnsureOverlayHost() {
    if (!g_root || !g_root.Content()) return false;
    auto mainRepeater = FindNamed(g_root.Content(), L"TaskbarFrameRepeater");
    if (!mainRepeater) return false;
    auto parent = VisualTreeHelper::GetParent(mainRepeater).try_as<Panel>();
    if (!parent) return false;
    if (g_overlay.parent == parent && g_overlay.backCanvas && g_overlay.frontCanvas &&
        g_overlay.mainRepeater.get() == mainRepeater) {
        return true;
    }
    RestoreAllWidgets();
    ClearOverlayHost();

    Canvas backCanvas;
    backCanvas.IsHitTestVisible(false);
    backCanvas.HorizontalAlignment(HorizontalAlignment::Stretch);
    backCanvas.VerticalAlignment(VerticalAlignment::Stretch);

    Canvas frontCanvas;
    frontCanvas.Background(nullptr);
    frontCanvas.HorizontalAlignment(HorizontalAlignment::Stretch);
    frontCanvas.VerticalAlignment(VerticalAlignment::Stretch);

    if (parent.try_as<Grid>()) {
        const int row = Grid::GetRow(mainRepeater);
        const int col = Grid::GetColumn(mainRepeater);
        const int rowSpan = Grid::GetRowSpan(mainRepeater);
        const int colSpan = Grid::GetColumnSpan(mainRepeater);
        auto place = [&](const FrameworkElement& el) {
            Grid::SetRow(el, row);
            Grid::SetColumn(el, col);
            if (rowSpan > 1) Grid::SetRowSpan(el, rowSpan);
            if (colSpan > 1) Grid::SetColumnSpan(el, colSpan);
        };
        place(backCanvas);
        place(frontCanvas);
    }

    const Visibility repVisState = mainRepeater.Visibility();
    backCanvas.Visibility(repVisState);
    frontCanvas.Visibility(repVisState);

    uint32_t repeaterIndex = 0;
    const bool foundRepeaterIdx = parent.Children().IndexOf(mainRepeater, repeaterIndex);
    const int repZ = Canvas::GetZIndex(mainRepeater);
    Canvas::SetZIndex(backCanvas, repZ);
    if (foundRepeaterIdx) {
        parent.Children().InsertAt(repeaterIndex, backCanvas);
    } else {
        parent.Children().InsertAt(0, backCanvas);
    }
    parent.Children().Append(frontCanvas);
    try { parent.UpdateLayout(); } catch (...) {}

    uint32_t backIdxNow = 0;
    uint32_t repIdxNow = 0;
    uint32_t frontIdxNow = 0;
    parent.Children().IndexOf(backCanvas, backIdxNow);
    parent.Children().IndexOf(mainRepeater, repIdxNow);
    parent.Children().IndexOf(frontCanvas, frontIdxNow);
    Id siblingDiag;
    const uint32_t totalChildren = parent.Children().Size();
    for (uint32_t ci = 0; ci < totalChildren && ci < 12; ++ci) {
        if (!siblingDiag.empty()) siblingDiag += L",";
        auto ch = parent.Children().GetAt(ci);
        Id nm;
        if (auto fe = ch.try_as<FrameworkElement>()) nm = fe.Name().c_str();
        siblingDiag += std::to_wstring(ci) + L":" + (nm.empty() ? Id(winrt::get_class_name(ch).c_str()) : nm);
    }
    const Id hostDiag = L"back=" + std::to_wstring(backIdxNow) +
                        L";rep=" + std::to_wstring(repIdxNow) +
                        L";front=" + std::to_wstring(frontIdxNow) +
                        L";kids=" + siblingDiag;
    Wh_SetStringValue(L"debugOverlayHost", hostDiag.c_str());

    // Mirror TaskbarFrameRepeater's Composition TransformMatrix & Opacity onto our overlay
    // canvases so folder headers and capsules match native Windows 11 auto-hide parallax and
    // custom taskbar show/hide animations frame-for-frame on the GPU compositor thread.
    auto bindOverlayToRepeater = [&](const FrameworkElement& overlayCanvas) {
        try {
            auto repVis = Hosting::ElementCompositionPreview::GetElementVisual(mainRepeater);
            auto ovVis = Hosting::ElementCompositionPreview::GetElementVisual(overlayCanvas);
            auto compositor = repVis.Compositor();
            if (!compositor) return;

            auto tmExpr = compositor.CreateExpressionAnimation(L"rep.TransformMatrix");
            tmExpr.SetReferenceParameter(L"rep", repVis);
            ovVis.StartAnimation(L"TransformMatrix", tmExpr);

            auto opExpr = compositor.CreateExpressionAnimation(L"rep.Opacity");
            opExpr.SetReferenceParameter(L"rep", repVis);
            ovVis.StartAnimation(L"Opacity", opExpr);
        } catch (...) {}
    };
    bindOverlayToRepeater(backCanvas);
    bindOverlayToRepeater(frontCanvas);

    int64_t visToken = 0;
    try {
        visToken = mainRepeater.RegisterPropertyChangedCallback(
            UIElement::VisibilityProperty(),
            [](const DependencyObject& sender, const DependencyProperty&) {
                if (g_stopping) return;
                if (auto rep = sender.try_as<FrameworkElement>()) {
                    const Visibility v = rep.Visibility();
                    if (g_overlay.backCanvas) g_overlay.backCanvas.Visibility(v);
                    if (g_overlay.frontCanvas) g_overlay.frontCanvas.Visibility(v);
                }
            });
    } catch (...) {}

    g_overlay = {parent, backCanvas, frontCanvas, winrt::make_weak(mainRepeater), visToken};
    DockMarkDirty();
    return true;
}

void CloseFolderEditor() {
    if (g_editor.saveButton && g_editor.saveToken) {
        try { g_editor.saveButton.Click(g_editor.saveToken); } catch (...) {}
    }
    if (g_editor.view) {
        if (g_editor.closedToken) {
            try { g_editor.view.Closed(g_editor.closedToken); } catch (...) {}
        }
        g_editor.view.Hide();
    }
    g_editor = {};
}

void CloseFolderMenu() {
    for (auto& [item, token] : g_menu.clickHandlers) {
        try { item.Click(token); } catch (...) {}
    }
    if (g_menu.view) {
        if (g_menu.closedToken) {
            try { g_menu.view.Closed(g_menu.closedToken); } catch (...) {}
        }
        try { g_menu.view.Hide(); } catch (...) {}
    }
    g_menu = {};
}

ImageSource LoadCustomIcon(const Id& path) {
    // Limit the synchronous taskbar decode to a small local image.
    if (!ValidText(path, 1024) || path.size() < 4 || !std::iswalpha(path[0]) ||
        path[1] != L':' || (path[2] != L'\\' && path[2] != L'/')) return nullptr;
    const wchar_t drive[]{path[0], L':', L'\\', L'\0'};
    if (GetDriveTypeW(drive) == DRIVE_REMOTE) return nullptr;
    const auto extensionStart = path.find_last_of(L'.');
    if (extensionStart == path.npos) return nullptr;
    const auto extension = path.c_str() + extensionStart;
    if (_wcsicmp(extension, L".png") && _wcsicmp(extension, L".jpg") &&
        _wcsicmp(extension, L".jpeg")) return nullptr;
    WIN32_FILE_ATTRIBUTE_DATA attributes{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &attributes) ||
        (attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || attributes.nFileSizeHigh ||
        attributes.nFileSizeLow > 4 * 1024 * 1024) return nullptr;
    try {
        IRandomAccessStream stream{nullptr};
        winrt::check_hresult(CreateRandomAccessStreamOnFile(path.c_str(), GENERIC_READ,
            winrt::guid_of<IRandomAccessStream>(), winrt::put_abi(stream)));
        Imaging::BitmapImage bitmap;
        bitmap.DecodePixelWidth(64);
        bitmap.SetSource(stream);
        return bitmap;
    } catch (...) {
        return nullptr;
    }
}

bool IsImageSourceReady(const ImageSource& source) {
    if (!source) return false;
    if (auto bmp = source.try_as<Imaging::BitmapSource>()) {
        return bmp.PixelWidth() > 0 && bmp.PixelHeight() > 0;
    }
    return true;
}

ImageSource AppImageSource(const Task& task, int decodeSize) {
    try {
        if (task.model) {
            IRandomAccessStream icon{nullptr};
            g_getIcon(task.Implementation(), &icon);
            if (icon) {
                IRandomAccessStream stream{nullptr};
                try {
                    stream = icon.CloneStream();
                } catch (...) {
                    stream = icon;
                }
                if (stream) {
                    try { stream.Seek(0); } catch (...) {}
                    Imaging::BitmapImage bitmap;
                    bitmap.DecodePixelType(Imaging::DecodePixelType::Logical);
                    if (decodeSize > 0) {
                        bitmap.DecodePixelWidth(decodeSize);
                        bitmap.DecodePixelHeight(decodeSize);
                    }
                    try {
                        bitmap.SetSource(stream);
                        return bitmap;
                    } catch (...) {
                        try {
                            stream.Seek(0);
                            bitmap.SetSourceAsync(stream);
                            return bitmap;
                        } catch (...) {}
                    }
                }
            }
        }
        if (task.element) {
            if (auto existing = FindNamed(task.element, L"Icon").try_as<Image>()) {
                if (auto bmp = existing.Source().try_as<Imaging::BitmapImage>(); bmp && bmp.UriSource()) {
                    Imaging::BitmapImage copy(bmp.UriSource());
                    copy.DecodePixelType(Imaging::DecodePixelType::Logical);
                    if (decodeSize > 0) {
                        copy.DecodePixelWidth(decodeSize);
                        copy.DecodePixelHeight(decodeSize);
                    }
                    return copy;
                }
            }
        }
    } catch (...) {}
    return nullptr;
}

Image IconImage(const ImageSource& source, double size) {
    Image image;
    image.Width(size);
    image.Height(size);
    image.Stretch(Stretch::Uniform);
    image.Source(source);
    return image;
}

FrameworkElement FolderIcon(const FrameworkElement& themeSource, const Folder& gridIds,
                            const FolderAppearance& appearance,
                            const std::vector<Task>& tasks, double size,
                            bool* missingIcons = nullptr) {
    if (appearance.style == IconStyle::Custom) {
        if (auto source = LoadCustomIcon(appearance.path)) return IconImage(source, size);
    }
    if (appearance.style == IconStyle::Android) {
        Grid grid;
        grid.Width(size);
        grid.Height(size);
        for (int index = 0; index < 2; ++index) {
            grid.RowDefinitions().Append(RowDefinition());
            grid.ColumnDefinitions().Append(ColumnDefinition());
        }
        auto tint = winrt::Windows::UI::Color{255, 184, 184, 184};
        if (auto control = themeSource.try_as<Control>()) {
            if (auto brush = control.Foreground().try_as<SolidColorBrush>()) tint = brush.Color();
        }
        for (size_t index = 0; index < 4; ++index) {
            Border cell;
            cell.Margin({0.8, 0.8, 0.8, 0.8});
            cell.CornerRadius({3, 3, 3, 3});
            tint.A = index < gridIds.size() ? 100 : 57;
            cell.Background(SolidColorBrush(tint));
            if (index < gridIds.size()) {
                cell.Tag(winrt::box_value(winrt::hstring(gridIds[index])));
                auto it = FindTask(tasks, gridIds[index]);
                if (it != tasks.end()) {
                    if (auto source = AppImageSource(*it, 32)) {
                        cell.Child(IconImage(source, size * 0.42));
                    } else if (missingIcons) {
                        *missingIcons = true;
                    }
                } else if (missingIcons) {
                    *missingIcons = true;
                }
            }
            Grid::SetColumn(cell, index % 2);
            Grid::SetRow(cell, index / 2);
            grid.Children().Append(cell);
        }
        return grid;
    }

    FontIcon glyph;
    glyph.FontFamily(FontFamily(L"Segoe Fluent Icons"));
    glyph.FontSize(22);
    glyph.Glyph(L"\uE8B7");
    if (auto control = themeSource.try_as<Control>()) glyph.Foreground(control.Foreground());
    return glyph;
}

BadgeSummary QueryTaskBadge(const Task& task) {
    BadgeSummary result;
    if (!g_getBadgeData || !g_getBadgeKind || !g_getBadgeNumber || !g_getBadgeGlyph || !task.model) {
        return result;
    }
    try {
        winrt::com_ptr<::IUnknown> badge;
        g_getBadgeData(task.Implementation(), badge.put_void());
        if (!badge) return result;
        void* raw = badge.get();
        const uint32_t kind = g_getBadgeKind(&raw);
        if (kind == 1) {
            const uint32_t number = g_getBadgeNumber(&raw);
            if (number > 0) result.count = number;
        } else if (kind == 2) {
            if (g_getBadgeGlyph(&raw) != 0) result.hasDot = true;
        }
    } catch (...) {}
    return result;
}

template <typename TasksPtrRange>
BadgeSummary ComputeFolderBadge(const TasksPtrRange& collapsedTasks) {
    BadgeSummary total;
    uint64_t sum = 0;
    for (const Task* task : collapsedTasks) {
        if (!task) continue;
        const auto item = QueryTaskBadge(*task);
        sum = std::min<uint64_t>(sum + item.count, 9999);
        total.hasDot = total.hasDot || item.hasDot;
    }
    total.count = static_cast<unsigned>(sum);
    return total;
}

Id FormatBadgeCount(unsigned count) {
    if (!count) return L"";
    return count > 99 ? L"99+" : std::to_wstring(count);
}

Brush LookupThemeBrush(const wchar_t* keyName, winrt::Windows::UI::Color fallbackColor) {
    try {
        if (auto res = Application::Current().Resources()) {
            const auto key = winrt::box_value(keyName);
            if (res.HasKey(key)) {
                if (auto brush = res.Lookup(key).try_as<Brush>()) return brush;
            }
        }
    } catch (...) {}
    return SolidColorBrush(fallbackColor);
}

void ApplyHoverPillTheme(const Border& pill, ElementTheme theme) {
    if (!pill) return;
    const bool light = theme == ElementTheme::Light;
    pill.Background(SolidColorBrush(
        light ? winrt::Windows::UI::Color{16, 0, 0, 0}
              : winrt::Windows::UI::Color{20, 255, 255, 255}));
    pill.BorderBrush(SolidColorBrush(
        light ? winrt::Windows::UI::Color{16, 0, 0, 0}
              : winrt::Windows::UI::Color{24, 255, 255, 255}));
}

void AnimateHoverPill(const Border& pill, float targetOpacity, int durationMs) {
    if (!pill) return;
    try {
        auto vis = Hosting::ElementCompositionPreview::GetElementVisual(pill);
        auto comp = vis.Compositor();
        if (!comp) return;
        try { vis.StopAnimation(L"Opacity"); } catch (...) {}
        auto anim = comp.CreateScalarKeyFrameAnimation();
        anim.Duration(std::chrono::milliseconds(durationMs));
        anim.InsertKeyFrame(1.0f, targetOpacity);
        vis.StartAnimation(L"Opacity", anim);
    } catch (...) {}
}

void ApplyBarAccentTheme(const Border& bar, ElementTheme theme) {
    if (!bar) return;
    const bool light = theme == ElementTheme::Light;
    bar.Background(LookupThemeBrush(
        L"SystemFillColorAttentionBrush",
        light ? winrt::Windows::UI::Color{255, 0, 95, 184}
              : winrt::Windows::UI::Color{255, 96, 205, 255}));
}

void AnimateAnchorScale(const Grid& anchorHost, float targetScale, int durationMs, bool springOut) {
    if (!anchorHost) return;
    try {
        auto vis = Hosting::ElementCompositionPreview::GetElementVisual(anchorHost);
        auto comp = vis.Compositor();
        if (!comp) return;
        try { vis.StopAnimation(L"Scale"); } catch (...) {}
        const float cx = anchorHost.ActualWidth() > 1.0 ? static_cast<float>(anchorHost.ActualWidth() * 0.5) : 20.f;
        const float cy = anchorHost.ActualHeight() > 1.0 ? static_cast<float>(anchorHost.ActualHeight() * 0.5) : 20.f;
        vis.CenterPoint({cx, cy, 0.f});
        auto easing = springOut
            ? comp.CreateCubicBezierEasingFunction({0.16f, 1.0f}, {0.3f, 1.0f})
            : comp.CreateCubicBezierEasingFunction({0.2f, 0.0f}, {0.0f, 1.0f});
        auto anim = comp.CreateVector3KeyFrameAnimation();
        anim.Duration(std::chrono::milliseconds(durationMs));
        anim.InsertKeyFrame(1.0f, {targetScale, targetScale, 1.0f}, easing);
        vis.StartAnimation(L"Scale", anim);
    } catch (...) {}
}

void ApplyCapsuleBorderTheme(const Border& capsule, const Border& divider, ElementTheme theme,
                             const Comp::CompositionColorBrush& fillBrush = nullptr,
                             const Comp::CompositionColorBrush& strokeBrush = nullptr,
                             const Comp::CompositionColorBrush& divBrush = nullptr) {
    const bool light = theme == ElementTheme::Light;
    const winrt::Windows::UI::Color fillColor =
        light ? winrt::Windows::UI::Color{30, 0, 0, 0}
              : winrt::Windows::UI::Color{40, 255, 255, 255};
    const winrt::Windows::UI::Color strokeColor =
        light ? winrt::Windows::UI::Color{74, 0, 0, 0}
              : winrt::Windows::UI::Color{88, 255, 255, 255};
    const winrt::Windows::UI::Color divColor =
        light ? winrt::Windows::UI::Color{60, 0, 0, 0}
              : winrt::Windows::UI::Color{72, 255, 255, 255};
    if (capsule) {
        capsule.Background(SolidColorBrush(fillColor));
        capsule.BorderBrush(SolidColorBrush(strokeColor));
    }
    if (divider) {
        divider.Background(SolidColorBrush(divColor));
    }
    if (fillBrush) {
        try { fillBrush.Color(fillColor); } catch (...) {}
    }
    if (strokeBrush) {
        try { strokeBrush.Color(strokeColor); } catch (...) {}
    }
    if (divBrush) {
        try { divBrush.Color(divColor); } catch (...) {}
    }
}

void EnsureCapsuleShapeVisual(FolderWidget& w, ElementTheme theme) {
    if (w.capsuleRootVisual || !w.capsuleShapeHost) return;
    try {
        auto hostVis = Hosting::ElementCompositionPreview::GetElementVisual(w.capsuleShapeHost);
        auto comp = hostVis.Compositor();
        if (!comp) return;

        auto rootVis = comp.CreateContainerVisual();
        rootVis.IsVisible(false);
        rootVis.Opacity(1.0f);

        auto shapeVis = comp.CreateShapeVisual();
        shapeVis.Size({8192.f, 256.f});

        auto rectGeom = comp.CreateRoundedRectangleGeometry();
        rectGeom.CornerRadius({8.0f, 8.0f});
        rectGeom.Size({1.0f, 1.0f});

        auto fillBrush = comp.CreateColorBrush();
        auto strokeBrush = comp.CreateColorBrush();
        auto rectShape = comp.CreateSpriteShape(rectGeom);
        rectShape.FillBrush(fillBrush);
        rectShape.StrokeBrush(strokeBrush);
        rectShape.StrokeThickness(1.0f);
        shapeVis.Shapes().Append(rectShape);

        auto divBrush = comp.CreateColorBrush();
        auto divVis = comp.CreateSpriteVisual();
        divVis.Size({1.0f, 22.0f});
        divVis.Brush(divBrush);
        divVis.Opacity(0.0f);

        rootVis.Children().InsertAtTop(shapeVis);
        rootVis.Children().InsertAtTop(divVis);

        auto props = comp.CreatePropertySet();
        props.InsertScalar(L"lnDelta", 0.0f);
        props.InsertScalar(L"lnRefX", 0.0f);
        props.InsertScalar(L"hdrLeft", 0.0f);
        props.InsertScalar(L"hdrRight", 44.0f);
        props.InsertScalar(L"top", 0.0f);
        props.InsertScalar(L"height", 48.0f);
        props.InsertScalar(L"liveLeft", 0.0f);
        props.InsertScalar(L"liveHdrR", 44.0f);
        props.InsertScalar(L"liveRight", 44.0f);

        Hosting::ElementCompositionPreview::SetElementChildVisual(w.capsuleShapeHost, rootVis);
        w.capsuleRootVisual = std::move(rootVis);
        w.capsuleShapeVisual = std::move(shapeVis);
        w.capRectGeom = std::move(rectGeom);
        w.capRectShape = std::move(rectShape);
        w.capFillBrush = std::move(fillBrush);
        w.capStrokeBrush = std::move(strokeBrush);
        w.capsuleDividerVisual = std::move(divVis);
        w.capDivBrush = std::move(divBrush);
        w.capProps = std::move(props);
        ApplyCapsuleBorderTheme(w.capsuleBorder, w.capsuleDivider, theme,
                                w.capFillBrush, w.capStrokeBrush, w.capDivBrush);
    } catch (...) {}
}

Border MakeCapsuleBorder(ElementTheme theme, Border& outDivider) {
    Border capsule;
    capsule.IsHitTestVisible(false);
    capsule.CornerRadius({8, 8, 8, 8});
    capsule.BorderThickness({1, 1, 1, 1});
    capsule.Visibility(Visibility::Collapsed);

    Grid host;
    host.IsHitTestVisible(false);

    Border divider;
    divider.IsHitTestVisible(false);
    divider.Width(1);
    divider.Height(22);
    divider.CornerRadius({0.5, 0.5, 0.5, 0.5});
    divider.HorizontalAlignment(HorizontalAlignment::Left);
    divider.VerticalAlignment(VerticalAlignment::Center);
    divider.Visibility(Visibility::Collapsed);
    host.Children().Append(divider);
    capsule.Child(host);

    outDivider = divider;
    ApplyCapsuleBorderTheme(capsule, outDivider, theme);
    return capsule;
}

void AnimateVisualOpacity(const Comp::Visual& vis, float targetOpacity, int durationMs, int delayMs = 0) {
    if (!vis) return;
    try {
        auto comp = vis.Compositor();
        if (!comp) return;
        auto anim = comp.CreateScalarKeyFrameAnimation();
        anim.Duration(std::chrono::milliseconds(durationMs + delayMs));
        if (delayMs > 0) {
            const float delayFrac = static_cast<float>(delayMs) / static_cast<float>(durationMs + delayMs);
            const float curOp = vis.Opacity();
            anim.InsertKeyFrame(0.0f, curOp);
            anim.InsertKeyFrame(delayFrac, curOp);
        }
        auto easing = comp.CreateCubicBezierEasingFunction({0.25f, 0.1f}, {0.25f, 1.0f});
        anim.InsertKeyFrame(1.0f, targetOpacity, easing);
        vis.StartAnimation(L"Opacity", anim);
    } catch (...) {}
}

void AnimateHeaderModeMorph(FolderWidget& w, bool toBar, int durationMs, bool fromRest,
                            int customDelayMs = -1) {
    if (!w.anchorHost) return;
    try {
        auto hostVis = Hosting::ElementCompositionPreview::GetElementVisual(w.anchorHost);
        auto comp = hostVis.Compositor();
        if (!comp) return;
        w.headerMorphActive = true;
        const ULONGLONG now = GetTickCount64();
        auto easeOut = comp.CreateCubicBezierEasingFunction({0.22f, 1.0f}, {0.36f, 1.0f});
        auto easeInOut = comp.CreateCubicBezierEasingFunction({0.4f, 0.0f}, {0.2f, 1.0f});
        int maxDurMs = durationMs;

        if (w.barAccentPill) {
            w.barAccentPill.HorizontalAlignment(HorizontalAlignment::Left);
            w.barAccentPill.Margin({3.75, 0, 0, 0});
            w.barAccentPill.Visibility(Visibility::Visible);
            auto bVis = Hosting::ElementCompositionPreview::GetElementVisual(w.barAccentPill);
            bVis.CenterPoint({2.25f, 12.0f, 0.0f});
            auto bOp = comp.CreateScalarKeyFrameAnimation();
            auto bSc = comp.CreateVector3KeyFrameAnimation();
            if (toBar) {
                const int barHoldMs = (customDelayMs >= 0) ? customDelayMs : 0;
                const int barTotalMs = barHoldMs + durationMs;
                const float barHoldFrac = barTotalMs > 0 ? static_cast<float>(barHoldMs) / static_cast<float>(barTotalMs) : 0.0f;
                maxDurMs = (std::max)(maxDurMs, barTotalMs);
                bOp.Duration(std::chrono::milliseconds(barTotalMs));
                bSc.Duration(std::chrono::milliseconds(barTotalMs));
                if (fromRest) {
                    bVis.Opacity(0.0f);
                    bVis.Scale({1.0f, 0.35f, 1.0f});
                    bOp.InsertKeyFrame(0.0f, 0.0f);
                    bSc.InsertKeyFrame(0.0f, {1.0f, 0.35f, 1.0f});
                    if (barHoldMs > 0) {
                        bOp.InsertKeyFrame(barHoldFrac, 0.0f);
                        bSc.InsertKeyFrame(barHoldFrac, {1.0f, 0.35f, 1.0f});
                    }
                }
                bOp.InsertKeyFrame(1.0f, 1.0f, easeOut);
                bSc.InsertKeyFrame(1.0f, {1.0f, 1.0f, 1.0f}, easeOut);
            } else {
                // Delay [▌] -> [📁] expand morph until TaskbarElementAnimator shifts Beeper right
                // (~85ms), or start immediately (customDelayMs == 0) when last running app closes.
                const int barHoldMs = (customDelayMs >= 0) ? customDelayMs : (fromRest ? 85 : 0);
                const int barOutMs = barHoldMs + (customDelayMs >= 0 ? 130 : 100);
                const float barHoldFrac = barOutMs > 0 ? static_cast<float>(barHoldMs) / static_cast<float>(barOutMs) : 0.0f;
                maxDurMs = (std::max)(maxDurMs, barOutMs);
                bOp.Duration(std::chrono::milliseconds(barOutMs));
                bSc.Duration(std::chrono::milliseconds(barOutMs));
                if (fromRest) {
                    bVis.Opacity(1.0f);
                    bVis.Scale({1.0f, 1.0f, 1.0f});
                    bOp.InsertKeyFrame(0.0f, 1.0f);
                    bSc.InsertKeyFrame(0.0f, {1.0f, 1.0f, 1.0f});
                    if (barHoldMs > 0) {
                        bOp.InsertKeyFrame(barHoldFrac, 1.0f);
                        bSc.InsertKeyFrame(barHoldFrac, {1.0f, 1.0f, 1.0f});
                    }
                }
                bOp.InsertKeyFrame(1.0f, 0.0f, easeInOut);
                bSc.InsertKeyFrame(1.0f, {1.0f, 0.32f, 1.0f}, easeInOut);
            }
            bVis.StartAnimation(L"Opacity", bOp);
            bVis.StartAnimation(L"Scale", bSc);
        }

        if (w.folderIcon) {
            w.folderIcon.Visibility(Visibility::Visible);
            Hosting::ElementCompositionPreview::SetIsTranslationEnabled(w.folderIcon, true);
            auto iVis = Hosting::ElementCompositionPreview::GetElementVisual(w.folderIcon);
            const float ic = static_cast<float>(w.folderIconSize * 0.5);
            iVis.CenterPoint({ic, ic, 0.0f});
            auto iOp = comp.CreateScalarKeyFrameAnimation();
            auto iSc = comp.CreateVector3KeyFrameAnimation();
            if (toBar) {
                iOp.Duration(std::chrono::milliseconds(durationMs));
                iSc.Duration(std::chrono::milliseconds(durationMs));
                if (fromRest) {
                    iVis.Opacity(1.0f);
                    iVis.Scale({1.0f, 1.0f, 1.0f});
                    iOp.InsertKeyFrame(0.0f, 1.0f);
                    iSc.InsertKeyFrame(0.0f, {1.0f, 1.0f, 1.0f});
                }
                iOp.InsertKeyFrame(1.0f, 0.0f, easeInOut);
                iSc.InsertKeyFrame(1.0f, {0.55f, 0.55f, 1.0f}, easeInOut);
            } else {
                const int iconHoldMs = (customDelayMs >= 0) ? (customDelayMs + 30) : (fromRest ? 105 : 0);
                const int iconTotalMs = iconHoldMs + 195;
                const float iconHoldFrac = iconTotalMs > 0 ? static_cast<float>(iconHoldMs) / static_cast<float>(iconTotalMs) : 0.0f;
                maxDurMs = (std::max)(maxDurMs, iconTotalMs);
                iOp.Duration(std::chrono::milliseconds(iconTotalMs));
                iSc.Duration(std::chrono::milliseconds(iconTotalMs));
                if (fromRest) {
                    iVis.Opacity(0.0f);
                    iVis.Scale({0.58f, 0.58f, 1.0f});
                    iOp.InsertKeyFrame(0.0f, 0.0f);
                    iSc.InsertKeyFrame(0.0f, {0.58f, 0.58f, 1.0f});
                    if (iconHoldMs > 0) {
                        iOp.InsertKeyFrame(iconHoldFrac, 0.0f);
                        iSc.InsertKeyFrame(iconHoldFrac, {0.58f, 0.58f, 1.0f});
                    }
                    try { iVis.StopAnimation(L"Translation"); } catch (...) {}
                    iVis.Properties().InsertVector3(L"Translation", {-6.0f, 0.0f, 0.0f});
                    auto iTr = comp.CreateVector3KeyFrameAnimation();
                    iTr.Duration(std::chrono::milliseconds(iconTotalMs));
                    iTr.InsertKeyFrame(0.0f, {-6.0f, 0.0f, 0.0f});
                    if (iconHoldMs > 0) iTr.InsertKeyFrame(iconHoldFrac, {-6.0f, 0.0f, 0.0f});
                    iTr.InsertKeyFrame(1.0f, {0.0f, 0.0f, 0.0f}, easeOut);
                    iVis.StartAnimation(L"Translation", iTr);
                }
                iOp.InsertKeyFrame(1.0f, 1.0f, easeOut);
                iSc.InsertKeyFrame(1.0f, {1.0f, 1.0f, 1.0f}, easeOut);
            }
            iVis.StartAnimation(L"Opacity", iOp);
            iVis.StartAnimation(L"Scale", iSc);
        }

        w.headerMorphEndTick = (std::max)(w.headerMorphEndTick, now + static_cast<ULONGLONG>(maxDurMs) + 40);

        if (w.capsuleDividerVisual) {
            if (toBar || w.headerMode != FolderHeaderMode::ExpandedIcon) {
                if (fromRest) {
                    try { w.capsuleDividerVisual.StopAnimation(L"Opacity"); } catch (...) {}
                    w.capsuleDividerVisual.Opacity(w.headerMode == FolderHeaderMode::CollapsedIcon ? 0.0f : 1.0f);
                }
                AnimateVisualOpacity(w.capsuleDividerVisual, 0.0f, (std::min)(durationMs, 100), 0);
            } else {
                if (fromRest) {
                    try { w.capsuleDividerVisual.StopAnimation(L"Opacity"); } catch (...) {}
                    w.capsuleDividerVisual.Opacity(0.0f);
                }
                AnimateVisualOpacity(w.capsuleDividerVisual, 1.0f, 165, fromRest ? 125 : 0);
            }
        }
    } catch (...) {}
}

void ClearPrevFolderIcon(FolderWidget& w) {
    if (!w.prevFolderIcon) return;
    ResetCompositionVisual(w.prevFolderIcon, 1.0f);
    RemoveFromPanel(w.anchorHost, w.prevFolderIcon);
    w.prevFolderIcon = nullptr;
}

void AnimateBadgeTransition(const Border& badge, bool show, int delayMs = 0) {
    if (!badge) return;
    try {
        auto vis = Hosting::ElementCompositionPreview::GetElementVisual(badge);
        auto comp = vis.Compositor();
        if (!comp) return;
        const float cx = badge.ActualWidth() > 1.0 ? static_cast<float>(badge.ActualWidth() * 0.5) : 8.0f;
        const float cy = badge.ActualHeight() > 1.0 ? static_cast<float>(badge.ActualHeight() * 0.5) : 7.5f;
        vis.CenterPoint({cx, cy, 0.0f});
        auto easeOut = comp.CreateCubicBezierEasingFunction({0.22f, 1.0f}, {0.36f, 1.0f});
        auto easeIn = comp.CreateCubicBezierEasingFunction({0.4f, 0.0f}, {0.2f, 1.0f});

        try { vis.StopAnimation(L"Opacity"); } catch (...) {}
        try { vis.StopAnimation(L"Scale"); } catch (...) {}
        const int durMs = show ? 170 : 120;
        const int totalMs = durMs + delayMs;
        const float delayFrac = totalMs > 0 ? static_cast<float>(delayMs) / static_cast<float>(totalMs) : 0.0f;

        auto opAnim = comp.CreateScalarKeyFrameAnimation();
        auto scAnim = comp.CreateVector3KeyFrameAnimation();
        opAnim.Duration(std::chrono::milliseconds(totalMs));
        scAnim.Duration(std::chrono::milliseconds(totalMs));

        if (show) {
            vis.Opacity(0.0f);
            vis.Scale({0.55f, 0.55f, 1.0f});
            opAnim.InsertKeyFrame(0.0f, 0.0f);
            scAnim.InsertKeyFrame(0.0f, {0.55f, 0.55f, 1.0f});
            if (delayMs > 0) {
                opAnim.InsertKeyFrame(delayFrac, 0.0f);
                scAnim.InsertKeyFrame(delayFrac, {0.55f, 0.55f, 1.0f});
            }
            opAnim.InsertKeyFrame(1.0f, 1.0f, easeOut);
            scAnim.InsertKeyFrame(1.0f, {1.0f, 1.0f, 1.0f}, easeOut);
        } else {
            opAnim.InsertKeyFrame(1.0f, 0.0f, easeIn);
            scAnim.InsertKeyFrame(1.0f, {0.55f, 0.55f, 1.0f}, easeIn);
        }
        vis.StartAnimation(L"Opacity", opAnim);
        vis.StartAnimation(L"Scale", scAnim);
    } catch (...) {}
}

void StartFolderIconCrossfade(FolderWidget& w, const FrameworkElement& oldIcon,
                              bool expanding, int delayMs = 0) {
    if (!w.anchorHost || !w.folderIcon || !oldIcon || oldIcon == w.folderIcon) return;
    ClearPrevFolderIcon(w);
    try {
        w.anchorHost.Children().Clear();
        if (expanding) {
            // New empty 4-square icon underneath; old 2x2 mini-icons lift & dissolve off the top.
            w.anchorHost.Children().Append(w.folderIcon);
            w.anchorHost.Children().Append(oldIcon);
        } else {
            // Old empty 4-square icon underneath; incoming 2x2 mini-icons glide & settle on top.
            w.anchorHost.Children().Append(oldIcon);
            w.anchorHost.Children().Append(w.folderIcon);
        }
        if (w.barAccentPill) {
            w.barAccentPill.Visibility(Visibility::Collapsed);
            w.anchorHost.Children().Append(w.barAccentPill);
        }
        w.prevFolderIcon = oldIcon;
        w.folderIcon.Visibility(Visibility::Visible);
        oldIcon.Visibility(Visibility::Visible);

        const ULONGLONG now = GetTickCount64();
        w.folderIconTransitionEndTick = (std::max)(w.folderIconTransitionEndTick,
                                                   now + 260 + static_cast<ULONGLONG>(delayMs));

        auto newVis = Hosting::ElementCompositionPreview::GetElementVisual(w.folderIcon);
        auto oldVis = Hosting::ElementCompositionPreview::GetElementVisual(oldIcon);
        auto comp = newVis.Compositor();
        if (!comp) return;

        const float ic = static_cast<float>(w.folderIconSize * 0.5);
        newVis.CenterPoint({ic, ic, 0.0f});
        oldVis.CenterPoint({ic, ic, 0.0f});
        auto easeOut = comp.CreateCubicBezierEasingFunction({0.22f, 1.0f}, {0.36f, 1.0f});
        auto easeInOut = comp.CreateCubicBezierEasingFunction({0.4f, 0.0f}, {0.2f, 1.0f});

        if (expanding) {
            const int oldMoveMs = delayMs + 190;
            const float oldHold = delayMs > 0 ? static_cast<float>(delayMs) / static_cast<float>(oldMoveMs) : 0.0f;
            const int oldFadeMs = delayMs + 170;
            const float oldFadeHold = delayMs > 0 ? static_cast<float>(delayMs) / static_cast<float>(oldFadeMs) : 0.0f;
            const int newScaleMs = delayMs + 230;
            const float newScaleHold = delayMs > 0 ? static_cast<float>(delayMs) / static_cast<float>(newScaleMs) : 0.0f;
            const int newFadeMs = delayMs + 180;
            const float newFadeHold = delayMs > 0 ? static_cast<float>(delayMs) / static_cast<float>(newFadeMs) : 0.0f;

            Hosting::ElementCompositionPreview::SetIsTranslationEnabled(oldIcon, true);
            try { oldVis.StopAnimation(L"Translation"); } catch (...) {}
            try { oldVis.StopAnimation(L"Scale"); } catch (...) {}
            try { oldVis.StopAnimation(L"Opacity"); } catch (...) {}
            oldVis.Properties().InsertVector3(L"Translation", {0.0f, 0.0f, 0.0f});
            oldVis.Scale({1.0f, 1.0f, 1.0f});
            oldVis.Opacity(1.0f);

            auto oldTrans = comp.CreateVector3KeyFrameAnimation();
            oldTrans.Duration(std::chrono::milliseconds(oldMoveMs));
            oldTrans.InsertKeyFrame(0.0f, {0.0f, 0.0f, 0.0f});
            if (oldHold > 0.0f) oldTrans.InsertKeyFrame(oldHold, {0.0f, 0.0f, 0.0f});
            oldTrans.InsertKeyFrame(1.0f, {4.0f, 0.0f, 0.0f}, easeOut);

            auto oldScale = comp.CreateVector3KeyFrameAnimation();
            oldScale.Duration(std::chrono::milliseconds(oldMoveMs));
            oldScale.InsertKeyFrame(0.0f, {1.0f, 1.0f, 1.0f});
            if (oldHold > 0.0f) oldScale.InsertKeyFrame(oldHold, {1.0f, 1.0f, 1.0f});
            oldScale.InsertKeyFrame(1.0f, {0.94f, 0.94f, 1.0f}, easeOut);

            auto oldOp = comp.CreateScalarKeyFrameAnimation();
            oldOp.Duration(std::chrono::milliseconds(oldFadeMs));
            oldOp.InsertKeyFrame(0.0f, 1.0f);
            if (oldFadeHold > 0.0f) oldOp.InsertKeyFrame(oldFadeHold, 1.0f);
            oldOp.InsertKeyFrame(1.0f, 0.0f, easeInOut);

            oldVis.StartAnimation(L"Translation", oldTrans);
            oldVis.StartAnimation(L"Scale", oldScale);
            oldVis.StartAnimation(L"Opacity", oldOp);

            try { newVis.StopAnimation(L"Scale"); } catch (...) {}
            try { newVis.StopAnimation(L"Opacity"); } catch (...) {}
            newVis.Scale({0.96f, 0.96f, 1.0f});
            newVis.Opacity(0.0f);

            auto newScale = comp.CreateVector3KeyFrameAnimation();
            newScale.Duration(std::chrono::milliseconds(newScaleMs));
            newScale.InsertKeyFrame(0.0f, {0.96f, 0.96f, 1.0f});
            if (newScaleHold > 0.0f) newScale.InsertKeyFrame(newScaleHold, {0.96f, 0.96f, 1.0f});
            newScale.InsertKeyFrame(1.0f, {1.0f, 1.0f, 1.0f}, easeOut);

            auto newOp = comp.CreateScalarKeyFrameAnimation();
            newOp.Duration(std::chrono::milliseconds(newFadeMs));
            newOp.InsertKeyFrame(0.0f, 0.0f);
            if (newFadeHold > 0.0f) newOp.InsertKeyFrame(newFadeHold, 0.0f);
            newOp.InsertKeyFrame(1.0f, 1.0f, easeOut);

            newVis.StartAnimation(L"Scale", newScale);
            newVis.StartAnimation(L"Opacity", newOp);
        } else {
            const int oldFadeMs = delayMs + 160;
            const float oldHold = delayMs > 0 ? static_cast<float>(delayMs) / static_cast<float>(oldFadeMs) : 0.0f;
            const int newMoveMs = delayMs + 220;
            const float newHold = static_cast<float>(delayMs + 30) / static_cast<float>(newMoveMs);

            try { oldVis.StopAnimation(L"Scale"); } catch (...) {}
            try { oldVis.StopAnimation(L"Opacity"); } catch (...) {}
            oldVis.Scale({1.0f, 1.0f, 1.0f});
            oldVis.Opacity(1.0f);

            auto oldScale = comp.CreateVector3KeyFrameAnimation();
            oldScale.Duration(std::chrono::milliseconds(oldFadeMs));
            oldScale.InsertKeyFrame(0.0f, {1.0f, 1.0f, 1.0f});
            if (oldHold > 0.0f) oldScale.InsertKeyFrame(oldHold, {1.0f, 1.0f, 1.0f});
            oldScale.InsertKeyFrame(1.0f, {0.95f, 0.95f, 1.0f}, easeInOut);

            auto oldOp = comp.CreateScalarKeyFrameAnimation();
            oldOp.Duration(std::chrono::milliseconds(oldFadeMs));
            oldOp.InsertKeyFrame(0.0f, 1.0f);
            if (oldHold > 0.0f) oldOp.InsertKeyFrame(oldHold, 1.0f);
            oldOp.InsertKeyFrame(1.0f, 0.0f, easeInOut);

            oldVis.StartAnimation(L"Scale", oldScale);
            oldVis.StartAnimation(L"Opacity", oldOp);

            Hosting::ElementCompositionPreview::SetIsTranslationEnabled(w.folderIcon, true);
            try { newVis.StopAnimation(L"Translation"); } catch (...) {}
            try { newVis.StopAnimation(L"Scale"); } catch (...) {}
            try { newVis.StopAnimation(L"Opacity"); } catch (...) {}
            newVis.Properties().InsertVector3(L"Translation", {4.0f, 0.0f, 0.0f});
            newVis.Scale({0.94f, 0.94f, 1.0f});
            newVis.Opacity(0.0f);

            auto newTrans = comp.CreateVector3KeyFrameAnimation();
            newTrans.Duration(std::chrono::milliseconds(newMoveMs));
            newTrans.InsertKeyFrame(0.0f, {4.0f, 0.0f, 0.0f});
            newTrans.InsertKeyFrame(newHold, {4.0f, 0.0f, 0.0f});
            newTrans.InsertKeyFrame(1.0f, {0.0f, 0.0f, 0.0f}, easeOut);

            auto newScale = comp.CreateVector3KeyFrameAnimation();
            newScale.Duration(std::chrono::milliseconds(newMoveMs));
            newScale.InsertKeyFrame(0.0f, {0.94f, 0.94f, 1.0f});
            newScale.InsertKeyFrame(newHold, {0.94f, 0.94f, 1.0f});
            newScale.InsertKeyFrame(1.0f, {1.0f, 1.0f, 1.0f}, easeOut);

            auto newOp = comp.CreateScalarKeyFrameAnimation();
            newOp.Duration(std::chrono::milliseconds(newMoveMs));
            newOp.InsertKeyFrame(0.0f, 0.0f);
            newOp.InsertKeyFrame(newHold, 0.0f);
            newOp.InsertKeyFrame(1.0f, 1.0f, easeOut);

            newVis.StartAnimation(L"Translation", newTrans);
            newVis.StartAnimation(L"Scale", newScale);
            newVis.StartAnimation(L"Opacity", newOp);
        }
    } catch (...) {
        ClearPrevFolderIcon(w);
        ResetCompositionVisual(w.folderIcon, 1.0f);
    }
}

void ApplyHeaderModeVisuals(FolderWidget& w, FolderHeaderMode mode, ElementTheme theme,
                            bool preserveIconVisuals = false) {
    w.headerMode = mode;
    w.headerWidth = ResolveHeaderWidthForMode(mode, w.slotWidth, kBarHeaderWidth);
    w.headerMorphActive = false;
    const bool isBar = (mode == FolderHeaderMode::CollapsedBar);
    const bool isExpanded = (mode == FolderHeaderMode::ExpandedIcon);
    if (w.headerButton) {
        // When collapsed to an icon, let pointer/drag/click/context events pass through to
        // the underlying invisible spacer TaskListButton so native taskbar drag works cleanly.
        w.headerButton.IsHitTestVisible(mode != FolderHeaderMode::CollapsedIcon);
    }
    if (w.hoverPill) {
        w.hoverPill.Width(isBar ? 12.0 : 40.0);
        w.hoverPill.Height(isBar ? 36.0 : 40.0);
        w.hoverPill.Visibility(isExpanded ? Visibility::Collapsed : Visibility::Visible);
        if (isExpanded) {
            try {
                auto vis = Hosting::ElementCompositionPreview::GetElementVisual(w.hoverPill);
                try { vis.StopAnimation(L"Opacity"); } catch (...) {}
                vis.Opacity(0.0f);
            } catch (...) {}
        }
    }
    if (w.headerOutlineBorder) {
        w.headerOutlineBorder.Width(isBar ? 12.0 : 40.0);
        w.headerOutlineBorder.Height(40.0);
    }
    if (w.barAccentPill) {
        w.barAccentPill.HorizontalAlignment(HorizontalAlignment::Left);
        w.barAccentPill.VerticalAlignment(VerticalAlignment::Center);
        w.barAccentPill.Margin({3.75, 0, 0, 0});
        ApplyBarAccentTheme(w.barAccentPill, theme);
    }
    if (isBar && w.capsuleDividerVisual) {
        try { w.capsuleDividerVisual.StopAnimation(L"Opacity"); } catch (...) {}
        try { w.capsuleDividerVisual.Opacity(0.0f); } catch (...) {}
    }
    if (preserveIconVisuals && !isBar) {
        return;
    }
    ClearPrevFolderIcon(w);
    if (w.anchorHost) {
        w.anchorHost.Children().Clear();
        if (w.folderIcon) {
            w.folderIcon.Visibility(isBar ? Visibility::Collapsed : Visibility::Visible);
            ResetCompositionVisual(w.folderIcon, isBar ? 0.0f : 1.0f);
            w.anchorHost.Children().Append(w.folderIcon);
        }
        if (w.barAccentPill) {
            w.barAccentPill.Visibility(isBar ? Visibility::Visible : Visibility::Collapsed);
            ResetCompositionVisual(w.barAccentPill, isBar ? 1.0f : 0.0f);
            w.anchorHost.Children().Append(w.barAccentPill);
        }
    }
}

void UpdateFolderBadge(FolderWidget& w, const BadgeSummary& summary, ElementTheme theme,
                       bool animate = true, int showDelayMs = 0) {
    if (!w.badgeBorder || !w.badgeText) return;
    const bool compact = (w.headerMode == FolderHeaderMode::CollapsedBar);
    const bool wasInitialized = w.badgeInitialized;
    const bool prevCompact = w.lastBadgeCompact;
    const bool wasVisible = wasInitialized && (w.lastBadge.count > 0 || w.lastBadge.hasDot) && !w.badgeFadingOut;
    const bool wantVisible = (summary.count > 0 || summary.hasDot);
    if (wasInitialized && w.lastBadge == summary && w.lastBadgeTheme == theme &&
        w.lastBadgeCompact == compact && !w.badgeFadingOut) {
        return;
    }
    w.lastBadge = summary;
    w.lastBadgeTheme = theme;
    w.lastBadgeCompact = compact;
    w.badgeInitialized = true;
    const bool lightTheme = theme == ElementTheme::Light;
    if (wantVisible) {
        w.badgeFadingOut = false;
        w.badgeText.FontSize(10.0);
        if (summary.count > 0) {
            if (compact) {
                w.badgeBorder.HorizontalAlignment(HorizontalAlignment::Left);
                w.badgeBorder.VerticalAlignment(VerticalAlignment::Top);
                w.badgeBorder.Margin({6.0, 4.0, -36.0, 0.0});
            } else {
                w.badgeBorder.HorizontalAlignment(HorizontalAlignment::Right);
                w.badgeBorder.VerticalAlignment(VerticalAlignment::Top);
                w.badgeBorder.Margin({0.0, 4.0, 2.0, 0.0});
            }
            w.badgeBorder.Background(LookupThemeBrush(
                L"SystemFillColorAttentionBrush",
                lightTheme ? winrt::Windows::UI::Color{255, 0, 95, 184}
                           : winrt::Windows::UI::Color{255, 96, 205, 255}));
            w.badgeText.Foreground(LookupThemeBrush(
                L"TextOnAccentFillColorPrimaryBrush",
                lightTheme ? winrt::Windows::UI::Color{255, 255, 255, 255}
                           : winrt::Windows::UI::Color{255, 0, 0, 0}));
            w.badgeBorder.BorderBrush(SolidColorBrush(
                lightTheme ? winrt::Windows::UI::Color{170, 255, 255, 255}
                           : winrt::Windows::UI::Color{190, 24, 24, 24}));
            w.badgeBorder.BorderThickness({1, 1, 1, 1});
            w.badgeBorder.ClearValue(FrameworkElement::WidthProperty());
            w.badgeBorder.MinWidth(16);
            w.badgeBorder.Height(16);
            w.badgeBorder.Padding({4.0, 0, 4.0, 0});
            w.badgeBorder.CornerRadius({8.0, 8.0, 8.0, 8.0});
            const auto text = FormatBadgeCount(summary.count);
            if (w.badgeText.Text() != text) w.badgeText.Text(text);
            w.badgeText.Visibility(Visibility::Visible);
            w.badgeBorder.Visibility(Visibility::Visible);
        } else {
            if (compact) {
                w.badgeBorder.HorizontalAlignment(HorizontalAlignment::Left);
                w.badgeBorder.VerticalAlignment(VerticalAlignment::Top);
                w.badgeBorder.Margin({7.0, 7.0, -16.0, 0.0});
            } else {
                w.badgeBorder.HorizontalAlignment(HorizontalAlignment::Right);
                w.badgeBorder.VerticalAlignment(VerticalAlignment::Top);
                w.badgeBorder.Margin({0.0, 4.0, 2.0, 0.0});
            }
            w.badgeBorder.Background(LookupThemeBrush(
                L"SystemFillColorAttentionBrush",
                lightTheme ? winrt::Windows::UI::Color{255, 0, 95, 184}
                           : winrt::Windows::UI::Color{255, 96, 205, 255}));
            w.badgeBorder.BorderBrush(SolidColorBrush(
                lightTheme ? winrt::Windows::UI::Color{170, 255, 255, 255}
                           : winrt::Windows::UI::Color{190, 24, 24, 24}));
            w.badgeBorder.BorderThickness({1, 1, 1, 1});
            constexpr double dotSz = 8.0;
            w.badgeBorder.MinWidth(dotSz);
            w.badgeBorder.Width(dotSz);
            w.badgeBorder.Height(dotSz);
            w.badgeBorder.Padding({0, 0, 0, 0});
            w.badgeBorder.CornerRadius({dotSz * 0.5, dotSz * 0.5, dotSz * 0.5, dotSz * 0.5});
            w.badgeText.Text(L"");
            w.badgeText.Visibility(Visibility::Collapsed);
            w.badgeBorder.Visibility(Visibility::Visible);
        }
        if (animate && wasInitialized && (!wasVisible || prevCompact != compact)) {
            const int delay = !wasVisible ? showDelayMs : (std::max)(showDelayMs, 55);
            w.folderIconTransitionEndTick = (std::max)(w.folderIconTransitionEndTick,
                                                       GetTickCount64() + 185 + static_cast<ULONGLONG>(delay));
            AnimateBadgeTransition(w.badgeBorder, true, delay);
        } else {
            ResetCompositionVisual(w.badgeBorder, 1.0f);
        }
    } else if (animate && wasVisible && w.badgeBorder.Visibility() == Visibility::Visible) {
        w.badgeFadingOut = true;
        w.folderIconTransitionEndTick = (std::max)(w.folderIconTransitionEndTick, GetTickCount64() + 150);
        AnimateBadgeTransition(w.badgeBorder, false, 0);
    } else {
        w.badgeFadingOut = false;
        w.badgeText.Text(L"");
        w.badgeBorder.Visibility(Visibility::Collapsed);
        ResetCompositionVisual(w.badgeBorder, 1.0f);
    }
}

void RefreshMissingFolderIcons(FolderWidget& w, const std::vector<Task>& tasks) {
    if (w.headerMode == FolderHeaderMode::CollapsedBar) return;
    if (!w.folderIcon || w.appearance.style != IconStyle::Android) return;
    auto grid = w.folderIcon.try_as<Grid>();
    if (!grid) return;

    const size_t limit = std::min<size_t>(w.gridIds.size(), 4);
    bool needsRepair = false;
    for (size_t i = 0; i < limit; ++i) {
        if (i >= static_cast<size_t>(grid.Children().Size())) break;
        auto cell = grid.Children().GetAt(static_cast<uint32_t>(i)).try_as<Border>();
        if (!cell) continue;
        const auto cellId = cell.Tag() ? winrt::unbox_value_or<winrt::hstring>(cell.Tag(), L"") : winrt::hstring{};
        auto existingImg = cell.Child() ? cell.Child().try_as<Image>() : nullptr;
        const bool healthy = existingImg && IsImageSourceReady(existingImg.Source()) &&
                             existingImg.Visibility() == Visibility::Visible &&
                             existingImg.Opacity() > 0.5 && cellId == w.gridIds[i];
        if (!healthy) {
            needsRepair = true;
            break;
        }
    }
    if (!needsRepair) {
        w.missingIcons = false;
        w.iconRetries = 0;
        return;
    }

    const ULONGLONG now = GetTickCount64();
    if (now - w.lastIconRetryTick < 400) return;
    w.lastIconRetryTick = now;
    if (w.iconRetries >= 60) {
        w.missingIcons = false;
        return;
    }
    ++w.iconRetries;

    bool stillMissing = false;
    for (size_t i = 0; i < limit; ++i) {
        if (i >= static_cast<size_t>(grid.Children().Size())) break;
        auto cell = grid.Children().GetAt(static_cast<uint32_t>(i)).try_as<Border>();
        if (!cell) continue;
        const auto cellId = cell.Tag() ? winrt::unbox_value_or<winrt::hstring>(cell.Tag(), L"") : winrt::hstring{};
        auto existingImg = cell.Child() ? cell.Child().try_as<Image>() : nullptr;
        if (existingImg && IsImageSourceReady(existingImg.Source()) &&
            existingImg.Visibility() == Visibility::Visible &&
            existingImg.Opacity() > 0.5 && cellId == w.gridIds[i]) {
            continue;
        }
        cell.Tag(winrt::box_value(winrt::hstring(w.gridIds[i])));
        auto it = FindTask(tasks, w.gridIds[i]);
        if (it != tasks.end()) {
            if (auto src = AppImageSource(*it, 32)) {
                cell.Child(IconImage(src, w.folderIconSize * 0.42));
            } else {
                stillMissing = true;
            }
        } else {
            stillMissing = true;
        }
    }
    w.missingIcons = stillMissing;
    if (!stillMissing) w.iconRetries = 0;
}

FrameworkElement MakeTooltipContent(const Id& text) {
    StackPanel panel;
    TextBlock label;
    label.Text(text);
    panel.Children().Append(label);
    return panel;
}

bool RepeaterStaticRectInOverlay(const FrameworkElement& mainRepeater, Rect& outBounds) {
    if (!mainRepeater) return false;
    const double repW = mainRepeater.ActualWidth();
    const double repH = mainRepeater.ActualHeight();
    if (repW <= 0.0 || repH <= 0.0) return false;
    try {
        const Rect slot = LayoutInformation::GetLayoutSlot(mainRepeater);
        if (slot.Width <= 0.f || slot.Height <= 0.f) return false;
        const Thickness m = mainRepeater.Margin();
        double x = static_cast<double>(slot.X) + m.Left;
        double y = static_cast<double>(slot.Y) + m.Top;
        const double availW = static_cast<double>(slot.Width) - m.Left - m.Right;
        const double availH = static_cast<double>(slot.Height) - m.Top - m.Bottom;
        if (mainRepeater.HorizontalAlignment() == HorizontalAlignment::Center && availW > repW) {
            x += (availW - repW) * 0.5;
        } else if (mainRepeater.HorizontalAlignment() == HorizontalAlignment::Right && availW > repW) {
            x += (availW - repW);
        }
        if (mainRepeater.VerticalAlignment() == VerticalAlignment::Center && availH > repH) {
            y += (availH - repH) * 0.5;
        } else if (mainRepeater.VerticalAlignment() == VerticalAlignment::Bottom && availH > repH) {
            y += (availH - repH);
        }
        outBounds = {static_cast<float>(x), static_cast<float>(y),
                     static_cast<float>(repW), static_cast<float>(repH)};
        return true;
    } catch (...) {
        return false;
    }
}

bool StaticRectInDirectParent(const FrameworkElement& element, Rect& outBounds) {
    if (!element) return false;
    const double elW = element.ActualWidth();
    const double elH = element.ActualHeight();
    if (elW <= 0.0 || elH <= 0.0) return false;
    try {
        const Rect slot = LayoutInformation::GetLayoutSlot(element);
        if (slot.Width <= 0.f || slot.Height <= 0.f) return false;
        const Thickness m = element.Margin();
        double x = static_cast<double>(slot.X) + m.Left;
        double y = static_cast<double>(slot.Y) + m.Top;
        const double availW = static_cast<double>(slot.Width) - m.Left - m.Right;
        const double availH = static_cast<double>(slot.Height) - m.Top - m.Bottom;
        if (element.HorizontalAlignment() == HorizontalAlignment::Center && availW > elW) {
            x += (availW - elW) * 0.5;
        } else if (element.HorizontalAlignment() == HorizontalAlignment::Right && availW > elW) {
            x += (availW - elW);
        }
        if (element.VerticalAlignment() == VerticalAlignment::Center && availH > elH) {
            y += (availH - elH) * 0.5;
        } else if (element.VerticalAlignment() == VerticalAlignment::Bottom && availH > elH) {
            y += (availH - elH);
        }
        outBounds = {static_cast<float>(x), static_cast<float>(y),
                     static_cast<float>(elW), static_cast<float>(elH)};
        return true;
    } catch (...) {
        return false;
    }
}

bool UntransformedBoundsInOverlay(const FrameworkElement& element, Rect& outBounds) {
    if (!element || !g_overlay.parent || element.Visibility() != Visibility::Visible) return false;
    auto mainRepeater = g_overlay.mainRepeater.get();
    if (mainRepeater) {
        if (element == mainRepeater) {
            if (RepeaterStaticRectInOverlay(mainRepeater, outBounds)) return true;
        } else if (VisualTreeHelper::GetParent(element) != g_overlay.frontCanvas &&
                   VisualTreeHelper::GetParent(element) != g_overlay.backCanvas) {
            Rect repRect{};
            if (RepeaterStaticRectInOverlay(mainRepeater, repRect)) {
                Rect localInRep{};
                // Direct children of TaskbarFrameRepeater use GetLayoutSlot so stale
                // TransformToVisual caches right after resetting Dock RenderTransform can never
                // introduce spurious vertical/horizontal offsets.
                if (VisualTreeHelper::GetParent(element) == mainRepeater &&
                    StaticRectInDirectParent(element, localInRep)) {
                    outBounds = {repRect.X + localInRep.X, repRect.Y + localInRep.Y,
                                 localInRep.Width, localInRep.Height};
                    return true;
                }
                if (UntransformedBoundsIn(element, mainRepeater, localInRep)) {
                    outBounds = {repRect.X + localInRep.X, repRect.Y + localInRep.Y,
                                 localInRep.Width, localInRep.Height};
                    return true;
                }
            }
        }
    }
    return UntransformedBoundsIn(element, g_overlay.parent, outBounds);
}

void ElementWaveHorizontalSpan(const FrameworkElement& element,
                               double untransformedLeft,
                               double width,
                               double& outLeft,
                               double& outRight) {
    double scaleX = 1.0;
    double transX = 0.0;
    if (element) {
        try {
            if (auto tg = DockOwnedTransform(element)) {
                if (tg.Children().Size() >= 2) {
                    if (auto ws = tg.Children().GetAt(0).try_as<ScaleTransform>()) {
                        scaleX *= ws.ScaleX();
                    }
                    if (auto wt = tg.Children().GetAt(1).try_as<TranslateTransform>()) {
                        transX += wt.X();
                    }
                }
                if (tg.Children().Size() >= 3) {
                    if (auto bs = tg.Children().GetAt(2).try_as<ScaleTransform>()) {
                        scaleX *= bs.ScaleX();
                    }
                }
            }
        } catch (...) {}
    }
    const double center = untransformedLeft + width * 0.5 + transX;
    const double half = width * 0.5 * (std::max)(scaleX, 0.1);
    outLeft = center - half;
    outRight = center + half;
}

FrameworkElement FindRepeaterItem(const FrameworkElement& el, const FrameworkElement& mainRepeater) {
    if (!el || !mainRepeater) return nullptr;
    DependencyObject cur = el;
    while (cur) {
        DependencyObject par = VisualTreeHelper::GetParent(cur);
        if (par == mainRepeater) return cur.try_as<FrameworkElement>();
        cur = par;
    }
    return nullptr;
}

struct SlotMetrics {
    double width{44.0};
    double height{48.0};
    double gap{0.0};
};

SlotMetrics MeasureSlotMetrics(const std::vector<Task>& tasks) {
    SlotMetrics metrics;
    auto mainRepeater = g_overlay.mainRepeater.get();
    std::vector<double> xs;
    for (const auto& t : tasks) {
        if (!t.element || t.element.Visibility() != Visibility::Visible ||
            FindWidgetByTaskElement(t.element)) continue;
        const double w = t.element.ActualWidth();
        const double h = t.element.ActualHeight();
        if (w >= 36.0 && w <= 60.0 && h >= 36.0 && h <= 60.0) {
            metrics.width = w;
            metrics.height = h;
            bool gotX = false;
            if (mainRepeater) {
                if (auto item = FindRepeaterItem(t.element, mainRepeater)) {
                    try {
                        const Rect slot = LayoutInformation::GetLayoutSlot(item);
                        if (slot.Width > 0.f) {
                            xs.push_back(static_cast<double>(slot.X));
                            gotX = true;
                        }
                    } catch (...) {}
                }
            }
            if (!gotX) {
                Rect r{};
                if (UntransformedBoundsInOverlay(t.element, r)) {
                    xs.push_back(static_cast<double>(r.X));
                }
            }
        }
    }
    std::sort(xs.begin(), xs.end());
    metrics.gap = ResolveMinimumSlotGap(xs, metrics.width, 0.0);
    return metrics;
}

double ResolveFolderIconSize(const FrameworkElement& icon, IconStyle style) {
    const double baseSize = icon ? (std::min)(icon.ActualWidth(), icon.ActualHeight()) : 24.0;
    return style == IconStyle::Android
        ? std::clamp(baseSize > 0 && baseSize <= 32.0 ? baseSize + 4.0 : 28.0, 28.0, 34.0)
        : std::clamp(baseSize > 0 && baseSize <= 32.0 ? baseSize : 24.0, 24.0, 34.0);
}

void PositionCapsuleFromUnion(const Border& capsule, const Border& divider,
                              double minX, double minY, double maxX, double maxY,
                              double dividerX, bool valid) {
    if (!capsule) return;
    if (!valid || maxX <= minX || maxY <= minY) {
        if (capsule.Visibility() != Visibility::Collapsed) capsule.Visibility(Visibility::Collapsed);
        if (divider && divider.Visibility() != Visibility::Collapsed) divider.Visibility(Visibility::Collapsed);
        return;
    }
    const auto m = ComputeCapsuleBoxMetrics(minX, minY, maxX, maxY, dividerX);
    if (!(std::abs(Canvas::GetLeft(capsule) - m.left) <= 0.25)) Canvas::SetLeft(capsule, m.left);
    if (!(std::abs(Canvas::GetTop(capsule) - m.top) <= 0.25)) Canvas::SetTop(capsule, m.top);
    if (!(std::abs(capsule.Width() - m.width) <= 0.25)) capsule.Width(m.width);
    if (!(std::abs(capsule.Height() - m.height) <= 0.25)) capsule.Height(m.height);
    if (divider) {
        if (m.showDivider) {
            const auto cur = divider.Margin();
            if (std::abs(cur.Left - m.dividerOffset) > 0.25) {
                divider.Margin({m.dividerOffset, 0, 0, 0});
            }
            if (divider.Visibility() != Visibility::Visible) divider.Visibility(Visibility::Visible);
        } else if (divider.Visibility() != Visibility::Collapsed) {
            divider.Visibility(Visibility::Collapsed);
        }
    }
    if (capsule.Visibility() != Visibility::Visible) capsule.Visibility(Visibility::Visible);
}

bool ChildBelongsToWidget(const DependencyObject& child, const FrameworkElement& mainRepeater,
                          const FolderWidget& widget) {
    auto contains = [&](const FrameworkElement& el) {
        if (!el) return false;
        DependencyObject cur = el;
        while (cur) {
            if (cur == child) return true;
            if (cur == mainRepeater) break;
            cur = VisualTreeHelper::GetParent(cur);
        }
        return false;
    };
    if (contains(widget.primaryTaskElement)) return true;
    for (const auto& mt : widget.modifiedTasks) {
        if (contains(mt.element)) return true;
    }
    for (const auto& el : widget.inlineElements) {
        if (contains(el)) return true;
    }
    return false;
}

bool FindLeftNeighborByVisualX(const FolderWidget& widget, double expectedSlotLeft,
                               double& outRight, FrameworkElement& outNeighbor) {
    auto mainRepeater = g_overlay.mainRepeater.get();
    if (!mainRepeater || !widget.primaryTaskElement) return false;
    const int count = VisualTreeHelper::GetChildrenCount(mainRepeater);
    std::vector<VisualBoundsX> bounds;
    std::vector<FrameworkElement> elements;
    bounds.reserve(static_cast<size_t>(count));
    elements.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(mainRepeater, i).try_as<FrameworkElement>();
        if (!child || child.Visibility() != Visibility::Visible) continue;
        if (ChildBelongsToWidget(child, mainRepeater, widget)) continue;
        Rect r{};
        if (UntransformedBoundsInOverlay(child, r)) {
            bounds.push_back({static_cast<double>(r.X), static_cast<double>(r.X + r.Width)});
            elements.push_back(std::move(child));
        }
    }
    double bestRight = 0.0;
    if (!ResolveVisualLeftNeighbor(bounds, expectedSlotLeft, bestRight)) return false;
    for (size_t i = 0; i < bounds.size(); ++i) {
        if (bounds[i].left < expectedSlotLeft - 2.0 && std::abs(bounds[i].right - bestRight) < 1e-6) {
            outRight = bestRight;
            outNeighbor = elements[i];
            return true;
        }
    }
    return false;
}

bool FindRightNeighborByVisualX(const FolderWidget& widget, double folderRightX,
                                FrameworkElement& outNeighborItem, float& outLocalX) {
    auto mainRepeater = g_overlay.mainRepeater.get();
    if (!mainRepeater) return false;
    const int count = VisualTreeHelper::GetChildrenCount(mainRepeater);
    double bestLeft = 1e18;
    FrameworkElement bestItem{nullptr};
    float bestLocalX = 0.0f;
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(mainRepeater, i).try_as<FrameworkElement>();
        if (!child || child.Visibility() != Visibility::Visible) continue;
        if (ChildBelongsToWidget(child, mainRepeater, widget)) continue;
        Rect r{};
        if (!UntransformedBoundsInOverlay(child, r)) continue;
        if (static_cast<double>(r.X) < folderRightX - 4.0) continue;
        Rect localR{};
        if (!StaticRectInDirectParent(child, localR)) continue;
        if (static_cast<double>(r.X) < bestLeft) {
            bestLeft = static_cast<double>(r.X);
            bestItem = child;
            bestLocalX = localR.X;
        }
    }
    if (!bestItem) return false;
    outNeighborItem = std::move(bestItem);
    outLocalX = bestLocalX;
    return true;
}

void UpdateWidgetHeaderAnchorBinding(FolderWidget& w, const FrameworkElement& mainRepeater,
                                     const FrameworkElement& anchorEl, bool allowDuringDrag = false) {
    if (!w.headerButton) return;
    if ((g_drag.source && !allowDuringDrag) || !anchorEl || !w.capProps) {
        if (w.headerBoundActive) {
            try {
                auto hVis = Hosting::ElementCompositionPreview::GetElementVisual(w.headerButton);
                try { hVis.StopAnimation(L"Translation"); } catch (...) {}
                float3 existing{};
                if (hVis.Properties().TryGetVector3(L"Translation", existing) ==
                    Comp::CompositionGetValueStatus::Succeeded) {
                    hVis.Properties().InsertVector3(L"Translation", {0.f, 0.f, 0.f});
                }
            } catch (...) {}
            w.headerBoundActive = false;
            w.headerBoundAnchorKey = nullptr;
        }
        return;
    }
    try {
        auto anchorItem = FindRepeaterItem(anchorEl, mainRepeater);
        if (!anchorItem) anchorItem = anchorEl;
        Rect localRect{};
        if (!StaticRectInDirectParent(anchorItem, localRect)) return;
        w.capProps.InsertScalar(L"hdrAnchorRefX", static_cast<float>(localRect.X));
        void* anchorKey = CanonicalUnknown(anchorItem);
        if (w.headerBoundActive && w.headerBoundAnchorKey == anchorKey) return;

        Hosting::ElementCompositionPreview::SetIsTranslationEnabled(w.headerButton, true);
        auto hVis = Hosting::ElementCompositionPreview::GetElementVisual(w.headerButton);
        auto aVis = Hosting::ElementCompositionPreview::GetElementVisual(anchorItem);
        auto comp = hVis.Compositor();
        if (!comp) return;
        auto expr = comp.CreateExpressionAnimation(L"Vector3(aVis.Offset.X - p.hdrAnchorRefX, 0.0f, 0.0f)");
        expr.SetReferenceParameter(L"aVis", aVis);
        expr.SetReferenceParameter(L"p", w.capProps);
        hVis.StartAnimation(L"Translation", expr);
        w.headerBoundAnchorKey = anchorKey;
        w.headerBoundActive = true;
    } catch (...) {}
}

void ClearCollapseGhosts(FolderWidget& w) {
    bool hadAny = !w.collapseGhosts.empty() || w.headerCollapseGhost != nullptr;
    for (auto& g : w.collapseGhosts) {
        if (g.element) {
            ResetCompositionVisual(g.element, 1.0f);
            RemoveFromPanel(g_overlay.frontCanvas, g.element);
        }
    }
    w.collapseGhosts.clear();
    if (w.headerCollapseGhost) {
        ResetCompositionVisual(w.headerCollapseGhost, 1.0f);
        RemoveFromPanel(g_overlay.frontCanvas, w.headerCollapseGhost);
        w.headerCollapseGhost = nullptr;
    }
    w.collapseGhostEndTick = 0;
    if (hadAny || w.capCollapseRightLimited) {
        w.capCollapseRightLimited = false;
        if (w.capProps) {
            try { w.capProps.StopAnimation(L"animP"); } catch (...) {}
            try { w.capProps.InsertScalar(L"animP", 1.0f); } catch (...) {}
        }
        w.capExpressionsActive = false;
        w.capBoundMemberKeys.clear();
    }
}

FrameworkElement MakeTaskCollapseGhost(const Task& task, double slotW, double slotH,
                                       double iconSize, ElementTheme theme) {
    Grid host;
    host.Width(slotW);
    host.Height(slotH);
    host.IsHitTestVisible(false);

    if (auto source = AppImageSource(task, 32)) {
        auto img = IconImage(source, iconSize);
        img.HorizontalAlignment(HorizontalAlignment::Center);
        img.VerticalAlignment(VerticalAlignment::Center);
        host.Children().Append(img);
    }

    const auto badge = QueryTaskBadge(task);
    if (badge.count > 0 || badge.hasDot) {
        const bool lightTheme = theme == ElementTheme::Light;
        Border b;
        b.HorizontalAlignment(HorizontalAlignment::Right);
        b.VerticalAlignment(VerticalAlignment::Top);
        b.Margin({0, 4, 2, 0});
        b.IsHitTestVisible(false);
        b.Background(LookupThemeBrush(
            L"SystemFillColorAttentionBrush",
            lightTheme ? winrt::Windows::UI::Color{255, 0, 95, 184}
                       : winrt::Windows::UI::Color{255, 96, 205, 255}));
        b.BorderBrush(SolidColorBrush(
            lightTheme ? winrt::Windows::UI::Color{170, 255, 255, 255}
                       : winrt::Windows::UI::Color{190, 24, 24, 24}));
        b.BorderThickness({1, 1, 1, 1});
        if (badge.count > 0) {
            b.MinWidth(16);
            b.Height(16);
            b.Padding({4.0, 0, 4.0, 0});
            b.CornerRadius({8.0, 8.0, 8.0, 8.0});
            TextBlock tb;
            tb.FontSize(10.0);
            tb.HorizontalAlignment(HorizontalAlignment::Center);
            tb.VerticalAlignment(VerticalAlignment::Center);
            tb.Margin({0, -0.5, 0, 0});
            tb.Foreground(LookupThemeBrush(
                L"TextOnAccentFillColorPrimaryBrush",
                lightTheme ? winrt::Windows::UI::Color{255, 255, 255, 255}
                           : winrt::Windows::UI::Color{255, 0, 0, 0}));
            tb.Text(FormatBadgeCount(badge.count));
            b.Child(tb);
        } else {
            b.Width(8);
            b.Height(8);
            b.CornerRadius({4, 4, 4, 4});
        }
        host.Children().Append(b);
    }
    return host;
}

FrameworkElement MakeHeaderCollapseGhost(const FrameworkElement& themeSource,
                                         const FolderAppearance& appearance,
                                         const std::vector<Task>& tasks,
                                         double folderIconSize, double headerW, double slotH,
                                         ElementTheme theme) {
    Grid host;
    host.Width(headerW);
    host.Height(slotH);
    host.IsHitTestVisible(false);

    Folder emptyGrid;
    auto icon = FolderIcon(themeSource, emptyGrid, appearance, tasks, folderIconSize, nullptr);
    icon.IsHitTestVisible(false);
    icon.HorizontalAlignment(HorizontalAlignment::Center);
    icon.VerticalAlignment(VerticalAlignment::Center);
    host.Children().Append(icon);

    const bool light = theme == ElementTheme::Light;
    Border div;
    div.IsHitTestVisible(false);
    div.Width(1);
    div.Height(22);
    div.CornerRadius({0.5, 0.5, 0.5, 0.5});
    div.HorizontalAlignment(HorizontalAlignment::Right);
    div.VerticalAlignment(VerticalAlignment::Center);
    div.Background(SolidColorBrush(
        light ? winrt::Windows::UI::Color{60, 0, 0, 0}
              : winrt::Windows::UI::Color{72, 255, 255, 255}));
    host.Children().Append(div);
    return host;
}

void SyncWidgetCapsuleShapeVisual(FolderWidget& w, const FrameworkElement& mainRepeater,
                                  const FrameworkElement& leftNeighbor,
                                  double hdrWaveLeft, double hdrWaveRight, double headerTop,
                                  const std::vector<std::pair<FrameworkElement, double>>& members,
                                  ElementTheme theme, bool allowDuringDrag = false) {
    EnsureCapsuleShapeVisual(w, theme);
    if (!w.capsuleRootVisual || !w.capProps || !w.capRectShape || !w.capRectGeom) {
        if (w.capsuleBorder && w.capsuleBorder.Opacity() < 0.99) w.capsuleBorder.Opacity(1.0);
        return;
    }
    if ((g_drag.source && !allowDuringDrag) || (members.empty() && w.collapseGhosts.empty())) {
        try { w.capsuleRootVisual.IsVisible(false); } catch (...) {}
        if (w.capsuleBorder) w.capsuleBorder.Opacity(g_drag.source ? 1.0 : 0.0);
        return;
    }

    try {
        auto comp = w.capsuleRootVisual.Compositor();
        if (!comp) return;

        w.capProps.InsertScalar(L"hdrLeft", static_cast<float>(hdrWaveLeft));
        w.capProps.InsertScalar(L"hdrRight", static_cast<float>(hdrWaveRight));
        w.capProps.InsertScalar(L"top", static_cast<float>(headerTop));
        w.capProps.InsertScalar(L"height", static_cast<float>(w.slotHeight));

        FrameworkElement lnItem{nullptr};
        void* lnKey = nullptr;
        bool hasLn = false;
        if (leftNeighbor) {
            lnItem = FindRepeaterItem(leftNeighbor, mainRepeater);
            if (!lnItem) lnItem = leftNeighbor;
            Rect lnLocal{};
            if (StaticRectInDirectParent(lnItem, lnLocal)) {
                w.capProps.InsertScalar(L"lnRefX", static_cast<float>(lnLocal.X));
                lnKey = CanonicalUnknown(lnItem);
                hasLn = true;
            }
        }

        struct MemberBinding {
            FrameworkElement el{nullptr};
            FrameworkElement item{nullptr};
            float baseRight{};
            float refX{};
            void* key{nullptr};
            bool isGhost{};
        };
        std::vector<MemberBinding> bindings;
        bindings.reserve(members.size() + w.collapseGhosts.size());
        std::vector<void*> memberKeys;
        memberKeys.reserve(members.size() + w.collapseGhosts.size());
        for (const auto& [el, waveRight] : members) {
            if (!el) continue;
            auto item = FindRepeaterItem(el, mainRepeater);
            if (!item) item = el;
            Rect itemLocal{};
            if (!StaticRectInDirectParent(item, itemLocal)) continue;
            void* key = CanonicalUnknown(item);
            bindings.push_back({el, item, static_cast<float>(waveRight), static_cast<float>(itemLocal.X), key, false});
            memberKeys.push_back(key);
        }
        for (const auto& g : w.collapseGhosts) {
            if (!g.element) continue;
            void* key = CanonicalUnknown(g.element);
            bindings.push_back({g.element, nullptr, static_cast<float>(g.startRight), 0.0f, key, true});
            memberKeys.push_back(key);
        }

        for (size_t i = 0; i < bindings.size(); ++i) {
            const std::wstring idx = std::to_wstring(i);
            w.capProps.InsertScalar((L"m" + idx + L"Base").c_str(), bindings[i].baseRight);
            w.capProps.InsertScalar((L"m" + idx + L"RefX").c_str(), bindings[i].refX);
        }

        const bool needRebind = !w.capExpressionsActive ||
                                w.capBoundHasLeftNeighbor != hasLn ||
                                w.capBoundLeftNeighborKey != lnKey ||
                                w.capBoundMemberKeys != memberKeys;
        if (needRebind) {
            if (hasLn) {
                auto lnVis = Hosting::ElementCompositionPreview::GetElementVisual(lnItem);
                auto lnExpr = comp.CreateExpressionAnimation(L"lnVis.Offset.X - p.lnRefX");
                lnExpr.SetReferenceParameter(L"lnVis", lnVis);
                lnExpr.SetReferenceParameter(L"p", w.capProps);
                w.capProps.StartAnimation(L"lnDelta", lnExpr);
            } else {
                try { w.capProps.StopAnimation(L"lnDelta"); } catch (...) {}
                w.capProps.InsertScalar(L"lnDelta", 0.0f);
            }

            auto llExpr = comp.CreateExpressionAnimation(L"p.hdrLeft + p.lnDelta");
            llExpr.SetReferenceParameter(L"p", w.capProps);
            w.capProps.StartAnimation(L"liveLeft", llExpr);

            auto hrExpr = comp.CreateExpressionAnimation(L"p.hdrRight + p.lnDelta");
            hrExpr.SetReferenceParameter(L"p", w.capProps);
            w.capProps.StartAnimation(L"liveHdrR", hrExpr);

            for (size_t i = 0; i < bindings.size(); ++i) {
                const std::wstring idx = std::to_wstring(i);
                const std::wstring propName = L"m" + idx + L"R";
                w.capProps.InsertScalar(propName.c_str(), bindings[i].baseRight);

                Hosting::ElementCompositionPreview::SetIsTranslationEnabled(bindings[i].el, true);
                auto elVis = Hosting::ElementCompositionPreview::GetElementVisual(bindings[i].el);
                float3 existingTrans{};
                if (elVis.Properties().TryGetVector3(L"Translation", existingTrans) !=
                    Comp::CompositionGetValueStatus::Succeeded) {
                    elVis.Properties().InsertVector3(L"Translation", {0.f, 0.f, 0.f});
                }
                if (bindings[i].isGhost) {
                    const std::wstring exprStr =
                        L"p.m" + idx + L"Base + p.lnDelta + t.Translation.X";
                    auto mExpr = comp.CreateExpressionAnimation(exprStr.c_str());
                    mExpr.SetReferenceParameter(L"p", w.capProps);
                    mExpr.SetReferenceParameter(L"t", elVis.Properties());
                    w.capProps.StartAnimation(propName.c_str(), mExpr);
                } else {
                    auto itemVis = Hosting::ElementCompositionPreview::GetElementVisual(bindings[i].item);
                    const std::wstring exprStr =
                        L"p.m" + idx + L"Base + (v.Offset.X - p.m" + idx + L"RefX) + t.Translation.X";
                    auto mExpr = comp.CreateExpressionAnimation(exprStr.c_str());
                    mExpr.SetReferenceParameter(L"p", w.capProps);
                    mExpr.SetReferenceParameter(L"v", itemVis);
                    mExpr.SetReferenceParameter(L"t", elVis.Properties());
                    w.capProps.StartAnimation(propName.c_str(), mExpr);
                }
            }

            std::wstring rightExprStr = BuildLiveCapsuleRightExpression(bindings.size());
            if (w.capCollapseRightLimited) {
                rightExprStr = L"Min(" + rightExprStr +
                    L", p.liveLeft + p.collapseStartSpan + (p.collapseEndSpan - p.collapseStartSpan) * p.animP)";
            }
            auto rightExpr = comp.CreateExpressionAnimation(rightExprStr.c_str());
            rightExpr.SetReferenceParameter(L"p", w.capProps);
            w.capProps.StartAnimation(L"liveRight", rightExpr);

            auto offExpr = comp.CreateExpressionAnimation(L"Vector2(p.liveLeft + 1.5f, p.top + 3.5f)");
            offExpr.SetReferenceParameter(L"p", w.capProps);
            w.capRectShape.StartAnimation(L"Offset", offExpr);

            auto szExpr = comp.CreateExpressionAnimation(
                L"Vector2(Max(1.0f, (p.liveRight - p.liveLeft) - 3.0f), Max(1.0f, p.height - 7.0f))");
            szExpr.SetReferenceParameter(L"p", w.capProps);
            w.capRectGeom.StartAnimation(L"Size", szExpr);

            if (w.capsuleDividerVisual) {
                auto divExpr = comp.CreateExpressionAnimation(
                    L"Vector3(p.liveHdrR - 0.5f, p.top + (p.height - 22.0f) * 0.5f, 0.0f)");
                divExpr.SetReferenceParameter(L"p", w.capProps);
                w.capsuleDividerVisual.StartAnimation(L"Offset", divExpr);
            }

            w.capBoundMemberKeys = std::move(memberKeys);
            w.capBoundLeftNeighborKey = lnKey;
            w.capBoundHasLeftNeighbor = hasLn;
            w.capExpressionsActive = true;
        }

        w.capsuleRootVisual.IsVisible(true);
        if (w.capsuleBorder) {
            if (w.capsuleBorder.Opacity() > 0.01) w.capsuleBorder.Opacity(0.0);
            try {
                auto cbVis = Hosting::ElementCompositionPreview::GetElementVisual(w.capsuleBorder);
                if (cbVis.Opacity() > 0.005f) {
                    try { cbVis.StopAnimation(L"Opacity"); } catch (...) {}
                    cbVis.Opacity(0.0f);
                }
            } catch (...) {}
        }
    } catch (...) {
        if (w.capsuleBorder) {
            w.capsuleBorder.Opacity(1.0);
            try { Hosting::ElementCompositionPreview::GetElementVisual(w.capsuleBorder).Opacity(1.0f); } catch (...) {}
        }
    }
}

void FinishExpandVisuals(FolderWidget& w) {
    if (w.hasExpandClips) {
        for (const auto& el : w.inlineElements) {
            if (!el) continue;
            try {
                auto elVis = Hosting::ElementCompositionPreview::GetElementVisual(el);
                try { elVis.StopAnimation(L"Translation"); } catch (...) {}
                try { elVis.StopAnimation(L"Opacity"); } catch (...) {}
                float3 existingTrans{};
                if (elVis.Properties().TryGetVector3(L"Translation", existingTrans) ==
                    Comp::CompositionGetValueStatus::Succeeded) {
                    elVis.Properties().InsertVector3(L"Translation", {0.f, 0.f, 0.f});
                }
                elVis.Opacity(1.0f);
                elVis.Clip(nullptr);
            } catch (...) {}
        }
        if (w.capProps) {
            try { w.capProps.StopAnimation(L"animP"); } catch (...) {}
            try { w.capProps.InsertScalar(L"animP", 1.0f); } catch (...) {}
        }
        w.hasExpandClips = false;
    }
}

void SetCapsuleDragRenderMode(bool dragging) {
    for (auto& w : g_widgets) {
        try {
            if (dragging) {
                ClearCollapseGhosts(w);
                FinishExpandVisuals(w);
                if (w.capsuleRootVisual) w.capsuleRootVisual.IsVisible(false);
                if (w.capsuleBorder) {
                    w.capsuleBorder.Opacity(1.0);
                    try {
                        auto cbVis = Hosting::ElementCompositionPreview::GetElementVisual(w.capsuleBorder);
                        try { cbVis.StopAnimation(L"Opacity"); } catch (...) {}
                        cbVis.Opacity(1.0f);
                    } catch (...) {}
                }
                const bool keepCollapsedSpacerBinding =
                    w.primaryIsSpacer && w.folderNumber != g_drag.draggingCollapsedFolder;
                if (w.headerBoundActive && w.headerButton && !keepCollapsedSpacerBinding) {
                    auto hVis = Hosting::ElementCompositionPreview::GetElementVisual(w.headerButton);
                    try { hVis.StopAnimation(L"Translation"); } catch (...) {}
                    float3 existing{};
                    if (hVis.Properties().TryGetVector3(L"Translation", existing) ==
                        Comp::CompositionGetValueStatus::Succeeded) {
                        hVis.Properties().InsertVector3(L"Translation", {0.f, 0.f, 0.f});
                    }
                    w.headerBoundActive = false;
                    w.headerBoundAnchorKey = nullptr;
                }
            } else {
                if (w.capsuleBorder && w.capsuleRootVisual) {
                    w.capsuleBorder.Opacity(0.0);
                    try {
                        auto cbVis = Hosting::ElementCompositionPreview::GetElementVisual(w.capsuleBorder);
                        try { cbVis.StopAnimation(L"Opacity"); } catch (...) {}
                        cbVis.Opacity(0.0f);
                    } catch (...) {}
                }
            }
        } catch (...) {}
    }
}

void SyncOverlayGeometry() {
    if (g_drag.source) return;
    if (!g_overlay.parent || !g_overlay.backCanvas || !g_overlay.frontCanvas) return;
    auto mainRepeater = g_overlay.mainRepeater.get();
    Rect repeaterBounds{};
    const bool hasRepeater = mainRepeater && UntransformedBoundsInOverlay(mainRepeater, repeaterBounds);
    const ULONGLONG now = GetTickCount64();

    for (auto& w : g_widgets) {
        if (!w.headerButton || !w.primaryTaskElement) continue;
        Rect primaryRect{};
        if (!UntransformedBoundsInOverlay(w.primaryTaskElement, primaryRect)) {
            const bool repeaterHidden = !mainRepeater ||
                                        mainRepeater.Visibility() != Visibility::Visible ||
                                        mainRepeater.ActualHeight() <= 0.0;
            if (!repeaterHidden) {
                if (w.headerButton.Visibility() != Visibility::Collapsed) {
                    w.headerButton.Visibility(Visibility::Collapsed);
                }
                if (!w.collapsing && w.capsuleBorder && w.capsuleBorder.Visibility() != Visibility::Collapsed) {
                    w.capsuleBorder.Visibility(Visibility::Collapsed);
                }
                if (!w.collapsing && w.capsuleRootVisual) {
                    try { w.capsuleRootVisual.IsVisible(false); } catch (...) {}
                }
            }
            continue;
        }

        const double rawRepeaterLeft = hasRepeater ? static_cast<double>(repeaterBounds.X) : 0.0;
        const bool anchorLocked = w.collapsing || (now < w.anchorLockUntilTick);
        bool hasPrev = false;
        double prevRight = 0.0;
        bool resolvedFromLock = false;
        FrameworkElement resolvedLeftNeighbor{nullptr};

        if (anchorLocked && w.leftNeighborValid) {
            if (w.anchoredToRepeaterStart) {
                hasPrev = false;
                resolvedFromLock = true;
            } else if (auto ln = w.leftNeighbor.get(); ln && ln.Visibility() == Visibility::Visible) {
                Rect lnRect{};
                if (UntransformedBoundsInOverlay(ln, lnRect)) {
                    hasPrev = true;
                    prevRight = static_cast<double>(lnRect.X + lnRect.Width);
                    resolvedLeftNeighbor = ln;
                    resolvedFromLock = true;
                }
            }
        }

        if (!resolvedFromLock) {
            const double expectedSlotLeft =
                w.primaryIsSpacer ? static_cast<double>(primaryRect.X)
                                  : (static_cast<double>(primaryRect.X) - w.addedLeftMargin);
            FrameworkElement bestNeighbor{nullptr};
            hasPrev = FindLeftNeighborByVisualX(w, expectedSlotLeft, prevRight, bestNeighbor);
            w.leftNeighbor = bestNeighbor ? winrt::make_weak(bestNeighbor) : winrt::weak_ref<FrameworkElement>{};
            w.leftNeighborValid = true;
            w.anchoredToRepeaterStart = !hasPrev;
            resolvedLeftNeighbor = bestNeighbor;
            if (!hasPrev && !w.hasRepeaterLeftInset && hasRepeater) {
                w.repeaterLeftInset = expectedSlotLeft - rawRepeaterLeft;
                w.hasRepeaterLeftInset = true;
            }
        }

        const double effectiveRepeaterLeft =
            rawRepeaterLeft + (!hasPrev && w.hasRepeaterLeftInset ? w.repeaterLeftInset : 0.0);
        const bool selfTransitioning =
            w.collapsing || !w.collapseGhosts.empty() || w.headerCollapseGhost != nullptr ||
            now < w.expandingEndTick || now < w.anchorLockUntilTick ||
            now < w.capsuleFadeOutEndTick;
        const double headerLeft = selfTransitioning
            ? ResolveStationaryFolderLeft(effectiveRepeaterLeft, hasPrev, prevRight, w.slotGap)
            : static_cast<double>(primaryRect.X) - w.addedLeftMargin;
        const double headerTop = static_cast<double>(primaryRect.Y);

        bool frontCanvasDirty = false;
        if (std::abs(headerLeft - w.lastHeaderLeft) > 0.25) {
            Canvas::SetLeft(w.headerButton, headerLeft);
            w.lastHeaderLeft = headerLeft;
            frontCanvasDirty = true;
            DockMarkDirty();
        }
        if (std::abs(headerTop - w.lastHeaderTop) > 0.25) {
            Canvas::SetTop(w.headerButton, headerTop);
            w.lastHeaderTop = headerTop;
            frontCanvasDirty = true;
        }
        if (!(std::abs(w.headerButton.Width() - w.headerWidth) <= 0.25)) {
            w.headerButton.Width(w.headerWidth);
            frontCanvasDirty = true;
        }
        if (!(std::abs(w.headerButton.Height() - w.slotHeight) <= 0.25)) {
            w.headerButton.Height(w.slotHeight);
            frontCanvasDirty = true;
        }
        if (w.headerButton.Visibility() != Visibility::Visible) {
            w.headerButton.Visibility(Visibility::Visible);
            frontCanvasDirty = true;
            DockMarkDirty();
        }
        if (frontCanvasDirty) {
            try { g_overlay.frontCanvas.UpdateLayout(); } catch (...) {}
        }

        const auto theme = w.primaryTaskElement.ActualTheme();
        EnsureCapsuleShapeVisual(w, theme);
        if (w.lastHoverTheme != theme) {
            w.lastHoverTheme = theme;
            ApplyHoverPillTheme(w.hoverPill, theme);
            ApplyBarAccentTheme(w.barAccentPill, theme);
        }
        if (w.lastCapsuleTheme != theme) {
            w.lastCapsuleTheme = theme;
            ApplyCapsuleBorderTheme(w.capsuleBorder, w.capsuleDivider, theme,
                                    w.capFillBrush, w.capStrokeBrush, w.capDivBrush);
        }

        FrameworkElement liveAnchor = resolvedLeftNeighbor;
        if (ShouldAnchorWidgetToPrimary(w.primaryIsSpacer, selfTransitioning) && w.primaryTaskElement) {
            liveAnchor = w.primaryTaskElement;
        }
        if (mainRepeater) {
            // During self transitions, anchor to the stationary left neighbor so headerButton
            // never inherits primaryTaskElement's margin-change delta. For any non-transitioning
            // folder (spacer, CollapsedBar, or ExpandedIcon), anchor to primaryTaskElement so the
            // whole folder glides rigidly with TaskbarElementAnimator when sibling folders toggle.
            UpdateWidgetHeaderAnchorBinding(w, mainRepeater, liveAnchor);
        }

        if (!w.collapsing && (!w.collapseGhosts.empty() || w.headerCollapseGhost) &&
            now >= w.collapseGhostEndTick) {
            ClearCollapseGhosts(w);
        }

        if (!w.collapsing && w.collapseGhosts.empty() && !w.headerCollapseGhost && w.headerMorphActive &&
            now >= w.headerMorphEndTick && now >= w.expandingEndTick + 40) {
            const bool isBar = (w.headerMode == FolderHeaderMode::CollapsedBar);
            if (w.folderIcon) {
                w.folderIcon.Visibility(isBar ? Visibility::Collapsed : Visibility::Visible);
                ResetCompositionVisual(w.folderIcon, isBar ? 0.0f : 1.0f);
            }
            if (w.barAccentPill) {
                w.barAccentPill.Visibility(isBar ? Visibility::Visible : Visibility::Collapsed);
                ResetCompositionVisual(w.barAccentPill, isBar ? 1.0f : 0.0f);
            }
            w.headerMorphActive = false;
        }

        if (!w.collapsing && w.collapseGhosts.empty() && !w.headerCollapseGhost && now >= w.folderIconTransitionEndTick) {
            if (w.prevFolderIcon) {
                ClearPrevFolderIcon(w);
                if (w.folderIcon && w.headerMode != FolderHeaderMode::CollapsedBar) {
                    ResetCompositionVisual(w.folderIcon, 1.0f);
                }
            }
            if (w.badgeFadingOut && w.badgeBorder) {
                w.badgeFadingOut = false;
                if (w.badgeText) w.badgeText.Text(L"");
                w.badgeBorder.Visibility(Visibility::Collapsed);
                ResetCompositionVisual(w.badgeBorder, 1.0f);
            }
        }

        if (w.collapsing) continue;
        if (w.inlineElements.empty() && w.collapseGhosts.empty()) {
            PositionCapsuleFromUnion(w.capsuleBorder, w.capsuleDivider, 0, 0, 0, 0, 0, false);
            if (w.capsuleRootVisual && now >= w.capsuleFadeOutEndTick) {
                try {
                    try { w.capsuleRootVisual.StopAnimation(L"Opacity"); } catch (...) {}
                    w.capsuleRootVisual.Opacity(1.0f);
                    w.capsuleRootVisual.IsVisible(false);
                } catch (...) {}
                w.capsuleFadeOutEndTick = 0;
            }
            continue;
        }

        double hdrWaveLeft = 0.0;
        double hdrWaveRight = 0.0;
        ElementWaveHorizontalSpan(w.headerButton, headerLeft, w.headerWidth, hdrWaveLeft, hdrWaveRight);
        double minX = hdrWaveLeft;
        double maxX = hdrWaveRight;
        std::vector<std::pair<FrameworkElement, double>> liveMembers;
        liveMembers.reserve(w.inlineElements.size());
        for (const auto& el : w.inlineElements) {
            Rect r{};
            if (!UntransformedBoundsInOverlay(el, r)) continue;
            double elLeft = 0.0;
            double elRight = 0.0;
            ElementWaveHorizontalSpan(el, static_cast<double>(r.X), static_cast<double>(r.Width), elLeft, elRight);
            minX = (std::min)(minX, elLeft);
            maxX = (std::max)(maxX, elRight);
            liveMembers.emplace_back(el, elRight);
        }
        const double dividerX = (w.headerMode == FolderHeaderMode::ExpandedIcon) ? hdrWaveRight : 0.0;
        PositionCapsuleFromUnion(w.capsuleBorder, w.capsuleDivider,
                                 minX, headerTop, maxX, headerTop + w.slotHeight, dividerX,
                                 !w.inlineElements.empty());
        if (mainRepeater) {
            SyncWidgetCapsuleShapeVisual(w, mainRepeater, liveAnchor,
                                         hdrWaveLeft, hdrWaveRight, headerTop, liveMembers, theme);
        }

        if (!w.collapsing && w.collapseGhosts.empty() && !w.headerCollapseGhost && now >= w.expandingEndTick + 40) {
            if (w.capsuleRootVisual) {
                try {
                    if (w.capsuleRootVisual.Opacity() < 0.995f) {
                        try { w.capsuleRootVisual.StopAnimation(L"Opacity"); } catch (...) {}
                        w.capsuleRootVisual.Opacity(1.0f);
                    }
                } catch (...) {}
            }
            if (w.capsuleDividerVisual) {
                try {
                    const float wantDivOp = (w.headerMode == FolderHeaderMode::ExpandedIcon) ? 1.0f : 0.0f;
                    if (std::abs(w.capsuleDividerVisual.Opacity() - wantDivOp) > 0.005f) {
                        try { w.capsuleDividerVisual.StopAnimation(L"Opacity"); } catch (...) {}
                        w.capsuleDividerVisual.Opacity(wantDivOp);
                    }
                } catch (...) {}
            }
            if (w.capsuleBorder) {
                try {
                    auto capVis = Hosting::ElementCompositionPreview::GetElementVisual(w.capsuleBorder);
                    const auto sc = capVis.Scale();
                    const float wantBorderOp = (w.capsuleRootVisual && !g_drag.source) ? 0.0f : 1.0f;
                    if (std::abs(sc.x - 1.0f) > 0.005f || std::abs(sc.y - 1.0f) > 0.005f ||
                        std::abs(capVis.Opacity() - wantBorderOp) > 0.005f) {
                        ResetCompositionVisual(w.capsuleBorder, wantBorderOp);
                    }
                } catch (...) {}
            }
            FinishExpandVisuals(w);
        }
    }
}

void ApplyFolders(bool forceLayout = false);

void AttachFolderRightEdgeClip(const FolderWidget& w, const FrameworkElement& el,
                               const Comp::Compositor& compositor, const Comp::Visual& elVis) {
    auto mainRepeater = g_overlay.mainRepeater.get();
    if (!mainRepeater || !el || !compositor || !elVis) return;
    Rect repeaterBounds{};
    if (!UntransformedBoundsInOverlay(mainRepeater, repeaterBounds)) return;
    const double folderLeft = (w.lastHeaderLeft > -1e8) ? w.lastHeaderLeft : 0.0;
    const float folderRightInRepeater =
        static_cast<float>((folderLeft + w.headerWidth) - static_cast<double>(repeaterBounds.X));
    try {
        float3 existingTrans{};
        if (elVis.Properties().TryGetVector3(L"Translation", existingTrans) !=
            Comp::CompositionGetValueStatus::Succeeded) {
            elVis.Properties().InsertVector3(L"Translation", {0.f, 0.f, 0.f});
        }

        auto clip = compositor.CreateInsetClip();
        clip.TopInset(-32.f);
        clip.BottomInset(-32.f);
        clip.RightInset(-32.f);
        clip.LeftInset(0.f);

        auto item = FindRepeaterItem(el, mainRepeater);
        const bool hasLnDelta = (w.capProps != nullptr);
        std::wstring rightExpr = hasLnDelta ? L"(folderRight + p.lnDelta)" : L"folderRight";
        Comp::ExpressionAnimation expr{nullptr};
        if (item && item != el) {
            auto itemVis = Hosting::ElementCompositionPreview::GetElementVisual(item);
            const std::wstring exprStr =
                L"Max(0.0f, " + rightExpr + L" - (itemVis.Offset.X + elVis.Offset.X + elProps.Translation.X))";
            expr = compositor.CreateExpressionAnimation(exprStr.c_str());
            expr.SetReferenceParameter(L"itemVis", itemVis);
        } else {
            const std::wstring exprStr =
                L"Max(0.0f, " + rightExpr + L" - (elVis.Offset.X + elProps.Translation.X))";
            expr = compositor.CreateExpressionAnimation(exprStr.c_str());
        }
        expr.SetScalarParameter(L"folderRight", folderRightInRepeater);
        if (hasLnDelta) expr.SetReferenceParameter(L"p", w.capProps);
        expr.SetReferenceParameter(L"elVis", elVis);
        expr.SetReferenceParameter(L"elProps", elVis.Properties());
        clip.StartAnimation(L"LeftInset", expr);
        elVis.Clip(clip);
    } catch (...) {}
}

void StartExpandCompositionAnimation(
    FolderWidget& w, const Folder& prevInlineIds, double prevInlineCount,
    FolderHeaderMode prevHeaderMode, const FrameworkElement& prevIconForCrossfade = nullptr,
    const FrameworkElement& prevRightNeighborItem = nullptr, float prevRightNeighborStartX = 0.0f,
    const std::unordered_map<void*, float>& prevSurvivingLocalX = {}, double oldFolderRight = 0.0) {
    if (!w.headerButton || w.inlineElements.empty()) return;
    const ULONGLONG now = GetTickCount64();
    w.expandingHoldEndTick = now + 95;
    w.expandingEndTick = now + 440;
    w.anchorLockUntilTick = now + 500;
    w.capsuleFadeOutEndTick = 0;
    w.toggleMouseX = g_dock.lastMouseX;
    w.toggleLeftFreeze = true;
    DockResetIdleBounce();
    DockMarkDirty();
    const double step = w.slotWidth + w.slotGap;
    try {
        auto headerVis = Hosting::ElementCompositionPreview::GetElementVisual(w.headerButton);
        auto compositor = headerVis.Compositor();
        if (!compositor) return;

        auto mainRepeater = g_overlay.mainRepeater.get();
        double newFolderRight = (w.lastHeaderLeft > -1e8) ? (w.lastHeaderLeft + w.headerWidth) : 0.0;
        std::vector<float> memberNewLocalX(w.inlineElements.size(), 0.0f);
        std::vector<bool> memberHasLocalX(w.inlineElements.size(), false);
        std::vector<float> memberSurvShift(w.inlineElements.size(), 0.0f);
        for (size_t k = 0; k < w.inlineElements.size(); ++k) {
            const auto& el = w.inlineElements[k];
            if (!el) continue;
            Rect r{};
            if (UntransformedBoundsInOverlay(el, r)) {
                newFolderRight = (std::max)(newFolderRight, static_cast<double>(r.X + r.Width));
            }
            if (mainRepeater) {
                auto item = FindRepeaterItem(el, mainRepeater);
                if (!item) item = el;
                Rect lr{};
                if (StaticRectInDirectParent(item, lr)) {
                    memberNewLocalX[k] = lr.X;
                    memberHasLocalX[k] = true;
                    if (void* key = CanonicalUnknown(el)) {
                        if (auto it = prevSurvivingLocalX.find(key); it != prevSurvivingLocalX.end()) {
                            memberSurvShift[k] = lr.X - it->second;
                        }
                    }
                }
            }
        }

        size_t newMemberCount = 0;
        for (size_t k = 0; k < w.inlineElements.size() && k < w.inlineIds.size(); ++k) {
            if (std::ranges::find(prevInlineIds, w.inlineIds[k]) == prevInlineIds.end()) ++newMemberCount;
        }
        double totalExpandSpan = (oldFolderRight > 0.0 && newFolderRight > oldFolderRight + 2.0)
                                     ? (newFolderRight - oldFolderRight)
                                     : static_cast<double>(newMemberCount) * step;

        FrameworkElement driverItem{nullptr};
        float driverStartX = 0.0f;
        float driverDeltaX = 0.0f;
        if (prevRightNeighborItem && mainRepeater) {
            Rect rnAfter{};
            if (StaticRectInDirectParent(prevRightNeighborItem, rnAfter)) {
                const float dx = rnAfter.X - prevRightNeighborStartX;
                if (dx > 4.0f) {
                    driverItem = prevRightNeighborItem;
                    driverStartX = prevRightNeighborStartX;
                    driverDeltaX = dx;
                }
            }
        }
        if (!driverItem && mainRepeater) {
            for (size_t k = 0; k < w.inlineElements.size(); ++k) {
                if (memberSurvShift[k] > 4.0f) {
                    auto item = FindRepeaterItem(w.inlineElements[k], mainRepeater);
                    if (!item) item = w.inlineElements[k];
                    driverItem = item;
                    driverStartX = memberNewLocalX[k] - memberSurvShift[k];
                    driverDeltaX = memberSurvShift[k];
                    break;
                }
            }
        }

        const bool hasLiveDriver = (driverItem != nullptr && w.capProps != nullptr &&
                                    driverDeltaX > 4.0f && totalExpandSpan > 4.0);
        if (hasLiveDriver) {
            try { w.capProps.StopAnimation(L"animP"); } catch (...) {}
            w.capProps.InsertScalar(L"animRnStart", driverStartX);
            w.capProps.InsertScalar(L"animRnDelta", driverDeltaX);
            w.capProps.InsertScalar(L"animP", 0.0f);
            auto rnVis = Hosting::ElementCompositionPreview::GetElementVisual(driverItem);
            auto animPExpr = compositor.CreateExpressionAnimation(
                L"Clamp((rnVis.Offset.X - p.animRnStart) / p.animRnDelta, 0.0f, 1.0f)");
            animPExpr.SetReferenceParameter(L"rnVis", rnVis);
            animPExpr.SetReferenceParameter(L"p", w.capProps);
            w.capProps.StartAnimation(L"animP", animPExpr);
        }

        // Fitted to Windows 11 TaskbarElementAnimator (300ms, CubicBezier(0.30, 0.10, 0.00, 1.00))
        // as fallback when the folder is the rightmost taskbar item with no moving right neighbor.
        auto slideEasing = compositor.CreateCubicBezierEasingFunction({0.30f, 0.10f}, {0.00f, 1.0f});
        constexpr float kHoldFrac = 0.23f;
        const auto totalDuration = std::chrono::milliseconds(375);
        bool anyNew = false;

        for (size_t k = 0; k < w.inlineElements.size() && k < w.inlineIds.size(); ++k) {
            const auto& id = w.inlineIds[k];
            if (std::ranges::find(prevInlineIds, id) != prevInlineIds.end()) continue;
            const auto& el = w.inlineElements[k];
            if (!el) continue;

            float slideDist = static_cast<float>(totalExpandSpan);
            for (size_t j = k + 1; j < w.inlineElements.size(); ++j) {
                if (memberSurvShift[j] > 4.0f) {
                    slideDist = memberSurvShift[j];
                    break;
                }
            }
            if (slideDist < 4.0f) slideDist = static_cast<float>((k + 1) * step);

            Hosting::ElementCompositionPreview::SetIsTranslationEnabled(el, true);
            auto vis = Hosting::ElementCompositionPreview::GetElementVisual(el);
            try { vis.StopAnimation(L"Translation"); } catch (...) {}
            try { vis.StopAnimation(L"Opacity"); } catch (...) {}

            const float3 startTrans{-slideDist, 0.f, 0.f};
            const float3 endTrans{0.f, 0.f, 0.f};
            vis.Properties().InsertVector3(L"Translation", startTrans);
            vis.Opacity(0.0f);
            AttachFolderRightEdgeClip(w, el, compositor, vis);

            if (hasLiveDriver) {
                auto transExpr = compositor.CreateExpressionAnimation(
                    L"Vector3((1.0f - p.animP) * (-slideDist), 0.0f, 0.0f)");
                transExpr.SetScalarParameter(L"slideDist", slideDist);
                transExpr.SetReferenceParameter(L"p", w.capProps);
                vis.StartAnimation(L"Translation", transExpr);

                auto opExpr = compositor.CreateExpressionAnimation(
                    L"Clamp(p.animP * 1.85f, 0.0f, 1.0f)");
                opExpr.SetReferenceParameter(L"p", w.capProps);
                vis.StartAnimation(L"Opacity", opExpr);
            } else {
                auto transAnim = compositor.CreateVector3KeyFrameAnimation();
                transAnim.Duration(totalDuration);
                transAnim.InsertKeyFrame(0.0f, startTrans);
                transAnim.InsertKeyFrame(kHoldFrac, startTrans);
                transAnim.InsertKeyFrame(1.0f, endTrans, slideEasing);

                auto fadeAnim = compositor.CreateScalarKeyFrameAnimation();
                fadeAnim.Duration(totalDuration);
                fadeAnim.InsertKeyFrame(0.0f, 0.0f);
                fadeAnim.InsertKeyFrame(0.21f, 0.0f);
                fadeAnim.InsertKeyFrame(0.68f, 1.0f, slideEasing);
                fadeAnim.InsertKeyFrame(1.0f, 1.0f);

                vis.StartAnimation(L"Translation", transAnim);
                vis.StartAnimation(L"Opacity", fadeAnim);
            }
            anyNew = true;
            w.hasExpandClips = true;
        }

        if (prevHeaderMode == FolderHeaderMode::CollapsedBar &&
            w.headerMode == FolderHeaderMode::ExpandedIcon) {
            AnimateHeaderModeMorph(w, false, 230, true);
        } else if (prevHeaderMode == FolderHeaderMode::CollapsedIcon &&
                   w.headerMode == FolderHeaderMode::CollapsedBar) {
            // App inside a collapsed folder launched externally: morph [⊞] -> [▌] smoothly.
            auto easeInOut = compositor.CreateCubicBezierEasingFunction({0.4f, 0.0f}, {0.2f, 1.0f});
            if (w.headerCollapseGhost) {
                Hosting::ElementCompositionPreview::SetIsTranslationEnabled(w.headerCollapseGhost, true);
                auto hgVis = Hosting::ElementCompositionPreview::GetElementVisual(w.headerCollapseGhost);
                hgVis.CenterPoint({static_cast<float>(w.slotWidth * 0.5), static_cast<float>(w.slotHeight * 0.5), 0.f});
                hgVis.Scale({1.0f, 1.0f, 1.0f});
                hgVis.Opacity(1.0f);
                hgVis.Properties().InsertVector3(L"Translation", {0.f, 0.f, 0.f});
                constexpr int hgMs = 210;
                constexpr float hgHold = 60.0f / static_cast<float>(hgMs);
                auto hgSc = compositor.CreateVector3KeyFrameAnimation();
                hgSc.Duration(std::chrono::milliseconds(hgMs));
                hgSc.InsertKeyFrame(0.0f, {1.0f, 1.0f, 1.0f});
                hgSc.InsertKeyFrame(hgHold, {1.0f, 1.0f, 1.0f});
                hgSc.InsertKeyFrame(1.0f, {0.55f, 0.55f, 1.0f}, easeInOut);
                auto hgOp = compositor.CreateScalarKeyFrameAnimation();
                hgOp.Duration(std::chrono::milliseconds(hgMs));
                hgOp.InsertKeyFrame(0.0f, 1.0f);
                hgOp.InsertKeyFrame(hgHold, 1.0f);
                hgOp.InsertKeyFrame(1.0f, 0.0f, easeInOut);
                auto hgTr = compositor.CreateVector3KeyFrameAnimation();
                hgTr.Duration(std::chrono::milliseconds(hgMs));
                hgTr.InsertKeyFrame(0.0f, {0.f, 0.f, 0.f});
                hgTr.InsertKeyFrame(hgHold, {0.f, 0.f, 0.f});
                hgTr.InsertKeyFrame(1.0f, {-6.0f, 0.f, 0.f}, easeInOut);
                hgVis.StartAnimation(L"Scale", hgSc);
                hgVis.StartAnimation(L"Opacity", hgOp);
                hgVis.StartAnimation(L"Translation", hgTr);
                w.collapseGhostEndTick = (std::max)(w.collapseGhostEndTick, now + 250);
            }
            AnimateHeaderModeMorph(w, true, 180, true, 65);
        } else {
            if (prevIconForCrossfade && prevHeaderMode == FolderHeaderMode::CollapsedIcon &&
                w.headerMode == FolderHeaderMode::ExpandedIcon) {
                StartFolderIconCrossfade(w, prevIconForCrossfade, true, 85);
            }
            if (anyNew && w.capsuleDividerVisual && w.headerMode == FolderHeaderMode::ExpandedIcon) {
                try { w.capsuleDividerVisual.StopAnimation(L"Opacity"); } catch (...) {}
                try { w.capsuleDividerVisual.Opacity(0.0f); } catch (...) {}
                if (hasLiveDriver) {
                    auto divExpr = compositor.CreateExpressionAnimation(
                        L"Clamp((p.animP - 0.12f) * 2.0f, 0.0f, 1.0f)");
                    divExpr.SetReferenceParameter(L"p", w.capProps);
                    w.capsuleDividerVisual.StartAnimation(L"Opacity", divExpr);
                } else {
                    AnimateVisualOpacity(w.capsuleDividerVisual, 1.0f, 160, 95);
                }
            }
        }

        if (anyNew && w.capsuleRootVisual) {
            if (prevInlineCount == 0.0) {
                try { w.capsuleRootVisual.StopAnimation(L"Opacity"); } catch (...) {}
                w.capsuleRootVisual.Opacity(0.0f);
                if (hasLiveDriver) {
                    auto capOpExpr = compositor.CreateExpressionAnimation(
                        L"Clamp(p.animP * 2.2f, 0.0f, 1.0f)");
                    capOpExpr.SetReferenceParameter(L"p", w.capProps);
                    w.capsuleRootVisual.StartAnimation(L"Opacity", capOpExpr);
                } else {
                    auto capFade = compositor.CreateScalarKeyFrameAnimation();
                    capFade.Duration(totalDuration);
                    capFade.InsertKeyFrame(0.0f, 0.0f);
                    capFade.InsertKeyFrame(0.20f, 0.0f);
                    capFade.InsertKeyFrame(0.58f, 1.0f, slideEasing);
                    capFade.InsertKeyFrame(1.0f, 1.0f);
                    w.capsuleRootVisual.StartAnimation(L"Opacity", capFade);
                }
            } else {
                try { w.capsuleRootVisual.StopAnimation(L"Opacity"); } catch (...) {}
                w.capsuleRootVisual.Opacity(1.0f);
            }
        }
    } catch (...) {}
}

void UpdateFolderHeaderVisualPreview(FolderWidget& w, const StoredFolder& stored,
                                     const std::vector<Task>& tasks, bool expandedPreview) {
    std::vector<MemberState> states;
    std::vector<const Task*> collapsedTasks;
    for (const auto& id : stored.members) {
        auto tIt = FindTask(tasks, id);
        if (tIt == tasks.end()) continue;
        states.push_back({id, tIt->running});
        if (!expandedPreview && !tIt->running) collapsedTasks.push_back(&*tIt);
    }
    const auto partition = PartitionFolderMembers(states, expandedPreview);
    w.gridIds = partition.gridIds;
    if (w.anchorHost) {
        FrameworkElement oldIcon = w.folderIcon;
        bool missing = false;
        w.folderIcon = FolderIcon(w.primaryTaskElement, w.gridIds, stored.appearance, tasks,
                                  w.folderIconSize, &missing);
        w.folderIcon.IsHitTestVisible(false);
        w.folderIcon.HorizontalAlignment(HorizontalAlignment::Center);
        w.folderIcon.VerticalAlignment(VerticalAlignment::Center);
        w.missingIcons = missing;
        if (oldIcon) {
            StartFolderIconCrossfade(w, oldIcon, expandedPreview);
        } else {
            w.anchorHost.Children().Clear();
            w.anchorHost.Children().Append(w.folderIcon);
            if (w.barAccentPill) {
                w.barAccentPill.Visibility(Visibility::Collapsed);
                w.anchorHost.Children().Append(w.barAccentPill);
            }
        }
        UpdateFolderBadge(w, ComputeFolderBadge(collapsedTasks),
                          w.primaryTaskElement ? w.primaryTaskElement.ActualTheme() : ElementTheme::Default,
                          true, expandedPreview ? 0 : 45);
    }
}

void ResumeExpandFromMidCollapse(FolderWidget& w, const StoredFolder& stored, const std::vector<Task>& tasks) {
    CancelCollapseBatch(w);
    if (w.capProps) {
        try { w.capProps.StopAnimation(L"animP"); } catch (...) {}
        try { w.capProps.InsertScalar(L"animP", 1.0f); } catch (...) {}
    }
    g_expandedFolders.insert(w.folderNumber);
    w.expanded = true;
    const ULONGLONG now = GetTickCount64();
    w.expandingHoldEndTick = 0;
    w.expandingEndTick = now + 180;
    w.anchorLockUntilTick = now + 240;
    w.capsuleFadeOutEndTick = 0;
    w.toggleMouseX = g_dock.lastMouseX;
    w.toggleLeftFreeze = true;
    DockResetIdleBounce();

    if (w.headerMorphActive) {
        AnimateHeaderModeMorph(w, false, 160, false);
    } else {
        UpdateFolderHeaderVisualPreview(w, stored, tasks, true);
    }
    try {
        auto headerVis = Hosting::ElementCompositionPreview::GetElementVisual(w.headerButton);
        auto compositor = headerVis.Compositor();
        if (compositor) {
            auto easing = compositor.CreateCubicBezierEasingFunction({0.22f, 1.0f}, {0.36f, 1.0f});
            const auto dur = std::chrono::milliseconds(180);
            for (const auto& el : w.inlineElements) {
                if (!el) continue;
                Hosting::ElementCompositionPreview::SetIsTranslationEnabled(el, true);
                auto vis = Hosting::ElementCompositionPreview::GetElementVisual(el);
                AttachFolderRightEdgeClip(w, el, compositor, vis);

                // Omit keyframe 0.0f so Composition interpolates smoothly from the live mid-collapse value.
                auto transAnim = compositor.CreateVector3KeyFrameAnimation();
                transAnim.Duration(dur);
                transAnim.InsertKeyFrame(1.0f, {0.f, 0.f, 0.f}, easing);

                auto fadeAnim = compositor.CreateScalarKeyFrameAnimation();
                fadeAnim.Duration(dur);
                fadeAnim.InsertKeyFrame(1.0f, 1.0f, easing);

                vis.StartAnimation(L"Translation", transAnim);
                vis.StartAnimation(L"Opacity", fadeAnim);
                w.hasExpandClips = true;
            }
            if (w.capsuleRootVisual) {
                AnimateVisualOpacity(w.capsuleRootVisual, 1.0f, 160, 0);
            }
            if (w.capsuleDividerVisual && w.headerMode == FolderHeaderMode::ExpandedIcon) {
                AnimateVisualOpacity(w.capsuleDividerVisual, 1.0f, 140, 0);
            }
        }
    } catch (...) {
        for (const auto& el : w.inlineElements) ResetCompositionVisual(el, 1.0f);
        if (w.capsuleRootVisual) {
            try { w.capsuleRootVisual.Opacity(1.0f); } catch (...) {}
        }
    }
    SyncOverlayGeometry();
    DockMarkDirty();
}

void StartCollapseCompositionAnimation(FolderWidget& w, const StoredFolder& stored,
                                       const std::vector<Task>& tasks, bool fromMidExpand) {
    struct CollapseItem {
        size_t idx{};
        FrameworkElement el{nullptr};
        const Task* task{nullptr};
        Rect rect{};
    };
    struct SurvivingItem {
        FrameworkElement el{nullptr};
        double oldOverlayLeft{};
        float oldLocalX{};
        bool hasLocalX{};
    };
    auto mainRepeater = g_overlay.mainRepeater.get();
    std::vector<CollapseItem> collapsingItems;
    std::vector<SurvivingItem> survivingItems;
    size_t remainingInline = 0;
    const double oldHeaderLeft = (w.lastHeaderLeft > -1e8) ? w.lastHeaderLeft : 0.0;
    const double oldHeaderTop = (w.lastHeaderTop > -1e8) ? w.lastHeaderTop : 0.0;
    const double oldHeaderWidth = w.headerWidth;
    double oldFolderRight = oldHeaderLeft + oldHeaderWidth;
    for (size_t k = 0; k < w.inlineElements.size(); ++k) {
        const auto& el = w.inlineElements[k];
        if (!el) continue;
        Rect r{};
        const bool hasR = UntransformedBoundsInOverlay(el, r);
        if (hasR) oldFolderRight = (std::max)(oldFolderRight, static_cast<double>(r.X + r.Width));
        auto tIt = std::ranges::find(tasks, el, &Task::element);
        if (tIt != tasks.end() && !tIt->running) {
            if (hasR) collapsingItems.push_back({k, el, &*tIt, r});
        } else {
            ++remainingInline;
            SurvivingItem sv{el, hasR ? static_cast<double>(r.X) : 0.0, 0.0f, false};
            if (mainRepeater) {
                auto item = FindRepeaterItem(el, mainRepeater);
                if (!item) item = el;
                Rect lr{};
                if (StaticRectInDirectParent(item, lr)) {
                    sv.oldLocalX = lr.X;
                    sv.hasLocalX = true;
                }
            }
            survivingItems.push_back(std::move(sv));
        }
    }

    const unsigned number = w.folderNumber;
    w.expandingHoldEndTick = 0;
    w.expandingEndTick = 0;
    const bool hasHeaderCollapseOnly =
        collapsingItems.empty() && remainingInline > 0 && w.headerMode == FolderHeaderMode::ExpandedIcon;
    if ((collapsingItems.empty() && !hasHeaderCollapseOnly) || !g_overlay.frontCanvas || !w.headerButton) {
        g_expandedFolders.erase(number);
        ApplyFolders();
        return;
    }

    FrameworkElement prevRightNeighborItem{nullptr};
    float prevRightNeighborStartX = 0.0f;
    FindRightNeighborByVisualX(w, oldFolderRight, prevRightNeighborItem, prevRightNeighborStartX);

    const double slotH = w.slotHeight;
    const double folderIconSz = w.folderIconSize;
    const auto theme = w.primaryTaskElement ? w.primaryTaskElement.ActualTheme() : ElementTheme::Default;
    FrameworkElement oldFolderIconForCrossfade = (remainingInline == 0) ? w.folderIcon : nullptr;

    CancelCollapseBatch(w);
    ClearCollapseGhosts(w);

    for (const auto& item : collapsingItems) {
        double initScale = 1.0;
        double initTx = 0.0;
        try {
            if (auto tg = DockOwnedTransform(item.el)) {
                if (auto ws = tg.Children().GetAt(0).try_as<ScaleTransform>()) initScale = ws.ScaleX();
                if (auto wt = tg.Children().GetAt(1).try_as<TranslateTransform>()) initTx = wt.X();
            }
        } catch (...) {}
        DockResetElementTransforms(item.el);
        auto ghost = MakeTaskCollapseGhost(*item.task, item.rect.Width, item.rect.Height, 24.0, theme);
        Canvas::SetLeft(ghost, item.rect.X);
        Canvas::SetTop(ghost, item.rect.Y);
        g_overlay.frontCanvas.Children().InsertAt(0, ghost);
        w.collapseGhosts.push_back({ghost, static_cast<double>(item.rect.X),
                                    static_cast<double>(item.rect.X + item.rect.Width),
                                    initScale, initTx,
                                    static_cast<double>(item.rect.Width),
                                    static_cast<double>(item.rect.Height)});
    }
    double headerInitScale = 1.0;
    if (remainingInline > 0) {
        try {
            if (auto tg = DockOwnedTransform(w.headerButton)) {
                if (auto ws = tg.Children().GetAt(0).try_as<ScaleTransform>()) {
                    headerInitScale = std::clamp(ws.ScaleX(), 0.85, 2.2);
                }
            }
        } catch (...) {}
        auto hdrGhost = MakeHeaderCollapseGhost(w.primaryTaskElement, stored.appearance, tasks,
                                                folderIconSz, oldHeaderWidth, slotH, theme);
        Canvas::SetLeft(hdrGhost, oldHeaderLeft);
        Canvas::SetTop(hdrGhost, oldHeaderTop);
        const uint32_t insertIdx = (std::min)(static_cast<uint32_t>(w.collapseGhosts.size()),
                                              g_overlay.frontCanvas.Children().Size());
        g_overlay.frontCanvas.Children().InsertAt(insertIdx, hdrGhost);
        w.headerCollapseGhost = hdrGhost;
    }

    const ULONGLONG now = GetTickCount64();
    const int holdMs = fromMidExpand ? 25 : 85;
    const int totalMs = fromMidExpand ? 240 : 365;
    const float holdFrac = static_cast<float>(holdMs) / static_cast<float>(totalMs);

    w.collapseHoldEndTick = now + static_cast<ULONGLONG>(holdMs);
    w.collapseGhostEndTick = now + 480;
    w.anchorLockUntilTick = now + 520;
    w.capsuleFadeOutEndTick = 0;
    w.toggleMouseX = g_dock.lastMouseX;
    w.toggleLeftFreeze = true;
    DockResetIdleBounce();

    if (remainingInline > 0 && w.capProps) {
        const float startSpan = static_cast<float>(CapsuleSpan(oldHeaderLeft, oldHeaderWidth, oldFolderRight));
        w.capProps.InsertScalar(L"collapseStartSpan", startSpan);
        w.capProps.InsertScalar(L"collapseEndSpan", startSpan);
        w.capProps.InsertScalar(L"animP", 0.0f);
        w.capCollapseRightLimited = true;
        w.capExpressionsActive = false;
    }

    g_expandedFolders.erase(number);
    ApplyFolders();

    auto* widget = FindWidget(number);
    if (!widget || !widget->headerButton) return;
    widget->collapseHoldEndTick = now + static_cast<ULONGLONG>(holdMs);
    widget->collapseGhostEndTick = now + 480;
    widget->anchorLockUntilTick = now + 520;
    widget->capsuleFadeOutEndTick = 0;
    widget->toggleMouseX = g_dock.lastMouseX;
    widget->toggleLeftFreeze = true;
    DockResetIdleBounce();
    SyncOverlayGeometry();

    try {
        auto headerVis = Hosting::ElementCompositionPreview::GetElementVisual(widget->headerButton);
        auto compositor = headerVis.Compositor();
        if (!compositor) {
            ClearCollapseGhosts(*widget);
            SyncOverlayGeometry();
            return;
        }

        double newFolderRight =
            (widget->lastHeaderLeft > -1e8 ? widget->lastHeaderLeft : oldHeaderLeft) + widget->headerWidth;
        std::vector<float> survShiftDist(survivingItems.size(), 0.0f);
        for (size_t s = 0; s < survivingItems.size(); ++s) {
            Rect r{};
            if (UntransformedBoundsInOverlay(survivingItems[s].el, r)) {
                newFolderRight = (std::max)(newFolderRight, static_cast<double>(r.X + r.Width));
            }
            if (mainRepeater && survivingItems[s].hasLocalX) {
                auto item = FindRepeaterItem(survivingItems[s].el, mainRepeater);
                if (!item) item = survivingItems[s].el;
                Rect lr{};
                if (StaticRectInDirectParent(item, lr)) {
                    survShiftDist[s] = survivingItems[s].oldLocalX - lr.X;
                }
            }
        }
        if (widget->capCollapseRightLimited) {
            const double headerLeft = widget->lastHeaderLeft > -1e8 ? widget->lastHeaderLeft : oldHeaderLeft;
            widget->capProps.InsertScalar(L"collapseEndSpan",
                static_cast<float>(CapsuleSpan(headerLeft, widget->headerWidth, newFolderRight)));
        }
        const double totalCollapseSpan = (std::max)(0.0, oldFolderRight - newFolderRight);

        FrameworkElement driverItem{nullptr};
        float driverStartX = 0.0f;
        float driverDeltaX = 0.0f;
        if (prevRightNeighborItem && mainRepeater) {
            Rect rnAfter{};
            if (StaticRectInDirectParent(prevRightNeighborItem, rnAfter)) {
                const float dx = rnAfter.X - prevRightNeighborStartX;
                if (dx < -4.0f) {
                    driverItem = prevRightNeighborItem;
                    driverStartX = prevRightNeighborStartX;
                    driverDeltaX = dx;
                }
            }
        }
        if (!driverItem && mainRepeater) {
            for (size_t s = 0; s < survivingItems.size(); ++s) {
                if (survShiftDist[s] > 4.0f) {
                    auto item = FindRepeaterItem(survivingItems[s].el, mainRepeater);
                    if (!item) item = survivingItems[s].el;
                    driverItem = item;
                    driverStartX = survivingItems[s].oldLocalX;
                    driverDeltaX = -survShiftDist[s];
                    break;
                }
            }
        }

        const bool hasLiveDriver = (driverItem != nullptr && widget->capProps != nullptr &&
                                    driverDeltaX < -4.0f && totalCollapseSpan > 4.0);
        if (hasLiveDriver) {
            try { widget->capProps.StopAnimation(L"animP"); } catch (...) {}
            widget->capProps.InsertScalar(L"animRnStart", driverStartX);
            widget->capProps.InsertScalar(L"animRnDelta", driverDeltaX);
            widget->capProps.InsertScalar(L"animP", 0.0f);
            auto rnVis = Hosting::ElementCompositionPreview::GetElementVisual(driverItem);
            auto animPExpr = compositor.CreateExpressionAnimation(
                L"Clamp((rnVis.Offset.X - p.animRnStart) / p.animRnDelta, 0.0f, 1.0f)");
            animPExpr.SetReferenceParameter(L"rnVis", rnVis);
            animPExpr.SetReferenceParameter(L"p", widget->capProps);
            widget->capProps.StartAnimation(L"animP", animPExpr);
        }

        const uint64_t gen = ++widget->animGeneration;
        auto slideEasing = compositor.CreateCubicBezierEasingFunction({0.30f, 0.10f}, {0.00f, 1.0f});
        auto easeOut = compositor.CreateCubicBezierEasingFunction({0.22f, 1.0f}, {0.36f, 1.0f});
        auto easeInOut = compositor.CreateCubicBezierEasingFunction({0.4f, 0.0f}, {0.2f, 1.0f});
        const auto totalDur = std::chrono::milliseconds(totalMs);

        if (!hasLiveDriver && widget->capCollapseRightLimited) {
            auto progress = compositor.CreateScalarKeyFrameAnimation();
            progress.Duration(totalDur);
            progress.InsertKeyFrame(0.0f, 0.0f);
            progress.InsertKeyFrame(holdFrac, 0.0f);
            progress.InsertKeyFrame(1.0f, 1.0f, slideEasing);
            widget->capProps.StartAnimation(L"animP", progress);
        }

        if (!hasLiveDriver) {
            widget->collapseGhostEndTick = now + static_cast<ULONGLONG>(totalMs) + 40;
            widget->anchorLockUntilTick = now + static_cast<ULONGLONG>(totalMs) + 90;
            widget->collapseBatch = compositor.CreateScopedBatch(Comp::CompositionBatchTypes::Animation);
            widget->collapseBatchToken = widget->collapseBatch.Completed([number, gen](auto&&, auto&&) {
                if (g_stopping) return;
                auto* wPtr = FindWidget(number);
                if (!wPtr || wPtr->animGeneration != gen) return;
                wPtr->collapseBatch = nullptr;
                wPtr->collapseBatchToken = {};
                ClearCollapseGhosts(*wPtr);
                SyncOverlayGeometry();
                DockMarkDirty();
            });
        }

        const float yOrigin = g_dockSettings.disableVerticalBounce
                                  ? 0.5f
                                  : (g_dockSettings.mirrorAnimation ? 0.0f : 1.0f);
        const float clipRightX = static_cast<float>(oldHeaderLeft + widget->headerWidth);
        for (const auto& g : widget->collapseGhosts) {
            if (!g.element) continue;
            float slideDist = static_cast<float>(totalCollapseSpan);
            bool hasSurvivingRight = false;
            for (size_t s = 0; s < survivingItems.size(); ++s) {
                if (survivingItems[s].oldOverlayLeft > g.startLeft + 2.0 && survShiftDist[s] > 4.0f) {
                    slideDist = survShiftDist[s];
                    hasSurvivingRight = true;
                    break;
                }
            }
            if (slideDist < 4.0f) slideDist = static_cast<float>(g.startLeft - oldHeaderLeft);
            const bool isRightOfSurviving = (remainingInline > 0 && !hasSurvivingRight);

            const float initScale = static_cast<float>(std::clamp(g.initScale, 0.85, 2.2));
            const float initTx = static_cast<float>(g.initTx);

            Hosting::ElementCompositionPreview::SetIsTranslationEnabled(g.element, true);
            auto vis = Hosting::ElementCompositionPreview::GetElementVisual(g.element);
            vis.CenterPoint({static_cast<float>(g.width * 0.5), static_cast<float>(g.height * yOrigin), 0.f});
            vis.Properties().InsertVector3(L"Translation", {initTx, 0.f, 0.f});
            vis.Scale({initScale, initScale, 1.0f});
            vis.Opacity(1.0f);

            // Clip collapsing ghost cleanly at the header's right edge so it tucks inside smoothly.
            auto clip = compositor.CreateInsetClip();
            clip.TopInset(-32.f);
            clip.BottomInset(-32.f);
            clip.RightInset(-32.f);
            clip.LeftInset(0.f);
            auto clipExpr = compositor.CreateExpressionAnimation(
                L"Max(0.0f, clipRight - (ghostLeft + p.Translation.X))");
            clipExpr.SetScalarParameter(L"clipRight", clipRightX);
            clipExpr.SetScalarParameter(L"ghostLeft", static_cast<float>(g.startLeft));
            clipExpr.SetReferenceParameter(L"p", vis.Properties());
            clip.StartAnimation(L"LeftInset", clipExpr);
            vis.Clip(clip);

            if (hasLiveDriver) {
                auto transExpr = compositor.CreateExpressionAnimation(
                    L"Vector3(initTx - p.animP * (slideDist + initTx), 0.0f, 0.0f)");
                transExpr.SetScalarParameter(L"initTx", initTx);
                transExpr.SetScalarParameter(L"slideDist", slideDist);
                transExpr.SetReferenceParameter(L"p", widget->capProps);
                vis.StartAnimation(L"Translation", transExpr);

                if (std::abs(initScale - 1.0f) > 0.005f) {
                    auto scExpr = compositor.CreateExpressionAnimation(
                        L"Vector3(initScale + (1.0f - initScale) * p.animP, "
                        L"initScale + (1.0f - initScale) * p.animP, 1.0f)");
                    scExpr.SetScalarParameter(L"initScale", initScale);
                    scExpr.SetReferenceParameter(L"p", widget->capProps);
                    vis.StartAnimation(L"Scale", scExpr);
                }

                auto opExpr = compositor.CreateExpressionAnimation(
                    isRightOfSurviving
                        ? L"Clamp(1.0f - (p.animP - 0.20f) / 0.50f, 0.0f, 1.0f)"
                        : L"Clamp(1.0f - (p.animP - 0.72f) / 0.25f, 0.0f, 1.0f)");
                opExpr.SetReferenceParameter(L"p", widget->capProps);
                vis.StartAnimation(L"Opacity", opExpr);
            } else {
                auto transAnim = compositor.CreateVector3KeyFrameAnimation();
                transAnim.Duration(totalDur);
                transAnim.InsertKeyFrame(0.0f, {initTx, 0.f, 0.f});
                transAnim.InsertKeyFrame(holdFrac, {initTx, 0.f, 0.f});
                transAnim.InsertKeyFrame(1.0f, {-slideDist, 0.f, 0.f}, slideEasing);

                if (std::abs(initScale - 1.0f) > 0.005f) {
                    auto scAnim = compositor.CreateVector3KeyFrameAnimation();
                    scAnim.Duration(totalDur);
                    scAnim.InsertKeyFrame(0.0f, {initScale, initScale, 1.0f});
                    scAnim.InsertKeyFrame(holdFrac, {initScale, initScale, 1.0f});
                    scAnim.InsertKeyFrame(1.0f, {1.0f, 1.0f, 1.0f}, slideEasing);
                    vis.StartAnimation(L"Scale", scAnim);
                }

                auto fadeAnim = compositor.CreateScalarKeyFrameAnimation();
                fadeAnim.Duration(totalDur);
                fadeAnim.InsertKeyFrame(0.0f, 1.0f);
                fadeAnim.InsertKeyFrame(holdFrac, 1.0f);
                fadeAnim.InsertKeyFrame(isRightOfSurviving ? 0.72f : 0.90f, 0.0f, slideEasing);
                fadeAnim.InsertKeyFrame(1.0f, 0.0f);

                vis.StartAnimation(L"Translation", transAnim);
                vis.StartAnimation(L"Opacity", fadeAnim);
            }
        }

        if (remainingInline > 0) {
            // Immediately hide live capsuleDividerVisual (which moved to headerLeft + 14px);
            // headerCollapseGhost already owns the outgoing divider at headerLeft + 44px.
            if (widget->capsuleDividerVisual) {
                try { widget->capsuleDividerVisual.StopAnimation(L"Opacity"); } catch (...) {}
                try { widget->capsuleDividerVisual.Opacity(0.0f); } catch (...) {}
            }
            // Morph outgoing 44px [📁│] ghost out while incoming 14px [▌] grows in at 3.75 DIP.
            if (widget->headerCollapseGhost) {
                Hosting::ElementCompositionPreview::SetIsTranslationEnabled(widget->headerCollapseGhost, true);
                auto hgVis = Hosting::ElementCompositionPreview::GetElementVisual(widget->headerCollapseGhost);
                hgVis.CenterPoint({static_cast<float>(oldHeaderWidth * 0.5), static_cast<float>(slotH * yOrigin), 0.f});
                const float hInitSc = static_cast<float>(headerInitScale);
                hgVis.Scale({hInitSc, hInitSc, 1.0f});
                hgVis.Opacity(1.0f);
                if (widget->capProps) {
                    auto hgTr = compositor.CreateExpressionAnimation(L"Vector3(p.lnDelta, 0.0f, 0.0f)");
                    hgTr.SetReferenceParameter(L"p", widget->capProps);
                    hgVis.StartAnimation(L"Translation", hgTr);
                }
                if (hasLiveDriver) {
                    auto hgOp = compositor.CreateExpressionAnimation(
                        L"Clamp(1.0f - p.animP / 0.42f, 0.0f, 1.0f)");
                    hgOp.SetReferenceParameter(L"p", widget->capProps);
                    auto hgSc = compositor.CreateExpressionAnimation(
                        L"Vector3(hInitSc - (hInitSc - 0.58f) * Clamp(p.animP / 0.42f, 0.0f, 1.0f), "
                        L"hInitSc - (hInitSc - 0.58f) * Clamp(p.animP / 0.42f, 0.0f, 1.0f), 1.0f)");
                    hgSc.SetScalarParameter(L"hInitSc", hInitSc);
                    hgSc.SetReferenceParameter(L"p", widget->capProps);
                    hgVis.StartAnimation(L"Opacity", hgOp);
                    hgVis.StartAnimation(L"Scale", hgSc);
                } else {
                    const int hgMs = holdMs + 135;
                    const float hgHold = static_cast<float>(holdMs) / static_cast<float>(hgMs);
                    auto hgSc = compositor.CreateVector3KeyFrameAnimation();
                    hgSc.Duration(std::chrono::milliseconds(hgMs));
                    hgSc.InsertKeyFrame(0.0f, {hInitSc, hInitSc, 1.0f});
                    hgSc.InsertKeyFrame(hgHold, {hInitSc, hInitSc, 1.0f});
                    hgSc.InsertKeyFrame(1.0f, {0.58f, 0.58f, 1.0f}, easeInOut);
                    auto hgOp = compositor.CreateScalarKeyFrameAnimation();
                    hgOp.Duration(std::chrono::milliseconds(hgMs));
                    hgOp.InsertKeyFrame(0.0f, 1.0f);
                    hgOp.InsertKeyFrame(hgHold, 1.0f);
                    hgOp.InsertKeyFrame(1.0f, 0.0f, easeInOut);
                    hgVis.StartAnimation(L"Scale", hgSc);
                    hgVis.StartAnimation(L"Opacity", hgOp);
                }
            }
            if (widget->barAccentPill) {
                auto bVis = Hosting::ElementCompositionPreview::GetElementVisual(widget->barAccentPill);
                bVis.CenterPoint({2.25f, 12.0f, 0.0f});
                bVis.Opacity(0.0f);
                bVis.Scale({1.0f, 0.35f, 1.0f});
                if (hasLiveDriver) {
                    auto bOp = compositor.CreateExpressionAnimation(
                        L"Clamp((p.animP - 0.06f) / 0.46f, 0.0f, 1.0f)");
                    bOp.SetReferenceParameter(L"p", widget->capProps);
                    auto bSc = compositor.CreateExpressionAnimation(
                        L"Vector3(1.0f, 0.35f + 0.65f * Clamp((p.animP - 0.06f) / 0.46f, 0.0f, 1.0f), 1.0f)");
                    bSc.SetReferenceParameter(L"p", widget->capProps);
                    bVis.StartAnimation(L"Opacity", bOp);
                    bVis.StartAnimation(L"Scale", bSc);
                    widget->headerMorphActive = true;
                    widget->headerMorphEndTick = (std::max)(widget->headerMorphEndTick, now + 480);
                } else {
                    const int barMs = holdMs + 175;
                    const float barHold = static_cast<float>(holdMs + 15) / static_cast<float>(barMs);
                    auto bOp = compositor.CreateScalarKeyFrameAnimation();
                    bOp.Duration(std::chrono::milliseconds(barMs));
                    bOp.InsertKeyFrame(0.0f, 0.0f);
                    bOp.InsertKeyFrame(barHold, 0.0f);
                    bOp.InsertKeyFrame(1.0f, 1.0f, easeOut);
                    auto bSc = compositor.CreateVector3KeyFrameAnimation();
                    bSc.Duration(std::chrono::milliseconds(barMs));
                    bSc.InsertKeyFrame(0.0f, {1.0f, 0.35f, 1.0f});
                    bSc.InsertKeyFrame(barHold, {1.0f, 0.35f, 1.0f});
                    bSc.InsertKeyFrame(1.0f, {1.0f, 1.0f, 1.0f}, easeOut);
                    bVis.StartAnimation(L"Opacity", bOp);
                    bVis.StartAnimation(L"Scale", bSc);
                }
            }
            if (widget->badgeBorder && widget->badgeBorder.Visibility() == Visibility::Visible && !widget->badgeFadingOut) {
                AnimateBadgeTransition(widget->badgeBorder, true, holdMs + 45);
            }
        } else {
            // Collapsing to CollapsedIcon: crossfade [4 empty tiles] -> [2x2 mini icons] + badge in sync.
            if (oldFolderIconForCrossfade && widget->folderIcon && oldFolderIconForCrossfade != widget->folderIcon) {
                StartFolderIconCrossfade(*widget, oldFolderIconForCrossfade, false, holdMs);
            }
            if (widget->badgeBorder && widget->badgeBorder.Visibility() == Visibility::Visible && !widget->badgeFadingOut) {
                AnimateBadgeTransition(widget->badgeBorder, true, holdMs + 60);
            }
            if (widget->capsuleDividerVisual) {
                try { widget->capsuleDividerVisual.StopAnimation(L"Opacity"); } catch (...) {}
                widget->capsuleDividerVisual.Opacity(1.0f);
                if (hasLiveDriver) {
                    auto divExpr = compositor.CreateExpressionAnimation(
                        L"Clamp(1.0f - p.animP * 2.5f, 0.0f, 1.0f)");
                    divExpr.SetReferenceParameter(L"p", widget->capProps);
                    widget->capsuleDividerVisual.StartAnimation(L"Opacity", divExpr);
                } else {
                    AnimateVisualOpacity(widget->capsuleDividerVisual, 0.0f, 130, holdMs);
                }
            }
            if (widget->capsuleRootVisual) {
                try { widget->capsuleRootVisual.StopAnimation(L"Opacity"); } catch (...) {}
                widget->capsuleRootVisual.Opacity(1.0f);
                if (hasLiveDriver) {
                    auto capOpExpr = compositor.CreateExpressionAnimation(
                        L"Clamp(1.0f - (p.animP - 0.55f) / 0.42f, 0.0f, 1.0f)");
                    capOpExpr.SetReferenceParameter(L"p", widget->capProps);
                    widget->capsuleRootVisual.StartAnimation(L"Opacity", capOpExpr);
                } else {
                    auto fadeAnim = compositor.CreateScalarKeyFrameAnimation();
                    fadeAnim.Duration(totalDur);
                    fadeAnim.InsertKeyFrame(0.0f, 1.0f);
                    fadeAnim.InsertKeyFrame(0.58f, 1.0f);
                    fadeAnim.InsertKeyFrame(1.0f, 0.0f, slideEasing);
                    widget->capsuleRootVisual.StartAnimation(L"Opacity", fadeAnim);
                }
            }
        }
        if (widget->collapseBatch) widget->collapseBatch.End();
        DockMarkDirty();
    } catch (...) {
        if (auto* wPtr = FindWidget(number)) {
            CancelCollapseBatch(*wPtr);
            ClearCollapseGhosts(*wPtr);
            SyncOverlayGeometry();
        }
    }
}

void ToggleFolder(unsigned folderNumber) {
    if (g_stopping || g_uiThread != GetCurrentThreadId()) return;
    if (folderNumber == g_dropLayoutSourceFolder) g_dropLayoutSourceFolder = 0;
    if (folderNumber == g_dropLayoutTargetFolder) g_dropLayoutTargetFolder = 0;
    auto storedIt = std::ranges::find(g_folders, folderNumber, &StoredFolder::number);
    if (storedIt == g_folders.end()) return;

    auto* w = FindWidget(folderNumber);
    if (w && w->anchorHost) {
        AnimateAnchorScale(w->anchorHost, 1.0f, 120, true);
    }
    DockResetIdleBounce();
    const ULONGLONG now = GetTickCount64();
    const bool expanded = g_expandedFolders.contains(folderNumber);
    const bool collapsing = w && w->collapsing;
    const bool inExpandHold = w && now < w->expandingHoldEndTick;
    const bool inExpandSlide = w && !inExpandHold && now < w->expandingEndTick;

    switch (ClassifyToggleAction(expanded, collapsing, inExpandHold, inExpandSlide)) {
        case ToggleAction::ResumeFromCollapse:
            ResumeExpandFromMidCollapse(*w, *storedIt, Tasks());
            return;
        case ToggleAction::Expand: {
            if (w && (!w->collapseGhosts.empty() || w->headerCollapseGhost)) {
                CancelCollapseBatch(*w);
                ClearCollapseGhosts(*w);
            }
            const auto tasks = Tasks();
            size_t presentCount = 0;
            for (const auto& id : storedIt->members) {
                if (FindTask(tasks, id) != tasks.end()) ++presentCount;
            }
            if (presentCount < 2) return;
            g_expandedFolders.insert(folderNumber);
            ApplyFolders();
            return;
        }
        case ToggleAction::CollapseImmediate:
            if (w) {
                ++w->animGeneration;
                w->expandingHoldEndTick = 0;
                w->expandingEndTick = 0;
                w->anchorLockUntilTick = now + 180;
                w->toggleMouseX = g_dock.lastMouseX;
                w->toggleLeftFreeze = true;
            }
            g_expandedFolders.erase(folderNumber);
            ApplyFolders();
            return;
        case ToggleAction::CollapseFromMidExpand:
            if (w) {
                StartCollapseCompositionAnimation(*w, *storedIt, Tasks(), true);
            } else {
                g_expandedFolders.erase(folderNumber);
                ApplyFolders();
            }
            return;
        case ToggleAction::CollapseFromRest:
            if (w) {
                StartCollapseCompositionAnimation(*w, *storedIt, Tasks(), false);
            } else {
                g_expandedFolders.erase(folderNumber);
                ApplyFolders();
            }
            return;
    }
}

bool ShowFolderMenu(unsigned folderNumber, const FrameworkElement& anchorElement);
void ArmContextAutoHideGuard();
void ClearContextAutoHideGuard();

FolderWidget CreateFolderWidgetShell(unsigned folderNumber, const StoredFolder& folder,
                                     const Task& primaryTask, const SlotMetrics& metrics,
                                     const InlinePartition& partition, const std::vector<Task>& tasks,
                                     FolderHeaderMode headerMode) {
    FolderWidget w;
    w.folderNumber = folderNumber;
    w.slotWidth = metrics.width;
    w.slotHeight = metrics.height;
    w.slotGap = metrics.gap;
    w.headerMode = headerMode;
    w.headerWidth = ResolveHeaderWidthForMode(headerMode, metrics.width, kBarHeaderWidth);

    auto iconEl = FindNamed(primaryTask.element, L"Icon");
    w.folderIconSize = ResolveFolderIconSize(iconEl, folder.appearance.style);
    w.folderIcon = FolderIcon(primaryTask.element, partition.gridIds, folder.appearance,
                              tasks, w.folderIconSize, &w.missingIcons);
    w.folderIcon.IsHitTestVisible(false);
    w.folderIcon.HorizontalAlignment(HorizontalAlignment::Center);
    w.folderIcon.VerticalAlignment(VerticalAlignment::Center);

    w.lastHoverTheme = primaryTask.element.ActualTheme();
    w.barAccentPill = Border();
    w.barAccentPill.Width(4.5);
    w.barAccentPill.Height(24.0);
    w.barAccentPill.CornerRadius({2.25, 2.25, 2.25, 2.25});
    w.barAccentPill.IsHitTestVisible(false);
    w.barAccentPill.HorizontalAlignment(HorizontalAlignment::Center);
    w.barAccentPill.VerticalAlignment(VerticalAlignment::Center);
    ApplyBarAccentTheme(w.barAccentPill, w.lastHoverTheme);

    w.anchorHost = Grid();
    w.anchorHost.IsHitTestVisible(false);
    w.anchorHost.HorizontalAlignment(HorizontalAlignment::Stretch);
    w.anchorHost.VerticalAlignment(VerticalAlignment::Stretch);

    w.badgeBorder = Border();
    w.badgeBorder.HorizontalAlignment(HorizontalAlignment::Right);
    w.badgeBorder.VerticalAlignment(VerticalAlignment::Top);
    w.badgeBorder.Margin({0, 4, 2, 0});
    w.badgeBorder.IsHitTestVisible(false);
    w.badgeBorder.Visibility(Visibility::Collapsed);
    w.badgeText = TextBlock();
    w.badgeText.FontSize(10.0);
    w.badgeText.HorizontalAlignment(HorizontalAlignment::Center);
    w.badgeText.VerticalAlignment(VerticalAlignment::Center);
    w.badgeText.Margin({0, -0.5, 0, 0});
    w.badgeBorder.Child(w.badgeText);

    w.hoverPill = Border();
    w.hoverPill.Width(40.0);
    w.hoverPill.Height(40.0);
    w.hoverPill.CornerRadius({4, 4, 4, 4});
    w.hoverPill.BorderThickness({1, 1, 1, 1});
    w.hoverPill.IsHitTestVisible(false);
    w.hoverPill.HorizontalAlignment(HorizontalAlignment::Center);
    w.hoverPill.VerticalAlignment(VerticalAlignment::Center);
    ApplyHoverPillTheme(w.hoverPill, w.lastHoverTheme);
    try {
        Hosting::ElementCompositionPreview::GetElementVisual(w.hoverPill).Opacity(0.0f);
    } catch (...) {}

    w.headerOutlineBorder = Border();
    w.headerOutlineBorder.Width(40.0);
    w.headerOutlineBorder.Height(40.0);
    w.headerOutlineBorder.CornerRadius({4, 4, 4, 4});
    w.headerOutlineBorder.IsHitTestVisible(false);
    w.headerOutlineBorder.HorizontalAlignment(HorizontalAlignment::Center);
    w.headerOutlineBorder.VerticalAlignment(VerticalAlignment::Center);
    w.headerOutlineBorder.Child(w.anchorHost);

    w.headerButton = Grid();
    w.headerButton.Width(w.headerWidth);
    w.headerButton.Height(metrics.height);
    w.headerButton.Background(SolidColorBrush({0, 0, 0, 0}));
    w.headerButton.Children().Append(w.hoverPill);
    w.headerButton.Children().Append(w.headerOutlineBorder);
    w.headerButton.Children().Append(w.badgeBorder);
    w.headerButton.Visibility(Visibility::Collapsed);
    ApplyHeaderModeVisuals(w, headerMode, w.lastHoverTheme);

    const Id folderName = FolderName(folder);
    w.lastFolderName = folderName;
    AutomationProperties::SetAutomationId(w.headerButton, L"AppId: WindhawkFolder_" + std::to_wstring(folderNumber));
    AutomationProperties::SetName(w.headerButton, folderName);

    w.tooltip = ToolTip();
    w.tooltip.Content(MakeTooltipContent(folderName));
    ToolTipService::SetToolTip(w.headerButton, w.tooltip);

    w.pointerEnteredToken = w.headerButton.PointerEntered([folderNumber](auto&&, auto&&) {
        if (auto* widget = FindWidget(folderNumber);
            widget && widget->headerMode != FolderHeaderMode::ExpandedIcon) {
            AnimateHoverPill(widget->hoverPill, 1.0f, 110);
        }
    });
    auto endPressOrHover = [folderNumber]() {
        if (auto* widget = FindWidget(folderNumber)) {
            widget->pointerPressed = false;
            AnimateHoverPill(widget->hoverPill, 0.0f, 140);
            AnimateAnchorScale(widget->anchorHost, 1.0f, 150, true);
        }
    };
    w.pointerExitedToken = w.headerButton.PointerExited([endPressOrHover](auto&&, auto&&) { endPressOrHover(); });
    w.pointerCanceledToken = w.headerButton.PointerCanceled([endPressOrHover](auto&&, auto&&) { endPressOrHover(); });
    w.pointerCaptureLostToken = w.headerButton.PointerCaptureLost([endPressOrHover](auto&&, auto&&) { endPressOrHover(); });
    w.pointerPressedToken = w.headerButton.PointerPressed([folderNumber](const IInspectable&, const PointerRoutedEventArgs& ev) {
        if (g_stopping || g_uiThread != GetCurrentThreadId()) return;
        auto* widget = FindWidget(folderNumber);
        if (!widget || !widget->headerButton) return;
        try {
            const auto props = ev.GetCurrentPoint(widget->headerButton).Properties();
            if (props.IsRightButtonPressed()) {
                ArmContextAutoHideGuard();
                return;
            }
            if (!props.IsLeftButtonPressed()) return;
        } catch (...) { return; }
        widget->pointerPressed = true;
        ev.Handled(true);
        DockResetIdleBounce();
        if (widget->headerMode != FolderHeaderMode::ExpandedIcon) {
            AnimateHoverPill(widget->hoverPill, 0.75f, 70);
        }
        AnimateAnchorScale(widget->anchorHost, 0.94f, 65, false);
    });
    w.pointerReleasedToken = w.headerButton.PointerReleased([folderNumber](const IInspectable&, const PointerRoutedEventArgs& ev) {
        if (g_stopping || g_uiThread != GetCurrentThreadId()) return;
        auto* widget = FindWidget(folderNumber);
        if (!widget || !widget->pointerPressed || !widget->headerButton) return;
        widget->pointerPressed = false;
        ev.Handled(true);
        if (widget->headerMode != FolderHeaderMode::ExpandedIcon) {
            AnimateHoverPill(widget->hoverPill, 1.0f, 110);
        }
        AnimateAnchorScale(widget->anchorHost, 1.0f, 120, true);
        bool inside = true;
        try {
            const Point pt = ev.GetCurrentPoint(widget->headerButton).Position();
            inside = pt.X >= 0 && pt.Y >= 0 &&
                     pt.X <= widget->headerButton.ActualWidth() &&
                     pt.Y <= widget->headerButton.ActualHeight();
        } catch (...) {}
        if (inside && GetKeyState(VK_SHIFT) >= 0 && GetKeyState(VK_CONTROL) >= 0) {
            ToggleFolder(folderNumber);
        }
    });
    w.contextToken = w.headerButton.ContextRequested(
        [folderNumber, weakBtn = winrt::make_weak(w.headerButton)](const UIElement&, const ContextRequestedEventArgs& ev) {
            if (g_stopping || g_uiThread != GetCurrentThreadId()) return;
            ev.Handled(true);
            if (auto btn = weakBtn.get()) ShowFolderMenu(folderNumber, btn);
        });

    w.lastCapsuleTheme = w.lastHoverTheme;
    w.capsuleBorder = MakeCapsuleBorder(w.lastCapsuleTheme, w.capsuleDivider);
    w.capsuleShapeHost = Grid();
    w.capsuleShapeHost.Width(1);
    w.capsuleShapeHost.Height(1);
    w.capsuleShapeHost.IsHitTestVisible(false);
    Canvas::SetLeft(w.capsuleShapeHost, 0.0);
    Canvas::SetTop(w.capsuleShapeHost, 0.0);

    g_overlay.backCanvas.Children().Append(w.capsuleShapeHost);
    g_overlay.backCanvas.Children().Append(w.capsuleBorder);
    EnsureCapsuleShapeVisual(w, w.lastCapsuleTheme);
    g_overlay.frontCanvas.Children().Append(w.headerButton);
    w.lastIconRetryTick = GetTickCount64();
    return w;
}

void ApplyFolders(bool forceLayout) {
    if (g_drag.source || g_inApplyFolders) return;
    struct ApplyGuard {
        ApplyGuard() { g_inApplyFolders = true; }
        ~ApplyGuard() { g_inApplyFolders = false; }
    } applyGuard;

    auto root = PrimaryRoot();
    if (!root || root != g_root) {
        CloseFolderEditor();
        CloseFolderMenu();
        RestoreAllWidgets();
        ClearOverlayHost();
        g_pendingEditor = {};
        g_root = root;
    }

    std::erase_if(g_expandedFolders, [](unsigned number) {
        return std::ranges::none_of(g_folders, [number](const StoredFolder& folder) {
            return folder.number == number;
        });
    });
    if (!root || (g_folders.empty() && g_widgets.empty())) return;

    struct VisibleFolder {
        const StoredFolder* stored{};
        Folder members;
        InlinePartition partition;
        bool expanded{};
        bool hasNonRunning{};
        FolderHeaderMode headerMode{FolderHeaderMode::CollapsedIcon};
        std::vector<const Task*> collapsedTasks;
        std::vector<const Task*> inlineTasks;
    };

    const auto tasks = Tasks();
    if (auto mainRep = g_overlay.mainRepeater.get()) {
        try {
            struct RepInfo {
                int idx{};
                bool vis{};
                bool pin{};
                bool run{};
                double x{};
                Id label;
            };
            std::vector<RepInfo> infos;
            const int cnt = VisualTreeHelper::GetChildrenCount(mainRep);
            for (int i = 0; i < cnt; ++i) {
                auto ch = VisualTreeHelper::GetChild(mainRep, i).try_as<FrameworkElement>();
                if (!ch) continue;
                auto btn = FindFirstTaskListButton(ch);
                const int rIdx = GetRepeaterElementIndex(mainRep, btn ? btn : ch);
                const bool vis = ch.Visibility() == Visibility::Visible &&
                                 (!btn || btn.Visibility() == Visibility::Visible);
                Rect r{};
                const double rx = UntransformedBoundsIn(ch, mainRep, r) ? static_cast<double>(r.X) : -1.0;
                if (btn) {
                    auto t = ReadTask(btn, false);
                    bool pin = false;
                    if (t.model) {
                        auto grp = static_cast<const BYTE*>(t.Implementation()) + 0xb8;
                        if (*reinterpret_cast<void* const*>(grp)) pin = g_isPinned(grp);
                    }
                    Id lbl = t.id.empty() ? Id(L"?btn") : t.id;
                    if (lbl.size() > 14) lbl = lbl.substr(0, 14);
                    infos.push_back({rIdx, vis, pin, t.running, rx, lbl});
                } else {
                    Id cn(winrt::get_class_name(ch));
                    if (cn.size() > 14) cn = cn.substr(cn.size() - 14);
                    infos.push_back({rIdx, vis, false, false, rx, L"@" + cn});
                }
            }
            std::stable_sort(infos.begin(), infos.end(),
                             [](const RepInfo& a, const RepInfo& b) { return a.idx < b.idx; });
            Id dump;
            for (size_t i = 0; i < infos.size(); ++i) {
                if (i) dump += L" | ";
                wchar_t buf[96]{};
                swprintf_s(buf, L"%d:%c%c%c@%d:%ls", infos[i].idx,
                           infos[i].vis ? L'V' : L'C',
                           infos[i].pin ? L'P' : L'U',
                           infos[i].run ? L'R' : L'S',
                           static_cast<int>(lround(infos[i].x)),
                           infos[i].label.c_str());
                dump += buf;
            }
            static Id lastDump = L"\xff";
            if (dump != lastDump) {
                lastDump = dump;
                Wh_SetStringValue(L"debugRepeaterDump", dump.c_str());
            }
        } catch (...) {}
    }
    const ULONGLONG now = GetTickCount64();
    auto isDropLayout = [&](unsigned number) {
        return now < g_dropLayoutUntil &&
               (number == g_dropLayoutSourceFolder || number == g_dropLayoutTargetFolder);
    };
    if (g_pendingOrderSyncFolder != 0) {
        if (now > g_pendingOrderSyncUntilTick) {
            g_pendingOrderSyncFolder = 0;
        } else if (now >= g_pendingOrderSyncStartTick) {
            auto fIt = std::ranges::find(g_folders, g_pendingOrderSyncFolder, &StoredFolder::number);
            if (fIt == g_folders.end()) {
                g_pendingOrderSyncFolder = 0;
            } else {
                Folder visibleOrder;
                for (const auto& t : tasks) {
                    if (t.element.Visibility() != Visibility::Visible) continue;
                    if (std::ranges::find(fIt->members, t.id) != fIt->members.end()) {
                        visibleOrder.push_back(t.id);
                    }
                }
                if (ReorderFolderMembers(g_pendingOrderSyncFolder, visibleOrder)) {
                    if (auto* w = FindWidget(g_pendingOrderSyncFolder)) {
                        w->memberVisualOrder.clear();
                    }
                }
            }
        }
    }

    std::vector<VisibleFolder> visible;
    for (const auto& folder : g_folders) {
        VisibleFolder item;
        item.stored = &folder;
        item.expanded = g_expandedFolders.contains(folder.number);
        std::vector<MemberState> states;
        for (const auto& id : folder.members) {
            auto task = FindTask(tasks, id);
            if (task == tasks.end()) continue;
            item.members.push_back(id);
            if (!task->running) item.hasNonRunning = true;
            states.push_back({id, task->running});
        }
        if (item.members.size() < 2) continue;

        item.partition = PartitionFolderMembers(states, item.expanded);
        for (const auto& t : tasks) {
            if (std::ranges::find(item.members, t.id) == item.members.end()) continue;
            if (std::ranges::find(item.partition.gridIds, t.id) != item.partition.gridIds.end()) {
                item.collapsedTasks.push_back(&t);
            } else {
                item.inlineTasks.push_back(&t);
            }
        }
        item.headerMode = ClassifyFolderHeaderMode(item.expanded, !item.inlineTasks.empty(), item.hasNonRunning);
        // Align inlineIds order with left-to-right physical task order.
        item.partition.inlineIds.clear();
        for (const auto* t : item.inlineTasks) item.partition.inlineIds.push_back(t->id);
        visible.push_back(std::move(item));
    }

    const bool removedWidget = std::erase_if(g_widgets, [&](FolderWidget& w) {
        if (w.collapsing && !isDropLayout(w.folderNumber) && now - w.collapsingStartTick < 400) return false;
        const bool keep = std::ranges::any_of(visible, [&](const VisibleFolder& v) {
            return v.stored->number == w.folderNumber;
        });
        if (!keep) DestroyWidget(w);
        return !keep;
    }) != 0;

    const bool hasOverlay = EnsureOverlayHost();
    if (!hasOverlay) return;

    const SlotMetrics metrics = MeasureSlotMetrics(tasks);
    bool needLayoutUpdate = forceLayout || removedWidget;
    Id badgeDiag;
    size_t expandedCount = 0;

    for (auto& folder : visible) {
        const unsigned num = folder.stored->number;
        const bool wantSpacer = folder.inlineTasks.empty();
        const FolderHeaderMode wantMode = folder.headerMode;
        const double wantHeaderWidth = ResolveHeaderWidthForMode(wantMode, metrics.width, kBarHeaderWidth);
        if (!folder.inlineTasks.empty()) ++expandedCount;

        auto* existing = FindWidget(num);
        if (existing && existing->collapsing && !isDropLayout(num) && now - existing->collapsingStartTick < 400) {
            continue;
        }
        if (existing && existing->collapsing) {
            CancelCollapseBatch(*existing);
        }

        // Order folder members by live visual X when visible, falling back to remembered
        // physical visual order BEFORE checking slotsMatch so periodic refreshes during expand
        // never mismatch order and abort in-flight animations.
        const Folder knownOrder = existing ? existing->memberVisualOrder : Folder{};
        auto sortMembers = [&](std::vector<const Task*>& list) {
            auto rankOf = [&](const Id& id) {
                if (!knownOrder.empty()) {
                    auto it = std::ranges::find(knownOrder, id);
                    if (it != knownOrder.end()) return static_cast<size_t>(it - knownOrder.begin());
                }
                auto it = std::ranges::find(folder.members, id);
                return knownOrder.size() +
                       (it != folder.members.end() ? static_cast<size_t>(it - folder.members.begin())
                                                   : folder.members.size());
            };
            struct RankedMember {
                const Task* task;
                bool hasBounds;
                float x;
                size_t rank;
                int repeaterIndex;
            };
            // Collapsed pins have no live X. Use physical indices while realizing them
            // so a running member after those pins does not inherit the header margin.
            const bool newExpansion = folder.expanded && (!existing || !existing->expanded);
            auto repeater = isDropLayout(num) || newExpansion ? g_overlay.mainRepeater.get() : FrameworkElement{nullptr};
            std::vector<RankedMember> ranked;
            ranked.reserve(list.size());
            for (const auto* task : list) {
                Rect bounds{};
                const bool hasBounds =
                    UntransformedBoundsInOverlay(task->element, bounds) && std::isfinite(bounds.X);
                const int index = repeater ? GetRepeaterElementIndex(repeater, task->element) : -1;
                ranked.push_back({task, hasBounds, hasBounds ? bounds.X : 0.0f, rankOf(task->id), index});
            }
            std::stable_sort(ranked.begin(), ranked.end(), [](const RankedMember& a, const RankedMember& b) {
                if ((a.repeaterIndex >= 0) != (b.repeaterIndex >= 0)) return a.repeaterIndex >= 0;
                if (a.repeaterIndex != b.repeaterIndex) return a.repeaterIndex < b.repeaterIndex;
                if (a.hasBounds != b.hasBounds) return a.hasBounds;
                if (a.x != b.x) return a.x < b.x;
                return a.rank < b.rank;
            });
            std::ranges::transform(ranked, list.begin(), &RankedMember::task);
        };
        sortMembers(folder.inlineTasks);
        sortMembers(folder.collapsedTasks);
        folder.partition.inlineIds.clear();
        for (const auto* t : folder.inlineTasks) folder.partition.inlineIds.push_back(t->id);
        const Task* primaryTask = !folder.inlineTasks.empty() ? folder.inlineTasks.front()
                                                              : folder.collapsedTasks.front();

        if (existing) {
            bool slotsMatch = (existing->inlineElements.size() == folder.inlineTasks.size()) &&
                              (existing->primaryTaskElement == primaryTask->element) &&
                              (existing->primaryIsSpacer == wantSpacer) &&
                              (existing->headerMode == wantMode) &&
                              (std::abs(existing->headerWidth - wantHeaderWidth) <= 0.25);
            if (slotsMatch) {
                for (size_t i = 0; i < folder.inlineTasks.size(); ++i) {
                    if (existing->inlineElements[i] != folder.inlineTasks[i]->element ||
                        folder.inlineTasks[i]->element.Visibility() != Visibility::Visible) {
                        slotsMatch = false;
                        break;
                    }
                }
            }
            if (slotsMatch) {
                const auto hiddenTasks = folder.collapsedTasks | std::views::drop(wantSpacer ? 1 : 0);
                size_t hiddenCount = 0;
                size_t spacerCount = 0;
                for (auto& mt : existing->modifiedTasks) {
                    if (mt.isHidden) {
                        if (mt.element.Visibility() != Visibility::Collapsed ||
                            !std::ranges::any_of(hiddenTasks, [&](const Task* task) {
                                return task->element == mt.element && task->id == mt.id;
                            })) {
                            slotsMatch = false;
                            break;
                        }
                        ++hiddenCount;
                    }
                    if (mt.isSpacer) {
                        if (mt.element != primaryTask->element || mt.id != primaryTask->id) {
                            slotsMatch = false;
                            break;
                        }
                        ++spacerCount;
                        KeepSpacerHidden(mt, true, isDropLayout(num));
                    }
                    if (mt.hasLeftMargin) {
                        const double expectedLeft = mt.originalMarginLeft + existing->addedLeftMargin;
                        if (std::abs(mt.element.Margin().Left - expectedLeft) > 0.5) {
                            slotsMatch = false;
                            break;
                        }
                    }
                }
                slotsMatch = slotsMatch &&
                    FolderTaskChangesComplete(wantSpacer, spacerCount, std::ranges::size(hiddenTasks), hiddenCount);
            }

            const Id newName = FolderName(*folder.stored);
            if (existing->lastFolderName != newName) {
                existing->lastFolderName = newName;
                AutomationProperties::SetName(existing->headerButton, newName);
                if (existing->tooltip) existing->tooltip.Content(MakeTooltipContent(newName));
                for (auto& mt : existing->modifiedTasks) {
                    if (mt.isSpacer) RefreshSpacerTooltip(mt, newName);
                }
            }

            if (slotsMatch && existing->gridIds == folder.partition.gridIds &&
                existing->appearance == folder.stored->appearance &&
                existing->members == folder.members &&
                existing->expanded == folder.expanded &&
                VisualTreeHelper::GetParent(existing->headerButton) == g_overlay.frontCanvas &&
                VisualTreeHelper::GetParent(existing->capsuleBorder) == g_overlay.backCanvas) {
                existing->slotWidth = metrics.width;
                existing->slotHeight = metrics.height;
                existing->slotGap = metrics.gap;
                RefreshMissingFolderIcons(*existing, tasks);
                const auto summary = ComputeFolderBadge(folder.collapsedTasks);
                UpdateFolderBadge(*existing, summary, primaryTask->element.ActualTheme());
                if (!badgeDiag.empty()) badgeDiag += L";";
                badgeDiag += std::to_wstring(num) + L":" +
                             std::to_wstring(summary.count) + (summary.hasDot ? L"*" : L"");
                continue;
            }
        }

        const Folder prevInlineIds = existing ? existing->inlineIds : Folder{};
        const double prevInlineCount = static_cast<double>(prevInlineIds.size());
        const FolderHeaderMode prevHeaderMode = existing ? existing->headerMode : FolderHeaderMode::CollapsedIcon;
        const bool hadWidgetBefore = (existing != nullptr);
        const bool suppressAnimForDrop = isDropLayout(num) ||
            (g_pendingOrderSyncFolder == num && now <= g_pendingOrderSyncUntilTick);
        const bool barToIconTransition =
            hadWidgetBefore && !suppressAnimForDrop && !existing->collapsing &&
            existing->collapseGhosts.empty() && !existing->headerCollapseGhost &&
            prevHeaderMode == FolderHeaderMode::CollapsedBar &&
            wantMode == FolderHeaderMode::CollapsedIcon;
        const bool iconToBarTransition =
            hadWidgetBefore && !suppressAnimForDrop && !existing->collapsing &&
            existing->collapseGhosts.empty() && !existing->headerCollapseGhost &&
            prevHeaderMode == FolderHeaderMode::CollapsedIcon &&
            wantMode == FolderHeaderMode::CollapsedBar;

        double prevCapLeft = existing ? existing->lastHeaderLeft : 0.0;
        double prevCapTop = existing ? existing->lastHeaderTop : 0.0;
        double prevCapWidth = kBarHeaderWidth + metrics.gap + metrics.width;
        double oldFolderRight = (existing && existing->lastHeaderLeft > -1e8)
                                    ? (existing->lastHeaderLeft + existing->headerWidth)
                                    : 0.0;
        std::unordered_map<void*, float> prevSurvivingLocalX;
        if (existing) {
            auto mainRep = g_overlay.mainRepeater.get();
            for (const auto& el : existing->inlineElements) {
                Rect r{};
                if (UntransformedBoundsInOverlay(el, r)) {
                    oldFolderRight = (std::max)(oldFolderRight, static_cast<double>(r.X + r.Width));
                }
                if (mainRep) {
                    auto item = FindRepeaterItem(el, mainRep);
                    if (!item) item = el;
                    Rect lr{};
                    if (StaticRectInDirectParent(item, lr)) {
                        if (void* k = CanonicalUnknown(el)) prevSurvivingLocalX[k] = lr.X;
                    }
                }
            }
            if (barToIconTransition && oldFolderRight - prevCapLeft > metrics.width + 2.0) {
                prevCapWidth = oldFolderRight - prevCapLeft;
            }
        }
        FrameworkElement prevRightNeighborItem{nullptr};
        float prevRightNeighborStartX = 0.0f;
        if (existing && oldFolderRight > 0.0) {
            FindRightNeighborByVisualX(*existing, oldFolderRight,
                                       prevRightNeighborItem, prevRightNeighborStartX);
        }
        FrameworkElement prevIconForBarGhost{nullptr};
        if (iconToBarTransition && existing && existing->folderIcon) {
            prevIconForBarGhost = existing->folderIcon;
            existing->folderIcon = nullptr;
        }

        if (existing) {
            RestoreModifiedTasks(existing->modifiedTasks);
            existing->addedLeftMargin = 0.0;
        }

        // Capture full visual left-to-right order whenever all members currently have live bounds.
        Folder observedOrder;
        {
            std::vector<std::pair<double, Id>> allVisible;
            bool allHaveBounds = true;
            for (const auto& id : folder.members) {
                auto tIt = FindTask(tasks, id);
                Rect r{};
                if (tIt == tasks.end() || !UntransformedBoundsInOverlay(tIt->element, r)) {
                    allHaveBounds = false;
                    break;
                }
                allVisible.emplace_back(static_cast<double>(r.X), id);
            }
            if (allHaveBounds && allVisible.size() == folder.members.size()) {
                std::stable_sort(allVisible.begin(), allVisible.end(),
                                 [](const auto& a, const auto& b) { return a.first < b.first; });
                for (const auto& [_, id] : allVisible) observedOrder.push_back(id);
            }
        }

        const auto theme = primaryTask->element.ActualTheme();
        FrameworkElement prevIconForExpand{nullptr};
        if (!existing) {
            g_widgets.push_back(CreateFolderWidgetShell(num, *folder.stored, *primaryTask, metrics,
                                                        folder.partition, tasks, wantMode));
            existing = &g_widgets.back();
        } else {
            existing->slotWidth = metrics.width;
            existing->slotHeight = metrics.height;
            existing->slotGap = metrics.gap;
            if (existing->capsuleShapeHost &&
                VisualTreeHelper::GetParent(existing->capsuleShapeHost) != g_overlay.backCanvas) {
                g_overlay.backCanvas.Children().Append(existing->capsuleShapeHost);
            }
            if (VisualTreeHelper::GetParent(existing->capsuleBorder) != g_overlay.backCanvas) {
                g_overlay.backCanvas.Children().Append(existing->capsuleBorder);
            }
            if (VisualTreeHelper::GetParent(existing->headerButton) != g_overlay.frontCanvas) {
                g_overlay.frontCanvas.Children().Append(existing->headerButton);
            }
            const bool needIconRebuild =
                wantMode != FolderHeaderMode::CollapsedBar &&
                (existing->gridIds != folder.partition.gridIds ||
                 existing->appearance != folder.stored->appearance ||
                 existing->members != folder.members ||
                 existing->headerMode == FolderHeaderMode::CollapsedBar ||
                 !existing->folderIcon);
            if (needIconRebuild) {
                if (existing->headerMode == FolderHeaderMode::CollapsedIcon &&
                    wantMode == FolderHeaderMode::ExpandedIcon) {
                    prevIconForExpand = existing->folderIcon;
                }
                auto iconEl = FindNamed(primaryTask->element, L"Icon");
                existing->folderIconSize = ResolveFolderIconSize(iconEl, folder.stored->appearance.style);
                existing->folderIcon = FolderIcon(primaryTask->element, folder.partition.gridIds,
                                                  folder.stored->appearance, tasks,
                                                  existing->folderIconSize, &existing->missingIcons);
                existing->folderIcon.IsHitTestVisible(false);
                existing->folderIcon.HorizontalAlignment(HorizontalAlignment::Center);
                existing->folderIcon.VerticalAlignment(VerticalAlignment::Center);
            }
            if (existing->headerMode != wantMode || needIconRebuild) {
                const bool preserveCollapsePreview =
                    !needIconRebuild &&
                    existing->headerMode != FolderHeaderMode::CollapsedBar &&
                    wantMode != FolderHeaderMode::CollapsedBar;
                ApplyHeaderModeVisuals(*existing, wantMode, theme, preserveCollapsePreview);
            }
        }

        if (iconToBarTransition && prevIconForBarGhost && g_overlay.frontCanvas) {
            try {
                ClearCollapseGhosts(*existing);
                Grid ghostHost;
                ghostHost.Width(metrics.width);
                ghostHost.Height(metrics.height);
                ghostHost.IsHitTestVisible(false);
                prevIconForBarGhost.Visibility(Visibility::Visible);
                ResetCompositionVisual(prevIconForBarGhost, 1.0f);
                ghostHost.Children().Append(prevIconForBarGhost);
                Canvas::SetLeft(ghostHost, prevCapLeft);
                Canvas::SetTop(ghostHost, prevCapTop);
                g_overlay.frontCanvas.Children().InsertAt(0, ghostHost);
                existing->headerCollapseGhost = ghostHost;
                existing->collapseGhostEndTick = now + 260;
            } catch (...) {}
        }

        existing->members = folder.members;
        if (!observedOrder.empty()) {
            existing->memberVisualOrder = std::move(observedOrder);
        } else if (existing->memberVisualOrder.size() != folder.members.size()) {
            existing->memberVisualOrder = folder.members;
        }
        existing->inlineIds = folder.partition.inlineIds;
        existing->gridIds = folder.partition.gridIds;
        existing->expanded = folder.expanded;
        existing->appearance = folder.stored->appearance;
        existing->primaryTaskElement = primaryTask->element;
        existing->primaryTaskId = primaryTask->id;
        existing->primaryIsSpacer = wantSpacer;
        existing->addedLeftMargin = 0.0;
        existing->inlineElements.clear();
        for (const auto* t : folder.inlineTasks) existing->inlineElements.push_back(t->element);

        if (wantSpacer) {
            const auto* spacer = primaryTask;
            auto oldOpacity = spacer->element.ReadLocalValue(UIElement::OpacityProperty());
            DockResetElementTransforms(spacer->element);
            {
                auto& mt = existing->modifiedTasks.emplace_back(ModifiedTask{
                    .element = spacer->element,
                    .buttonUnknown = CanonicalUnknown(spacer->element),
                    .id = spacer->id,
                    .isSpacer = true,
                    .oldOpacity = CanRestore(oldOpacity) ? oldOpacity : nullptr});
                KeepSpacerHidden(mt, true, true);
                RefreshSpacerTooltip(mt, FolderName(*folder.stored));
                auto weakSpacer = winrt::make_weak(spacer->element);
                mt.spacerEnteredToken = spacer->element.PointerEntered([num](auto&&, auto&&) {
                    if (g_stopping || g_uiThread != GetCurrentThreadId() || g_drag.source) return;
                    if (auto* w = FindWidget(num); w && w->headerMode == FolderHeaderMode::CollapsedIcon) {
                        AnimateHoverPill(w->hoverPill, 1.0f, 110);
                        KeepWidgetSpacerHidden(*w, false);
                    }
                });
                auto endSpacerHover = [num]() {
                    if (g_stopping || g_uiThread != GetCurrentThreadId()) return;
                    if (g_drag.draggingCollapsedFolder == num) return;
                    if (auto* w = FindWidget(num)) {
                        w->pointerPressed = false;
                        AnimateHoverPill(w->hoverPill, 0.0f, 140);
                        AnimateAnchorScale(w->anchorHost, 1.0f, 150, true);
                    }
                };
                mt.spacerExitedToken = spacer->element.PointerExited([endSpacerHover](auto&&, auto&&) { endSpacerHover(); });
                mt.spacerCanceledToken = spacer->element.PointerCanceled([endSpacerHover](auto&&, auto&&) { endSpacerHover(); });
                mt.spacerCaptureLostToken = spacer->element.PointerCaptureLost([endSpacerHover](auto&&, auto&&) { endSpacerHover(); });
                mt.spacerPressedToken = spacer->element.PointerPressed(
                    [num, weakSpacer](const IInspectable&, const PointerRoutedEventArgs& ev) {
                        if (g_stopping || g_uiThread != GetCurrentThreadId() || g_drag.source) return;
                        auto* w = FindWidget(num);
                        auto sp = weakSpacer.get();
                        if (!w || !sp || w->headerMode != FolderHeaderMode::CollapsedIcon) return;
                        try {
                            if (!ev.GetCurrentPoint(sp).Properties().IsLeftButtonPressed()) return;
                        } catch (...) { return; }
                        w->pointerPressed = true;
                        DockResetIdleBounce();
                        AnimateHoverPill(w->hoverPill, 0.75f, 70);
                        AnimateAnchorScale(w->anchorHost, 0.94f, 65, false);
                    });
                mt.spacerReleasedToken = spacer->element.PointerReleased(
                    [num](const IInspectable&, const PointerRoutedEventArgs&) {
                        if (g_stopping || g_uiThread != GetCurrentThreadId()) return;
                        if (g_drag.draggingCollapsedFolder == num) return;
                        if (auto* w = FindWidget(num); w && w->pointerPressed) {
                            w->pointerPressed = false;
                            if (w->headerMode == FolderHeaderMode::CollapsedIcon) {
                                AnimateHoverPill(w->hoverPill, 1.0f, 110);
                            }
                            AnimateAnchorScale(w->anchorHost, 1.0f, 120, true);
                        }
                    });
            }
            for (const auto* task : folder.collapsedTasks | std::views::drop(1)) {
                auto oldVis = task->element.ReadLocalValue(UIElement::VisibilityProperty());
                if (!(CanRestore(oldVis) || oldVis.try_as<IReference<Visibility>>())) continue;
                DockResetElementTransforms(task->element);
                task->element.Visibility(Visibility::Collapsed);
                ResetCompositionVisual(task->element, 1.0f);
                existing->modifiedTasks.push_back({.element = task->element,
                                                   .buttonUnknown = CanonicalUnknown(task->element),
                                                   .id = task->id,
                                                   .isHidden = true,
                                                   .oldVisibility = oldVis});
            }
            if (existing->capsuleBorder) {
                existing->capsuleBorder.Visibility(Visibility::Collapsed);
                ResetCompositionVisual(existing->capsuleBorder, 1.0f);
            }
            if (existing->capsuleRootVisual && existing->collapseGhosts.empty() &&
                !barToIconTransition && now >= existing->capsuleFadeOutEndTick) {
                try { existing->capsuleRootVisual.IsVisible(false); } catch (...) {}
            }
        } else {
            for (const auto* task : folder.collapsedTasks) {
                auto oldVis = task->element.ReadLocalValue(UIElement::VisibilityProperty());
                if (!(CanRestore(oldVis) || oldVis.try_as<IReference<Visibility>>())) continue;
                DockResetElementTransforms(task->element);
                task->element.Visibility(Visibility::Collapsed);
                ResetCompositionVisual(task->element, 1.0f);
                existing->modifiedTasks.push_back({.element = task->element,
                                                   .buttonUnknown = CanonicalUnknown(task->element),
                                                   .id = task->id,
                                                   .isHidden = true,
                                                   .oldVisibility = oldVis});
            }
            if (existing->capsuleBorder) {
                const float wantBorderOp = (existing->capsuleRootVisual && !g_drag.source) ? 0.0f : 1.0f;
                existing->capsuleBorder.Opacity(static_cast<double>(wantBorderOp));
                ResetCompositionVisual(existing->capsuleBorder, wantBorderOp);
            }
            const auto* firstInline = folder.inlineTasks.front();
            auto oldMargin = firstInline->element.ReadLocalValue(FrameworkElement::MarginProperty());
            if (CanRestore(oldMargin) || oldMargin.try_as<IReference<Thickness>>()) {
                const Thickness baseMargin = firstInline->element.Margin();
                const double extraLeft = wantHeaderWidth + metrics.gap;
                firstInline->element.Margin({baseMargin.Left + extraLeft,
                                             baseMargin.Top, baseMargin.Right, baseMargin.Bottom});
                firstInline->element.InvalidateMeasure();
                firstInline->element.InvalidateArrange();
                existing->addedLeftMargin = extraLeft;
                existing->modifiedTasks.push_back({.element = firstInline->element,
                                                   .buttonUnknown = CanonicalUnknown(firstInline->element),
                                                   .id = firstInline->id,
                                                   .hasLeftMargin = true,
                                                   .oldMargin = oldMargin,
                                                   .originalMarginLeft = baseMargin.Left});
            }
        }

        const auto summary = ComputeFolderBadge(folder.collapsedTasks);
        UpdateFolderBadge(*existing, summary, theme, !suppressAnimForDrop);
        if (!badgeDiag.empty()) badgeDiag += L";";
        badgeDiag += std::to_wstring(num) + L":" +
                     std::to_wstring(summary.count) + (summary.hasDot ? L"*" : L"");
        needLayoutUpdate = true;
        DockMarkDirty();

        if (barToIconTransition) {
            existing->capsuleFadeOutEndTick = now + 215;
            existing->anchorLockUntilTick = (std::max)(existing->anchorLockUntilTick, now + 320);
            existing->toggleMouseX = g_dock.lastMouseX;
            existing->toggleLeftFreeze = true;
            if (auto mainRepeater = g_overlay.mainRepeater.get()) {
                mainRepeater.InvalidateMeasure();
                mainRepeater.InvalidateArrange();
            }
            try { g_overlay.parent.UpdateLayout(); } catch (...) {}
            SyncOverlayGeometry();
            try { g_overlay.backCanvas.UpdateLayout(); } catch (...) {}
            try { g_overlay.frontCanvas.UpdateLayout(); } catch (...) {}
            AnimateHeaderModeMorph(*existing, false, 230, true, 0);
            if (existing->capsuleRootVisual && existing->capRectGeom && existing->capRectShape) {
                try {
                    auto comp = existing->capsuleRootVisual.Compositor();
                    if (comp) {
                        auto easeInOut = comp.CreateCubicBezierEasingFunction({0.4f, 0.0f}, {0.2f, 1.0f});
                        try { existing->capRectShape.StopAnimation(L"Offset"); } catch (...) {}
                        try { existing->capRectGeom.StopAnimation(L"Size"); } catch (...) {}
                        try { existing->capsuleRootVisual.StopAnimation(L"Opacity"); } catch (...) {}
                        if (existing->capsuleDividerVisual) {
                            try { existing->capsuleDividerVisual.StopAnimation(L"Opacity"); } catch (...) {}
                            existing->capsuleDividerVisual.Opacity(0.0f);
                        }
                        existing->capExpressionsActive = false;
                        existing->capBoundMemberKeys.clear();

                        const float capH = (std::max)(1.0f, static_cast<float>(metrics.height - 7.0));
                        const float startW = (std::max)(1.0f, static_cast<float>(prevCapWidth - 3.0));
                        const float endW = (std::max)(1.0f, static_cast<float>(metrics.width - 3.0));
                        const float capL = static_cast<float>((existing->lastHeaderLeft > -1e8 ? existing->lastHeaderLeft : prevCapLeft) + 1.5);
                        const float capT = static_cast<float>((existing->lastHeaderTop > -1e8 ? existing->lastHeaderTop : prevCapTop) + 3.5);
                        existing->capRectShape.Offset({capL, capT});
                        existing->capRectGeom.Size({startW, capH});
                        existing->capsuleRootVisual.Opacity(1.0f);
                        existing->capsuleRootVisual.IsVisible(true);

                        auto szAnim = comp.CreateVector2KeyFrameAnimation();
                        szAnim.Duration(std::chrono::milliseconds(195));
                        szAnim.InsertKeyFrame(0.0f, {startW, capH});
                        szAnim.InsertKeyFrame(1.0f, {endW, capH}, easeInOut);
                        existing->capRectGeom.StartAnimation(L"Size", szAnim);

                        auto opAnim = comp.CreateScalarKeyFrameAnimation();
                        opAnim.Duration(std::chrono::milliseconds(185));
                        opAnim.InsertKeyFrame(0.0f, 1.0f);
                        opAnim.InsertKeyFrame(1.0f, 0.0f, easeInOut);
                        existing->capsuleRootVisual.StartAnimation(L"Opacity", opAnim);
                    }
                } catch (...) {}
            }
            needLayoutUpdate = false;
        } else if (hadWidgetBefore && !folder.inlineTasks.empty()) {
            const bool gainedInline = !suppressAnimForDrop &&
                std::ranges::any_of(existing->inlineIds, [&](const Id& id) {
                    return std::ranges::find(prevInlineIds, id) == prevInlineIds.end();
                });
            const bool barToExpandedHeader = !suppressAnimForDrop &&
                prevHeaderMode == FolderHeaderMode::CollapsedBar &&
                wantMode == FolderHeaderMode::ExpandedIcon;
            if (gainedInline || barToExpandedHeader) {
                // Mark this widget as self-transitioning BEFORE SyncOverlayGeometry() so it keeps
                // anchoring to its stationary left neighbor (never its margin-shifted primaryTask),
                // while sibling folders remain anchored to their own primaryTaskElement and glide smoothly.
                existing->expandingHoldEndTick = now + 95;
                existing->expandingEndTick = now + 440;
                existing->anchorLockUntilTick = now + 500;
                if (auto mainRepeater = g_overlay.mainRepeater.get()) {
                    mainRepeater.InvalidateMeasure();
                    mainRepeater.InvalidateArrange();
                }
                try { g_overlay.parent.UpdateLayout(); } catch (...) {}
                SyncOverlayGeometry();
                try { g_overlay.backCanvas.UpdateLayout(); } catch (...) {}
                try { g_overlay.frontCanvas.UpdateLayout(); } catch (...) {}
                StartExpandCompositionAnimation(*existing, prevInlineIds, prevInlineCount,
                                                prevHeaderMode, prevIconForExpand,
                                                prevRightNeighborItem, prevRightNeighborStartX,
                                                prevSurvivingLocalX, oldFolderRight);
                needLayoutUpdate = false;
            }
        }
    }

    if (needLayoutUpdate) {
        if (auto mainRepeater = g_overlay.mainRepeater.get()) {
            mainRepeater.InvalidateMeasure();
            mainRepeater.InvalidateArrange();
        }
        try { g_overlay.parent.UpdateLayout(); } catch (...) {}
    }
    SyncOverlayGeometry();
    if (needLayoutUpdate) {
        if (g_overlay.backCanvas) {
            try { g_overlay.backCanvas.UpdateLayout(); } catch (...) {}
        }
        if (g_overlay.frontCanvas) {
            try { g_overlay.frontCanvas.UpdateLayout(); } catch (...) {}
        }
    }

    const Id layoutDiag = L"widgets=" + std::to_wstring(g_widgets.size()) +
                          L";expanded=" + std::to_wstring(expandedCount) +
                          L";slot=" + std::to_wstring(lround(metrics.width)) +
                          L"x" + std::to_wstring(lround(metrics.height)) +
                          L"+" + std::to_wstring(lround(metrics.gap));
    static Id lastLayoutDiag = L"\xff";
    if (layoutDiag != lastLayoutDiag) {
        lastLayoutDiag = layoutDiag;
        Wh_SetStringValue(L"debugInlineLayout", layoutDiag.c_str());
    }
    static Id lastBadgeDiag = L"\xff";
    if (badgeDiag != lastBadgeDiag) {
        lastBadgeDiag = badgeDiag;
        Wh_SetStringValue(L"debugFolderBadge", badgeDiag.c_str());
    }
}

FlyoutPlacementMode FolderPlacement(const RECT& tray, const RECT& monitor) {
    if (tray.right - tray.left >= tray.bottom - tray.top) {
        return tray.top + tray.bottom < monitor.top + monitor.bottom
                   ? FlyoutPlacementMode::Bottom : FlyoutPlacementMode::Top;
    }
    return tray.left + tray.right < monitor.left + monitor.right
               ? FlyoutPlacementMode::Right : FlyoutPlacementMode::Left;
}

MONITORINFO TaskbarMonitor(RECT& tray) {
    MONITORINFO monitor{sizeof(monitor)};
    if (!GetWindowRect(g_tray, &tray) ||
        !GetMonitorInfoW(MonitorFromRect(&tray, MONITOR_DEFAULTTONEAREST), &monitor)) {
        monitor.cbSize = 0;
    }
    return monitor;
}

template <typename T>
FlyoutPlacementMode PositionFlyout(const T& flyout) {
    RECT tray{};
    const auto monitor = TaskbarMonitor(tray);
    const auto placement = monitor.cbSize ? FolderPlacement(tray, monitor.rcMonitor)
                                          : FlyoutPlacementMode::Top;
    flyout.Placement(placement);
    flyout.ShouldConstrainToRootBounds(false);
    return placement;
}

template <typename Edit>
bool EditFolder(unsigned number, const Edit& edit) {
    auto folders = g_folders;
    const auto folder = std::ranges::find(folders, number, &StoredFolder::number);
    if (folder == folders.end()) return false;
    edit(folder->appearance);
    if (!SaveFolders(std::move(folders))) return false;
    PostMessageW(g_tray, g_refreshMessage, 0, 0);
    return true;
}

void OpenFolderEditor(const PendingEditor& pending) {
    const auto element = pending.anchor.get();
    const auto folder = std::ranges::find(g_folders, pending.number, &StoredFolder::number);
    if (!element || folder == g_folders.end()) return;
    const auto* w = FindWidget(pending.number);
    if (!w || w->headerButton != element) return;

    const bool rename = pending.type == Editor::Name;
    CloseFolderEditor();
    g_editor.view = Flyout();
    PositionFlyout(g_editor.view);
    StackPanel content;
    content.Width(292);
    content.Spacing(8);
    TextBox field;
    field.Header(winrt::box_value(rename ? L"資料夾名稱" : L"本機 PNG / JPEG 圖片路徑"));
    field.MaxLength(rename ? 64 : 1024);
    field.Text(rename ? FolderName(*folder) : folder->appearance.path);
    field.PlaceholderText(rename ? winrt::hstring(L"留白使用預設名稱")
                                 : winrt::hstring(L"C:\\Pictures\\folder.png"));
    content.Children().Append(field);
    TextBlock error;
    error.TextWrapping(TextWrapping::Wrap);
    error.Visibility(Visibility::Collapsed);
    content.Children().Append(error);

    Button save;
    save.Content(winrt::box_value(L"儲存"));
    save.HorizontalAlignment(HorizontalAlignment::Stretch);
    content.Children().Append(save);
    g_editor.saveButton = save;
    g_editor.saveToken = save.Click([number = pending.number, field, error, rename](auto&&, auto&&) {
        try {
            Id value(field.Text());
            const auto start = value.find_first_not_of(L" \t\r\n");
            const auto end = value.find_last_not_of(L" \t\r\n");
            value = start == value.npos ? Id{} : value.substr(start, end - start + 1);
            if (!rename && value.size() >= 2 && value.front() == L'"' && value.back() == L'"') {
                value = value.substr(1, value.size() - 2);
            }
            if (!ValidText(value, rename ? 64 : 1024) || (!rename && !LoadCustomIcon(value))) {
                error.Text(rename ? L"請輸入有效的資料夾名稱。"
                                  : L"找不到或無法讀取圖片。請使用小於 4 MB 的本機 PNG 或 JPEG。");
                error.Visibility(Visibility::Visible);
                return;
            }
            if (EditFolder(number, [&](FolderAppearance& appearance) {
                    if (rename) appearance.name = value;
                    else {
                        appearance.style = IconStyle::Custom;
                        appearance.path = value;
                    }
                })) {
                if (g_editor.view) g_editor.view.Hide();
                return;
            }
        } catch (...) {
            Wh_Log(L"Could not update folder appearance");
        }
        error.Text(L"無法儲存資料夾設定。");
        error.Visibility(Visibility::Visible);
    });
    g_editor.closedToken = g_editor.view.Closed([](auto&&, auto&&) {
        if (g_editor.saveButton && g_editor.saveToken) {
            try { g_editor.saveButton.Click(g_editor.saveToken); } catch (...) {}
        }
        if (g_editor.view && g_editor.closedToken) {
            try { g_editor.view.Closed(g_editor.closedToken); } catch (...) {}
        }
        g_editor = {};
    });
    g_editor.view.Content(content);
    g_editor.view.ShowAt(element);
    field.Focus(FocusState::Programmatic);
    field.SelectAll();
}

template <typename Items, typename Handler>
void AddMenuItem(const Items& items, const winrt::hstring& label, Handler&& handler) {
    MenuFlyoutItem item;
    item.Text(label);
    g_menu.clickHandlers.emplace_back(item, item.Click(std::forward<Handler>(handler)));
    items.Append(item);
}

bool ShowFolderMenu(unsigned folderNumber, const FrameworkElement& anchorElement) {
    if (!anchorElement) return false;
    const auto folder = std::ranges::find(g_folders, folderNumber, &StoredFolder::number);
    if (folder == g_folders.end()) return false;
    if (g_menu.view && g_menu.view.IsOpen()) return true;

    CloseFolderEditor();
    CloseFolderMenu();
    g_menu.view = MenuFlyout();
    PositionFlyout(g_menu.view);
    const auto items = g_menu.view.Items();
    const auto number = folder->number;
    const auto currentStyle = folder->appearance.style;
    const auto weakAnchor = winrt::make_weak(anchorElement);
    auto edit = [number, weakAnchor](Editor type) {
        g_pendingEditor = {weakAnchor, number, type};
        if (g_menu.view) g_menu.view.Hide();
        PostMessageW(g_tray, g_editorMessage, 0, 0);
    };
    AddMenuItem(items, L"重新命名", [edit](auto&&, auto&&) { edit(Editor::Name); });

    MenuFlyoutSubItem icons;
    icons.Text(L"資料夾圖示");
    items.Append(icons);
    auto addStyle = [&](IconStyle style, const wchar_t* label) {
        const Id text = currentStyle == style ? Id(L"✓ ") + label : Id(label);
        AddMenuItem(icons.Items(), winrt::hstring(text), [number, style, edit](auto&&, auto&&) {
            if (style == IconStyle::Custom) {
                edit(Editor::IconPath);
                return;
            }
            try {
                EditFolder(number, [=](FolderAppearance& appearance) { appearance.style = style; });
            } catch (...) {
                Wh_Log(L"Could not save the folder icon style");
            }
        });
    };
    addStyle(IconStyle::Windows, L"Windows 資料夾");
    addStyle(IconStyle::Android, L"四格 App 預覽");
    addStyle(IconStyle::Custom, L"自訂圖片…");
    AddMenuItem(items, L"解散資料夾", [number](auto&&, auto&&) {
        try {
            auto folders = g_folders;
            if (std::erase_if(folders, [=](const StoredFolder& item) { return item.number == number; }) &&
                SaveFolders(std::move(folders))) {
                g_expandedFolders.erase(number);
                PostMessageW(g_tray, g_refreshMessage, 0, 0);
            }
        } catch (...) {
            Wh_Log(L"Could not dissolve the folder");
        }
    });
    g_menu.closedToken = g_menu.view.Closed([](auto&&, auto&&) {
        for (auto& [item, token] : g_menu.clickHandlers) {
            try { item.Click(token); } catch (...) {}
        }
        g_menu = {};
        if (g_pendingEditor.number == 0) ClearContextAutoHideGuard();
    });
    ArmContextAutoHideGuard();
    g_dock.isBouncing = false;
    try {
        g_menu.view.ShowAt(anchorElement);
        return true;
    } catch (...) {
        CloseFolderMenu();
        ClearContextAutoHideGuard();
        Wh_Log(L"Could not show folder menu: 0x%08X", winrt::to_hresult().value);
        return false;
    }
}

ULONGLONG g_contextAutoHideRequestTick{0};
ULONGLONG g_contextAutoHideGraceUntilTick{0};
ULONGLONG g_contextMenuWatchUntilTick{0};
bool g_contextSawPopup{false};
bool g_autoHideBlockedByUs{false};
bool g_inAutoHideNotify{false};

void ArmContextAutoHideGuard() {
    const ULONGLONG now = GetTickCount64();
    g_contextAutoHideRequestTick = now;
    g_contextAutoHideGraceUntilTick = now + 900;
    g_contextMenuWatchUntilTick = now + 20000;
    g_contextSawPopup = false;
    g_dock.isBouncing = false;
}

void ClearContextAutoHideGuard() {
    g_contextAutoHideRequestTick = 0;
    g_contextAutoHideGraceUntilTick = 0;
    g_contextMenuWatchUntilTick = 0;
    g_contextSawPopup = false;
}

bool IsShellPopupWindow(HWND hwnd) {
    if (!hwnd || !IsWindowVisible(hwnd)) return false;
    wchar_t cls[96]{};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return false;
    if (wcscmp(cls, L"#32768") == 0) return true;
    if (wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) return true;
    if (wcscmp(cls, L"Xaml_WindowedPopupClass") == 0) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        return pid == GetCurrentProcessId();
    }
    return false;
}

bool IsNormalAppForegroundWindow(HWND fg) {
    if (!fg || fg == g_tray || IsShellPopupWindow(fg)) return false;
    wchar_t cls[96]{};
    if (!GetClassNameW(fg, cls, ARRAYSIZE(cls))) return false;
    if (wcscmp(cls, L"Shell_TrayWnd") == 0 ||
        wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
        wcscmp(cls, L"Progman") == 0 ||
        wcscmp(cls, L"WorkerW") == 0) {
        return false;
    }
    return true;
}

bool HasActiveTaskbarContextPopup(ULONGLONG now) {
    GUITHREADINFO gti{sizeof(gti)};
    if (g_uiThread && GetGUIThreadInfo(g_uiThread, &gti)) {
        if ((gti.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE)) != 0) return true;
    }
    if (g_root) {
        try {
            const auto popups = VisualTreeHelper::GetOpenPopupsForXamlRoot(g_root);
            for (const auto& popup : popups) {
                if (!popup || !popup.IsOpen() || !popup.IsLightDismissEnabled()) continue;
                auto child = popup.Child();
                if (!child) continue;
                const auto cn = winrt::get_class_name(child);
                if (cn == L"Windows.UI.Xaml.Controls.ToolTip") continue;
                return true;
            }
        } catch (...) {}
    }
    if (now < g_contextMenuWatchUntilTick) {
        if (IsShellPopupWindow(GetForegroundWindow())) return true;
    }
    return false;
}

bool ShouldBlockPrimaryTaskbarAutoHide() {
    if (g_stopping || g_uiThread != GetCurrentThreadId()) return false;
    const ULONGLONG now = GetTickCount64();
    AutoHideGuardState st;
    st.nowTick = now;
    st.dragging = (g_drag.source != nullptr);
    st.folderMenuOpen = (g_menu.view && g_menu.view.IsOpen());
    st.folderEditorOpen = (g_editor.view && g_editor.view.IsOpen()) || g_pendingEditor.number != 0;
    st.folderAnimating = std::ranges::any_of(g_widgets, [now](const FolderWidget& w) {
        return w.collapsing || !w.collapseGhosts.empty() || now < w.expandingEndTick;
    });
    st.activeTaskbarPopup = HasActiveTaskbarContextPopup(now);
    if (st.activeTaskbarPopup && now < g_contextMenuWatchUntilTick) {
        g_contextSawPopup = true;
    }
    st.sawPopupSinceContext = g_contextSawPopup;
    st.fgIsNormalApp = IsNormalAppForegroundWindow(GetForegroundWindow());
    st.contextRequestTick = g_contextAutoHideRequestTick;
    st.contextGraceUntilTick = g_contextAutoHideGraceUntilTick;

    bool clearCtx = false;
    const bool hold = ShouldHoldTaskbarAutoHide(st, clearCtx);
    if (clearCtx || (!hold && now >= g_contextMenuWatchUntilTick)) {
        ClearContextAutoHideGuard();
    }
    return hold;
}

void ReleaseAutoHideIfIdle() {
    if (!g_autoHideBlockedByUs || g_inAutoHideNotify || g_stopping) return;
    if (ShouldBlockPrimaryTaskbarAutoHide()) return;
    g_autoHideBlockedByUs = false;
    if (g_viewCoordinator && g_updateIsExpanded && g_tray && IsWindow(g_tray)) {
        struct NotifyGuard {
            NotifyGuard() { g_inAutoHideNotify = true; }
            ~NotifyGuard() { g_inAutoHideNotify = false; }
        } ng;
        try {
            // Reason 7 = HandleIsPointerOverTaskbarFrameChanged: re-evaluate Shy Taskbar hide cleanly.
            g_updateIsExpanded(g_viewCoordinator, g_tray, 7);
        } catch (...) {}
    }
}

BOOL WINAPI BandSitePermitAutoHideHook(void* bandSite) {
    if (!g_stopping && g_uiThread == GetCurrentThreadId() && ShouldBlockPrimaryTaskbarAutoHide()) {
        g_autoHideBlockedByUs = true;
        return FALSE;
    }
    return g_bandSitePermitAutoHideOriginal(bandSite);
}

bool WINAPI ViewCoordinatorShouldTaskbarBeExpandedHook(void* pThis, HWND hMMTaskbarWnd, bool expanded) {
    if (!g_stopping && hMMTaskbarWnd && hMMTaskbarWnd == g_tray) {
        g_viewCoordinator = pThis;
        if (g_uiThread == GetCurrentThreadId() && ShouldBlockPrimaryTaskbarAutoHide()) {
            g_autoHideBlockedByUs = true;
            return true;
        }
    }
    return g_shouldTaskbarBeExpandedOriginal(pThis, hMMTaskbarWnd, expanded);
}

bool HandleFolderSpacerContext(const UIElement& sender) {
    if (g_stopping || g_uiThread != GetCurrentThreadId() || g_widgets.empty() || !sender) return false;
    try {
        if (auto* w = FindCollapsedSpacerWidget(sender, true)) {
            FrameworkElement anchor = w->headerButton
                                          ? FrameworkElement(w->headerButton)
                                          : w->primaryTaskElement;
            if (anchor && ShowFolderMenu(w->folderNumber, anchor)) {
                // Never touch ContextRequestedEventArgs here: MSVC LTCG in Taskbar.View.dll elides
                // the unused args parameter at call sites of 0x7a01ac and 0x2cc484, leaving garbage
                // in RDX/R8. TaskbarController::OnTaskbarContextRequested (0x2c6320) verifies
                // OriginalSource == TaskbarFrameBackground, so bubbling never opens Taskbar Settings.
                return true;
            }
        }
    } catch (...) {
        Wh_Log(L"Could not open collapsed folder context menu: 0x%08X", winrt::to_hresult().value);
    }
    return false;
}

void WINAPI ContextHook(const UIElement& sender, const void* opaqueArgs) {
    if (HandleFolderSpacerContext(sender)) return;
    if (!g_stopping && g_uiThread == GetCurrentThreadId()) ArmContextAutoHideGuard();
    g_contextOriginal(sender, opaqueArgs);
}

void WINAPI ResourcesContextHook(void* instance, const UIElement& sender, const void* opaqueArgs) {
    if (HandleFolderSpacerContext(sender)) return;
    if (!g_stopping && g_uiThread == GetCurrentThreadId()) ArmContextAutoHideGuard();
    g_resourcesContextOriginal(instance, sender, opaqueArgs);
}

void WINAPI HandleClickHook(void* const* button, const IInspectable& args) {
    if (!g_stopping && g_uiThread == GetCurrentThreadId() && !g_widgets.empty() && button && *button) {
        try {
            FrameworkElement element{nullptr};
            static_cast<::IUnknown*>(*button)->QueryInterface(
                winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
            if (auto* w = FindCollapsedSpacerWidget(element, false)) {
                w->pointerPressed = false;
                AnimateAnchorScale(w->anchorHost, 1.0f, 120, true);
                if (GetKeyState(VK_SHIFT) >= 0 && GetKeyState(VK_CONTROL) >= 0) {
                    ToggleFolder(w->folderNumber);
                }
                return;
            }
        } catch (...) {
            Wh_Log(L"Collapsed folder click intercept failed: 0x%08X", winrt::to_hresult().value);
        }
    }
    g_clickOriginal(button, args);
}

FrameworkElement GestureElement(void* implementation) {
    FrameworkElement element{nullptr};
    (reinterpret_cast<::IUnknown*>(implementation) + 3)->QueryInterface(
        winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
    return element;
}

RECT TaskbarOrigin() {
    RECT origin{};
    GetWindowRect(g_tray, &origin);
    struct Match {
        Size size;
        double scale;
        RECT rect;
        double error{1e9};
    } match{g_root.Size(), g_root.RasterizationScale(), origin};
    EnumChildWindows(g_tray, [](HWND hwnd, LPARAM arg) -> BOOL {
        auto& match = *reinterpret_cast<Match*>(arg);
        wchar_t cls[100]{};
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        if (wcscmp(cls, L"Windows.UI.Composition.DesktopWindowContentBridge") &&
            wcscmp(cls, L"DesktopWindowXamlSource")) return TRUE;
        RECT rect{};
        if (!GetWindowRect(hwnd, &rect)) return TRUE;
        const auto error = std::abs(rect.right - rect.left - match.size.Width * match.scale) +
                           std::abs(rect.bottom - rect.top - match.size.Height * match.scale);
        if (error < match.error) {
            match.error = error;
            match.rect = rect;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&match));
    return match.error < 8 ? match.rect : origin;
}

void RestoreOutline() {
    if (!g_drag.outline) return;
    RestoreProperty(g_drag.outline, Border::BorderBrushProperty(), g_drag.outlineBrush);
    RestoreProperty(g_drag.outline, Border::BorderThicknessProperty(), g_drag.outlineThickness);
    RestoreProperty(g_drag.outline, Border::BackgroundProperty(), g_drag.outlineBackground);
    g_drag.outline = nullptr;
    g_drag.outlineMode = DragOutlineMode::None;
    g_drag.outlineBrush = nullptr;
    g_drag.outlineThickness = nullptr;
    g_drag.outlineBackground = nullptr;
}

void SetDragOutline(const Border& target, DragOutlineMode mode, bool fillBackground) {
    if (mode == DragOutlineMode::None || !target) {
        RestoreOutline();
        return;
    }
    if (g_drag.outline == target && g_drag.outlineMode == mode) return;
    if (g_drag.outline != target) {
        RestoreOutline();
        auto brush = target.ReadLocalValue(Border::BorderBrushProperty());
        auto thickness = target.ReadLocalValue(Border::BorderThicknessProperty());
        auto bg = target.ReadLocalValue(Border::BackgroundProperty());
        if (!((brush == DependencyProperty::UnsetValue() || brush.try_as<Brush>()) &&
              (CanRestore(thickness) || thickness.try_as<IReference<Thickness>>()) &&
              (bg == DependencyProperty::UnsetValue() || bg.try_as<Brush>()))) {
            return;
        }
        g_drag.outline = target;
        g_drag.outlineBrush = brush;
        g_drag.outlineThickness = thickness;
        g_drag.outlineBackground = bg;
    }
    g_drag.outlineMode = mode;
    switch (mode) {
        case DragOutlineMode::TargetPending:
            target.BorderBrush(SolidColorBrush({155, 88, 153, 255}));
            target.BorderThickness({1, 1, 1, 1});
            RestoreProperty(target, Border::BackgroundProperty(), g_drag.outlineBackground);
            break;
        case DragOutlineMode::TargetArmed:
            target.BorderBrush(SolidColorBrush({255, 88, 153, 255}));
            target.BorderThickness({2, 2, 2, 2});
            if (fillBackground) {
                target.Background(SolidColorBrush({76, 88, 153, 255}));
            } else {
                RestoreProperty(target, Border::BackgroundProperty(), g_drag.outlineBackground);
            }
            break;
        case DragOutlineMode::FolderReorder:
            target.BorderBrush(SolidColorBrush({175, 88, 153, 255}));
            target.BorderThickness({1.5, 1.5, 1.5, 1.5});
            RestoreProperty(target, Border::BackgroundProperty(), g_drag.outlineBackground);
            break;
        case DragOutlineMode::FolderEject:
            target.BorderBrush(SolidColorBrush({245, 255, 136, 68}));
            target.BorderThickness({2, 2, 2, 2});
            target.Background(SolidColorBrush({62, 255, 136, 68}));
            break;
        case DragOutlineMode::None:
            break;
    }
}

void RestoreDragMargins(std::vector<DragShiftedMargin>& items, bool runLayout = true) {
    if (items.empty()) return;
    std::unordered_set<void*> restoredKeys;
    auto restoreOnce = [&](const FrameworkElement& el, const IInspectable& oldVal) {
        if (!el) return;
        void* key = CanonicalUnknown(el);
        if (key && !restoredKeys.insert(key).second) return;
        RestoreProperty(el, FrameworkElement::MarginProperty(), oldVal);
        el.InvalidateMeasure();
        el.InvalidateArrange();
    };
    for (auto it = items.rbegin(); it != items.rend(); ++it) {
        try {
            restoreOnce(it->leftNeighbor, it->leftNeighborOldMargin);
            restoreOnce(it->firstInline, it->firstInlineExpandedMargin);
        } catch (...) {}
    }
    items.clear();
    if (!runLayout) return;
    try {
        if (auto mainRepeater = g_overlay.mainRepeater.get()) {
            mainRepeater.InvalidateMeasure();
            mainRepeater.InvalidateArrange();
        }
        if (g_overlay.parent) g_overlay.parent.UpdateLayout();
    } catch (...) {}
}

void PrepareDragMargins(const FrameworkElement& draggedElement) {
    auto mainRepeater = g_overlay.mainRepeater.get();
    if (!mainRepeater || !g_overlay.parent) return;

    // Only the margin carried by the dragged button needs a temporary home. Moving
    // sibling headers' margins onto foreign buttons lets native reordering move the
    // space for a header independently of its folder.
    for (auto& w : g_widgets) {
        if (w.primaryIsSpacer || w.primaryTaskElement != draggedElement || w.addedLeftMargin <= 0.0) continue;
        const auto marginTask = std::ranges::find(w.modifiedTasks, true, &ModifiedTask::hasLeftMargin);
        if (marginTask == w.modifiedTasks.end() || marginTask->element != draggedElement) return;

        Rect primaryRect{};
        if (!UntransformedBoundsInOverlay(draggedElement, primaryRect)) return;
        double prevRight{};
        FrameworkElement neighbor{nullptr};
        if (!FindLeftNeighborByVisualX(w, primaryRect.X - w.addedLeftMargin, prevRight, neighbor)) return;
        auto oldNeighbor = neighbor.ReadLocalValue(FrameworkElement::MarginProperty());
        auto oldDragged = draggedElement.ReadLocalValue(FrameworkElement::MarginProperty());
        if (!(CanRestore(oldNeighbor) || oldNeighbor.try_as<IReference<Thickness>>()) ||
            !(CanRestore(oldDragged) || oldDragged.try_as<IReference<Thickness>>())) return;

        g_drag.dragMargins.push_back({w.folderNumber, neighbor, oldNeighbor, draggedElement, oldDragged});
        auto a = neighbor.Margin();
        auto b = draggedElement.Margin();
        const auto net = ComputeNetDragMargins({{a.Left, a.Right}, {b.Left, b.Right}},
                                               {{0, 1, w.addedLeftMargin}});
        a.Right = net[0].right;
        b.Left = net[1].left;
        neighbor.Margin(a);
        draggedElement.Margin(b);
        neighbor.InvalidateMeasure();
        draggedElement.InvalidateMeasure();
        mainRepeater.InvalidateMeasure();
        mainRepeater.InvalidateArrange();
        g_overlay.parent.UpdateLayout();
        return;
    }
}

const DragFolderSnapshot* FindDragFolderSnapshot(unsigned folderNumber) {
    auto it = std::ranges::find(g_drag.folderSnapshots, folderNumber, &DragFolderSnapshot::folderNumber);
    return it != g_drag.folderSnapshots.end() ? &*it : nullptr;
}

double GetDragFolderDeltaX(const DragFolderSnapshot* snap) {
    Rect rect{};
    return snap && UntransformedBoundsInOverlay(snap->anchor, rect)
        ? static_cast<double>(rect.X) - snap->initialAnchorX
        : 0.0;
}

double GetRepeaterDragDeltaX() {
    Rect rect{};
    const auto repeater = g_overlay.mainRepeater.get();
    return RepeaterStaticRectInOverlay(repeater, rect) ? rect.X - g_drag.initialRepeaterX : 0.0;
}

bool HasInsertionPreview(const FolderWidget& w, const DragFolderSnapshot* snap) {
    return g_drag.horizontal && g_drag.hasDragCenter && w.headerMode == FolderHeaderMode::ExpandedIcon &&
           snap && snap->members.size() == w.inlineElements.size();
}

double GetInsertionPreviewDeltaX(const FolderWidget& w, const DragFolderSnapshot& snap) {
    const bool fromLeft = g_drag.initialSourceCenterX < g_drag.overlayScreenX +
        (snap.initialHeaderLeft * g_drag.scale);
    return ResolveInsertionAnchorShift(GetRepeaterDragDeltaX(), fromLeft, w.slotWidth + w.slotGap);
}

void ClearDragInsertionPreview() {
    for (const auto& element : g_drag.previewElements) {
        try {
            auto vis = Hosting::ElementCompositionPreview::GetElementVisual(element);
            try { vis.StopAnimation(L"Translation"); } catch (...) {}
            vis.Properties().InsertVector3(L"Translation", {0.f, 0.f, 0.f});
        } catch (...) {}
    }
    g_drag.previewElements.clear();
    g_drag.previewFolder = 0;
}

void SyncDragInsertionPreview(const DragTarget* target, double dragCenterX) {
    const auto* w = target && target->isExpandedFolderBox && g_drag.armed ? FindWidget(target->folderNumber) : nullptr;
    const auto* snap = w ? FindDragFolderSnapshot(w->folderNumber) : nullptr;
    if (!w || !HasInsertionPreview(*w, snap)) {
        ClearDragInsertionPreview();
        return;
    }

    const double delta = GetInsertionPreviewDeltaX(*w, *snap);
    const double localDelta = delta - GetRepeaterDragDeltaX();
    const double step = w->slotWidth + w->slotGap;
    const double center = (dragCenterX - g_drag.overlayScreenX) / g_drag.scale - delta;
    const size_t previous = g_drag.previewFolder == w->folderNumber ? g_drag.previewSlot : snap->centers.size() + 1;
    g_drag.insertionSlot = FindFolderInsertionSlot(snap->centers, center, step, previous);
    if (g_drag.previewFolder == w->folderNumber && g_drag.previewSlot == g_drag.insertionSlot &&
        g_drag.previewElements.size() == snap->members.size() &&
        std::abs(g_drag.previewLocalDelta - localDelta) < 0.25) return;

    ClearDragInsertionPreview();
    auto repeater = g_overlay.mainRepeater.get();
    if (!repeater) return;
    g_drag.previewFolder = w->folderNumber;
    g_drag.previewSlot = g_drag.insertionSlot;
    g_drag.previewLocalDelta = localDelta;
    for (size_t i = 0; i < snap->members.size(); ++i) {
        const auto& member = snap->members[i];
        auto item = FindRepeaterItem(member.element, repeater);
        Rect childRect{};
        if (!item || (item != member.element && !UntransformedBoundsIn(member.element, item, childRect))) continue;
        try {
            const double desired = FolderPreviewMemberLeft(member.left, localDelta, step, i, g_drag.insertionSlot)
                                 - g_drag.initialRepeaterX - childRect.X;
            Hosting::ElementCompositionPreview::SetIsTranslationEnabled(member.element, true);
            auto vis = Hosting::ElementCompositionPreview::GetElementVisual(member.element);
            auto itemVis = Hosting::ElementCompositionPreview::GetElementVisual(item);
            auto expr = vis.Compositor().CreateExpressionAnimation(L"Vector3(targetX - item.Offset.X, 0.0f, 0.0f)");
            expr.SetScalarParameter(L"targetX", static_cast<float>(desired));
            expr.SetReferenceParameter(L"item", itemVis);
            // Native placeholder motion stays on Offset. Correct only the member's visual so
            // the same logical slot drives the gap, the saved order, and the final model move.
            g_drag.previewElements.push_back(member.element);
            vis.StartAnimation(L"Translation", expr);
        } catch (...) {}
    }
}

bool IsSlotOccupiedByForeignButton(const FolderWidget& w, double slotLeft, double slotRight) {
    auto mainRepeater = g_overlay.mainRepeater.get();
    if (!mainRepeater) return false;
    const auto draggedItem = g_drag.draggedElement
        ? FindRepeaterItem(g_drag.draggedElement, mainRepeater)
        : FrameworkElement{nullptr};
    const int count = VisualTreeHelper::GetChildrenCount(mainRepeater);
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(mainRepeater, i).try_as<FrameworkElement>();
        if (!child || child.Visibility() != Visibility::Visible) continue;
        if (child == g_drag.draggedElement || (draggedItem && child == draggedItem)) continue;
        if (ChildBelongsToWidget(child, mainRepeater, w)) continue;
        Rect r{};
        if (!UntransformedBoundsInOverlay(child, r)) continue;
        const double mid = static_cast<double>(r.X) + static_cast<double>(r.Width) * 0.5;
        if (mid > slotLeft + 4.0 && mid < slotRight - 4.0) return true;
    }
    return false;
}

void SyncDragAnchors() {
    if (g_drag.sourceFolderNumber) {
        g_drag.sourceFolderRect = g_drag.initialSourceFolderRect;
        OffsetRect(&g_drag.sourceFolderRect, lround(GetRepeaterDragDeltaX() * g_drag.scale), 0);
    }
    for (auto& target : g_drag.targets) {
        if (!target.isFolder) continue;
        const auto* snap = FindDragFolderSnapshot(target.folderNumber);
        const auto* w = FindWidget(target.folderNumber);
        double delta = GetDragFolderDeltaX(snap);
        if (w && HasInsertionPreview(*w, snap)) delta = GetInsertionPreviewDeltaX(*w, *snap);
        target.area = target.initialArea;
        OffsetRect(&target.area, lround(delta * g_drag.scale), 0);
    }
    auto mainRepeater = g_overlay.mainRepeater.get();
    Rect repRect{};
    const bool hasRepRect = mainRepeater && UntransformedBoundsInOverlay(mainRepeater, repRect);
    for (auto& w : g_widgets) {
        if (!w.primaryIsSpacer || !w.primaryTaskElement || !w.headerButton) continue;
        KeepWidgetSpacerHidden(w, false);
        if (w.folderNumber == g_drag.draggingCollapsedFolder) {
            POINT curPt{};
            if (GetCursorPos(&curPt) && g_drag.hasDragCenter && g_drag.scale > 0.0) {
                double targetLeft = g_drag.draggedFolderStartLeft +
                                    static_cast<double>(curPt.x - g_drag.startCursor.x) / g_drag.scale;
                if (hasRepRect) {
                    const double minL = static_cast<double>(repRect.X) - 4.0;
                    const double maxL = static_cast<double>(repRect.X + repRect.Width) - w.headerWidth + 4.0;
                    if (maxL >= minL) targetLeft = std::clamp(targetLeft, minL, maxL);
                }
                if (!(std::abs(Canvas::GetLeft(w.headerButton) - targetLeft) <= 0.25)) {
                    Canvas::SetLeft(w.headerButton, targetLeft);
                    w.lastHeaderLeft = targetLeft;
                }
            }
            continue;
        }
        Rect spRect{};
        if (!UntransformedBoundsInOverlay(w.primaryTaskElement, spRect)) continue;
        const double targetLeft = static_cast<double>(spRect.X);
        if (!(std::abs(Canvas::GetLeft(w.headerButton) - targetLeft) <= 0.25)) {
            Canvas::SetLeft(w.headerButton, targetLeft);
            w.lastHeaderLeft = targetLeft;
        }
        if (mainRepeater) {
            UpdateWidgetHeaderAnchorBinding(w, mainRepeater, w.primaryTaskElement, true);
        }
    }
}

void SyncDragCapsuleSizes(const DragTarget* activeCandidate) {
    const int dpi = GetDpiForWindow(g_tray);
    const auto repeater = g_overlay.mainRepeater.get();
    for (auto& w : g_widgets) {
        if (w.inlineElements.empty() || !w.capsuleBorder ||
            w.capsuleBorder.Visibility() != Visibility::Visible || !w.headerButton) {
            continue;
        }
        const double curHeaderLeft = Canvas::GetLeft(w.headerButton);
        const auto* snap = FindDragFolderSnapshot(w.folderNumber);
        const bool isArmedTarget = activeCandidate && activeCandidate->isExpandedFolderBox &&
                                   activeCandidate->folderNumber == w.folderNumber && g_drag.armed;
        const bool isSourceFolder = w.folderNumber == g_drag.sourceFolderNumber;
        const bool showInsertion = isArmedTarget && HasInsertionPreview(w, snap);
        const double deltaX = showInsertion ? GetInsertionPreviewDeltaX(w, *snap) : GetDragFolderDeltaX(snap);
        const double anchorHeaderLeft = snap ? (snap->initialHeaderLeft + deltaX) : curHeaderLeft;
        if (std::isnan(anchorHeaderLeft)) continue;
        const double headerTop = w.lastHeaderTop > -1e8 ? w.lastHeaderTop : Canvas::GetTop(w.headerButton);
        const double anchorHeaderRight = anchorHeaderLeft + w.headerWidth;
        const double step = w.slotWidth + w.slotGap;
        const double baseMaxX = snap ? (snap->initialMembersMaxX + deltaX)
                                     : (anchorHeaderRight + static_cast<double>(w.inlineElements.size()) * step);

        double membersMinX = (std::numeric_limits<double>::max)();
        double membersMaxX = anchorHeaderRight;
        bool hasMembers = false;
        const bool followNative = !isArmedTarget && !isSourceFolder && repeater;
        std::vector<std::pair<FrameworkElement, double>> liveMembers;
        for (const auto& el : w.inlineElements) {
            if (!el || el == g_drag.draggedElement) continue;
            Rect r{};
            if (!UntransformedBoundsInOverlay(el, r)) continue;
            membersMinX = (std::min)(membersMinX, static_cast<double>(r.X));
            membersMaxX = (std::max)(membersMaxX, static_cast<double>(r.X + r.Width));
            hasMembers = true;
            if (followNative) liveMembers.emplace_back(el, r.X + r.Width);
        }

        const bool dragStartedOnRight = isArmedTarget && !showInsertion && g_drag.hasDragCenter &&
                                        (g_drag.horizontal
                                            ? (g_drag.initialSourceCenterX >=
                                                   activeCandidate->initialArea.right - MulDiv(12, dpi, 96))
                                            : (g_drag.initialSourceCenterY >=
                                                   activeCandidate->initialArea.bottom - MulDiv(12, dpi, 96)));
        const bool dragStartedOnLeft = isArmedTarget && !showInsertion && !dragStartedOnRight && g_drag.hasDragCenter &&
                                       (g_drag.horizontal
                                           ? (g_drag.initialSourceCenterX <=
                                                  activeCandidate->initialArea.left + MulDiv(12, dpi, 96))
                                           : (g_drag.initialSourceCenterY <=
                                                  activeCandidate->initialArea.top + MulDiv(12, dpi, 96)));
        const bool canOpenRightSlot = dragStartedOnRight &&
                                      !IsSlotOccupiedByForeignButton(w, baseMaxX, baseMaxX + step);
        const bool canOpenLeftSlot = dragStartedOnLeft &&
                                     !IsSlotOccupiedByForeignButton(w, anchorHeaderLeft - step, anchorHeaderLeft);
        const bool isEjectingSource = isSourceFolder && g_drag.ejecting;
        const bool isReorderSource = isSourceFolder && !g_drag.ejecting &&
                                     !(activeCandidate && activeCandidate->isFolder && g_drag.armed);

        const DragFolderFrame frame = (showInsertion || followNative)
            ? DragFolderFrame{anchorHeaderLeft, showInsertion ? baseMaxX + step : membersMaxX}
            : ComputeDragFolderFrame(
            anchorHeaderLeft, w.headerWidth, baseMaxX,
            membersMinX, membersMaxX, hasMembers, step,
            isArmedTarget, dragStartedOnRight, dragStartedOnLeft,
            canOpenRightSlot, canOpenLeftSlot,
            isEjectingSource, isEjectingSource && g_drag.ejectingOnLeft, isReorderSource);

        if (!(std::abs(curHeaderLeft - frame.headerLeft) <= 0.25)) {
            Canvas::SetLeft(w.headerButton, frame.headerLeft);
            w.lastHeaderLeft = frame.headerLeft;
        }
        const double dividerX = (w.headerMode == FolderHeaderMode::ExpandedIcon)
            ? (frame.headerLeft + w.headerWidth) : 0.0;
        PositionCapsuleFromUnion(w.capsuleBorder, w.capsuleDivider,
                                 frame.headerLeft, headerTop, frame.maxX, headerTop + w.slotHeight,
                                 dividerX, true);
        if (followNative) {
            // The native Offset may still be animating toward the new layout slot.
            // Bind the passive capsule and header to their own buttons for those frames.
            UpdateWidgetHeaderAnchorBinding(w, repeater, w.primaryTaskElement, true);
            SyncWidgetCapsuleShapeVisual(w, repeater, w.primaryTaskElement, frame.headerLeft,
                                         frame.headerLeft + w.headerWidth, headerTop, liveMembers,
                                         w.lastCapsuleTheme, true);
        } else {
            UpdateWidgetHeaderAnchorBinding(w, repeater, nullptr);
            if (w.capsuleRootVisual && w.capsuleRootVisual.IsVisible()) w.capsuleRootVisual.IsVisible(false);
            if (w.capsuleBorder.Opacity() < 0.99) {
                w.capsuleBorder.Opacity(1.0);
                auto vis = Hosting::ElementCompositionPreview::GetElementVisual(w.capsuleBorder);
                try { vis.StopAnimation(L"Opacity"); } catch (...) {}
                vis.Opacity(1.0f);
            }
        }
    }
}

void ClearDrag(bool syncGeometry = true) {
    const bool hadSnapshots = !g_drag.folderSnapshots.empty();
    const unsigned prevDraggedFolder = g_drag.draggingCollapsedFolder;
    if (prevDraggedFolder != 0) {
        if (auto* w = FindWidget(prevDraggedFolder)) {
            if (w->headerButton) {
                try { Canvas::SetZIndex(w->headerButton, 0); } catch (...) {}
            }
            if (w->anchorHost) {
                try { AnimateAnchorScale(w->anchorHost, 1.0f, 150, true); } catch (...) {}
            }
        }
    }
    ClearDragInsertionPreview();
    try { RestoreOutline(); } catch (...) {}
    try { RestoreDragMargins(g_drag.dragMargins); } catch (...) {}
    g_drag = {};
    try { SetCapsuleDragRenderMode(false); } catch (...) {}
    if (syncGeometry && (hadSnapshots || prevDraggedFolder != 0) && !g_stopping) {
        try { SyncOverlayGeometry(); } catch (...) {}
    }
}

void UpdateCandidate() {
    try { SyncDragAnchors(); } catch (...) {}
    POINT point{};
    const bool hasPoint = GetCursorPos(&point) != FALSE;
    POINT dragCenter = point;
    if (hasPoint && g_drag.hasDragCenter) {
        dragCenter.x = g_drag.initialSourceCenterX + (point.x - g_drag.startCursor.x);
        dragCenter.y = g_drag.initialSourceCenterY + (point.y - g_drag.startCursor.y);
    }

    const DragTarget* candidate = nullptr;
    const bool bypass = GetAsyncKeyState(VK_SHIFT) < 0;
    const int dpi = GetDpiForWindow(g_tray);
    const int rightApproachPx = MulDiv(10, dpi, 96);
    const int crossPadPx = MulDiv(16, dpi, 96);
    const auto& sourceRect = g_drag.sourceFolderRect;
    const bool canEject = g_drag.sourceFolderNumber && g_drag.sourceFolderCapsule && hasPoint;
    const bool inwardEject = canEject && g_drag.hasDragCenter && IsPointerEjectingInward(
        g_drag.horizontal ? sourceRect.top : sourceRect.left,
        g_drag.horizontal ? sourceRect.bottom : sourceRect.right,
        g_drag.horizontal ? g_drag.startCursor.y : g_drag.startCursor.x,
        g_drag.horizontal ? point.y : point.x,
        g_drag.inwardEdgeIsStart, MulDiv(4, dpi, 96), MulDiv(12, dpi, 96));

    auto hitExpandedTarget = [&](const DragTarget& target, int extraHystPx) {
        const auto* w = FindWidget(target.folderNumber);
        const bool isBar = w && w->headerMode == FolderHeaderMode::CollapsedBar;
        const int headerPx = w ? lround(w->headerWidth * g_drag.scale) : MulDiv(44, dpi, 96);
        const bool startedOnLeft = g_drag.hasDragCenter &&
            (g_drag.horizontal
                ? (g_drag.initialSourceCenterX <= target.initialArea.left + MulDiv(12, dpi, 96))
                : (g_drag.initialSourceCenterY <= target.initialArea.top + MulDiv(12, dpi, 96)));

        const auto* snap = FindDragFolderSnapshot(target.folderNumber);
        const bool hasInsertion = w && HasInsertionPreview(*w, snap);
        const double deltaX = hasInsertion ? GetInsertionPreviewDeltaX(*w, *snap) : GetDragFolderDeltaX(snap);
        const double step = w ? (w->slotWidth + w->slotGap) : 44.0;
        const double anchorHeaderLeft = snap ? (snap->initialHeaderLeft + deltaX)
                                             : (w && w->headerButton ? Canvas::GetLeft(w->headerButton) : 0.0);
        const double anchorHeaderRight = w ? (anchorHeaderLeft + w->headerWidth) : anchorHeaderLeft;
        const double baseMaxX = snap ? (snap->initialMembersMaxX + deltaX)
                                     : (w ? (anchorHeaderRight + static_cast<double>(w->inlineElements.size()) * step) : 0.0);

        double liveMinX = (std::numeric_limits<double>::max)();
        double liveMaxX = anchorHeaderRight;
        bool hasLive = false;
        if (w) {
            for (const auto& el : w->inlineElements) {
                if (!el || el == g_drag.draggedElement) continue;
                Rect r{};
                if (!UntransformedBoundsInOverlay(el, r)) continue;
                liveMinX = (std::min)(liveMinX, static_cast<double>(r.X));
                liveMaxX = (std::max)(liveMaxX, static_cast<double>(r.X + r.Width));
                hasLive = true;
            }
        }

        const int axisStart = g_drag.horizontal ? target.area.left : target.area.top;
        const int axisEnd = g_drag.horizontal ? target.area.right : target.area.bottom;
        const int centerAxis = g_drag.horizontal ? dragCenter.x : dragCenter.y;
        const int crossStart = g_drag.horizontal ? target.area.top : target.area.left;
        const int crossEnd = g_drag.horizontal ? target.area.bottom : target.area.right;
        const int centerCross = g_drag.horizontal ? dragCenter.y : dragCenter.x;

        if (centerCross < crossStart - crossPadPx || centerCross > crossEnd + crossPadPx) return false;
        if (hasInsertion) {
            if (std::abs(centerAxis - g_drag.initialSourceCenterX) < MulDiv(8, dpi, 96)) return false;
            const int leftBound = axisStart + (startedOnLeft ? MulDiv(6, dpi, 96) : headerPx - MulDiv(14, dpi, 96));
            const int rightPad = extraHystPx > 0 ? lround(step * g_drag.scale) : rightApproachPx;
            if (centerAxis < leftBound - extraHystPx ||
                centerAxis > axisEnd + rightPad + extraHystPx) return false;
            return centerAxis <= axisEnd || !IsSlotOccupiedByForeignButton(*w, baseMaxX, baseMaxX + step);
        }

        int leftBound = axisStart;
        int effectiveEndPx = axisEnd;
        double effectiveRightDip = baseMaxX;
        if (startedOnLeft) {
            leftBound = isBar
                ? (axisStart - MulDiv(4, dpi, 96) - extraHystPx)
                : (axisStart + MulDiv(6, dpi, 96) - extraHystPx);
            if (hasLive && liveMaxX < baseMaxX - 8.0) {
                effectiveEndPx = axisEnd + lround((liveMaxX - baseMaxX) * g_drag.scale);
                effectiveRightDip = liveMaxX;
            }
        } else {
            leftBound = isBar
                ? (axisStart + MulDiv(6, dpi, 96) - extraHystPx)
                : (axisStart + headerPx - MulDiv(14, dpi, 96) - extraHystPx);
        }
        const int rightBound = effectiveEndPx + rightApproachPx + extraHystPx;
        if (centerAxis < leftBound || centerAxis > rightBound) return false;

        if (w) {
            // Pre-swap right approach: only arm if the slot right of the folder is genuinely free.
            if (centerAxis > effectiveEndPx &&
                IsSlotOccupiedByForeignButton(*w, effectiveRightDip, effectiveRightDip + step)) {
                return false;
            }
            // Pre-swap left approach (left-origin drag): only arm if the slot left of the folder is free.
            if (startedOnLeft && (!hasLive || liveMinX >= anchorHeaderRight - 8.0) &&
                IsSlotOccupiedByForeignButton(*w, anchorHeaderLeft - step, anchorHeaderLeft)) {
                return false;
            }
        }
        return true;
    };

    auto hitCollapsedTarget = [&](const DragTarget& target, int extraHystPx) {
        if (g_drag.hasDragCenter) {
            int stepPx = 0;
            if (target.isFolder) {
                if (const auto* w = FindWidget(target.folderNumber)) {
                    stepPx = lround((w->slotWidth + w->slotGap) * g_drag.scale);
                }
            }
            return HitCollapsedMidpointJoinZone(
                target.initialArea.left, target.initialArea.top,
                target.initialArea.right, target.initialArea.bottom,
                dragCenter.x, dragCenter.y,
                g_drag.initialSourceCenterX, g_drag.initialSourceCenterY,
                g_drag.horizontal, stepPx, crossPadPx, extraHystPx);
        }
        auto padded = target.area;
        if (extraHystPx > 0) InflateRect(&padded, extraHystPx, extraHystPx);
        return PtInRect(&padded, point) != FALSE;
    };

    if (!bypass && hasPoint && !inwardEject) {
        if (g_drag.armed && !g_drag.candidate.empty()) {
            const auto active = std::ranges::find(g_drag.targets, g_drag.candidate, &DragTarget::id);
            if (active != g_drag.targets.end()) {
                if (active->isExpandedFolderBox) {
                    if (hitExpandedTarget(*active, MulDiv(3, dpi, 96))) candidate = &*active;
                } else {
                    if (hitCollapsedTarget(*active, MulDiv(3, dpi, 96))) candidate = &*active;
                }
            }
        }
        for (const auto& target : g_drag.targets) {
            if (candidate) break;
            if (target.isExpandedFolderBox) {
                if (hitExpandedTarget(target, 0)) {
                    candidate = &target;
                    break;
                }
            } else if (hitCollapsedTarget(target, 0)) {
                candidate = &target;
                break;
            }
        }
    }
    const auto now = GetTickCount64();
    if (candidate ? candidate->id != g_drag.candidate : !g_drag.candidate.empty()) {
        g_drag.candidate = candidate ? candidate->id : Id{};
        g_drag.entered = now;
        g_drag.armed = false;
    }
    if (GetAsyncKeyState(VK_ESCAPE) < 0) g_drag.cancelled = true;
    if (GetAsyncKeyState(VK_LBUTTON) < 0) {
        g_drag.released = 0;
    } else if (!g_drag.released) {
        g_drag.released = now;
    } else if (now - g_drag.released > 500) {
        ClearDrag();
        return;
    }

    const ULONGLONG dwellMs = (candidate && candidate->isExpandedFolderBox) ? 0 : kDwellMs;
    const bool wasArmed = g_drag.armed;
    g_drag.armed = candidate && !g_drag.cancelled && !bypass && (wasArmed || now - g_drag.entered >= dwellMs);
    g_drag.ejecting = false;
    g_drag.ejectingOnLeft = false;

    if (g_drag.cancelled || bypass) {
        RestoreOutline();
    } else if (candidate && candidate->background) {
        SetDragOutline(candidate->background,
                       g_drag.armed ? DragOutlineMode::TargetArmed : DragOutlineMode::TargetPending,
                       candidate->isExpandedFolderBox);
    } else if (canEject) {
        const auto* srcW = FindWidget(g_drag.sourceFolderNumber);
        const bool srcIsBar = srcW && srcW->headerMode == FolderHeaderMode::CollapsedBar;
        const int srcHeaderPx = srcW ? lround(srcW->headerWidth * g_drag.scale) : MulDiv(44, dpi, 96);
        const int rightPullInPx = MulDiv(6, dpi, 96);
        const int leftPullInPx = (std::max)(MulDiv(6, dpi, 96), srcHeaderPx - MulDiv(srcIsBar ? 4 : 10, dpi, 96));
        const int axisStart = g_drag.horizontal ? sourceRect.left : sourceRect.top;
        const int axisEnd = g_drag.horizontal ? sourceRect.right : sourceRect.bottom;
        const int axisCenter = g_drag.horizontal ? dragCenter.x : dragCenter.y;
        g_drag.ejecting = inwardEject ||
            IsDragCenterEjecting(axisStart, axisEnd, axisCenter, rightPullInPx, leftPullInPx);
        g_drag.ejectingOnLeft = g_drag.ejecting &&
            axisCenter < (inwardEject ? axisStart + (axisEnd - axisStart) / 2 : axisStart + leftPullInPx);
        SetDragOutline(g_drag.sourceFolderCapsule,
                       g_drag.ejecting ? DragOutlineMode::FolderEject : DragOutlineMode::FolderReorder,
                       g_drag.ejecting);
    } else {
        RestoreOutline();
    }
    try { SyncDragInsertionPreview(candidate, dragCenter.x); } catch (...) {}
    try { SyncDragCapsuleSizes(candidate); } catch (...) {}
}

struct PendingEjectMove {
    unsigned folderNumber{};
    Id ejectedId;
    bool ejectOnLeft{};
    bool active{};
};

struct PendingFolderJoin {
    Id id;
    unsigned folderNumber{};
    FolderDropPosition position;
};

struct PendingPostDragGather {
    PendingEjectMove eject{};
    PendingFolderJoin join{};
    ULONGLONG retryUntil{};
    bool active{};
} g_pendingPostDragGather;

void DockSuspendForDrag();

struct LastButtonPress {
    void* implementation{};
    ULONGLONG tick{};
    double localDx{};
    double localDy{};
    bool valid{};
} g_lastButtonPress;

void WINAPI TaskListButtonPointerPressedHook(void* implementation, const void* argsRef) {
    if (!g_stopping && g_uiThread == GetCurrentThreadId() && implementation && argsRef) {
        try {
            if (auto* rawArgs = *reinterpret_cast<::IUnknown* const*>(argsRef)) {
                PointerRoutedEventArgs args{nullptr};
                rawArgs->QueryInterface(winrt::guid_of<PointerRoutedEventArgs>(), winrt::put_abi(args));
                if (args) {
                    const auto element = GestureElement(implementation);
                    if (element) {
                        const auto* spacerW = FindCollapsedSpacerWidget(element, false);
                        FrameworkElement visEl =
                            (spacerW && spacerW->headerButton)
                                ? spacerW->headerButton.try_as<FrameworkElement>()
                                : element;
                        if (visEl) {
                            const auto pt = args.GetCurrentPoint(visEl);
                            const auto props = pt.Properties();
                            if (props.IsRightButtonPressed()) {
                                ArmContextAutoHideGuard();
                            } else if (props.IsLeftButtonPressed()) {
                                const double w = visEl.ActualWidth();
                                const double h = visEl.ActualHeight();
                                if (w >= 8.0 && h >= 8.0) {
                                    double ldx = 0.0;
                                    double ldy = 0.0;
                                    ComputeClampedLocalGrabOffset(pt.Position().X, pt.Position().Y, w, h, ldx, ldy);
                                    g_lastButtonPress = {implementation, GetTickCount64(), ldx, ldy, true};
                                    g_dock.isBouncing = false;
                                }
                            }
                        }
                    }
                }
            }
        } catch (...) {}
    }
    g_buttonPointerPressedOriginal(implementation, argsRef);
}

void WINAPI StartDragHook(void* implementation, Point point) {
    Point startPoint = point;
    bool adjustedDragStart = false;
    const auto pressSnap = g_lastButtonPress;
    g_lastButtonPress = {};
    if (!g_stopping && g_uiThread == GetCurrentThreadId()) {
        try {
            const auto element = GestureElement(implementation);
            g_pendingPostDragGather = {};
            g_dropLayoutUntil = 0;
            ClearDrag();
            DockSuspendForDrag();
            ApplyFolders();
            if (g_root && element && element.XamlRoot() == g_root) {
                const auto origin = TaskbarOrigin();
                const auto scale = g_root.RasterizationScale();
                const bool horizontal = origin.right - origin.left >= origin.bottom - origin.top;
                g_drag.horizontal = horizontal;
                g_drag.scale = scale;
                g_drag.overlayScreenX = origin.left;
                MONITORINFO monitor{sizeof(monitor)};
                if (GetMonitorInfoW(MonitorFromWindow(g_tray, MONITOR_DEFAULTTONEAREST), &monitor)) {
                    const auto& rect = monitor.rcMonitor;
                    g_drag.inwardEdgeIsStart = horizontal
                        ? origin.top - rect.top >= rect.bottom - origin.bottom
                        : origin.left - rect.left >= rect.right - origin.right;
                } else {
                    g_drag.inwardEdgeIsStart = horizontal;
                }
                g_drag.draggedElement = element;

                auto* draggedSpacerW = FindCollapsedSpacerWidget(element, false);
                if (draggedSpacerW) {
                    g_drag.draggingCollapsedFolder = draggedSpacerW->folderNumber;
                    draggedSpacerW->pointerPressed = false;
                    if (draggedSpacerW->headerButton) {
                        const double curL = Canvas::GetLeft(draggedSpacerW->headerButton);
                        const double curT = Canvas::GetTop(draggedSpacerW->headerButton);
                        g_drag.draggedFolderStartLeft = std::isnan(curL) ? draggedSpacerW->lastHeaderLeft : curL;
                        g_drag.draggedFolderStartTop = std::isnan(curT) ? draggedSpacerW->lastHeaderTop : curT;
                        Canvas::SetZIndex(draggedSpacerW->headerButton, 10);
                    }
                    if (draggedSpacerW->hoverPill) {
                        AnimateHoverPill(draggedSpacerW->hoverPill, 0.0f, 80);
                    }
                    if (draggedSpacerW->anchorHost) {
                        AnimateAnchorScale(draggedSpacerW->anchorHost, 1.08f, 110, true);
                    }
                }

                SetCapsuleDragRenderMode(true);

                PrepareDragMargins(element);
                Rect repeaterRect{};
                if (RepeaterStaticRectInOverlay(g_overlay.mainRepeater.get(), repeaterRect)) {
                    g_drag.initialRepeaterX = repeaterRect.X;
                }

                const bool hasValidPress =
                    pressSnap.valid && pressSnap.implementation == implementation &&
                    (GetTickCount64() - pressSnap.tick) <= 2000;
                if (hasValidPress) {
                    if (auto mainRepeater = g_overlay.mainRepeater.get()) {
                        Rect curR{};
                        if (UntransformedBoundsIn(element, mainRepeater, curR) &&
                            curR.Width >= 8.0f && curR.Height >= 8.0f) {
                            const auto adj = ComputeAdjustedDragStartPoint(
                                static_cast<double>(curR.X) + static_cast<double>(curR.Width) * 0.5,
                                static_cast<double>(curR.Y) + static_cast<double>(curR.Height) * 0.5,
                                pressSnap.localDx, pressSnap.localDy, point.X, point.Y);
                            if (adj.applied) {
                                startPoint = {adj.x, adj.y};
                                adjustedDragStart = true;
                            }
                            wchar_t gdiag[128]{};
                            swprintf_s(gdiag, L"raw=%.1f;adj=%.1f;dx=%.1f;app=%d",
                                       point.X, adj.x, pressSnap.localDx, adj.applied ? 1 : 0);
                            Wh_SetStringValue(L"debugLastDragGrab", gdiag);
                        }
                    }
                }

                for (const auto& w : g_widgets) {
                    if (w.inlineElements.empty() || !w.headerButton) continue;
                    const double hLeft = Canvas::GetLeft(w.headerButton);
                    if (!std::isfinite(hLeft)) continue;
                    DragFolderSnapshot snap{w.folderNumber, hLeft, hLeft + w.headerWidth};
                    snap.anchor = w.primaryTaskElement != element ? w.primaryTaskElement : nullptr;
                    if (!snap.anchor) {
                        auto shifted = std::ranges::find(g_drag.dragMargins, w.folderNumber,
                                                         &DragShiftedMargin::folderNumber);
                        if (shifted != g_drag.dragMargins.end()) snap.anchor = shifted->leftNeighbor;
                    }
                    for (size_t i = 0; i < w.inlineElements.size(); ++i) {
                        const auto& el = w.inlineElements[i];
                        Rect rect{};
                        if (!UntransformedBoundsInOverlay(el, rect)) continue;
                        snap.initialMembersMaxX = (std::max)(snap.initialMembersMaxX,
                                                             static_cast<double>(rect.X + rect.Width));
                        if (el == element) continue;
                        if (!snap.anchor) snap.anchor = el;
                        snap.members.push_back({w.inlineIds[i], el, rect.X, rect.Width});
                    }
                    Rect anchorRect{};
                    if (UntransformedBoundsInOverlay(snap.anchor, anchorRect)) snap.initialAnchorX = anchorRect.X;
                    else snap.anchor = nullptr;
                    std::ranges::stable_sort(snap.members, {}, &DragMemberSlot::left);
                    for (const auto& member : snap.members) snap.centers.push_back(member.left + member.width / 2.0);
                    g_drag.folderSnapshots.push_back(std::move(snap));
                }

                auto rootElement = g_root.Content().try_as<UIElement>();
                if (g_overlay.parent && rootElement) {
                    g_drag.overlayScreenX += scale * g_overlay.parent.TransformToVisual(rootElement)
                        .TransformPoint({0.f, 0.f}).X;
                }
                auto makeScreenRect = [&](const FrameworkElement& el, float hIn, float vIn, RECT& outRect) {
                    const float width = el.ActualWidth();
                    const float height = el.ActualHeight();
                    if (width < 12 || height < 12) return false;
                    auto transform = el.TransformToVisual(rootElement);
                    auto bounds = transform.TransformBounds({width * hIn, height * vIn,
                                                             width * (1.0f - 2 * hIn),
                                                             height * (1.0f - 2 * vIn)});
                    outRect = {origin.left + lround(bounds.X * scale),
                               origin.top + lround(bounds.Y * scale),
                               origin.left + lround((bounds.X + bounds.Width) * scale),
                               origin.top + lround((bounds.Y + bounds.Height) * scale)};
                    return true;
                };

                RECT srcBounds{};
                if (makeScreenRect(element, 0.0f, 0.0f, srcBounds) && GetCursorPos(&g_drag.startCursor)) {
                    g_drag.initialSourceCenterX = (srcBounds.left + srcBounds.right) / 2;
                    g_drag.initialSourceCenterY = (srcBounds.top + srcBounds.bottom) / 2;
                    g_drag.pressCursor = g_drag.startCursor;
                    if (hasValidPress) {
                        g_drag.pressCursor = {g_drag.initialSourceCenterX + lround(pressSnap.localDx * scale),
                                              g_drag.initialSourceCenterY + lround(pressSnap.localDy * scale)};
                    }
                    if (adjustedDragStart) {
                        g_drag.startCursor.x = g_drag.initialSourceCenterX + lround(pressSnap.localDx * scale);
                        g_drag.startCursor.y = g_drag.initialSourceCenterY + lround(pressSnap.localDy * scale);
                    }
                    g_drag.hasDragCenter = true;
                }

                const auto source = ReadTask(element);
                if (!source.id.empty() && g_drag.draggingCollapsedFolder == 0) {
                    unsigned srcFolderNum = 0;
                    if (auto srcIt = FindFolder(g_folders, source.id); srcIt != g_folders.end()) {
                        srcFolderNum = srcIt->number;
                        if (const auto* srcW = FindWidget(srcFolderNum);
                            srcW && srcW->capsuleBorder &&
                            srcW->capsuleBorder.Visibility() == Visibility::Visible) {
                            RECT capArea{};
                            if (makeScreenRect(srcW->capsuleBorder, 0.0f, 0.0f, capArea)) {
                                g_drag.sourceFolderNumber = srcFolderNum;
                                g_drag.sourceFolderRect = capArea;
                                g_drag.initialSourceFolderRect = capArea;
                                g_drag.sourceFolderCapsule = srcW->capsuleBorder;
                            }
                        }
                    }

                    // Only create new folders from standalone non-running pins (never while dragging out of a folder).
                    if (srcFolderNum == 0 && !source.running) {
                        for (const auto& target : Tasks()) {
                            if (target.running || target.element.Visibility() != Visibility::Visible ||
                                FindWidgetByTaskElement(target.element) || !CanMerge(source.id, target.id)) {
                                continue;
                            }
                            RECT area{};
                            if (!makeScreenRect(target.element, 0.0f, 0.0f, area)) continue;
                            auto background = FindNamed(target.element, L"BackgroundElement").try_as<Border>();
                            g_drag.targets.push_back({target.id, 0, false, false, area, area, target.element, background});
                        }
                    }

                    for (const auto& w : g_widgets) {
                        if (w.members.empty() || w.folderNumber == srcFolderNum) continue;
                        const Id& repId = w.members.front();
                        const bool canDrop = srcFolderNum != 0
                            ? CanMoveMemberToFolder(source.id, srcFolderNum, w.folderNumber)
                            : CanMerge(source.id, repId);
                        if (!canDrop) continue;

                        if (w.capsuleBorder && w.capsuleBorder.Visibility() == Visibility::Visible) {
                            RECT area{};
                            if (makeScreenRect(w.capsuleBorder, 0.0f, 0.0f, area)) {
                                g_drag.targets.push_back({repId, w.folderNumber, true, true, area, area,
                                                          w.capsuleBorder, w.capsuleBorder});
                            }
                        } else if (w.headerButton && w.headerButton.Visibility() == Visibility::Visible) {
                            RECT area{};
                            if (makeScreenRect(w.headerButton, 0.0f, 0.0f, area)) {
                                g_drag.targets.push_back({repId, w.folderNumber, true, false, area, area,
                                                          w.headerButton, w.headerOutlineBorder});
                            }
                        }
                    }
                    g_drag.id = source.id;
                }

                const bool hasCollapsedSpacerWidget = std::ranges::any_of(g_widgets, [](const FolderWidget& w) {
                    return w.primaryIsSpacer && w.primaryTaskElement && w.headerButton;
                });
                if (!g_drag.targets.empty() || g_drag.sourceFolderNumber != 0 ||
                    !g_drag.folderSnapshots.empty() || g_drag.draggingCollapsedFolder != 0 ||
                    hasCollapsedSpacerWidget) {
                    g_drag.source = implementation;
                    UpdateCandidate();
                } else {
                    ClearDrag();
                }
            }
        } catch (...) {
            ClearDrag();
        }
    }
    g_startOriginal(implementation, startPoint);
    if (adjustedDragStart && !g_stopping && g_uiThread == GetCurrentThreadId()) {
        g_updateOriginal(implementation, point);
    }
    if (!g_stopping && g_uiThread == GetCurrentThreadId() && g_drag.source == implementation) {
        if (auto* w = FindWidget(g_drag.draggingCollapsedFolder)) {
            KeepWidgetSpacerHidden(*w, false, true);
        }
        try { UpdateCandidate(); } catch (...) {}
    }
}

void WINAPI UpdateDragHook(void* implementation, Point point) {
    g_updateOriginal(implementation, point);
    if (!g_stopping && g_uiThread == GetCurrentThreadId() && g_drag.source == implementation) {
        try { UpdateCandidate(); } catch (...) {}
    }
}

bool CommitFolderDrop(PendingFolderJoin& join) {
    try {
        UpdateCandidate();
        if (g_drag.cancelled || g_drag.id.empty()) return false;
        const auto source = ReadTask(GestureElement(g_drag.source));
        if (source.id != g_drag.id) return false;

        if (g_drag.armed) {
            auto candidate = std::ranges::find(g_drag.targets, g_drag.candidate, &DragTarget::id);
            if (candidate == g_drag.targets.end()) return false;
            if (candidate->isFolder) {
                const auto* w = FindWidget(candidate->folderNumber);
                if (!w || std::ranges::find(w->members, candidate->id) == w->members.end()) return false;
                Folder visibleOrder;
                const auto* snap = FindDragFolderSnapshot(w->folderNumber);
                if (HasInsertionPreview(*w, snap)) {
                    for (const auto& member : snap->members) visibleOrder.push_back(member.id);
                }
                const size_t slot = visibleOrder.empty() ? 0 : g_drag.insertionSlot;
                if (g_drag.sourceFolderNumber != 0) {
                    if (!MoveMemberToFolder(source.id, g_drag.sourceFolderNumber, w->folderNumber,
                                            visibleOrder, slot)) return false;
                } else {
                    if (!Merge(source.id, candidate->id, visibleOrder, slot)) return false;
                }
                join = {source.id, w->folderNumber, visibleOrder.empty()
                    ? FolderDropPosition{{}, w->primaryTaskId}
                    : FolderInsertionPosition(visibleOrder, slot)};
                return true;
            }
            if (source.running) return false;
            const auto target = ReadTask(candidate->element);
            if (target.id != candidate->id || target.running || !Merge(source.id, target.id, {}, 0)) return false;
            const auto stored = FindFolder(g_folders, source.id);
            join = {source.id, stored != g_folders.end() ? stored->number : 0, {{}, target.id}};
            return true;
        }

        if (g_drag.ejecting && g_drag.sourceFolderNumber != 0) {
            const unsigned srcNum = g_drag.sourceFolderNumber;
            if (!RemoveMemberFromFolder(source.id, srcNum)) return false;
            // Do not arm g_pendingOrderSyncFolder on eject: remaining members did not reorder
            // relative to each other, and CollapsedBar->CollapsedIcon transition hides them.
            return true;
        }
        return false;
    } catch (...) {
        Wh_Log(L"Could not commit the taskbar folder drag action");
        return false;
    }
}

bool g_inGatherMove = false;
bool g_gatheredInLastDrag = false;
winrt::com_ptr<::IUnknown> g_taskListModel;
std::vector<Id> g_moveTraceRing;

void AppendMoveTrace(const Id& entry) {
    g_moveTraceRing.push_back(entry);
    if (g_moveTraceRing.size() > 6) g_moveTraceRing.erase(g_moveTraceRing.begin());
    Id joined;
    for (size_t i = 0; i < g_moveTraceRing.size(); ++i) {
        if (i) joined += L" | ";
        joined += g_moveTraceRing[i];
    }
    Wh_SetStringValue(L"debugMoveTrace", joined.c_str());
}

struct RepeaterTaskSnap {
    Task task;
    int repIdx{-1};
};

void CollectAllRepeaterTasks(const DependencyObject& node, const FrameworkElement& mainRepeater,
                             std::vector<RepeaterTaskSnap>& out) {
    if (winrt::get_class_name(node) == L"Taskbar.TaskListButton") {
        auto el = node.try_as<FrameworkElement>();
        const int rIdx = GetRepeaterElementIndex(mainRepeater, el);
        if (rIdx >= 0) {
            auto task = ReadTask(el, false);
            if (task.id.empty()) {
                task.id = L"__anon_" + std::to_wstring(rIdx);
            }
            out.push_back({std::move(task), rIdx});
        }
        return;
    }
    for (int i = 0; i < VisualTreeHelper::GetChildrenCount(node); ++i) {
        CollectAllRepeaterTasks(VisualTreeHelper::GetChild(node, i), mainRepeater, out);
    }
}

void GatherAllFolderMembersInModel(const void* list,
                                   const std::vector<RepeaterTaskSnap>& beforeSnap,
                                   const Id& movedId, unsigned movedListIndex,
                                   bool applyMovedFirst, uintptr_t retOffset) {
    auto logGather = [&](const wchar_t* stage, size_t nBtns, int mDB, int mRB, int mRA, int moves) {
        wchar_t diag[192]{};
        swprintf_s(diag, L"st=%ls;btns=%zu;idx=%u;mDB=%d;mRB=%d;mRA=%d;mv=%d;ret=%llx",
                   stage, nBtns, movedListIndex, mDB, mRB, mRA, moves,
                   static_cast<unsigned long long>(retOffset));
        Wh_SetStringValue(L"debugLastGather", diag);
        wchar_t brief[96]{};
        swprintf_s(brief, L"%ls:%llx:i%u:d%d:r%d:mv%d", stage, static_cast<unsigned long long>(retOffset),
                   movedListIndex, mDB, mRB, moves);
        AppendMoveTrace(brief);
    };

    if (!list || g_folders.empty()) {
        logGather(L"nolist", 0, -1, -1, -1, 0);
        return;
    }
    auto mainRepeater = g_overlay.mainRepeater.get();
    if (!mainRepeater) {
        logGather(L"norep", 0, -1, -1, -1, 0);
        return;
    }

    std::vector<RepeaterTaskSnap> snap;
    if (!beforeSnap.empty()) {
        snap = beforeSnap;
    } else {
        CollectAllRepeaterTasks(mainRepeater, mainRepeater, snap);
    }

    int movedBeforeRep = -1;
    int movedAfterRep = -1;
    std::vector<RawRepEntry> rawEntries;
    rawEntries.reserve(snap.size());
    std::unordered_map<Id, const Task*> taskById;
    for (const auto& s : snap) {
        if (s.repIdx < 0 || s.task.id.empty()) continue;
        rawEntries.push_back({s.task.id, s.repIdx, true, 0});
        taskById[s.task.id] = &s.task;
        if (!movedId.empty() && s.task.id == movedId) {
            movedBeforeRep = s.repIdx;
            movedAfterRep = GetRepeaterElementIndex(mainRepeater, s.task.element);
        }
    }

    std::vector<SimSlot> simList;
    std::vector<VisSlot> visUnused;
    AssignDenseListIndices(rawEntries, simList, visUnused);
    if (simList.empty()) {
        logGather(L"norepidx", snap.size(), -1, movedBeforeRep, movedAfterRep, 0);
        return;
    }

    int movedDenseBefore = -1;
    for (const auto& s : simList) {
        if (!movedId.empty() && s.id == movedId) {
            movedDenseBefore = s.listIdx;
            break;
        }
    }

    const int maxListIdx = static_cast<int>(simList.size()) - 1;
    if (applyMovedFirst && !movedId.empty()) {
        const int clampedTarget = std::clamp(static_cast<int>(movedListIndex), 0, maxListIdx);
        ApplySimMove(simList, movedId, clampedTarget);
    }

    struct GatherGuard {
        GatherGuard() { g_inGatherMove = true; }
        ~GatherGuard() { g_inGatherMove = false; }
    } guard;

    int totalMoves = 0;
    auto execRawMove = [&](const Id& id, int destListIdx) {
        auto tIt = taskById.find(id);
        if (tIt == taskById.end() || !tIt->second || !tIt->second->model || destListIdx < 0) return false;
        const void* grp = static_cast<const BYTE*>(tIt->second->Implementation()) + 0xb8;
        if (!*reinterpret_cast<void* const*>(grp)) return false;
        g_moveGroupOriginal(list, grp, static_cast<unsigned>(destListIdx));
        ++totalMoves;
        return true;
    };

    // 1. If a member was just ejected (especially from CollapsedBar where other members were
    //    Visibility::Collapsed), place it strictly outside the remaining folder on the drop side.
    if (g_pendingPostDragGather.eject.active) {
        auto& ejectInfo = g_pendingPostDragGather.eject;
        auto fIt = std::ranges::find(g_folders, ejectInfo.folderNumber, &StoredFolder::number);
        if (fIt == g_folders.end()) {
            ejectInfo.active = false;
        } else if (std::ranges::find(simList, ejectInfo.ejectedId, &SimSlot::id) != simList.end() &&
                   std::ranges::any_of(fIt->members, [&](const Id& id) { return taskById.contains(id); })) {
            int destIdx = -1;
            const bool needsMove = PlanEjectPlacementMove(simList, fIt->members, ejectInfo.ejectedId,
                                                         ejectInfo.ejectOnLeft, destIdx);
            ejectInfo.active = needsMove && !execRawMove(ejectInfo.ejectedId, destIdx);
            if (needsMove && !ejectInfo.active) ApplySimMove(simList, ejectInfo.ejectedId, destIdx);
        }
    }

    // 2. Ensure every folder's members occupy contiguous indices in the taskbar model.
    //    If a non-spacer folder is ALREADY contiguous, do zero moves so the user's exact
    //    drop/reorder position is preserved untouched.
    Id moveDetail;
    const Folder emptyMembers;
    for (const auto& folder : g_folders) {
        if (folder.members.size() < 2) continue;
        const auto* w = FindWidget(folder.number);
        const bool isSpacer = w && w->primaryIsSpacer && !w->primaryTaskId.empty();
        const auto planned = PlanContiguousFolderGatherMoves(
            simList, folder.members,
            w ? w->members : emptyMembers,
            isSpacer,
            isSpacer ? w->primaryTaskId : Id{},
            w ? w->memberVisualOrder : emptyMembers,
            movedId);
        for (const auto& mv : planned) {
            execRawMove(mv.id, mv.targetListIdx);
            if (!moveDetail.empty()) moveDetail += L",";
            Id shortId = mv.id.size() > 12 ? mv.id.substr(0, 12) : mv.id;
            moveDetail += shortId + L"->" + std::to_wstring(mv.targetListIdx);
        }
    }
    // The gather can move a member when the native drop left a split folder. Resolve
    // the chosen slot against the resulting model order before releasing the drop intent.
    auto& join = g_pendingPostDragGather.join;
    if (!join.id.empty()) {
        const int index = ResolveFolderInsertionIndex(simList, join.id, join.position);
        if (index >= 0) {
            auto moved = std::ranges::find(simList, join.id, &SimSlot::id);
            if (moved->listIdx == index || execRawMove(join.id, index)) join = {};
        }
    }
    g_pendingPostDragGather.active = g_pendingPostDragGather.eject.active || !join.id.empty();
    if (!moveDetail.empty()) {
        Wh_SetStringValue(L"debugGatherDetail", moveDetail.c_str());
    } else {
        Wh_SetStringValue(L"debugGatherDetail", L"none");
    }

    if (totalMoves > 0) g_gatheredInLastDrag = true;
    logGather(L"ok", simList.size(), movedDenseBefore, movedBeforeRep, movedAfterRep, totalMoves);
}

void WINAPI MoveGroupHook(const void* list, const void* group, unsigned index) {
    Id movedId;
    std::vector<RepeaterTaskSnap> beforeSnap;
    const void* retAddr = __builtin_return_address(0);
    const bool onUi = !g_stopping && g_uiThread == GetCurrentThreadId();
    if (onUi && list) {
        try {
            if (auto* raw = *reinterpret_cast<::IUnknown* const*>(list)) {
                winrt::com_ptr<::IUnknown> captured;
                captured.copy_from(raw);
                if (captured) g_taskListModel = std::move(captured);
            }
        } catch (...) {}
    }
    const bool allowGather = onUi && !g_inGatherMove && !g_folders.empty() && list && group &&
                             (!g_drag.source || retAddr == g_dragMoveReturnAddress);
    if (onUi && !g_inGatherMove && group) {
        try {
            winrt::hstring id;
            g_getId(group, &id);
            if (ValidId(id)) movedId = id;
        } catch (...) {}
    }
    unsigned effectiveIndex = index;
    if (allowGather && !movedId.empty()) {
        try {
            if (auto mainRepeater = g_overlay.mainRepeater.get()) {
                CollectAllRepeaterTasks(mainRepeater, mainRepeater, beforeSnap);
                const auto& join = g_pendingPostDragGather.join;
                if ((retAddr == g_dragMoveReturnAddress || join.id == movedId) && !beforeSnap.empty()) {
                    std::vector<RawRepEntry> rawEntries;
                    rawEntries.reserve(beforeSnap.size());
                    for (const auto& s : beforeSnap) {
                        if (s.repIdx < 0 || s.task.id.empty()) continue;
                        unsigned fNum = 0;
                        if (auto fIt = FindFolder(g_folders, s.task.id); fIt != g_folders.end()) {
                            fNum = fIt->number;
                        }
                        const bool vis = s.task.element &&
                                         s.task.element.Visibility() == Visibility::Visible;
                        rawEntries.push_back({s.task.id, s.repIdx, vis, fNum});
                    }
                    std::vector<SimSlot> simUnused;
                    std::vector<VisSlot> visSlots;
                    AssignDenseListIndices(rawEntries, simUnused, visSlots);
                    if (!visSlots.empty()) {
                        unsigned movedFolderNum = 0;
                        if (auto fIt = FindFolder(g_folders, movedId); fIt != g_folders.end()) {
                            movedFolderNum = fIt->number;
                        }
                        const auto* mw = movedFolderNum ? FindWidget(movedFolderNum) : nullptr;
                        const bool isSpacer = mw && mw->primaryIsSpacer && mw->primaryTaskId == movedId;
                        const unsigned ejectedFolder =
                            (g_pendingPostDragGather.eject.active &&
                             g_pendingPostDragGather.eject.ejectedId == movedId)
                                ? g_pendingPostDragGather.eject.folderNumber
                                : 0;
                        const bool ejectOnLeft =
                            ejectedFolder != 0 && g_pendingPostDragGather.eject.ejectOnLeft;
                        int resolved = join.id == movedId
                            ? ResolveFolderInsertionIndex(visSlots, movedId, join.position) : -1;
                        if (resolved < 0) {
                            resolved = ResolveDropListIndex(visSlots, movedId, static_cast<int>(index),
                                                           movedFolderNum, isSpacer, ejectedFolder, ejectOnLeft);
                        }
                        if (resolved >= 0) {
                            effectiveIndex = static_cast<unsigned>(resolved);
                        }
                    }
                }
            }
        } catch (...) {}
    }
    if (onUi && !g_inGatherMove && group) {
        try {
            const uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleW(L"Taskbar.View.dll"));
            const uintptr_t retOff = base ? (reinterpret_cast<uintptr_t>(retAddr) - base) : 0;
            wchar_t mdiag[192]{};
            swprintf_s(mdiag, L"ret=%llx;drag=%d;allow=%d;raw=%u;eff=%u;idLen=%zu",
                       static_cast<unsigned long long>(retOff), g_drag.source ? 1 : 0,
                       allowGather ? 1 : 0, index, effectiveIndex, movedId.size());
            Wh_SetStringValue(L"debugLastMove", mdiag);
        } catch (...) {}
    }
    g_moveGroupOriginal(list, group, effectiveIndex);
    if (allowGather && !movedId.empty()) {
        try {
            const uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleW(L"Taskbar.View.dll"));
            const uintptr_t retOff = base ? (reinterpret_cast<uintptr_t>(retAddr) - base) : 0;
            GatherAllFolderMembersInModel(list, beforeSnap, movedId, effectiveIndex, true, retOff);
            if (g_gatheredInLastDrag && g_tray && g_refreshMessage) {
                PostMessageW(g_tray, g_refreshMessage, 0, 0);
            }
        } catch (...) {
            Wh_Log(L"Could not gather folder members after taskbar reorder");
        }
    }
}

void TryFinishPendingDropGather() {
    if (!g_pendingPostDragGather.active) return;
    if (GetTickCount64() >= g_pendingPostDragGather.retryUntil) {
        g_pendingPostDragGather = {};
        return;
    }
    if (!g_taskListModel) return;
    try {
        void* rawList = g_taskListModel.get();
        const Id movedId = g_pendingPostDragGather.join.id;
        GatherAllFolderMembersInModel(&rawList, {}, movedId, 0, false, 0xeeeeeeeeULL);
    } catch (...) {
        Wh_Log(L"Could not finish the pending folder drop");
    }
}

void AnimateAnchorDropSettle(const Grid& anchorHost, float startOffsetX) {
    if (!anchorHost || std::abs(startOffsetX) <= 0.5f) return;
    try {
        const float clamped = std::clamp(startOffsetX, -220.0f, 220.0f);
        Hosting::ElementCompositionPreview::SetIsTranslationEnabled(anchorHost, true);
        auto vis = Hosting::ElementCompositionPreview::GetElementVisual(anchorHost);
        auto comp = vis.Compositor();
        if (!comp) return;
        try { vis.StopAnimation(L"Translation"); } catch (...) {}
        vis.Properties().InsertVector3(L"Translation", {clamped, 0.0f, 0.0f});
        auto easeOut = comp.CreateCubicBezierEasingFunction({0.16f, 1.0f}, {0.3f, 1.0f});
        auto anim = comp.CreateVector3KeyFrameAnimation();
        anim.Duration(std::chrono::milliseconds(150));
        anim.InsertKeyFrame(0.0f, {clamped, 0.0f, 0.0f});
        anim.InsertKeyFrame(1.0f, {0.0f, 0.0f, 0.0f}, easeOut);
        vis.StartAnimation(L"Translation", anim);
    } catch (...) {}
}

void WINAPI EndDragHook(void* implementation) {
    bool wasTracking = false;
    bool committed = false;
    unsigned syncFolder = 0;
    unsigned droppedCollapsedFolder = 0;
    double droppedFolderVisualLeft = 0.0;
    bool hasDroppedFolderLeft = false;
    PendingEjectMove ejectCtx{};
    PendingFolderJoin join{};
    unsigned sourceFolder = 0;
    std::vector<DragShiftedMargin> deferredMargins;
    if (!g_stopping && g_uiThread == GetCurrentThreadId() && g_drag.source == implementation) {
        wasTracking = true;
        droppedCollapsedFolder = g_drag.draggingCollapsedFolder;
        if (droppedCollapsedFolder != 0) {
            if (auto* w = FindWidget(droppedCollapsedFolder); w && w->headerButton) {
                const double curL = Canvas::GetLeft(w->headerButton);
                if (!std::isnan(curL)) {
                    droppedFolderVisualLeft = curL;
                    hasDroppedFolderLeft = true;
                }
            }
        }
        sourceFolder = g_drag.sourceFolderNumber;
        const Id draggedIdCopy = g_drag.id;
        committed = CommitFolderDrop(join);
        if (committed && g_drag.ejecting && sourceFolder != 0 && !draggedIdCopy.empty()) {
            ejectCtx = {sourceFolder, draggedIdCopy, g_drag.ejectingOnLeft, true};
        }
        const bool cancelled = g_drag.cancelled;
        const bool bypass = GetAsyncKeyState(VK_SHIFT) < 0;
        if (!committed && !cancelled && !bypass && sourceFolder != 0) {
            syncFolder = sourceFolder;
        }
        // Keep left-neighbor placeholder margins active across g_endOriginal so Windows' drop
        // animation settles into the right slot, then restore atomically before ApplyFolders().
        deferredMargins = std::move(g_drag.dragMargins);
        g_drag.dragMargins.clear();
        ClearDrag(false);
        g_pendingPostDragGather = {};
        if (committed) {
            const ULONGLONG now = GetTickCount64();
            g_dropLayoutSourceFolder = sourceFolder;
            g_dropLayoutTargetFolder = join.folderNumber;
            if (g_pendingOrderSyncFolder == sourceFolder || g_pendingOrderSyncFolder == join.folderNumber) {
                g_pendingOrderSyncFolder = 0;
            }
            g_dropLayoutUntil = now + 420;
            g_pendingPostDragGather = {std::move(ejectCtx), std::move(join), g_dropLayoutUntil, true};
        }
    }

    g_gatheredInLastDrag = false;
    g_endOriginal(implementation);

    if (!g_stopping && g_uiThread == GetCurrentThreadId()) {
        try {
            const bool hadDeferredMargins = !deferredMargins.empty();
            RestoreDragMargins(deferredMargins, false);
            if (committed) TryFinishPendingDropGather();
            const bool didGather = std::exchange(g_gatheredInLastDrag, false);
            const bool willApply = committed || syncFolder != 0 || hadDeferredMargins || didGather;
            if (syncFolder != 0 &&
                std::ranges::find(g_folders, syncFolder, &StoredFolder::number) != g_folders.end()) {
                const ULONGLONG now = GetTickCount64();
                g_pendingOrderSyncFolder = syncFolder;
                // Wait 260ms before persisting visual order so async ItemsRepeater reorder settles first.
                g_pendingOrderSyncStartTick = now + 260;
                g_pendingOrderSyncUntilTick = now + 750;
                if (auto* w = FindWidget(syncFolder)) {
                    w->memberVisualOrder.clear();
                }
            }
            if (willApply) {
                if (!committed) {
                    if (auto mainRepeater = g_overlay.mainRepeater.get()) {
                        mainRepeater.InvalidateMeasure();
                        mainRepeater.InvalidateArrange();
                    }
                    if (g_overlay.parent) {
                        try { g_overlay.parent.UpdateLayout(); } catch (...) {}
                    }
                }
                ApplyFolders(committed);
            } else if (wasTracking) {
                if (droppedCollapsedFolder != 0) {
                    if (auto mainRepeater = g_overlay.mainRepeater.get()) {
                        mainRepeater.InvalidateMeasure();
                        mainRepeater.InvalidateArrange();
                    }
                    if (g_overlay.parent) {
                        try { g_overlay.parent.UpdateLayout(); } catch (...) {}
                    }
                }
                SyncOverlayGeometry();
            }
            if (droppedCollapsedFolder != 0) {
                if (auto* w = FindWidget(droppedCollapsedFolder)) {
                    KeepWidgetSpacerHidden(*w, true, true);
                    if (w->anchorHost) {
                        AnimateAnchorScale(w->anchorHost, 1.0f, 150, true);
                        if (hasDroppedFolderLeft && w->headerButton) {
                            const double finalLeft = Canvas::GetLeft(w->headerButton);
                            if (!std::isnan(finalLeft)) {
                                AnimateAnchorDropSettle(
                                    w->anchorHost,
                                    static_cast<float>(droppedFolderVisualLeft - finalLeft));
                            }
                        }
                    }
                }
            }
            if (wasTracking || !g_widgets.empty()) {
                PostMessageW(g_tray, g_refreshMessage, 0, 0);
            }
        } catch (...) {}
    } else {
        try { RestoreDragMargins(deferredMargins); } catch (...) {}
    }
}

// ============================================================================
// Integrated Folder-Aware Dock Animation Engine
// ============================================================================

constexpr double kDockMouseStopThreshold = 0.5;
constexpr double kDockBouncePeriodMs = 1200.0;
constexpr double kDockBounceScaleAmount = 0.05;
constexpr double kDockBounceTranslateY = -4.0;

void LoadDockSettings() {
    DockSettings s;
    const int rawScale = Wh_GetIntSetting(L"MaxScale");
    const int rawRadius = Wh_GetIntSetting(L"EffectRadius");
    if (rawScale == 0 && rawRadius == 0) {
        // Settings key not yet initialized in registry: use user's calibrated defaults.
        g_dockSettings = s;
        return;
    }
    s.enableDockAnimation = Wh_GetIntSetting(L"EnableDockAnimation") != 0;
    s.animationType = Wh_GetIntSetting(L"AnimationType");
    s.maxScale = static_cast<double>(std::clamp(rawScale, 101, 220)) / 100.0;
    s.effectRadius = rawRadius > 0 ? rawRadius : 100;
    const int rawSpacing = Wh_GetIntSetting(L"SpacingFactor");
    s.spacingFactor = rawSpacing < 0 ? 0.5 : (static_cast<double>(rawSpacing) / 100.0);
    const int rawBounceDelay = Wh_GetIntSetting(L"BounceDelay");
    s.bounceDelay = rawBounceDelay < 0 ? 100 : rawBounceDelay;
    const int rawFocus = Wh_GetIntSetting(L"FocusDuration");
    s.focusDuration = rawFocus <= 0 ? 150.0 : static_cast<double>(rawFocus);
    s.mirrorAnimation = Wh_GetIntSetting(L"MirrorForTopTaskbar") != 0;
    s.disableVerticalBounce = Wh_GetIntSetting(L"DisableVerticalBounce") != 0;
    s.taskbarLabelsMode = Wh_GetIntSetting(L"TaskbarLabelsMode") != 0;
    s.excludeSystemButtonsMode = Wh_GetIntSetting(L"ExcludeSystemButtonsMode");
    const int rawLerp = Wh_GetIntSetting(L"LerpSpeed");
    s.lerpSpeed = static_cast<double>(std::clamp(rawLerp, 0, 60));
    s.disableBounce = Wh_GetIntSetting(L"DisableBounce") != 0;
    g_dockSettings = s;
}

void DockMarkDirty() {
    g_dock.dirty = true;
}

void DockResetIdleBounce() {
    g_dock.isBouncing = false;
    g_dock.lastSignificantMoveTime = std::chrono::steady_clock::now();
}

TransformGroup DockOwnedTransform(const FrameworkElement& element) {
    auto it = g_dock.transforms.find(CanonicalUnknown(element));
    if (it != g_dock.transforms.end() && it->second.element.get() == element &&
        element.RenderTransform() == it->second.group) {
        return it->second.group;
    }
    return nullptr;
}

void DockDetachTransform(void* key) {
    auto entry = g_dock.transforms.extract(key);
    if (entry.empty()) return;
    try {
        const auto& saved = entry.mapped();
        auto element = saved.element.get();
        const bool ownsCurrent = element && element.RenderTransform() == saved.group;
        const bool clearedDuringAttach = element && !element.RenderTransform();
        if (ownsCurrent) {
            element.RenderTransform(nullptr);
        }
        if (saved.group) {
            try { saved.group.Children().Clear(); } catch (...) {}
        }
        if (ownsCurrent || clearedDuringAttach) {
            RestoreProperty(element, UIElement::RenderTransformProperty(), saved.originalLocalTransform);
        }
    } catch (...) {}
}

void DockResetElementTransforms(const FrameworkElement& element) {
    if (element) DockDetachTransform(CanonicalUnknown(element));
}

void DockClearContextIcons(DockContext& ctx) {
    for (const auto& info : ctx.icons) {
        DockDetachTransform(info.key);
    }
    ctx.icons.clear();
    ctx.isInitialized = false;
    ctx.retryRefreshAfterTick = 0;
}

void DockStopRenderLoop() {
    if (g_dock.isRenderingHooked) {
        try { CompositionTarget::Rendering(g_dock.renderingToken); } catch (...) {}
        g_dock.renderingToken = {};
        g_dock.isRenderingHooked = false;
    }
}

void DockSuspendForDrag() {
    DockStopRenderLoop();
    g_dock.isMouseInside = false;
    g_dock.isBouncing = false;
    g_dock.intensity = 0.0;
    g_dock.activeContextKey = nullptr;
    g_dock.lastMouseX = -1.0;
    for (auto& [_, ctx] : g_dock.contexts) {
        DockClearContextIcons(ctx);
    }
    if (g_overlay.parent) {
        try { g_overlay.parent.UpdateLayout(); } catch (...) {}
    }
    SyncOverlayGeometry();
}

void DockCleanupOnUiThread() {
    DockStopRenderLoop();
    g_dock.isMouseInside = false;
    g_dock.isBouncing = false;
    g_dock.intensity = 0.0;
    g_dock.activeContextKey = nullptr;
    g_dock.lastMouseX = -1.0;
    g_dock.dirty = false;
    while (!g_dock.transforms.empty()) DockDetachTransform(g_dock.transforms.begin()->first);
    g_dock.contexts.clear();
    SyncOverlayGeometry();
}

void DockResetForSettingsChange() {
    DockStopRenderLoop();
    g_dock.isMouseInside = false;
    g_dock.isBouncing = false;
    g_dock.intensity = 0.0;
    g_dock.activeContextKey = nullptr;
    g_dock.lastMouseX = -1.0;
    g_dock.dirty = true;
    for (auto& [_, ctx] : g_dock.contexts) {
        DockClearContextIcons(ctx);
    }
    SyncOverlayGeometry();
}

DockButtonKind DockClassifyButton(const FrameworkElement& e) {
    if (!e) return DockButtonKind::SystemOther;
    const std::wstring cn(winrt::get_class_name(e).c_str());
    const std::wstring feName(e.Name().c_str());
    const std::wstring aid(AutomationProperties::GetAutomationId(e).c_str());
    const std::wstring nm(AutomationProperties::GetName(e).c_str());
    return DockClassifyButtonStrings(cn, feName, aid, nm);
}

bool DockShouldAnimateElement(const FrameworkElement& e) {
    const int mode = g_dockSettings.excludeSystemButtonsMode;
    if (mode == 0) return true;
    const auto kind = DockClassifyButton(e);
    if (mode == 1) return kind != DockButtonKind::Start;
    if (mode == 2 || mode == 3) return kind == DockButtonKind::App;
    return true;
}

FrameworkElement DockFindClassifierNode(const FrameworkElement& root) {
    if (!root) return nullptr;
    if (!AutomationProperties::GetAutomationId(root).empty() ||
        !AutomationProperties::GetName(root).empty()) {
        return root;
    }
    const int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        if (auto ch = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>()) {
            if (auto hit = DockFindClassifierNode(ch)) return hit;
        }
    }
    return nullptr;
}

uint64_t DockFnv1aMix(uint64_t h, uint64_t v) {
    h ^= v;
    h *= 1099511628211ULL;
    return h;
}

DockHostSignature DockComputeHostSignature(const FrameworkElement& host) {
    DockHostSignature sig;
    sig.count = VisualTreeHelper::GetChildrenCount(host);
    sig.width = host.ActualWidth();
    uint64_t h = 1469598103934665603ULL;
    for (int i = 0; i < sig.count; ++i) {
        auto child = VisualTreeHelper::GetChild(host, i).try_as<FrameworkElement>();
        if (!child) continue;
        h = DockFnv1aMix(h, reinterpret_cast<uint64_t>(winrt::get_abi(child)));
        h = DockFnv1aMix(h, static_cast<uint64_t>(child.ActualWidth() * 10.0));
        h = DockFnv1aMix(h, child.Visibility() == Visibility::Visible ? 1ULL : 0ULL);
    }
    sig.orderHash = h;
    return sig;
}

bool DockSigDifferent(const DockHostSignature& a, const DockHostSignature& b) {
    return a.count != b.count || std::abs(a.width - b.width) > 0.5 || a.orderHash != b.orderHash;
}

bool DockIsPrimaryFrame(const FrameworkElement& frame) {
    return frame && g_root && frame.XamlRoot() == g_root && g_overlay.mainRepeater.get();
}

void DockSetIconGeometry(DockIconInfo& info, const FrameworkElement& element,
                         const TransformGroup& group, const Rect& bounds, float yOrigin) {
    const double x = g_dockSettings.taskbarLabelsMode ? 24.0 : bounds.Width * 0.5;
    const Point origin = element.RenderTransformOrigin();
    // Keep the native origin for any transform we are composing with.
    for (const auto index : {0u, 2u}) {
        const auto scale = group.Children().GetAt(index).as<ScaleTransform>();
        scale.CenterX(x - origin.X * bounds.Width);
        scale.CenterY((yOrigin - origin.Y) * bounds.Height);
    }
    info.elementWidth = bounds.Width;
    info.originalCenterX = g_dockSettings.taskbarLabelsMode ? bounds.X : bounds.X + x;
}

FrameworkElement DockFindSmartHost(const FrameworkElement& taskbarFrame) {
    if (!taskbarFrame) return nullptr;
    if (auto rep = FindNamed(taskbarFrame, L"TaskbarFrameRepeater")) return rep;
    std::vector<FrameworkElement> nodes;
    std::vector<FrameworkElement> stack;
    nodes.reserve(256);
    stack.reserve(256);
    stack.push_back(taskbarFrame);
    while (!stack.empty()) {
        auto cur = stack.back();
        stack.pop_back();
        if (!cur) continue;
        nodes.push_back(cur);
        const int c = VisualTreeHelper::GetChildrenCount(cur);
        for (int i = 0; i < c; ++i) {
            if (auto ch = VisualTreeHelper::GetChild(cur, i).try_as<FrameworkElement>()) {
                stack.push_back(ch);
            }
        }
    }
    auto isIconLike = [](const FrameworkElement& e) {
        const auto cn = winrt::get_class_name(e);
        return cn == L"Taskbar.TaskListButton" || cn == L"Taskbar.TaskListButtonPanel";
    };
    std::function<bool(const FrameworkElement&, int)> subtreeHasIcon =
        [&](const FrameworkElement& root, int depth) -> bool {
            if (!root || depth <= 0) return false;
            if (isIconLike(root)) return true;
            const int c = VisualTreeHelper::GetChildrenCount(root);
            for (int i = 0; i < c; ++i) {
                if (auto ch = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>()) {
                    if (subtreeHasIcon(ch, depth - 1)) return true;
                }
            }
            return false;
        };
    FrameworkElement best{nullptr};
    int bestHits = 0;
    double bestWidth = 0.0;
    for (const auto& n : nodes) {
        const int c = VisualTreeHelper::GetChildrenCount(n);
        if (c < 3 || c > 120) continue;
        int hits = 0;
        for (int i = 0; i < c; ++i) {
            if (auto ch = VisualTreeHelper::GetChild(n, i).try_as<FrameworkElement>()) {
                if (subtreeHasIcon(ch, 5)) ++hits;
            }
        }
        if (hits >= 3) {
            const double w = static_cast<double>(n.ActualWidth());
            if (hits > bestHits || (hits == bestHits && w > bestWidth)) {
                best = n;
                bestHits = hits;
                bestWidth = w;
            }
        }
    }
    return best;
}

bool DockRebaseIconGeometryFast(DockContext& ctx) {
    auto frame = ctx.taskbarFrame.get();
    if (!frame) return false;
    bool changed = false;
    for (auto it = ctx.icons.begin(); it != ctx.icons.end();) {
        auto e = it->element.get();
        if (!e || e.Visibility() != Visibility::Visible) {
            DockDetachTransform(it->key);
            it = ctx.icons.erase(it);
            changed = true;
        } else {
            ++it;
        }
    }
    const float yOrigin = g_dockSettings.disableVerticalBounce
                              ? 0.5f
                              : (g_dockSettings.mirrorAnimation ? 0.0f : 1.0f);
    for (auto& info : ctx.icons) {
        auto e = info.element.get();
        if (!e) continue;
        auto group = DockOwnedTransform(e);
        if (!group) {
            g_dock.dirty = true;
            continue;
        }
        Rect r{};
        if (!UntransformedBoundsIn(e, frame, r)) continue;
        const double oldX = info.originalCenterX;
        const double oldW = info.elementWidth;
        DockSetIconGeometry(info, e, group, r, yOrigin);
        if (std::abs(info.originalCenterX - oldX) > 0.5 || std::abs(info.elementWidth - oldW) > 0.5) {
            changed = true;
        }
    }
    if (changed && ctx.icons.size() > 1) {
        std::sort(ctx.icons.begin(), ctx.icons.end(),
                  [](const DockIconInfo& a, const DockIconInfo& b) {
                      return a.originalCenterX < b.originalCenterX;
                  });
    }
    return changed;
}

void DockRefreshIconPositions(DockContext& ctx) {
    std::unordered_map<void*, DockIconAnimState> prevStates;
    for (const auto& old : ctx.icons) {
        if (old.element.get()) prevStates.emplace(old.key, old.state);
    }

    auto frame = ctx.taskbarFrame.get();
    if (!frame) return;
    const bool isPrimary = DockIsPrimaryFrame(frame);

    std::unordered_set<void*> excludedKeys;
    std::unordered_map<void*, double> expandingMinHeaderX;
    const ULONGLONG nowTick = GetTickCount64();
    if (isPrimary) {
        for (const auto& w : g_widgets) {
            for (const auto& mt : w.modifiedTasks) {
                if ((mt.isSpacer || mt.isHidden) && mt.buttonUnknown) {
                    excludedKeys.insert(mt.buttonUnknown);
                }
            }
            if (w.collapsing) {
                for (const auto& el : w.collapsingElements) {
                    if (void* k = CanonicalUnknown(el)) excludedKeys.insert(k);
                }
            }
            // Only guard newly-unhidden inline members of a folder that is actively expanding.
            // Idle/collapsed sibling folders must NEVER be filtered out during another folder's collapse.
            if (w.headerButton && !w.inlineElements.empty() && nowTick < w.expandingEndTick) {
                Rect hdrRect{};
                if (UntransformedBoundsIn(w.headerButton, frame, hdrRect)) {
                    for (const auto& el : w.inlineElements) {
                        if (void* k = CanonicalUnknown(el)) {
                            expandingMinHeaderX[k] = static_cast<double>(hdrRect.X);
                        }
                    }
                }
            }
        }
    }

    std::vector<DockIconInfo> newIcons;
    std::unordered_set<void*> addedKeys;
    bool needsGeometryRetry = false;
    const float yOrigin = g_dockSettings.disableVerticalBounce
                              ? 0.5f
                              : (g_dockSettings.mirrorAnimation ? 0.0f : 1.0f);

    auto setupAndAdd = [&](const FrameworkElement& element) {
        if (!element || element.Visibility() != Visibility::Visible) return;
        void* key = CanonicalUnknown(element);
        if (!key || addedKeys.contains(key)) return;
        try {
            Rect r{};
            if (!UntransformedBoundsIn(element, frame, r) ||
                !std::isfinite(r.X) || !std::isfinite(r.Width) || !std::isfinite(r.Height)) {
                needsGeometryRetry = true;
                return;
            }
            // Guard against newly-unhidden folder members whose LayoutSlot hasn't settled yet (r.X == 0),
            // which would otherwise sort to the left of Explorer and shove left neighbors during expand.
            if (auto minIt = expandingMinHeaderX.find(key); minIt != expandingMinHeaderX.end()) {
                if (ShouldGuardInlineAgainstHeaderX(true, static_cast<double>(r.X), minIt->second)) {
                    needsGeometryRetry = true;
                    return;
                }
            }
            auto tg = DockOwnedTransform(element);
            if (!tg) {
                const auto local = element.ReadLocalValue(UIElement::RenderTransformProperty());
                if (!CanRestore(local) && !local.try_as<Transform>()) return;
                Transform original = element.RenderTransform();
                tg = TransformGroup();
                tg.Children().Append(ScaleTransform());
                tg.Children().Append(TranslateTransform());
                tg.Children().Append(ScaleTransform());
                tg.Children().Append(TranslateTransform());
                g_dock.transforms.insert_or_assign(key, DockTransform{winrt::make_weak(element), tg, local});
                if (original) {
                    element.RenderTransform(nullptr);
                    tg.Children().Append(original);
                }
                element.RenderTransform(tg);
            }
            DockIconInfo info;
            info.element = winrt::make_weak(element);
            info.key = key;
            DockSetIconGeometry(info, element, tg, r, yOrigin);
            if (auto it = prevStates.find(key); it != prevStates.end()) {
                info.state = it->second;
                if (auto ws = tg.Children().GetAt(0).try_as<ScaleTransform>()) {
                    ws.ScaleX(info.state.waveScale);
                    ws.ScaleY(info.state.waveScale);
                }
                if (auto wt = tg.Children().GetAt(1).try_as<TranslateTransform>()) {
                    wt.X(info.state.waveTranslateX);
                }
            }
            if (addedKeys.insert(key).second) newIcons.push_back(std::move(info));
        } catch (...) {
            addedKeys.erase(key);
            DockDetachTransform(key);
        }
    };

    auto host = isPrimary ? g_overlay.mainRepeater.get() : ctx.iconHost.get();
    if (!host) {
        host = DockFindSmartHost(frame);
    }
    if (host) ctx.iconHost = winrt::make_weak(host);

    try {
        if (host) {
            const int count = VisualTreeHelper::GetChildrenCount(host);
            for (int i = 0; i < count; ++i) {
                auto child = VisualTreeHelper::GetChild(host, i).try_as<FrameworkElement>();
                if (!child || child.Visibility() != Visibility::Visible) continue;
                FrameworkElement target = FindFirstTaskListButton(child);
                if (!target) target = child;
                if (target.Visibility() != Visibility::Visible) continue;
                void* targetKey = CanonicalUnknown(target);
                if (isPrimary && targetKey && excludedKeys.contains(targetKey)) {
                    DockResetElementTransforms(target);
                    continue;
                }
                FrameworkElement classifier = DockFindClassifierNode(child);
                FrameworkElement base = classifier ? classifier : child;
                const bool animate = (g_dockSettings.excludeSystemButtonsMode == 0)
                                         ? true
                                         : DockShouldAnimateElement(base);
                if (!animate) continue;
                setupAndAdd(target);
            }
            ctx.lastSig = DockComputeHostSignature(host);
        }

        if (isPrimary) {
            for (const auto& w : g_widgets) {
                if (w.headerButton && w.headerButton.Visibility() == Visibility::Visible) {
                    setupAndAdd(w.headerButton);
                }
            }
        }

        for (const auto& old : ctx.icons) {
            if (!addedKeys.contains(old.key)) DockDetachTransform(old.key);
        }

        std::sort(newIcons.begin(), newIcons.end(),
                  [](const DockIconInfo& a, const DockIconInfo& b) {
                      return a.originalCenterX < b.originalCenterX;
                  });
        ctx.icons = std::move(newIcons);
        // A child may become measurable without a change to the host signature.
        ctx.retryRefreshAfterTick = needsGeometryRetry ? nowTick + 60 : 0;

        if (isPrimary) {
            const Id diag = L"enabled=" + std::to_wstring(g_dockSettings.enableDockAnimation ? 1 : 0) +
                            L";maxScale=" + std::to_wstring(lround(g_dockSettings.maxScale * 100.0)) +
                            L";icons=" + std::to_wstring(ctx.icons.size());
            static Id lastDockDiag = L"\xff";
            if (diag != lastDockDiag) {
                lastDockDiag = diag;
                Wh_SetStringValue(L"debugDockStatus", diag.c_str());
            }
        }
    } catch (...) {}
}

void DockApplyAnimation(double mouseX, DockContext& ctx, double intensity, double dtSec) {
    if (ctx.icons.empty()) return;
    std::vector<double> anchorXs;
    std::vector<double> widths;
    anchorXs.reserve(ctx.icons.size());
    widths.reserve(ctx.icons.size());
    for (const auto& info : ctx.icons) {
        auto el = info.element.get();
        const auto* hdr = el ? FindWidgetByHeader(el) : nullptr;
        const bool isBar = hdr && hdr->headerMode == FolderHeaderMode::CollapsedBar;
        const double w = isBar ? 0.0 : (el ? static_cast<double>(el.ActualWidth()) : info.elementWidth);
        anchorXs.push_back(info.originalCenterX);
        widths.push_back(isBar ? 0.0 : (w > 0.0 ? w : info.elementWidth));
    }

    size_t pinnedAnchorIndex = static_cast<size_t>(-1);
    size_t freezeLeftOfIndex = static_cast<size_t>(-1);
    bool anyTransitioning = false;
    bool inTransitionHold = false;
    const ULONGLONG nowTick = GetTickCount64();
    for (auto& w : g_widgets) {
        if (!w.headerButton) continue;
        const bool mouseNearToggle =
            g_dock.isMouseInside &&
            (w.toggleMouseX < -1e8 || std::abs(mouseX - w.toggleMouseX) <= 12.0);
        const bool transitioning = w.collapsing || !w.collapseGhosts.empty() || w.headerCollapseGhost != nullptr ||
                                   nowTick < w.expandingEndTick || nowTick < w.anchorLockUntilTick;
        if (transitioning) anyTransitioning = true;
        if (nowTick < w.expandingHoldEndTick || nowTick < w.collapseHoldEndTick) {
            inTransitionHold = true;
        }
        if (!transitioning && w.toggleLeftFreeze && !mouseNearToggle) {
            w.toggleLeftFreeze = false;
        }
        if (transitioning || (w.toggleLeftFreeze && mouseNearToggle)) {
            void* headerKey = CanonicalUnknown(w.headerButton);
            for (size_t i = 0; i < ctx.icons.size(); ++i) {
                if (ctx.icons[i].key == headerKey) {
                    pinnedAnchorIndex = i;
                    if (mouseNearToggle) {
                        freezeLeftOfIndex = i;
                    }
                    break;
                }
            }
            if (pinnedAnchorIndex != static_cast<size_t>(-1)) break;
        }
    }
    if (anyTransitioning) {
        DockResetIdleBounce();
    }

    const auto wave = DockComputeWaveTargets(
        anchorXs, widths, mouseX, static_cast<double>(g_dockSettings.effectRadius),
        g_dockSettings.maxScale, g_dockSettings.spacingFactor,
        g_dockSettings.animationType, g_dockSettings.taskbarLabelsMode, pinnedAnchorIndex);

    double bounceScaleFactor = 1.0;
    double bounceTranslateY = 0.0;
    if (g_dock.isBouncing && !anyTransitioning && wave.closestIndex != static_cast<size_t>(-1) &&
        wave.minDistance < static_cast<double>(g_dockSettings.effectRadius) * 0.5) {
        const auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                                   std::chrono::steady_clock::now() - g_dock.bounceStartTime)
                                   .count();
        const double t = std::fmod(static_cast<double>(elapsedMs), kDockBouncePeriodMs) / kDockBouncePeriodMs;
        const double normalizedWave = std::sin(t * 3.14159265358979323846);
        bounceScaleFactor = 1.0 + normalizedWave * kDockBounceScaleAmount;
        bounceTranslateY = normalizedWave * kDockBounceTranslateY;
        if (g_dockSettings.mirrorAnimation) bounceTranslateY *= -1.0;
    }

    const double effLerpSpeed =
        anyTransitioning ? (std::min)(g_dockSettings.lerpSpeed, 11.0) : g_dockSettings.lerpSpeed;
    double alpha = 1.0;
    if (effLerpSpeed > 0.0) {
        alpha = std::clamp(1.0 - std::exp(-effLerpSpeed * dtSec), 0.0, 1.0);
    }

    for (size_t i = 0; i < ctx.icons.size(); ++i) {
        auto el = ctx.icons[i].element.get();
        if (!el) continue;
        auto tg = DockOwnedTransform(el);
        if (!tg) continue;
        auto ws = tg.Children().GetAt(0).try_as<ScaleTransform>();
        auto wt = tg.Children().GetAt(1).try_as<TranslateTransform>();
        auto bs = tg.Children().GetAt(2).try_as<ScaleTransform>();
        auto bt = tg.Children().GetAt(3).try_as<TranslateTransform>();
        if (!ws || !wt || !bs || !bt) continue;

        const auto* folderHeader = FindWidgetByHeader(el);
        const bool isCollapsedBar = folderHeader && folderHeader->headerMode == FolderHeaderMode::CollapsedBar;
        const bool headerTransitioning = folderHeader && (
            folderHeader->collapsing || !folderHeader->collapseGhosts.empty() ||
            folderHeader->headerCollapseGhost != nullptr ||
            nowTick < folderHeader->expandingEndTick || nowTick < folderHeader->anchorLockUntilTick);
        const bool freezeLeftApp = (freezeLeftOfIndex != static_cast<size_t>(-1) && i < freezeLeftOfIndex);
        const bool freezeHeaderX = (freezeLeftOfIndex != static_cast<size_t>(-1) && i == freezeLeftOfIndex);
        const double rawTargetScale = 1.0 + (wave.scales[i] - 1.0) * intensity;
        const double targetScale = folderHeader
                                       ? ComputeDockHeaderTargetScale(isCollapsedBar, headerTransitioning, rawTargetScale)
                                       : rawTargetScale;
        const double targetTranslateX = wave.shifts[i] * intensity;
        if (!freezeLeftApp && !inTransitionHold) {
            if (effLerpSpeed > 0.0) {
                ctx.icons[i].state.waveScale += (targetScale - ctx.icons[i].state.waveScale) * alpha;
                if (!freezeHeaderX) {
                    ctx.icons[i].state.waveTranslateX += (targetTranslateX - ctx.icons[i].state.waveTranslateX) * alpha;
                }
            } else {
                ctx.icons[i].state.waveScale = targetScale;
                if (!freezeHeaderX) {
                    ctx.icons[i].state.waveTranslateX = targetTranslateX;
                }
            }
        }
        const bool suppressBounce = (folderHeader && !folderHeader->inlineElements.empty()) ||
                                    freezeLeftApp || anyTransitioning;
        ws.ScaleX(isCollapsedBar ? 1.0 : ctx.icons[i].state.waveScale);
        ws.ScaleY(isCollapsedBar ? 1.0 : ctx.icons[i].state.waveScale);
        wt.X(ctx.icons[i].state.waveTranslateX);

        if (i == wave.closestIndex && g_dock.isBouncing && !suppressBounce) {
            bs.ScaleX(bounceScaleFactor);
            bs.ScaleY(bounceScaleFactor);
            bt.Y(g_dockSettings.disableVerticalBounce ? 0.0 : bounceTranslateY);
        } else {
            bs.ScaleX(1.0);
            bs.ScaleY(1.0);
            bt.Y(0.0);
        }
    }
}

void DockOnCompositionTargetRendering(const IInspectable&, const IInspectable&) {
    if (g_stopping || !g_dockSettings.enableDockAnimation || g_drag.source) {
        DockStopRenderLoop();
        return;
    }
    try {
        const auto now = std::chrono::steady_clock::now();
        const double deltaMs = static_cast<double>(
            std::chrono::duration_cast<std::chrono::milliseconds>(now - g_dock.lastRenderTime).count());
        g_dock.lastRenderTime = now;
        const double dtSec = (std::max)(0.0, deltaMs) / 1000.0;

        const double intensityChange = deltaMs / (std::max)(1.0, g_dockSettings.focusDuration);
        if (g_dock.isMouseInside) {
            g_dock.intensity = (std::min)(1.0, g_dock.intensity + intensityChange);
        } else {
            g_dock.intensity = (std::max)(0.0, g_dock.intensity - intensityChange);
        }

        if (!g_dock.activeContextKey) {
            if (g_dock.intensity <= 0.0) DockStopRenderLoop();
            return;
        }
        auto it = g_dock.contexts.find(g_dock.activeContextKey);
        if (it == g_dock.contexts.end()) {
            if (g_dock.intensity <= 0.0) DockStopRenderLoop();
            return;
        }
        auto& ctx = it->second;
        auto frame = ctx.taskbarFrame.get();
        const bool isPrimary = DockIsPrimaryFrame(frame);

        if (!g_dock.isMouseInside && g_dock.intensity <= 0.0) {
            DockStopRenderLoop();
            DockClearContextIcons(ctx);
            g_dock.activeContextKey = nullptr;
            g_dock.lastMouseX = -1.0;
            g_dock.isBouncing = false;
            if (isPrimary) SyncOverlayGeometry();
            return;
        }

        const ULONGLONG nowTick = GetTickCount64();
        const bool folderTransitioning = isPrimary && std::ranges::any_of(g_widgets, [nowTick](const FolderWidget& w) {
            return w.collapsing || !w.collapseGhosts.empty() ||
                   nowTick < w.expandingEndTick || nowTick < w.anchorLockUntilTick;
        });

        const bool retryGeometry = ctx.retryRefreshAfterTick != 0 && nowTick >= ctx.retryRefreshAfterTick;
        if (!ctx.isInitialized || g_dock.dirty || retryGeometry) {
            g_dock.dirty = false;
            if (isPrimary) SyncOverlayGeometry();
            DockRefreshIconPositions(ctx);
            ctx.isInitialized = true;
            ctx.lastDirtyCheck = now;
        } else if (g_dock.isMouseInside && !folderTransitioning) {
            const auto sinceCheck = std::chrono::duration_cast<std::chrono::milliseconds>(
                                        now - ctx.lastDirtyCheck)
                                        .count();
            if (sinceCheck > 120) {
                ctx.lastDirtyCheck = now;
                auto host = isPrimary ? g_overlay.mainRepeater.get() : ctx.iconHost.get();
                if (!host && frame) {
                    host = DockFindSmartHost(frame);
                    if (host) ctx.iconHost = winrt::make_weak(host);
                }
                if (host) {
                    const auto sig = DockComputeHostSignature(host);
                    if (DockSigDifferent(sig, ctx.lastSig)) {
                        if (isPrimary) SyncOverlayGeometry();
                        DockRefreshIconPositions(ctx);
                    } else {
                        DockRebaseIconGeometryFast(ctx);
                    }
                    ctx.lastSig = sig;
                }
            }
        }

        if (ctx.icons.empty()) return;

        if (g_dockSettings.disableBounce) {
            g_dock.isBouncing = false;
        } else {
            const auto elapsedSinceMove = std::chrono::duration_cast<std::chrono::milliseconds>(
                                              now - g_dock.lastSignificantMoveTime)
                                              .count();
            if (g_dock.isMouseInside && elapsedSinceMove > g_dockSettings.bounceDelay) {
                if (!g_dock.isBouncing) {
                    g_dock.isBouncing = true;
                    g_dock.bounceStartTime = now;
                }
            } else {
                g_dock.isBouncing = false;
            }
        }

        const double mouseX = g_dock.lastMouseX < 0.0 ? 0.0 : g_dock.lastMouseX;
        DockApplyAnimation(mouseX, ctx, g_dock.intensity, dtSec);

        if (isPrimary) {
            const ULONGLONG nowTick = GetTickCount64();
            const bool hasActiveCapsule = std::ranges::any_of(g_widgets, [nowTick](const FolderWidget& w) {
                return (!w.inlineElements.empty() && !w.collapsing) ||
                       !w.collapseGhosts.empty() || w.headerMorphActive ||
                       w.headerCollapseGhost != nullptr || w.capsuleFadeOutEndTick > nowTick;
            });
            if (hasActiveCapsule) SyncOverlayGeometry();
        }
    } catch (...) {
        DockStopRenderLoop();
    }
}

void DockOnPointerMoved(void* key, const FrameworkElement& frame, const PointerRoutedEventArgs& args) {
    if (!g_dockSettings.enableDockAnimation || g_drag.source || g_stopping) return;
    try {
        const auto pt = args.GetCurrentPoint(frame);
        const auto props = pt.Properties();
        // Freeze Dock wave updates while pressing mouse buttons or while a folder menu/Jump List
        // is opening/open so icons do not slide under the cursor or trigger auto-hide churn.
        if (props.IsLeftButtonPressed() || props.IsRightButtonPressed() ||
            (g_menu.view && g_menu.view.IsOpen()) ||
            (g_editor.view && g_editor.view.IsOpen()) ||
            GetTickCount64() < g_contextAutoHideGraceUntilTick) {
            return;
        }
        if (g_dock.activeContextKey != key) {
            if (auto previous = g_dock.contexts.find(g_dock.activeContextKey); previous != g_dock.contexts.end()) {
                DockClearContextIcons(previous->second);
            }
        }
        auto& ctx = g_dock.contexts[key];
        if (ctx.taskbarFrame.get() != frame) {
            DockClearContextIcons(ctx);
            ctx.taskbarFrame = winrt::make_weak(frame);
            ctx.iconHost = {};
        }
        g_dock.isMouseInside = true;
        g_dock.activeContextKey = key;
        const double mouseX = static_cast<double>(pt.Position().X);
        if (std::abs(mouseX - g_dock.lastMouseX) > kDockMouseStopThreshold) {
            g_dock.lastSignificantMoveTime = std::chrono::steady_clock::now();
        }
        g_dock.lastMouseX = mouseX;
        if (!g_dock.isRenderingHooked) {
            g_dock.lastRenderTime = std::chrono::steady_clock::now();
            g_dock.lastSignificantMoveTime = g_dock.lastRenderTime;
            g_dock.renderingToken = CompositionTarget::Rendering(DockOnCompositionTargetRendering);
            g_dock.isRenderingHooked = true;
        }
    } catch (...) {}
}

void DockOnPointerExited(void* key) {
    if (g_dock.activeContextKey == key) {
        g_dock.isMouseInside = false;
        g_dock.isBouncing = false;
        for (auto& w : g_widgets) w.toggleLeftFreeze = false;
    }
}

int WINAPI TaskbarFramePointerMovedHook(void* pThis, void* pArgs) {
    if (!g_stopping && g_dockSettings.enableDockAnimation && !g_drag.source && pThis && pArgs) {
        try {
            FrameworkElement element{nullptr};
            reinterpret_cast<::IUnknown*>(pThis)->QueryInterface(
                winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
            if (element && winrt::get_class_name(element) == L"Taskbar.TaskbarFrame") {
                PointerRoutedEventArgs args{nullptr};
                reinterpret_cast<::IUnknown*>(pArgs)->QueryInterface(
                    winrt::guid_of<PointerRoutedEventArgs>(), winrt::put_abi(args));
                if (args) DockOnPointerMoved(pThis, element, args);
            }
        } catch (...) {}
    }
    return g_framePointerMovedOriginal(pThis, pArgs);
}

int WINAPI TaskbarFramePointerExitedHook(void* pThis, void* pArgs) {
    if (!g_stopping && pThis) {
        try {
            FrameworkElement element{nullptr};
            reinterpret_cast<::IUnknown*>(pThis)->QueryInterface(
                winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
            if (element && winrt::get_class_name(element) == L"Taskbar.TaskbarFrame") {
                DockOnPointerExited(pThis);
            }
        } catch (...) {}
    }
    return g_framePointerExitedOriginal(pThis, pArgs);
}

LRESULT CALLBACK TraySubclass(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    static unsigned tick = 0;
    static bool reported = false;
    try {
        if (msg == g_settingsMessage) {
            if (!g_stopping) {
                LoadDockSettings();
                DockResetForSettingsChange();
            }
            return 0;
        }
        if (msg == g_editorMessage) {
            if (!g_stopping) {
                const auto pending = std::exchange(g_pendingEditor, {});
                OpenFolderEditor(pending);
            }
            return 0;
        }
        if (msg == g_refreshMessage || (msg == WM_TIMER && wParam == g_timer)) {
            if (!g_stopping) {
                if (!g_timer) {
                    g_timer = SetTimer(hwnd, reinterpret_cast<UINT_PTR>(&g_timer), 60, nullptr);
                }
                if (g_drag.source) UpdateCandidate();
                else {
                    ReleaseAutoHideIfIdle();
                    const ULONGLONG nowTick = GetTickCount64();
                    if (g_pendingPostDragGather.active) TryFinishPendingDropGather();
                    const bool menuOrContextBusy =
                        (g_menu.view && g_menu.view.IsOpen()) ||
                        (g_editor.view && g_editor.view.IsOpen()) ||
                        nowTick < g_contextAutoHideGraceUntilTick;
                    const bool hasCapsule = std::ranges::any_of(g_widgets, [nowTick](const FolderWidget& w) {
                        return !w.inlineElements.empty() || !w.collapseGhosts.empty() ||
                               w.headerMorphActive || w.headerCollapseGhost != nullptr ||
                               w.capsuleFadeOutEndTick > nowTick;
                    });
                    if (hasCapsule && !g_dock.isRenderingHooked && !menuOrContextBusy) SyncOverlayGeometry();
                    if (msg == g_refreshMessage || nowTick < g_dropLayoutUntil ||
                        (!menuOrContextBusy && ++tick % 4 == 0)) {
                        if (g_legacyFoldersLoaded && SaveFolders(g_folders)) g_legacyFoldersLoaded = false;
                        ApplyFolders();
                        if (g_root && !reported) {
                            const auto tasks = Tasks();
                            if (!tasks.empty()) {
                                const auto compatible = std::ranges::count_if(tasks, [](const Task& task) {
                                    auto border = FindNamed(task.element, L"BackgroundElement").try_as<Border>();
                                    return border && !border.Child() && FindNamed(task.element, L"Icon");
                                });
                                reported = true;
                                Wh_Log(L"Connected to primary taskbar with %zu app pins and %zd folder-ready templates",
                                       tasks.size(), compatible);
                                Wh_SetIntValue(L"readyProcess", GetCurrentProcessId());
                                Wh_SetIntValue(L"readyTemplates", static_cast<int>(compatible));
                            }
                        }
                    }
                }
            }
            return 0;
        }
        if (msg == WM_NCDESTROY ||
            (msg == WindhawkUtils::detail::GetSubclassRegisteredMsg() && !wParam &&
             static_cast<UINT_PTR>(lParam) == reinterpret_cast<UINT_PTR>(TraySubclass))) {
            if (g_timer) KillTimer(hwnd, g_timer);
            g_timer = 0;
            DockCleanupOnUiThread();
            CloseFolderEditor();
            CloseFolderMenu();
            ClearContextAutoHideGuard();
            g_autoHideBlockedByUs = false;
            g_viewCoordinator = nullptr;
            g_pendingEditor = {};
            g_expandedFolders.clear();
            RestoreAllWidgets();
            ClearOverlayHost();
            ClearDrag();
            g_lastButtonPress = {};
            g_pendingPostDragGather = {};
            g_taskListModel = nullptr;
            g_root = nullptr;
            if (reported) {
                Wh_DeleteValue(L"readyProcess");
                Wh_DeleteValue(L"readyTemplates");
                reported = false;
            }
        }
    } catch (...) {
        Wh_Log(L"Could not update taskbar folders: 0x%08X", winrt::to_hresult().value);
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

bool ResolveBand(HMODULE module) {
    if (!MatchBuild(module, kBandBuild)) return false;
    g_bandVtable = reinterpret_cast<const BYTE*>(module) + 0x1d2c28;
    g_getHost = VerifiedAddress<GetHost>(module, 0x1222b0, "\x40\x53\x48\x83\xec\x20\x48\x8b\x89"sv);
    g_releaseHost = VerifiedAddress<ReleaseHost>(module, 0x38170, "\x40\x53\x48\x83\xec\x20\x48\x8b\xd9"sv);
    auto permitAutoHide = VerifiedAddress<BandSitePermitAutoHide>(
        module, 0x4ff40, "\x40\x53\x48\x83\xec\x40\x48\x8b\x05"sv);
    return g_getHost && g_releaseHost && permitAutoHide &&
           WindhawkUtils::SetFunctionHook(permitAutoHide, BandSitePermitAutoHideHook,
                                              &g_bandSitePermitAutoHideOriginal);
}

bool HookView(HMODULE module) {
    if (!MatchBuild(module, kViewBuild)) return false;
    g_findModel = VerifiedAddress<FindModel>(module, 0x9de4, "\x48\x89\x5c\x24\x18\x55\x56\x57"sv);
    g_getId = VerifiedAddress<GetString>(module, 0xc5e0, "\x4c\x8b\xdc\x53\x48\x83\xec\x40"sv);
    g_getName = VerifiedAddress<GetString>(module, 0x212fb4, "\x48\x89\x5c\x24\x08\x57\x48\x83"sv);
    g_getIcon = VerifiedAddress<GetIcon>(module, 0x13f64c, "\x48\x89\x5c\x24\x08\x57\x48\x83"sv);
    g_isPinned = VerifiedAddress<GetFlag>(module, 0x1d8c94, "\x48\x83\xec\x48\x48\x8b\x05"sv);
    // Per-app volume also detours IsRunning. Call its entry point normally
    // after confirming the exact PE build, so either path preserves the ABI.
    g_isRunning = reinterpret_cast<GetFlag>(reinterpret_cast<uintptr_t>(module) + 0x45a70);
    // TaskbarFrame::OnPointerMoved / OnPointerExited & ViewCoordinator::ShouldTaskbarBeExpanded / UpdateIsExpanded
    // verified on kViewBuild. Resolved by RVA after MatchBuild so already-detoured entry points chain cleanly.
    auto framePointerMoved =
        reinterpret_cast<TaskbarFramePointerFn>(reinterpret_cast<uintptr_t>(module) + 0x10120);
    auto framePointerExited =
        reinterpret_cast<TaskbarFramePointerFn>(reinterpret_cast<uintptr_t>(module) + 0x208c0);
    auto shouldTaskbarBeExpanded =
        reinterpret_cast<ViewCoordinatorShouldExpand>(reinterpret_cast<uintptr_t>(module) + 0x2de194);
    g_updateIsExpanded =
        reinterpret_cast<ViewCoordinatorUpdateExpanded>(reinterpret_cast<uintptr_t>(module) + 0x23e54);
    auto buttonPointerPressed = VerifiedAddress<ButtonPointerPressed>(
        module, 0x21e60, "\x48\x89\x5c\x24\x18\x48\x89\x74\x24\x20\x55\x57\x41\x56"sv);
    auto start = VerifiedAddress<GesturePoint>(module, 0x6cb66c, "\x40\x53\x48\x83\xec\x30\x0f\x29"sv);
    auto update = VerifiedAddress<GesturePoint>(module, 0x1ad88c, "\x48\x83\xec\x28\x80\x79\x6a\x00"sv);
    auto end = VerifiedAddress<GestureEnd>(module, 0x6cb3f0, "\x48\x89\x5c\x24\x10\x48\x89\x7c"sv);
    auto click = VerifiedAddress<HandleClick>(module, 0x79ffd8, "\x48\x89\x5c\x24\x18\x48\x89\x7c"sv);
    auto context = VerifiedAddress<HandleContext>(module, 0x7a01ac, "\x48\x89\x54\x24\x10\x55\x56\x57"sv);
    auto resourcesContext = VerifiedAddress<ResourcesContext>(
        module, 0x2cc484, "\x4c\x89\x44\x24\x18\x48\x89\x4c\x24\x08"sv);
    g_getBadgeData = VerifiedAddress<GetBadgeData>(
        module, 0x1c96fc, "\x48\x89\x5c\x24\x08\x57\x48\x83\xec\x20"sv);
    g_getBadgeKind = VerifiedAddress<GetBadgeUint>(
        module, 0x9524, "\x48\x83\xec\x48\x48\x8b\x05\x11\x6b\x92"sv);
    g_getBadgeNumber = VerifiedAddress<GetBadgeUint>(
        module, 0x14a84, "\x48\x83\xec\x58\x48\x8b\x05\xb1\xb5\x91"sv);
    g_getBadgeGlyph = VerifiedAddress<GetBadgeUint>(
        module, 0x22ce8, "\x48\x83\xec\x48\x48\x8b\x05\x4d\xd3\x90"sv);
    auto move = VerifiedAddress<MoveGroup>(module, 0x2b0c24, "\x48\x83\xec\x48\x48\x8b\x12"sv);
    g_dragMoveReturnAddress = reinterpret_cast<const BYTE*>(module) + 0x1f964;
    return g_findModel && g_getId && g_getName && g_getIcon && g_isPinned && g_isRunning &&
           buttonPointerPressed && start && update && end && click && move && context && resourcesContext &&
           g_getBadgeData && g_getBadgeKind && g_getBadgeNumber && g_getBadgeGlyph &&
           WindhawkUtils::SetFunctionHook(shouldTaskbarBeExpanded,
                                              ViewCoordinatorShouldTaskbarBeExpandedHook,
                                              &g_shouldTaskbarBeExpandedOriginal) &&
           WindhawkUtils::SetFunctionHook(buttonPointerPressed, TaskListButtonPointerPressedHook,
                                              &g_buttonPointerPressedOriginal) &&
           WindhawkUtils::SetFunctionHook(start, StartDragHook, &g_startOriginal) &&
           WindhawkUtils::SetFunctionHook(update, UpdateDragHook, &g_updateOriginal) &&
           WindhawkUtils::SetFunctionHook(end, EndDragHook, &g_endOriginal) &&
           WindhawkUtils::SetFunctionHook(move, MoveGroupHook, &g_moveGroupOriginal) &&
           WindhawkUtils::SetFunctionHook(context, ContextHook, &g_contextOriginal) &&
           WindhawkUtils::SetFunctionHook(resourcesContext, ResourcesContextHook, &g_resourcesContextOriginal) &&
           WindhawkUtils::SetFunctionHook(click, HandleClickHook, &g_clickOriginal) &&
           WindhawkUtils::SetFunctionHook(framePointerMoved, TaskbarFramePointerMovedHook, &g_framePointerMovedOriginal) &&
           WindhawkUtils::SetFunctionHook(framePointerExited, TaskbarFramePointerExitedHook, &g_framePointerExitedOriginal);
}

DWORD WINAPI ConnectTaskbar(void*) {
    while (WaitForSingleObject(g_stopEvent, 200) == WAIT_TIMEOUT) {
        auto tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid = 0;
        const auto uiThread = tray ? GetWindowThreadProcessId(tray, &pid) : 0;
        if (!uiThread) continue;
        if (pid != GetCurrentProcessId()) return 0;

        auto band = GetModuleHandleW(L"Taskbar.dll");
        auto view = GetModuleHandleW(L"Taskbar.View.dll");
        if (!band || !view) continue;
        if (!ResolveBand(band) || !HookView(view) || !Wh_ApplyHookOperations()) {
            Wh_Log(L"Could not attach folders to this Taskbar/Taskbar.View build");
            return 0;
        }
        if (!WindhawkUtils::SetWindowSubclassFromAnyThread(tray, TraySubclass, 0)) return 0;
        g_tray = tray;
        g_uiThread = uiThread;
        Wh_DeleteValue(L"debugVthHook");
        Wh_SetIntValue(L"hookProcess", GetCurrentProcessId());
        PostMessageW(tray, g_refreshMessage, 0, 0);
        return 0;
    }
    return 0;
}
}  // namespace

BOOL Wh_ModInit() {
    g_refreshMessage = RegisterWindowMessageW(L"Windhawk.TaskbarPinFolders.Refresh");
    g_editorMessage = RegisterWindowMessageW(L"Windhawk.TaskbarPinFolders.Editor");
    g_settingsMessage = RegisterWindowMessageW(L"Windhawk.TaskbarPinFolders.Settings");
    if (!g_refreshMessage || !g_editorMessage || !g_settingsMessage) return FALSE;
    LoadDockSettings();
    LoadFolders();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    return g_stopEvent != nullptr;
}

void Wh_ModAfterInit() {
    g_worker = CreateThread(nullptr, 0, ConnectTaskbar, nullptr, 0, nullptr);
}

void Wh_ModSettingsChanged() {
    if (g_tray && g_settingsMessage) {
        PostMessageW(g_tray, g_settingsMessage, 0, 0);
    } else {
        LoadDockSettings();
    }
}

void Wh_ModBeforeUninit() {
    g_stopping = true;
    SetEvent(g_stopEvent);
    if (g_worker) {
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
    }
    if (g_tray) WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_tray, TraySubclass);
    CloseHandle(g_stopEvent);
}
