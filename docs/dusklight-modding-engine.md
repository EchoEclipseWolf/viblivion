# How Dusklight makes Twilight Princess moddable

**Research snapshot, December 4, 2026.** This is a source study of Twilit Realm’s Dusklight. The upstream `main` reference resolved to `77705f8bb95ef7b7dca4675b149c4bcb6a48da34`, dated October 20, 2026. Implementation links point to that revision or to the exact first-party mod revisions it includes. The examples below trace source code. Runtime behavior, performance and platform coverage were not independently play-tested. [Engine revision][revision] · [Upstream mod author’s guide][guide]

## Why so much native code is editable

Dusklight owns the build of a decompiled game. That gives it control over both ends of a mod interaction. It can change an archive reader so the next model load sees a replacement, put a callback inside the item-grant path, or build the executable so a native mod can intercept a game function. The original game assets still come from the player’s disc. The port supplies the places where a different asset, decision or piece of code can enter the running game. [Project overview][overview] · [Archive reader][arc] · [Item-grant call site][grant] · [Game build settings][build]

Consider three changes that might all look like “editing Link” to a player. A different tunic image can be a file in a texture pack. An outfit selector can be a Luau script that changes which model file the game opens. The Cosmetics mod changes the lantern’s glow after the game computes the light, by reaching into the native lighting and material state. Each change meets the engine at a different point, so each has different requirements for installation, compatibility and reload. [Texture registration][textures] · [Scripted model example][scriptguide] · [Cosmetics lighting hooks][coshook]

| What an author wants to change | Where the change enters | What determines its reach |
| --- | --- | --- |
| A movie, model, layout or texture | A disc path, archive member path or renderer texture key | The game must request the matching resource. Already-loaded objects have their own lifetime. |
| A configurable asset or settings panel | A Luau module calls selected host services | The script can use the operations its runtime binds. One source package travels across supported hosts with that runtime. |
| Dialogue, item rewards, actor placement or a render pass | A native plugin calls a versioned service for that subsystem | The engine defines the identity, timing, conflict rules and cleanup for that operation. |
| A hard-coded decision, calculation or visual effect | A native plugin uses game headers, accesses live data, or hooks a compiled function | Its binary must match the platform and relevant game ABI. The function must exist in an interceptable form on that build. |

