# Luau mods for Viblivion

Copy the [combat journal](examples/combat-journal) directory to `native-mods/combat-journal` beside the running game executable. Restart, load a save, and look for `example.script-journal: gameLoaded` in `obse.log`. The game compiles the source at activation. Players need only the package files and a game build with the runtime.

## Installing the three portable mods

Install [file-compat](core/file-compat) in `native-mods/file-compat` for the standard master aliases, LOD models and editor diagnostics shipped with the 64-bit packages. Copy the package folders you want into `native-mods/` beside the Linux executable or into `sdmc:/switch/oblivion/native-mods/` on Switch. Use a Switch NRO built with the Luau runtime. Each folder contains its own `mod.ini` and `res/main.luau`. For a manual upgrade, replace the old package folder as a unit. The loader rejects a script package containing an old platform library. Preferences are stored separately by package ID, so existing settings and keyboard bindings carry over.

| Package | Controls |
| --- | --- |
| [Spell Magicka Discount](examples/spell-discount) | Regular player spells cost 50% less by default. Adjust **Magicka discount** from 0% to 100% in steps of 5% in the Mods tab. |
| [Script Activity](examples/script-activity) | Turn on **Show** in Mods or press F10. Use **Switch ranking** and **Next results page** with a controller, or Ctrl+F10 and Shift+F10 on a keyboard. |
| [Actor Inspector](examples/actor-inspector) | Turn on **Show** in Mods or press Alt+F10. **Show attributes** adds all eight attributes to the labels above visible actors. |

## ESP commands

The AddActorValues package provides the original C and F script commands to existing ESPs. The port dispatches their original opcodes to Luau and can call an ESP function to calculate an actor value. [Addon and installation instructions](examples/add-actor-values/README.md)

### Registering ESP script commands

A Luau package can publish its own OBSE command table at startup. Declare the plugin name, reported version, and ordered inclusive opcode ranges in `mod.ini`. Use the original IDs when porting commands that are already compiled into ESPs. For example, a package with its own allocated opcode range could declare

```ini
obse_plugin = ExampleMagic 1 0x6000-0x6001
obse_command = 0x6000 ExampleDouble number amount:float
obse_command = 0x6001 ExampleIcon string item:magicItem index:effectIndex
```

```luau
return {onScriptCommand = function(opcode, args, record)
    if opcode == 0x6000 then return args.amount * 2 end
    if opcode == 0x6001 then return record.icon or "" end
end}
```

Each command declares a `number`, `string`, `form` (one unsigned 32-bit form ID, zero for none) or `forms` result and up to eight named arguments. Types are `format`, `axis`, `npc`, `int`, `float`, `string`, `inventoryObject`, `magicItem`, `effectCode`, and `effectIndex`. Form arguments arrive as form IDs. An `effectCode` selects a setting by its four-byte code. An `effectIndex` selects a zero-based effect on the command's `magicItem`. These annotations supply the optional third argument to the callback.

| Selected record | Fields available to read | Fields accepted in an edit |
| --- | --- | --- |
| Effect setting | `extended`, `effectId`, `settingFlags`, `beneficial`, `hostile`, `recover`, `associatedItem`, `data.<key>` | `beneficial`, `hostile`, `associatedItem`, `data.<key>` |
| Effect item | `cost`, `icon`, `visual` | `overrideVisual`, `icon`, `visual` |

Return a second value to edit fields on the selected record, for example `return 0, {icon = args.path}`. The host validates the result and the complete edit before applying it. Registration rejects a provider as a unit when its name, commands, or ranges conflict. Packages with OBSE commands or ESP readers register at startup. Installing, updating, enabling or disabling them takes effect on the next game launch. This keeps the command table, decoded forms and active scripts in sync. [OBME command manifest](examples/obme/mod.ini)

A command can require a calling reference with `ref`. Its form ID arrives in `args.refId`. Use `amount:float?` for an optional argument or `mode:int?=1` for a default. A leading `path:format` expands the OBSE format parameters and passes the formatted string to the handler. `ignore=N` retains N unused optional trailing descriptors for bytecode compatibility. `alias=<name>` publishes a short name. Put `shared` before the alias only when deliberately sharing a core command spelling.

Use `obse_hook = actor.value 0x6000` to deliver actor-value requests to a declared command. The handler receives `args.hook`, `refId`, `code`, `action`, `modifier` and `value`. The `skill.value` hook supplies `refId`, `code`, `key` and `advance`. Optional `skill.validate` and `skill.progress` callbacks receive `code` and `key`. Successful validation lasts until the next load or provider change. Return nil to decline a request. `obse_preserve = true` retains the provider's original co-save blocks independently of its Luau state.

`args.call` is valid only during that invocation. It exchanges numbers and strings with the engine. For example, `args.call("ui.root", 1011)` returns a live tile handle, and `args.call("ui.get", tile, "width")` reads a trait. `ui.pin` and `ui.pinned` use a separate slot table for each package. `ui.event.add` accepts an event kind, script form ID, menu, tile filter, full-path flag and a signature of up to three fields. Use `m` for a menu ID, `s` for tile text and `i` for a tile ID. `script.numeric` checks the supplied `i` and `f` parameter signature against the ESP function before calling it. [Actor and form examples](examples/add-actor-values/res/main.luau) · [UI and event examples](examples/menuque/res/main.luau)

