# Oblivion Decompilation Project
![Logo](logo.png)

A WIP matching decompilation of **The Elder Scrolls IV: Oblivion**, trying to recreate not one, not two, but whopping five different executables spanning two assembly languages and three compilers.

The goal is to do an authentic source code reconstruction the way Bethesda likely had it. The project is intended to help anyone looking to understand how the game works internally, assist in conventional modding (fully readable codebase helps anyone doing OBSE plugins) or allow for forking for complete engine replacements (x64 is now possible, yes).

Current version is source that builds into a working 1.2.0416 executable without using any code or data from the original exe. However, it is not yet fully byte-matching, and the lanes for other patches and Xbox code are running behind: 

![Matching progress by build](progress.svg)

## Building (Windows)

Requirements:
- [Visual Studio 2005](https://my.visualstudio.com/Downloads?q=visual%20studio%202005) (MSVC 8.0) for the game code.
- [Visual Studio .NET 2003](https://my.visualstudio.com/Downloads?q=visual%20studio%20.net%202003) (VC 7.1) for the Havok SDK.
- [DirectX 9.0 SDK (October 2005)](https://archive.org/details/dxsdk_oct2005), unpacked to `toolchain/dxsdk_oct2005`.

Steps:
1. Open `Havok.sln` in Visual Studio .NET 2003 and build `Release`.
2. Open `Oblivion.sln` in Visual Studio 2005 and build `Release` (or `Release GOG`).

The import libraries and `Oblivion.res` are in `build/link`.
