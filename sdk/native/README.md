# Native mods for Viblivion

The desktop host loads locally installed native packages on the first game frame. Each package lives in its own directory under `native-mods` beside the **running game executable**. Restart the game to change the package set. These libraries run inside the game process with its permissions.

## Try the framework and journal

From the repository root, build the examples with a compiler targeting the same platform and architecture as the game.

```sh
cmake -S sdk/native/examples -B build/native-examples
cmake --build build/native-examples --config Release
cmake --install build/native-examples --config Release --prefix <staging-directory>
```

Copy the generated `native-mods/framework` and `native-mods/journal` directories beside the game executable under `native-mods`. Load a save and check `obse.log` for the two activation lines followed by the journal's world-entry message. The framework counts world entries and resolves the player's form. The journal requires the framework, calls its published service, and logs observed health changes. The example projects link independently and share only their public headers.

## Package format

```ini
id = example.journal
version = 1.0
requires = example.world-framework@1.1
```

Save the manifest as `mod.ini`. Give each package one stable ID and one major.minor version. Repeat `requires` for additional dependencies. Blank lines and whole-line `#` comments are accepted. IDs use lowercase ASCII letters, digits, dots, underscores and hyphens. Each numeric version component is in the range 0–65535. A requirement of 1.1 accepts 1.1 or any later 1.x. The directory name is independent of the package ID.

The host looks in that same directory for `windows-x64.dll`, `linux-x64.so`, `linux-arm64.so`, `macos-x64.dylib` or `macos-arm64.dylib` according to the running target. Windows x64 has been exercised in-game. The progress document records platform verification.

## Host and service contracts

- Build against [viblivion_mod.h](include/viblivion_mod.h) and export `viblivion_mod_init_v1` with C linkage. Check the ABI and structure sizes before using the host. Return nonzero when initialization succeeds. A zero return discards the package's publications and event callback and blocks its dependents.
- During initialization, publish immutable function tables under a name and a service major/minor version. Their storage and function pointers must remain valid for the session. A consumer can look up a service from a declared package dependency and specify its required ABI version and minimum table size. A missing or incompatible service returns a null pointer. The [framework-owned header](examples/framework/world_service.h) is an example.
- Use host calls on the game main thread. Initialization runs in dependency order, and event callbacks run in the same order. Calls are synchronous. Keep callbacks short and keep C++ exceptions, STL types, and memory allocation ownership within the module that defines them. The host owns the host table and context for the session. It lends the event record only during the callback.
- Events cover successful save loads, new games and main-thread health damage. Damage carries the target form ID, the attacker ID when available, and the signed engine value. During an event, `lookup_form` resolves an active ESM/ESP filename plus its 24-bit local record ID and copies the current runtime ID and form type. Resolve again when loading another world or load order.
- Each package logs diagnostics through the host. The loader reports missing or incompatible requirements, duplicate IDs, cycles and failed initialization to `obse.log`. Providers stay resident until process exit. The first ABI supports startup activation with a restart between package changes.

## Regression checks

```sh
cmake -S toolchain/tests/native-mods -B build/native-mod-tests
cmake --build build/native-mod-tests --config Release
ctest --test-dir build/native-mod-tests -C Release --output-on-failure
```

The suite launches separate processes against disposable package directories. The [integration tracker](../../docs/native-mod-system-progress.md) records the in-game checks and remaining work.
