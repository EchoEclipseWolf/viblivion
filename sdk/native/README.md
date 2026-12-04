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

Use `optional = provider.id@1.1` when the add-on can run on its own. Declare each provider once. The host initializes compatible providers first. If an optional provider is missing, incompatible or fails to initialize, the consumer can still start. Check the pointer returned by `find_service` and use a fallback when it is null. Required edges take priority in cycles. The host considers optional edges in consumer-ID then provider-ID order and drops any edge that would close a cycle. A dropped edge grants no service access for that session.

The host looks in that same directory for `windows-x64.dll`, `linux-x64.so`, `linux-arm64.so`, `macos-x64.dylib` or `macos-arm64.dylib` according to the running target. Windows x64 has been exercised in-game. The progress document records platform verification.

## Host and service contracts

- Build against [viblivion_mod.h](include/viblivion_mod.h) and export `viblivion_mod_init_v1` with C linkage. Check the ABI and structure sizes before using the host. Return nonzero when initialization succeeds. A zero return discards the package's publications and event callback and blocks its dependents.
- During initialization, publish immutable function tables under a name and a service major/minor version. Their storage and function pointers must remain valid for the session. A consumer can look up a service from a declared package dependency and specify its required ABI version and minimum table size. A missing or incompatible service returns a null pointer. The [framework-owned header](examples/framework/world_service.h) is an example.
- Use host calls on the game main thread. Initialization runs in dependency order, and event callbacks run in the same order. Calls are synchronous. Keep callbacks short and keep C++ exceptions, STL types, and memory allocation ownership within the module that defines them. The host owns the host table and context for the session. It lends the event record only during the callback.
- Events cover successful save loads, new games and main-thread health damage. Damage carries the target form ID, the attacker ID when available, and the signed engine value. During an event, `lookup_form` resolves an active ESM/ESP filename plus its 24-bit local record ID and copies the current runtime ID and form type. Resolve again when loading another world or load order.
- Each package logs diagnostics through the host. The loader reports missing or incompatible requirements, duplicate IDs, cycles and failed initialization to `obse.log`. Providers stay resident until process exit. The first ABI supports startup activation with a restart between package changes.

The host table grows by appending function pointers. The original ABI 1 entry point and table prefix are stable. A package using the complete current table can require `host->size >= sizeof(VibHost)`. To use an extension conditionally, check that `host->size >= offsetof(VibHost, member) + sizeof(host->member)` before reading that pointer. Include `<stddef.h>` for `offsetof`.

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

- During an event callback, call `get_save_data(context, &record)`. A zero return means there is no record for that package or the call is outside an event. On success, `VibSaveData` supplies the package's schema version, byte count and a borrowed byte pointer. Copy anything needed beyond the next write or world change.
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

For an in-game load-order check, the test build also produces `form_probe`. Install it in a disposable game profile as a native package with `id = test.forms` and `version = 1.0`, using the platform binary name above. Enable Horse Armor and Orrery, load a save, and make a new save. Swap the load order of those two independent ESPs in that profile, then load the new save. The probe logs both book forms. Their high-byte load indices should swap while their local IDs and form types stay the same.
