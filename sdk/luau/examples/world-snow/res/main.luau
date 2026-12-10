local effects = require("viblivion.effects")
local particles = require("viblivion.scene-particles")
local settings = require("viblivion.settings")
local page = require("viblivion.mod-page")
local slot = "weather.snow"
local priority = 10
local modes = {"fallback", "replace", "append"}
local state = {}
assert(settings.add("composition", {label = "Snow interaction", minimum = 0, maximum = 2, step = 1, initial = 1}))
assert(settings.bind("composition", state))
assert(page.segments("composition", {"Yield", "Override", "Same Time"}))

local function slider(key, label, suffix, low, high, step, initial)
    assert(settings.add(key, {label = label, suffix = suffix, minimum = low, maximum = high, step = step, initial = initial}))
    assert(settings.bind(key, state))
    assert(page.slider(key))
end
slider("height", "Maximum spawn height", " units", 210, 1470, 70, 630)
slider("speed", "Fall speed", "%", 25, 300, 5, 100)
slider("density", "Snow density", "%", 0, 200, 10, 100)

local flakesPerColumn = 60 -- At 100% density.
local vec = vector.create
local texture = "textures/sky/snowflake.dds"
local tileSize, radius = 256, 790
local below, period = 210, 1680 -- Full vertical extent at maximum height.
local previous, worldId
local clock, fallTime, velocity = 0, 0, vec(0, 0, 0)
local tiles = {}

-- Each column owns its seeds. A newly visible column is already snowing.
local function seedColumn(x, y)
    local seed = bit32.bxor(x * 73856093, y * 19349663)
    local function random()
        seed = (1664525 * seed + 1013904223) % 4294967296
        return seed / 4294967296
    end
    local flakes = {}
    for i = 1, flakesPerColumn * 2 do
        flakes[i] = {
            x = (x + random()) * tileSize, y = (y + random()) * tileSize,
            phase = random()*period, speed = 122 + 80*random(), radius = 1.3 + 2.2*random(),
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
    fallTime += dt * state.speed / 100
    local count = math.round(flakesPerColumn * state.density / 100)
    if count == 0 then return end
    local speed = vector.magnitude(velocity)
    local lead = velocity * math.min(0.9, 850 / math.max(speed, 1))
    local ahead = anchor + lead
    local leadSquared = math.max(vector.dot(lead, lead), 1)
    local xmin = math.floor((math.min(anchor.x, ahead.x) - radius) / tileSize)
    local xmax = math.floor((math.max(anchor.x, ahead.x) + radius) / tileSize)
    local ymin = math.floor((math.min(anchor.y, ahead.y) - radius) / tileSize)
    local ymax = math.floor((math.max(anchor.y, ahead.y) + radius) / tileSize)
    local floorZ = anchor.z - below
    local depth = state.height + below
    for x = xmin, xmax do
        local column = tiles[x] or {}
        tiles[x] = column
        for y = ymin, ymax do
            local flakes = column[y] or seedColumn(x, y)
            column[y] = flakes
            for i = 1, count do
                local f = flakes[i]
                local z = (f.phase - f.speed*fallTime - floorZ) % period
                if z >= depth then continue end
                local px = f.x + 10*math.sin(clock*0.65 + f.phase)
                local py = f.y + 7*math.cos(clock*0.52 + f.phase)
                local delta = vec(px - anchor.x, py - anchor.y, 0)
                local along = math.clamp(vector.dot(delta, lead) / leadSquared, 0, 1)
                local distance = vector.magnitude(delta - lead*along)
                if distance >= radius then continue end
                -- Changing the anchor only recycles flakes at the top/bottom edges.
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

local mode = state.composition
assert(effects.register(slot, priority, modes[mode+1], snowfall))
return {
    onFrame = function()
        if state.composition ~= mode then
            mode = state.composition
            assert(effects.configure(slot, priority, modes[mode+1]))
        end
    end,
}
