## 1.0.5 ([Dec 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/49747925ba8a3a36939860fbf59dd8c9a9d24a9d/mods/darter-fast-copy.wh.cpp))

* New options, all off by default: skip files that are already the same, verify copies, continue a cancelled copy of a big file, copy permissions, and speed up pasting onto and from phones.
* Safer moves: a source is removed only after its copy was checked again, and after Windows has moved its part. Cancel works until the end.
* Moved files keep their creation date.
* Big files that grow while they wait are copied completely.
* Named streams of folders are copied, too little free space is reported early, and the PC stays awake during a copy.
* Copying a folder into itself through a junction or `subst` drive is recognised.
* More reliable undo and queue.
* Faster copies of folders of unequal size.

## 1.0.4 ([Dec 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ba132c89576388aea72fd6c3e6edb1a798f82f7a/mods/darter-fast-copy.wh.cpp))

* New "Queue" setting: copies and moves that use the same disk run one after another instead of all at once. Off by default.

## 1.0.3 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e3d1dacf1d49e4e88656259bbc2f0d44e532d03b/mods/darter-fast-copy.wh.cpp))

* Copies and moves of many small files in several folders are faster on SSDs.
* Moves to another drive finish sooner: the disk is waited for once for many files instead of after each one.
* A source file that turns out to be in use at the end of a move is now given to Windows, which asks what to do.
* New benchmarks in the readme, also against robocopy.

## 1.0.2 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5c54b95664b884fee4efde8f009d3e19d8fe4bf2/mods/darter-fast-copy.wh.cpp))

* Moves to another drive are now fast too. The source is removed only after everything has been copied. A new setting turns this off.
* Copying onto existing folders is now fast too: the mod copies the new files, and Windows asks about the ones with the same name.
* Ctrl+Z also undoes moves. Redo cannot repeat the move of a folder that was undone.
* The settings are now also available in Turkish.
* Added benchmarks to the readme.

## 1.0.1 ([Dec 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c159f0a87dc01d770e3795636006d7465b198a68/mods/darter-fast-copy.wh.cpp))

* The mod now uses the modern Windows copy window, with the speed graph. Mods that style that window, such as File Operation Styler, now work with it.
* The percentage is now based on the full size from the start of the copy.

## 1.0.0 ([Dec 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/08b554a1562d988f7e9a3ceaf6e7d07ba6182145/mods/darter-fast-copy.wh.cpp))

Initial release.
