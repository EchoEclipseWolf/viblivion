# Oblivion Magic Extender for Viblivion

This Luau port of JRoush's Oblivion Magic Extender v1 implements the record and script features used by Av Latta Magicka 1.26.2. The package decodes the original ESM and ESP records during form loading. It registers as `OBME` and handles the script commands at their original opcode numbers.

Extended Dispel runs in `res/dispel.luau` on the shared `OnMagicEffect` hook. Its targeting flags, item grouping, cost allocation, and partial duration or magnitude changes are package code. `res/handler.luau` maps effect codes and flags to handlers. `res/effect-properties.luau` supplies script selection, actor-value routing and summon groups through `OnResolveMagicEffect`. The package requires `viblivion.actions@1.3`.

OBME 0.5 declares its OBSE identity, twelve command signatures and ESP reader in `mod.ini`. During form loading, `res/esp-records.luau` decodes OBME headers, custom effect codes, reference types and effect-item overrides. The engine applies the decoded setting and item fields. The command handlers in `res/main.luau` read and edit those fields at runtime. Use the matching executable and package together.

## Install Av Latta Magicka

1. Use the archive for your platform with an existing Viblivion installation. On Windows, extract into the game folder containing `Data/Oblivion.esm` and run the included `Oblivion64.exe`. On Switch, extract to the SD card root. The archive places the matching `Oblivion.nro`, `Data/`, and `native-mods/` under `switch/oblivion/`.
2. Enable `Av Latta Magicka.esm` after `Oblivion.esm`, then enable `Av Latta Magicka.esp` among your ESPs. For the optional **Rebalance Complete** changes, enable `Av Latta Magicka - Rebalance Complete.esp` after the main ESP. Merge these entries into your active plugin list.
3. Keep `Av Latta Magicka.bsa` beside the ESM and ESP in `Data/`. The archive includes the original INI, LINK configuration, and Custom Animation Framework configuration at their expected paths. It includes the Luau packages `obme`, `add-actor-values`, and `menuque`. Keep one copy of each under `native-mods/`. The separate `file-compat` package supplies alternate master names, baked asset metadata and editor diagnostics.
4. With LINK installed and `LINK.esp` enabled, open **Options → Mods → Av Latta Magicka**. Its first setting is **Total Magicka**. The console expression `GetPluginVersion "OBME"` checks whether the game loaded the provider.

## Use OBME in another ESP

Keep the ESP's master dependencies and OBME effect codes as authored. The loader supports OBME v1 MGEF definitions, extended effect lists, and per-effect overrides for scripts, names, schools, icons, visuals, hostility, resistance, and base cost. Form references and custom actor-value tokens are resolved against the plugin's masters. An ESP using AddActorValues tokens also needs the Luau AddActorValues package.

| Supported commands | Purpose |
| --- | --- |
| `GetMagicEffectHandlerC`, `SetMagicEffectHandlerC` | Read or change a magic effect's handler. |
| `GetMagicEffectHostilityC`, `SetMagicEffectHostilityC` | Read or change a setting's neutral, hostile, or beneficial disposition. |
| `SetMagicEffectHandlerRefParamC`, `SetMagicEffectHandlerIntParamC` | Set the script for SEFF, summoned form for SMAC or SMBO, default actor value for MDAV, or dispel flags and eligible item types for DSPL. |
| `GetNthEIBaseCost` | Read the base cost of an individual effect with its authored override. |
| `GetNthEIIconPath`, `SetNthEIIconPath` | Read or set an effect's icon. |
| `GetNthEIVFXCode`, `SetNthEIVFXCode`, `ClearNthEIVFXCode` | Read, set, or clear an effect's visual override. |

Other OBME APIs, including runtime creation of new magic-effect definitions with `CreateMgef`, require additional porting. The original Construction Set extension and conversion of legacy OBME saves are outside this package's scope.

## Verification

The Windows regression in `toolchain/obse-compat/test_av_latta.py` runs the released scripts and forms in a disposable installation. It checks Av Latta's installation function, Longstride's two base-cost overrides, Charm's scripted handler, a 40-point Petrification Resistance cast, partial Dispel, and persistence and removal of the 100-point immunity ability after a restart. Pass `--hooks` to check command registration, ESP reader isolation, all three magic-effect phases, a later veto, vanilla Dispel with OBME disabled and recovery from a blocked co-save write. Pass `--link` to check Av Latta's 72 settings in LINK.
