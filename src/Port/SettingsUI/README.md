# F11 settings

F11 opens and closes the panel. Escape and controller B return to the previous screen. Click a switch to toggle it. Select a numeric row to show its decrease and increase buttons. Arrow keys and the D-pad move between rows and change values. Tab or either shoulder button switches pages.

Video rows show each change immediately. The game applies pending graphics changes together two seconds after the last adjustment, or when you leave Video. Volume changes take effect as you adjust them.

The document in `menu.rml` and the styles in `menu.rcss` are rendered by RmlUi into the game's Vulkan back buffer. The build embeds both files, the theme and the two fonts in the executable. The first build downloads the pinned RmlUi and FreeType sources through CMake.

## Adding an item

`SettingsMenu::SetTab` assembles a list of `settingsui::Item` bindings. Append a row before the call to `Populate`. Give it a label, a switch or stepper, a getter, a change callback, an optional availability predicate, and a section. For a shared row the callbacks use the same controller or setting as the stock page. For a panel-only row they can call any existing port feature directly. The view calls the getter while open. Each setting owner controls persistence.

```cpp
// Example binding for an existing boolean feature.
items.push_back({"Feature name", false,
    [] { return feature.IsEnabled() ? "On" : "Off"; },
    [](int) { feature.SetEnabled(!feature.IsEnabled()); },
    {}, "Display"});
```

## Sources

The layout and theme are adapted from Dusklight. The CMake project pins the RmlUi fork used in its Aurora renderer. [Dusklight settings resources](https://github.com/TwilitRealm/dusklight/tree/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/res/rml) · [Dusklight CC0 dedication](https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/LICENSE.md) · [Aurora dependency pins](https://github.com/encounter/aurora/blob/3227d76c60e1e782ca576610bce61c9e7744d8be/extern/CMakeLists.txt)

Fira Sans and Fira Sans Condensed are distributed under the SIL Open Font License. Portions of this software are copyright © 2026 The FreeType Project. All rights reserved. [Font license](FONT-LICENSE.txt) · [FreeType license](FreeType-LICENSE.txt) · [RmlUi license](RmlUi-LICENSE.txt)