For `forms`, return a dense list of form IDs or tables mapping names to form IDs. The host creates the corresponding OBSE array. `quest.list` and `quest.targets` return snapshots. The Luau package chooses which rows to return. A hook can declare a dependency, for example `obse_hook = skill.value 0x27b0 requires=actor.value`. An unavailable dependency disables that hook while the package’s other commands remain usable. Use `forward:<command>` to reuse a core OBSE command.

## Reading ESP records during loading

Declare a reader module and the four-character record types it accepts in `mod.ini`. For example, `esp_reader = globals GLOB` loads `res/globals.luau` before form construction. The game calls the reader for each matching record it constructs, including later overrides of the same form. The module returns one function. This example reads the four-byte floating-point value of a global.

```luau
return function(record)
    for _, chunk in record.chunks do
        if chunk.tag == "FLTV" and buffer.len(chunk.data) == 4 then
            log(record.filename .. " " .. tostring(buffer.readf32(chunk.data, 0)))
        end
    end
end
```

The callback receives `type`, `filename`, `formId`, `slot`, `masters`, `resolveForm(fileLocalId)`, and ordered `chunks`. `formId` is the runtime ID of the record. Use `resolveForm` during the callback for file-local IDs stored inside chunks. Each chunk has a four-byte `tag` and a copied Luau `buffer`. `masters[1]` is the load-order slot of the first master. Compressed records use the game's normal decompression. Records above 4 MiB or 8,192 chunks bypass the hook.

Readers have a separate Luau state with standard data libraries and `log`. Gameplay modules start on the first frame. An enabled startup package can register one reader for several types. Dependency order controls callback order. Returning nil observes a record. A reader can also return these optional fields for the engine's magic loaders.

| Result | What the magic loader applies |
| --- | --- |
| `magicSetting` | A setting identified by `code`, with optional `metadata` and `editorId`. Supply any of `flags`, `associatedItem` and `resistance` to replace those fields independently after the stock DATA merge. Resolve form IDs in the reader. |
| `effectCodes` | A mapping from file-local effect codes to runtime codes used by ordinary effect and counter-effect entries. |
| `effects` | An ordered list of entries with inclusive one-based chunk indices `first` and `last`, plus `code`, `magnitude`, `area`, `duration`, `range`, and `actorValue`. Optional `properties` carry the per-item overrides. `scriptData` and `scriptName` synchronize the vanilla script-effect fields. |

Effect properties name the fields they override in an `overrides` table. Each field is a boolean switch for the corresponding `hostile`, `beneficial`, `script`, `school`, `name`, `visual`, `cost`, `resistance` or `icon` value. A setting's optional `beneficial` field leaves the stock calculation intact when omitted. `metadata` carries up to eight named unsigned 32-bit integers. Each key is 1 to 31 bytes. A command reads or writes `record["data." .. key]` and magic events expose `event.metadata[key]`.

A `SKIL` reader can return `skill = {key = value, name = "Alchemy II", first = firstSlot, last = lastSlot}` for an extended skill. The optional `key` is an opaque integer. Use `nameForm` for a localized display name and `aliasForm` to let another form identify the skill. Slots must fit a byte and exclude built-in values and the invalid sentinel. `GRUP` and `TES4` are reserved. Additional reader selectors include `@condition` for numeric arguments that carry form references (optionally followed by `functionId:argument` filters), `@asset` and `@model` for baked model slots and placements, `@alias` for alternate filenames and `@compiler` for diagnostic capabilities. See [file compatibility rules](core/file-compat/res/rules.luau) and [condition parameters](examples/add-actor-values/res/records.luau).

A failed callback discards that reader's edits for the record. After three consecutive errors for the same file and record type, the reader skips that combination for the session. Other files and types still reach the callback. A later reader can replace the same span. Partial overlaps are rejected as a unit. OBME's reader demonstrates effect lists, custom setting IDs and master resolution. [OBME decoder](examples/obme/res/esp-records.luau)

A second package implements MenuQue commands used by LINK 1.4. Both packages can register their original OBSE names and opcodes in one game. LINK requires its original ESP, BSA, CFG and INI in the game's Data folder. [MenuQue package and supported commands](examples/menuque/README.md)

## Strength carry capacity

Copy the [Strength example](examples/strength-capacity) to `native-mods/strength-capacity` beside the executable. After startup, open **F11 → Mods → Strength Carry Capacity**. Set the multiplier from 1× to 20×, or use the Disable and Enable buttons. Enable and Disable take effect immediately. Multiplier edits commit when F11 closes. With 40 Strength and the game's usual 5 capacity per point, 10× gives 2,000 capacity and turning the package off restores 200. Feather, Burden and carried item weights keep their own values.

The manifest imports `viblivion.actions@1.1` and `viblivion.settings@1.0`. The script registers its own multiplier and applies it to the running `amount` in `OnCarryCapacityCalculation` when `selfIsPlayer` is true. The next package receives the modified capacity. [Example script](examples/strength-capacity/res/main.luau)

