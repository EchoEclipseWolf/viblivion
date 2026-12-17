# World-Space-Snow Blizzard 2.1

**GPU simulation reference and Unreal Engine handoff** · 15 December 2026

A flake blows toward a knee-high obstruction, slows, climbs the face, rounds the top and accelerates into the same gust. Its identity, position and momentum survive the transition. Put a much taller wall in its place and the flake keeps curling beside the stone until it settles, times out or actually reaches an edge. This difference is the most useful test of the system.

This document describes the tested PC build in Viblivion. Sections 1–10 describe the existing implementation. Sections 11–13 propose an Unreal Engine 5 implementation and acceptance tests. The Unreal project, engine branch, target hardware and renderer have yet to be inspected. Treat the equations and supplied GPU traces as the reference. Treat the UE file names, scale example and integration points as design proposals.

## 1. What to reproduce

The snow has three visually distinct motions. Large falling flakes reveal the weather. Small fast grains reveal the direction of the wind close to the ground. Faint clouds of loose powder reveal gusts, sheltered pockets and wakes. A group of particles should react together to a passing gust while each particle keeps a slightly different trajectory.

**There are two independent snow systems.** The larger, comparatively vertical flakes in the recordings can belong to World-space Snow 1.2. Blizzard owns its own airborne flakes, low grains and diffuse powder. It never edits the first mod's flakes. When debugging a wall, solo Blizzard first and restore both systems for final judgment.

| Layer | Motion and role | Ownership |
| --- | --- | --- |
| World-space Snow 1.2 | Soft global snowfall, deterministic tiled columns, motion lead when riding | Separate Luau callback and original sprite path |
| Blizzard air | Advected falling particles that can hit finite faces, swirl and escape | 73% of GPU IDs on average |
| Blizzard grains | Small visible hops, surface drag and resuspension | 22.5% of GPU IDs on average |
| Blizzard powder | Large, faint, randomly oriented sprites that overlap to look like blowing smoke | 4.5% of GPU IDs on average |
| Wind paths | Sampled speed-colored streaks replacing individual non-powder heads in the debug view | Same simulated velocities and same GPU pool |

Blizzard synthesizes a time-varying 3D wind field and follows particles through it. Ground patches retain loose-snow supply and crowding. Particles retain contact state. The velocity field itself is rebuilt analytically. There is no pressure projection, incompressibility solve, evolving 3D smoke density, mass-conserving snowpack or terrain deformation. The reference movie suggests the desired look. Its production algorithm is unknown.

### Visual reading order

1. **snow_blowing_simulation.mp4** at 9–13 s shows the colored flow and dark wakes. At 15–18.8 s, compare the long fast paths with the interrupted ones near structures. At 18.75–21 s, watch the long orange building on the left while the visualization fades back to snow. The blue field in the movie is a visual reference. Blizzard's in-game debug view draws individual paths.
2. **world-snow-blizzard-2.1-bruma.mp4** shows the prior version on the left and the target on the right. The first 5.92 s show the rock and gate. The rest shows why removing wall interaction entirely would be wrong. The isolated test scene has fewer scenery mods than the player's screenshot.
3. **world-snow-blizzard-2.0-preview.mp4** shows normal snow, wind paths in the open, paths at the wall and natural flakes at the wall. Use it for general movement. Use 2.1 for finite edges.
4. The old thin vertical sheet above an object is a failure example. Preserve broad eddies backed by real stone. Reject a line of particles hanging over an empty column of air.

## 2. Controls and the exact test preset

The source of the UI is [main.luau](../sdk/luau/examples/world-snow-blizzard/res/main.luau). Values in the last column are effective settings, including defaults for missing preference keys. The raw integer `particles` is in thousands. The native bridge multiplies it by 1,000 exactly once.

| Setting and key | Allowed values | Stock | Installed test |
| --- | --- | --- | --- |
| Snow interaction · `composition` | 0 Yield, 1 Override, 2 Same Time | 2 | 2 |
| Renderer · `renderer` | 0 Classic, 1 GPU | 1 | 1 |
| Particle count · `particles` | 5–200k, step 5k | 100k | 100k |
| Simulation distance · `simulation` | 1–8×, step 1 | 8× | 8× |
| Collision distance · `collision` | 1–8×, step 1 | 8× | 8× |
| Wind simulation quality · `quality` | 1–4 | 3 | 3 |
| Performance budget · `budget` | 1–8 ms, step 1 | 3 ms | 3 ms |
| Wind speed · `wind` | 0–200%, step 10 | 100% | 100% |
| Gust strength · `gusts` | 0–200%, step 10 | 100% | 100% |
| Windblown flakes · `density` | 0–200%, step 10 | 100% | 100% |
| Visible distance · `distance` | 1–8×, step 1 | 1× | 8× |
| Blizzard height · `height` | 64–1472 units, step 16 | 256 | 480 |
| Wall float time · `walltime` | 1–4×, step 1 | 1× | 1× |
| Ground powder · `powder` | 0–200%, step 10 | 100% | 100% |
| Blizzard view · `view` | 0 Snow, 1 Wind paths | 0 | 0 |

**Companion preset.** World-space Snow is enabled, Override, height 1470, fall speed 100%, density 200%. Its own defaults are 630, 100%, 100%. Its controls and counts are independent. Blizzard defaults to roughly twice a 128-unit character's standing height. The captured 480-unit setting is 3.75 such heights.

**What sliders actually change.** On the GPU, density and powder multiply opacity by class. Powder covers both grains and diffuse clouds. Particle count and adaptive budgeting control work. Classic changes pool sizes with the density sliders. A zero wind slider, calm input or both density sliders at zero stop Blizzard. The source exposes the renderer and GPU-only controls when the optional service exists. Runtime changes are live. Some changes repopulate the field.

### Distances have different jobs

Let `Rv = 768 × distance`, `Rs = 768 × simulation`, `Rc = 768 × collision` and `R = max(Rv, Rs)`. These are horizontal radii in source units. They are independent of storm height `H`.

- `r ≤ Rv` permits drawing, subject to visibility, fades and density. `r ≤ Rs` enables local flow and detailed drag. Outside the detailed range the baseline velocity is `(W.x, W.y, −8)` before class settling.
- Particle contact tests require `r ≤ min(Rs, Rc)`. The wind calculation includes one extra grid pitch of obstacle influence. The physical face cache covers only part of the nearest level. A large collision slider cannot invent far geometry.
- With simulation already at 8×, moving visibility from 1× to 8× reveals existing distant particles. It does not spawn eight times as many nearby flakes. Compare a long open road in Wind paths and read the distant count. A nearby wall, fog and the companion layer can hide the change.

## 3. Ownership and frame order

The CPU pays for weather, a player-following collision cache, view data and scheduling. The GPU pays for almost all particle work. No CPU loop updates or projects all 100,000 flakes.

```text
Game tick   weather + player/mount + settings
                  │
            up to 24 world queries per update
                  │
            immutable weather and terrain snapshot + matching camera
                  ▼
GPU         reset draw header and diagnostic counters
                  │
            Wind CS ───────► velocity + shelter grid
                  └────────► surface supply + opacity, consume old counts
                  │  compute dependency
            Step CS ◄────── previous particles + optional scene depth
                  ├────────► updated particle state
                  ├────────► atomic surface counts for the NEXT update
                  └────────► compact sprite list + indirect instance count
                  │  indirect and vertex dependency
            four-vertex instanced strips, depth tested, RGB alpha blend
                  │
CPU later   completed timestamps and occasional 32-byte statistics only
```

1. `Precipitation.cpp` takes the player's location, or mount when applicable, a worldspace or cell key, elapsed seconds and the sky wind heading/strength. Loading or hidden weather clears effects. `NativeMods::RunEffectPass` groups weather contributions by slot, sums their intensities and caps at 1. This avoids running two storms during a weather blend.
2. The ordinary snow callback has priority 10. Blizzard registers `weather.snow` at 20 and appends in Same Time. One active native GPU submission is accepted during the engine snow pass. If GPU submission fails, the script uses Classic. Omitting the submission retires the native field.
3. `SnowGrid::update` snapshots the weather, bounded scene samples and clock. `Main.cpp` freezes a matching perspective camera before the main thread advances. The main scene draws before Blizzard. Auxiliary render targets and orthographic cameras are excluded here.
4. `W_DrawBlizzard` checks device support, render targets, tick and generation, updates the budget, uploads the snapshot and issues two compute dispatches followed by one indirect draw. Wind and patch updates share the first dispatch. Step and Depth are alternate versions of the second dispatch. A repeated tick sets simulation dt to zero when appropriate. A frame slot guards against duplicate draws. In UE, explicitly distinguish one simulation from per-view projection.
5. The renderer reads particle buffers only on the GPU. Ordinary scene-particle submissions have a 4,096-sprite limit per effect invocation. The GPU path uses its own storage and indirect draw, with an explicit capacity of 200,000. This still costs GPU time and memory.

