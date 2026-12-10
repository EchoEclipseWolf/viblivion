# Running legacy OBSE plugins on Windows x64

This development bridge runs one original x86 OBSE game DLL in a persistent emulated Win32 process. The x64 game's script compiler can register and call guest commands. AddActorValues v1.0 can store a static player modifier through the game's ordinary save and load paths. The original OBSE loader and a recompiled plugin are unnecessary for these paths.

## Run it

Build the optional bridge from the repository root with `python toolchain/build_x64.py --legacy-obse-guest --link`. Normal builds omit the bridge. Then use a 64-bit Windows Python environment in this directory. Testing used Python 3.13, the pinned Speakeasy package, the project's x64 game build, and the original AddActorValues **game** DLL.

```powershell
python -m venv "$env:TEMP\obse-compat-env"
$python = "$env:TEMP\obse-compat-env\Scripts\python.exe"
& $python -m pip install -r requirements.txt
$dll = "$env:USERPROFILE\Downloads\AddActorValues-33248\Oblivion\Data\OBSE\Plugins\AddActorValues.dll"
$env:VIBLIVION_OBSE_GUEST_PYTHON = $python
$env:VIBLIVION_OBSE_GUEST_WORKER = (Resolve-Path .\worker.py).Path
$env:VIBLIVION_OBSE_GUEST_DLL = (Resolve-Path $dll).Path
```

Start the worktree's x64 executable from a prepared game directory in this PowerShell session. The bridge activates when the guest DLL variable is set and requires three absolute file paths. A normal launch without those settings uses the port's built-in OBSE extensions. The save and load regression below prepares its own disposable game directory.

## Verified behavior

| Input | Result |
| --- | --- |
| Independent x86 DLL built from `command_fixture.c` | A script compiled by the running x64 game called `ReadFixtureValue` and received 32.75. Offline, changing the reported OBSE version from 22 to 19 changed the result to 28.25. |
| Original AddActorValues v1.0 DLL | An in-game script called `player.ModActorValueModC 256 "max" 100` and received 100. The game wrote an `.ess` and an OBSE co-save with the plugin's original `HEAD` and `PCAV` records. |
| Fresh game process | Loading that save and calling `player.ModAVModC 256 "max" 0` returned 100. Subtracting 100 returned zero. A second save contained only the AAV header. The zero-delta call reads the **maximum modifier**, which is one component of the current actor value. |
| Original example ESP | The x64 game cast the unmodified ten-second fortify spell. Its start script added 100 by code. Its finish script removed the modifier through the static MISC token. A save during the effect contained the 100-point `PCAV` record. A save after expiry contained only `HEAD`. The two printed current-value expressions still report missing getter commands. |
| Mixed player and NPC co-save | Loading a test copy with an additional `ACAV` NPC record disabled guest mutations for that load. The x64 game saved all AAV records byte-for-byte, in their original order. |
| Installed `RuntimeEditorIDs.dll` | In the offline probe the DLL requested OBSE's string-variable interface (2) and declined Query with that interface unavailable. Load and command execution remain untested for that DLL. |

The generic live profile accepts reference-free, zero-argument numeric commands with standard metadata. The AAV profile publishes two of its 14 commands under their original opcodes, `ModActorValueModC` at `0x4003` and `ModActorValueModF` at `0x4006`. It also routes the stock `ModAVModC` opcode `0x196E` for custom values. It handles the player's `max` modifier for static codes 256 through 2047. For the F command, the host validates the real file-backed MISC token, and the original DLL reads the corresponding guest object. The built-in numeric IDs continue through the engine's existing modifier implementation. NPCs, dynamic codes, calculated current values, conditions, UI hooks and the Construction Set require additional integration. Only Windows x64 has a live host.

The port supplies the player form ID and parsed arguments over pipes. The DLL runs its original handler and manages its own emulated state. Its save callback produces records for the port's co-save writer. For an existing AAV block outside the supported profile, the host disables guest mutations for that load and retains the original records for the next save. Larger or unsupported record shapes are streamed through a temporary file. [Host registration](LegacyGuest.cpp) · [Player and co-save adapter](LegacyGuestAAV.inl) · [Worker](worker.py)

## Reproduce the tests

Set the paths for a portable QA installation, a worktree-built executable, a known working input save and a **new** output directory. The game test stages the resources, compiles its own x86 fixture, starts separate game processes, and checks console output and the actual co-save payload. The fixture requires the Visual Studio x86 C tools. The optional example test stops the demo's introductory quest in the test session to keep its popup from pausing the spell timer.

```powershell
$env:AAV_DLL = $dll
& $python -m unittest test_probe test_worker -v
& $python test_game.py $qaGame $x64Exe $inputEss $newStage --aav $dll
```

Pass `--example <path-to-AddActorValues_example.esp>` on the same command to test the released fortify spell. The example's calculated-value text uses `GetAVCurrentC` and `GetAVCurrentF`. Its static token has an attached script that queries the player's Alchemy, Security and Armorer. The host reports those unavailable AAV getter opcodes in `obse.log`. To support the text, the bridge needs to invoke the token's script against the live player and combine the calculated base with the saved modifiers.

For offline diagnostics, run the probe with a DLL path. The JSON report records Query, Load, registration, requests for extender interfaces and the first observed failure. A successful Load only demonstrates the paths exercised at startup.

```powershell
& $python obse_probe.py $dll
& $python obse_probe.py $dll --aav-smoke
& $python obse_probe.py $otherDll
```

The ordinary AAV probe registers 14 commands, then stops on an unmapped write at `0x0065E030` (expected exit 1). The AAV fixture supplies 16 synthetic retail pages and verifies edits at 55 sites before exercising the player command. `--aav-smoke` should print `aav-smoke-passed` and exit 0. The synthetic pages belong to the guest. Each engine behavior that a plugin expects from a patched site still needs a corresponding host operation. The fixture is selected by the original game DLL's SHA-256, `103ce23e9011a2024aa1d5f8ccbfe64a4f7e34d9bade281a8e0f9d65a43909fe`.

Speakeasy supplies PE loading, x86 execution and modeled Windows APIs. The probe supplies the 32-bit OBSE interfaces and guest game objects. A separate WOW64 helper would still need those game objects and callbacks. The archive's source provides comparison points in `AAV/AddActorValues_plugin.cpp`, `RSH/Commands/Commands.cpp`, `RSH/GameObjects/AVHooks.cpp` and `RSH/GameForms/AVToken.cpp` under `Source/AddActorValues`. [Speakeasy library](https://github.com/mandiant/speakeasy/blob/master/doc/library.md) · [xOBSE plugin ABI](https://github.com/llde/xOBSE/blob/master/obse/obse/PluginAPI.h) · [Windows process interoperability](https://learn.microsoft.com/en-us/windows/win32/winprog64/process-interoperability)
