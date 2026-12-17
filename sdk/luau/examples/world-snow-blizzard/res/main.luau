local effects = require("viblivion.effects")
local particles = require("viblivion.scene-particles")
local settings = require("viblivion.settings")
local page = require("viblivion.mod-page")
local field = require("./wind")
local state = {}
local slot, priority = "weather.snow", 20
local modes = {"fallback", "replace", "append"}
assert(settings.add("composition", {label = "Snow interaction", minimum = 0, maximum = 2, step = 1, initial = 2}))
assert(settings.bind("composition", state))
assert(page.segments("composition", {"Yield", "Override", "Same Time"}))

local function control(key, label, suffix, lo, hi, step, initial)
    assert(settings.add(key, {label = label, suffix = suffix, minimum = lo, maximum = hi, step = step, initial = initial}))
    assert(settings.bind(key, state))
    assert(page.slider(key))
end
if particles.blizzard then
    assert(settings.add("renderer", {label = "Renderer", minimum = 0, maximum = 1, step = 1, initial = 1}))
    assert(settings.bind("renderer", state))
    assert(page.segments("renderer", {"Classic", "GPU"}))
    control("particles", "Particle count", "k", 5, 200, 5, 100)
    control("simulation", "Simulation distance", "x", 1, 8, 1, 8)
    control("collision", "Collision distance", "x", 1, 8, 1, 8)
    control("quality", "Wind simulation quality", "/4", 1, 4, 1, 3)
    control("budget", "Performance budget", " ms", 1, 8, 1, 3)
end
local function slider(key, label)
    control(key, label, "%", 0, 200, 10, 100)
end
slider("wind", "Wind speed")
slider("gusts", "Gust strength")
slider("density", "Windblown flakes")
control("distance", "Visible distance", "x", 1, 8, 1, 1)
control("height", "Blizzard height (units)", "", 64, 1472, 16, 256)
control("walltime", "Wall float time", "x", 1, 4, 1, 1)
slider("powder", "Ground powder")
assert(settings.add("view", {label = "Blizzard view", minimum = 0, maximum = 1, step = 1, initial = 0}))
assert(settings.bind("view", state))
assert(page.segments("view", {"Snow", "Wind paths"}))

local vec, random = vector.create, math.random
local up = vec(0, 0, 1)
local texture = "textures/world-snow-blizzard/drift.dds"
local radius, bottom = field.radius, -240
local previous, worldId, lastHeight, lastDistance
local bands = {{inner = 0, outer = radius, flakes = {}, grains = {}, plumes = {}}}
-- Hosts before effects 1.1 supply intensity only. Match the prevailing
-- heading and strength of the game's Snow record in that case.
local fallback = vec(-math.sin(1), math.cos(1), 0)*(7/255)

local function drawPath(p, velocity, alpha, scale)
    -- Overlapping samples give a short tapered line in world space.
    local speed = vector.magnitude(velocity)
    if speed < 3 or alpha < 0.01 then return end
    local tail = velocity*(math.min(0.018, 2.7/speed)*scale)
    local color = if speed > 490 then 0xffce75 elseif speed > 245 then 0x5cdef5 else 0x489fdc
    for j = 0, 9 do
        particles.sprite(texture, p-tail*j, (4.15-0.123*j)*scale, color, alpha*(0.37-0.035*j), 0, 0, 0.5, 1)
    end
end

local function draw(p, velocity, size, alpha, plume, trail)
    if alpha < 0.005 then return end
    -- The left atlas cell is a round grain, the right is diffuse powder.
    -- Trail samples follow the velocity in 3D, including when viewed end-on.
    if plume then
        particles.sprite(texture, p, size, 0xb8c9dd, alpha, 0.5, 0, 1, 1)
        if not trail then return end
        local tail = velocity*math.min(0.11, size*0.73/math.max(vector.magnitude(velocity), 1))
        particles.sprite(texture, p-tail, size*0.92, 0xb8c9dd, alpha*0.75, 0.5, 0, 1, 1)
        particles.sprite(texture, p-tail*2, size*0.77, 0xb8c9dd, alpha*0.43, 0.5, 0, 1, 1)
    else
        particles.sprite(texture, p, size, 0xe7f2ff, alpha, 0, 0, 0.5, 1)
        if not trail then return end
        local tail = velocity*math.min(0.003, size*0.76/math.max(vector.magnitude(velocity), 1))
        if vector.magnitude(tail) > 0.6 then
            particles.sprite(texture, p-tail, size*0.88, 0xe7f2ff, alpha*0.55, 0, 0, 0.5, 1)
        end
    end
end

