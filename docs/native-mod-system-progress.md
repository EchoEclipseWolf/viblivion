# Native mod system progress

**Current state, December 4, 2026.** The Windows x64 host on `codex/mod-system` supports versioned framework services, live actor snapshots, per-package configuration and per-save data. The combat journal uses the actor service to identify who took damage and read their health. The next milestone is Luau integration. The F11 changes are on `main` at `0754099`.

## Implemented

| Area | What works | Evidence |
| --- | --- | --- |
| Packages | Discover local `native-mods/<folder>/mod.ini` packages beside the game executable. Read package identities and advertised service exports before initialization. Resolve required and optional service imports by exact major and minimum minor. Reject ambiguous exports and required cycles. | [Host implementation](../src/NativeMods/NativeMods.cpp) and [package tests](../toolchain/tests/native-mods/packages.py) |
| Framework mods | A C ABI supplies logging, scoped service publication and lookup, form lookup, and event callbacks. A provider owns its table. Consumers declare the service and request a compatible version and table size. A replacement provider can use its own package ID and version. Failed initialization discards registrations. | [Public header](../sdk/native/include/viblivion_mod.h), [framework](../sdk/native/examples/framework/framework.cpp) and [journal add-on](../sdk/native/examples/journal/journal.cpp) |
| Game integration | The first OBSE frame starts the host. The game dispatches successful save loads, new-game notifications and main-thread health-damage observations. An event handler can resolve an active ESM/ESP filename and local form ID to a copied runtime ID and type. | [Startup and world events](../src/OBSE/obse.cpp) and [health-damage observation](../src/OBSE/EventManager.cpp) |
| Read-only actor access | Import `viblivion.actors@1.0` and read a live reference during an event. The host copies the name, base ID, parent cell ID and current health. Both required and optional imports use the existing service resolver. | [Actor ABI](../sdk/native/include/viblivion_actors.h), [SDK usage](../sdk/native/README.md#reading-live-actors) and [contract probe](../toolchain/tests/native-mods/actor_probe.cpp) |
| Author workflow | Build standalone examples with CMake, stage their manifests and platform binaries, then restart the game with the selected packages. The log identifies active and rejected packages by ID. | [SDK guide and commands](../sdk/native/README.md) |
| Optional frameworks | A compatible optional provider initializes before its consumer. Missing or rejected optional providers leave the consumer's fallback available. The loader resolves mixed cycles deterministically and preserves required edges. | [Dependency fixtures](../toolchain/tests/native-mods/packages.py) |
| Package configuration | Each package can read its own sectioned `config.ini`. The journal uses it to turn health-damage logging on or off. | [Example configuration](../sdk/native/examples/journal/config.ini) |
| Native save data | Each package can read, replace or clear its versioned record in the existing OBSE co-save. Valid records survive missing packages. The loader stages new records until the game confirms a successful load. | [Co-save integration](../src/OBSE/InternalSerialization.cpp) and [SDK lifetimes and format](../sdk/native/README.md#per-save-data) |

## Verified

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

## Next work

1. **Integrate Luau.** Build a script runtime over the validated host services. Define module imports, resource limits, error handling and lifecycle tests. For Switch, evaluate a bundled runtime or statically linked providers.
2. **Integrate mod management and assets.** Add F11 package status and enable/disable controls, define asset override precedence and test it against loose files and BSAs. Live reload will need defined callback, service and resource lifetimes before it can be enabled.
3. **Finish desktop verification.** Run the SDK suite and full game on Linux and macOS when those environments are available. Linux testing is deferred.

## Work log

- December 4, 2026 — merged the verified F11 changes into local and remote main, verified Rider's main solution path, and created the mod-system branch in the existing linked worktree.
- December 4, 2026 — added package discovery, dependency ordering, the native SDK, example modules, game event integration and executable regression tests.
- December 4, 2026 — verified the Windows gameplay and co-save paths in an isolated installation, including recovery when an add-on's required framework version was unavailable.
- December 4, 2026 — implemented the Windows author SDK milestone on the feature branch and exercised the new-game, ESP reorder and frame-time checks.
- December 4, 2026 — switched native framework dependencies to service IDs and versions while retaining the package-qualified ABI. Re-ran the Windows SDK suite, real provider swap, incompatible-major case, co-save fixtures, New Game, OBSE scripts, ESP-order and frame-time checks.
- December 4, 2026 — added and verified the first built-in game service. The combat journal reads actor snapshots through the same versioned import API used for community frameworks.
