# Native mod system progress

Spell Magicka Discount, Script Activity and Actor Inspector now ship as source-only Luau packages for local installation on Switch and Linux. [Packages and controls](../sdk/luau/README.md#installing-the-three-portable-mods)

The [online mod catalog](online-mod-catalog.md) uses a published GitHub Pages community list, additional author repositories and explicit development-source overrides. New packages install in short folders such as `packages/strength-capacity` and appear in the installed Mods list while F11 stays open. The Windows host regression loads all six published packages together, switches the running Strength build, exercises a failed update, and installs a missing dependency later in the session. A Windows game test downloaded Spell Magicka Discount and Path Edge Probe in one F11 session, returned from Online mods, and opened both active mods’ settings with the controller. Linux and macOS game runs remain pending.

**Current state, December 5, 2026.** The SDK includes independently switchable [script profiling and actor inspection](#live-diagnostics-on-windows-x64) with rebindable shortcuts. The [Luau Path Grid Viewer](#path-grid-viewer) shows the active navigation graph. The Windows x64 game on `main` runs source-only Luau packages alongside C++ mods. Mods in both languages can [edit a gameplay action before it commits](#ordered-gameplay-callbacks) and share the same event, actor, configuration and co-save APIs. C++ frameworks can also [expose Luau functions and supply a custom F11 page](#framework-bindings-and-authored-f11-pages). F11 has a two-pane installed-mod browser with package metadata, individual logs, reload and activation controls, and package-owned options for C++ and Luau. The Mods tab also controls asset priority for package files, loose files and BSAs. The Windows game can refresh textures, equipped and placed meshes, eligible non-player rigs, buffered and streamed audio, and open menu presentation. C++ and Luau packages share active-actor and spatial query results every frame. The F11 menu landed on `main` at `0754099`.

## Implemented

| Area | What works | Evidence |
| --- | --- | --- |
| Packages | Discover local `native-mods/<folder>/mod.ini` packages beside the game executable. Read package identities and advertised service exports before initialization. Resolve required and optional service imports by exact major and minimum minor. Reject ambiguous exports and required cycles. | [Host implementation](../src/NativeMods/NativeMods.cpp) and [package tests](../toolchain/tests/native-mods/packages.py) |
| Script runtimes | A package selects a versioned runtime service. The bundled Luau 0.749 interpreter creates one VM per subject. A native package can also supply a runtime. The subject retains its own package identity and selected service imports. | [Runtime ABI](../sdk/native/include/viblivion_runtime.h) and [implementation](../src/NativeMods/Luau/Runtime.cpp) |
| Luau authoring | Package-local modules, event callbacks, logging, configuration, form lookup, actor snapshots and co-save records work from source files. Script execution and VM allocations are bounded per package. | [Author guide](../sdk/luau/README.md) and [example](../sdk/luau/examples/combat-journal/res/main.luau) |
| Framework mods | A C ABI supplies logging, scoped service publication and lookup, form lookup, and event callbacks. A provider owns its table. Consumers declare the service and request a compatible version and table size. A replacement provider can use its own package ID and version. Failed initialization discards registrations. | [Public header](../sdk/native/include/viblivion_mod.h), [framework](../sdk/native/examples/framework/framework.cpp) and [journal add-on](../sdk/native/examples/journal/journal.cpp) |
| Game integration | The first OBSE frame starts the host. The game dispatches successful save loads, new-game notifications and main-thread health-damage observations. An event handler can resolve an active ESM/ESP filename and local form ID to a copied runtime ID and type. | [Startup and world events](../src/OBSE/obse.cpp) and [health-damage observation](../src/OBSE/EventManager.cpp) |
| Read-only actor access | Import `viblivion.actors@1.0` and read a live reference during an event. The host copies the name, base ID, parent cell ID and current health. Both required and optional imports use the existing service resolver. | [Actor ABI](../sdk/native/include/viblivion_actors.h), [SDK usage](../sdk/native/README.md#reading-live-actors) and [contract probe](../toolchain/tests/native-mods/actor_probe.cpp) |
| Author workflow | Build standalone examples with CMake, stage their manifests and platform binaries, then restart the game with the selected packages. The log identifies active and rejected packages by ID. | [SDK guide and commands](../sdk/native/README.md) |
| Optional frameworks | A compatible optional provider initializes before its consumer. Missing or rejected optional providers leave the consumer's fallback available. The loader resolves mixed cycles deterministically and preserves required edges. | [Dependency fixtures](../toolchain/tests/native-mods/packages.py) |
| Package configuration | Each package can read its own sectioned `config.ini`. The journal uses it to turn health-damage logging on or off. | [Example configuration](../sdk/native/examples/journal/config.ini) |
| Native save data | Each package can read, replace or clear its versioned record in the existing OBSE co-save. Valid records survive missing packages. The loader stages new records until the game confirms a successful load. | [Co-save integration](../src/OBSE/InternalSerialization.cpp) and [SDK lifetimes and format](../sdk/native/README.md#per-save-data) |
| Asset overrides | A package can supply named assets under its own `assets/` directory. The host indexes enabled art packs and active code packages. F11 stages a global choice between package-first and game-first lookup. The game thread refreshes affected file textures, placed static and miscellaneous meshes, buffered WAVs and supported menu trees after the overlay closes. | [Author guide](../sdk/native/README.md#supplying-game-assets), [file lookup](../src/TESShared/FileIO/FileFinder.cpp) and [host regression](../toolchain/tests/native-mods/asset_overrides.cpp) |

## Verified

- **Mod browser.** The Windows game exercised switching cards, filtered logs, enabling and disabling, and reloading the real spell DLL and carry-capacity script with a virtual Xbox controller. A standalone mouse test exercised both cards, toolbar actions and both numeric buttons. CTest checks that an edited Lua source changes its calculation after reload, a broken reload retains the previous behavior, and package-owned C++ and Luau options affect only their own handlers. [Reference comparison](../src/Port/SettingsUI/README.md#mod-browser) and [regression fixture](../toolchain/tests/native-mods/live_controls.cpp)

- **F11 gameplay modifiers.** The C++ spell discount and Luau Strength multiplier are independent installed packages. F11 stages their controls until close. A virtual Xbox controller toggled both and adjusted their numeric values over an already-open inventory and spellbook in the Windows game. At 40 Strength, inventory capacity went from 2,000 to 200 with the Luau mod off, then to 2,200 at 11x. The open spellbook showed Heal Minor Wounds at 9 with a 50% discount, 19 with the package off and 4 at 75%. In separate casts on the same save, Soul Trap spent 12 magicka with the native mod off and 6 at its default 50% discount. With only 9 magicka, the ordinary cast was rejected and the discounted cast succeeded with 3 remaining. The new package test covers rollback of a failed initializer, changed controls across restart, invalid edits, endpoints, and disabling and restoring a framework with a required consumer. [Current Luau package](../sdk/luau/examples/spell-discount), [Luau example](../sdk/luau/examples/strength-capacity) and [regression test](../toolchain/tests/native-mods/live_controls.py)

- **Luau in the Windows game.** The source-only journal and the native journal received events together in an isolated profile. Luau reported health 78 for the player and 3 for a spawned rat, matching Oblivion's console. After saving and restarting, Luau recovered visit count 2 and the player's saved health of 78. Its own config suppressed script damage logging while the native journal kept logging. New Game reported visit count 1, health 80 and a zero parent cell at character creation.
- **Runtime and package tests.** The standalone Windows suites exercise nested relative imports, module caching and cycles, separate VMs, private binary save records, version and runtime-type checks, and a separately compiled C++ runtime. They cover syntax errors, allocation and source limits, an infinite loop at startup, and callback failure or timeout while healthy packages keep receiving events. The MSVC build helper fetched the hash-pinned source from a clean cache and built the interpreter and compiler. The game verification relinked the changed units with existing Debug game objects. [Regression tests](../toolchain/tests/native-mods/luau_packages.py) and [dependency pin](../src/NativeMods/Luau/CMakeLists.txt)
- **Windows x64 game.** Built the changed host and game translation units with the project's Debug settings and linked them with the existing Debug game objects. Built the framework and journal as separate Release DLLs. A disposable game profile loaded a copy of the F11 test save with its existing ESP list. The original test used package version 1.2 and a package requirement of 1.1. The current journal requires service `example.world@1.1`.
- **A real framework call.** On save load, the journal read world-entry count 1 from the framework. The framework resolved `Oblivion.esm` local record `0x14`, and the journal logged player form `00000014`, type 50. The existing OBSE `ModAV2` command then triggered a health event with actor `00000014`, attacker `00000000` and amount `-2.00`.
- **Existing scripts and saves.** The stock OBSE phase-one and phase-two fixtures ran with the new mods active. The game wrote a disposable `.ess` and matching `.obse` file. In the earlier package-qualified test, a fresh process with framework package 2.0 rejected the journal's package requirement of 1.1. The save still loaded, and the existing co-save check recovered the string `obse roundtrip`.
- **Automated package tests.** CTest passed on Windows against actual shared libraries. Cases cover an empty mod directory, both directory orders, minimum minor and major mismatches, duplicate IDs, required cycles, missing libraries, malformed manifests and initialization failure after publishing. Independent packages continued working. The service tests cover ABI size/version checks, undeclared providers and form access during initialization.

- **Replaceable C++ frameworks.** The original framework supplied `example.world@1.1`. Package `new.implementation`, release 7.0, supplied service 1.2 from an independently compiled DLL. The same journal DLL and manifest called its distinct world-entry implementation (101), resolved player `00000014`, received health damage and continued its saved visit count at 2. [Replacement fixture](../toolchain/tests/native-mods/replacement.cpp)
- **SDK compatibility.** CTest passed the expanded package, migration, failure-recovery and ABI contract fixtures. Unmodified example DLLs from both earlier SDK milestones still activated and received events. A previous journal DLL also worked with the updated framework through its package-qualified lookup.
- **Saved progress and configuration.** The isolated Windows game wrote a journal count of 1, re-saved the same record byte-for-byte with the journal absent, and reported 2 after restoring it. It converted an older one-byte count of 7 into a four-byte count of 8. The game logged and skipped a truncated payload and a chunk extending beyond its declared OBSE plugin block. In both cases the journal started a fresh record. Existing OBSE strings remained readable in all six runs. Changing the journal configuration suppressed and restored health-damage logging.
- **New games.** Confirmed New Game from the main menu with a virtual controller. The native callback initialized a fresh journal, resolved the player and reached character creation. The test profile skipped the intro movie on the successful run.
- **ESP load order.** Verified filename and local-ID lookup against private copies of two independent ESPs. After swapping their order and reloading the same save, the Horse Armor book changed from `02005235` to `03005235` and the Orrery book from `0311C3D2` to `0211C3D2`. Both remained type 21, the journal advanced from 1 to 2, and the existing OBSE string survived. The rerun also swapped in the independent framework between launches and passed the OBSE version, array, string and function-call fixtures. [Game test fixture](../toolchain/tests/native-mods/form_probe.cpp)

- **Live actor values and world changes.** On Windows x64, the [game fixture](../toolchain/tests/native-mods/actor_smoke.txt) damaged the player and a spawned rat. The journal and Oblivion's `GetAV health` independently reported 78 and 3. Both snapshots had parent cell `00005E97`. Reloading another save in the same process invalidated the spawned reference, restored the player's health to 80 and left the earlier caller-owned snapshot intact. At character creation, `Bendu Olo` resolved with base `00000007`, health 80 and no parent cell yet.
- **Actor service contract and compatibility.** CTest exercised required and optional imports, unsupported versions and table sizes, conflicting exports, missing actors, earlier snapshots and reads during initialization or on a worker thread. The journal continued logging events without the optional service. A separate C11 client compiled against the public header. Unmodified DLLs from all three preceding SDK revisions still ran under the updated host. In the game, the new journal ran on the earlier service-aware host and logged the original events. On the updated host, the identical journal reported world entry 101 from the replacement framework and player health 78 from the built-in actor service.

**Windows frame timings after service-based resolution.** Six runs used the same Debug executable, save, camera and VSync setting. Each issued one health-damage command. The table covers seconds 2–12 after entering the world. Median frame time stayed near one 60 Hz refresh interval. The active-mod runs had higher 95th-percentile frame times in all three comparisons, including a follow-up with the active run first. Service resolution happens during startup. The follow-up below compares the two loader revisions directly.

| Run order | Active event listeners | Frames | Median (ms) | 95th percentile (ms) |
| --- | --- | ---: | ---: | ---: |
| 1 | None | 590 | 16.69 | 19.05 |
| 2 | Framework and journal | 543 | 16.66 | 31.64 |
| 3 | Framework and journal | 571 | 16.71 | 27.82 |
| 4 | None | 592 | 16.67 | 20.95 |
| 5 | Framework and journal | 589 | 16.68 | 22.00 |
| 6 | None | 587 | 16.69 | 18.65 |

**Matched Windows frame timings.** Eight fresh processes used the same game objects, Debug settings, save, camera and VSync setting. The loader came from either the package-qualified revision (`705bd6d`) or the service-ID revision (`7a8ca90`). The active runs used identical, unmodified framework and journal DLLs and manifests from `705bd6d`, exercising the package-qualified API common to both builds. Each run issued one damage command three seconds after world entry. Measurements cover seconds 2 through 12. The two repetitions reversed revision order for each package configuration.

| Loader | Packages | Run numbers | Frames per run | Median (ms) | 95th percentile (ms) |
| --- | --- | --- | --- | --- | --- |
| `705bd6d` | None | 1, 6 | 600, 600 | 16.67, 16.67 | 16.90, 16.88 |
| `705bd6d` | Framework and journal | 4, 7 | 600, 600 | 16.67, 16.67 | 16.88, 16.87 |
| `7a8ca90` | None | 2, 5 | 595, 600 | 16.67, 16.67 | 17.04, 16.90 |
| `7a8ca90` | Framework and journal | 3, 8 | 600, 600 | 16.67, 16.67 | 16.89, 16.92 |

All eight medians rounded to 16.67 ms. With the DLLs active, the 95th percentile ranged from 16.87 to 16.92 ms across both revisions. The earlier increase did not recur in this matched workload. Two runs per condition at a 60 Hz cap leave small costs and heavy event traffic unresolved.

## Asset priority on Windows x64

The winning ESP record still chooses the logical path. F11 decides where the game reads that path. Among enabled F11 packages supplying the same path, the alphabetically first manifest ID wins. The package directory name does not affect that choice.

A private ESP changed the equipped Rough Leather Shield's icon to the gold icon from the stock texture BSA. The test opened the inventory once, changed priority by controller and kept the same shield row visible while disabling and re-enabling the package. A second run added a green loose DDS at that path. A third gave the ESP a path available only from the package. Each row below describes what the inventory displayed after closing F11.

| Files available at the ESP's path | Prefer F11 mods (default) | Prefer game assets | Package disabled | Package enabled again with F11 priority |
| --- | --- | --- | --- | --- |
| Package and stock BSA | Package color | Archived gold icon | Archived gold icon | Package color |
| Package, newer loose DDS and stock BSA | Package color | Loose green icon | Loose green icon | Package color |
| Package only | Package color | Package color | Engine's missing-texture color | Package color |

The visual regression compares screenshot pixels, including the archived icon before and after disabling the package. The CTest fixture separately covers ID tie-breaking, staged edits, reload after adding or deleting files, restart-bound C++ and Luau package activation, failed-package exclusion, and persistence across launches. The game regression needs a portable Windows QA build, the existing apparel-page `F11 Smoke.ess` save, Python with Pillow, and a new output directory large enough for a copy of Data. Run `python -I toolchain/tests/native-mods/asset_game.py <qa-game-directory> <new-test-directory>`. [Visual regression](../toolchain/tests/native-mods/asset_game.py) and [host regression](../toolchain/tests/native-mods/asset_overrides.py)

## Live asset changes on Windows x64

| Owner | What changes while it is in use |
| --- | --- |
| Model loader | Drains queued model work, releases attached static and miscellaneous references sharing each affected NIF, drops unused cache entries, and reacquires the models. The test changes the mesh of the same placed lockpick between its stock NIF and the gold coin NIF. |
| Audio manager | Invalidates matching decoded WAVs and missing-file entries. A successful replacement keeps the existing sound ID and registration, maps the playback cursor to the replacement duration and retains playback settings. A failed replacement leaves the current buffer available. |
| Native interface | Tracks which prefabs each menu actually read. Inventory, Magic, Stats, main HUD and info HUD can rebuild through their native constructors. The code defers during a mouse press on the affected tree or a fade-out. It restores depth, visibility and a named focus target when available. Missing includes and a mismatched root menu class retain the displayed tree. Modal interactions finish on their existing tree. |

The Windows game regression stages private copies of the player's data. It changes priority in both directions and disables the package with the inventory open. The test reads a marker from the live inventory tree and checks controller focus, the placed reference's ID and model bounds, and the WAV buffer size and advancing playback cursor on the same handle. A shared prefab exercises all five supported menu factories. The same lockpick measured 7.17, 1.94 and 7.17 units in radius as its source changed. The sound kept playing while its buffer changed from 880,000 to 1,144,000 bytes and back. An unavailable prefab left the shield selected in the working inventory. Run `python -I toolchain/tests/native-mods/resident_assets.py <qa-game-directory> <new-test-directory>` with the same QA game and save used for the texture regression. [In-game regression](../toolchain/tests/native-mods/resident_assets.py)

The extended Windows fixture changes a player shield, a playing MP3 voice and the active soundtrack. It checks that the same voice handle advances through differently sized buffers, and that an open container and dialogue retain their owner as a root layout value changes from 45 to 12 and back. Equipped parts use typed storage for all sixteen biped slots on x64. A separate pass switches a passive rat's skeleton and idle keyframe between the package and the archive using copies of the stock assets. It checks that the same live reference has a physical bounding box again after each reload. Standing non-player actors use the native detach and queue path. The player, mounted actors, combatants and actors in active interactions retain their rigs. Run `python -I toolchain/tests/native-mods/interaction_assets.py <qa-game> <new-test-directory>`. [Interaction and rig regression](../toolchain/tests/native-mods/interaction_assets.py)

## Shared actor and world queries

Both C++ and Luau packages can request active NPCs and creatures by minimum process tier, or nearby references by exact 3D radius from the player or another loaded reference. Filters include NPC, creature, actor, hostility to the center, four-character base type, exact base ID, and minimum process tier. Actor queries additionally support parent cell. The game shares immutable result rows across packages and languages for one frame. Process queries read only the tiers requested so far. Nearby queries share one spatial index across centers and filters, and reuse hostility evaluations for overlapping searches. The first nearby lookup in a frame pays for collecting the currently attached references. Iterating a large result still costs time per row. [Native query API](../sdk/native/README.md#querying-active-actors-and-nearby-references) and [Luau examples](../sdk/luau/README.md#querying-the-world-every-frame)

### Windows performance measurements

Each figure is a 95th percentile. The synthetic tests use an optimized host over 240 frames. The game measurements use a Debug build with the F11 Smoke save. Burst numbers cover all 100 calls.

| Work measured | Windows x64 p95 |
| --- | ---: |
| First filtered MiddleHigh+ request in a 32,768-actor fixture | 258 µs |
| Next 100 identical process queries | 1.1 µs total |
| First radius-11 query in 32,773 objects, including building the index | 662 µs |
| Next 100 identical spatial queries | 0.9 µs total |
| 100 distinct centers using the same spatial index | 113 µs total |
| 50 native DLLs and 50 isolated Luau packages receiving frame callbacks and querying the same fixtures | 942 µs total |
| In-game MiddleHigh+ lookup with the spawned hostile rat | 10.4 µs |
| In-game first nearby query in the frame | 291.1 µs |
| In-game next 100 identical nearby queries | 13.5 µs total |

CTest checks the results against an independent full scan of moving references. It also verifies tier visits, one spatial build per requested frame, shared storage, bounded hostility evaluations, exact radius boundaries, stale views, and wall-clock regression budgets. Release gates allow 100 µs for 100 cached calls, 2 ms for 100 distinct centers and 5 ms for the full mixed-language callback batch. The separate real-save regression has a 500 µs gate for its 100 cached calls. It verifies a spawned lockpick and the same rat in the hostile-radius and active-creature results. Run it with `python -I toolchain/tests/native-mods/query_game.py <qa-game> <actor_query_probe.dll> <new-output-directory>`. [Query tests](../toolchain/tests/native-mods/actor_query_perf.cpp) and [game regression](../toolchain/tests/native-mods/query_game.py)

### Native framework reload

Managed native packages opt in with `live=framework` and an unload callback. The host replaces a provider and participating downstream consumers together, including optional consumers bound to that provider. Each generation owns its module image. A failed candidate restores the prior registrations and DLLs. A legacy consumer of the framework makes the group restart-only. The Windows regression swaps a real provider DLL, forces a consumer failure, verifies recovery and checks teardown order. [Author contract](../sdk/native/README.md#reloading-a-native-framework) and [transaction regression](../toolchain/tests/native-mods/framework_reload.py)

## Live diagnostics on Windows x64

December 5, 2026. Two independently reloadable SDK examples consume the new activity, actor details, projection, panel and shortcut interfaces. The host measures completed executions and supplies data. The examples own the presentation, filtering, ranking, pagination and visibility. Both C++ and Luau can use the services. [Installation, controls and SDK contracts](../sdk/native/README.md#script-activity-and-actor-inspector) · [Luau example](../sdk/luau/README.md#diagnostics-and-overlays)

- **Script Activity** opens with F10. Ctrl+F10 swaps descending self ms/s and calls/s. Shift+F10 pages through the entire ranked sample. The engine measures accepted script runs and mod frame/event callbacks. Nested measured calls charge their own time. Consumers share one completed window, and recording ends after a frame with zero readers. The default view covers game scripts and Luau callbacks. Native callbacks are an F11 option. [Timing implementation](../src/NativeMods/Activity.inl) · [Profiler package](../sdk/luau/examples/script-activity)
- **Actor Inspector** opens with Alt+F10. It uses the shared loaded-world query, projects each attached actor's scaled height above its position and reads details for anchors inside the camera frustum. The game supplies current vitals, eight attributes, and the running package's type, ID and editor name. The package chooses compact or expanded labels. Labels can show through scenery and may overlap in crowds. [Game adapters](../src/NativeMods/GameDisplay.inl) · [Inspector package](../sdk/luau/examples/actor-inspector)
- **Input and rendering** use the existing F11 preferences and RmlUi renderer. Chord presses are sampled before Oblivion synthesizes its run modifier. The player can rebind each action through its package, clear with Backspace, or cancel with Esc. A separate noninteractive RmlUi context retains elements by package and panel ID. Text changes rebuild the affected content. Moving an actor adjusts its panel position. F11 takes visual priority. [Panel renderer](../src/Port/SettingsUI/Panels.inl) · [Binding editor](../src/Port/SettingsUI/ModBrowser.cpp)

### Diagnostics verification

The Windows x64 host suite passed all ten CTest cases. The tool fixture loads the actual DLLs alongside a Luau consumer. It checks exclusive nested timings, count and time ordering, full-list paging, optional native callbacks, shared frozen Luau samples, projection before inspection, attributes, rebinding, managed reload and world invalidation. With both displays hidden it checks zero recording, scans, inspections and panel submissions. In 120 batches of 1,000 empty instrumented scopes, the release host measured 0.40 µs per batch at p95 while dormant and 48.60 µs while recording. These numbers describe the timing hook alone. [Host regression](../toolchain/tests/native-mods/diagnostics.cpp)

The Vulkan game loaded a private copy of the smoke save and spawned an Imperial Watch NPC and a sheep in the testing hall. Final back-buffer captures verified the profiler bars, both labels together, independent toggles, and camera-relative motion. F11 navigation changed the inspector chord to Alt+F8 and enabled its attributes. A fresh game process started hidden, ignored the previous chord and displayed both expanded cards with the saved chord. The test uses virtual input through the game's keyboard poll. [Visual regression](../toolchain/tests/native-mods/diagnostic_game.py)

| Settled scene | Frames | Median frame time | p95 frame time |
| --- | ---: | ---: | ---: |
| Both overlays hidden | 360 | 16.666 ms | 16.734 ms |
| Both overlays visible, two expanded labels | 360 | 16.667 ms | 16.760 ms |

The benchmark alternated three visible and hidden periods with a fixed camera and AI paused. Frame pacing held at about 60 Hz. This measures delivered frame times in the two-actor scene. Uncapped rendering cost, dense crowds, physical keyboard testing and other platforms remain open. To reproduce, use Python with Pillow, a portable Windows QA game with both installed tools and `Saves/F11 Smoke.ess`, and a fresh output directory outside the source game. The runner copies the QA data to that directory.

```powershell
python toolchain/tests/native-mods/diagnostic_game.py build/native-mod-test/game build/native-mod-test/diagnostics-run --benchmark
```

## Path Grid Viewer

The source-only Luau package starts hidden. Press F7 during play or rebind it under F11 → Mods → Path Grid Viewer. Red points are ordinary path nodes. Blue points mark routes that actors prefer for travel. Yellow lines show the actual connections. The Luau mod builds world-space markers and lines, so size, perspective and occlusion come from the scene camera. [Luau package](../sdk/luau/examples/path-grid-viewer/res/main.luau) and [Construction Set guide](https://cs.uesp.net/wiki/Edit_Cell_Path_Grid)

The viewer reads the loaded graph through `viblivion.navigation@1.0`. Luau supplies the marker shape, colors, disabled-point wireframe, links, linked-reference boxes and page scheduling. The separate `viblivion.world-draw@1.0` service accepts colored triangles and lines from any package. Matching group revisions retain their existing geometry. The stock `TPG` console command draws its own view independently. [Navigation contract](../sdk/native/include/viblivion_navigation.h) and [drawing contract](../sdk/native/include/viblivion_world_draw.h)

The host no longer publishes the prototype drawing service from `0312dc3f`. Packages that required it must migrate to navigation and world drawing. The TES cell-loading and path-grid renderer sources were restored to their versions from before that commit.

The independent [Path Edge Probe](../sdk/luau/examples/path-edge-probe/res/main.luau) uses F8 to remove and then restore a connection in the player's current cell. It chooses the nearest segment when the player's world-space anchor is available. Its only navigation write goes through `viblivion.navigation-edit@1.0`. The viewer sees the change on its next snapshot. The probe has no drawing import. F11 can disable and re-enable it in the same menu visit. Disable restores a cut immediately when its original cell is attached. If it has streamed out, only cleanup retries until the cell returns. A new save or replacement grid invalidates the old edit. The viewer, both native diagnostic overlays and the bundled journals also opt into immediate callback suspension. [Lifecycle regression](../toolchain/tests/native-mods/diagnostics.cpp)

The [Windows game regression](../toolchain/tests/native-mods/path_grid_game.py) builds disposable ESPs that add, override and delete TestingHall's path grid. It captures F8 removing and restoring an edge while F7 stays on, independent edits made through OBSE, and travel between that interior and AnvilExterior02. Run `python toolchain/tests/native-mods/path_grid_game.py <portable-game> <new-output-directory>` with the current executable and the F11 Smoke save. The [host regression](../toolchain/tests/native-mods/diagnostics.cpp) checks shared snapshots, shape dimensions, per-package retention, page boundaries and world unload.

Windows x64 verification on December 5, 2026 passed all ten host tests. In the two-point ESP fixture, F8 removed all 362 yellow connection pixels while both red markers remained. Restoring the edge brought back 362 yellow pixels. On the three-point override, the cut left the other connections visible. With the Luau viewer hidden, toggling the stock `TPG` console command samples the current connections.

## Ordered gameplay callbacks

The desktop mod host exposes `viblivion.actions@1.0` to C++ and Luau. Packages can participate in cast, health damage, death, consume and pickup transactions and in the shared spell-cost calculation. The C++ spell discount now owns its eligibility and cost formula. The Strength carry example now uses its own Luau calculation and package setting. The host keeps ABI 1 scale providers working. [Action SDK and semantics](../sdk/native/README.md#ordered-gameplay-callbacks) · [Current discount](../sdk/luau/examples/spell-discount/res/main.luau)

The host regression passed sequential edits across C++ and Luau packages, subscriber failure isolation, cancellation, read-only After hooks and vendor quantity edits. In the Windows x64 game regression, one NPC survived both lethal damage and a direct `Kill` at 100 health while an unprotected NPC died. A spell priced at 8 consumed exactly 3 magicka after a cast-specific edit. The save also exercised fire damage, potion use, ground pickup and Take All. In Rindir’s barter menu the player kept 10,000 gold when a mod vetoed the purchase of a placed Green Robe Hood, spent 2 gold when the mod allowed it, retained the hood on a vetoed sale and received 1 gold on the allowed sale. The game delivered one pickup transaction to the mod for each completed trade. Linux, macOS and Switch remain unverified. [Host regression](../toolchain/tests/native-mods/live_controls.py) · [Windows game regression](../toolchain/tests/native-mods/action_game.py)

### Editable actor, magic, record and inventory systems

Desktop actions 1.1 adds ordered carry capacity, skill-use XP and fatigue recovery calculations. Magic resolves a separate mutable effect per recipient and reports the defense or application outcome. Equipment reports the actual worn stack, and the merchant menu uses the accepted quote when it pays or charges gold. The records service exposes loaded item and spell forms with package-owned field overrides. Disabling a package reveals the next layer, including the winning ESP when no override remains. [SDK contracts](../sdk/native/README.md#editable-calculations-and-transactions) · [Cross-language regression](../toolchain/tests/native-mods/editable.py)

The Windows x64 host suite passed all 13 tests. A real C++ package and a Luau package composed a 100-unit capacity into 225. Clearing a field, disabling a layer, a failed script reload and a retiring framework all preserved the correct winning values. The 100-mod frame measured 4.00 ms at p95 against the existing 5 ms gate in the final serial suite. An earlier run overlapping a game build measured 7.17 ms. [Host fixtures](../toolchain/tests/native-mods/editable.cpp)

In the Windows QA save, a Luau mod found an ESP-created armor form, edited and cleared weight, and exercised gold value, weapon damage and spell base cost. A two-effect spell healed 33 health after the mod changed an instant effect to 11 health per second for three seconds. Its sibling was vetoed. The same wearable stack kept its ID across equip and unequip, including a veto before each successful change. Rindir charged 37 gold for a hood and paid 11 for it. Both vetoed transactions preserved the gold and hood counts. The harness exercises effect application and cancellation. Forced reflection, absorption and full resistance still need dedicated in-game coverage. [Windows game fixture](../toolchain/tests/native-mods/action_game.py)

### Actor and spatial query follow-up

The 100-package test measures the entire frame, including the first active-actor scan, nearby filters, C++ and Luau dispatch, and 50 separate script VMs. Before the fix, two reproductions took 9.28 and 12.89 ms at p95. The shared lookups already took about 2 µs per 100 calls. Profiling showed that the slow frames spent time both rebuilding the world index and running callbacks. In the earlier failing spatial run, refreshing the index took 10.55 ms and querying 100 distinct centers took 2.34 ms. The 256-unit grid squares required checking many distant candidates for an 11-unit search.

The engine still scans the requested tiers and attached references each queried frame. It now sends rows in batches, checks complete records before reusing them, and rebuilds the ID or spatial links when membership or grid positions change. The spatial grid uses 64-unit squares. Actor filters can reuse an exactly verified snapshot, and a changed snapshot can reuse the output allocation. Luau uses tagged view objects and invokes the registered frame function directly under its existing execution budget. [Actor cache](../src/NativeMods/ActorQueries.h) · [Spatial cache](../src/NativeMods/NearbyQueries.h) · [Luau binding](../src/NativeMods/Luau/Runtime.cpp)

Five consecutive complete Windows Release suites passed all ten tests each. The mixed workload verified updated positions in all 50 C++ and 50 Luau packages through frame 240. A separate run inside each spatial test replaced all 32,768 non-player reference IDs on every frame. All times below are p95 ranges across the five suites. [Timing gates and correctness fixtures](../toolchain/tests/native-mods/actor_query_perf.cpp)

| Workload | Measured p95 | Limit |
| --- | ---: | ---: |
| Full frame with 100 packages | 1.09–4.15 ms | 5 ms |
| First nearby query among 32,773 references | 0.73–3.37 ms | 10 ms |
| 100 identical nearby queries | 1.4–1.7 µs | 100 µs |
| 100 distinct nearby centers | 70–235 µs | 2 ms |
| Full ID and spatial rebuild after replacement | 0.79–2.56 ms | 10 ms |

The Windows x64 Debug game loaded the F11 Smoke save with 1,897 active actors. A spawned hostile rat appeared in both the enemy-radius query and the active-creature query, and the placed lockpick appeared in the object query. The first actor and spatial queries measured 38.5 and 845.5 µs at p95. The next 100 shared nearby calls took 27.5 µs against the in-game 500 µs limit. [Live game regression](../toolchain/tests/native-mods/query_game.py)

## Framework bindings and authored F11 pages

Native frameworks can attach named Luau functions to their published service. A consumer declares its dependency by service ID and ABI version. The host checks the selected provider and copies primitive values, arrays and records across the VM boundary. World Notebook uses the C++ World Framework through this interface. Both SDKs can now compose the F11 inspector with sections, status, progress, action buttons, editable names and existing settings in author order. The host tests exercise independent packages, version and type mismatches, page updates, persisted edits and failed-reload recovery. [Framework tests](../toolchain/tests/native-mods/framework_luau.py), [page tests](../toolchain/tests/native-mods/mod_page.cpp) and [World Notebook](../sdk/luau/examples/world-notebook)

All 12 Windows x64 host tests passed. In the Debug game with the F11 Smoke save, two controller presses moved the live bar from 0/5 to 2/5. The controller canceled and accepted text edits, keyboard input appended and erased characters, and closing F11 saved the journal name and goal. A separate 45-line read-only page scrolled down to its final bar and back up using the D-pad. The visual test uses an isolated game directory. [In-game regression](../toolchain/tests/native-mods/mod_page_game.py)

## Next work

1. Extend rig replacement to the player, mounted actors, combat and ragdolls. These owners retain bone pointers, active controllers and physics attachments. Structural dialogue and container XML changes take effect when the interaction next opens. Exercise spatial audio on a moving reference and preservation of active spell selection separately.
2. Run the desktop SDK and game on Linux and macOS when available. Linux verification is deferred. Switch still needs package discovery rooted under the SD game directory, built-in service registration, and script, memory and save-lifecycle tests on hardware. [Switch startup guard](../src/NativeMods/NativeMods.h)

## Work log

- December 4, 2026 — merged the verified F11 changes into local and remote main, verified Rider's main solution path, and created the mod-system branch in the existing linked worktree.
- December 4, 2026 — added package discovery, dependency ordering, the native SDK, example modules, game event integration and executable regression tests.
- December 4, 2026 — verified the Windows gameplay and co-save paths in an isolated installation, including recovery when an add-on's required framework version was unavailable.
- December 4, 2026 — implemented the Windows author SDK milestone on the feature branch and exercised the new-game, ESP reorder and frame-time checks.
- December 4, 2026 — switched native framework dependencies to service IDs and versions while retaining the package-qualified ABI. Re-ran the Windows SDK suite, real provider swap, incompatible-major case, co-save fixtures, New Game, OBSE scripts, ESP-order and frame-time checks.
- December 4, 2026 — added and verified the first built-in game service. The combat journal reads actor snapshots through the same versioned import API used for community frameworks.
- December 4, 2026 — bundled Luau, added runtime delegation and shipped a source-only combat journal example. Verified it beside the C++ journal through damage, save, reload and New Game on Windows.

- December 4, 2026 — added F11 package controls, the versioned gameplay service and the two live gameplay examples. Verified with Windows CTest and a disposable in-game profile.

- December 4, 2026 — matched the F11 Mods tab to the Dusklight package browser, added selected-package logs and reload, and exposed package-owned options to both SDKs.
- December 4, 2026 — added package asset lookup, the F11 priority option and selective file-texture refresh. Verified the package, loose, BSA and missing-file cases against the same visible ESP-selected inventory row on Windows x64.
- December 4, 2026 — extended live asset priority to placed static and miscellaneous models, buffered WAV effects, and five native menus with tracked prefab dependencies. Added Windows game regressions for replacement, fallback and retained controller focus.
- December 4, 2026 — shipped shared per-frame process and radius queries for C++ and Luau on the feature branch. Added a brute-force reference test, native and script package load tests, timing gates and a Windows save regression with a spawned hostile creature and placed object.
- December 4, 2026 — added opt-in transactional C++ framework reload and extended Windows live resource handling to equipment, eligible creature and NPC rigs, MP3 voice, soundtrack and open interaction-menu styling.

- December 5, 2026 - added framework-provided Luau bindings and authored F11 pages. Verified the separate World Framework and World Notebook packages together in the Windows host suite and in-game.
- December 5, 2026 - added editable actor calculations, per-recipient magic, layered record fields, equipment transactions and barter quotes for C++ and Luau. Migrated the Strength example and added host and in-game regression coverage.
