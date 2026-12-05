# Dusklight’s mod architecture in the Oblivion port

**Feasibility assessment · December 4, 2026.** Oblivion source revision `f86c29160b025e7d75ed713e9b51c565ab0e7bca`. Dusklight reference revision `77705f8bb95ef7b7dca4675b149c4bcb6a48da34`. The [companion study](dusklight-modding-engine.md) describes Dusklight on its own.

## Verdict

**C++ framework mods are a strong fit now.** Oblivion already calls extension code from its startup, frame, gameplay and save paths. A framework could publish a versioned API, a second independently distributed C++ mod could require it, and an ESP could supply the actual quests, actors or items. The missing pieces are a loader for external native modules, an API designed for separately built binaries, dependency ordering and a small set of Oblivion services. None of those requires making every game function hookable. [Existing extension manager][pm] · [Game integration points][hooks] · [Dusklight service contract][dapi]

For **one engineer familiar with this port**, budget **1–2 engineer-weeks** for two C++ mods working inside the Windows game, **4–7 weeks cumulative** for a usable Windows SDK, and **7–13 weeks cumulative** for a tested Windows/Linux/macOS SDK. A broad desktop system including Luau, overlays, selected native function hooks, limited live reload and renderer/UI services is **27–55 engineer-weeks** under the scope below. A downloadable native plugin system for Switch and compatibility with original 32-bit OBSE DLLs are separate projects. [Effort breakdown](#effort-and-sequencing)

**Recommended first deliverable.** Ship a startup-loaded framework and add-on against a small C ABI. Give them a real game event and a form lookup, run an existing ESP and OBSE script beside them, and require a restart to change the native mod set. That would deliver the feature people are asking for and establish a measurable baseline before committing to the expensive features.

## What the checkout and a Windows probe establish

| Check | Result | Implication |
| --- | --- | --- |
| Followed startup into OBSE | `WinMain` calls `OBSEHooks::Init`. Inside it, command-table initialization calls `g_pluginManager.Init()` **before** core serialization, thread-local data and the event manager finish initializing. The plugin manager walks a linked list populated by `OBSE_REGISTER_EXTENSION` and sends post-load messages. | There is already a place to discover code. Expose separate registration and game-ready phases. An add-on that registers native events during the current early load callback can run before the event registry exists. [Startup][maininit] · [OBSE initialization][obseinit] · [Command table][commands] · [Event registration][events] |
| Traced existing game integration | A source scan found **77 calls to 58 distinct `OBSEHooks::` names across 29 files** in `src/Oblivion` and `src/TESShared`. Examples include activation, magic application, health damage, frame housekeeping and save/load. The count includes internal helpers alongside events. | These are real points to inspect for services. Each proposed callback still needs its own timing, inputs, thread and ownership contract. [Hook declarations][hooks] · [Activation call site][activate] · [Damage call site][damage] · [Save/load integration][saveload] |
| Inspected the existing Windows release executable | Local `build/x64/Oblivion.exe` is AMD64 PE32+ with export-directory RVA and size both zero. The local linker map still names routines such as `Actor::HandleHealthDamage`. This was inspection of the existing binary, without rebuilding it from the pinned commit. | A debugger can know a name that a plugin cannot import. Passing function tables from host to plugin works without exporting the executable’s game functions. Direct game linking would be additional build work. [Windows linker flags][winbuild] · [CMake link settings][cmake] |
| Built and exercised two separate C++ DLLs | With the MSVC x64 toolchain recorded by this checkout, two temporary DLLs compiled against the **unmodified pinned Dusklight SDK headers**, using C++20, `/O2 /Gy /MT` and `/OPT:REF /OPT:ICF`. A small external test host inspected the real metadata records. The unbound consumer returned `MOD_UNAVAILABLE`. The host matched the consumer’s 1.1 requirement to a 1.2 provider, initialized the provider first, and the consumer verified `7 × 3 = 21` through the provider’s function table. | This verifies that release optimization preserves the SDK metadata in these DLLs and that a required cross-mod call works with this toolchain. The test host performed the matching. Oblivion’s executable, a real game event, the full dependency solver and the other platforms were outside this experiment. [SDK declarations][dservice] · [Native metadata layout][dapi] |

## Which parts transfer

| Dusklight capability | Fit for Oblivion | What to carry over or build |
| --- | --- | --- |
| Native packages and SDK | **High** | Reuse the small service ABI and metadata patterns. Start with a manifest, stable package ID, platform/architecture tag and an unpacked directory. Build a loader for this port and a standalone author template. A ZIP, installer and catalog can come later. [Tested SDK macros][dservice] · [Dusklight package selection][dpackages] |
| One C++ mod requiring another | **High** | Import a service by ID, exact major and minimum minor. Initialize providers first. Detect missing required imports, duplicate providers and required cycles before activation. Optional imports can be absent. Today OBSE offers name/version queries and messaging, while `QueryInterface` switches over five built-in interfaces. It has no general registry for third-party exports. [Oblivion plugin interfaces][pm] · [Dusklight dependency graph][dgraph] |
| Gameplay events and form queries | **High for selected operations** | Wrap existing event sources and `TESForm` lookups. Publish typed events with documented timing. Use handles and copied values at the plugin boundary. Compiled engine types can stay private. [Event dispatch][events] · [Form lookup and IDs][forms] |
| Records, quests, actors, dialogue and placement | **Strong existing alternative** | ESM/ESP files already express content and their master dependencies. `TESDataHandler` verifies masters, assigns compile indices and loads forms through its form-type factory. A framework can query or augment that content. Dusklight’s actor-profile, stage-record CRC and message-flow formats would duplicate a different game’s data model. Adding a genuinely new native form type would require work across the factory, loading and persistence. [Compile and resolve masters][tesdata] · [Form factory][factory] |
| Asset packs and overlays | **High for startup path overrides, partial for live swaps** | Loose files and BSA members already serve textures, models and sound. `FileFinder` handles existence, opening and listing. Archive invalidation settings affect results. Optional package overlays should specify precedence across those paths. Background model jobs and caches require a separate policy for already-open assets. [File lookup][finder] · [Archive invalidation][archive] · [Model cache][model] |
| Persistent config and save state | **Good bridge, different identity schemes** | Reuse the existing save, preload, post-load, rename and delete notifications. Existing `.obse` records are identified by opcode base. For new service-only mods, use a separate sidecar keyed by stable package ID or specify a backwards-compatible extension of the existing format. Preserve existing records and remap saved form references when content load indices move. [Co-save records and remapping][serialize] · [Saved mod list][internalser] · [Game save callbacks][saveload] |
| Luau or other script runtimes | **Feasible after services** | A runtime can itself be a native provider. Port the VM and bind only the agreed Oblivion services. Existing TES scripts and OBSE opcodes already serve existing content. Luau would add a portable language for new mods, including on a build with a bundled runtime. Test callback budgets, memory, error isolation and binding ownership. [Dusklight runtime contract][druntime] · [Luau embedding and sandbox guidance][lua] |
| Native game headers and broad function hooks | **Possible, weak first milestone** | Make selected source-level callbacks first. Direct game imports or name-based hooks require an intentional export surface, matching build symbols, a game ABI policy and platform-specific coverage tests. Retail address annotations already in the reconstruction describe older binaries. The Windows release folds identical code, and the port deliberately aliases some reconstructed functions. [Build and linker options][winbuild] · [Reconstruction aliases][aliases] · [Dusklight symbol generation][dsym] |
| UI, graphics and author tooling | **Reusable ideas, new implementations** | A settings or diagnostics panel could use Oblivion’s XML/tile menus. Graphics would need a contract for this Vulkan RHI, its worker threads and GPU resources. Dusklight’s WebGPU callbacks and game-specific services have different types and lifetimes. A downloadable catalog adds a separate distribution and maintenance workload. [Menu loading][menu] · [Oblivion RHI][rhi] · [Dusklight graphics contract][dgfx] |
| Disable/reload during play | **Limited by existing lifetimes** | Data re-read, resetting a script VM and unloading a native DLL are three different features. OBSE command slots store function pointers and strings from the registering module. Messaging, save and deferred event callbacks can also outlive a call. Native unload needs explicit ownership, cancellation and dependent teardown. [Command slots][commandptr] · [Listeners][pm] · [Deferred callbacks][events] · [Dusklight lifecycle][dlife] |

**Direct source reuse is concentrated in the SDK.** The service header, import/export records, version checks and provider/consumer examples are candidates for adaptation with little engine coupling. The Windows experiment exercised that exact boundary. Dusklight’s loader and registry also use project-specific mod state, logging, Borealis utilities and newer C++ library facilities. Its overlay implementation calls Aurora’s DVD API. Oblivion’s main CMake target uses C++14, while its RHI already has a separate C++17 target. A small isolated C++20 component for metadata and loading is consequently a better fit than changing the language level or importing Dusklight’s whole dependency stack into the game. [Dusklight registry][dregistry] · [Dusklight overlay implementation][doverlay] · [Oblivion build targets][cmake]

## A concrete C++ framework for Oblivion

A useful first integration would be a **combat event framework** and an independently built **combat journal** add-on. It exercises framework dependencies, a real engine event and an operation meaningful to mod authors.

1. The framework publishes a service such as `example.combat.events` at version 1.0. The journal declares it as required in metadata readable before either mod initializes. The host discovers both modules, selects the matching provider, and supplies its table to the journal. File enumeration order must not affect the result.
2. During registration the framework publishes its API. Once OBSE’s event subsystem is ready, it subscribes to health-damage notifications. Game data access gets a later ready notification after the active ESM/ESP files have compiled successfully. Handlers receive an actor identity and copied event values, with an explicit main-thread rule. The journal can resolve a display value when the actor is valid. [OBSE initialization order][obseinit] · [Main data load][maindata] · [Existing damage event][damageevent]
3. Use the existing notification for **observation**. On the player’s ordinary game-damage path, `GameModActorValue` applies the difficulty adjustment and changes the actor value before `HandleHealthDamage` runs. An API promising to *modify incoming damage* needs an earlier source-level callback and coverage of player/NPC, magic, script, difficulty and lethal-hit paths. Simply letting mods edit a copy of the existing event’s damage value would falsely promise a gameplay change. [Player damage sequence][playerdamage] · [Actor health/death handling][damage]
4. If the journal package also includes an ESP, its masters still follow TES load order. A native service dependency orders native code. A declared content dependency can be checked in the data-ready phase against loaded filenames, before enabling features that use those records. Existing compiled scripts continue to refer to their assigned opcodes. Permanent IDs must survive a change in package discovery order. [Plugin selection][plugins] · [Content compile indices][tesdata] · [OBSE opcode and save contract][papi]

For a public SDK, the boundary should use fixed-width types, size/version-tagged structures, opaque mod and form handles, and an explicit rule for who frees memory. A provider owns its function table for the declared lifetime. Each registered callback needs an owner. If initialization fails after registering anything, unwind those registrations before activating downstream consumers. The present manager pops a failed plugin from its list, but commands, listeners and serialization callbacks live in other tables. A single registry entry cannot roll those back on its own. [Current load failure path][pm] · [Command storage][commandptr] · [Serialization callbacks][serialize]

## Effort and sequencing

These are planning estimates, in **five-day engineer-weeks** for one experienced C++ engineer familiar with this reconstruction, with a working build, original game data and test saves available. They include implementation, integration tests and brief SDK documentation. The DLL probe is complete and is outside these estimates. The ranges for lifecycle, platform work and public API design are engineering judgment, without timed production implementation.

| Milestone | Increment | Cumulative | What counts as done |
| --- | ---: | ---: | --- |
| Windows in-game proof | 1–2 weeks | **1–2** | Load a framework DLL and an add-on DLL from separate mod directories through the actual game. Resolve a required version, deliver a real event, reject an incompatible provider with an actionable log, and run a baseline ESP/OBSE script. Restart to change the native set. |
| Windows SDK for authors | +3–5 weeks | **4–7** | Deterministic dependency sorting, required/optional imports, cycle and duplicate diagnostics, startup rollback, log/config, form lookup and a small event API. Include an out-of-tree CMake template, provider/consumer samples, a save compatibility test and fixtures for failure cases. |
| Desktop release | +3–6 weeks | **7–13** | Exercise Linux x86-64 and ARM64, macOS ARM64, release packaging, dependency paths and platform-specific lifetimes. Build an independent add-on from the published SDK on each target and exercise it in the game. [Existing release matrix][ci] |

The three phases are cumulative. The following are optional additions **after** the desktop baseline. Each range assumes the small first release above and one defined, testable scope.

| Additional capability | Increment | Major uncertainty |
| --- | ---: | --- |
| Portable Luau runtime with bindings for the first services | 3–6 weeks | VM lifecycle, resource accounting and correct behavior when a script errors inside a game callback. |
| Packaged assets, startup overlays and local enable/disable UI | 3–6 weeks | BSA/loose-file precedence, existence/list/open consistency and player mod-manager workflows. Restart applies changes. |
| Live reload for a defined set of supported registrations | 4–8 weeks | Outstanding callbacks, open assets, dependent mods, and state rollback. Opt in only after each service can detach cleanly. |
| Direct game ABI and native hooks for one tested set of desktop targets/functions | 6–12 weeks | Platform exports, symbols, optimization, ABI versioning and profiling. Expanding toward arbitrary functions has open-ended cost. |
| A richer UI API and a first renderer extension point | 4–10 weeks | Agreement on render stages, frame/thread ownership and when GPU work has finished using mod-owned resources. |

That adds up to **27–55 engineer-weeks including the desktop baseline** if all five options are chosen. The arithmetic is a budgeting envelope. Schedule, service breadth and cross-platform debugging can move it substantially. It covers a selected set of services and hook targets. A hosted mod marketplace, comprehensive native function coverage, general hot reload of ESPs or arbitrary third-party code, and downloadable Switch native modules require their own estimates.

## Platform and compatibility decisions

- **Windows x64 is the lowest-risk starting point.** The service probe passed. The game deliberately restricts default DLL search to its runtime directory and System32. The new loader should open the chosen package binary explicitly and scope its private dependencies without widening the process-wide search path. Use the MSVC build path as well as any CMake path the project supports. [DLL search setup][winloader] · [Windows build][winbuild]
- **Linux and macOS have viable native loaders.** The port’s Win32 compatibility wrapper strips the directory and translates a DLL basename before calling `dlopen`. A native package loader needs an exact platform path, plus an explicit policy for adjacent shared libraries. On macOS, test the same architecture and signing layout players receive. The repo’s macOS release job is manually enabled, so it needs explicit coverage. [POSIX wrapper][posix] · [Release packaging][packager] · [Build matrix][ci]
- **Switch can share the service contract.** The present build stubs `dlopen`, `dlsym` and the Win32 loader calls. A framework and add-on linked into the NRO can use the same interfaces. A bundled Luau provider could run downloaded scripts if ported and tested. Neither route establishes support for user-installed native libraries on the current Switch build. [Switch loader stubs][switch] · [Switch executable packaging][cmake]
- **Keep original mod and save compatibility explicit.** The game’s 64-bit process cannot load the old 32-bit OBSE plugin DLLs. A plugin with available source can be rebuilt or ported according to the engine internals it uses. Existing ESPs, BSA files, script command IDs and `.obse` co-saves already have consumers. Keep package IDs, native ABI versions, TES load indices and legacy opcode bases as distinct identities. A new framework should only need an opcode range if it actually exposes commands through that compatibility path. [Port compatibility statement][readme] · [OBSE extension contract][papi] · [Co-save record selection][serialize]

## What would change the estimate

Use the Windows proof to check game integration, then use the author SDK milestone to test the failure cases and compatibility matrix.

1. **Does initialization run at the right time?** Install two independently built mods in both filename orders. Confirm the same service resolution and event delivery. The proof should reject an absent or incompatible provider. For the author SDK, also test an optional import, duplicate export, required cycle and a provider that fails after registering a callback. An unrelated mod should keep working.
2. **Do existing mods and saves behave the same?** Use an isolated game-data profile and disposable copies of saves. Compare no native mods, framework alone, and framework plus consumer. Run the existing OBSE command smoke fixtures and a co-save round trip. Reorder two independent test ESPs and verify the add-on still resolves the intended form on load. Exact command IDs and a successful save/load matter more than a clean boot. [OBSE smoke generator][smoke] · [Co-save fixture][savefixture] · [Reference ID remapping][serialize]
3. **How expensive is the first real callback?** Test combat, a cell transition, a save/load and shutdown. Measure frame time with zero subscribers and with a journal subscribed, using the existing harness and representative saves. If deferred events can reach a stopped plugin, keep code resident and narrow the event contract before attempting live unload. If the callback chain and game-state checks pass, the Windows SDK phase has a credible starting point. [Existing game harness][harness] · [Deferred event delivery][events] · [Model worker lifetime][model]

The decision after that proof is whether authors need more *game operations* or more *engine internals*. Adding a documented event or form operation grows a portable SDK one feature at a time. Promising direct access to private classes and arbitrary compiled functions commits the project to managing its game ABI and compiler output across releases. Framework-to-add-on dependencies work on the smaller commitment.

[pm]: ../src/OBSE/PluginManager.cpp
[hooks]: ../src/OBSE/Hooks.h
[maininit]: ../src/Oblivion/Misc/Main.cpp#L4277-L4294
[obseinit]: ../src/OBSE/obse.cpp#L29-L74
[commands]: ../src/OBSE/CommandTable.cpp#L2048-L2069
[events]: ../src/OBSE/EventManager.cpp
[activate]: ../src/TESShared/TESObjectREFR.cpp#L7724-L7737
[damage]: ../src/Oblivion/AI/Actor.cpp#L3067-L3079
[saveload]: ../src/TESShared/TESSaveLoadGame.cpp
[winbuild]: ../toolchain/build_x64.py#L371-L414
[cmake]: ../CMakeLists.txt
[forms]: ../src/TESShared/TESForm.h
[tesdata]: ../src/TESShared/TESDataHandler.cpp#L1046-L1126
[factory]: ../src/TESShared/TESDataHandler.cpp#L2057-L2109
[finder]: ../src/TESShared/FileIO/FileFinder.cpp#L397-L468
[archive]: ../src/TESShared/FileIO/Archive.cpp#L1648-L1686
[model]: ../src/TESShared/ModelLoader.cpp
[serialize]: ../src/OBSE/Serialization.cpp
[internalser]: ../src/OBSE/InternalSerialization.cpp
[aliases]: ../src/LinkFixes.cpp
[menu]: ../src/Oblivion/Interface/Menu.cpp#L500-L538
[rhi]: ../src/RHI/README.md
[commandptr]: ../src/OBSE/CommandTable.cpp#L2059-L2137
[maindata]: ../src/Oblivion/Misc/Main.cpp#L2849-L2888
[damageevent]: ../src/OBSE/EventManager.cpp#L1038-L1052
[playerdamage]: ../src/Oblivion/AI/PlayerCharacter.cpp#L1094-L1118
[plugins]: ../src/Oblivion/Misc/Main.cpp#L6444-L6479
[papi]: ../src/OBSE/PluginAPI.h
[ci]: ../.github/workflows/release.yml
[winloader]: ../src/Port/SDL/PlatformSDL.cpp#L16-L44
[posix]: ../src/Port/Posix/Win32Posix.cpp#L1581-L1612
[packager]: ../toolchain/tools/package_release.py
[switch]: ../src/Port/Switch/include/dlfcn.h
[readme]: ../README.md
[smoke]: ../toolchain/tools/obse_smoke.py
[savefixture]: ../toolchain/tests/obse/cosave_check.txt
[harness]: ../toolchain/tools/harness.py
[dapi]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/api.h
[dservice]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/service.hpp
[dpackages]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/packages.cpp
[dgraph]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/depgraph.cpp
[druntime]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/runtime.h
[dsym]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/cmake/SymbolManifest.cmake
[dgfx]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/gfx.h
[dlife]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/loader.cpp#L581-L756
[dregistry]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/registry.cpp
[doverlay]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/overlay.cpp
[lua]: https://luau.org/sandbox/