## Editing gameplay actions

Declare `requires_service = viblivion.actions@1.0` in the manifest. Register during initialization. The callback receives a read-only table and may return a table containing its edits. Returning nothing preserves the current result. This example protects one runtime reference and sets its surviving health before the engine can commit the kill.

```luau
local actions = require("viblivion.actions")
local protectedRef = 0x14 -- the player; use a resolved reference ID for an NPC
actions.on("BeforeDeath", function(event)
    if event.selfId == protectedRef then
        return {cancel = true, health = 100}
    end
end)
return {}
```

Use `OnSpellCostCalculation` for a change that should appear in spell menus. Use `BeforeCast` or `OnCast` to change the debit of an individual cast. The next subscriber receives the updated `amount`. [Hook families, fields and ordering](../native/README.md#ordered-gameplay-callbacks)

Use `viblivion.actions@1.2` for per-target magic effect handling. For example, this changes the duration of incoming Light effects and leaves other effects to their registered handlers.

```luau
local actions = require("viblivion.actions")
actions.on("OnMagicEffect", function(event)
    if event.effectId == 0x5448474c then -- LGHT
        return {duration = event.duration + 5}
    end
end)
```

A plugin can also inspect the recipient's active effects and return a replacement. [Magic effect API](../native/README.md#magic-effect-applications-in-actions12) and [OBME's extended Dispel](examples/obme/res/dispel.luau)

