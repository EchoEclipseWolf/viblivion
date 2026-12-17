# Deformable snow

Open **F11 → Video** and scroll to **Snow**. The same settings are available from **Pause → Mod Menu → Video**. Changes take effect on returning to the world. No extra plugin, textures, or new save are needed.

For a quick check, visit the cobbled junction at Dragonclaw Rock in the Jerall Mountains. Step off the road into a white bank, run uphill, then turn back. The trough should stop where the road begins. Casting Flare into undisturbed powder should melt a small hollow.

## Settings

The video controls save these defaults in `Oblivion.ini`.

```ini
[Landscape]
bDynamicSnow=1
fDynamicSnowDepth=34.0000
iDynamicSnowDistance=1550
fDynamicSnowLifetime=100.0000
```

| Video control | Effect |
| --- | --- |
| Deformable snow | Enables the raised layer, tracks, and local melting. Turning it off clears the current tracks. |
| Snow depth | Nominal depth in world units, up to 48. Mixed snow, exposed slopes, and road edges have less depth. Setting zero in the INI also disables the effect. |
| Max visible distance | Fade out the raised snow at 50 to 5,000 world units in steps of 50. Larger distances draw more terrain. |
| Track lifetime | Time in seconds of active play, from 5 to 600. Marks hold for the first quarter of this time and then gradually refill. Fresh steps and burning fires keep their immediate surroundings compressed. |

## Where it works

The renderer uses the active exterior LAND record, including plugin edits, with its original textures, colors, and layer weights. A landscape texture needs the snow surface material (`MT_SNOW`) for depth. Road, trail, path, paving, and cobble texture names suppress it. A snowy-looking replacement for a grass or rock texture alone will not create a snowbank. Snowfall by itself leaves bare terrain alone.

Grounded actors press down the powder. Humanoids use their animated feet and horses use all four hooves when those joints are available. First-person play, other creatures, and custom rigs without the expected joints use a distance-based stride. Fireballs melt the snow, lightning makes impact depressions, and nearby active open-fire models keep a larger area thawed. Collision, movement speed, and damage stay the same.

Nearby fallen or unconscious actors keep the snow packed down around their torso, head, and limbs, even after their walking tracks refill. The indentation follows the body if it slides or is dragged. Creatures without recognizable joints use their model bounds. When the body moves away, the old impression refills over the configured track lifetime.

Snow tapers around nearby unpicked plants and mushrooms with harvestable ingredients. This works before you aim at them. Picking a plant releases its clearance on the next scan, normally within a second. Both plant and body contact checks use loaded objects within 1,280 world units of the player and leave the original terrain, loot, and harvest rules intact.

The layer follows the player and blends back to the original landscape at the selected distance (1,550 world units by default). The trail history is local and temporary. Loading a save, entering an interior, or changing worldspace clears it. Roofs, rocks, placed meshes, and distant terrain keep their regular rendering. An object placed over snow can still intersect a deep bank.

## Implementation and tests

The [Skyrim SE project](https://github.com/maglarnet/Dynamic_Terrain_Deformation_Skse) was a visual and behavioral reference. This implementation uses the game's own scene objects, simulation, and renderer.

- `TESShared/DynamicSnow.cpp` attaches a small material mask to each snowy quadrant, gathers nearby contacts at the render synchronization point, and owns the replacement render buffers.
- `TESShared/SnowSurface.h` computes coverage, tracks nearby plant positions separately from pressure samples, and handles recovery.
- `TESShared/SnowMesh.h` subdivides the original terrain triangles near the player. It joins edges across detail levels and refreshes changed tiles while reusing untouched geometry. Terrain collision and the original vertex buffers stay intact.

Run the standalone checks from the repository root with a C++14 compiler. The tests use synthetic terrain and do not require game data.

```sh
c++ -std=c++14 -O2 -Isrc toolchain/tests/dynamic_snow.cpp -o build/dynamic_snow
./build/dynamic_snow
```
