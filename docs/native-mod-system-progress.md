# Native mod system progress

**Current state, December 4, 2026.** The first Windows x64 milestone works in-game on `codex/mod-system`. Two independently compiled C++ DLLs loaded in dependency order, called across a versioned service boundary, and received events from the running game. The F11 changes are on `main` at `0754099`. The mod work is in the linked worktree.

## Implemented

| Area | What works | Evidence |
| --- | --- | --- |
| Packages | Discover local `native-mods/<folder>/mod.ini` packages beside the game executable. Resolve stable IDs and mandatory major/minor requirements before calling a dependent's initializer. Reject duplicates, missing or incompatible providers, cycles and dependents of failed providers. | [Host implementation](../src/NativeMods/NativeMods.cpp) and [package tests](../toolchain/tests/native-mods/packages.py) |
| Framework mods | A C ABI supplies logging, scoped service publication and lookup, form lookup, and event callbacks. A provider owns its table. Consumers declare the provider and request a compatible service version and table size. Failed initialization discards registrations. | [Public header](../sdk/native/include/viblivion_mod.h), [framework](../sdk/native/examples/framework/framework.cpp) and [journal add-on](../sdk/native/examples/journal/journal.cpp) |
| Game integration | The first OBSE frame starts the host. The game dispatches successful save loads, new-game notifications and main-thread health-damage observations. An event handler can resolve an active ESM/ESP filename and local form ID to a copied runtime ID and type. | [Startup and world events](../src/OBSE/obse.cpp) and [health-damage observation](../src/OBSE/EventManager.cpp) |
| Author workflow | Build standalone examples with CMake, stage their manifests and platform binaries, then restart the game with the selected packages. The log identifies active and rejected packages by ID. | [SDK guide and commands](../sdk/native/README.md) |

## Verified

- **Windows x64 game.** Built the changed host and game translation units with the project's Debug settings and linked them with the existing Debug game objects. Built the framework and journal as separate Release DLLs. A disposable game profile loaded a copy of the F11 test save with its existing ESP list. The framework initialized at version 1.2 before the journal requiring 1.1.
- **A real framework call.** On save load, the journal read world-entry count 1 from the framework. The framework resolved `Oblivion.esm` local record `0x14`, and the journal logged player form `00000014`, type 50. The existing OBSE `ModAV2` command then triggered a health event with actor `00000014`, attacker `00000000` and amount `-2.00`.
- **Existing scripts and saves.** The stock OBSE phase-one and phase-two fixtures ran with the new mods active. The game wrote a disposable `.ess` and matching `.obse` file. On a fresh process with framework 2.0, the loader rejected the journal's 1.1 requirement. The save still loaded, and the existing co-save check recovered the string `obse roundtrip`.
- **Automated package tests.** CTest passed on Windows against actual shared libraries. Cases cover an empty mod directory, both directory orders, minimum minor and major mismatches, duplicate IDs, required cycles, missing libraries, malformed manifests and initialization failure after publishing. Independent packages continued working. The service tests cover ABI size/version checks, undeclared providers and form access during initialization.

## Next work

1. **Finish desktop verification.** Run the SDK suite and full game on Linux and macOS. The loader and examples have platform paths for both. Local Linux verification stopped because the configured WSL distribution's virtual disk was missing. Exercise new-game delivery, a save with reordered independent ESPs, and zero-subscriber versus active-subscriber frame timings.
2. **Expand the author SDK.** Add optional dependencies, structured mod configuration, per-mod save records with stable identity, and further game services. Cover migration and failure recovery with fixtures.
3. **Integrate Luau.** Build a script runtime over the validated host services. Define module imports, resource limits, error handling and lifecycle tests. For Switch, evaluate a bundled runtime or statically linked providers.
4. **Integrate mod management and assets.** Add F11 package status and enable/disable controls, define asset override precedence and test it against loose files and BSAs. Live reload will need defined callback, service and resource lifetimes before it can be enabled.

## Work log

- December 4, 2026 — merged the verified F11 changes into local and remote main, verified Rider's main solution path, and created the mod-system branch in the existing linked worktree.
- December 4, 2026 — added package discovery, dependency ordering, the native SDK, example modules, game event integration and executable regression tests.
- December 4, 2026 — verified the Windows gameplay and co-save paths in an isolated installation, including recovery when an add-on's required framework version was unavailable.