local function spawn(f, anchor, x, y, fromSky, airborne, plume, band)
    local p = vec(x, y, anchor.z)
    local c, ground = field.sample(p, band)
    -- Wait for this position's first probe. Re-rolling every frame would
    -- bunch nearly the entire storm over the first few cells sampled.
    if not c then
        f.pending = p
        return false
    end
    f.pending = nil
    if not airborne and not ground then return false end
    local z
    if airborne then
        local level = if band.terrain and ground then ground else anchor.z
        local base = math.max(ground or -math.huge, level+bottom) + 5
        local ceiling = math.min(level, ground or level) + state.height
        if ceiling <= base+12 then return false end
        z = ceiling - random()*(if fromSky then 12 else ceiling-base)
        f.size = 1.25 + random()*1.25
        f.velocity = c.high - up*(46*f.size)
    else
        z = ground + (if plume then 14 + 44*random() else 3 + 14*random())
        f.size = if plume then 46 + 37*random() else 0.95 + 0.95*random()
        f.velocity = c.low + up*(random()*65)
        f.load = c.loose
    end
    f.position, f.phase = vec(x, y, z), random()*6.28
    f.age, f.wall, f.contact, f.released = 0, nil, nil, 0
    f.life = if airborne then 2.8 + random()*2.8 else 0.8 + random()*1.45
    return true
end

-- Carry a patch across grid boundaries. A downward ray in the next cell
-- can already be on the roof while this flake is still outside its wall.
local function approach(f, cell, p)
    local wall = f.wall
    if wall then
        local d = p-wall.hit
        if not field.covers(wall, p) or vector.dot(d, wall.normal) > 215 or vector.dot(cell.high, wall.normal) > 0 then
            wall = nil
        end
    end
    if not wall then
        wall = field.wall(cell, p)
        if wall and vector.dot(p-wall.hit, wall.normal) < 0 then wall = nil end
        f.wall = wall
        if not wall then f.contact = nil end
    end
    return wall
end

local function deflect(f, wall, p, v, previousVelocity, flow, h)
    local n, t = wall.normal, wall.tangent
    local gap = vector.dot(p-wall.hit, n)
    local vn = vector.dot(v, n)
    if gap > 30 then
        -- Slow compression of the air in front of the impact.
        return v + n*math.max(0, -vn - 55 - 4*(gap-30))
    end
    if not f.contact then
        f.contact = 0
        f.life = math.max(f.life, f.age+1.15)
    end
    -- 1x spends half as much lifetime per second of wall contact as v1.1.
    -- Scale the mean drift and settling too, keeping the eddies at full speed.
    -- After a flake clears the edge it spends its remaining time normally.
    local rate = 0.5/state.walltime
    f.life += h*(1-rate)
    f.contact += h*rate
    f.phase += 2*h
    local phase = f.phase
    local drift = math.clamp(vector.dot(flow,t)*0.22, -72, 72)*rate
    local slide = drift + 42*math.cos(phase)
    local lift = 42*math.sin(phase) + (48*math.exp(-f.contact*2) - 24*f.contact)*rate
    local target = 15 + 9*math.sin(phase*0.83)
    if wall.lip then
        local rim = math.clamp((85-(wall.top-p.z))/63, 0, 1)
        lift += (31 + 9*math.sin(phase) - lift)*rim
        target += (8-target)*rim
    end
    local float = n*((target-gap)*6) + t*slide + up*lift
    return previousVelocity + (float-previousVelocity)*(1-math.exp(-19*h))
end

