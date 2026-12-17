# Native mods for Viblivion

The desktop host loads locally installed native packages on the first game frame. Each package lives in its own directory under `native-mods` beside the **running game executable**. Restart the game to change the package set. These libraries run inside the game process with its permissions.

## Try the framework and journal

From the repository root, build the examples with a compiler targeting the same platform and architecture as the game.

```sh
cmake -S sdk/native/examples -B build/native-examples
cmake --build build/native-examples --config Release
cmake --install build/native-examples --config Release --prefix <staging-directory>
```

Copy the generated `native-mods/framework` and `native-mods/journal` directories beside the game executable under `native-mods`. Load a save and check `obse.log` for the two activation lines followed by the journal's world-entry message. The framework counts world entries and resolves the player's form. The journal imports the world service, calls whichever compatible framework supplies it, and logs observed health changes. The example projects link independently and share only their public headers.

## NPC Atlas

[NPC Atlas](examples/npc-atlas/README.md) is an optional native package with a local Three.js map, process-list search and live character details. Build the examples with `-DVIB_NPC_ATLAS=ON` to include it. Its LAN listener, HTTP routes, web files, category rules and entrance search all belong to the package.

| Native API | Contract |
| --- | --- |
| [`viblivion.actor-details@1.1`](include/viblivion_actor_details.h) | Preserves the 1.0 prefix. Read a profile with class, AIDT service flags, guard, essential and death state, and the saved parent cell of detached references. A separate call copies 21 current skills. |
| [`viblivion.geography@1.1`](include/viblivion_geography.h) | Preserves the 1.0 prefix for cells, worldspace parents, map bounds, map DDS data and linked door targets. In main-thread callbacks, `actor_pose` reads one actor's location, heading and cell north rotation. ID zero selects the player. |
| [`VibCallbacks.on_suspend`](include/viblivion_mod.h) | Optional trailing callback when a native package that received frames is disabled live or the world becomes unavailable. Stop outstanding work without querying game state. Resume from the next frame and also release resources on unload. Check the supplied callback size before writing the new field. |

## Script Activity and Actor Inspector

Script Activity and Actor Inspector ship as portable Luau packages. Copy either folder from [the Luau examples](../luau/examples) into the game’s `native-mods` directory. Start the game and load a save. Both displays start hidden and run over the live game without taking focus. Each package can be reloaded from F11.

| Default chord | Action |
| --- | --- |
| F10 | Show or hide Script Activity |
| Ctrl+F10 | Switch between self time and calls per second while the profiler is visible |
| Shift+F10 | Advance ten rows and wrap to the first page |
| Alt+F10 | Show or hide Actor Inspector independently |

In **F11 → Mods**, choose a package, activate the binding row, and press the new key with any combination of Ctrl, Alt and Shift. Esc cancels and Backspace unbinds. F11 is reserved. The browser checks for duplicate mod chords. Close F11 to apply and persist changes to `native-mods/preferences.ini`. The shortcuts observe the game's input, so choose a chord that suits your gameplay bindings.

**Script Activity** collects a completed window of approximately one second. Each bar is proportional to the top result across all pages. Calls count completed invocations of the game script runner, grouped by script form, including scripts from loaded plugins. Luau frame and event callbacks group by package. **Include C++ mod callbacks** adds native frame and event callbacks, when native packages are installed. Self time in ms/s is wall time inside the invocation with nested measured invocations subtracted, divided by the actual window duration. A call crossing a sample boundary belongs to its completion window. Ranking covers the entire sample before selecting a page. A script disappears when it has zero completions in the next window. [Profiler source](../luau/examples/script-activity)

**Actor Inspector** queries NPCs and creatures in attached cells and projects the top of each actor's scaled bound through the game camera. Labels show name, level, current health, magicka and fatigue, and the type and editor ID of the running AI package when available. **Show attributes** adds all eight current attributes. Labels are screen-space cards anchored in world space and can reveal actors through scenery. Only anchors inside the view are inspected. [Inspector source](../luau/examples/actor-inspector)

### Building another diagnostic mod

Declare each required service in `mod.ini`, import its versioned table at initialization, and read or submit data from `on_frame`. The game supplies measurements, actor data, input and rendering. Each package decides what to include, its order, its units and what to draw.