### Buffers and dispatch sizes

[Blizzard.h](../src/RHI/Blizzard.h) defines the transfer layout. [VkBlizzard.cpp](../src/RHI/Vulkan/VkBlizzard.cpp) defines allocation, submission and adaptation. The definitive shader is [VkBlizzardShaders.inl](../src/RHI/Vulkan/VkBlizzardShaders.inl). All sizes below are bytes.

| Binding | Layout | Size at capacity | Access |
| --- | --- | ---: | --- |
| 0 | Frame, std140 | 15,632 | CPU upload, compute read |
| 1 | Flake, 5 float4s per ID | 16,000,000 | Persistent, one writer per ID |
| 2 | 32-byte header + 200,000 × 48-byte Sprite | 9,600,032 | Compute append, indirect and vertex read |
| 3 | 4 × 48 × 48 × 16 float4s | 2,359,296 | Wind writes, particles read |
| 4 | 4 × 24 × 24 × 24-byte Patch | 55,296 | Persistent supply, atomic counts |
| 5 | Optional existing single-sample depth | Shared image | Point sample during compute |

The four main buffers total 28,014,624 bytes, roughly 26.72 MiB before frame uploads, command storage and driver overhead. This is a fixed maximum allocation in 2.1. A budget cut reduces active IDs. It does not shrink these allocations.

Frame order is 13 16-byte groups, four grid descriptors, 2,304 packed scalar ground heights, 256 float4 faces, then 256 pairs of floats packed two pairs per float4. `options` and `stepId` are unsigned 4-vectors. Copy their bit types correctly. `anchor.w` is dt. `wind` stores velocity XY, gust multiplier and intensity. `radius` stores Rv, Rs, Rc, H. `amount` stores wall clock rate, path flag and the two density multipliers. `options` stores request, quality, budget and generation. `stepId` stores tick, active IDs, previous initialized IDs and terrain level count. `clockTime` stores time and XY displacement. The other groups carry view, depth and viewport data.

| Flake lanes | Meaning |
| --- | --- |
| `pos.xyz, pos.w` | World position and remaining life |
| `vel.xyz, vel.w` | Velocity and real particle age |
| `plane.xy, plane.z, plane.w` | Unit outward XY normal, plane constant, accumulated wall time. Positive w means held |
| `aux.x, aux.y, aux.z, aux.w` | Last floor, cliff timer, random size s, random phase seed u |
| `bounds.x, bounds.yz, bounds.w` | World top, min/max absolute tangent coordinates, mode. 1 measured, 2 depth-only, negative remaining release interval, 0 free |

`Sprite` is clip position, two NDC half axes and RGBA. A negative alpha requests the path kernel. The first four uints of the visible buffer are `[4, instanceCount, 0, 0]`. Then come held, visible-held, distant and depth-hit counts. Clear all eight words with vertex count initialized to four. Sprite data starts at byte 32. Each visible ID claims one slot using the old value from an atomic increment. With one sprite at most per active ID, capacity equals the active upper bound.

Both compute programs use 128 threads in X. Launch `ceil(N² × Z × windLevels / 128)` groups for wind and `ceil(active / 128)` for step, guarding padding lanes. The first 2,304 wind lanes can update all patches even with just one quality-1 level. At quality 3 and 8× this means 650 wind groups and 782 step groups for 100k particles.

| Quality | XY × vertical | Cells per level | Cells at 8× | Vertical spacing for H=480 |
| --- | --- | ---: | ---: | ---: |
| 1 | 24 × 24 × 7 | 4,032 | 16,128 | 80 |
| 2 | 32 × 32 × 10 | 10,240 | 40,960 | 53.33 |
| 3 | 40 × 40 × 13 | 20,800 | 83,200 | 40 |
| 4 | 48 × 48 × 16 | 36,864 | 147,456 | 32 |

## 4. Weather, movement and the terrain cache

All lengths below use the source simulation unit, velocities use units per second, time uses seconds and trigonometry uses radians. XY is horizontal and +Z is up. `W` is wind **toward** the direction of particle travel. A weather API reporting where wind comes from needs a sign conversion.

### Driving the field

Read [GameBlizzard.inl](../src/NativeMods/GameBlizzard.inl) and the last third of the Luau entry point. Let `m` be the magnitude of the horizontal normalized-weather input. It generally carries strength and should not be normalized away before computing speed. With intensity `I` in [0, 1], gust control `G = gusts / 100` and wind control `A = wind / 100`, use the following steps.

```text
dt = clamp(frameSeconds, 0, 0.1)
if m <= 1e-7 or A == 0 or I <= 0, stop the GPU field
D = horizontalInput / m
T = (-D.y, D.x)
S = 950 * m / (m + 0.024) * A * (0.45 + 0.55 * I)
W = D * S
t += dt
L += W * dt
```

`L` is the accumulated 2D wind displacement. Use the integral so a speed change does not shift every gust by the full elapsed time. The current orientation still affects the phases when the wind turns. A normalized strength of 0.024 at full settings gives 475 units/s. The Classic script has a fallback heading for older hosts. The native GPU path expects a real weather vector. A direct world-speed input in UE can bypass this weather mapping after unit conversion.

### Where the grids live

Each level contains 24 × 24 **nodes**, spanning 23 pitches. The CPU caches terrain by signed, absolute node key. The camera only affects projection and screen collision. Near and distant particles keep their world positions as the player walks.

| Level | Particle radius interval | Ground pitch | Grid span | Q3 wind pitch |
| --- | --- | ---: | ---: | ---: |
| 0 | 0–768 | 80 | 1,840 | 47.18 |
| 1 | over 768 to 1,536 | 160 | 3,680 | 94.36 |
| 2 | over 1,536 to 3,072 | 320 | 7,360 | 188.72 |
| 3 | over 3,072 to 6,144 | 640 | 14,720 | 377.44 |

Use the smallest level covering the requested radius and all inner levels. Terrain levels use R. Wind levels use Rs. Rendering farther than Rs still needs terrain and surface information. A particle selects one level by XY range. Version 2.1 does no cross-level interpolation.

```text
pitch = 80 * 2^level
originKey = floor(anchor.xy / pitch) - (11,11)
originXY = originKey * pitch
worldKey = originKey + (i,j)
worldXY = worldKey * pitch
wrap24(k) = k - 24 * floor(k / 24)
slotWithinLevel = wrap24(worldKey.y) * 24 + wrap24(worldKey.x)
patchIndex = level * 576 + slotWithinLevel
```

Store both the absolute key and generation in each toroidal cache entry. A modulo index alone will mistakenly reuse terrain as the grid scrolls. A slot with key (−1,0) and one with (23,0) share storage but must not share history. Use floor division for negative coordinates.

- **Reset.** A new world or cell key, restarted effect, inactive field, displacement greater than 1,024 on either horizontal axis or greater than 768 vertically increments generation and resets the field clock, displacement and scan cursors. A range increase can trigger a cold refill. GPU particles reinitialize when the generation, R or H changes. Changing visible radius while R is unchanged preserves trajectories.
- **Scheduling.** A cold fill starts with `576 × terrainLevels` candidate visits. A cold tick grants 24 rays. A warm tick accumulates `min(24, credit + dt × (235 + 94 × levels) + 0.72 × (abs(Δx) + abs(Δy)))`. Reserve nine rays before starting a candidate, one for terrain and up to eight for the nearest face. Actual casts spend credit. Carry the sub-integer remainder and a sub-reserve balance. At most 128 candidates are scanned in one update.
- **Distribution.** Cycle levels with separate cursors. Visit local index `(cursor × 223 + 275) mod 576`. The stride is coprime to the grid size. Skip valid unexpired entries. Refresh a hit after `2.8 + 1.6 × level + 0.023 × (index mod 31)` s. Retry misses after 0.63 s, preserving the last good sample for that key. A cold start takes time. A camera cut alone is not a teleport.
- **Height.** Cast at fixed XY from anchor Z + 4,096 to anchor Z − 4,096. Unavailable entries use −1e20. Bilinearly sample four nodes, replacing any neighbor whose difference from the nearest is at least 0.88 pitch with the nearest. If the nearest is missing, prefer the maximum valid corner, then fall back to anchor Z. Hide ground sprites when their nearest node is missing.
- **Cliffs.** At level 0, a sudden rise of more than 36 above the previous floor that also exceeds current particle Z can be deferred up to 0.85 s while collisions are active. This keeps a street-level flake on the street as its nearest node changes to the roof. Held particles use their saved floor.