With `viblivion.actions@1.3`, use `OnResolveMagicEffect` when a plugin needs to choose an effect factory, actor-value component, script, or effect limit. Each callback sees the value accepted from the previous subscriber. [Magic property fields](../native/README.md#magic-effect-properties-in-actions13)

### Activations and HUD messages

[Area Harvest](examples/area-harvest) is a portable Luau mod. Copy its folder into `native-mods` on a build with `viblivion.actions@1.4` and `viblivion.world@1.1`. In F11 → Mods → Area Harvest, set **Distance between plants** from 50 to 1,000 units in steps of 25. The default is 150.

Each newly activated plant becomes a search center, even if its normal harvest roll fails. The mod visits each loaded plant at most once and skips depleted plants. For three seconds, plants that yielded an ingredient glow green and plants that yielded nothing glow red. The HUD shows one total per ingredient, or one failure notice if every attempt fails.

`AfterActivate` observes a completed default activation. It supplies the activator's `selfId` and `selfIsPlayer`, the placed reference's `targetId`, its base `itemId` and four-character `recordType`. A script that fully handles activation without invoking the default action produces no event.

`OnMessage` sees `text`, `isNotice`, `duration` and `cancel` before a HUD notice or subtitle appears. Tagged messages can also provide `setting`, `sourceId`, `itemId` and `argument`. Use the setting key to recognize a localized notice. Return `{text = replacement}` to edit it or `{cancel = true}` to suppress it. Later subscribers see accepted edits and cannot undo a cancellation.

From `onFrame`, `world.activate(id[, expectedBaseId])` runs the normal player activation on a live reference. Passing the base ID returned by `nearby:get(i)` guards against a changed target. `world.playShader(id, shaderId, seconds)` plays an EFSH visual on a loaded model. `world.notify(text[, seconds])` posts a notice through the same filters. All three return a boolean and decline calls from inside action callbacks. Notice text and replacements are limited to 2,048 bytes.

### Editing an effect or a loaded record

Use `viblivion.actions@1.1` to subscribe to the actor, magic-effect, equipment and barter hooks. This example adjusts only one spell on the player after resistance. Other effects keep their normal magnitude and duration.

```luau
local actions = require("viblivion.actions")
actions.on("OnEffect", function(e)
    if e.targetId == 0x14 and e.spellId == 0x27442 and e.effectId == 0x45484552 then -- REHE
        return {amount = e.amount * 2, duration = e.duration}
    end
end)
return {}
```

The `viblivion.records@1.0` module exposes `list("WEAP")`, `read(id)`, `set(id, field, value)` and `clear(id, field)`. Each record has an ID, a four-letter type and its supported fields from `weight`, `value`, `weaponDamage` and `spellCost`. The ID includes the active load-order index. A missing form returns nil and an unsupported edit returns false. Edits publish together at the next host boundary. Disabling the package restores the next enabled author’s value or the winning plugin record. [Calculation and record contracts](../native/README.md#editable-calculations-and-transactions)

## Diagnostics and overlays

Declare `requires_service = viblivion.<name>@1.0` for each module used below. Register shortcuts when the package loads and submit visible panels in `onFrame`. Labels, ordering and display policy belong to the script. [Sample semantics and controls](../native/README.md#script-activity-and-actor-inspector)

```luau
local activity = require("viblivion.activity")
local keys = require("viblivion.shortcuts")
local overlay = require("viblivion.overlay")
assert(keys.add("display", "Show activity count", 0x42)) -- F8
local visible = false

return {
    onFrame = function()
        if keys.pressed("display") then visible = not visible end
        if not visible then return end
        local sample = activity.sample()
        if sample.seconds == 0 then return end
        overlay.panel(1, 0.02, 0.1, false, "Activity", "Last completed window",
            {{"Active entries", tostring(#sample.rows)}})
    end,
}
```

| Module | Return values and arguments |
| --- | --- |
| `viblivion.activity` | `sample()` returns a frozen table with `seconds` and `rows`. Each row has `name`, `kind` (0 game script, 1 script runtime, 2 native), `formId`, `calls` and `selfNs`. Repeated reads in one VM reuse the same table until the sample changes. Copy rows into your own array to sort them. |
| `viblivion.actor-details` | `inspect(id)` returns `name`, `level`, `health`, `magicka`, `fatigue`, `attributes` keyed by lowercase attribute name, `packageId`, `packageName` and `packageType`. `anchor(id)` returns three world coordinates. Both return nil for an unavailable reference. |
| `viblivion.overlay` | `project(x, y, z)` returns two normalized coordinates or nil. `panel(id, x, y, above, title, caption, lines)` takes rows of `{label, value, optionalFraction}`. Set `above` to true for a tag above a projected point. |
| `viblivion.shortcuts` | `add(key, label, chord)` and `pressed(key)` return booleans. Add 256 for Shift, 512 for Ctrl and 1024 for Alt to the scan code. Players can edit bindings under F11 → Mods. |

## World map trails

[Hero's Path](../../docs/heros-path.md) is a [portable example](examples/heros-path/res/main.luau) of recording timed movement and replaying it on the journal map. Declare `viblivion.world-map@1.2` and use the following functions in `onFrame`.

- `map.frame()` returns nil during loading or when no player is available. Otherwise the table contains `frame`, elapsed seconds `dt`, `paused`, exterior `x`, `y`, `worldId`, `parentId`, and `mapId`. World IDs are zero indoors. A nonzero `mapId` identifies the visible world map when it has focus. It can differ from the current worldspace.
- `gamepad` selects the prompt layout. When true, `stickKey` and `faceKey` are labels for the active controller. Held `buttons` bits are left-stick click (1), the game's Y action (2), left (4), right (8), down (16), and up (32).
- `map.draw({mapId = id, points = data, count = n, units = 8, color = 0x61FFBA})` submits a noninteractive line for this frame. Use an eight-byte little-endian record per point, with signed 16-bit x and y multiplied by `units`, then unsigned 32-bit flags. Set the high bit to begin a new stroke. The host ignores the other bits. Up to four layers and 131,072 points total can be submitted per frame. Map projection, clipping, and panning are automatic.
- Optional style fields include `width` in dp (0.5–8), `opacity` (0–1), and `marker` (a vector in unscaled world coordinates). Supply a `title`, `status`, `progress` (0–1), and up to six `hints` pairs of key and action text for a read-only legend. Omit the title to hide it. `padChords = true` reserves left-stick click plus D-pad while the layer is visible.
- In 1.1, `map.playback(title, expanded, playing, positionMs, durationMs, speed)` shows the journal controls and returns an action (`toggle`, `play`, `slower`, `faster`, `seek`) or nothing. For `seek`, the second result is a fraction from 0 to 1. Submit each frame, including when collapsed, so the expand button stays available.
- In 1.2, `frame().travel` is a serial number. Compare consecutive observations within one game session to detect fast travel and scripted relocations. Ordinary load doors do not advance it.
- `map.snapshot()` returns a binary string of current exterior map icons or nil if unavailable. Each eight-byte little-endian row holds signed 16-bit x and y in eight-unit steps, then unsigned 16-bit type and state. Locations use their icon index and state 1 (known) or 2 (discovered). Quest targets use type 99 with state 1 (direct) or 2 (through a door). Moving targets are rounded to 128 game units.
- `map.replay(mapId, icons[, arrivalVector, phase])` displays up to 2,048 icons for this frame. An empty string hides all live icons. Omit the call to restore the live map. Historical icons cannot start fast travel. The optional effect uses exterior coordinates and a phase from 0 to 1, drawn with the map overlay.
- With `viblivion.shortcuts@1.1`, `keys.held(key)` tests a sustained chord and `keys.label(key)` returns the current F11 binding label. Use `keys.pressed(key)` for a single press.

## Reading and drawing navigation

The [Path Grid Viewer](examples/path-grid-viewer/res/main.luau) imports the read-only navigation service and the independent world drawing service. The [Path Edge Probe](examples/path-edge-probe/res/main.luau) imports navigation and its separate editing service. Add each service a package uses to its manifest as `requires_service = <service-id>@1.0`.

| Module | API |
| --- | --- |
| `viblivion.navigation` | `cells()` lists attached cells that have a loaded path grid. Each entry has `id`, `gridId`, `revision` and `pointSlots`. `read(cellId[, firstSlot, count])` returns a package-local copy or nil. Point slots start at one and may have holes. |
| `viblivion.navigation-edit` | `setEdge(cellId, from, otherCellId, to, enabled)` updates both endpoints of a live connection. Endpoints must be attached and distinct. Returns true when the graph changed. Changes are visible in the next frame's snapshot. |
| `viblivion.world-draw` | `group(key, revision[, build])` retains a package-owned group for this frame. On a cache miss it invokes `build` if supplied. During the callback, call `line(a, b, rgb)` or `triangle(a, b, c, rgb)` with world-space Luau vectors and a 24-bit RGB color. Returns true if the group is ready. |

A navigation page contains `points[slot]` with `position`, `preferred` and `disabled`, directed `edges` with `from`, `toCell`, `to` and destination `position`, and linked `references` with `point`, reference `id` and `position`. The page includes outgoing edges from its source slots even when the destination is in another attached cell. All readers share one native snapshot per requested frame. A cell keeps its revision until its graph changes.

Call the drawing API from `onFrame`. A group disappears after a frame in which its package omits it. On world unload the host releases all groups. Geometry is depth-tested in the game scene. A key can be any exact nonnegative integer up to `2^53 - 1`. A group can contain up to 262,144 vertices. Each package can retain up to 2,048 groups and 1,048,576 vertices. The viewer builds at most six 256-slot pages per frame when entering a new area.

## World-space weather and effect handlers

[World-space Snow](examples/world-snow) and [Fire Meteors](examples/fire-meteors) both register for `weather.snow`. Copy either or both package directories into `native-mods/` beside a game build with the effects services and mod-page 1.2. Each mod has its own **Snow interaction** selector in F11 → Mods. **Yield** supplies a fallback when no mod is set to **Override**. **Override** competes to replace the game's snow. **Same Time** adds the mod's effect alongside the selected replacement, or alongside the game's snow when both mods use **Same Time**. Both default to **Override**. When both compete in the same mode, meteors have priority 50 and snow has 10, regardless of load order.

[World-Space-Snow Blizzard](examples/world-snow-blizzard) adds moving gusts, low powder and skipping grains to `weather.snow` at priority 20. Copy the whole `world-snow-blizzard` folder, including `assets/`, beside `world-snow` in `native-mods/`. Leave World-space Snow on **Override** and Blizzard on **Same Time** (their defaults). If Fire Meteors is enabled, set it to **Same Time** or **Yield** so it doesn't replace World-space Snow.

In **F11 → Mods → World-Space-Snow Blizzard**, set **Blizzard height** from 64 to 1472 units above the ground. The default of 256 is about twice player height. World-space Snow keeps its own **Maximum spawn height**. Adjust wind speed, gust strength, windblown flakes and ground powder independently from 0–200%. Zero wind turns off the extra layer.

Blizzard 2.1 defaults to **GPU** on builds that expose the optional scene-particles 1.1 service. The new obstacle response on GPU requires the matching game executable and one restart. After that, change controls in F11 and return to the game to see the result. **Classic** selects the Luau simulation. It also runs automatically if the GPU field is unavailable. Older hosts show only the Classic controls.

| Control | Range | What changes |
| --- | --- | --- |
| Particle count | 5k–200k | Maximum number of simulated Blizzard particles, in thousands. Defaults to 100k. The original snow mod has its own count. |
| Visible distance | 1×–8× | Horizontal drawing radius from 768 to 6,144 units. Applies in both renderers. Look across open ground to compare. |
| Simulation distance | 1×–8× | Range of the detailed 3D wind field. Beyond it, visible snow follows the prevailing wind over terrain. |
| Collision distance | 1×–8× | Range for obstacle response inside the detailed simulation. The terrain height and scene depth still occlude distant snow. |
| Wind simulation quality | 1–4 | Grid resolution per level, from 24 × 24 × 7 to 48 × 48 × 16. Defaults to level 3. |
| Performance budget | 1–8 ms | Target GPU time per frame for Blizzard alone. Defaults to 3 ms. When timestamps are available, the renderer reduces active count under sustained load and restores it as time permits. The budget is a target, not a guaranteed frame time. |

The GPU keeps each particle's position, velocity, age and wall contact in its own buffers. A compute pass moves gusts through a world-aligned wind field, accounting for shelter, slope and available powder. A second pass moves the particles, resolves impacts and builds an indirect draw list. Flakes outside the view keep moving. Only visible sprites need drawing. GPU snow uses a separate draw call and consumes none of the ordinary 4,096-sprite allowance. The wind, height, density, powder, view and wall controls apply to both renderers.

The game supplies blended wind, snowfall intensity and a rolling terrain and wall cache, with up to 24 collision probes per update. The GPU uses the scene's single-sample depth buffer to refine visible contacts when available. Off-screen walls, overhangs, distant terrain and multisampled surfaces use coarser data. The terrain cache can take a few seconds to fill after teleporting. This is a visual simulation. It leaves terrain, saves and the other mod's flakes unchanged.

At a low ledge, snow slows down, drifts up the face and accelerates back into the passing wind as it clears the top. The same flakes keep moving across the edge. At a tall wall they swirl and settle while the surface continues. The GPU checks the height and width of nearby obstacles and uses visible scene depth to follow edges. Classic estimates the lip from short collision probes.

**Wall float time** controls how long snow lingers along a wall. The default **1x** doubles the wall time from Blizzard 1.1. **4x** gives eight times the old duration. Changes apply to snow already swirling at the wall. Reaching the ground, clearing a lip or rounding a corner can end a swirl sooner, even at **4x**. The slider leaves open-air snowfall and wind speed alone.

**Blizzard view → Wind paths** shows trails on a sample of the moving particles. Blue tracks slow movement, cyan tracks faster movement and gold tracks the fastest. Watch the trails shorten and turn along windward walls. Switch back to **Snow** to hide the overlay.

**Classic** uses up to 4,000 ordinary sprites and 28 casts per frame. It samples the area around the player or mount in 96-unit cells. Pairs of horizontal casts in occupied 84-unit height bands estimate wall direction. Flow splits around obstacles and slows in their lee. Distant snow follows the same gusts over a coarser grid. Hosts with effects 1.0 use the standard Snow record's prevailing wind.

[World-space Rain](examples/world-rain) registers for `weather.rain` at priority 10. Copy the entire `world-rain` directory, including `assets/`, into `native-mods/`. Its **Rain interaction** selector uses the same three modes and defaults to **Override**. Rain and snow settings are independent.

World-space Rain and World-space Snow both have live sliders for maximum spawn height above the player or mount (210–1,470 game units), fall speed (25–300%) and density (0–200%). Their defaults are 630 units, 100% and 100%. Setting density to zero hides the mod's particles while keeping its interaction mode. Disable the replacement to restore the game's precipitation.

Rain stops and splashes at the first collision along each vertical path. The check starts 4,096 units above the player even at minimum spawn height, so a higher roof still keeps the space underneath dry. Roofs need collision geometry detectable by `particles.cast`. Rain checks up to 64 paths per frame and waits for a result before drawing a new path. It refreshes cached results every 3–5 seconds, so newly placed or moving cover can take a few seconds to register.

Declare `viblivion.effects@1.0` and `viblivion.scene-particles@1.0` in the manifest. Register once at initialization. Each effect pass resolves enabled packages independently for each named slot. The weather source emits `weather.snow`, `weather.rain` and `weather.precipitation` (other precipitation models). When two transitioning weather records feed the same slot, their densities combine into one callback. Luau and native packages can emit their own named slots from a frame callback and use the same priority rules.

| Luau call | Behavior |
| --- | --- |
| `effects.emit(localId, anchor, worldId, dt[, intensity])` | Drives a package-defined slot from `onFrame`. A package named `my.mod` emitting `embers` drives `my.mod:embers`. Any package can register or query that slot. Emit up to 32 distinct slots per frame. Omit a slot to release its visuals. |
| `effects.register(slot, priority, mode, handler)` | Registers one handler per package for a slot. Highest signed integer priority wins among `"replace"` registrations, then among `"fallback"` when there is no regular replacement. Equal priority uses the alphabetically first package ID. |
| `effects.winner(slot[, omitSelf])` | Returns the enabled base provider's package ID, or nil for the built-in effect. Pass true to find the provider underneath your own replacement. Initialization sees packages already active at that point. Use a fallback registration to yield regardless of load order. |
| `effects.configure(slot, priority, mode)` | Changes an existing registration from `onFrame`. All enabled `"append"` handlers run after the selected base in descending priority, then alphabetical ID. Without a base replacement they layer over the game's visual. |
| `particles.sprite(texture, position, radius, rgb[, opacity, u0, v0, u1, v1])` | Submits a textured, depth-tested world-space billboard in the current effect callback. Use a Data-relative `textures/...` path with forward slashes, a Luau vector, radius in game units, 24-bit RGB and opacity from 0 to 1. Optional UV bounds select a rectangle within a texture atlas and default to the full texture. Submissions for one texture share a mesh. Returns true on acceptance. |
| `particles.cast(from, to)` | Returns the first collision position along the segment under the engine's dropping-pick filter, or nil. Both endpoints are world-space vectors. |
| `particles.blizzard(options)` | Optional with scene-particles 1.1. Submits one GPU field for this engine `weather.snow` pass. Test for the function first and use ordinary sprites if it returns false. The [Blizzard example](examples/world-snow-blizzard/res/main.luau) supplies the full options table, with `particles` measured in thousands. Omission releases the field. |

A handler receives `slot`, `worldId`, `anchor` (player or ridden mount position), `dt` (seconds), `intensity` (0–1) and `restarted`. Initialize local simulation state when restarted or when the world changes. Each invocation can submit 4,096 sprites across 16 textures and make 128 segment queries. Omitted sprites disappear. The host releases scene geometry when an effect ends, loses its slot, or its package is disabled or reloaded. The Luau package controls particle positions, lifetimes, spawning and hit responses. The examples' bursts are visual.

With effects 1.1, engine weather callbacks also receive `frame.wind`, a world-space vector pointing downwind, scaled by the blended weather strength (0–1). Its magnitude is zero in calm weather. Check for `nil` on older builds and in package-defined slots. Require `viblivion.effects@1.1` if your package needs the new field.

## Suspending a package

Use `suspend = unload` for a Luau package that should release its VM on disable. Its F11 settings stay available. Enabling reads the package source again and initializes a fresh VM, including edits made while disabled. A failed enable keeps the package off so the author can fix it and retry. A failed Reload on an active package keeps the working instance. If the package requests deferred cleanup, unloading waits for that cleanup. All four weather examples use this lifecycle.

Add `suspend = callbacks` to the manifest when all gameplay work runs through host callbacks. F11 can stop and resume them immediately while retaining the VM and its settings. Disabling clears queued mod-page button presses and releases retained geometry. A disabled package initializes its registrations at startup and can be enabled in that session.

A mod that changes the world can return an optional `onDisable(worldChanged)` function alongside `onFrame`. Undo temporary changes there. Return `false` if the original cell is unavailable. The mod is already off, and the host retries only cleanup at half-second intervals while a world is loaded. Verify the original grid and endpoints before editing. If a different save or new game loads while cleanup is pending, the host calls it once with `worldChanged = true` to discard the old edit. Enabling resumes the same instance and gives it responsibility for any outstanding edit. Reload also calls cleanup and keeps the existing instance if cleanup needs to wait. [Path Edge Probe](examples/path-edge-probe/res/main.luau)

## Package-owned controls

Declare `requires_service = viblivion.settings@1.0` in the manifest. Import the module at startup, register an integer range, and read the value in the code that uses it. F11 presents a 0/1 range with an empty suffix as a switch. Other ranges appear as numeric controls. Each package owns its keys, labels, defaults and behavior. [Working journal example](examples/combat-journal/res/main.luau)

```luau
local settings = require("viblivion.settings")
assert(settings.add("log-damage", {
    label = "Log health damage", minimum = 0, maximum = 1, step = 1, initial = 1,
}))

-- In your event handler
local loggingEnabled = settings.get("log-damage") == 1
```

With `viblivion.settings@1.2`, call `settings.bind(key, state)` after registration to use a mutable table field as the setting. Binding initializes `state[key]` from the saved value or default. The menu reads the field on refresh and writes it immediately when selected. This works for switches and stepped integers. A key handler can call `settings.toggle(key)` to flip a switch and save it. [Path Grid Viewer](examples/path-grid-viewer/res/main.luau)

## A first package

Place this `mod.ini` at the package root.

```ini
id = my.actor-log
version = 1.0
runtime = viblivion.luau@1.0
requires_service = viblivion.actors@1.0
```

Place this code in `res/main.luau`. Each package has its own VM, module cache, configuration and co-save identity.

```luau
local host = require("viblivion.host")
local actors = require("viblivion.actors")

return {
    onEvent = function(event)
        if event.kind == "healthDamage" then
            local target = actors.read(event.actorId)
            if target then
                host.log(string.format("%s now has %.2f health", target.name, target.health))
            end
        end
    end,
}
```

The loader activates a compatible runtime and required services before it runs the entry file. Return a table with an optional `onEvent` function. The VM lives across world changes in that process. Use the co-save API for state that belongs to an individual save. Restart the game to pick up edited files.

## Imports and events

Use `require("./format")` for a sibling `format.luau`. Paths are relative to the calling source file, use slash separators, omit the extension and must stay under the package's `res/` directory. Import dependencies during activation. A module runs once and must return a value. Later calls return its cached value. Cycles, missing files, and attempts to load a new module during gameplay report package errors. The current bindings cover package-local modules and the host modules below.

| Event kind | Fields | Timing |
| --- | --- | --- |
| `gameLoaded` | `kind` | The game successfully loaded the world and installed its co-save records. |
| `newGame` | `kind` | A fresh world has begun. The player can still have a zero parent-cell ID. |
| `healthDamage` | `kind`, `actorId`, `attackerId`, `damage` | Main-thread damage observation. The amount is signed. An unknown attacker has ID zero. |

| Module function | Result |
| --- | --- |
| `host.log(message)` | Writes to `obse.log` under the script's package ID. |
| `host.config(section, key)` | The package's own `config.ini` string value, or nil. |
| `host.lookupForm(filename, localId)` | During an event or frame, returns a copy containing `id` and `type`, or nil. |
| `host.readSave()` | During an event or frame, returns the package's schema number and binary Luau string when present. |
| `host.writeSave(schema, bytes)` | During an event or frame, replaces up to 1 MiB under this package's ID. Returns a boolean. Use `host.writeSave(0, nil)` to clear. Changes reach disk on the next game save. |
| `host.writeSave(schema, buffer, size, unchanged)` | Pass a complete Luau buffer. The optional byte count defaults to its length. The optional unchanged prefix length defaults to zero. A positive prefix requires an existing record of that schema with at least that many bytes. Only the changed suffix needs copying. |
| `actors.read(referenceId)` | During an event, returns a copy containing `name`, `health`, `baseId` and `cellId`, or nil. Resolve IDs again after changing worlds. |

`viblivion.host` is built in. Declare `viblivion.actors@1.0` to import the actors module. If your mod can operate without it, declare `optional_service` and use `pcall(require, "viblivion.actors")` during activation. Native service tables need an explicit Luau binding before a script can call them.

## Limits and errors

The runtime indexes regular Luau source files under `res/` during startup and rejects symbolic links and Windows reparse points. Each package can contain 64 source modules, up to 128 KiB per file and 1 MiB of source in total. The directory scan accepts up to 1,024 entries. Each VM has a 16 MiB allocation budget. The source index, compiler workspace and the package's host-owned save record are accounted for separately.

Activation has a two-second deadline. World-event and frame callbacks have 100 ms. An ordered gameplay callback has 4 ms to run its handler and return its edits, including any host methods it calls. Each callback can log up to 32 messages of 2,048 bytes each. The same log allowance applies during activation. The runtime checks time at VM interrupt points and when control returns to the host. A compiler or native library call can run until its next interrupt or return. The interpreter exposes read-only globals and libraries, package-relative imports, the documented host bindings, and methods registered by imported frameworks. Scripts have no raw filesystem or network API.

An activation error rejects the package. If a `viblivion.actions` callback errors, times out or returns an invalid edit, the host discards the edit and disables that subscription. The exception is `OnResolveMagicEffect`, which stays subscribed so the next query can retry. Repeated queries about a stock effect's beneficial status or script ID may reuse a successful result within the frame. The next mod receives the last accepted value. An unhandled error or timeout in the package's ordinary event or frame callback releases its VM and stops that package's callbacks for the session. [Action regression](../../toolchain/tests/native-mods/live_controls.py) · [Runtime regression](../../toolchain/tests/native-mods/luau_packages.py)

Luau packages can also supply game assets under `assets/`. The package layout, priority rules and live asset behavior are shared with native packages. [Supplying game assets](../native/README.md#supplying-game-assets)

## Querying the world every frame

Declare both services in `mod.ini` for the following example. A mod that uses only one service can omit the other import.

```ini
requires_service=viblivion.world@1.0
requires_service=viblivion.actors@1.1
```

```luau
local world = require("viblivion.world")
local actors = require("viblivion.actors")

return {
    onFrame = function()
        local active = actors.query("MiddleHigh") -- High and MiddleHigh NPCs and creatures
        local objects = world.nearby(11)
        local npcs = world.nearby(11, {kind = "NPC"})
        local enemies = world.nearby(11, {kind = "Enemy"})
        local weapons = world.nearby(11, {type = "WEAP"})

        if npcs and #npcs > 0 then
            local first = npcs:id(1)
            local aroundNPC = world.nearby(11, {centerId = first, kind = "Creature",
                                               minProcess = "MiddleHigh"})
        end
    end,
}
```

Range uses inclusive 3D distance in Oblivion world units. The default center is the player. The query excludes its center and searches currently attached cells. An enemy is a living actor targeting or willing to attack the center actor. Filters can also specify an exact `baseId`. Process queries accept `kind`, `baseId` and `cellId`. Process thresholds in descending order are High, MiddleHigh, MiddleLow and Low.

Each successful call returns a read-only view with one-based indices. Use `#view` or `view:count()` for the count, `view:id(i)` for one form ID, and `view:get(i)` for `id, baseId, cellId, process, kind, x, y, z, recordType`. Ordinary objects report kind `Object` and process `None`. Empty views have count zero. An unavailable center or exhausted query budget returns `nil`. Request a fresh view each frame. Accessing an expired view raises a script error. C++ and Luau packages with identical queries share the same host rows, including across separate VMs.

## Using a framework from another package

Declare the service, for example `requires_service = example.world@1.1`, then import it with `local world = require("example.world")`. The default ABI major is 1. Use `require("example.world", 2)` for major 2. For an `optional_service`, wrap `require` in `pcall` to handle a missing provider or a provider without script bindings. Functions are called with dot syntax. A framework call can exchange multiple values and nested records or dense arrays. Each call copies its inputs and outputs. The module table is read-only and is cached per VM and major. [Provider example](../native/examples/framework/framework.cpp) and [service limits](../native/README.md#exposing-a-framework-to-luau)

## Building your F11 mod page

Declare `viblivion.mod-page@1.2` to display a registered numeric setting as a slider with `page.slider(key)` or as labeled segments with `page.segments(key, {"First", "Second", "Third"})`. Supply one label per step from minimum to maximum, with two to eight labels. Bound settings apply immediately. Players can click a segment, drag a slider, or focus the row and use Left/Right on the keyboard or D-pad.

Add `requires_service = viblivion.mod-page@1.0` and require the module. Register the page in display order during initialization. Each registration returns a boolean.

```luau
local page = require("viblivion.mod-page")
assert(page.section("status-section", "Status"))
assert(page.status("summary", "Ready"))
assert(page.progress("work", "Work completed", 0))
assert(page.button("start", "Start"))
assert(page.textField("name", "Name", "My project"))

return {
    onFrame = function()
        if page.pressed("start") then
            page.update("summary", "Started " .. page.getText("name"))
            page.update("work", "1 / 4", 0.25)
        end
    end,
}
```

Use `page.option(key)` to place an existing setting or shortcut in the layout. The action button responds while the page is visible. Text and numeric options follow the F11 commit-on-close behavior. To edit a name, select the row, type and press Enter, or use the D-pad and A on the character palette and select Done. B or Escape discards the current text edit. The [World Notebook](examples/world-notebook/res/main.luau) combines these controls with a separate native framework. Install both World Framework and World Notebook, load a save, and open **F11 > Mods > World Notebook**. Its visit counter covers the current session. The journal name and visit goal persist across launches.
