# viblivion

A native x64 build of The Elder Scrolls IV: Oblivion (1.2.0416) with an uncapped, fixed-step frame rate and x64 support.

Built on [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno), a source reconstruction of the original game. All decompilation credit goes to that project.

You need a legal copy of Oblivion. This repository contains no game data.

## Building (Windows)

Requirements:
- Visual Studio 2022 Community with the "Desktop development with C++" workload (MSVC x64).
- Python 3.
- [DirectX 9.0 SDK (October 2005)](https://archive.org/details/dxsdk_oct2005), unpacked to `toolchain/dxsdk_oct2005`.

Build:

```
python -I toolchain/build_x64.py --link
```

The executable is written to `build/x64/Oblivion.exe`. If Visual Studio is not the Community edition, edit the path in `toolchain/vcvars64-dump.cmd`.

## Running

Copy `build/x64/Oblivion.exe` into your Oblivion install folder under a new name (for example `OblivionX64.exe`) and run it.

Optional `Oblivion.ini` keys:
- `[Display] iMaxFPS=0`: frame cap, 0 = uncapped
- `[Display] iRefreshRate=0`: fullscreen refresh rate in Hz, 0 = driver default
- `[HAVOK] iUpdateType=0`: fixed-step physics with render interpolation (`bPhysicsInterpolation=1`, the default)