A vertical query returns one surface. It can pick a roof above the road or a canopy. The cache approximates open-air terrain and cannot describe every layer of a bridge. Only the central 16 × 16 subset of level 0 has measured wall samples. Section 7 describes them.

## 5. How the GPU builds and samples wind

Start from `kSnowWind` and `flowAt` in the shader. The reference evaluates a few traveling periodic functions at each grid point. Particles share the result. This is why gusts sweep across a road as coherent fronts instead of giving each flake independent noise.

Let `N = 16 + 8 × quality` and `Z = 4 + 3 × quality`. Use X as the fastest varying index. For level `l` and node `(i,j,k)`, compute

```text
index = ((l * Z + k) * N + j) * N + i
P     = originXY[l] + (i,j) * (23 / (N-1)) * pitch[l]
h     = k * H / (Z-1)
B     = groundAt(l,P)
```

Use floating-point division. The vertical coordinate h is above the **local surface**. A level is a terrain-following volume. The same Z slice can be higher in world space on a hill.

### Traveling gusts and vertical shear

The following equations use `S, D, T, W, G, L, t` from section 4. `a, b, c` are phase angles. `advance, crosswind, lift` are dimensionless fractions of S.

```text
q = P - 0.78 * L
a = 0.0052 * dot(q,D) + 0.0017 * dot(q,T) + 0.006 * h
b = 0.012  * dot(q,T) + sin(0.39*t + 0.003*dot(P,D)) - 0.007*h
c = 0.017  * dot(P - 0.49*L,D) - 0.9*b + 0.39*t
g = G * (0.36*sin(a) + 0.22*cos(0.7*a+b) + 0.14*sin(c))
g = g / (1 + 0.44*abs(g))
rough     = max(0.35, 1 - 0.65*exp(-h/62))
advance   = max(0.11, 1+g) * rough
crosswind = G * (0.13*sin(b+0.44*a) + 0.08*cos(c))
lift      = G * (0.10*cos(b) + 0.061*sin(c-a)) + max(g,0)*0.29
shelter   = 0
```

The two displacement rates keep smaller eddies from drifting in lockstep with larger fronts. The near-ground speed factor starts at 0.35 and approaches 1 higher up. Setting gusts to zero removes the traveling modulation, while slope and shelter can still bend the flow.

### Upwind shelter and windward lift

Apply these terms when `distance(P,anchor.xy) < Rc + pitch`. Downwind terrain in front of a node produces blockage. Higher terrain behind it, upstream, produces a wake.

```text
front   = groundAt(l,P+D*pitch)     - B
behind  = groundAt(l,P-D*1.5*pitch) - B
block   = smoothstep(18,115,front-h)
shelter = smoothstep(18,165,behind-h)
```

For a valid level-0 face with position F, outward horizontal normal n, tangent τ, actual lower and upper heights z0 and z1, and relative tangent limits lo and hi, add a finite windward pressure term.

```text
gap      = dot(P-F,n)
across   = dot(P-F,τ)
side     = 1 - smoothstep(0,28,max(lo-across,across-hi))
vertical = smoothstep(0,clamp(0.5*(z1-z0),12,72),z1-(B+h))
pressure = gap < 0 ? 0 : side * vertical * (1-smoothstep(0,210,gap))
block    = max(block,pressure)
crosswind += 0.33*pressure*dot(n,T)
```

The `z1 − (B+h)` test is essential. When the sample is above a short object, that face contributes zero pressure. Even perfect particle collisions will look wrong if wind continues to form a vertical updraft above the object.

Finish the obstacle branch and store the velocity and shelter.

```text
advance   *= (1-0.61*block) * (1-0.76*shelter)
crosswind += 0.21*shelter*cos(b+2.7*t)
lift      += 0.29*block + 0.10*shelter*sin(b+3.1*t)
if abs(front) < 0.8*pitch:
    lift += 0.64 * clamp(front/pitch,-0.6,0.7) * exp(-h/120)

cell = float4((D*advance + T*crosswind)*S, lift*S, shelter)
```

### Particle sampling

For particle XY and height above the chosen floor, map `uvw = ((XY−originXY)/(23×pitch), h/H)`. Clamp each component to [0, 0.99999] then multiply by `(N−1,N−1,Z−1)`. Floor for the first node, take the fractional parts and trilinearly blend all eight float4 values. The upper clamp leaves a valid +1 neighbor. Do not blend the final Z layer of one level into the next. A texture implementation must account for texel centers and level boundaries explicitly.

**Sanity check.** With flat ground, `S=420`, zero gusts, quality 3 and H=480, an unobstructed node at h=0 has forward speed 147. In the supplied 60-unit obstacle test it drops to about 62.5. At h=120 both runs give about 380.6. This isolates the field from particle response.

## 6. Ground supply, particle classes and the smoke effect

### The snow on the ground

A `Patch` contains `int2 key, float loose, uint settled, uint moving, float opacity` in that order. There are 576 persistent entries per level. Stable world keys prevent the powder from being dragged around by the camera. A new or mismatched patch starts at supply 0.83 and opacity 1. For matching keys with initialized state, consume the previous step's counters exactly once.

```text
expected = max(1, 0.27 * active * pitch² / (π * R²))
supply   = old.loose + min(0.06, 0.004 * old.settled / expected)
crowd    = old.moving / max(12, 3 * expected)
target   = 1 / sqrt(max(1,crowd))
opacity  = lerp(old.opacity, target, 1-exp(-7*dt))
```

Now update every patch, including new ones. P is the terrain node location, q uses the 0.78 travel factor and I is snowfall intensity.

```text
wave    = sin(0.0052*dot(q,D) + 0.0017*dot(q,T))
shear   = clamp((S*(0.58 + 0.21*G*wave) - 105) / 365, 0, 1.65)
erosion = 0.28 * shear² * supply
supply  = clamp(supply + dt*(0.092*I - erosion), 0, 1)
write Patch(key, supply, 0, 0, opacity)
```

In the particle pass, moving non-air IDs increment `moving` in their nearest patch on a positive dt. Landing air particles with positive density increment `settled` and expire. Make these integer increments atomic. Read only the stable supply/opacity fields while the counts are changing. A crowded area dims gradually. Strong winds scour a patch. Snowfall and landings refill it. Supply affects visibility and hop strength. The source neither transfers individual units of mass between patches nor saves snow depth to disk.

### Persistent IDs, placement and recycling

Use the exact 32-bit wraparound mixer `mixBits` and `hash` from the Step shader. Hash the ID once for class, home band and path eligibility. Re-seed only the spawn-specific attributes on recycling. Preserving ID across frames is necessary for coherent motion.

```text
mixBits(x):
    x = (x XOR (x >> 16)) * 0x7feb352d
    x = (x XOR (x >> 15)) * 0x846ca68b
    return x XOR (x >> 16)
hash(x) = float(mixBits(x) >> 8) / 16777216
seed = mixBits(id + 953u)
type = hash(seed + 2u)
air = type < 0.73
powder = type > 0.955
band = hash(seed + 11u)
home = min(R, band < .014 ? 768 : band < .038 ? 1536 : band < .094 ? 3072 : 6144)
spawn = mixBits(seed XOR mixBits(tick))
angle = 2π * hash(spawn + 1u)
radius = home * sqrt(hash(spawn + 3u))
initialXY = anchor.xy + radius * (cos(angle),sin(angle))
life = 2.6 + 3.6 * hash(spawn + 5u)
s = hash(spawn + 7u)
u = hash(spawn + 9u)
airAltitude = H * lerp(0.045,0.995,hash(seed + tick))
```

**Seed check.** Use logical right shifts and truncate every multiply to 32 bits. ID 55 at tick 1 gives seed 661745559, type ≈0.196105, band ≈0.428507 and spawn 3686919872. It is an air particle. Normal spawning gives s≈0.008410 and u≈0.426706. The test harness overrides these two values to sweep a regular distribution.

The home limits reserve 1.4%, 2.4%, 5.6% and 90.6% of IDs for **overlapping disks** before clamping. The outer group also occupies the center. Respawn new IDs, expired particles, particles outside their home disk or those more than `H+4096` above the anchor. Sample radius as `home × sqrt(random)` with a uniform azimuth. Using a linear radius concentrates snow under the camera.

