# MenuQue for Viblivion

This package implements a selection of Kyoma's MenuQue v16b script commands for portable Viblivion builds. Compiled ESPs use their original OBSE opcode numbers. The package resolves paths and argument conventions in Luau. It uses the shared tile, trait and event functions. Extended skill levels use the actor-value provider through a callback. Install AddActorValues for those skills.

## Install

1. Use a Viblivion build that supports declared Luau commands and ESP readers. Copy this folder to `native-mods/menuque/` beside the executable. Keep `mod.ini` and the complete `res/` directory together. On Switch the folder is `sdmc:/switch/oblivion/native-mods/menuque/`.
2. For Maskar's LINK 1.4, install the author's `LINK.esp`, `LINK.bsa`, `LINK.ini`, and `LINK.cfg` in `Data/`. Enable `LINK.esp` in `Plugins.txt` and restart the game. The archive contains the menu layouts, templates, and textures used by the ESP.
3. Load a game and open Options. LINK relabels the Downloads button **Mods**. Clicking it requests a list of installed mods. LINK supplies its own configuration, so selecting its entry should open the list of settings defined by `LINK.cfg`.

## Script interface

| Command | Behavior |
| --- | --- |
| `tile_GetFloat`, `tile_GetString`, `tile_HasTrait` | Read a trait or check whether it exists. A missing or incompatible trait reads as zero or an empty string. |
| `tile_SetFloat`, `tile_SetString` | Write a number or string to an existing trait. Supply `canCreate` to create a trait. A string setter takes `path/to/trait\|text` in an ESP or `path/to/trait@text` in the console. |
| `tile_FadeFloat` | Animate an existing numeric trait with the engine's UI timer. Positive seconds start a fade, zero cancels it, and negative seconds force a restart. The current adapter accepts the default timer flags (zero). LINK uses this to bring the **Mods** button text from alpha 0 to 255 in 0.25 seconds. |
| `tile_GetName`, `tile_GetInfo`, `tile_GetVar` | Return the selected tile's name, menu-relative path, child count, v16b sibling result, or live numeric handle. A handle can serve as the root of another tile command. |
| `GetMousePos`, `GetMouseImage` | Read the live UI cursor. Position mode 0 returns a fraction, 1 returns display pixels, and 2 returns XML screen units. The v16b binary defaults to pixels when the mode is omitted. LINK relies on this behavior while dragging sliders. |
| `InsertXML` (`mqInsertXML`) | Insert a prefab from `Data/Menus/Prefabs/` or inline XML into a live menu. Separate the XML filename or markup from the component path with a pipe. The command returns 1 on success. Horse Gameplay Overhaul uses this to add the saddlebag icon and three text elements to the inventory. |
| `ShowGenericMenu`, `InsertXMLTemplate` | Open a generic menu XML from `Data/Menus/Generic/` and insert instances of a template into its live tile tree. A successful open returns 1. Insertion returns the new tile's handle. LINK uses the path, template, and instance name to build rows dynamically. |
| `SetMenuEventHandler`, `RemoveMenuEventHandler`, `GetMenuEventType` | Register or remove ESP callbacks and identify the active event. `OnOpen` and `OnClose` receive the menu ID. `OnClick` and `OnMouseover` also receive a tile path or name and the tile ID. Callbacks run after input processing, with their event arguments captured when the menu changes. Session registrations survive loading another save. A visibility callback can use `GetActiveMenuRef` to identify the original menu’s source even after it closes. |
| `mqGetCurrentQuests`, `mqGetActiveQuestTargets` | Return OBSE arrays built from the player's live quest log and active targets. |
| `mqGetCompletedQuests`, `mqGetActiveQuest`, `mqSetActiveQuest`, `mqGetQuestCompleted`, `mqUncompleteQuest` | Call the corresponding game or OBSE quest command at its original MenuQue opcode. |
| `mqGetSelectedClass`, `mqGetHighlightedClass`, `mqGetEnchMenuBaseItem`, `mqGetMapMarkers` | Query the class and enchanting menus or enumerate map markers through the corresponding OBSE command. |
| `GetSkillForm` | Return the skill record for a built-in or registered skill code, or zero for an unknown code. |
| `GetSkillCode`, `GetSkillUseIncrementF`, `GetRequiredSkillExpF` | Resolve a skill token to its numeric code, read its two authored action increments, or get the XP needed at the player's current base level. |
| `TriggerPlayerSkillUseF`, `GetPlayerSkillUseF` | Grant XP for an action or read accumulated progress. The portable package saves extended skill XP using the token's defining plugin and local form ID. |
| `SetTrainerSkillC` | Assign a built-in or loaded extended skill to a trainer using its numeric code. |

Addresses may start at an open menu's numeric ID, the strings root (1), or the active tile (2). For example, `tile_GetFloat "background\#1\width" 1001` reads the first child in XML order. Use `#-1` to select the last child, or `row#2` for the second child named `row`. An unqualified duplicate name uses the engine's child-list order. These rules matter for menus containing repeated templates.

`tile_GetInfo` preserves a v16b discrepancy. On a parent with three children named `a`, `b`, and `a`, and a parent named `list`, the original sibling modes Â±1 return 0 and Â±2 return 3 for every child. The nonzero modes scan the parent's children after losing the selected child's identity. Mode 0 on an existing tile reports its child count.

The package saves skill XP per character. LINK supplies its own ESP logic and settings files. The optional ConScribe integration for settings export/import belongs to that separate addon. Horse Gameplay Overhaul 1.03 uses an extended SKIL record linked to a flagged MISC actor-value token. The game loads its name, icon, governing attribute, specialization, and both action increments from the released forms. It assigns a compact code in MenuQue's range 96 through 254. The AAV package supplies the level and modifiers, and MenuQue supplies the saved XP. Extended skills appear alongside the built-in skills on the Skills page. Extra-font loading and arbitrary MenuQue binary hooks are outside this port.

## Verification

The `luau_menuque` CTest loads this package in the game's Luau runtime and checks command results, including the shipped cursor units and sibling behavior. The native fade uses `Tile::AddFadeControl`, so the game updates it across UI frames. The focused test exercises the Luau decision for LINK's exact fade arguments. The combined game regression in `toolchain/obse-compat/test_menuque.py` runs on Windows and Linux with the released LINK and AddActorValues ESPs. It opens Options → Mods, reads and sorts the live mod list, opens LINK’s settings, and checks the title and all eight rows from the released configuration. The same run casts the AddActorValues example spell and verifies its value across save and reload. Switch validation covers the packaged Luau commands under emulation. Full-game menu interaction on Switch remains unverified.
