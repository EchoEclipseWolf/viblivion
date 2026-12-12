# NPC Atlas

NPC Atlas is a desktop native mod for Viblivion. It serves a read-only Three.js map of Cyrodiil and the NPCs in the game's AI process lists. The browser needs no internet connection. The game supplies its map texture from the installed game data.

## Using the map

1. Start the matching Viblivion build, load a save and open **F11 → Mods → NPC Atlas**. Enable the package and close F11.
2. Open [the atlas on this computer](http://127.0.0.1:8765/), or use one of the LAN addresses in the package's **Logs** on another device on the same network. If your firewall asks, allow the game on your trusted private network only.
3. Search by name, class, location, reference ID or base ID. With no categories selected the list includes every enabled, non-deleted NPC reference in High, Middle-high, Middle-low and Low process. The player and creatures are excluded. Multiple categories match **any** selected category, then the search narrows the results.
4. Select **+ Add** to create a filter by class, name, location, process, level or service. The browser saves custom categories for this site. Use **×** to remove one.
5. At wide zoom levels, numbered dots count nearby NPCs matching your filters. Click a number to zoom into that group. Click a single dot or list entry to focus on one NPC. When you zoom back out, their group stays gold at the selected position. Drag with the left mouse button, use arrow keys to pan, and scroll to zoom toward the pointer. **Home** fits the map. **Esc** clears the selection.
6. Click a name on the map to select that NPC, even when dots overlap. **Names → Auto** hides overlapping names until you hover or zoom in. **All** labels every individual dot and **Off** keeps only selected and hovered names.
7. The bright red dot marks the player. The tip points in the direction you face. The player stays separate from all NPC counts, groups and filters.
8. Change **NPC update interval** in F11 from 250 to 10,000 ms in 250 ms steps. The default is 1,000 ms. The player stream always runs on a separate 10 ms timer. Disabling the package closes the server. It also stops when the host stops delivering world frames.

The server accepts HTTP GET requests on private, link-local and loopback IPv4 addresses. Anyone with access on those networks can see the map, player position and NPC data while enabled. There is no authentication. Use a trusted network. To keep it on the game computer, put `loopback = 1` under `[server]` in `config.ini`. The same section accepts a `port` from 1024 to 65535. Reload the package or restart after editing this file.

## How positions and values work

The mod uses Tamriel's active map bounds. Towns use the coordinates of their parent world. Interiors use the first reachable exterior door by number of transitions, breaking ties by door ID. An NPC can appear at a different exit from the one they used.

The player follows the same rules for towns and entrances. The marker hides when the game has no known route to Cyrodiil. Its bearing includes the cell's north rotation. While a browser is connected, the mod samples the player each game frame and sends the latest position and bearing through a persistent event stream at `/player`. Frames longer than 10 ms can produce repeated positions. The browser moves only the player overlay between NPC updates.

Individual dots shrink from 10 pixels across at maximum zoom to 2 pixels across at 6× zoom. Their centers can sit as close as one fifth of a dot's diameter, allowing 80% overlap. Below 6× zoom nearby NPCs merge into numbered groups.

NPCs in other realms, test cells or interiors without a known connection to Tamriel stay searchable as **Unmapped**. NPCs outside the process lists have no live location here. Low-process values can differ from values after the game fully activates an NPC. Vendors include actors with barter or sale service flags regardless of opening hours. Guards use the engine's class flag. Essential uses the current base flag.

The game thread copies process rows, cell links and requested character details. The worker only serves fixed web files and snapshots. The mod reads detailed values for selected references on demand. It stops collecting after browsers stop polling. No game data is included in the package.

## Building from the repository root

Build the game with the updated native host. The package requires `viblivion.actor-details@1.1` and `viblivion.geography@1.1`. Use CMake, a C++17 compiler, and Node.js 20 or later with npm for the mod build. The first build fetches locked Three.js and Cinzel packages.

```sh
cmake -S sdk/native/examples -B build/npc-atlas -DVIB_NPC_ATLAS=ON
cmake --build build/npc-atlas --config Release
ctest --test-dir build/npc-atlas -C Release --output-on-failure
cmake --install build/npc-atlas --config Release --prefix build/npc-atlas/stage
```

Copy just `build/npc-atlas/stage/native-mods/npc-atlas` under `native-mods` beside the matching desktop game executable. Newly installed packages without a saved preference start enabled. To opt in later, set `enabled=0` in the `[npc-atlas]` section of `native-mods/preferences.ini` with the game closed.
