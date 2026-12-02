# viblivion

A native 64-bit port of The Elder Scrolls IV: Oblivion (1.2.0416) for Windows, Linux, macOS and Nintendo Switch,
built from a source reconstruction of the original game.

Built on [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno). All
decompilation credit goes to that project.

You need a legal copy of Oblivion. This repository contains no game data.

## Highlights

- Native x64 on every platform, with the retail code kept intact behind port switches.
- Vulkan renderer in place of Direct3D 9: Vulkan 1.2 plus extensions, so the same backend runs on desktop drivers,
  MoltenVK and NVK. Shaders are precompiled to SPIR-V at build time and pipelines are prewarmed at start-up.
- SDL2 for windowing and input, OpenAL Soft for audio. No DirectInput, DirectSound or DirectX SDK.
- OBSE built in: the xOBSE script commands, co-save and events, with no loader or DLL injection.
- Bink movies through a minimal LGPL FFmpeg (Bink decoders only).
- Uncapped frame rate with fixed-step physics and render interpolation.
- Switch build on libnx with a statically linked NVK driver, packaged as a homebrew `.nro`.
- Tagged releases build every platform in GitHub Actions.

The Switch port builds but has not yet been run on hardware.

## Building

### Windows

Visual Studio 2022 with the "Desktop development with C++" workload, and Python 3.

```
python -I toolchain/tools/get_deps.py
python -I toolchain/tools/build_ffmpeg.py
python -I toolchain/build_x64.py --link
```

Output: `build/x64/Oblivion.exe`. If Visual Studio is not the Community edition, edit the path in
`toolchain/vcvars64-dump.cmd`.

### Linux

clang, lld, CMake, Ninja, and the SDL2 and OpenAL Soft (1.23 or later) development packages.

```
toolchain/tools/build_ffmpeg.sh linux-$(uname -m) "$PWD/toolchain/ffmpeg-linux-$(uname -m)"
python3 -I toolchain/tools/get_deps.py
cmake -G Ninja -B build/linux -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
ninja -C build/linux Oblivion
```

### macOS (Apple silicon)

Xcode command line tools, and from Homebrew `cmake`, `ninja`, `sdl2`, `openal-soft`, `molten-vk`, `vulkan-loader` and
`shaderc`.

```
toolchain/tools/build_ffmpeg.sh macos-arm64 "$PWD/toolchain/ffmpeg-macos-arm64"
python3 -I toolchain/tools/get_deps.py
cmake -G Ninja -B build/macos -DCMAKE_PREFIX_PATH=$(brew --prefix openal-soft)
ninja -C build/macos Oblivion
```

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

Output: `dist/oblivion-switch.zip`, laid out for the SD card root.

On Linux and macOS, set `OBLIVION_DIR` to the game folder when configuring to precompile the shaders.

## Running

- Windows: copy `Oblivion.exe` and the DLLs next to it into your Oblivion folder, under a new name such as
  `OblivionX64.exe`.
- Linux and macOS: run `Oblivion` from a folder holding the game's `Data` (a link works), with the libraries,
  `VkShaders` and `Oblivion_default.ini` next to it. On macOS, saves and the ini go to
  `~/Library/Application Support/viblivion`.
- Switch: extract the zip to the SD card root and copy your `Data` folder to `/switch/oblivion/Data`. Launch from the
  Homebrew Menu opened by holding R on a game, not from the Album.

Optional `Oblivion.ini` keys:

- `[Display] iMaxFPS=0`: frame cap, 0 = uncapped
- `[Display] iRefreshRate=0`: fullscreen refresh rate in Hz, 0 = driver default
- `[HAVOK] iUpdateType=0`: fixed-step physics with render interpolation (`bPhysicsInterpolation=1`, the default)
