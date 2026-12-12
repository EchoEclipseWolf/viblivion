local effects = require("viblivion.effects")
local particles = require("viblivion.scene-particles")
local settings = require("viblivion.settings")
local page = require("viblivion.mod-page")
local slot = "weather.rain"
local priority = 10
local modes = {"fallback", "replace", "append"}
local state = {}
assert(settings.add("composition", {label = "Rain interaction", minimum = 0, maximum = 2, step = 1, initial = 1}))
assert(settings.bind("composition", state))
assert(page.segments("composition", {"Yield", "Override", "Same Time"}))

local function slider(key, label, suffix, low, high, step, initial)
    assert(settings.add(key, {label = label, suffix = suffix, minimum = low, maximum = high, step = step, initial = initial}))
    assert(settings.bind(key, state))
    assert(page.slider(key))
end
slider("height", "Maximum spawn height", " units", 210, 1470, 70, 630)
slider("speed", "Fall speed", "%", 25, 300, 5, 100)
slider("density", "Rain density", "%", 0, 200, 10, 100)

local vec = vector.create
-- Both trails and splashes use the soft bead on the right of the atlas.
local texture = "textures/world-rain/drops.dds"
local tint = 0xc9e5ff
local tileSize, radius = 256, 790
local below, period = 210, 1680 -- Full vertical extent at maximum height.
local probeHeight, margin = 4096, 140
local dropsPerColumn = 30
local splashLife = 0.18
local previous, worldId
local clock, fallTime, velocity = 0, 0, vec(0, 0, 0)
local tiles = {}
local bands = {{}, {}, {}, {}}
local maxSamples, spacing = 6, 0.66
local maxDrops = 3072

-- Fixed vertical paths let successive drops reuse an exact terrain or roof hit.
local function seedColumn(x, y)
    local seed = bit32.bxor(x * 73856093, y * 19349663)
    local function random()
        seed = (1664525 * seed + 1013904223) % 4294967296
        return seed / 4294967296
    end
    local drops = {}
    for i = 1, dropsPerColumn * 2 do
        drops[i] = {
            x = (x + random()) * tileSize, y = (y + random()) * tileSize,
            phase = random()*period, speed = 850 + 280*random(), radius = 2.1 + 0.8*random(),
        }
    end
    return drops
end

-- The host turns each sprite toward the camera. Stack round samples along
-- world Z so a drop seen from below foreshortens to a point.
local function drawRain(extra)
    -- Every drop has one sample reserved. Spend the rest on nearby trails first.
    for _, band in bands do
        if #band == 0 then continue end
        local samples = math.min(maxSamples, 1 + math.floor(extra / #band))
        extra -= (samples - 1)*#band
        for _, d in band do
            for j = 0, samples - 1 do
                local pos = vec(d.x, d.y, d.z + j*d.radius*spacing)
                local alpha = d.opacity * (0.25 - 0.20*j/samples)
                -- Crop the bead's wider margins to make its profile circular.
                particles.sprite(texture, pos, d.radius, tint, alpha, 0.53125, 0, 0.96875, 1)
            end
        end
    end
end

local function splash(hit, angle, age, opacity)
    local t = age / splashLife
    local fade = opacity * (1 - t*t)
    for i = 0, 2 do
        local a = angle + i * (2*math.pi/3)
        local r = (5 + i)*t
        local offset = vec(r*math.cos(a), r*math.sin(a), 0.8 + (12 + 4*i)*t*(1-t))
        particles.sprite(texture, hit + offset, 1.9 - t, tint, fade*0.62, 0.5, 0, 1, 1)
    end
end

local function rainfall(frame)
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
    local step = dt * state.speed / 100
    fallTime += step
    for _, band in bands do table.clear(band) end
    local count = math.round(dropsPerColumn * state.density / 100)
    if count == 0 then
        table.clear(tiles)
        return
    end
    local lead = velocity * math.min(0.9, 850 / math.max(vector.magnitude(velocity), 1))
    local ahead = anchor + lead
    local leadSquared = math.max(vector.dot(lead, lead), 1)
    local xmin = math.floor((math.min(anchor.x, ahead.x) - radius) / tileSize)
    local xmax = math.floor((math.max(anchor.x, ahead.x) + radius) / tileSize)
    local ymin = math.floor((math.min(anchor.y, ahead.y) - radius) / tileSize)
    local ymax = math.floor((math.max(anchor.y, ahead.y) + radius) / tileSize)
    local floorZ, ceiling = anchor.z - below, anchor.z + state.height
    local casts, budget, visible = 64, 4096, 0
    for x = xmin, xmax do
        local column = tiles[x] or {}
        tiles[x] = column
        for y = ymin, ymax do
            local drops = column[y] or seedColumn(x, y)
            column[y] = drops
            for i = 1, count do
                local d = drops[i]
                local delta = vec(d.x - anchor.x, d.y - anchor.y, 0)
                local along = math.clamp(vector.dot(delta, lead) / leadSquared, 0, 1)
                local distance = vector.magnitude(delta - lead*along)
                if distance >= radius then continue end
                -- Probe above even the highest spawn setting so low ceilings
                -- never start rain under a roof. Keep extra depth for downhill travel.
                local pending = not d.refresh or math.abs(anchor.z - d.height) > margin
                if casts > 0 and (pending or clock >= d.refresh) then
                    local hit = particles.cast(vec(d.x, d.y, anchor.z + probeHeight), vec(d.x, d.y, floorZ - margin))
                    if hit ~= d.hit then d.impact = nil end
                    d.hit = hit
                    d.height, d.refresh = anchor.z, clock + 3 + 2*d.phase/period
                    casts -= 1
                elseif pending then
                    -- No budget left. Wait for a real result before drawing this path.
                    continue
                end
                local opacity = math.min(1, (radius-distance)/150)*frame.intensity
                local tip = d.phase - d.speed*fallTime
                local z = floorZ + (tip - floorZ) % period
                local hit = d.hit
                if hit and hit.z >= floorZ and hit.z < ceiling then
                    -- Measure travel past the surface even if the tip wrapped this frame.
                    local past = (hit.z - tip) % period
                    local travel = d.speed*step
                    if past < travel then d.impact = clock - dt*past/travel end
                    if d.impact and clock - d.impact < splashLife and budget >= maxDrops + 3 then
                        splash(hit, d.phase, clock - d.impact, opacity)
                        budget -= 3
                    end
                end
                local top = z + d.radius*(1 + (maxSamples-1)*spacing)
                if top >= ceiling or (hit and z <= hit.z) or visible >= maxDrops then continue end
                -- Soften close streaks that would fill the first-person view.
                local range = vector.magnitude(vec(delta.x, delta.y, z - anchor.z - 100))
                local fade = math.min(1, (ceiling-top)/65, (z-floorZ)/65, range/160)
                d.z, d.opacity = z + d.radius, opacity*fade
                table.insert(bands[math.min(4, 1 + math.floor(range/350))], d)
                visible += 1
            end
        end
        for y in column do
            if y < ymin or y > ymax then column[y] = nil end
        end
    end
    for x in tiles do
        if x < xmin or x > xmax then tiles[x] = nil end
    end
    drawRain(budget - visible)
end

local mode = state.composition
assert(effects.register(slot, priority, modes[mode+1], rainfall))
return {
    onFrame = function()
        if state.composition ~= mode then
            mode = state.composition
            assert(effects.configure(slot, priority, modes[mode+1]))
        end
    end,
}
