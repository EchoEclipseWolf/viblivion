# Running legacy OBSE plugins on the 64-bit port

An original x86 plugin can run in an emulated Win32 process and exchange commands and co-save records with a host. This experiment runs the released **AddActorValues v1.0** game DLL that way. The first integration problem appears after registration, when the plugin writes a jump into Oblivion 1.2.0416's player actor-value implementation.

## Reproduce

From this directory on Windows with 64-bit Python 3.10 or newer, set up the development tool and point it at your own copy of the game plugin. The test run used Python 3.13. The game build has no dependency on this tool.

```powershell
python -m venv "$env:TEMP\obse-compat-env"
$python = "$env:TEMP\obse-compat-env\Scripts\python.exe"
& $python -m pip install -r requirements.txt
$env:AAV_DLL = "$env:USERPROFILE\Downloads\AddActorValues-33248\Oblivion\Data\OBSE\Plugins\AddActorValues.dll"
& $python obse_probe.py $env:AAV_DLL
& $python obse_probe.py $env:AAV_DLL --aav-smoke
& $python test_probe.py -v
```

The first command that runs the DLL should report `blocked` at `0x0065E030` and exit 1. The smoke run should report `aav-smoke-passed` and exit 0. The tests also build a small independent x86 plugin in a temporary directory when the Visual Studio x86 C tools are available.

To investigate another plugin, pass its DLL as the positional argument. The JSON report on stdout includes registration attempts, plugin-reported identity, interface requests, and the first observed failure. A `load-returned` result covers startup and the post-load messages delivered during that run. Use `--call-command NAME` to exercise a registered numeric command that takes no parameters or actor reference. A failed Query skips Load. Startup failures can also reflect a missing emulator feature.

## What the unchanged DLL did

| Experiment | Observation |
| --- | --- |
| Version negotiation | The game DLL accepted OBSE 22 with Oblivion version word `0x010201A0`, reported `AddActorValues` version `0x0100FF00`, and rejected OBSE 18. The separate Construction Set DLL rejected game mode. |
| Registration | The game DLL registered 14 commands at `0x4000–0x400D`, wrote replacement handlers into guest command records for `GetAVModC`, `SetAVModC`, and `ModAVModC`, subscribed to OBSE messages, and installed save, load, and new-game callbacks. |
| Ordinary probe | After registration, the first unmapped write was at `0x0065E030`. The supplied source identifies it as the player integer actor-value getter. The registrations in this failed run are diagnostic observations. |
| Guest fixture | Given 16 synthetic pages at the documented retail addresses, the DLL installed edits at 55 sites and Load returned success. The probe checked the written ranges, call/jump destinations, and untouched parts of those pages. The fixture is selected explicitly and bound to the tested DLL's SHA-256. |
| Script command | Calling the registered `ModAVModC` handler for value 256 and modifier `max` returned `100.0` after adding 100, then `0.0` after subtracting it following reload. Both calls reached the DLL's installed player modifier and getter. The fixture supplied a synthetic player, one virtual method slot, a decoder for these literal arguments, and two runtime type casts. |
| Player state | The DLL's save callback produced a 16-byte `PCAV` payload with the ID followed by the floats `100, 0, 0`. New game cleared it, reload reproduced the exact bytes, and subtracting 100 removed the record. These are in-memory OBSE records. |
| Independent plugin | The same generic interface registered and called a numeric command from a separately compiled DLL. Its result changed from 32.75 to 28.25 when the emulated OBSE version changed from 22 to 19. |

The game DLL is 253,952 bytes, SHA-256 `103ce23e9011a2024aa1d5f8ccbfe64a4f7e34d9bade281a8e0f9d65a43909fe`. Its PE export RVAs are `0x23570` for Query and `0x23860` for Load. Its import library is `KERNEL32.dll`. The plugin obtains OBSE through function pointers and reaches Oblivion directly, so its import list alone cannot predict compatibility.

## What can be shared across plugins

Speakeasy supplies the PE loader, x86 emulation, and modeled Win32 calls. The probe runs the DLL entry point, passes 32-bit guest structures to the named OBSE exports, copies command metadata, and calls registered guest functions. The guest has its own pointers and memory. The input DLL is supplied as bytes with automatic host-directory mounting disabled. Unsupported OBSE function slots stop with a diagnostic. The command-table mirror currently contains only the three core command names needed here. [Speakeasy library](https://github.com/mandiant/speakeasy/blob/master/doc/library.md) · [xOBSE plugin ABI](https://github.com/llde/xOBSE/blob/master/obse/obse/PluginAPI.h)

A Windows-only alternative is a separate x86 helper using WOW64 and IPC. Windows can load the DLL in that helper, but the helper still needs a representation of Oblivion's objects, code addresses, and callbacks. Emulation lets the host control that address space and observe which engine operations each DLL needs. Only the Windows desktop development probe was exercised here. [Microsoft process interoperability](https://learn.microsoft.com/en-us/windows/win32/winprog64/process-interoperability)

## Connecting this to viblivion

1. **Prove a simple command in the game.** Join the existing OBSE manager during startup, before its post-load notifications. Assign a guest plugin its real handle and opcode base. Copy command names and signatures into host-owned storage and dispatch script calls back into the guest. Start with `ReadFixtureValue` from the independent test DLL. Publish registrations only after successful Load, so a failed plugin cannot leave callable handlers behind. The existing manager translates command declarations into separate `SCRIPT_FUNCTION` records, which also matters for guest edits to a core command. [PluginManager.cpp](../../src/OBSE/PluginManager.cpp) · [CommandTable.cpp](../../src/OBSE/CommandTable.cpp)
2. **Bridge actor values by meaning.** Register guest actor/form representations by stable game identity and mirror only the fields or virtual calls the plugin uses. Route custom IDs before indexing the player's 72-entry native modifier arrays. For example, the guest hook at `0x00565CC0` corresponds to the port's actor-value name lookup. Other edits live *inside* functions, including `0x005EAD1D` and `0x005EAD50` inside the base-value calculation at `0x005EAD00`. Each such site needs a host implementation of its effect or an emulated retail code path with the relevant state. A write on a synthetic page alone gives the native function no new behavior. [ActorValue.cpp](../../src/TESShared/ActorValue.cpp) · [Actor.cpp](../../src/Oblivion/AI/Actor.cpp) · [PlayerCharacter.h](../../src/Oblivion/AI/PlayerCharacter.h)
3. **Test the supplied ESP across an actual save.** Run its fortify effect against value 256 by code and token, then exercise its dialogue, dynamic form IDs, NPC state, and conditions. Connect the guest buffer operations and form-ID resolution to the port's co-save dispatcher. Verify save, quit, reload, and a changed mod load order. Token linking, script callbacks, and the stats menu also have native engine dependencies. [Serialization.cpp](../../src/OBSE/Serialization.cpp) · [TESConditionFunctions.cpp](../../src/TESShared/TESConditionFunctions.cpp)

The original addon source in the download supplies the comparison points in `AAV/AddActorValues_plugin.cpp`, `RSH/Commands/Commands.cpp`, `RSH/GameObjects/AVHooks.cpp`, and `RSH/GameForms/AVToken.cpp` under `Source/AddActorValues`. The offline tests use the compiled DLL. The remaining milestones require the running x64 game and the example ESP.
