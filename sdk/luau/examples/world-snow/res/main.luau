local effects = require("viblivion.effects")
local particles = require("viblivion.scene-particles")
local vec = vector.create
local texture = "textures/sky/snowflake.dds"
local tileSize, radius, depth = 256, 790, 840
local previous, worldId
local clock, velocity = 0, vec(0, 0, 0)
local tiles = {}

-- Each column owns its seeds. A newly visible column is already snowing.
local function seedColumn(x, y)
    local seed = bit32.bxor(x * 73856093, y * 19349663)
    local function random()
        seed = (1664525 * seed + 1013904223) % 4294967296
        return seed / 4294967296
    end
    local flakes = {}
    for i = 1, 15 do
        flakes[i] = {
            x = (x + random()) * tileSize, y = (y + random()) * tileSize,
            phase = random()*depth, speed = 61 + 40*random(), radius = 1.3 + 2.2*random(),
        }
    end
    return flakes
end

local function snowfall(frame)
    local anchor, dt = frame.anchor, math.clamp(frame.dt, 0, 0.25)
    local moved = if previous then anchor - previous else vec(0, 0, 0)
    if frame.restarted or worldId ~= frame.worldId or vector.magnitude(moved) > 1500 then
        tiles = {}
        velocity = vec(0, 0, 0)
    elseif dt > 0 then
        local measured = vec(moved.x, moved.y, 0) / dt
        velocity += (measured - velocity) * (1 - math.exp(-8*dt))
    end
    previous, worldId = anchor, frame.worldId
    clock += dt
    local speed = vector.magnitude(velocity)
    local lead = velocity * math.min(0.9, 850 / math.max(speed, 1))
    local ahead = anchor + lead
    local leadSquared = math.max(vector.dot(lead, lead), 1)
    local xmin = math.floor((math.min(anchor.x, ahead.x) - radius) / tileSize)
    local xmax = math.floor((math.max(anchor.x, ahead.x) + radius) / tileSize)
    local ymin = math.floor((math.min(anchor.y, ahead.y) - radius) / tileSize)
    local ymax = math.floor((math.max(anchor.y, ahead.y) + radius) / tileSize)
    local floorZ = anchor.z - 210
    for x = xmin, xmax do
        local column = tiles[x] or {}
        tiles[x] = column
        for y = ymin, ymax do
            local flakes = column[y] or seedColumn(x, y)
            column[y] = flakes
            for _, f in flakes do
                local px = f.x + 10*math.sin(clock*0.65 + f.phase)
                local py = f.y + 7*math.cos(clock*0.52 + f.phase)
                local delta = vec(px - anchor.x, py - anchor.y, 0)
                local along = math.clamp(vector.dot(delta, lead) / leadSquared, 0, 1)
                local distance = vector.magnitude(delta - lead*along)
                if distance >= radius then continue end
                -- Changing the anchor only recycles flakes at the top/bottom edges.
                local z = (f.phase - f.speed*clock - floorZ) % depth
                local fade = math.clamp(math.min((radius-distance)/150, z/65, (depth-z)/65), 0, 1)
                -- The shipped flake occupies the lower-right 16 by 16 pixels of its 64px texture.
                particles.sprite(texture, vec(px, py, floorZ + z), f.radius, 0xe6eef6,
                    fade*frame.intensity*0.84, 0.75, 0.75, 1, 1)
            end
        end
        for y in column do
            if y < ymin or y > ymax then column[y] = nil end
        end
    end
    for x in tiles do
        if x < xmin or x > xmax then tiles[x] = nil end
    end
end

assert(effects.register("weather.snow", 10, "replace", snowfall))
return {}
