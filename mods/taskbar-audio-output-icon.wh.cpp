// ==WindhawkMod==
// @id              taskbar-audio-output-icon
// @name            Taskbar Audio Output Icon
// @description     Shows the default audio output, volume level, and mute state in the Windows 11 system tray.
// @version         1.0.11
// @author          Benson5650
// @github          https://github.com/Benson5650
// @include         explorer.exe
// @architecture    amd64
// @license         GPL-3.0-only
// @compilerOptions -lole32 -loleaut32 -luuid -lruntimeobject -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Audio Output Icon

See which audio device Windows is using from the existing volume icon in the
Windows 11 notification area. Earbuds, headphones and display audio each have
their own icon. The icon reflects the device’s volume and mute state. Speakers
use the native Windows volume icon.

![Rendered comparison of the Windows speaker, earbuds, headphones and display audio icons](https://raw.githubusercontent.com/Benson5650/windhawk-mods/b9163501cf4270c770acaf27f91b4d28fb98f010/mod-demo-media/audio-output-render.png)

## Set an icon for a device

If a device shows the wrong icon, open **Settings → Output icon overrides
(JSON)** and enter an array such as:

~~~json
[
  {"match": "My Wireless Earbuds", "icon": "buds"},
  {"match": "My USB Headset", "icon": "headphones"},
  {"match": "My HDMI Monitor", "icon": "display"}
]
~~~

- Replace each sample name with part of the device name shown in Windows Sound
  settings. Matching is case-insensitive.
- The first match wins. Put specific names before broader ones. Use **speaker**
  to keep the native icon for a specific device.
- Saving reapplies the rules to the current output. Use **[]** to clear the
  rules. Unmatched devices use automatic detection. An invalid JSON array
  falls back to automatic detection, and invalid entries are skipped.

## Compatibility

Windows 11 on AMD64. The mod follows the system’s default multimedia output.
Apps routed to a different device can play through that device independently.

Taskbar XAML access is adapted from [Taskbar tray system icon tweaks by m417z](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-tray-system-icon-tweaks.wh.cpp).

## 繁體中文

工作列音量圖示會跟著 Windows 的預設多媒體輸出變化。若裝置圖示不符，在「音訊輸出圖示覆寫 (JSON)」填入裝置名稱片段及 **buds**（真無線耳機）、**headphones**（頭戴式耳機）、**display**（螢幕音訊）或 **speaker**（Windows 原生音量圖示）。規則從上往下比對，填 **[]** 可恢復自動判定。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- outputOverrides: '[]'
  $name: Output icon overrides (JSON)
  $name:zh-TW: 音訊輸出圖示覆寫 (JSON)
  $description: 'Ordered rules, e.g. [{"match":"My Wireless Earbuds","icon":"buds"}]. Icons: buds, headphones, display, speaker.'
  $description:zh-TW: '依順序比對裝置名稱（不分大小寫）。例如 [{"match":"My Wireless Earbuds","icon":"buds"}]。圖示可用 buds、headphones、display、speaker。'
*/
// ==/WindhawkModSettings==

// Taskbar XAML root discovery adapted from the GPL-3.0 Windhawk module
// taskbar-tray-system-icon-tweaks by m417z and contributors.
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-tray-system-icon-tweaks.wh.cpp
/*
Taskbar host integration and output glyph adaptations prepared for publication on 2026-12-01.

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
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <atomic>
#include <algorithm>
#include <cmath>
#include <memory>
#include <optional>
#include <vector>

#undef GetCurrentTime
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

namespace xaml = winrt::Windows::UI::Xaml;
using namespace xaml;
using namespace xaml::Controls;
using xaml::Media::VisualTreeHelper;

namespace {
enum class Output { Unavailable, Speaker, Headphones, Display, Buds };
enum class Level { Silent, Low, Medium, High, Muted };

struct OutputOverride {
    std::wstring match;
    Output output;
};

std::atomic<unsigned> g_audioState{0};
std::atomic<unsigned> g_settingsRevision{0};
HANDLE g_stop;
HANDLE g_worker;
HWND g_taskbar;
UINT g_startMessage;
UINT_PTR g_refreshTimer;
LRESULT CALLBACK TaskbarSubclass(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);

constexpr PROPERTYKEY kFormFactor{{0x1da5d803, 0xd492, 0x4edd,
                                   {0x8c, 0x23, 0xe0, 0xc0, 0xff, 0xee, 0x7f, 0x0e}}, 0};
constexpr PROPERTYKEY kFriendlyName{{0xa45c254e, 0xdf1c, 0x4efd,
                                    {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
constexpr PROPERTYKEY kEndpointName{{0xb3f8fa53, 0x0004, 0x438e,
                                    {0x90, 0x03, 0x51, 0xa4, 0x6e, 0x13, 0x9b, 0xfc}}, 6};

std::vector<OutputOverride> ParseOutputOverrides(std::wstring_view setting) {
    using namespace winrt::Windows::Data::Json;
    std::vector<OutputOverride> overrides;
    if (setting.find_first_not_of(L" \t\r\n") == std::wstring_view::npos) {
        return overrides;
    }

    JsonArray rules{nullptr};
    if (!JsonArray::TryParse(winrt::hstring(setting), rules)) {
        Wh_Log(L"Output icon overrides must be a JSON array. Using automatic detection.");
        return overrides;
    }
    for (uint32_t i = 0; i < rules.Size(); ++i) {
        const auto value = rules.GetAt(i);
        if (value.ValueType() == JsonValueType::Object) {
            const auto rule = value.GetObject();
            const auto readString = [&](std::wstring_view key) -> winrt::hstring {
                if (!rule.HasKey(key)) return {};
                const auto field = rule.GetNamedValue(key);
                return field.ValueType() == JsonValueType::String ? field.GetString() : winrt::hstring{};
            };
            std::wstring match{readString(L"match")};
            const auto icon = readString(L"icon");
            Output output = Output::Unavailable;
            if (icon == L"buds") output = Output::Buds;
            if (icon == L"headphones") output = Output::Headphones;
            if (icon == L"display") output = Output::Display;
            if (icon == L"speaker") output = Output::Speaker;
            if (match.find_first_not_of(L" \t\r\n") != std::wstring::npos &&
                output != Output::Unavailable) {
                CharLowerBuffW(match.data(), static_cast<DWORD>(match.size()));
                overrides.push_back({std::move(match), output});
                continue;
            }
        }
        Wh_Log(L"Ignoring invalid output icon override at index %u.", i);
    }
    return overrides;
}

std::optional<Output> FindOutputOverride(const std::vector<OutputOverride>& overrides,
                                         std::wstring_view friendlyName,
                                         std::wstring_view endpointName) {
    for (const auto& rule : overrides) {
        if (friendlyName.find(rule.match) != std::wstring_view::npos ||
            endpointName.find(rule.match) != std::wstring_view::npos) {
            return rule.output;
        }
    }
    return std::nullopt;
}

std::wstring ReadName(IPropertyStore* store, const PROPERTYKEY& key) {
    PROPVARIANT value{};
    std::wstring name;
    if (SUCCEEDED(store->GetValue(key, &value)) && value.vt == VT_LPWSTR && value.pwszVal) {
        name = value.pwszVal;
        CharLowerBuffW(name.data(), static_cast<DWORD>(name.size()));
    }
    PropVariantClear(&value);
    return name;
}

Output DetectOutput(EndpointFormFactor form, std::wstring_view name) {
    if (name.find(L"airpods max") != std::wstring::npos) {
        return Output::Headphones;
    }
    for (auto label : {L"buds", L"earbud", L"airpods", L"真無線", L"完全ワイヤレス"}) {
        if (name.find(label) != std::wstring::npos) return Output::Buds;
    }
    if (form == Headphones || form == Headset) {
        return Output::Headphones;
    }
    if (form == DigitalAudioDisplayDevice) {
        return Output::Display;
    }

    // Some drivers report Speakers even when their endpoint is a headset.
    for (auto label : {L"headphone", L"headset", L"耳機", L"ヘッドホン"}) {
        if (name.find(label) != std::wstring::npos) return Output::Headphones;
    }
    if (name.find(L"hdmi") != std::wstring::npos || name.find(L"displayport") != std::wstring::npos) {
        return Output::Display;
    }
    return Output::Speaker;
}

Output ClassifyOutput(IMMDevice* device, const std::vector<OutputOverride>& overrides) {
    winrt::com_ptr<IPropertyStore> store;
    if (FAILED(device->OpenPropertyStore(STGM_READ, store.put()))) {
        return Output::Speaker;
    }
    const auto friendlyName = ReadName(store.get(), kFriendlyName);
    const auto endpointName = ReadName(store.get(), kEndpointName);
    if (auto output = FindOutputOverride(overrides, friendlyName, endpointName)) {
        return *output;
    }

    PROPVARIANT value{};
    auto form = UnknownFormFactor;
    if (SUCCEEDED(store->GetValue(kFormFactor, &value)) && value.vt == VT_UI4) {
        form = static_cast<EndpointFormFactor>(value.ulVal);
    }
    PropVariantClear(&value);
    return DetectOutput(form, friendlyName + L" " + endpointName);
}

Level VolumeLevel(float volume, bool muted) {
    if (muted) return Level::Muted;
    if (volume <= 0) return Level::Silent;
    if (volume <= 1.0f / 3) return Level::Low;
    if (volume <= 2.0f / 3) return Level::Medium;
    return Level::High;
}

void WatchAudio() {
    winrt::com_ptr<IMMDeviceEnumerator> enumerator;
    winrt::com_ptr<IAudioEndpointVolume> endpoint;
    std::wstring endpointId;
    auto output = Output::Unavailable;
    std::vector<OutputOverride> overrides;
    std::optional<unsigned> appliedRevision;
    do {
        const auto revision = g_settingsRevision.load();
        const bool settingsChanged = appliedRevision != revision;
        if (settingsChanged) {
            std::unique_ptr<const wchar_t, decltype(&Wh_FreeStringSetting)> setting(
                Wh_GetStringSetting(L"outputOverrides"), Wh_FreeStringSetting);
            overrides = ParseOutputOverrides(setting ? setting.get() : L"");
            appliedRevision = revision;
        }
        if (!g_taskbar || !IsWindow(g_taskbar)) {
            HWND window = FindWindowW(L"Shell_TrayWnd", nullptr);
            DWORD processId = 0;
            GetWindowThreadProcessId(window, &processId);
            if (processId == GetCurrentProcessId() &&
                WindhawkUtils::SetWindowSubclassFromAnyThread(window, TaskbarSubclass, 0)) {
                g_taskbar = window;
                SendMessageW(window, g_startMessage, 0, 0);
            }
        }
        unsigned state = 0;
        if (!enumerator) {
            CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
                             IID_PPV_ARGS(enumerator.put()));
        }
        winrt::com_ptr<IMMDevice> device;
        LPWSTR id = nullptr;
        if (enumerator &&
            SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, device.put())) &&
            SUCCEEDED(device->GetId(&id)) && id) {
            std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> ownedId(id, CoTaskMemFree);
            const bool endpointChanged = !endpoint || endpointId != id;
            if (endpointChanged || settingsChanged) {
                output = ClassifyOutput(device.get(), overrides);
            }
            if (endpointChanged) {
                endpoint = nullptr;
                endpointId = id;
                device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_INPROC_SERVER, nullptr,
                                 endpoint.put_void());
            }
            float volume = 0;
            BOOL muted = FALSE;
            if (endpoint && SUCCEEDED(endpoint->GetMasterVolumeLevelScalar(&volume)) &&
                SUCCEEDED(endpoint->GetMute(&muted))) {
                state = (static_cast<unsigned>(output) << 8) |
                        static_cast<unsigned>(VolumeLevel(volume, muted));
            } else {
                endpoint = nullptr;
            }
        } else {
            endpoint = nullptr;
        }
        g_audioState.store(state);
    } while (WaitForSingleObject(g_stop, 250) == WAIT_TIMEOUT);
}

DWORD WINAPI AudioWorker(void*) {
    if (SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        try {
            WatchAudio();
        } catch (...) {
            g_audioState.store(0);
            Wh_Log(L"Audio output watcher failed: 0x%08X", winrt::to_hresult().value);
        }
        CoUninitialize();
    }
    return 0;
}

void* g_taskBandVtable;
void* g_frameHeight;
using GetHost = void*(WINAPI*)(void*, void**);
using ReleaseHost = void(WINAPI*)(void*);
GetHost g_getHost;
ReleaseHost g_releaseHost;
unsigned g_elementOffset;

bool Readable(const void* address, size_t bytes) {
    MEMORY_BASIC_INFORMATION region{};
    if (!address || !VirtualQuery(address, &region, sizeof(region)) ||
        region.State != MEM_COMMIT || (region.Protect & (PAGE_NOACCESS | PAGE_GUARD))) {
        return false;
    }
    const auto end = reinterpret_cast<uintptr_t>(region.BaseAddress) + region.RegionSize;
    return bytes <= end - reinterpret_cast<uintptr_t>(address);
}

bool ResolveLocalTaskbarBuild(HMODULE module) {
    // Windows Taskbar.dll 26100.10068. The addresses match the corresponding
    // functions and vtable in the symbolized 26100.9974 binary.
    static constexpr GUID build{0xbc84517f, 0x4650, 0x3e70,
                                {0x6d, 0xc8, 0xb7, 0x9b, 0x52, 0x45, 0x22, 0xfc}};
    auto base = reinterpret_cast<BYTE*>(module);
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    const auto& debug = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG];
    if (!debug.VirtualAddress) return false;
    auto entries = reinterpret_cast<const IMAGE_DEBUG_DIRECTORY*>(base + debug.VirtualAddress);
    for (unsigned i = 0; i < debug.Size / sizeof(*entries); ++i) {
        const auto& entry = entries[i];
        if (entry.Type != IMAGE_DEBUG_TYPE_CODEVIEW || !entry.AddressOfRawData ||
            entry.SizeOfData < 24) continue;
        const auto data = base + entry.AddressOfRawData;
        DWORD age = 0;
        memcpy(&age, data + 20, sizeof(age));
        if (memcmp(data, "RSDS", 4) != 0 || memcmp(data + 4, &build, sizeof(build)) != 0 ||
            age != 1) continue;

        auto vtable = reinterpret_cast<void* const*>(base + 0x1d2c28);
        const BYTE hostPrefix[] = {0x40, 0x53, 0x48, 0x83, 0xec, 0x20, 0x48,
                                   0x8b, 0x89, 0xe8, 0x01, 0x00, 0x00};
        const BYTE releasePrefix[] = {0x40, 0x53, 0x48, 0x83, 0xec, 0x20, 0x48,
                                      0x8b, 0xd9, 0x83, 0xc8, 0xff, 0xf0,
                                      0x0f, 0xc1, 0x41, 0x08, 0x83, 0xf8, 0x01};
        if (vtable[3] != base + 0x69240 || vtable[6] != base + 0x3cc10 ||
            vtable[7] != base + 0x1236a0 ||
            memcmp(base + 0x1222b0, hostPrefix, sizeof(hostPrefix)) ||
            memcmp(base + 0x38170, releasePrefix, sizeof(releasePrefix))) return false;

        g_taskBandVtable = base + 0x1d2c28;
        g_getHost = reinterpret_cast<GetHost>(base + 0x1222b0);
        g_frameHeight = base + 0xac1b4;
        g_releaseHost = reinterpret_cast<ReleaseHost>(base + 0x38170);
        return true;
    }
    return false;
}

XamlRoot TaskbarRoot(HWND taskbar) {
    auto bandWindow = reinterpret_cast<HWND>(GetPropW(taskbar, L"TaskbandHWND"));
    if (!bandWindow) return nullptr;
    auto band = reinterpret_cast<void**>(GetWindowLongPtrW(bandWindow, 0));
    for (unsigned index = 0; band && index < 20 && Readable(band + index, sizeof(void*)); ++index) {
        if (band[index] != g_taskBandVtable) continue;

        void* host[2]{};
        g_getHost(band + index, host);
        std::unique_ptr<void, ReleaseHost> owner(host[1], g_releaseHost);
        if (!host[0]) return nullptr;
        auto element = reinterpret_cast<IUnknown**>(static_cast<BYTE*>(host[0]) + g_elementOffset);
        FrameworkElement frameworkElement{nullptr};
        if (Readable(element, sizeof(*element)) && *element) {
            (*element)->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                      winrt::put_abi(frameworkElement));
        }
        return frameworkElement ? frameworkElement.XamlRoot() : nullptr;
    }
    return nullptr;
}

bool IsVolumeGlyph(std::wstring_view text) {
    return text.size() == 1 && std::wstring_view(L"\uE74F\uE992\uE993\uE994\uE995\uEA85\uEBC5")
                                  .find(text.front()) != std::wstring_view::npos;
}

TextBlock FindVolume(const DependencyObject& node, bool inQuickSettings = false) {
    if (auto element = node.try_as<FrameworkElement>()) {
        inQuickSettings = inQuickSettings || element.Name() == L"ControlCenterButton";
        if (inQuickSettings && element.Name() == L"InnerTextBlock") {
            auto text = element.try_as<TextBlock>();
            if (text && IsVolumeGlyph(text.Text())) return text;
        }
    }
    for (int index = 0; index < VisualTreeHelper::GetChildrenCount(node); ++index) {
        if (auto found = FindVolume(VisualTreeHelper::GetChild(node, index), inQuickSettings)) {
            return found;
        }
    }
    return nullptr;
}

struct TrayIcon {
    winrt::weak_ref<TextBlock> native;
    winrt::weak_ref<FrameworkElement> nativeVisual;
    winrt::weak_ref<Grid> parent;
    Canvas canvas{nullptr};
    Media::TranslateTransform pixelOffset{nullptr};
    winrt::event_token sizeChanged{};
    Output output = Output::Unavailable;
    bool waitingForLayout = false;
    bool nativeSuppressed = false;
    double rasterScale = 0;
    double gridPhaseX = 0;
    double gridPhaseY = 0;
    bool outlineReady = false;
    winrt::Windows::Foundation::IInspectable nativeOpacity{nullptr};
    unsigned displayed = 0;
};
[[clang::no_destroy]] TrayIcon g_icon;
Output g_reportedOutput = Output::Unavailable;

void Detach() {
    if (g_icon.waitingForLayout) g_icon.canvas.SizeChanged(g_icon.sizeChanged);
    if (auto native = g_icon.nativeVisual.get(); native && g_icon.nativeSuppressed) {
        if (g_icon.nativeOpacity == DependencyProperty::UnsetValue()) {
            native.ClearValue(UIElement::OpacityProperty());
        } else {
            native.SetValue(UIElement::OpacityProperty(), g_icon.nativeOpacity);
        }
    }
    if (auto parent = g_icon.parent.get()) {
        auto children = parent.Children();
        uint32_t index;
        if (g_icon.canvas && children.IndexOf(g_icon.canvas, index)) children.RemoveAt(index);
    }
    g_icon = {};
}

void Attach(const TextBlock& native, Output output, HWND taskbar) {
    Grid parent{nullptr};
    FrameworkElement slot{nullptr};
    bool insideIcon = false;
    for (FrameworkElement node = native; node;) {
        auto owner = VisualTreeHelper::GetParent(node).try_as<FrameworkElement>();
        if (!owner) break;
        if (winrt::get_class_name(owner) == L"SystemTray.IconView") {
            insideIcon = true;
            break;
        }
        if (auto grid = owner.try_as<Grid>()) {
            parent = grid;
            slot = node;
        }
        node = owner;
    }
    if (!insideIcon || !parent) return;

    Canvas canvas = Markup::XamlReader::Load(LR"xaml(
<Canvas xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" Width="24" Height="24">
  <Canvas>
    <Path StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round"/>
    <Path StrokeThickness="1.6" StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 9.3,14.7 A 2.6,2.6 0 0 1 9.3,17.5"/>
    <Path StrokeThickness="1.6" StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 11.7,13.8 A 4.2,4.2 0 0 1 11.7,18.4"/>
    <Path StrokeThickness="1.6" StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 14.1,12.9 A 5.8,5.8 0 0 1 14.1,19.3"/>
    <Canvas/>
  </Canvas>
  <Canvas>
    <Path StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round"/>
    <Path StrokeThickness="1.7" StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 15,14.5 A 3.4,3.4 0 0 1 15,18.5"/>
    <Path StrokeThickness="1.7" StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 17.5,13.4 A 5.4,5.4 0 0 1 17.5,19.6"/>
    <Path StrokeThickness="1.7" StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 20,12.3 A 7.4,7.4 0 0 1 20,20.7"/>
    <Canvas/>
  </Canvas>
  <Canvas>
    <Path StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round"/>
    <Path StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 14.18,9.65 A 4.2,4.2 0 0 1 14.18,14.35"/>
    <Path StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 16.22,7.69 A 7,7 0 0 1 16.22,16.31"/>
    <Path StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 18.21,5.7 A 9.8,9.8 0 0 1 18.21,18.3"/>
    <Canvas/>
  </Canvas>
  <Path StrokeThickness="1.75" StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 3.5,3.5 L 20.5,20.5"/>
  <Path StrokeThickness="1.75" StrokeStartLineCap="Round" StrokeEndLineCap="Round" Data="M 4,4 L 20,20"/>
</Canvas>)xaml").as<Canvas>();
    canvas.HorizontalAlignment(HorizontalAlignment::Center);
    canvas.VerticalAlignment(VerticalAlignment::Center);
    canvas.IsHitTestVisible(false);
    canvas.UseLayoutRounding(false);
    canvas.Opacity(0);
    Grid::SetRow(canvas, Grid::GetRow(slot));
    Grid::SetColumn(canvas, Grid::GetColumn(slot));
    Grid::SetRowSpan(canvas, Grid::GetRowSpan(slot));
    Grid::SetColumnSpan(canvas, Grid::GetColumnSpan(slot));
    g_icon.native = winrt::make_weak(native);
    g_icon.nativeVisual = winrt::make_weak(slot);
    g_icon.parent = winrt::make_weak(parent);
    g_icon.canvas = canvas;
    g_icon.output = output;
    g_icon.pixelOffset = Media::TranslateTransform();
    canvas.RenderTransform(g_icon.pixelOffset);
    g_icon.sizeChanged = canvas.SizeChanged([taskbar](const auto&, const auto&) {
        PostMessageW(taskbar, g_startMessage, 0, 0);
    });
    g_icon.waitingForLayout = true;
    parent.Children().Append(canvas);
}

struct OutlineBuilder {
    Media::PathGeometry geometry;
    Media::PathFigure figure{nullptr};

    OutlineBuilder() {
        geometry.Figures(Media::PathFigureCollection());
    }

    void Move(double x, double y, bool closed = false) {
        figure = Media::PathFigure();
        figure.Segments(Media::PathSegmentCollection());
        figure.StartPoint({static_cast<float>(x), static_cast<float>(y)});
        figure.IsClosed(closed);
        figure.IsFilled(false);
        geometry.Figures().Append(figure);
    }

    void Line(double x, double y) {
        Media::LineSegment line;
        line.Point({static_cast<float>(x), static_cast<float>(y)});
        figure.Segments().Append(line);
    }

    void Arc(double x, double y, double rx, double ry, bool clockwise = true) {
        Media::ArcSegment arc;
        arc.Point({static_cast<float>(x), static_cast<float>(y)});
        arc.Size({static_cast<float>(rx), static_cast<float>(ry)});
        arc.SweepDirection(clockwise ? Media::SweepDirection::Clockwise
                                     : Media::SweepDirection::Counterclockwise);
        figure.Segments().Append(arc);
    }
};

Media::PathGeometry DeviceOutline(Output output, bool muted, double scale,
                                 double dpi, double phaseX, double phaseY,
                                 double strokePixels) {
    const double centerPhase = std::fmod(strokePixels, 2) / 2;
    auto snap = [=](double designCoordinate, double gridPhase) {
        const double pixel = designCoordinate * scale * dpi + gridPhase;
        return (std::round(pixel - centerPhase) + centerPhase - gridPhase) / dpi;
    };
    auto x = [&](double value) { return snap(value, phaseX); };
    auto y = [&](double value) { return snap(value, phaseY); };

    OutlineBuilder path;
    if (output == Output::Buds) {
        const double shift = muted ? 4.6 : 0;
        auto bx = [=](double designCoordinate) { return (designCoordinate + shift) * scale; };
        const double left = x(3.6 + shift);
        const double right = x(6.8 + shift);
        const double end = 17.6 * scale;
        const double shoulder = y(11.8);
        path.Move(left, 8.3 * scale, true);
        path.Arc(bx(7.1), y(4.8), 3.5 * scale, 3.5 * scale);
        path.Line(bx(7.9), y(4.8));
        path.Arc(bx(11.2), 8.3 * scale, 3.3 * scale, 3.5 * scale);
        path.Arc(bx(7.9), shoulder, 3.3 * scale, 3.5 * scale);
        path.Line(right, shoulder);
        path.Line(right, end);
        path.Arc(left, end, (right - left) / 2, 1.6 * scale);
        path.Move(x(8.3 + shift), 7.4 * scale);
        path.Line(x(8.3 + shift), 9.2 * scale);
    } else if (output == Output::Headphones) {
        path.Move(4.5 * scale, 13.5 * scale);
        path.Arc(19.5 * scale, 13.5 * scale, 7.5 * scale, 7.5 * scale);
        for (double cupLeft : {3.5, 17.3}) {
            double left = x(cupLeft);
            double right = x(cupLeft + 3.2);
            const double minWidth = (strokePixels + 1) / dpi;
            // Leave at least one clear pixel inside each ear cushion.
            // Expand outwards to preserve the gap beside the volume waves.
            if (cupLeft < 12) left = std::min(left, right - minWidth);
            else right = std::max(right, left + minWidth);
            const double top = y(13);
            const double bottom = y(19.2);
            const double radius = std::min(1.4 * scale, (right - left) * 0.4);
            path.Move(left + radius, top, true);
            path.Line(right - radius, top);
            path.Arc(right, top + radius, radius, radius);
            path.Line(right, bottom - radius);
            path.Arc(right - radius, bottom, radius, radius);
            path.Line(left + radius, bottom);
            path.Arc(left, bottom - radius, radius, radius);
            path.Line(left, top + radius);
            path.Arc(left + radius, top, radius, radius);
        }
    } else {
        const double left = x(3);
        const double right = x(19);
        const double top = y(4.5);
        const double bottom = y(15.5);
        const double radius = 2 * scale;
        path.Move(muted ? right - radius : 12.35 * scale, bottom);
        path.Line(left + radius, bottom);
        path.Arc(left, bottom - radius, radius, radius);
        path.Line(left, top + radius);
        path.Arc(left + radius, top, radius, radius);
        path.Line(right - radius, top);
        path.Arc(right, top + radius, radius, radius);
        if (muted) {
            path.Line(right, bottom - radius);
            path.Arc(right - radius, bottom, radius, radius);
        } else {
            path.Line(right, 9.8 * scale);
        }
        path.Move(x(11), bottom);
        path.Line(x(11), y(18.5));
        path.Move(7.5 * scale, y(18.5));
        path.Line((muted ? 14.5 : 12.35) * scale, y(18.5));
    }
    return path.geometry;
}

void SetMutedOutline(const Canvas& target, Output output, double scale, double dpi,
                     double phaseX, double phaseY, double strokePixels, const Media::Brush& brush) {
    auto children = target.Children();
    children.Clear();
    const double gap = 2.2 * scale;
    // Two rotated rectangular clips leave a transparent diagonal gap.
    // Counter-rotate the strokes so they stay on the same pixel grid.
    for (double top : {-64.0, gap}) {
        Canvas half;
        Media::RotateTransform clipAngle;
        clipAngle.Angle(45);
        half.RenderTransform(clipAngle);
        Media::RectangleGeometry clip;
        clip.Rect({-64, static_cast<float>(top), 128, static_cast<float>(64 - gap)});
        half.Clip(clip);

        Shapes::Path outline;
        outline.Data(DeviceOutline(output, true, scale, dpi, phaseX, phaseY, strokePixels));
        outline.Stroke(brush);
        outline.StrokeThickness(strokePixels / dpi);
        outline.StrokeStartLineCap(Media::PenLineCap::Round);
        outline.StrokeEndLineCap(Media::PenLineCap::Round);
        outline.StrokeLineJoin(Media::PenLineJoin::Round);
        Media::RotateTransform inverseAngle;
        inverseAngle.Angle(-45);
        outline.RenderTransform(inverseAngle);
        half.Children().Append(outline);
        children.Append(half);
    }
}

void Refresh(HWND taskbar) {
    const auto state = g_audioState.load();
    const auto output = static_cast<Output>(state >> 8);
    const bool useNative = output == Output::Speaker;
    auto native = g_icon.native.get();
    if (g_icon.canvas && (!state || useNative || output != g_icon.output || !native || !native.XamlRoot() ||
                          !IsVolumeGlyph(native.Text()))) {
        Detach();
        native = nullptr;
    }
    if (!state) return;
    if (useNative && g_reportedOutput == output) return;
    if (!native) {
        auto root = TaskbarRoot(taskbar);
        if (!root || !root.Content()) return;
        native = FindVolume(root.Content());
        if (!native) return;
    }
    if (useNative) {
        g_reportedOutput = output;
        Wh_SetIntValue(L"activeOutput", static_cast<int>(output));
        Wh_SetIntValue(L"attachedProcessId", GetCurrentProcessId());
        return;
    }
    if (!g_icon.canvas) {
        Attach(native, output, taskbar);
        if (!g_icon.canvas) return;
    }
    const auto level = static_cast<Level>(state & 0xff);
    const auto foreground = native.Foreground();
    const bool muted = level == Level::Muted;
    const auto children = g_icon.canvas.Children();
    const bool headphones = output == Output::Headphones;
    const bool buds = output == Output::Buds;
    const unsigned activeGroup = headphones ? 0 : (buds ? 2 : 1);
    auto active = children.GetAt(activeGroup).as<Canvas>();
    auto slash = children.GetAt(buds ? 4 : 3).as<Shapes::Path>();
    auto paths = active.Children();
    auto outline = paths.GetAt(0).as<Shapes::Path>();
    auto mutedOutline = paths.GetAt(4).as<Canvas>();
    const bool foregroundChanged = outline.Stroke() != foreground;
    if (outline.Stroke() != foreground) outline.Stroke(foreground);
    if (slash.Stroke() != foreground) slash.Stroke(foreground);
    for (unsigned index = 1; index <= 3; ++index) {
        auto wave = paths.GetAt(index).as<Shapes::Path>();
        if (wave.Stroke() != foreground) wave.Stroke(foreground);
    }
    const double size = headphones ? 21 : (buds ? 20 : 19);
    const double geometryScale = size / 24;
    auto root = g_icon.canvas.XamlRoot();
    const double dpi = root ? root.RasterizationScale() : 1;
    auto strokePixels = [=](double designWidth) {
        const double width = std::floor(designWidth * geometryScale * dpi + 0.35);
        return width < 1.5 ? 1.5 : width;
    };
    if (g_icon.rasterScale != dpi) {
        g_icon.canvas.Width(size);
        g_icon.canvas.Height(size);
        Media::ScaleTransform scale;
        scale.ScaleX(geometryScale);
        scale.ScaleY(geometryScale);
        // Scale the geometry before the stroke is rendered at the target DPI.
        for (unsigned index = 1; index <= 3; ++index) {
            auto path = paths.GetAt(index).as<Shapes::Path>();
            path.Data().Transform(scale);
            path.StrokeThickness(strokePixels(headphones ? 1.6 : 1.7) / dpi);
        }
        slash.Data().Transform(scale);
        slash.StrokeThickness(strokePixels(1.75) / dpi);
        g_icon.rasterScale = dpi;
        g_icon.outlineReady = false;
    }
    // An unarranged canvas has no screen position to snap to. Leave the
    // shell glyph visible until all custom paths have their final placement.
    if (!root || g_icon.canvas.ActualWidth() <= 0 || g_icon.canvas.ActualHeight() <= 0) return;
    const double outlinePixels = std::max(2.0, std::round(1.75 * geometryScale * dpi));
    double phaseX = 0;
    double phaseY = 0;
    if (root && g_icon.canvas.ActualWidth() > 0) {
        auto origin = g_icon.canvas.TransformToVisual(root.Content().try_as<UIElement>())
                          .TransformPoint({0, 0});
        const auto offset = g_icon.pixelOffset;
        const double phase = std::fmod(outlinePixels, 2) / 2;
        auto snap = [=](double position, double optical, double anchor) {
            const double line = (position + optical + anchor * geometryScale) * dpi;
            // Cancel floating-point noise from subtracting the previous offset.
            const double stableLine = std::round(line * 64) / 64;
            return optical + (std::round(stableLine - phase) + phase - line) / dpi;
        };
        // Align one anchor for the curves, then snap straight edges separately.
        const double originalX = origin.X - offset.X();
        const double originalY = origin.Y - offset.Y();
        const double x = snap(originalX, headphones ? 0 : (buds ? 1 : 0.5),
                              headphones ? 12 : (buds ? 3.6 : 3));
        const double y = snap(originalY, headphones ? -1 : (buds ? 0.5 : 0.25),
                              headphones ? 6 : (buds ? 4.8 : 4.5));
        if (std::abs(offset.X() - x) > 0.01) offset.X(x);
        if (std::abs(offset.Y() - y) > 0.01) offset.Y(y);
        const double visualX = (originalX + offset.X()) * dpi;
        const double visualY = (originalY + offset.Y()) * dpi;
        phaseX = visualX - std::round(visualX);
        phaseY = visualY - std::round(visualY);
    }
    if (!g_icon.outlineReady || foregroundChanged ||
        std::abs(g_icon.gridPhaseX - phaseX) > 0.01 ||
        std::abs(g_icon.gridPhaseY - phaseY) > 0.01) {
        auto body = DeviceOutline(output, false, geometryScale, dpi,
                                  phaseX, phaseY, outlinePixels);
        outline.Data(body);
        outline.StrokeThickness(outlinePixels / dpi);
        SetMutedOutline(mutedOutline, output, geometryScale, dpi, phaseX, phaseY,
                        outlinePixels, foreground);
        g_icon.gridPhaseX = phaseX;
        g_icon.gridPhaseY = phaseY;
        g_icon.outlineReady = true;
    }
    if (state != g_icon.displayed) {
        for (unsigned index = 0; index < 3; ++index) {
            children.GetAt(index).Visibility(index == activeGroup ? Visibility::Visible :
                                                                   Visibility::Collapsed);
        }
        children.GetAt(buds ? 3 : 4).Visibility(Visibility::Collapsed);
        outline.Visibility(muted ? Visibility::Collapsed : Visibility::Visible);
        mutedOutline.Visibility(muted ? Visibility::Visible : Visibility::Collapsed);
        slash.Visibility(muted ? Visibility::Visible : Visibility::Collapsed);
        for (unsigned index = 1; index <= 3; ++index) {
            auto wave = paths.GetAt(index).as<Shapes::Path>();
            wave.Visibility(muted ? Visibility::Collapsed : Visibility::Visible);
            wave.Opacity(index <= static_cast<unsigned>(level) ? 1 : 0.28);
        }
    }
    if (!g_icon.displayed) {
        auto slot = g_icon.nativeVisual.get();
        if (!slot) {
            Detach();
            return;
        }
        g_icon.canvas.SizeChanged(g_icon.sizeChanged);
        g_icon.waitingForLayout = false;
        // Hide the native content layer, including its transition glyphs.
        g_icon.nativeOpacity = slot.ReadLocalValue(UIElement::OpacityProperty());
        slot.Opacity(0);
        g_icon.nativeSuppressed = true;
        g_icon.canvas.Opacity(1);
        Wh_Log(L"Taskbar audio output icon attached (output %u, level %u)",
               static_cast<unsigned>(output), static_cast<unsigned>(level));
    }
    if (g_reportedOutput != output) {
        g_reportedOutput = output;
        Wh_SetIntValue(L"activeOutput", static_cast<int>(output));
        Wh_SetIntValue(L"attachedProcessId", GetCurrentProcessId());
    }
    g_icon.displayed = state;
}

LRESULT CALLBACK TaskbarSubclass(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    try {
        if (message == g_startMessage) {
            if (!g_refreshTimer) g_refreshTimer = SetTimer(hwnd, reinterpret_cast<UINT_PTR>(&g_refreshTimer), 250, nullptr);
            if (g_refreshTimer) Refresh(hwnd);
        } else if (message == WM_TIMER && wParam == g_refreshTimer) {
            Refresh(hwnd);
            return 0;
        } else if (message == WM_NCDESTROY ||
                   (message == WindhawkUtils::detail::GetSubclassRegisteredMsg() && !wParam &&
                    static_cast<UINT_PTR>(lParam) == reinterpret_cast<UINT_PTR>(TaskbarSubclass))) {
            if (g_refreshTimer) KillTimer(hwnd, g_refreshTimer);
            g_refreshTimer = 0;
            Detach();
        }
    } catch (...) {
        const auto error = winrt::to_hresult().value;
        Wh_Log(L"Taskbar audio icon error: 0x%08X", error);
        Wh_SetIntValue(L"lastRenderError", error);
        if (g_refreshTimer) KillTimer(hwnd, g_refreshTimer);
        g_refreshTimer = 0;
        try { Detach(); } catch (...) {}
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}
}  // namespace

BOOL Wh_ModInit() {
    auto taskbarModule = GetModuleHandleW(L"Taskbar.dll");
    if (!taskbarModule) taskbarModule = LoadLibraryExW(L"Taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbarModule) return FALSE;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &g_taskBandVtable},
        {{L"public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const "},
         &g_getHost},
        {{L"public: int __cdecl TaskbarHost::FrameHeight(void)const "}, &g_frameHeight},
        {{L"public: void __cdecl std::_Ref_count_base::_Decref(void)"}, &g_releaseHost},
    };
    if (!ResolveLocalTaskbarBuild(taskbarModule) &&
        !WindhawkUtils::HookSymbols(taskbarModule, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) return FALSE;

    const auto code = static_cast<const BYTE*>(g_frameHeight);
    if (!Readable(code, 8) || code[0] != 0x48 || code[1] != 0x83 || code[2] != 0xec ||
        code[4] != 0x48 || code[5] != 0x83 || code[6] != 0xc1 || code[7] == 0 || code[7] > 0x7f) {
        Wh_Log(L"Unsupported TaskbarHost layout");
        return FALSE;
    }
    g_elementOffset = code[7];
    g_startMessage = RegisterWindowMessageW(L"Windhawk.TaskbarAudioOutputIcon.Start");
    if (!g_startMessage) return FALSE;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop) return FALSE;
    g_worker = CreateThread(nullptr, 0, AudioWorker, nullptr, 0, nullptr);
    if (!g_worker) CloseHandle(g_stop);
    return g_worker != nullptr;
}

void Wh_ModSettingsChanged() {
    ++g_settingsRevision;
}

void Wh_ModBeforeUninit() {
    SetEvent(g_stop);
    WaitForSingleObject(g_worker, INFINITE);
    if (g_taskbar) WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_taskbar, TaskbarSubclass);
    Wh_DeleteValue(L"attachedProcessId");
    Wh_DeleteValue(L"activeOutput");
}

void Wh_ModUninit() {
    CloseHandle(g_worker);
    CloseHandle(g_stop);
}