| Service | Contract |
| --- | --- |
| [`viblivion.activity@1.0`](include/viblivion_activity.h) | Call `sample` each frame while interested. All readers share the last completed snapshot. A zero duration signals warmup. The row pointer is borrowed for the callback. Copy rows for sorting, and use `sequence` to detect changes. Recording stops after a frame with zero readers. |
| [`viblivion.actor-details@1.0`](include/viblivion_actor_details.h) | `anchor(id)` reads a world point for an attached actor. `inspect(id)` copies current stats and running package data. Check the return value since a reference can disappear. Combine with the shared world or process queries. |
| [`viblivion.overlay@1.0`](include/viblivion_overlay.h) | `project` returns normalized coordinates from the top left, rejecting offscreen points. Submit each visible panel once per frame using a stable package-local ID. Use top-left or above-point alignment, a title, caption and up to 32 label/value rows. A fraction from 0 to 1 draws a bar. A negative fraction omits it. RmlUi copies and escapes text, retaining layout across frames. Limits are 192 bytes per string and 2,048 panel submissions per frame. |
| [`viblivion.navigation@1.0`](include/viblivion_navigation.h) | List attached cells and read their live path points, directed edges and linked references. Native indices are zero-based. The snapshot is borrowed for the current frame and shared across callers. |
| [`viblivion.navigation-edit@1.0`](include/viblivion_navigation.h) | Change an actual connection between attached endpoints. A successful edit is visible in the next frame's snapshot. |
| [`viblivion.world-draw@1.0`](include/viblivion_world_draw.h) | Begin a group with a package-local key and a revision. On a cache miss, append colored vertices in line pairs or triangle triples and call `finish`. Groups expire when omitted and are released on world unload or owner reload. |
| [`viblivion.shortcuts@1.0`](include/viblivion_overlay.h) | `add` registers an F11 row with a stable option key, display label and initial DIK scan code combined with modifier flags. `pressed` observes a press edge for the exact chord during a frame callback. |
| [`viblivion.shortcuts@1.1`](include/viblivion_overlay.h) | `VibShortcutService11` retains the 1.0 prefix and adds `held` and `label` for sustained input and prompts matching the current binding. |
| [`viblivion.world-map@1.2`](include/viblivion_world_map.h) | Read player position, elapsed time, pause state, controller input and focused map ID with `frame`. Submit a polyline with `draw` each frame. Up to four layers share 131,072 points. Version 1.1 adds journal controls via `playback`. Version 1.2 adds `snapshot` for location and quest icons, `travel_serial` for relocations and `replay` for temporary historical icons and an arrival effect. See [Hero's Path](../../docs/heros-path.md). |

## Try the live gameplay examples

The same build and install commands stage two standalone packages. Copy `native-mods/spell-discount` and `native-mods/strength-capacity` from the staging directory into the game's `native-mods` directory. Start the game and open **F11 → Mods**. Spell Magicka Discount defaults to a 50% player spell discount and the Luau example defaults to 10× the player's Strength contribution to carry capacity. Select a package and use left/right or the onscreen minus and plus buttons to adjust its option. Close F11 to apply all pending changes together. You can do this with the stock spellbook or inventory open to see its numbers change.

The Luau discount registers an ordinary package setting and changes the running cost inside a callback. The Luau carry example changes the Strength contribution through the ordered carry-capacity calculation. Existing declaration-based packages remain compatible. [Luau discount](../luau/examples/spell-discount/res/main.luau) · [Luau carry multiplier](../luau/examples/strength-capacity/res/main.luau)

## Ordered gameplay callbacks

Declare `requires_service = viblivion.actions@1.0`. A C++ package imports the service and registers a function and its own context with `subscribe`. A Luau package registers a function with `require("viblivion.actions").on` at startup. The host allows one subscription per hook per package. Main-thread dispatch follows the activation order shown in F11, with dependencies first. An edit from one package becomes the input to the next. If a callback fails or returns an invalid edit, the host logs the error and discards the edit. `OnResolveMagicEffect` stays subscribed for future queries. The host disables any other failed subscription. [Public ABI](include/viblivion_actions.h)

| Hook family | Editable inputs and commit point |
| --- | --- |
| `OnSpellCostCalculation` | Changes `amount` for the actor and spell being priced. Casting checks and game menus use the effective cost. Treat this callback as a calculation that can run repeatedly. |
| `BeforeCast`, `OnCast`, `AfterCast` | Before and On can veto release or edit the magicka charge. The release check and debit use the same accepted charge. After runs after the effects are released and the cast debit is applied. Projectile impacts can occur later. Immediate effects that bypass a magicka debit, such as worn enchantments, still expose their cast context. |
| `BeforeDamage`, `OnDamage`, `AfterDamage` | Edit the positive incoming health damage or veto the write. The integer actor-value paths quantize to an integer at commit. After exposes the sampled health before and after the write and runs before the lethal-health check. Healing and base-stat assignments have separate game semantics. |
| `BeforeDeath`, `OnDeath`, `AfterDeath` | Veto a fresh kill and return the desired surviving health, with a minimum of 1. This includes the console `kill` and `killall` paths. Essential knockdown follows its original path. After runs when the game completes the death transition, which can be later than the lethal hit. Loading an existing corpse is separate from a new kill. |
| `BeforeConsume`, `OnConsume`, `AfterConsume` | Veto eating or drinking, or change `amount`, the magnitude multiplier for that use, initially 1. The nested player alchemy path shares a single consumption. |
| `BeforePickup`, `OnPickup`, `AfterPickup` | Veto a ground pickup, individual loot transfer, barter purchase or sale, or an item entry in Take All. An individual inventory or barter transaction also accepts `count` from 1 through the original request. World references and Take All entries move as whole stacks. A vetoed vendor transaction never reaches payment. |

The context exposes runtime IDs for the action owner (`selfId`), source, target, item, spell and effect where available. An unknown ID is zero. A cast also supplies spell type, associated skill index and value, caster magicka and delivery flags. Aimed projectiles can have no known target at release. For damage and death the owner is the victim and the source is the attacker. For pickups the owner is the recipient, including the merchant on a sale. Pickup origin codes are defined in the ABI. After hooks observe committed results. A veto is sticky within its phase and prevents later phases. The host suppresses recursive dispatch of the same hook while allowing other hooks to run.

Packages declaring `live = modifiers` can register callbacks and settings. The package toggle changes active modifiers immediately. Ordinary numeric edits commit on close. These packages retain their VM or DLL while their callbacks are callable. Reload uses a replacement instance and restores the previous one if initialization fails. A modifier that only submits scale declarations still releases its code after registration.

### Editable calculations and transactions

Declare `requires_service = viblivion.actions@1.1` for these hooks. Calculations receive the vanilla input in `base_amount` and the running value in `result->amount`. Keep calculations free of side effects because game menus and gameplay can ask for the same value several times.

| Hook | What the game consumes |
| --- | --- |
| `OnCarryCapacityCalculation` | Strength’s contribution to an actor’s capacity, in weight units. `skill` identifies Strength and `skill_value` gives the effective Strength. Feather and Burden are applied separately. |
| `OnSkillUseGain` | Positive skill-use XP about to be added to the player’s progress. The skill ID and current base skill are supplied. Returning zero suppresses this award. Direct skill-level assignments bypass skill use. |
| `OnFatigueRecovery` | Natural fatigue recovered per second for the actor. The game multiplies by elapsed time after callbacks. The actor value and input are Endurance. |
| `BeforeEffect`, `OnEffect`, `AfterEffect` | One effect on one recipient. Before may veto or edit magnitude and duration in seconds. On sees the result after vanilla defenses and effectiveness and may edit or veto it. After reports applied, canceled, reflected, absorbed, resisted or rejected. A reflected application on the caster gets its own target context. The engine still honors intrinsic effect flags such as no duration and the lifetime rules for abilities and worn enchantments. |
| `BeforeEquip`, `OnEquip`, `AfterEquip` and unequip equivalents | A wearable item, actor and count. Before and On can veto the normal transaction. After reports the committed stack. An uninstanced item can acquire its stack ID only when equipped. A compulsory inventory removal reaching the worn-stack removal path can produce an After notification. Save reconstruction skips these transactions. |
| `OnBarterPriceCalculation` | Gold per unit for a purchase or sale. Self is the player, target is the merchant and origin indicates buy or sell. The game rounds down to whole gold, snapshots the unit quote for confirmation and multiplies by the accepted quantity during payment. |

### Magic effect applications in actions@1.2

Luau accepts `BeforeMagicEffect`, `OnMagicEffect` and `AfterMagicEffect` as aliases for the three effect hooks. Either spelling registers on the same ordered list. The callback's `kind` uses the spelling the package registered. Before runs once per incoming effect and recipient. On runs after resistance and target checks. After reports the outcome, including a veto from either phase.

`event.effect` describes the incoming effect. It includes the effect and spell IDs, spell and enchantment types, setting flags, associated item and package metadata, hostility (1 neutral, 2 hostile, 4 beneficial), base cost, and support for duration and magnitude. Use `event.amount` and `event.duration` for the running values edited by earlier subscribers. Call `event.activeEffects()` to inspect the current recipient's effects. The returned rows include elapsed seconds and whether the source is worn. Their one-based indices are handles for that phase. `event.effectCost(baseCost, area, seconds, magnitude, ranged)` uses the game's formula. `event.floatSetting(name)` reads a floating-point game setting. These methods expire when the callback returns.

On may return `edits`, an array of up to one entry per active effect. Each entry specifies `handle` and `kind` (`"remove"`, `"duration"` or `"magnitude"`). Duration and magnitude edits also supply a nonnegative `value`. Duration is total lifetime in seconds. Magnitude edits preserve the sign of a current modifier. The host validates each batch and applies accepted edits in subscription order once the application succeeds. A later veto discards all pending edits. Returning `handled = true` replaces the incoming effect's gameplay with an immediate application and retains its standard impact presentation. Later subscribers see `handled` and After reports `outcome`. Returning nil allows ordinary processing.

### Magic effect properties in actions@1.3

`OnResolveMagicEffect` lets a package supply a property when the game needs it, including during effect construction and save loading. Return `{value = integer}` to override `event.value`, or return nil to pass it on. Subscribers run in activation order. The event includes the property name, effect and spell IDs, spell type, target ID, player flag, setting flags, and raw extension fields (`extended`, `metadata`, `associatedItem`, `itemActorValue`, and optional `itemScriptId`). An unavailable spell type or item actor value is `0xffffffff`. A missing target ID is zero. During the callback, `event.globalValue(formId)` reads a GLOB's current value and returns nil for other form types or an unknown ID.

| Property | Accepted value and use |
| --- | --- |
| `beneficial` | Beneficial classification (0 or 1) for definitions without authored overrides. |
| `factory` | Native effect code, or primitive selector -1 for a base active effect, -2 for a value modifier, -3 for a creature summon, or -4 for a bound item. The incoming effect keeps its own data. |
| `scriptId`, `actorValue` | Runtime script form ID or actor-value index/token. |
| `modifierPart` | -1 for the normal modifier path, 0 for maximum, 1 for offset, 2 for damage, or 3 for base. The effect retains this decision for subsequent ticks, edits, expiration, and save/load. |
| `limitGroup`, `limit` | Group ID and signed count for an existing effect cap. The player summon cap compares members of the same group and removes the oldest excess summon. A count of `0xffffffff` disables that cap. |


A stack ID is an opaque session identifier. Capture its health, remaining charge, poison form ID, count, worn side and forced flag from the event. Zero denotes no instance ID. Read the final context in After callbacks. [Action ABI](include/viblivion_actions.h)

### Activations and messages in actions@1.4

`VIB_AFTER_ACTIVATE` observes the default action after the base form returns success. The activator is `self_id`, the placed reference is `target_id`, and its base is `item_id` with signature `record_type`. A scripted delegation to the default action reports once.

`VIB_ON_MESSAGE` filters HUD text from `Interface::ShowText` and `Interface::ShowNotify` after OBSE suppression. Check `is_notice` for notices versus subtitles. A tagged call can include a setting key, source reference ID, item ID and string argument. Untagged calls supply null strings and zero IDs. The current text, requested duration and cancellation flag are in the result. Set `text` to a replacement of up to 2,048 bytes that remains valid until the next callback, or set `cancel` to suppress the message. The host copies each accepted replacement before dispatching the next callback.

### Loaded records and reversible edits

Declare `requires_service = viblivion.records@1.0`. On the game thread, `list` enumerates sorted runtime form IDs by four-character type and `read` returns the effective values of supported fields. Use `set` or `clear` with a runtime form ID and a field. Weight accepts fractional units, gold value and spell base cost accept whole numbers, and weapon damage accepts a 16-bit unsigned integer. The returned field mask identifies which values the form supports. Resolve plugin-local IDs with the loaded plugin name before storing an edit. [Record ABI](include/viblivion_records.h)

Edits are absolute and owned by the package. The last enabled package in activation order wins independently for each field. Clearing the edit, disabling a live modifier or reloading it reveals the next layer or the current winning ESM/ESP value. The host publishes edits after activation, on F11 apply and at a frame boundary for changes made during play. A read before publication sees the last published state. The game serializes the underlying data. Runtime-created FF forms are outside this API. Enumerating a record type scans the loaded form table, so keep the IDs for repeated access. [Native and Luau regression](../../toolchain/tests/native-mods/editable.cpp)

## Registering world effects

Native packages can register handlers for the same named effect slots as Luau packages. Import `viblivion.effects@1.0` for registration, queries and priority changes, and `viblivion.scene-particles@1.0` for billboard submissions and world collision segments. Each registration uses the package's host context. A successful callback returns nonzero. The host owns submitted geometry. [C ABI](include/viblivion_effects.h) · [Composition rules and runnable examples](../luau/README.md#world-space-weather-and-effect-handlers)

The optional `VibSceneParticlesService11` preserves the 1.0 prefix and adds `blizzard(owner, settings)`. Call it once during each engine `weather.snow` callback to request the shared GPU snow field. The native `particles` field is the actual count, up to 200,000. A zero return means the request was declined and the caller can submit ordinary sprites instead. Skipping the call, losing the slot, switching weather or unloading the package retires the field. The host owns GPU resources and supplies the current weather, world, player position and view.

During an engine weather callback, `VibEffectsService11::wind(owner, &out)` from `viblivion.effects@1.1` reads the current world-space downwind vector. Its length is the blended weather strength (0–1). Calm weather returns success with a zero vector. The query returns zero outside a weather callback, including package-defined effect slots. The 1.0 service and frame layout remain compatible.

## Supplying game assets

Put files below your package's `assets/` directory using their paths relative to Oblivion's Data directory. For example, `native-mods/my-icons/assets/textures/menus/icons/clutter/IconGold.dds` supplies the gold icon at the standard menu resolution. Oblivion can also request icons from `menus50` or `menus80` depending on display size. Supply those variants when applicable.

C++ and Luau packages can include this directory alongside their code. For a standalone art pack, use a `mod.ini` like this one.

```ini
id = example.gold-icons
version = 1.0
name = Gold Icons
type = assets
```

**F11 → Mods → Asset priority** defaults to **Prefer F11 mods**. **Prefer game assets** tries the normal loose-file and archive lookup first and uses a package on a miss. Among eligible packages, the alphabetically first manifest ID wins each path. An ESP chooses the path through its winning record. The global preference persists across saves.

The index accepts named reads under `textures`, `meshes`, `sound`, `music`, `menus`, `trees`, `fonts` and `distantlod`. It matches ASCII case and either slash direction. Place regular files directly in the package tree. Symlinks and junctions are skipped, and the game's narrow file API limits the physical path to 259 bytes.

For art packs, choose **Reload** to rescan files after editing, or **Disable now** to remove its files from future lookups immediately. Reload and the refresh of already displayed assets run on close.

The Windows x64 game updates these resources in the current session.

| Asset | What happens after closing F11 |
| --- | --- |
| File-backed 2D texture | Visible inventory icons and scene textures reread the selected file. |
| Placed static or miscellaneous object NIF | Attached references in the current cells release their shared model and reacquire it. A reference keeps its form ID. A model still held by another kind of owner can stay cached. |
| Buffered WAV effect | Active handles acquire the replacement PCM buffer. Playing effects resume at the same relative position with their current playback settings. If the replacement fails to load, the current effect can finish. Future plays use the new selection. |
| Inventory, Magic, Stats, main HUD or info HUD XML | The game rebuilds the loaded tree when its root XML or a prefab it read changes. It retains visibility, depth and a named focus target when that target still exists. A missing include or mismatched root class leaves the old tree in place. |

| Equipped NPC/player body-part NIF | The biped releases affected slots and rebuilds them from the existing inventory, including first- and third-person player equipment. |
| Streamed soundtrack or buffered MP3 voice | Existing music tracks can be overridden under assets/music. A track resumes near the same relative byte position. A playing voice keeps its sound handle and maps its PCM cursor to the replacement duration. |
| Active container or dialogue menu | Changed literal layout, color and font values can apply to the same named tiles. The game keeps the current interaction and selection. A changed tree structure is picked up on the next open. |

Standing non-player actors can reacquire their skeleton and keyframes from its folder through the engine's reference queue. Player rigs, mounted actors, combatants, ragdolls and active interactions keep their current rig through their normal engine lifetime. Assets that are still held by another owner can remain cached. Assets bundled with code follow that package's activation lifetime. Event-driven packages can opt into immediate suspension as described below.

## Giving a package its own options

The browser reads optional `name`, `author` and `description` fields from `mod.ini`. Place an optional `icon.png` beside the manifest. The browser accepts PNGs up to 512 pixels per side and 1 MiB. A package without artwork uses the puzzle glyph.

Import `viblivion.settings@1.0` and register each switch or stepped number during initialization. A switch has range 0 to 1, step 1 and an empty suffix. Use a stable per-package key for persistence. Call `get` with your host context on the game thread to read the committed value. The native combat journal registers a switch for health-damage logging and reads it when a damage event arrives. The package chooses what its setting controls. [Settings service](include/viblivion_settings.h) and [native example](examples/journal/journal.cpp)

For mod-owned state, import `VibSettingsService12` at version 1.2 and call `bind` after registering the option. Supply `vib_setting_integer` and the address of a package-lifetime `int32_t`, or provide your own accessor. Binding restores the saved value or default. The menu queries the accessor on refresh and applies edits immediately. In a frame callback, `toggle` flips a bound switch and persists it. [Actor Inspector](../luau/examples/actor-inspector/res/main.luau)


Each card's toolbar provides Reload, Disable or Enable, and Logs. Luau packages can reload their source and configuration unless they register OBSE commands or ESP readers at startup. Changes to these packages take effect on restart. A declaration-only C++ modifier may reload its binary because initialization copies its declarations and then releases the DLL. Such an initializer must finish all native work before returning and leave no background tasks, pointers or hooks into its code. Changes to a manifest or the dependency graph require a restart. A failed reload reports the error in the package log and keeps the previous working state. Ordinary native frameworks and native event handlers activate at launch. The in-game log retains the most recent 100 messages per package.

### Immediate package toggles

F11 shows **Disable now** for assets, modifiers, and native or built-in Luau packages declaring `suspend = callbacks`. **Enable now** resumes the package with its existing settings. Initialization runs once, including at startup when a suspendable package was saved as disabled. Keep initialization to registration and perform gameplay work through host callbacks. While suspended, the host omits the package from frame, event, shortcut and action dispatch, removes its record and asset layers, and releases its retained geometry. Overlay panels and activity requests expire on the next frame. Settings bindings remain available for configuration.

Use this contract for a native package whose ongoing work is entirely driven by those callbacks. It can also declare `live = framework` for coordinated DLL reload. Packages exporting services and packages used as legacy package-qualified dependencies keep their startup activation lifetime. A Luau mod that makes temporary world edits can supply a cleanup callback. [Luau lifecycle](../luau/README.md#suspending-a-package)

## Package format

A framework advertises the services it will publish in its own `mod.ini`.

```ini
id = example.world-framework
version = 1.2
provides = example.world@1.1
```

The add-on declares the service ABI it uses. Another package ID or package release can supply it.

```ini
id = example.journal
version = 1.0
requires_service = example.world@1.1
optional_service = viblivion.actors@1.0
```

Each manifest needs a stable package ID and a major.minor package version. Package IDs own configuration and co-save records. Service IDs identify shared APIs. Use lowercase ASCII letters, digits, dots, underscores and hyphens for IDs (up to 96 characters). Version components range from 0 to 65535. Blank lines and whole-line `#` comments are accepted.

Repeat `provides`, `requires_service` or `optional_service` for additional services. An import of 1.1 accepts service 1.1 or any later 1.x. One provider can export several services or several majors of the same service. Each ID and major has one provider. If multiple packages claim the same pair, the host identifies all conflicting packages in the log and rejects them before calling their initializers. A required consumer waits for a compatible active provider. A consumer with an optional import can start with a null service if a provider is missing, incompatible or fails.

The host reads these declarations before opening the modules so it can order the initializers. Required edges take priority in cycles. Optional edges are considered in consumer-ID then provider-ID order. An optional edge that would close a cycle is dropped for the session.

The host looks in that same directory for `windows-x64.dll`, `linux-x64.so`, `linux-arm64.so`, `macos-x64.dylib` or `macos-arm64.dylib` according to the running target. Windows x64 has been exercised in-game. The progress document records platform verification.

## Script runtime providers

A script package selects a service with `runtime = viblivion.luau@1.0`. This declaration creates a required, versioned dependency. A native provider for another runtime advertises `provides_runtime = <service-id>@<major>.<minor>` and publishes a `VibRuntimeService` table through the usual native initializer. The loader checks the runtime declaration and table size before calling it. Package either a script entry point or a platform native library per package.

The host calls `create` once per subject with that subject's `VibHost` and a UTF-8 resource directory valid for the call. A successful provider returns an opaque instance. It receives events in dependency order and returns zero on failure. The host releases failed instances immediately and releases surviving ones in reverse activation order on orderly shutdown. Runtime providers should retain their function tables until process exit. [Runtime ABI](include/viblivion_runtime.h), [independent provider test](../../toolchain/tests/native-mods/test_runtime.cpp) and [Luau author guide](../luau/README.md)

## Host and service contracts

- Build against [viblivion_mod.h](include/viblivion_mod.h) and export `viblivion_mod_init_v1` with C linkage. Check the ABI and structure sizes before using the host. Return nonzero when initialization succeeds. A zero return discards the package's publications and event callback and blocks its dependents.
- During initialization, use `publish` to supply the immutable function table for each declared export with its exact advertised major/minor version. The host validates all promised tables before activating the provider or exposing its callbacks. Keep each table and its function pointers valid for the session.
- Use `import_service(context, id, major, min_minor, min_bytes)` to get a declared service. The host checks the manifest, version and table size. A missing or incompatible table yields a null pointer. Both providers and consumers compile against the shared [world service header](examples/framework/world_service.h).
- Earlier ABI 1 packages can keep using `requires` and `optional` with package IDs and `find_service` with a provider and local name. These declarations keep their original package-version meaning. To make an existing framework replaceable, advertise a stable service name with `provides`, publish it under that name, and migrate its consumers to `requires_service` or `optional_service` and `import_service`. The example framework still publishes the local name `world` for older journal DLLs.
- Use host calls on the game main thread. Initialization runs in dependency order, and event callbacks run in the same order. Calls are synchronous. Keep callbacks short and keep C++ exceptions, STL types, and memory allocation ownership within the module that defines them. The host owns the host table and context for the session. It lends the event record only during the callback.
- Events cover successful save loads, new games and main-thread health damage. Damage carries the target form ID, the attacker ID when available, and the signed engine value. During an event, `lookup_form` resolves an active ESM/ESP filename plus its 24-bit local record ID and copies the current runtime ID and form type. Resolve again when loading another world or load order.
- Each package logs diagnostics through the host. The loader reports missing or incompatible requirements, duplicate IDs, cycles and failed initialization to `obse.log`. Providers use startup activation by default. Opt-in groups can replace their DLLs together through F11 as described under Reloading a native framework.

The host table grows by appending function pointers. The original ABI 1 entry point and table prefix are stable. A package using the complete current table can require `host->size >= sizeof(VibHost)`. To use an extension conditionally, check that `host->size >= offsetof(VibHost, member) + sizeof(host->member)` before reading that pointer. Include `<stddef.h>` for `offsetof`.

## Reading live actors

The host provides `viblivion.actors@1.0`. Declare it with `requires_service` if your mod needs actor data to start. The journal uses `optional_service` so it can still log the event IDs and damage on a service-aware host without actor access. A package claiming the same built-in ID and major is rejected before initialization.

Include `viblivion_actors.h` and import the table once during initialization. Pass a runtime **reference ID**, such as the target in a health-damage event. The journal uses this pattern after checking the host table size.

```c
#include "viblivion_actors.h"

static const VibActorService* actors;

static void import_actors(const VibHost* host)
{
    actors = (const VibActorService*)host->import_service(
        host->context, VIB_ACTORS_SERVICE_ID, 1, 0, sizeof(VibActorService));
}

static void VIB_MOD_CALL on_event(const VibEvent* event)
{
    VibActorSnapshot actor;
    if (event->kind == VIB_EVENT_HEALTH_DAMAGE && actors && actors->read(event->actor_id, &actor)) {
        /* actor.health is the current engine value. event->damage is the signed change. */
    }
}
```

A successful read copies the actor's base ID, parent cell ID (zero when absent), health and display name into the caller's storage. The name holds up to 127 bytes in the game's text encoding plus a NUL terminator. The copy remains yours across callbacks and loads. Query again to get current values. Runtime IDs belong to the current world and may be reused after a load.

Reads are available only during a main-thread native event callback. A missing or deleted reference, a base record ID, or a call from a worker thread or initializer returns zero and clears a supplied output. The table stays valid for the session. [Actor service header](include/viblivion_actors.h) and [journal implementation](examples/journal/journal.cpp)

## Querying active actors and nearby references

With `viblivion.world@1.1`, import [VibWorldService11](include/viblivion_world.h) for three additional operations during frame callbacks. `activate` invokes ordinary player activation, optionally checking the expected base form. `play_shader` applies a timed effect shader to a loaded model. `notify` posts a filtered HUD notice. They return zero during action dispatch. The [Area Harvest test](../../toolchain/tests/native-mods/area_harvest.cpp) exercises activation, message ordering and visual effects with the real Luau package.

Declare `requires_service=viblivion.actors@1.1` for process queries, and `requires_service=viblivion.world@1.0` for distance queries. Both work in main-thread gameplay callbacks. Set the optional `VibCallbacks::on_frame` function during initialization to run once per world-ready game frame. Check the supplied callback table size before writing an optional field when supporting older hosts.

```cpp
#include "viblivion_world.h"

// Import these in viblivion_mod_init_v1 and keep them in your package instance.
const auto* actors = static_cast<const VibActorService11*>(host->import_service(
    host->context, VIB_ACTORS_SERVICE_ID, 1, 1, sizeof(VibActorService11)));
const auto* world = static_cast<const VibWorldService*>(host->import_service(
    host->context, VIB_WORLD_SERVICE_ID, 1, 0, sizeof(VibWorldService)));

// In your frame callback, test the return value before using each view.
VibActorView view{};
VibActorQuery active{VIB_PROCESS_MIDDLE_HIGH, VIB_ACTOR_ANY, 0, 0};
if (actors->query(&active, &view)) { /* view.rows[0..count) */ }

VibNearbyQuery nearby{0, 11.0f, VIB_NEARBY_ANY, VIB_PROCESS_ANY, 0, 0};
nearby.record_type = VIB_RECORD('W','E','A','P');
if (world->nearby(&nearby, &view)) { /* placed weapons within 11 game units */ }
```

| Query | Scope |
| --- | --- |
| Active actors | The engine's NPC and creature process lists, excluding the player, disabled and deleted references. High is the most active tier. MiddleHigh includes High. Low includes all four tiers. Add an actor kind, exact base form ID or parent cell ID to narrow it. |
| Nearby references | Enabled, nondeleted references in the attached interior or exterior grid, including persistent references positioned in those exterior cells. The default center is the player. An explicit center must be present in the same snapshot. Distance is inclusive Euclidean 3D distance in Oblivion world units. The center itself is excluded. |
| Nearby filters | Combine NPC, Creature, Actor or Enemy with an optional base record signature, exact base form ID and minimum process tier. Use `VIB_PROCESS_ANY` for a search that includes ordinary objects. `Enemy` requires an actor center and checks living actors that currently target or would attack that center. |

The first nearby query of each frame scans the loaded references and refreshes their positions, types and process levels. The host reuses the index links while IDs and grid membership stay stable. Borrowed views expire each frame. The next query can reuse a process filter’s rows after verifying the entire source snapshot. Hostility is evaluated again in the new frame. A process query visits each requested tier at most once. An identical request from another mod borrows the same immutable rows. Different nearby searches use the same index. Reading the count takes constant time and visiting every match takes time proportional to the number of matches. Result order is unspecified. An empty result is successful. If the center is unavailable, the request is invalid or the per-frame cache budget is exhausted, the call fails. Each cache supports up to 4,096 distinct filtered results and a combined row budget of at least 1,048,576 per frame.

A borrowed view expires on the next frame or world change. Compare its generation with `current_generation()` before using a retained view in a later callback. Copy form IDs if you need to resolve something again later. The old actor service at 1.0 continues to support individual `read` calls.

## Reloading a native framework

Set `live=framework` in the native provider and each native consumer that uses it. Each must supply `VibCallbacks::on_unload`. Stop and join package-owned work and unregister outside callbacks before that function returns. Keep exported tables, imported pointers and allocations owned by their DLL generation. Avoid externally visible changes during initialization that cannot be undone by teardown.

After the F11 menu closes, Reload loads fresh copies in dependency order so consumers import the new provider's service tables. A successful transaction calls the retiring callbacks in reverse dependency order before releasing those libraries. If a participant fails to initialize, the host discards the candidate registrations and keeps the original group active. A legacy consumer that retains service pointers requires a restart. Changes to manifests and the dependency graph are picked up at startup. The fixture replaces a running framework, then verifies failure recovery and consumer teardown. [Framework reload regression](../../toolchain/tests/native-mods/framework_reload.py)

## Per-package configuration

Place `config.ini` beside the package's manifest. The journal example ships with this setting.

```ini
[events]
log_health_damage = true
```

Read a string with `host->get_config(host->context, "events", "log_health_damage")`. The host reads the file before initialization. Values are trimmed and stay valid for the session. A missing file or key yields a null pointer. An empty value yields an empty string. Each package supplies its own defaults and validates types. Changes take effect on the next launch.

Section names and keys follow the package ID character rules and length limit of 96. Comments occupy a whole line starting with `#`. Values can contain `=` and `#`. Each key belongs to a section. An unreadable file, a duplicate key in the same section, or a malformed entry prevents the affected package from starting. The log identifies the line for syntax errors.

## Per-save data

Each package owns one optional binary record in the game's existing `.obse` co-save. Its stable manifest ID identifies it across directory renames, package versions and changes in load order. A package can read and write only its own record through its host context.

- During an event or frame callback, call `get_save_data(context, &record)`. A zero return means no record is available. On success, `VibSaveData` supplies the package's schema version, byte count and a borrowed byte pointer. Copy anything needed beyond the next write or world change.
- For an append or endpoint update, `set_save_buffer(context, schema, data, size, unchanged)` copies only the changed suffix of a complete buffer. The existing schema and prefix length must match. Check the host structure size and function pointer before use and fall back to `set_save_data` on older hosts.
- Call `set_save_data(context, schema, data, size)` to replace the record in memory. The host copies the payload immediately. Schema versions start at 1 and payload sizes range from 1 byte to 1 MiB. Use `set_save_data(context, 0, NULL, 0)` to delete the record. A rejected write returns zero and preserves the previous data. Changes reach disk on the next ordinary game save.
- The host installs the loaded world's records before dispatching the load event. A failed game load retains the current world's records. A new game or a successful load without native records starts with an empty set. The host carries valid records for absent or rejected packages through subsequent saves.
- Define a portable encoding and migrate by schema. The journal reads an older one-byte visit count and writes a four-byte little-endian count. When it encounters an unfamiliar schema or payload length, it leaves the record intact. For game references, store a plugin filename and local form ID and resolve it in the loaded world.

For co-save readers, each OBSE core `'VIBM'` chunk uses the package's schema as the chunk version. The body contains a one-byte ASCII ID length, the ID bytes and the opaque payload. The first valid record for an ID wins. The host logs and skips malformed or duplicate native chunks.

## Regression checks

```sh
cmake -S toolchain/tests/native-mods -B build/native-mod-tests
cmake --build build/native-mod-tests --config Release
ctest --test-dir build/native-mod-tests -C Release --output-on-failure
```

The suite launches separate processes against disposable package directories. The [integration tracker](../../docs/native-mod-system-progress.md) records the in-game checks and remaining work.

To repeat the provider swap in a disposable profile, start with the example framework and journal. Load a save and check for `world entry 1` in `obse.log`. Close the game, remove the framework from that profile, and install the test build's `replacement` library under the platform binary name. Give it this manifest and leave the journal as installed.

```ini
id = test.alternate-world
version = 7.0
provides = example.world@1.2
```

Load the save again. The journal logs `world entry 101` when it calls the replacement implementation.

For an in-game load-order check, the test build also produces `form_probe`. Install it in a disposable game profile as a native package with `id = test.forms` and `version = 1.0`, using the platform binary name above. Enable Horse Armor and Orrery, load a save, and make a new save. Swap the load order of those two independent ESPs in that profile, then load the new save. The probe logs both book forms. Their high-byte load indices should swap while their local IDs and form types stay the same.

For an in-game actor check, install the test build's `actor_probe` alongside the examples in a disposable profile. Set its package ID to `test.actors`, its version to `1.0` and its `requires_service` to `viblivion.actors@1.0`. Copy the [actor smoke script](../../toolchain/tests/native-mods/actor_smoke.txt) beside the executable. Load a save, run `RunScriptFile actor_smoke.txt`, and compare the two console health values with the player and rat entries in `obse.log`. Reload the save without saving the spawned rat. The probe should report `old actor unavailable` and print its earlier player snapshot. Starting a new game should also report `actor access checks passed`.

Run the shared-query checks alone with `ctest --test-dir <test-build> -R "actor_query|nearby_query|query_reference" --output-on-failure`. Use a Release build for the timing budgets. The correctness and scan-count checks also run in Debug.

## Exposing a framework to Luau

A native framework can attach Luau functions to the same versioned service its C++ consumers already import. Declare the service under `provides` and add `requires_service = viblivion.luau-bindings@1.0` in the provider manifest. During initialization, publish your usual service table, import `VibLuauBindingsService`, then call `add(context, serviceId, major, methodName, callback, user)` for each function. The World Framework example makes the bindings service optional so its native interface also works on an older host. A source-only consumer declares the framework service and can call `require("example.world").snapshot()`. The loader resolves the provider through the same dependency graph as a native import. A provider replacement implements the same named methods to support existing scripts. [World Framework](examples/framework/framework.cpp) and [public ABI](include/viblivion_luau_bindings.h)

The callback receives borrowed arguments and a synchronous output writer. Call `emit(output, &value)` once for each return value. The host copies the entire value during that call, so a provider can build a result on its own stack. Return zero to raise an error in the calling script. The host accepts nil, booleans, finite numbers, byte strings, dense arrays and records with string keys. A record's `items` alternate key and value. `count` is the number of entries including keys. Each call accepts up to 16 arguments and 16 results. Each direction has a 64 KiB string budget, a 256-entry tree budget and eight levels of tables. Methods run synchronously on the game thread. Keep them short. The existing reload rules keep a native framework resident while it has a restart-bound consumer. [Independent provider and consumer tests](../../toolchain/tests/native-mods/framework_luau.py)

## Authoring an F11 page

Declare `requires_service = viblivion.mod-page@1.0` and import `VibModPageService`. During initialization, add sections, status lines, progress bars, action buttons and editable text in display order. An option row places an already registered numeric setting, toggle, scale or shortcut at that position. The inspector appends other registered options at the end. Keys are unique within a page. The host accepts up to 128 rows per package. [Page ABI](include/viblivion_mod_page.h)

For sliders and labeled segments, import `VibModPageService12` at version 1.2. Its `control` function places a registered numeric setting on the page. Pass a null label array and count zero for a slider, or two to eight labels in ascending setting-value order for a segmented selector.

Call `update` from the game thread for status text and progress. Pass progress as a fraction from 0 to 1. Each click queues a press, and `pressed` consumes one. A frame callback can therefore update the visible page while F11 stays open. Gameplay frame callbacks run while a world is loaded. Text fields and existing options commit when F11 closes. A text field holds up to 128 bytes and the loader persists it in the package preferences. [Working page example](../luau/examples/world-notebook/res/main.luau)
