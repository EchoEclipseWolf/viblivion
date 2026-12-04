A native 64-bit port of Oblivion for Windows, Linux, macOS and Switch, on Vulkan.

- Big mod lists no longer run out of memory.
- Fewer open-world stutters.
- No frame cap, stable physics at any frame rate.
- Video settings apply live, with resolution scale, adaptive resolution and UI scale.
- HDR and anti-aliasing together.
- Controller support in every menu, with an on-screen keyboard and Xbox, Switch or Steam Deck button prompts.
- OBSE script mods work without OBSE.
- 45 to 60 fps handheld on Switch.

Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered, and Vulkan 1.2.

### Windows

Extract into your Oblivion folder and run Oblivion64.exe.

### macOS (Apple silicon)

Extract into a folder holding the game's Data, run this once in Terminal, then double-click Oblivion64.

```
xattr -dr com.apple.quarantine /path/to/that/folder
```

### Linux

Install SDL2, OpenAL Soft 1.23+ and shaderc, extract into your Oblivion folder and run ./Oblivion64. On Debian or Ubuntu:

```
sudo apt install libsdl2-2.0-0 libopenal1 libshaderc1
```

### Switch (Atmosphere)

Extract to the SD card root and copy your Data folder to /switch/oblivion/Data. Launch from the Homebrew Menu, opened by holding R while starting a game.
