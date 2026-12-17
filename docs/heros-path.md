# Hero's Path

Open the world map. Hero's Path sits above the map on the right-hand page.
Click **<** to hide the trail and **>** to bring it back. Recording starts
as soon as you move outdoors and continues while the trail is hidden.

## Install

Hero's Path 1.2 needs a Viblivion build with `viblivion.world-map@1.2`. The Windows x64 and Switch bundles include a matching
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
map the whole time. Pan as usual, or drag the time bar to explore a particular moment.

## What you'll see during replay

Locations appear when you first learned about them. If someone marked a
place on your map before you went there, you'll see its undiscovered icon
until you unlocked fast travel. The arrows show your active quest targets
at that point, including entrances for indoor objectives. Red and green
arrows at the edge point toward targets outside the visible area. Rewind
to see earlier targets and discoveries again.

Fast travel and scripted teleports to the outdoor map add a short pause
and a ring of light at the destination. Walking through a cave and coming
out another entrance only breaks the line. Scrubbing skips the effect.

The historical view also applies while paused. It hides the live player
arrow and custom pin. To choose a fast-travel destination, return to the
full route by dragging the bar all the way right. Hiding the path or
closing the map also restores the live map. Playback never changes your
actual discoveries or active quest.

Under **Mods → Hero's Path**, you can adjust line width and opacity.
Routes from versions 1.0 and 1.1 still play. Those saves only recorded
movement, so their earlier stretches have no historical icons or effects.
The first outdoor recording with 1.2 starts the map history for that save.

## What gets recorded

The trail covers outdoor Cyrodiil and the base game's city streets, including
the Imperial City districts. It pauses in buildings, caves, menus, other
worlds, and unrecognized child worldspaces. You can still view your history
wherever the journal shows the Cyrodiil world map. A load, world transition,
or large jump starts a separate line. Waiting in place adds no replay time.
Changes while stationary share one point on the timeline. Changes indoors
are picked up when recording resumes outdoors.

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

The path and its icon changes share a 1 MiB limit per save. The plugin
retains up to 131,072 points and tracks up to 2,048 simultaneous icons.
When space runs low or the log reaches 16,384 changes, it drops the oldest
part of the route and keeps the map as it looked at the new starting point.
An unreadable or newer record is left untouched and the mod page shows a warning.
