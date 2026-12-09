# AddActorValues for Luau

This Viblivion addon implements the script interface of JRoush's AddActorValues v1.0. The game registers the original OBSE opcodes and sends custom actor-value operations to the Luau package. The same package runs on the Windows, Linux and Switch builds that include the adapter.

## Install

1. Install a Viblivion build with the Luau actor-value adapter.
2. Copy this directory, including `mod.ini` and `res/`, to `native-mods/add-actor-values/` beside the executable. On Switch the full path is `sdmc:/switch/oblivion/native-mods/add-actor-values/`.
3. Install and enable the author's ESP using the usual `Data/` and `Plugins.txt` locations. Restart the game. The original ESP can be used byte-for-byte, including its compiled scripts. This setup requires only the Luau package and the new game executable for AAV. If the Windows x86 guest experiment is configured, clear `VIBLIVION_OBSE_GUEST_DLL` before starting the game.

The message `loaded AddActorValues Luau command adapter at 4000` in `obse.log` confirms registration. The package stores modifiers in its own per-save record. When resaving with the addon active, the game retains any original DLL record block separately. Importing historical DLL values into live Luau state is outside the current implementation.

## Script behavior

The bridge exposes the original C commands for numeric actor values and F commands for token forms. A scripted token can call back into an ESP function to calculate a base value from the live actor. The port also routes custom numeric actor-value conditions and resolves dynamic token IDs against the loaded plugin. See `res/main.luau` for modifier rules and `res/storage.luau` for save data.

The bundled example's ten-second spell applies 100 to the maximum modifier by numeric code and removes the bonus through its static token. Its ESP script computes the baseline from Alchemy, Security, and Armorer. The project's game regression checks both of the ESP's own printed values, reloads an active save in a fresh process, and checks the dynamic test token. Full Construction Set, UI, and OBME integration are outside this addon.

## Verification

In the full Windows and Ubuntu x86_64 games, the original example ESP printed 140 while the spell was active and 40 when it expired. The player's three skills summed to 40. A fresh process loaded the active save and returned 140 for the static value and 20 for an independent dynamic token. The tested ESP's SHA-256 was `b1809336335fceade12d386dbaeec38d96912d038d38a444044dda8f8e1160e5`. The test is in `toolchain/obse-compat/test_game.py` under `--luau --example`.

The Switch game builds as an AArch64 NRO. The addon regression passed under emulated Horizon in Suyu using the game's Luau libraries. Both full-game runs reached OBSE startup. Ryujinx failed to create the Vulkan device. The Suyu host exited before gameplay. Running the spell and reloading its save inside the Switch game remain open checks.
