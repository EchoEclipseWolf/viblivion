# Hero's Path

Open the world map. Hero's Path sits above the map on the right-hand page.
Click **<** to hide the trail and **>** to bring it back. Recording starts
as soon as you move outdoors and continues while the trail is hidden.

## Install

Hero's Path needs a Viblivion build with `viblivion.world-map@1.1`. The Windows x64 and Switch bundles include a matching
game executable and the plugin. Use them with an existing Viblivion installation
and your own original Oblivion data. Choose one of the following packages.

- **Windows x64** — Close the game and back up `Oblivion64.exe`. Extract the
  Windows bundle into the game folder, alongside `Data` and `viblivion`.
  Keep your existing runtime files, glyphs and game data.
- **Nintendo Switch** — Close the game and back up `/switch/oblivion/Oblivion.nro`.
  Extract the Switch bundle at the root of the SD card. It contains
  `switch/oblivion/Oblivion.nro` and `switch/oblivion/native-mods/heros-path/`.
- **Plugin only** — If you already have a compatible build, extract the
  smaller plugin ZIP into `native-mods/heros-path/` next to the executable.

Check that `native-mods/heros-path/mod.ini` and
`native-mods/heros-path/res/main.luau` exist. Start the game and open
**Pause → Mod Menu → Mods → Hero's Path**. On desktop, F11 also opens the
settings panel. The left shoulder button goes from Video directly to Mods.

There is no ESP to activate. To stop recording, disable the package in Mods.
To uninstall, remove only its `native-mods/heros-path/` folder with the game
closed. A disabled or absent package keeps its existing save record.

## World map controls

| Action | Journal | Controller |
| --- | --- | --- |
| Hide or show the path | Click **<** or **>** | Click left stick |
| Start, pause or resume | Click **Play** or **Pause** | Y |
| Seek | Click or drag the red bar | Hold left stick button and press D-pad left / right |
| Change speed | Click **-** or **+** | Hold left stick button and press D-pad down / up |
| Show the full route | Drag to the right end | Hold left stick button and press Y |

Seeking pauses the replay at the selected time. Press **Play** to continue.
At the far right, the entire route is visible and **Play** starts again.

Use Triangle on PlayStation and X on a Nintendo controller connected to PC.
On Switch use Y. Release the stick button after a combination.

At **1×**, replay uses the time you spent moving. It follows your actual pace
on foot, in water, and on horseback. Use **0.5×** for detail or speed through
long trips at up to **1024×**. A gold diamond marks your position in the replay.
If the diamond moves offscreen, a gold arrow points toward it. You control the
map the whole time. Only the buttons and time bar respond to clicks. The trail ignores clicks, so you can still pan,
select destinations, and place markers. Closing the map or hiding the trail
ends playback. Reopening it shows the full route.

Under **Mods → Hero's Path**, you can adjust line width and opacity.
Version 1.1 uses journal buttons in place of the keyboard shortcuts from 1.0.
Existing trail history is compatible.

## What gets recorded

The trail covers outdoor Cyrodiil and the base game's city streets, including
the Imperial City districts. It pauses in buildings, caves, menus, other
worlds, and unrecognized child worldspaces. You can still view your history
wherever the journal shows the Cyrodiil world map. A load, world transition,
or large jump starts a separate line. Waiting in place adds no replay time.

For an extra town that uses Tamriel's coordinate system, you can add
`native-mods/heros-path/config.ini` with a section like the following.
Replace the illustrative filenames and IDs with the town mod's plugin names
and local hexadecimal **worldspace** form IDs. Restart the game after editing.

```ini
[towns]
extra = My Town.esp|001234, Another Town.esp|00ABCD
```

Only exteriors with a direct Tamriel parent qualify. Leave the file absent to
use just the built-in towns.

## Saves and limits

History belongs to each save. Keep the matching `.ess` and `.obse` files
together when copying or backing up saves. Loading an older save restores the
route as it was then. A new character starts with a blank map.

The plugin stores turns, pace changes, and timed endpoints in up to 1 MiB
per save. It retains up to 131,072 points. When full it drops about the oldest
sixteenth to make room for new travel. The number of hours depends on how
often your speed and direction change. An unreadable or newer record is left
untouched and the mod page shows a warning.