All four routes use the same package format. A single native mod can combine the last two approaches with packaged assets. For the concrete differences, see [how two mods interact](#what-happens-when-two-mods-touch-the-same-thing) and the [first-party examples](#five-changes-traced-through-the-source). [Package and runtime guide][guide] · [Native game ABI][gameabi] · [Hook interface][hook]

## From a package on disk to an active mod

1. **Package.** A `.dusk` file is a ZIP with `mod.json` at its root. The required ID uses lowercase letters, digits or underscores with period-separated components. The display name, version, author, description and artwork are separate metadata. `res/` belongs to the mod, `overlay/` maps onto game paths, and `textures/` supplies renderer replacements. Native binaries live under `lib/<platform>/`, for example `lib/windows-amd64/mod.dll` or `lib/linux-x86_64/mod.so`. A script declares a runtime such as `dev.twilitrealm.luau@1.0`. A package can carry assets alongside either kind of code. Declaring a runtime and shipping native code in the same package is a load error. [Manifest parser][manifest] · [Native package inspection][natives] · [Package guide][guide]
2. **Discover and select.** The host scans the user mods directory (`--mods` can replace it) and platform-specific bundled directories. It also accepts unpacked directories containing `mod.json`. Entries in each directory are sorted by path. For duplicates of one ID, selection favors the higher parseable version, then the higher-priority search directory, then the earlier path. A parseable version wins over an unparseable one. Consequently a newer bundled copy can win over an older user copy. For different IDs, startup puts bundled roots before higher-priority user roots, then dependency sorting can move a provider ahead of its consumer. This distinction matters for every later-wins rule below. [Search roots][searchroots] · [Candidate selection][packages] · [Startup order][startup]
3. **Inspect code and dependencies.** The OS loads the platform module. The host requires `mod_meta`, `mod_ctx`, `mod_initialize`, `mod_update` and `mod_shutdown`, then parses the compiled metadata records for the loader ABI, service imports and exports, and declared hook targets. For a delegated script, the loader turns the runtime named in JSON into a required service import. Even an asset-only mod gets an identity, context and saved enabled setting. [Native metadata reader][natives] · [Mod discovery and activation][activate]
4. **Initialize.** The loader registers host services, sorts mods by dependencies, and determines which are enabled or suspended. It registers active static exports, resolves each mod’s imports and hook declarations, and invokes initialization with providers ahead of consumers. A provider can publish a previously declared service during its own initialization. An asset-only mod becomes active without a code callback. The host then synchronizes subsystem registrations such as the overlay list. [Startup sequence][startup] · [Dependency ordering][deps] · [Service registry][registry]
5. **Run and report errors.** The game loop ticks the loader. It enters the services’ frame-begin phase, applies pending lifecycle requests, updates active native and delegated mods, then runs frame-end work and notifications. Subsystem callbacks can also fire at the point where the game opens an archive, resolves a reward or records a frame. Lifecycle functions can return an error with an explanation. Caught exceptions and reported failures are attributed to the mod, and its services are withdrawn. Native libraries execute inside the game process, so this error reporting cannot isolate a native crash. [Game-loop call site][ticksite] · [Loader tick][tick] · [Failure handling][fail] · [Native authoring guide][guide]

## How native compatibility works

A service is a C-compatible function table. Its header carries the size and major/minor version. The caller passes an opaque `ModContext` that identifies the mod on whose behalf the call is made. C++ conveniences such as `DEFINE_MOD` and `IMPORT_SERVICE` emit records and pointer slots discoverable by the loader. Authors get typed wrappers, while the host and independently built plugins communicate through a defined binary layout. The context also lets services attribute logs, find bundle resources and remove registrations owned by one mod. [Core ABI][api] · [SDK declarations][sdkservice] · [Owned handles][slots]

| Compatibility check | What it protects | What happens across a change |
| --- | --- | --- |
| Loader ABI | The format and lifecycle contract understood by the native loader | The native metadata reader checks `MOD_ABI_VERSION` and rejects a mismatch. |
| Service ID, major and minimum minor | The operations a mod declared it needs | A different major is a distinct service. A provider can append fields in a minor release. A consumer targeting an older minor can check `SERVICE_HAS` and the function pointer before using a newer operation. |
| Game ABI epoch | Layouts of native game objects and virtual tables used by mods with `FEATURES game` | The SDK automatically imports `GameService`. Its major version, 2 at this revision, marks incompatible layout changes. It contains only a header. Service-only plugins can avoid that dependency. |
| Build identity for hook-by-name lookup | The mapping from a compiled symbol to its location in this executable | The host checks the embedded symbol manifest against the running image. If the manifest is missing, malformed or stale, by-name lookup is unavailable. |

The package’s display version serves a different purpose from these binary checks. Two mods with unrelated package versions can interoperate through the same service contract. Conversely, matching the game ABI epoch cannot guarantee that a gameplay assumption still holds. For example, a function can keep its signature while the code that calls it changes. [Loader ABI check][natives] · [Service compatibility contract][api] · [Automatic game import][gamefeature] · [Epoch definition][gameabi] · [Image validation][symbols]

**Mods can be providers.** One plugin can share a header defining its own service and export a function table. A consumer declares a required or optional import. Only one provider may register a given ID and major, and different majors can coexist. Both kinds of import normally establish initialization order. A required dependency cycle fails its participants. The loader can break an optional ordering edge to resolve a cycle, in which case the consumer cannot assume that provider has initialized. A runtime `get_service` lookup sees what is published at that moment and creates no ordering guarantee. This is also how a native plugin can supply a language runtime to other packages. [Dependency sorter][deps] · [Registry and deferred publication][registry] · [Runtime provider contract][runtimeabi]

## How a native mod reaches a compiled game function

**Direct calls and fields.** With `FEATURES game`, the SDK shares public game and JSystem headers and the engine’s layout-affecting compile definitions. Dusklight sets `PARTIAL_DEBUG` in that shared configuration so debug and release agree on relevant struct and vtable layouts. Its build also produces platform-specific exports and link stubs. On Windows the build scans objects, generates an export definition and produces an import library. A mod can call exported routines and follow typed fields on live objects. The code in Cosmetics that starts with Link’s lantern model, obtains its material and changes its colors is an actual example. [Shared build configuration][abiconfig] · [Windows exports][exports] · [SDK link setup][modsdk] · [Lantern material access][coshook]

**Finding a hook target.** The SDK accepts a function or member a mod can name in C++, or a symbol name with an explicit signature. The latter reaches some private and file-local routines that ordinary linking cannot address. Dusklight runs `symgen` after linking to embed a map made from the build’s symbols. A qualified display name is convenient when unique. A decorated name can distinguish overloads, and a source-file-qualified alias distinguishes two translation units with the same static function name. An ambiguous name fails lookup. The author is responsible for the signature of a by-name target. [Symbol-generation step][symbuild] · [Runtime symbol resolver][symbols] · [Hook declarations and naming][hookguide]

**Dispatching a call.** Multiple plugins can attach to one target. A typed SDK trampoline presents the arguments and return slot to the host dispatcher. Pre-hooks may inspect or edit arguments. A pre-hook can skip the remaining pre-hooks and the original/replacement body. Otherwise the selected replacement or original runs. Post-hooks can see and modify the result, including after a skip. A replacement can call the original through its saved callable. The host tracks which mod owns the active trampoline and can hand it off if that mod leaves while others still use the target. This lets two independent mods observe one function without either owning the game’s call site exclusively. [Typed SDK helpers][typedhooks] · [Dispatch implementation][dispatch] · [Hook handoff][handoff]

**Where coverage ends.** Compiler decisions affect which calls still reach a function entry. Code-mod builds adjust inlining, request patchable entries and, on relevant linkers, prevent identical functions being folded together. The host warns if a target was inlined into some callers. A hook on the remaining entry covers only calls that reach it. Symbol aliases can also share one entry. Supported desktop configurations can use funchook. Single-architecture Apple ARM64 builds can use gateways prepared during packaging. iOS/tvOS builds in this revision rely on the prepared targets for this mechanism. There is no measured percentage of all game behavior these facilities cover. [Compiler and platform configuration][build] · [Backend selection and inline warning][hookimpl] · [Platform selection][platform] · [Apple packaging][modsdk]

## Assets change where the game reads them

**Disc files.** On synchronization the overlay service walks active mods, turns each `overlay/` entry and runtime registration into a virtual disc path, and hands the list and open/read callbacks to Aurora’s DVD layer. For example, `overlay/Audiores/Stream/menu_select.ast` supplies a different title-screen stream. A runtime registration can supply a bundle file or a copied buffer at a disc path, including a new path. A mod may remove its registration by handle. An open read retains the content it needs while a later synchronization changes what future opens see. [Overlay implementation][overlay] · [Documented path examples][assetguide]

**Members inside archives.** The game often reads a container such as `res/Object/Kmdl.arc`, then asks JSystem for a member. Dusklight also changes `JKRArchive`. An override at `overlay/res/Object/Kmdl/archive/bmwr/al.bmd` supplies just the existing `archive/bmwr/al.bmd` member. The reader derives the member path, checks the overlay generation and retains older allocations so outstanding pointers remain usable. Two mods can therefore replace distinct members of one archive. The unit of replacement is still the whole member. New top-level virtual files and substitutions for members already indexed by an archive are distinct capabilities. [Archive path and lookup][arc] · [Archive resource ownership][archeader] · [Author’s example][assetguide]

**Renderer textures.** A pack can instead provide a Dolphin-style filename under `textures/`. The name describes dimensions, content hash, optional palette hash and format. The renderer can match the image wherever that key occurs. Directory layout inside `textures/` is for organization. The host recognizes PNG/DDS, handles mip sidecars and registers encoded sources for lazy reading. The runtime API also accepts copied pixel data, with a source key or, from native code, a known texture-data pointer. Consequently an author who knows the image being drawn can replace it without knowing which archive supplied it. [Texture key contract][texapi] · [Static and runtime registration][textures] · [Filename conventions][textureguide]

Changing a lookup affects future consumers. A model already instantiated from an archive can outlive the override. The guide describes core archives being refreshed at scene transitions, with some changes needing a restart. Renderer texture replacements usually appear sooner. Disabling a mod removes its contribution from future lookups, while objects that already hold decoded data follow the game’s normal lifetime. [Resource refresh behavior][overlayguide] · [Archive generations][arc]

## Luau is itself a mod runtime

The loader handles any provider that implements `ModRuntimeService`. Its activate, update and deactivate calls receive both the provider’s context and the subject mod’s context. The bundled Luau provider creates a separate VM per subject, opens `res/main.luau` at activation and keeps that mod’s callbacks, module cache and handles together. Host calls made by the script carry the subject’s identity, so its configuration, overlays and cleanup belong to the script package. Relative module imports stay inside its resources. [Delegation contract][runtimeabi] · [Runtime validation][activate] · [Luau implementation][luau]

At this revision the binding table exposes eight modules, `log`, `host`, `config`, `resource`, `overlay`, `texture`, `ui` and `audio_res`, all under `dusklight.`. This is a deliberately smaller surface than the native registry. The bundled runtime offers no binding for arbitrary C++ fields, function hooks, raw filesystem operations or networking. Its audio binding is a concrete example of an exposed subsystem that the introductory list in the guide omits. The SDK also supplies type definitions and a minimal mod template. [Actual module table][bindings] · [Luau SDK][luausdk] · [Native registry][registry]

A configurable outfit illustrates the full script path. The script registers a boolean option, applies its initial value and subscribes to changes. The callback removes the previous overlay handle and registers one of two bundled model archives at the same disc path. The settings UI can now change what the archive reader will return. The script never needs a pointer to Link, and the model’s visible refresh still depends on when the game reloads it. [Upstream outfit example][scriptguide] · [Overlay lookup][overlay]

**A documentation discrepancy matters here.** The guide describes a 64 MiB VM limit and interrupt deadlines of 250 ms for updates/UI callbacks and five seconds for lifecycle calls. The implementation enforces the VM allocation budget and records deadlines, but registration of the time interrupt is compiled out in this revision. The advertised times therefore cannot be treated as enforced execution limits for this snapshot. The allocation ceiling accounts for memory requested through the VM allocator. [Documented limits][scriptguide] · [Budget constants][budgets] · [Allocator and VM setup][luau]

## What the engine exposes as services

This is the host registry at the reviewed revision, grouped by what an author can accomplish. Individual services can gate availability. The registry includes two UI major versions side by side, an example of compatibility policy in the running host. [Built-in registrations][registry] · [Public service headers][svcdir]

| Service families | Concrete operations and constraints |
| --- | --- |
| `actor`, `stage` | Register an actor profile with its size, scheduling and create/execute/draw/delete callbacks. Spawn actors or children and look them up. Add, patch or delete stage placement records when the game processes a room or layer. Profile registration and placing an instance are separate operations. [Actor contract][actor] · [Stage contract][stage] |
| `item`, `message`, `flow` | Resolve a named item check, preview its result, observe a completed give or queue a grant for a safe point. Supply localized text by group and message ID. Build a flow graph with custom queries/events, attach it to existing nodes or edges and commit it as a unit. [Item contract][item] · [Message contract][message] · [Flow contract][flow] |
| `gamemode`, `save`, `config` | Register a selectable mode with activation, play, tick and save callbacks. Choose a save name for the mode. Store named data per mod and slot, observe saves, and register typed settings with subscriptions. The save service budgets 64 KiB of blobs per mod per slot and writes per-mod sidecar files alongside the save system. [Game modes][modes] · [Save contract][save] · [Sidecar storage][sidecars] · [Config implementation][config] |
| `resource`, `file`, `overlay`, `texture`, `audio_res` | Read a mod’s bundled bytes, work with user-selected files, supply disc files and renderer textures, or replace/add wave and sound-table resources. Reading a file from `res/` alone never installs a game override. [Resources][resource] · [File service][filesvc] · [Audio resources][audiores] |
| `gfx`, `camera`, `interp`, `window`, `ui` | Record work at defined rendering stages, access camera operations, interpolate matrices, manage windows and contribute panels and controls. Graphics separates game-thread stage callbacks from render-worker draw/compute callbacks. A mod adding a render pass must honor both lifetimes. [Graphics contract][gfx] · [Platform and UI headers][svcdir] |
| `host`, `log`, `game`, `hook` | Obtain host/mod identity and storage paths, log with attribution, publish or query services, declare dependence on the game ABI, and intercept native functions. [Host contract][host] · [Game epoch][gameabi] · [Hook contract][hook] |
| `http`, `websocket`, `net` | Native mods can make HTTP requests, use WebSockets, or communicate over TCP/UDP through host APIs. Availability in the native registry does not automatically create a Luau binding. [Networking interfaces][svcdir] · [Luau module table][bindings] |

## Five changes traced through the source

1. **Add a new actor to a room.** The custom-actor demo registers a rock and a mine, then calls `StageService::add_actor` for one rock and six mine placements in room 0 of `F_SP108`. The stage parser consults mod actor names and applies additions during stage processing. The process manager can resolve the registered profile, whose callbacks implement behavior. The mine loads model data, sets up collision, updates its transform and submits the model for drawing. Stage data says *where* it appears. The native profile supplies *what it does*. [Demo registration and placements][actordemo] · [Stage reader][stagereader] · [Profile lookup][profile] · [Mine implementation][mine]
2. **Extend an existing conversation.** The flow demo inserts a third choice in Midna’s human/wolf prompts. It registers message variants, a query and an event, builds a branch, patches the existing nodes and edges, and commits the graph. Shutdown releases the graph and message registrations. Its build requests `fmt` only. An author can make this specific gameplay change without opting into the game-object ABI or replacing a language’s entire message archive. [Dialogue implementation][flowdemo] · [Demo build features][flowbuild]
3. **Randomize rewards across a playthrough.** The first-party Randomizer loads a seed, registers a resolver for item checks, observes actual gives and applies seed-specific stage edits. The engine’s item paths expose check identity and distinguish preview from grant. The resolver can run repeatedly without advancing progress. The give observer sets completion state once the reward is received. The mod stores a seed hash with the slot, reads it back on load, and explicitly restores directly modified item tables on deactivation. This shows how the seed’s data, game callbacks and save lifecycle fit together. [Randomizer session][rando] · [Mod entry points][randoentry] · [Engine item contract][item] · [Game-side item path][itemsite]
4. **Recolor textures and a computed light.** Cosmetics registers replacement pixel buffers with `TextureService` and keeps handles as colors change. That suffices for images. The lantern’s emitted light and glowing material are calculated by game routines, so the same mod attaches post-hooks and sets live light/material values after those routines run. A texture pack alone would leave those calculations intact. [Pixel replacement and cleanup][costex] · [Lighting and material callbacks][coshook]
5. **Add ambient occlusion after opaque geometry.** The AO mod packages shader files, registers compute and draw callbacks, then registers at `GFX_STAGE_SCENE_AFTER_OPAQUE`. Its compute passes process scene data and the draw pass composites the result. The build requests `webgpu` without `game`. A native plugin can therefore change the rendered frame through a renderer contract without depending on gameplay class layouts. [AO registration and implementation][ao] · [AO build features][aobuild] · [Thread and frame contract][gfx]

## What happens when two mods touch the same thing

| Situation | Result in the reviewed implementation |
| --- | --- |
| Two packages have the same mod ID | One version is selected during discovery. Version wins first, then search-directory priority, then path. This is independent of which of two *different* active mods wins a resource conflict. [Package selection][packages] |
| Two active mods overlay the same disc path | The later mod in effective load order wins. The host emits each mod’s static files followed by its runtime overlays in registration order. Thus a later mod’s static file can beat an earlier mod’s runtime overlay. The host logs cross-mod path conflicts. [Overlay list construction][overlay] |
| Two mods supply the same texture key | The mod’s place in the dependency-sorted list sets its priority. Mod replacements outrank the loose user texture directory. Within one mod’s static pack, candidate paths are sorted and the first parsed instance of a duplicate key is kept. [Texture priority and deduplication][textures] · [User texture directory][usertex] |
| Two mods patch or delete the same stage actor record | Matching uses stage, room/layer filters and CRC-32 of the **original** record. The later mod wins, with registration sequence breaking ties within a mod. The engine applies the winning whole record or deletion. Changes to different fields of one record do not automatically merge. [Stage matching and application][stageimpl] |
| Two mods hook one function | Pre- and post-hooks coexist, higher priority first with registration order breaking ties. One replacement is active. The default rejects a second replacement, and an author may explicitly request strictly higher-priority takeover or unconditional override. A pre-hook that skips can prevent lower-priority pre-hooks and the replacement from running. [Hook ordering and policy][hook] · [Dispatcher][dispatch] |
| Two providers export the same service ID and major | The registry rejects the duplicate. Consumers can depend on a different major in parallel. Disabling a required provider suspends its consumers. An optional consumer can restart with an empty import. [Registry][registry] · [Provider lifecycle][reload] |

For example, a translation pack can change one message by ID and coexist with another pack adding dialogue in the same group. Replacing the entire message archive makes the archive path itself the point of conflict. The granularity of the chosen interface changes which other mods can coexist with it. [Message overrides][message] · [Flow demo][flowdemo] · [Archive lookup][arc]

## Reload, persistence and distribution

**What Reload actually does.** A queued reload collects the target and its dependent mods, shuts them down in reverse dependency order, rereads the package, rebuilds dependency information if necessary and activates eligible providers before consumers. Normal packaged native builds get a new extraction directory for each generation. This lets the OS load the new module while the previous image is waiting for deferred close at a safe point. An in-place native library is an explicit exception to ordinary runtime reload. A different package ID on reread is also rejected. [Reload and dependent handling][reload] · [In-place reload check][inplace] · [Native generations and retirement][natives]

**What the host can undo.** A service can associate a registration with a mod and remove it on detach. The shared slot-map implementation records both owner and generation, so a reused slot can reject a stale handle. A shutdown callback must still release private threads, files, external libraries and game-side mutations the mod made directly. The Randomizer restoring item tables is a concrete example. A function that remains on the stack for the whole session is also a poor candidate for an unloadable hook. [Handle ownership][slots] · [Shutdown contract][lifeguide] · [Randomizer cleanup][rando]

**What persists.** Enabled state is a saved setting keyed by escaped mod ID. Mod config can recover stored values when the same variable is registered again. `HostService` distinguishes persistent mod data, temporary working files, and the native module directory. Slot-specific game progress has its own save service and save/load notifications. These different lifetimes explain how an author can reload code, preserve the player’s preferences, and still bind a seed to the correct save. [Enabled state and lifecycle][lifeguide] · [Config storage][config] · [Host paths][host] · [Save persistence][sidecars]

**The author and player workflows.** An asset or Luau author can zip a manifest and content. A native author can pin a Dusklight release or commit in the official template, build against the standalone SDK, and copy `build/mods/<name>.dusk` into the user mods directory. The template’s CI assembles a single archive from platform builds for Windows, macOS, Linux, Android and iOS. Native availability still depends on the host build, architecture, and platform packaging/signing. The in-game manager supports enable, disable and reload. Catalog installs stage the download, check its size and SHA-256 as well as the package ID and version, then hand it to the loader for installation. The updater also examines service availability and dependency compatibility. [Official mod template][template] · [SDK packaging][modsdk] · [Catalog verification][queue] · [Package replacement][installer] · [Update checks][updates] · [Mod manager][manager]


[revision]: https://github.com/TwilitRealm/dusklight/commit/77705f8bb95ef7b7dca4675b149c4bcb6a48da34
[template]: https://github.com/TwilitRealm/mod-template#readme
[overview]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/README.md
[guide]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/docs/modding.md
[arc]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/libs/JSystem/src/JKernel/JKRArchivePri.cpp#L310-L447
[grant]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/d/d_item.cpp#L266-L286
[build]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/CMakeLists.txt#L385-L462
[textures]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/texture.cpp
[scriptguide]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/docs/modding.md#L188-L275
[coshook]: https://github.com/TwilitRealm/dusklight-cosmetics/blob/fd93491089fa95441789244f2b2fd22a451ecbcc/src/hooks.cpp#L40-L78
[gameabi]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/game.h
[hook]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/hook.h
[manifest]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/manifest.cpp
[natives]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/natives.cpp
[searchroots]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/m_Do/m_Do_main.cpp#L495-L542
[packages]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/packages.cpp#L34-L110
[activate]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/loader.cpp#L136-L294
[startup]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/loader.cpp#L340-L445
[deps]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/depgraph.cpp
[registry]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/registry.cpp
[ticksite]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/f_ap/f_ap_game.cpp#L799-L813
[tick]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/loader.cpp#L1237-L1284
[fail]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/context.cpp
[api]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/api.h
[sdkservice]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/service.hpp
[slots]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/internal.hpp
[gamefeature]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/src/game_feature.cpp
[symbols]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/manifest.cpp
[runtimeabi]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/runtime.h
[abiconfig]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/cmake/GameABIConfig.cmake
[exports]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/cmake/WindowsExports.cmake
[modsdk]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/cmake/ModSDK.cmake
[symbuild]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/cmake/SymbolManifest.cmake#L117-L155
[hookguide]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/docs/modding.md#L1315-L1437
[typedhooks]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/hook.hpp
[dispatch]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/hook.cpp#L576-L652
[handoff]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/hook.cpp#L328-L394
[hookimpl]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/hook.cpp#L269-L446
[overlay]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/overlay.cpp
[assetguide]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/docs/modding.md#L1440-L1467
[archeader]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/libs/JSystem/include/JSystem/JKernel/JKRArchive.h#L218-L245
[texapi]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/texture.h
[textureguide]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/docs/modding.md#L629-L669
[overlayguide]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/docs/modding.md#L594-L627
[luau]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/mods/luau_runtime/src/runtime.cpp
[bindings]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/mods/luau_runtime/src/services/services.cpp
[luausdk]: https://github.com/TwilitRealm/dusklight/tree/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/luau
[budgets]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/mods/luau_runtime/src/runtime.hpp
[svcdir]: https://github.com/TwilitRealm/dusklight/tree/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc
[actor]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/actor.h
[stage]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/stage.h
[item]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/item.h
[message]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/message.h
[flow]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/flow.h
[modes]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/game_mode.h
[save]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/save.h
[sidecars]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/save.cpp
[config]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/config.cpp
[resource]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/resource.h
[filesvc]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/file.h
[audiores]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/audio_res.h
[gfx]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/gfx.h
[host]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/sdk/include/mods/svc/host.h
[actordemo]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/mods/custom_actor_demo/src/mod.cpp
[stagereader]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/d/d_stage.cpp#L1525-L1757
[profile]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/f_pc/f_pc_profile.cpp
[mine]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/mods/custom_actor_demo/src/m_a_mine.cpp
[flowdemo]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/mods/flow_demo/src/mod.cpp
[flowbuild]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/mods/flow_demo/CMakeLists.txt
[rando]: https://github.com/TwilitRealm/dusklight-randomizer/blob/1f24e81303536db4b77f49d057a8ec1f11162000/src/session.cpp
[randoentry]: https://github.com/TwilitRealm/dusklight-randomizer/blob/1f24e81303536db4b77f49d057a8ec1f11162000/src/mod.cpp
[itemsite]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/f_op/f_op_actor_mng.cpp#L1589-L1630
[costex]: https://github.com/TwilitRealm/dusklight-cosmetics/blob/fd93491089fa95441789244f2b2fd22a451ecbcc/src/mod.cpp#L460-L553
[ao]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/mods/ao_mod/src/mod.cpp
[aobuild]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/mods/ao_mod/CMakeLists.txt
[usertex]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/texture_replacements.cpp
[stageimpl]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/svc/stage.cpp#L69-L155
[reload]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/loader.cpp#L581-L756
[inplace]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/loader.cpp#L900-L912
[lifeguide]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/docs/modding.md#L1469-L1492
[queue]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/queue.cpp#L176-L220
[updates]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/updates.cpp
[manager]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/ui/mods_window.cpp
[platform]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/CMakeLists.txt#L95-L124
[installer]: https://github.com/TwilitRealm/dusklight/blob/77705f8bb95ef7b7dca4675b149c4bcb6a48da34/src/dusk/mods/loader/packages.cpp#L128-L201