Set `s` and `u` to independent random values in [0,1), phase `φ = 2πu`. Use a lifetime of 2.6–6.2 s. Newly admitted IDs start aged 0.4 s so a cold start is already visible. Recycled IDs start at age zero. The following values are relative to the local floor.

| Class | Initial altitude | Initial velocity XY, Z | Settling subtraction from target Z | Drag rate |
| --- | --- | --- | --- | ---: |
| Air | Uniform 0.045H–0.995H | 0.85 W, −53 | 42 + 51s | 4.8 |
| Grains | 2 + 14u | 0.38 W, 0 | 29 | 8.2 |
| Powder | 12 + 33u | 0.38 W, 0 | 9 | 8.2 |

### Free flight and hops

Use the trilinear sample's XYZ as the initial target `V`. The lift quantity below uses the local horizontal speed **before** particle-specific variation. Subtract the class settling value above. Inside Rs, add variation and apply the extra ground terms.

```text
kick = length(V.xy) * 0.056 * (0.36 + 0.64*supply)
V.z -= classSettling
if detailed:
    V.xy *= 1.13 - 0.26*s
    V.xy += (sin(φ+3.6*t), cos(1.5*φ+4.2*t)) * 14.5*G
    V.z  += 14*sin(φ+6.2*t)*G
    if grain or powder:
        V.z += kick*(1-smoothstep(5,48,h))
        V.z -= 1.75*max(h-(powder ? 37 : 24),0)
apply any post-edge wind pickup from section 7
velocity = lerp(velocity,V,1-exp(-drag*dt))
position += velocity*dt
```

Save the previous position before integration. Resolve collisions on the proposed motion. With no wall contact, recycle particles below the floor by over 18 or above H by over 42. At the two-unit floor threshold, air deposits and dies. Grains and powder move to floor + 2, keep 86% of their XY velocity and hop with `vz = max(5,kick × (0.6+s))`. Inside the upper tolerance, clamp to floor + H and reflect Z downward at 40% speed. The rising-edge exception in section 7 matters at high frame rates.

### Why the powder looks like smoke

The GPU draws many **soft elliptical billboards**. They use the same wind and obstacle logic as grains, with a higher preferred altitude, smaller settling subtraction and a much larger, fainter footprint. Powder never becomes a colored debug streak. It has no animated texture, separate fluid solver or upward fire buoyancy.

- Multiply the ground alpha by `opacity × supply × (0.24 + 0.76 × smoothstep(40,265,localHorizontalSpeed))`. In free flight also scale by `1 − 0.86 × shelter`. Low supply, still air, deep wakes and crowding all reduce the cloud.
- In a depth-enabled view, additionally multiply powder opacity by `smoothstep(−2,31,sceneDepth−particleDepth)` in linear view-distance units. This softens intersections at the terrain and wall.
- For projected scale px in pixels per source unit, half-width is `clamp((22+33s) × px, 2, 165)` and half-length is 1.45 times that. Orient in screen space with `(cos φ, sin φ)`. Use tint `(0.62,0.72,0.85)` and alpha `min(0.15, 0.049 × combinedAlpha)`.
- For normalized local quad coordinates from −1 to 1, the fragment weight is `max(0,1−dot(uv,uv))²`. Use ordinary alpha blending. The center is very faint. Powder emerges through overlap. In UE, inspect overdraw and pre-exposure before turning up density. A bright horizontal band usually means the alpha or supply terms were skipped.

## 7. How a flake knows when to leave a wall

The 2.0 failure was extrapolation. A single sample at ground + 64 could intercept flakes below a generic 310-unit cutoff. The field faded wall pressure between 160 and 320 units. Contact then retained a plane with a long sideways allowance. A rock could behave like a facade. The 2.1 fix limits **both** pressure and contact, follows the actual surface and hands the same flake back to the wind.

### CPU measurement

[BlizzardWalls.h](../src/NativeMods/BlizzardWalls.h) measures a short wind-facing patch for near nodes 4 through 19 on both axes. Use a comparable collision query in the destination game. Never hold a physics object pointer in particle state.

1. From ground + 24, cast horizontally 210 along D. Require a hit with body identity, `abs(normal.z) ≤ 0.48` and `dot(D, normal.xy) < −0.06`. The latter uses the original normal. Normalize XY afterward to n. Set tangent `τ = (−n.y,n.x)`. The hit XY is F.
2. Probe the top 4 units inside the lip, at `F − 4n`. Cast down from ground + 1,536 to hit Z − 1. Accept a candidate cap only on the same body with `up.z > 0.25` and height at least the hit Z.
3. Start the verified top at hit Z. Test continuation at offsets 32, 112, 320 and 896 above the hit, in order. A support ray crosses from +14n to −14n about the proposed point. Require the same body, projected normal agreement over 0.82 and `abs(nz) ≤ 0.48`. Stop at the first failed height. If a cap is within the next interval, accept it when within 32 of the last verified height or when a support ray at cap − 3 succeeds. A valid higher cap can be used after the last successful check. Without a cap, keep the last confirmed height.
4. At the original hit height, repeat the short support ray at offsets −40τ and +40τ. Bit 0 marks negative support, bit 1 positive. The measured tangent interval runs from −54 or −10 to +54 or +10 respectively. A single narrow post should not stop a wide front of flakes.
5. Store face `(F.x,F.y,n.x,n.y)` and edge `(topZ,sideFlags)`. The bottom is the original terrain node height. Use it as an approximation, especially on slopes. All checks above fit within eight **additional** rays, plus one ground ray, shared by all particles that use this sample.

### Two complementary contact tests

**Visible scene depth first.** The source enables this variant only with sampleable single-sample scene depth. Project the new position. Reject points behind the near plane or beyond the far plane, near image boundaries or on an invalid background. Use point sampling. In the source, `linearZ = projectionOffset / min(rawDepth−projectionScale,−1e−7)`. This specific projection convention belongs to the original renderer. In UE use its matching view transforms and depth helpers.

Let `d = sceneLinearZ − particleViewZ`. Reject if `d < −(2.6 × stepLength + 4)` or `d > 38`. Sample ±2 pixels along X and Y and select the neighbor on each axis closest in depth to the center. Reject jumps exceeding `max(24,0.05 × centerZ)`. Reconstruct two world-space tangent vectors and normalize their cross product. Orient the normal toward the viewer. Reject near-degenerate normals. For view ray `ray = (point−eye)/particleViewZ`, signed offset is `−d × dot(normal,ray)`.

Require offset ≤ 8, previous offset ≥ −2 and approach into the surface. Normals with Z above 0.48 are ground candidates if offset is under 2. Set the local floor from `point.z − offset/normal.z`. Reject undersides below −0.48. For a wall, use normalized XY and `gap = offset/length(normal.xy)`. This test detects geometry such as elevated faces the low horizontal probes missed.

**Cached patch second.** When the depth test misses, or when unavailable, try the nearest level-0 cell to the old XY and then the point 76 units upwind. Cached face lookup rounds to the nearest ground key and subtracts the four-node border. Require a valid normal. The plane test is swept so fast particles can clear the corner between updates.

```text
before = dot(old.xy-F,n)
gap    = dot(new.xy-F,n)
reject if before < -2, gap > 8, or gap >= before - 0.001
k = clamp(before / (before-gap), 0, 1)
crossing = lerp(old,new,k)
reject if either crossing.z or new.z is outside [bottom,top)
reject if either relative tangent coordinate is outside [lo,hi]
reject if visible depth positively shows empty space at the projected face
limits = (top, lo+dot(F,τ), hi+dot(F,τ), 1)
```

One subtlety matters. The cache stores **relative** widths. A held particle stores **absolute** tangent coordinates in the same coordinate frame as its position. Comparing one to the other creates position-dependent releases.

### Enter, swirl, verify, release

Use `plane.w > 0` to indicate contact. A negative `bounds.w` marks a short release interval. The air/grain/powder identity never changes. The particle remains in the same slot.

**Enter.** Save `plane = (n, dot(P.xy,n)−gap, 0.001)` and local floor `min(B,P.z−3)`. Clear the cliff timer. If there is no measured span, initialize a renewable depth-only footprint with top `P.z+6` and tangent center ±9, mode 2. Push out by `n × max(0,3.5+5s−gap)`. Keep 24% of the tangential velocity, add outward `n × (9+14u)` and start Z velocity at `16+22u`. Ensure at least 0.6 s remaining life.

