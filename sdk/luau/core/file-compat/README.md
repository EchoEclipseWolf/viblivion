# File compatibility

Ship this startup package as `native-mods/file-compat` alongside the 64-bit game. It supplies the Oblivion and OblivionSE master aliases, matches baked MergedLOD models to their original slots and placements, and reports compiler diagnostic support for CSE. It has no ESP, command range or save data. Removing it disables those rules.

A numeric `assetSlot` in the range 1 through 254 selects a baked slot. The `model` callback receives the source filename, world, cell, model, placement count, position, rotation and scale. Return `{acceptModel = true}` to use the placement. The engine retains responsibility for looking up the live form and loading the model.
