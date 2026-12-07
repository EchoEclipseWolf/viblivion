# F11 settings

F11 opens and closes the panel. Escape and controller B return to the previous screen. Click a switch to toggle it. Select a numeric row to show its decrease and increase buttons. Arrow keys and the D-pad move between rows and change values. Tab or either shoulder button switches pages.

Video rows show each change immediately. The game applies pending graphics changes together two seconds after the last adjustment, or when you leave Video. Volume changes take effect as you adjust them.

The document in `menu.rml` and the styles in `menu.rcss` are rendered by RmlUi into the game's Vulkan back buffer. The build embeds the document, styles, text fonts and icon font in the executable. The first build downloads the pinned RmlUi and FreeType sources through CMake.

## Adding an item

`SettingsMenu::SetTab` assembles a list of `settingsui::Item` bindings. Append a row before the call to `Populate`. Give it a label, a switch or stepper, a getter, a change callback, an optional availability predicate, and a section. For a shared row the callbacks use the same controller or setting as the stock page. For a panel-only row they can call any existing port feature directly. The view calls the getter while open. Each setting owner controls persistence.

```cpp
// Example binding for an existing boolean feature.
items.push_back({"Feature name", false,
    [] { return feature.IsEnabled() ? "On" : "Off"; },
    [](int) { feature.SetEnabled(!feature.IsEnabled()); },
    {}, "Display"});
```

## Mod browser

Dusklight builds its mod browser in C++. Its list entry combines an icon, title, author, version, status and two lines of description. Selecting an entry builds a separate detail pane with an action bar, metadata and panels supplied by the selected mod. The action builder changes the available operations with the package state and omits reload for an in-place native library. Logs open with a package ID filter. The stylesheet allocates 360dp to the list at desktop size. [Window implementation](https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/ui/mods_window.cpp) and [mod stylesheet](https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/res/rml/mods.rcss)

Our **Mods** tab uses the same RmlUi fork and Material Symbols for the action icons. The left pane browses locally installed packages. Each detail pane displays the selected package's registered switches and numeric controls. Click either side of a number to decrease or increase it. With a controller, use up/down to select a card, right or A to enter its toolbar, and left/right to choose an action. Down reaches the options, where left/right adjusts a value. Press B to return to the selected card, then use up/down to choose another mod. From logs or an open editor, B first returns to the mod's controls. From the list, B closes the menu. The left shoulder from Video goes directly to Mods.

The player can queue a reload or enable/disable choice and keep editing until F11 closes. The host reloads the binary of a declaration-only native modifier or the source of a built-in Luau package. Native frameworks and event subscribers keep their loaded code for the session and change activation at the next launch. Online discovery is a separate Dusklight feature. [Host and author guide](../../../sdk/native/README.md)

## Sources

The layout and theme are adapted from Dusklight. The CMake project pins the RmlUi fork used in its Aurora renderer. [Dusklight settings resources](https://github.com/TwilitRealm/dusklight/tree/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/res/rml) · [Dusklight CC0 dedication](https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/LICENSE.md) · [Aurora dependency pins](https://github.com/encounter/aurora/blob/3227d76c60e1e782ca576610bce61c9e7744d8be/extern/CMakeLists.txt)

Fira Sans and Fira Sans Condensed are distributed under the SIL Open Font License. Portions of this software are copyright © 2026 The FreeType Project. All rights reserved. [Font license](FONT-LICENSE.txt) · [FreeType license](FreeType-LICENSE.txt) · [RmlUi license](RmlUi-LICENSE.txt)

The Material Symbols Rounded font and glyphs used for the example package icons are copyright Google LLC and distributed under Apache 2.0. [Upstream font project](https://github.com/google/material-design-icons) and [license](MaterialSymbols-LICENSE.txt)

LodePNG decodes package icons. Its source and license notice are included in the pinned RmlUi distribution. [Decoder and license](https://github.com/encounter/RmlUi/blob/f00a0fee38391b2f927114e11bea18dc0a7dba1e/Tests/Dependencies/lodepng/lodepng.h)