**Verify support at the face.** Project the point on the plane given by `foot = P − (n × gap,0)`. Recheck before and after moving. The source estimates a depth tolerance of `clamp(2.1 × viewZ / (viewportHeight × abs(verticalProjectionScale)), 2, 8)`. Multiply the absolute linear depth difference by a grazing-angle factor `clamp(abs(dot((foot.xy−eye.xy)/viewZ,n)),0.18,1)`. Distinguish three results.

| Result | Meaning | Response |
| --- | --- | --- |
| 1 | Difference within tolerance | Current surface confirmed. Renew a depth-only footprint |
| 0 | Scene lies farther away outside tolerance | Open space. Release immediately |
| −1 | Offscreen, outside depth range or something closer occludes the point | Unknown. Use bounded evidence already available. Never extend from unknown alone |

A measured face uses `lip = 1 − smoothstep(36,110,topZ − P.z)`. A depth-only hit starts with lip zero. If the face point is confirmed and the point 70 units above is clearly open, set lip to one. This turns a recirculating motion into a modest updraft. A nearby top can do this even with long wall time.

**Swirl.** Let `e` be elapsed wall time, `age` the unscaled age and `rate = 0.5 / walltime`. Use the current flow from the wind grid. Do not scale the natural loop period by walltime.

```text
turn   = age*(1.83+0.75*s) + 2π*u
spread = 10 + 27*s
target = 5 + spread*(0.84 + 0.48*sin(0.83*turn) + 0.17*sin(1.74*turn))
target = lerp(target, 6+6*s, lip)
drift  = clamp(0.26*dot(τ,flow.xy),-72,72) * rate
vXY    = τ*(drift + (47-23*lip)*cos(turn)) + n*clamp(4.8*(target-gap),-64,64)
vZ     = (55*exp(-2.1*e)-24*e)*rate + 43*sin(turn)
vZ     = lerp(vZ,24+15*u+9*sin(turn),lip)
v      = lerp(v,(vXY,vZ),1-exp(-14*dt))
P     += v*dt
push P outward if its new gap is under 3
e     += dt*rate
life   = max(0,1.25 + 1.15*u - e)
```

A tall face produces loops, size-dependent spacing and settling. A short face gives positive upward motion near its top. For uninterrupted support, theoretical wall life is approximately 2.5–4.8 s at 1× and 10–19.2 s at 4×. These are ceilings for individual seeds. A particle that reaches the floor + 1 expires. A top or side exit overrides the clock. Holding a particle for the full requested lifetime in empty space would bring back the bug.

**Continue across a wall.** Evaluate the new foot after correcting the gap. Clear depth releases immediately. Confirmed depth renews a depth-only footprint. If a measured face runs out sideways below its top and the surface remains visible, renew the local tangent range ±9. For unknown depth-only support or a lateral end below a measured top, look for an adjacent face 44 and 124 units upwind of the foot. Require normal agreement ≥0.97, distance from the plane ≤5 and valid height and width. Adopt the new limits and floor. A confirmed measured top is a hard exit. No arbitrary global height should replace it.

**Leave the face.** On a real edge, clear the contact clock and cliff timer, keep the plane normal and constant temporarily and set `bounds.w = −0.37 − 0.19s`. Preserve a minimum lifetime of `1+0.7u`. For a crest exit keep at least `18+14u` upward speed. During free flight use the following override after ordinary drag targets are calculated.

```text
pickup = smoothstep(0,0.29,-bounds.w)
bounds.w = min(0,bounds.w + dt)       // when negative
V.xy = lerp(V.xy,W,0.68*pickup)
V.z  = lerp(V.z,14+12*sin(φ),pickup)
```

The particle accelerates through the normal exponential drag. It stays visible while the ground below changes. During pickup, suppress immediate recapture only by a similar plane with normal dot at least 0.95 and offset difference at most 10. A different wall can still intercept it. A rising particle with positive pickup and `P.z ≥ B−1` bypasses the normal two-unit landing threshold. Its air fade uses the larger of ground clearance fade and pickup. Without this exception, the new top can absorb the flake for several high-FPS frames.

### Recorded example

The 60 FPS cached-face test tracks flake 55 at wall time 1×. The wall is at X=0 and its lip is Z=60. The test clock starts at the first integrated sample. Data below is rounded.

| Tick | X | Z | VX | VZ | State |
| ---: | ---: | ---: | ---: | ---: | --- |
| 0 | −5.67 | 26.92 | −13.54 | 23.13 | Deflected |
| 40 | −8.62 | 42.61 | 0.05 | 20.27 | Rising beside the face |
| 86 | −8.60 | 59.68 | 0.00 | 27.28 | Just under the lip |
| 87 | −8.60 | 60.14 | 0.00 | 27.60 | Released |
| 90 | −6.15 | 61.49 | 71.70 | 26.98 | Accelerating |
| 100 | 20.71 | 65.86 | 216.45 | 25.32 | Over the obstacle |
| 120 | 95.52 | 65.17 | 194.50 | −33.63 | Settling downwind |

## 8. Visibility, sprites and wind paths

Simulation happens before view culling. A hidden ID continues to move. The source evaluates range from the starting XY that tick and projects the integrated position. Reject expired or disabled IDs, those outside Rv, behind the near plane, beyond the far plane or outside the frustum padded to 1.05 in NDC.

```text
fade = smoothstep(23,90,viewZ)
fade *= 1 - smoothstep(0.84,1,range/Rv)
fade *= 1 - smoothstep(0.82,1,range/home)
fade /= 1 + (range/1350)²
fade *= smoothstep(0,0.21,age) * smoothstep(0,0.24,life)
```

Reject if the sampled scene is closer than the flake by more than `max(1.5,0.0015×viewZ)`. Apply the powder depth fade from section 6. Free particles fade near the top with `1−smoothstep(0.86,1.02,h/H)`. Free air also fades from floor to 17 units above it, with the pickup exception. Held particles use `0.76 × sqrt(2 × rate)` instead of the free-particle height and shelter factors. The ground-supply factor still applies to held non-air IDs.

Reduce overdraw for small R by admitting the same seeded subset each tick. Use `spacing = clamp(R/6144,0.125,1)` and draw only when `hash(seed+19) ≤ min(1,1.9 × spacing²)`. This considers the larger of the simulation and visibility distances. Multiply by weather intensity and the relevant density control. Discard combined alpha below 0.005.

Let `px = 0.5 × viewportHeight × verticalProjectionScale / viewZ`. Convert per-axis pixel offsets to NDC with `2 / viewportSize`. The vertex stage uses instance ID to fetch one sprite. Vertex ID selects one of four signed quad corners. Apply the two half axes multiplied by clip W so their pixel size remains correct. Keep RGB source-alpha / one-minus-source-alpha blending, no depth writes, depth testing and no backface culling. The original uses a conventional less-or-equal projection. Follow the destination view's depth convention.

| Sprite | Half-size and tint | Alpha before fragment kernel |
| --- | --- | --- |
| Air | `clamp((1.15+1.34s)×px,1.05,8.5)` pixels, RGB (0.73,0.83,0.95) | `min(0.92,alpha×0.67×(0.65+0.35s))` |
| Grain | `clamp((0.86+1.1s)×px,1.05,8.5)` pixels, same RGB | `min(0.92,alpha×0.47×(0.65+0.35s))` |
| Powder | Wide rotated ellipse from section 6 | `min(0.15,alpha×0.049)` |
| Debug path | Velocity-aligned tapered shape | Negative marker with magnitude `min(0.96,alpha×0.88)` |

Wind paths select stable non-powder IDs with `hash(seed+23) < 0.092` in flight or 0.24 while held. Project a tail point at `P − velocity × 0.059`, or 0.112 seconds while held. Measure its screen displacement in pixels. Half-width is `clamp(2.5 × px,1.27,7)`. Add up to 46 pixels of half-length from half the projected displacement. Shift the center backward so the leading end remains near the true particle. Lengths respond to perspective, while color uses full **3D speed**.

- Blue through 245 units/s, RGB (0.12,0.48,0.96).
- Cyan over 245 through 490, RGB (0.14,0.79,0.99).
- Gold over 490, RGB (1,0.695,0.30).

For the path kernel divide local X by `0.64+0.36×smoothstep(−1,0.73,y)`, use `max(abs(y)−0.59,0)/0.41` as rounded-end distance, fade by one minus smoothstep of the squared radius, and brighten toward the head by `0.35+0.65×smoothstep(−1,0.64,y)`. Snow and powder use the softer squared radial kernel. No texture fetch is needed for the GPU snow shapes.

## 9. Performance, synchronization and failure modes

