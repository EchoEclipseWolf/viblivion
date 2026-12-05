# Luau mods for Viblivion

Copy the [combat journal](examples/combat-journal) directory to `native-mods/combat-journal` beside the running desktop game executable. Restart, load a save, and look for `example.script-journal: gameLoaded` in `obse.log`. The game compiles the source at activation. Players need only the package files and a game build with the runtime.

## Strength carry capacity

Copy the [Strength example](examples/strength-capacity) to `native-mods/strength-capacity` beside the executable. After startup, open **F11 → Mods → Strength Carry Capacity**. Set the multiplier from 1× to 20×, or use the Disable and Enable buttons. Edits take effect together when F11 closes. With 40 Strength and the game's usual 5 capacity per point, 10× gives 2,000 capacity and turning the package off restores 200. Feather, Burden and carried item weights keep their own values.

Its manifest declares `live = modifiers` and `requires_service = viblivion.gameplay@1.0`. In `res/main.luau`, import `require("viblivion.gameplay")`, call `addScale("playerStrengthCapacity", descriptor)` and return an empty table. The other supported target is `playerSpellCost`. The descriptor and default values are in the [example script](examples/strength-capacity/res/main.luau). The game retains the declarations and releases this package's VM after startup.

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

## Reading and drawing navigation

The [Path Grid Viewer](examples/path-grid-viewer/res/main.luau) imports the read-only navigation service and the independent world drawing service. The [Path Edge Probe](examples/path-edge-probe/res/main.luau) imports navigation and its separate editing service. Add each service a package uses to its manifest as `requires_service = <service-id>@1.0`.

| Module | API |
| --- | --- |
| `viblivion.navigation` | `cells()` lists attached cells that have a loaded path grid. Each entry has `id`, `gridId`, `revision` and `pointSlots`. `read(cellId[, firstSlot, count])` returns a package-local copy or nil. Point slots start at one and may have holes. |
| `viblivion.navigation-edit` | `setEdge(cellId, from, otherCellId, to, enabled)` updates both endpoints of a live connection. Endpoints must be attached and distinct. Returns true when the graph changed. Changes are visible in the next frame's snapshot. |
| `viblivion.world-draw` | `group(key, revision[, build])` retains a package-owned group for this frame. On a cache miss it invokes `build` if supplied. During the callback, call `line(a, b, rgb)` or `triangle(a, b, c, rgb)` with world-space Luau vectors and a 24-bit RGB color. Returns true if the group is ready. |

A navigation page contains `points[slot]` with `position`, `preferred` and `disabled`, directed `edges` with `from`, `toCell`, `to` and destination `position`, and linked `references` with `point`, reference `id` and `position`. The page includes outgoing edges from its source slots even when the destination is in another attached cell. All readers share one native snapshot per requested frame. A cell keeps its revision until its graph changes.

Call the drawing API from `onFrame`. A group disappears after a frame in which its package omits it. On world unload the host releases all groups. Geometry is depth-tested in the game scene. A key can be any exact nonnegative integer up to `2^53 - 1`. A group can contain up to 262,144 vertices. Each package can retain up to 2,048 groups and 1,048,576 vertices. The viewer builds at most six 256-slot pages per frame when entering a new area.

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
| `host.lookupForm(filename, localId)` | During an event, returns a copy containing `id` and `type`, or nil. |
| `host.readSave()` | During an event, returns the package's schema number and binary Luau string when present. |
| `host.writeSave(schema, bytes)` | During an event, replaces up to 1 MiB under this package's ID. Returns a boolean. Use `host.writeSave(0, nil)` to clear. Changes reach disk on the next game save. |
| `actors.read(referenceId)` | During an event, returns a copy containing `name`, `health`, `baseId` and `cellId`, or nil. Resolve IDs again after changing worlds. |

`viblivion.host` is built in. Declare `viblivion.actors@1.0` to import the actors module. If your mod can operate without it, declare `optional_service` and use `pcall(require, "viblivion.actors")` during activation. Native service tables need an explicit Luau binding before a script can call them.

## Limits and errors

The runtime indexes regular Luau source files under `res/` during startup and rejects symbolic links and Windows reparse points. Each package can contain 64 source modules, up to 128 KiB per file and 1 MiB of source in total. The directory scan accepts up to 1,024 entries. Each VM has a 16 MiB allocation budget. The source index, compiler workspace and the package's host-owned save record are accounted for separately.

Activation has a two-second deadline. Each event callback has 100 ms and can log up to 32 messages of 2,048 bytes each. The same log allowance applies during activation. The runtime checks time at VM interrupt points and when control returns to the host. A compiler or native library call can run until its next interrupt or return. The interpreter exposes read-only globals and libraries, package-relative imports, and the documented host bindings. Scripts have no raw filesystem or network API.

An activation error rejects the package. If a `viblivion.actions` callback errors, times out or returns an invalid amount, the host discards its edit and disables that subscription. The next mod receives the last accepted value. An unhandled error or timeout in the package's ordinary event or frame callback releases its VM and stops that package's callbacks for the session. [Action regression](../../toolchain/tests/native-mods/live_controls.py) · [Runtime regression](../../toolchain/tests/native-mods/luau_packages.py)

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
