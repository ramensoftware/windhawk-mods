## 1.2.0 ([Dec 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5e6d0ee15c46e16bf3406752566209a350cccbe2/mods/explorer-fast-navigation.wh.cpp))

- Preload folder contents in the background on local mechanical hard drives while automatically skipping fast SSDs and local OneDrive/cloud folders
- Add a separate opt-in setting (off by default) to preload folders on network shares and mapped network drives
- Add an opt-in setting to reduce slowdowns when accessibility or automation tools monitor File Explorer
- Simplify setting descriptions and documentation for easier configuration
- General bug fixes and stability improvements

## 1.1.0 ([Nov 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/814cfdde194e6e74c8f4e97df85af01693fb2284/mods/explorer-fast-navigation.wh.cpp))

- Accelerate grouped folder presentation via confined GroupingWork and CDefCollection::_GroupItem hook
- Prevent tab state collisions using bounded TabTable per CShellBrowser and UIItemsView
- Ensure complete deferred task drops in multiple inheritance by tracking canonical IUnknown pointers
- Offload storage metadata probing to NT threadpool work items with direct queue messaging
- Harden unload safety with uninterrupted subclass lifetime guards and fast-path bailout
- Emit factual transition telemetry directly in Wh_Log for DebugView and mod diagnostics

## 1.0.0 ([Nov 11, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2dcb30a8ddc4a006602cc07657f173ef8ab5bfb6/mods/explorer-fast-navigation.wh.cpp))

Initial release.