local function simulate(band, pool, count, anchor, dt, intensity, detail)
    local airborne, plume = pool == band.flakes, pool == band.plumes
    local far = band.terrain ~= nil
    local paths = if airborne then 140 elseif plume then 8 else 52
    if far then paths = if airborne then 18 elseif plume then 1 else 5 end
    local pathCount = if state.view == 1 then math.floor(paths*detail) else 0
    local trailCount = if not far and state.view == 0 then math.floor(count*detail) else 0
    local steps = math.max(1, math.ceil(dt*30 - 0.00001))
    local h = dt/steps
    local drag = 1 - math.exp(-h*(if airborne then 6 elseif plume then 8 else 12))
    for i = #pool, count+1, -1 do pool[i] = nil end
    for i = 1, count do
        local f = pool[i]
        if not f then
            f = {}
            pool[i] = f
        end
        if not f.position then
            local seed = f.pending
            local x, y
            if seed and math.max(math.abs(seed.x-anchor.x), math.abs(seed.y-anchor.y)) < band.outer then
                x, y = seed.x, seed.y
            elseif far then
                local angle = random()*2*math.pi
                local r = math.sqrt(band.inner^2 + random()*(band.outer^2-band.inner^2))
                x, y = anchor.x+r*math.cos(angle), anchor.y+r*math.sin(angle)
            else
                x, y = anchor.x + (2*random()-1)*radius, anchor.y + (2*random()-1)*radius
            end
            if not spawn(f, anchor, x, y, false, airborne, plume, band) then continue end
            if not f.started then
                f.age, f.started = f.life*random(), true
            end
        end
        local p, v = f.position, f.velocity
        local exposure = 1
        for _ = 1, steps do
            local cell, ground = field.sample(p, band)
            if not cell or (not airborne and not ground) then
                f.position, p = nil, nil
                break
            end
            local incoming = v
            local wall = if far then nil else approach(f, cell, p)
            if wall and ground and ground > p.z then ground = wall.floor end
            local height = if ground then p.z-ground else math.huge
            local blend = math.clamp((height-28)/210, 0, 1)
            local near = cell.faces and cell.faces[0]
            if near and near.lip then
                blend = math.max(blend, math.clamp(1-(near.top-p.z)/24, 0, 1))
            end
            local flow = cell.low + (cell.high-cell.low)*blend
            local strength = vector.magnitude(vec(flow.x, flow.y, 0))
            f.phase += h*(2.3 + f.size*0.03)
            if airborne then
                local flutter = vec(math.sin(f.phase), math.cos(f.phase), math.sin(f.phase*1.7))*21
                v += (flow + flutter - up*(46*f.size) - v)*drag
                exposure = math.clamp(strength/260, 0, 1)
            else
                -- Loose grains lift once the shear is high enough. They lose
                -- horizontal momentum near the bed, hop, and settle in shelter.
                exposure = math.clamp((strength-105)/320, 0, 1)*f.load
                local target = if plume then flow else flow*0.84
                v += vec(target.x-v.x, target.y-v.y, 0)*drag
                if plume then
                    local lift = exposure*(68+46*math.sin(f.phase))
                    v += up*((flow.z + lift - height*1.32 - 18 - v.z)*drag)
                else
                    v -= up*(550*h)
                end
            end
            if wall then
                v = deflect(f, wall, p, v, incoming, flow, h)
                if airborne and f.contact then exposure = math.max(0.86, exposure) end
            elseif f.released > 0 then
                local gust = vec(cell.high.x, cell.high.y, 18)
                v = incoming + (gust-incoming)*drag
                f.released = math.max(0, f.released-h)
            end
            p += v*h
            if wall and wall.lip and p.z >= wall.top then
                if f.contact then
                    f.released, f.lip = 0.4, wall.top
                    f.life = math.max(f.life, f.age+1)
                end
                f.wall, f.contact = nil, nil
            elseif wall then
                local gap = vector.dot(p-wall.hit, wall.normal)
                if gap < 5 then
                    p += wall.normal*(5-gap)
                    v -= wall.normal*math.min(0, vector.dot(v,wall.normal))
                end
            end
            local d = p-anchor
            if far then
                local r2 = d.x*d.x + d.y*d.y
                if r2 < band.inner^2 or r2 >= band.outer^2 then
                    f.position, p = nil, nil
                    break
                end
                continue
            end
            if math.abs(d.x) >= radius or math.abs(d.y) >= radius then
                -- Recycle only on the hidden boundary. The camera never
                -- translates active particles, even when the rider reverses.
                local x = anchor.x + (d.x+radius)%(2*radius)-radius
                local y = anchor.y + (d.y+radius)%(2*radius)-radius
                if not spawn(f, anchor, x, y, false, airborne, plume, band) then f.position = nil end
                p = nil
                break
            end
        end
        if not p then continue end
        f.age += dt
        if f.age >= f.life then f.position = nil continue end
        local cell, ground = field.sample(p, band)
        if not cell or (not airborne and not ground) then f.position = nil continue end
        if f.wall and ground and ground > p.z-5 then ground = f.wall.floor end
        -- The nearest terrain sample may be on the top while the flake is
        -- still a few units outside the face. Let it finish rounding the lip.
        if f.released > 0 and ground and ground <= f.lip+3 then
            ground = math.min(ground, f.lip-5)
        end
        local dz = p.z-(if far and ground then ground else anchor.z)
        local height = if ground then p.z-ground else math.huge
        local headroom = state.height - math.max(dz, if ground then height else dz)
        if airborne then
            if dz < bottom or headroom < 0 or height < f.size+2 then
                f.position = nil
                if height < f.size+2 and not f.wall then
                    spawn(f, anchor, p.x, p.y, true, true, false, band)
                end
                continue
            end
        elseif height < -32 or height > 200 or dz < bottom or headroom < 0 then
            f.position = nil
            continue
        elseif height < 3 then
            p = vec(p.x, p.y, ground+3)
            if not plume and dt > 0 then
                local deposited = f.load*(1-exposure)
                cell.loose = math.min(1, cell.loose + 0.18*dt*deposited)
                f.load = cell.loose
            end
            local kick = if plume then 26 else 62 + 112*random()
            v = vec(v.x, v.y, cell.low.z + kick*exposure)
        end
        f.position, f.velocity = p, v
        local d = p - anchor
        local distance = vector.magnitude(vec(d.x, d.y, 0))
        if distance >= band.outer then continue end
        local range = vector.magnitude(d-up*100)
        local edge = (band.outer-distance)/(145*band.outer/radius)
        if far then edge = math.min(edge, (distance-band.inner)/(145*band.inner/radius)) end
        local fade = math.clamp(math.min(f.age/0.16, (f.life-f.age)/0.26,
            edge, headroom/math.min(40, state.height*0.2), (dz-bottom)/65,
            (range-28)/(if plume then 220 else 105)), 0, 1)
        local opacity = if airborne then 0.49 elseif plume then 0.087 else 0.35
        -- A distant sprite represents a small group of flakes. Increase its
        -- footprint gradually to keep it visible as its projected size falls.
        local scale = if far then math.max(1, 0.3+0.7*distance/radius) else 1
        draw(p, v, f.size*(if plume then math.sqrt(scale) else scale),
            intensity*exposure*fade*opacity, plume, i <= trailCount)
        if i <= pathCount then
            drawPath(p, v, intensity*fade, scale)
        end
    end