The previous frame may still be using the persistent buffers. Declare that dependency before modifying them. Clear only the visible header. If depth is available, finish preceding depth writes and make it readable to compute. Make Wind's patch and field writes visible to Step. Make the compacted draw list visible to vertex fetch, the counter visible to indirect draw and the optional statistics copy visible to transfer. Restore the appropriate depth usage for the transparent draw. These are resource dependencies, not a reason to wait for the GPU on the game thread.

**Feedback.** Timestamp the complete Blizzard command range. Consume completed frame slots without blocking. Copy only eight counter words on a reset or every 120 rendered frames. The timestamp loop can sample more frequently than those logs. If timing is unavailable, use the requested count. The reported average is a smoothed GPU pass time, excluding CPU scene queries and the rest of the game.

```text
on request, budget or generation change:
    limit = requested
    reset average and feedback count
    advance revision to invalidate older timings
on valid completion for current revision:
    average = first ? ms : 0.92*average + 0.08*ms
    every 12 valid completions:
        if average > 1.08*budget: limit = max(min(requested,5000), floor(0.8*limit))
        if average < 0.80*budget: limit = min(requested, limit+max(floor(requested/20),2000))
```

Only the first `limit` IDs run. Newly admitted IDs initialize in place. The hysteresis helps avoid oscillation. Quality, overdraw and render resolution remain separate costs, so the budget is a target. If large translucent clouds dominate GPU time, profile covered pixels before increasing the particle count.

**Counters.** `simulated` is active/requested. `drawn` counts emitted sprites. `distant` counts emitted sprites over 768 units. `wall` counts all held IDs before visibility rejection. `inView` counts emitted held sprites. `depthHits` includes successful scene-depth contacts with floors and walls. A zero depth-hit count is expected on the cache-only variant. The depth test can still hide sprites during rasterization.

## 10. Classic and companion snowfall

### Classic Blizzard

The [Classic wind cache](../sdk/luau/examples/world-snow-blizzard/res/wind.luau) and [Classic integration](../sdk/luau/examples/world-snow-blizzard/res/main.luau) are useful when custom compute is unavailable. They are a different approximation from the GPU equations.

- The near region uses a 19 × 19 cache with 96-unit pitch and 768-unit half extent plus a spare border. Probe up to five new or stale terrain samples per tick. Each uses a downward cast and, when possible, an upwind ray of 480 and a forward ray of 210 from ground + 24. Additional picks are shared across wall and distant samples. The mod's tests bound total use to 28 per update.
- Two moving spatial wave scales generate high wind. Near-ground flow bends along the obstruction gradient, slows in the wake and gains lift from slope and blockage. Low and high velocities interpolate over height. Loose material is consumed by shear and replenished by snow. The surface state is local to the cache.
- Faces are cached in 84-unit bands. A parallel offset ray estimates orientation. A downward cap check and short continuation test bound support. Grain settling uses downward acceleration 550. Ground kicks respond to exposure. At an open lip, the Classic particle keeps 0.4 s of wind pickup. Contact uses the same `0.5/walltime` clock rule.
- The script splits dt into steps at most about 1/30 s. At 100%, the near pools contain 584 airborne flakes, 320 grains and 64 plumes. Each complete doubling adds 160, 48 and 16 respectively in an overlapping ring. Partial rings use log-base-two weighting. Reserve heads first and trim extra trail samples to stay within 4,000 sprites.
- The Classic `drift.dds` atlas has one grain cell and one diffuse powder cell. Classic can add two progressively smaller, fainter samples along a plume's velocity. The GPU instead computes one soft kernel per powder sprite. Do not port the Classic trail count as a required GPU multiplier.

### Independent World-space Snow

[The companion script](../sdk/luau/examples/world-snow/res/main.luau) seeds 256-unit columns by signed world coordinates. At 100% it takes 60 of 120 potential IDs per tile. Falling speed is 122–202 times the speed multiplier. X/Y wander is a small sinusoid. A 1,680-unit vertical period with a floor 210 below the anchor gives continuous looping. The visible capsule has radius 790, with movement lead capped at 850 or 0.9 s. Motion changes which tiles are alive. It does not translate every snowflake. In the Unreal game, existing precipitation can fill this role. Use an original flake material in that project.

## 11. Proposed Unreal Engine 5 design

### Pick the owner first

For close behavioral agreement, start with a small project C++ rendering plugin. Let a world subsystem own weather and collision sampling. Let compute shaders own the particle and patch buffers. Let the render thread submit passes through the Render Dependency Graph (RDG). Use one indirect draw per participating view. This mirrors the known data flow, makes the synthetic test portable and gives a programmer control over the exact counters, contact state and phase functions. Keep the game's ordinary snowfall as an independent system.

**First inspect the destination.** Open the project's `.uproject`, source tree, target files, enabled plugins, default renderer settings and existing weather interface. Record engine branch, target RHIs, shader model, supported indirect draws, compute/UAV support, forward or deferred rendering, MSAA, depth access, camera count, world origin policy, day/night exposure and actual standing player height. Build the unmodified project first. The names below are a proposed layout. Verify the public extension points and shader parameter types against that branch before coding.

| Suggested location under Plugins/Blizzard | Responsibility |
| --- | --- |
| `Blizzard.uplugin` and `Source/Blizzard/Blizzard.Build.cs` | Runtime module, project dependencies including Core, CoreUObject, Engine, RenderCore and RHI. Only add Renderer if public APIs in the target branch require it |
| `Private/BlizzardModule.cpp` | Register the plugin shader source root and shader types early, unregister view hooks and release render resources on shutdown |
| `Public/BlizzardSettings.h` and `Public/BlizzardSubsystem.h` | Settings asset, Blueprint-facing weather input, debug controls and per-world update |
| `Private/BlizzardSampler.cpp` | Terrain keys, trace scheduler, face, top and side tests from sections 4 and 7 |
| `Private/BlizzardFrame.h` | Immutable snapshot and explicit GPU record definitions with stride assertions |
| `Private/BlizzardViewExtension.cpp` | Select eligible views, supply view uniforms and scene textures, handle view rectangles and exposure |
| `Private/BlizzardRenderer.cpp` and `Private/BlizzardShaders.cpp` | Persistent pooled resources, shader parameter declarations, RDG passes, indirect drawing, profiling and feedback |
| `Shaders/Private/BlizzardCommon.ush` | Seeds, coordinates, terrain, shared parameters and force functions |
| `Shaders/Private/{Wind,Integrate,Compact,Sprite}.usf` | Field and patch update, particle step with depth permutation, visibility and rendering |
| `Private/Tests/BlizzardTests.cpp` | Fixture upload, GPU comparisons, cache scrolling, settings and lifetime checks |

