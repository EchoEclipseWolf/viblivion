# viblivion

[![Download](https://img.shields.io/github/v/release/new-coke/viblivion?style=for-the-badge&label=Download&color=6E6E73)](https://github.com/new-coke/viblivion/releases/latest/)  [![Discord](https://img.shields.io/badge/Discord-Join-5865F2?style=for-the-badge&logo=discord&logoColor=white)](https://discord.gg/Uevs4psh8g)

A native 64-bit port of The Elder Scrolls IV: Oblivion (1.2.0416) for Windows, Linux, macOS and Nintendo Switch,
built from a source reconstruction of the original game.

Built on [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno). All
decompilation credit goes to that project.

Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered. No game data
included.

[Known bugs inherited from retail Oblivion](docs/known_retail_bugs.md)

## Highlights

- Native on Windows, Linux, Mac and Switch, on Vulkan.
- 64-bit: big mod lists no longer run out of memory.
- Fewer open-world stutters.
- No frame cap, stable physics at any frame rate.
- Video settings apply live, with resolution scale, adaptive resolution and UI scale.
- HDR and anti-aliasing together.
- Controller support in every menu, with an on-screen keyboard and Xbox, PlayStation, Switch or Steam Deck button prompts.
- OBSE script mods work without OBSE. OBSE plugins (.dll) won't load because they patch the original 32-bit exe.
- Source-only Luau mods run on desktop and Switch. [Install Spell Magicka Discount, Script Activity and Actor Inspector](sdk/luau/README.md#installing-the-three-portable-mods).
  I'll look to port over the most popular plugins' features.
- 45 to 60 fps handheld on Switch.

## Building

Build steps for every platform, plus debugging and lint, are in the wiki's
[Building the project](https://github.com/new-coke/viblivion/wiki/Building-the-project). Code conventions are in the
[Developer Style Guide](https://github.com/new-coke/viblivion/wiki/Developer-Style-Guide).

### Windows

Install Python 3 and the "Desktop development with C++" workload in Visual Studio 2022 or 2026.
The build selects the newest installation with the x64 C++ tools. Building FFmpeg from source also requires
a WSL distribution with curl, xz-utils, make, nasm and mingw-w64. Pass `--distro NAME` to build_ffmpeg.py
if your distribution is named something other than Ubuntu.

```
python -I toolchain/tools/get_deps.py
python -I toolchain/tools/build_ffmpeg.py
python -I toolchain/build_x64.py --link
```

Output: build/x64/Oblivion.exe, with SDL2.dll and OpenAL32.dll in build/x64/viblivion. The exe loads DLLs only from
that folder and System32, so FFmpeg's DLLs (toolchain/ffmpeg/bin) and the Vulkan SDK's shaderc_shared.dll go there too.
To precompile the original game shaders, set `OBLIVION_DIR` to the folder containing Data and put the directory
containing shaderc_shared.dll on PATH before building. When switching compilers in an existing build, add
`--clean` to the first build_x64.py invocation to rebuild the objects.

For a local installation, put the absolute path of your Oblivion game folder on one line in
`toolchain/install-dir.local.txt`. Once the runtime DLLs are installed, each successful full MSVC build
replaces `Oblivion64.exe` in that folder. Open `Oblivion.sln` and build **Release | x64**, run
`.\toolchain\build.ps1` in PowerShell, or run `python -I toolchain/build_x64.py --link`.
With a local destination configured, the Python script also builds and installs when run without arguments.
Use `--compile-only` for a compile check. The legacy x86 build uses `Oblivion.Win32.sln` and
`.\toolchain\build.ps1 -Win32`.

For source debugging, select **Debug | x64**, run `.\toolchain\build.ps1 -Config Debug`, or run
`python -I toolchain/build_x64.py --config Debug --link`. The Debug configuration disables compiler
optimization and keeps the reconstructed game's retail preprocessor definitions and runtime library.
Its executable and matching `Oblivion.pdb` go in `build/x64-debug`. With a local install folder configured,
the last full build supplies `Oblivion64.exe` there, and F5 launches it with that folder as the working directory.

### Linux

clang, lld, CMake, Ninja, pkg-config, and the SDL2, OpenAL Soft (1.23 or later) and FFmpeg (libavformat, libavcodec,
libavutil, libswscale) development packages.

```
python3 -I toolchain/tools/get_deps.py
cmake -G Ninja -B build/linux -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
cmake --build build/linux --target Oblivion
```

Release builds link SDL2, OpenAL Soft and glslang statically and need only glibc 2.35: in an ubuntu:22.04 container,
run toolchain/linux/install-deps.sh, toolchain/tools/build_deps.sh linux and
toolchain/tools/build_ffmpeg.sh linux-$(uname -m) "$PWD/toolchain/ffmpeg-linux-$(uname -m)", then add
-DVIBLIVION_STATIC_DEPS=$PWD/build/linux-deps to the cmake line.

### macOS (Apple silicon)

Xcode command line tools, and from Homebrew: cmake, ninja, sdl2, openal-soft, molten-vk, vulkan-loader and shaderc.

```
toolchain/tools/build_ffmpeg.sh macos-arm64 "$PWD/toolchain/ffmpeg-macos-arm64"
python3 -I toolchain/tools/get_deps.py
cmake -G Ninja -B build/macos -DCMAKE_PREFIX_PATH=$(brew --prefix openal-soft)
ninja -C build/macos Oblivion
```

Release builds link SDL2, OpenAL Soft and glslang statically and run on macOS 13.3 and later: run
toolchain/tools/build_deps.sh macos, then configure with -DVIBLIVION_STATIC_DEPS=$PWD/build/macos-deps
-DCMAKE_OSX_DEPLOYMENT_TARGET=13.3.

On Linux and macOS, set OBLIVION_DIR to the game folder when configuring to precompile the shaders.

### Nintendo Switch

devkitPro (devkitA64, libnx, switch portlibs), clang, CMake, Ninja, and Docker on an arm64 host for the NVK driver
(about an hour the first time).

```
sh toolchain/switch/build-nvk.sh
sh toolchain/switch/build-glslang.sh
sh toolchain/switch/build-openal.sh
bash toolchain/tools/build_ffmpeg.sh switch "$PWD/build/ffmpeg-switch"
python3 -I toolchain/tools/get_deps.py
cmake --preset switch && ninja -C build/switch nro
sh toolchain/switch/package.sh
```

Output: dist/oblivion-switch.zip, laid out for the SD card root.

## Running

Download your platform's archive from [Releases](https://github.com/new-coke/viblivion/releases). Each has a
VIBLIVION-README.txt with the steps. Every platform needs Vulkan 1.2.

- Windows: extract into your Oblivion folder and run Oblivion64.exe.
- macOS 13.3 or newer: extract into a folder holding the game's Data, run xattr -dr com.apple.quarantine on that folder
  once, then double-click Oblivion64.
- Linux: extract into your Oblivion folder and run ./Oblivion64. Needs glibc 2.35 or newer (Ubuntu 22.04, Debian 12,
  Fedora 36).
- Switch: extract to the SD card root and copy your Data folder to /switch/oblivion/Data. Launch from the Homebrew
  Menu, opened by holding R while starting a game.

Saves, Oblivion.ini and Plugins.txt are the original game's: My Games\Oblivion on Windows, and on Linux the Steam Proton
prefix of a Steam install. Elsewhere they go in the game folder. A folder an earlier build made
(~/.local/share/viblivion, macOS ~/Library/Application Support/viblivion) is still used, and VIBLIVION_USER_DIR
overrides all of these.

## Expanded plugin lists and saves

The game reads classic saves and remaps forms when plugins change order. It keeps the classic save format
through 254 active plugins when all filenames, global data and region weather fit the original limits.
Larger lists, extended FormID handles, filenames over 255 bytes or more than 8,191 globals require version 1.
More than 8,191 region weather entries require version 2. Keep a copy of your classic save before switching
to an extended load order. Older builds and save editors may be unable to read the new formats.

For OBSE scripts, iterate from 0 through `GetNumLoadedMods - 1` with `GetNthActiveModName`.
`GetNthModName` takes a slot number and returns an empty string at the reserved slot 255.
To look up a plugin form across sessions, save the defining plugin name and the six hexadecimal digits
from `GetLocalFormIDString`, then pass both to `GetFormFromMod`. `GetFormIDString` and
`GetRawFormIDString` return runtime IDs. Their `FE` handles can refer to different forms after a reload.

## Generated Oblivion LOD and face textures

The engine resolves generated assets automatically when plugins move. For object LOD it
matches a mod's placed references in the world and cell, and can rebuild eligible distant
placements from the active plugins. Face textures are looked up in the defining plugin's
directory. Mod terrain meshes are checked against the active landscape, including flat tiles.
For missing or ambiguous distant terrain, the engine caches a coarse tile built from that
world's landscape elevations, vertex colors, and ground materials for the current session.

## Deformable snow

Footsteps and spell impacts leave temporary tracks in existing landscape snow. Cleared paths
and cobbles keep their original height. Open **F11 → Video → Snow** to adjust depth, visible
distance and track lifetime or turn the effect off. [Snow settings and implementation notes](docs/dynamic-snow.md)

## Item and spell shortcuts

Hold a modifier while choosing an item to skip the quantity and trade prompts. Either side of the
keyboard works for Ctrl, Shift and Alt. The controller examples use Xbox button names.

| Action | Keyboard and mouse | Controller |
| --- | --- | --- |
| Move, buy or sell one | Ctrl + click | LB + Confirm |
| Move, buy or sell the full stack | Shift + click | RB + Confirm |
| Drop one from Inventory | Shift + Ctrl + click | Left stick press + Drop |
| Drop the full stack from Inventory | Shift + Alt + click | RB + Drop |
| Buy a spell | Ctrl or Shift + click | LB or RB + Confirm |

Change the four **Trade / Move** and **Drop** modifiers at the bottom of the binding list in
**Options → Controls**. The lower-right hints follow the current bindings and the last input device used.
On Xbox controllers, Confirm is **A** and Drop is **X**. Spells use either Trade / Move binding.
Inventory still requires Shift-click or the controller's Drop button. With both modifiers held,
one item takes priority. **Take Stack** only takes the selected stack. A keyboard modifier counts once
pressed with the menu open, so Shift or Ctrl held to run or sneak does not trigger a shortcut.

## Settings

Most settings change in-game, in the Video and Controls menus. Oblivion.ini keys added by the port:

- [Display] iMaxFPS=0: frame cap, 0 for none
- [Display] bShowFPS=0: show rolling FPS and average frame time in the top-right corner
- [Display] iRefreshRate=0: fullscreen refresh rate in Hz, 0 for the driver default
- [Display] bNativeResolution=1: render at the display's own resolution
- [Display] iSceneScale=100: resolution scale in percent
- [Display] bAdaptiveResolution=0: lower the resolution scale to hold the frame rate
- [Display] fAdaptiveTargetFPS=0: frame rate adaptive resolution holds, 0 for iMaxFPS or else 60
- [Display] iAdaptiveMinScale=60: lowest resolution scale adaptive resolution drops to
- [Display] iUIScale=100: interface size in percent, 75 to 150
- [Display] bShowStats=0: performance overlay, toggled with L + R + Minus on a pad
- [Display] bFSR=0: Switch only (on in the Switch preset, toggled in the Video menu): upscale a scaled scene with AMD FSR 1 instead of bilinear filtering
- [Display] fFSRSharpness=0.2: Switch only: FSR sharpening in stops, 0 the sharpest
- [Controls] fJoystickLookSensitivity=0.002: stick look sensitivity, apart from the mouse's
- Set `[Controls] bAnalogMovement=1` for 360-degree on-foot movement, or use **Pause → Mod Menu → Controls → 360-degree stick movement**. The default is 0. Existing configurations using `bAnalogStickMovement` are also read.
- [Controls] fJoystickLookAccelStart=0.5, fJoystickLookAccelTime=0.4: stick look starts at half speed and reaches
  full speed after 0.4 seconds; a time of 0 turns it off
- [Controls] iConsoleKey=41: the console's key as a DirectInput code (41 is the key left of 1)
- [Controls] MenuTransferOne=001DFF04, MenuTransferAll=002AFF05, MenuDropOne=001DFF08, MenuDropAll=0038FF05: the
  item shortcut modifiers as keyboard, mouse and controller bytes (FF unbound); set in Options > Controls
- [HAVOK] bPhysicsInterpolation=1: interpolate poses between 60 Hz simulation steps

On Switch, bNativeResolution is 0 and bAdaptiveResolution 1, plus:

- [Switch] bAutoResolution=1: 720p handheld, 1080p docked
- [Switch] iRenderScale=100: percent of that resolution
- [Switch] iHandheldGpuMHz=460: handheld GPU clock