end

-- Each doubling adds one overlapping ring. Keep the inner simulation intact
-- when changing distance and discard only rings outside the new range.
local function resize()
    local index, multiple = 1, 1
    while multiple < state.distance do
        index += 1
        local outer = math.min(state.distance, multiple*2)
        if not bands[index] or bands[index].outer ~= outer*radius then
            bands[index] = {
                inner = (radius-145)*multiple, outer = outer*radius,
                pitch = radius*multiple/3, weight = math.log(outer/multiple, 2),
                terrain = {}, flakes = {}, grains = {}, plumes = {},
            }
        end
        multiple *= 2
    end
    for i = #bands, index+1, -1 do bands[i] = nil end
    lastDistance = state.distance
end

local function blizzard(frame)
    local anchor, dt = frame.anchor, math.clamp(frame.dt, 0, 0.1)
    local wind = frame.wind or fallback
    local strength = vector.magnitude(wind)
    if strength == 0 or state.wind == 0 or (state.density == 0 and state.powder == 0) then
        previous = nil
        return
    end
    -- The native field owns its particle storage. Rebuild the classic bands
    -- only if a renderer switch or a device failure brings us back here.
    if state.renderer == 1 and particles.blizzard(state) then
        previous = nil
        return
    end
    local reset = frame.restarted or not previous or worldId ~= frame.worldId
        or vector.magnitude(anchor-previous) > radius
    if state.distance ~= lastDistance then resize() end
    local heads = 0
    for _, band in bands do
        if reset or state.height ~= lastHeight then table.clear(band.flakes) end
        if reset then
            table.clear(band.grains)
            table.clear(band.plumes)
        end
        if band.terrain then
            if reset then table.clear(band.terrain) end
            band.z = anchor.z
            for k, c in band.terrain do
                local d = c.center-anchor
                if math.max(math.abs(d.x), math.abs(d.y)) > band.outer+band.pitch then
                    band.terrain[k] = nil
                end
            end
        end
        local weight = band.weight
        band.airCount = math.round((if weight then 160*weight else 584)*state.density/100)
        band.grainCount = math.round((if weight then 48*weight else 320)*state.powder/100)
        band.plumeCount = math.round((if weight then 16*weight else 64)*state.powder/100)
        heads += band.airCount + band.grainCount + band.plumeCount
    end
    lastHeight = state.height
    previous, worldId = anchor, frame.worldId
    -- Weather strength is normalized, not a physical speed. Compress its
    -- upper range so custom storms cannot skip across the whole field.
    local speed = 950*strength/(strength+0.024) * (state.wind/100) * (0.45+0.55*frame.intensity)
    field.update(anchor, dt, wind/strength, speed, state.gusts/100, frame.intensity, reset, #bands > 1)
    -- Reserve every particle head first. Thin only extra trail samples when
    -- high density and long range would otherwise exceed 4000 sprites.
    local near = bands[1]
    local extras = if state.view == 1 then 10*(200 + 24*(#bands-1))
        else near.airCount + near.grainCount + 2*near.plumeCount
    local detail = math.min(1, (4000-heads)/math.max(1, extras))
    for _, band in bands do
        simulate(band, band.flakes, band.airCount, anchor, dt, frame.intensity, detail)
        simulate(band, band.grains, band.grainCount, anchor, dt, frame.intensity, detail)
        simulate(band, band.plumes, band.plumeCount, anchor, dt, frame.intensity, detail)
    end
end

local mode = state.composition
assert(effects.register(slot, priority, modes[mode+1], blizzard))
return {
    onFrame = function()
        if state.composition ~= mode then
            mode = state.composition
            assert(effects.configure(slot, priority, modes[mode+1]))
        end
    end,
}