For a plugin defining global shader types, use an early loading phase such as `PostConfigInit`. Map a virtual path such as `/Plugin/Blizzard` to its Shaders directory when the project does not already map it. Register compute, vertex and pixel entry points and gate permutations on supported platforms. Validate cooking early. Epic describes [plugin shader setup](https://dev.epicgames.com/documentation/unreal-engine/overview-of-shaders-in-plugins-unreal-engine?lang=en-US) and [global shaders](https://dev.epicgames.com/documentation/unreal-engine/adding-global-shaders-to-unreal-engine).

### Coordinates, scale and wind

Keep the numerical model in source units initially. Convert at the world-query and rendering boundaries. This preserves the numerical wavelengths, thresholds, hop gravity, radius and random distributions. Unreal's default length unit is the centimeter. Check the project scale against [Epic's units guide](https://dev.epicgames.com/documentation/en-us/unreal-engine/units-of-measurement-in-unreal-engine).

`cmPerUnit = standingHeightCm / 128` is a proposed art calibration. Use a known upright character height, not a crouch-dependent capsule value. A 180 cm player gives 1.40625 cm per simulation unit.

| Reference quantity | Simulation value | Example in UE |
| --- | ---: | ---: |
| Near terrain pitch | 80 | 112.5 cm |
| Test obstacle | 60 | 84.375 cm |
| Stock height | 256 | 360 cm |
| Recorded height | 480 | 675 cm |
| 1× and 8× radii | 768 and 6,144 | 1,080 and 8,640 cm |
| Wind example | 420 units/s | 590.625 cm/s |

Keep a stable high-precision simulation origin O in world centimeters. For scene queries use `worldCm = O + p × cmPerUnit`. For incoming positions use `p = (worldCm − O) / cmPerUnit`. For incoming velocities and accelerations divide by cmPerUnit once. Directions, normals, seconds, percentages, hashes and counts are dimensionless or already correct. Establish +X forward, +Y right, +Z up and test a +X wind and a 90° turn. If the game gives m/s multiply by 100 before conversion. If it gives a normalized weather strength use section 4 instead. Applying both conversions will distort gust speeds.

Use translated world space when projecting GPU positions. Add the view translation to the high-precision origin before converting it to a float, then add the scaled local particle. The matching inverse must give a point back in the same local frame. Epic explains the precision tradeoffs in [Large World Coordinates rendering](https://dev.epicgames.com/documentation/en-us/unreal-engine/large-world-coordinates-rendering-in-unreal-engine-5).

Do not zero the field every time the player moves. If intentionally changing O within the same world, apply `Δ = (Oold−Onew) / cmPerUnit` once to local positions, grid origins, face points and camera. Add Δ.z to valid floors and tops. Add `dot(n,Δ.xy)` to plane constants and `dot(τ,Δ.xy)` to absolute tangent endpoints. Leave the invalid floor sentinel, velocities, lifetimes, relative widths and flags alone. Preserve global integer keys, integrated travel L and gust phase. Evaluate phase constants for the absolute origin in high precision on the CPU, then add the local contributions on the GPU. Reduce complete trigonometric arguments modulo 2π only after each coefficient is applied. A true teleport or world change can reset generation.

### Weather and scene queries on the game thread

- Expose a weather input containing horizontal travel direction, strength or speed, snowfall [0,1], enabled flag and a stable world identifier. Select a single anchor for each simulation. Prefer player feet or the vehicle base. Avoid camera bob. Use the same timestep for wind and particle motion.
- Pick a trace channel for snow-blocking geometry. Include walkable terrain, structures and deliberate scenery blockers. Exclude the owner, triggers and cosmetic foliage unless the art direction demands their collision. Use a consistent body or component plus instance identity within a set of support tests. Verify collision proxies match silhouettes on rocks and parapets.
- Run the bounded query scheduler. For asynchronous queries associate each result with world, generation and world key. Discard stale jobs. Never send UObject, physics body or stack pointers to render work. Send value data with a monotonic simulation serial and immutable ownership. Invalidate in-flight data when ending play or changing world.
- Keep a state per world and simulation anchor. Ensure Play In Editor, game and preview worlds cannot share pooled state accidentally. Exclude thumbnails, reflection captures, shadow views and secondary scene captures by default. Choose the project's pause and time-dilation policy explicitly.

### Mapping the existing menu

Expose the section 2 settings in a data asset and route runtime changes through the next packet. Keep integers in UI units until conversion. Map Same Time to ordinary precipitation plus Blizzard, Override to Blizzard as the sole snow layer, and Yield to a fallback only when the ordinary snow provider is absent. In the original host these select append, replace and fallback on the snow effect slot. A project that already manages precipitation can implement the same choices in its weather controller. The Classic renderer is a separate CPU implementation. Only offer that switch if an equivalent fallback exists. Keep the explicit GPU defaults and the installed preset separately selectable.

### When Niagara is the right owner

If the game already centralizes VFX in Niagara, a second implementation route is a GPU emitter with persistent attributes, a Grid3D or custom buffer data interface, ordered simulation stages and sprite renderers. Carry the five flake vectors, explicit stable IDs and class flags. Fill the velocity grid and update patch counters before particle integration. A custom data interface or dedicated pass may be needed for exact integer atomics, persistent keys, visibility counts and tracing inputs. Check Niagara bounds for the largest radius, height, retained walls and acceleration. Test with scalability culling enabled. Keep grains and powder in the same solver even when their materials differ.

Choose **one** owner of the particle update. A custom RDG simulation feeding a Niagara renderer would require a GPU data interface bridge and explicit scheduling. Avoid copying every particle back to the CPU. Depth and distance fields are possible collision inputs. A signed distance alone does not establish a finite top or an object's identity. Preserve the edge tests and compare the project's actual meshes, thin walls and off-screen behavior. See Epic's [Niagara collision modes](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/Niagara/ENiagaraCollisionMode) and [mesh distance fields](https://dev.epicgames.com/documentation/en-us/unreal-engine/mesh-distance-fields-in-unreal-engine).

## 12. Render graph implementation plan

### Define the lifetime of each resource

Keep flakes and patches across frames. Keep wind across views or skipped simulation ticks if needed. Upload frame constants, packed terrain and faces from the immutable snapshot. Separate structured buffers for large tables make array stride explicit. Make compact sprites, counters and draw arguments per view. Match each structured record with an explicit CPU layout, 32-bit integers and floats. Verify `sizeof`, field offsets and reflected array strides. The original 15,632-byte frame block is a reference layout. A UE shader parameter struct will have its own packing rules.

Register a pooled buffer at the start of each graph that needs it. Extract newly created persistent buffers to render-thread-owned storage that survives graph execution. Never retain transient RDG handles past graph execution. Declare SRV, UAV, indirect argument, color and depth accesses in the pass parameters. Let the graph schedule dependencies. See [RDG](https://dev.epicgames.com/documentation/en-us/unreal-engine/render-dependency-graph-in-unreal-engine), [buffer extraction](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/RenderCore/FRDGBuilder/QueueBufferExtraction) and [external buffer registration](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/RenderCore/FRDGBuilder/RegisterExternalBuffer).

A scene view extension is an integration option. Inspect `PrePostProcessPass_RenderThread` and supported alternatives in the target engine. Choose a point with valid opaque scene depth and a writable HDR color target, taking account of the project's translucency, fog, upscaling and post-process order. Epic's [view extension example](https://dev.epicgames.com/community/learning/knowledge-base/0ql6/unreal-engine-using-sceneviewextension-to-extend-the-rendering-system) illustrates the mechanism. An earlier translucency integration may suit a project needing velocity or separate translucency support.

### Proposed pass order

This is scheduling pseudocode. The reference fuses integration and compaction for one view. Splitting them in UE lets each eye see the same integrated particles.

```text
state = find render state by (world, anchor)
register persistent Flakes and Patches or allocate and initialize
bind immutable Packet and primary view
if generation or capacity requires full reset:
    invalidate old IDs and patches, reset feedback
if this simulation serial has not advanced yet and dt > 0:
    WindCS      reads Packet
                updates Patches from previous counts, writes Wind
    IntegrateCS reads Packet, Wind, optional primary scene depth
                updates Flakes and atomically adds to Patches counts
    mark this serial consumed exactly once
for each participating view:
    initialize per-view counters and draw arguments
    CompactCS   reads Flakes, Patches, view data, optional depth
                appends visible Sprites, updates instance count
    SpriteVS/PS reads Sprites and indirect arguments
                blends into loaded color with read-only depth
schedule occasional counter/timestamp collection
extract persistent resources when newly allocated
```

In a split implementation recompute per-ID visual factors or store precomputed fade, size, range and path metadata for the per-view pass. The source uses some **pre-step** values, especially range. Preserve them for strict parity. Initialize newly admitted IDs even if the count shrinks then grows. During pause reproject the state without consuming patch counters or running new RNG. For stereo choose one depth authority or cache-only simulation and per-eye depth culling. Avoid two contact updates per game frame.

### Translation checklist

1. Start with the supplied assembled programs. Port common helpers once to HLSL. Map `vec4` to `float4`, `mix` to `lerp`, `fract` to `frac` and `inversesqrt` to `rsqrt`. Use unsigned constants for the 32-bit seed mixer. Handle negative wrap using floor. Use explicit X-fastest indexing and `[numthreads(128,1,1)]` with a bounds check. Inspect the HLSL compiler output for unwanted half precision around depth and phase.
2. Port `Wind.comp` as one group of independent lanes. Patch counters are consumed and cleared here. Keep a separate dispatch boundary before `IntegrateCS`. A group barrier only coordinates one group. Use separate shader permutations corresponding to `Step.comp` and `Depth.comp`. Read only supply and opacity in the particle stage while integer counts change.
3. For a compact list use `InterlockedAdd(Count[0], 1u, slot)` to retrieve the old slot. Keep capacity at least the maximum active ID count, or clamp the final indirect instance count as well as writes. If using a separate count UAV, add a small finalize pass to build the draw arguments. Follow the target RHI's indirect argument type, alignment and resource flags. The Vulkan example uses a non-indexed strip with four vertices per instance, equivalent to two triangles. A six-vertex triangle list needs corresponding corner indexing and a different count. Preserve the strip winding or disable face culling.
4. Use the view's correct jittered transform for the depth texture being sampled. Convert clip coordinates to view pixels, add ViewRect.Min and normalize by the actual buffer extent. Account for API Y orientation. For each neighbor offset by two **buffer pixels**. Reconstruct linear view depth or translated world position with the engine helpers for that projection. Respect reversed Z, sky clear values, near clipping and dynamic resolution. Test with a plane at known distance. A wrong sign here can make every particle look like a collision.
5. Bind only supported depth resources. If multisampled depth has no suitable resolved representation for this pass, choose the cache variant. Use the engine's near-or-equal convention for the raster depth test, disable depth writes and load the existing color. Apply the source soft kernels in linear color, matching scene pre-exposure. Preserve destination alpha where the project encodes other data there. Avoid adding a second alpha multiplication under premultiplied blending.
6. Profile wet-looking highlights, fog and temporal trails in dusk, daylight and a moving camera. If adding motion vectors, derive previous world positions and previous view transforms and reject history across respawns. Start without extra blur on debug paths. Keep debug colors legible. Verify feature permutations in a cooked build.

### Build in this order

| Milestone | Required proof before continuing |
| --- | --- |
| A. Synthetic field | Known seeds and one obstacle produce the numbers in section 13. Slice the wind grid at h=0 and h=120 |
| B. Persistent trajectories | Fixed camera, flat ground and cache-only contact reproduce lip release and sustained wall contact. No compaction or budget adaptation yet |
| C. Visible particles | Render one known ID, then 5k, then 100k. Verify screen size, depth rejection, normal snow and path colors |
| D. Moving world | Scroll the cache in both directions, stream terrain, turn the wind and teleport. Add measured faces and screen contacts separately |
| E. Powder and production controls | Verify erosion, settling, powder softness, full slider range and independent falling snow. Save the working preset |
| F. Scale and ship | Enable adaptive timing, test 200k, resolution changes, pause, multiple views and packaged target platforms. Capture comparable footage |

## 13. Reproduction and acceptance tests

### Measured fixtures

The portable pack includes the original GPU test, assembled shader inputs, its log and a sampled trajectory table. On this PC all five standalone shaders compiled and passed SPIR-V validation. Rerunning the three compute programs on the RTX 4090 reproduced the saved CSV byte for byte. This tests the source implementation. The UE implementation is still to be built.

Set a flat floor at Z=0 with a vertical face at X=0, outward normal (−1,0), top Z=60 and tangent span ±54 for the bounded measured face. Use the following inputs in source units.

```text
IDs = 0..127                    seed s = (id+0.5)/128
u = ((id*31)%128+0.5)/128       life = 5, age = 0.5
P = (-8.25,0,27)                v = (250,0,0)
anchor = (0,0,0)                W = (420,0), G = 0, I = 1
Rv = Rs = Rc = 768              H = 480, quality = 3
grid origin = (-880,-880)       pitch = 80, supply = opacity = 1
eye = (-200,0,50)               look +X, right +Y, up +Z
image = 512 x 512               dt = 1/fps
```

The trajectory fixture **preloads velocity (155,0,0) throughout the sampled grid**. It uses 420 for free wind pickup. Running the full wind solver every step changes this test. The isolated wind test dispatches that solver separately. The cache case fills all 256 faces with the same measured patch. The depth case projects a synthetic depth surface without those faces for the main trajectory. Consult `field`, `upload` and `trajectory` in the harness for exact setup.

| Case | Result in the supplied run | What to compare in UE |
| --- | --- | --- |
| Field sample (i=18,j=19) | At h=0, VX 62.5 blocked vs 147 open. At h=120, 380.6 in both | Low flow slows by more than 25%. At h=120 the X and Z differences should be below 0.01 in the controlled fixture |
| Lip, both contact sources, 30/60/144 FPS, 1× and 4× | Each run had 128 contacts, 128 releases, 128 carried downwind, zero deaths. Mean release by case 1.13–1.17 s | Zero held samples at or above 60 for cache or 60.8 for depth. At least 90% clear Z>58.5 on release and at least 90% reach X>12, VX>130, Z>59 within the run |
| Already above or beside | At Z=90 or Y=79 there is no false contact | Verify on the first step. For the side test bound the depth plane too |
| Tall wall | Top 1,400, starting Z=110. All 128 held at first hit and after two seconds | Initial contact for every ID. At least 83% held after two seconds under this exact setup |
| Raised terrain | 60, 78 and 96-unit ledges at 144 FPS, start 55 below the top. 128 cleared each and continued | Over 80% crest and ≥95% of those reach X>20, VX>145, Z≥top−2. Track original seeds to exclude respawns |
| Connected lateral patches | 80-unit spacing, extra Y flow 580, 4×. All 128 held after seven seconds | ≥90% still held. Avoid releasing at the first arbitrary patch boundary |

The CSV includes 5,808 rows, 12 example IDs at intervals of 11, 121 samples each, two contact sources and two wall multipliers. `time` is the **walltime multiplier**. For seconds since the first post-step sample use `tick / 60`. `wall` is the scaled clock and `mode` is bounds.w. The first tick is already integrated. Compare by `(source,time,id,tick)`. Floating point differences, projection conventions and depth quantization can shift a release by a tick. Prefer the invariants above over a file hash when comparing different RHIs. Plot X/Z and VX through release, with ID 55 as the first example. Preserve the initiating seed to rule out invisible recycling.

### Additional game-level checks

- Solo each layer. At zero powder, grains and clouds disappear together. At zero density, air disappears while loose snow remains. With both sliders zero or calm weather, clear the field. Re-enable without a spike of stale IDs.
- Use 1× and 8× visibility with 8× simulation and a clear view. Record total and distant emissions. Lower collision and verify distant drawing still works. Lower simulation and confirm the far field becomes simpler. Verify H=256 and H=480 on a slope.
- Move through the world origin, along both axes, across ring boundaries and through a level stream. Turn the camera in place. Watch for sliding footprints, a vertical wall above the rock, powder popping onto roofs and wakes reversing. Test a narrow post, tall facade, raised curb, concave corner, overhang, obscured wall and wind from both sides.
- Freeze time and move the camera. Check particle age, supply and count stay fixed. Exercise 30, 60 and 144 FPS plus a 100 ms hitch. Compare cache-only with depth on. Confirm scene captures do not advance time twice. Record pressure, shelter, valid heights, top limits and the three support outcomes in optional developer views.
- Capture GPU timestamps for wind, integration, compaction and draw, plus CPU trace cost, frame time and active/visible/held counts. Compare the same camera, resolution, count, height and debug mode. On this PC, the single-sample 2,540 × 1,391 game log at 100k and Q3 shows a median reported smoothed cost around 0.063 ms. The MSAA 1,280 × 720 test at 200k and Q4 is around 0.102 ms. These are different workloads and logged samples of one GPU pass. Set the destination budget from measurements on its own target hardware.
- Ship the new implementation with a small test map, repeatable preset, screenshots of each collision source, wind-path clip and performance report. Label any deviations in the project documentation.

### Source reading map

Paths in this table are relative to the Viblivion repository root. Shader line numbers describe the captured version. Search by symbol if they move.

| Read first | What it establishes |
| --- | --- |
| `sdk/luau/examples/world-snow-blizzard/res/main.luau` and `wind.luau` | UI, defaults, GPU handoff, Classic fallback and Classic flow |
| `src/NativeMods/GameBlizzard.h`, `GameBlizzard.inl`, `BlizzardWalls.h` | Weather conversion, CPU grid, scan budget and finite face measurement |
| `src/RHI/Blizzard.h` | Transfer layout and dimensions |
| `src/RHI/Vulkan/VkBlizzardShaders.inl` | Shared definitions near 3, Wind near 99, contacts near 185, integration near 410, rendering near 626, source assembly near 659 |
| `src/RHI/Vulkan/VkBlizzard.cpp` | Resource lifetime, shader pipelines, draw, feedback and logging |
| `sdk/native/include/viblivion_effects.h` and `sdk/luau/examples/world-snow/res/main.luau` | Native interface and separately rendered ordinary snowfall |

For host integration in the full repository, follow `src/TESShared/Sky/Precipitation.cpp` near 977, `src/NativeMods/NativeMods.cpp` near 2271, `src/NativeMods/Effects.inl` near 104 and 209, `src/NativeMods/Luau/Effects.inl` near 97 and `src/NativeMods/GameSceneParticles.inl` near 98. Check `src/Oblivion/Misc/Main.cpp` near 3620 and 3665 for frame timing. Additional references are `toolchain/tests/native-mods/weather_effects.cpp` and `toolchain/tools/shader_precompile/shader_precompile.cpp`. These host files require the original checkout. They are not dependencies of the Unreal design.
