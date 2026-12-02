Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered, and Vulkan 1.2.
Steps are also in each archive's VIBLIVION-README.txt.

Windows: extract into your Oblivion folder and run Oblivion64.exe.

macOS (Apple silicon): extract into a folder holding the game's Data, run this once in Terminal, then double-click
Oblivion64:

```
xattr -dr com.apple.quarantine /path/to/that/folder
```

Linux: install SDL2, OpenAL Soft 1.23+ and shaderc, extract into your Oblivion folder and run ./Oblivion64. On Debian
or Ubuntu:

```
sudo apt install libsdl2-2.0-0 libopenal1 libshaderc1
```

Switch (Atmosphère): extract to the SD card root and copy your Data folder to /switch/oblivion/Data. Launch from the
Homebrew Menu, opened by holding R while starting a game.
