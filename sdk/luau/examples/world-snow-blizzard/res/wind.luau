local particles = require("viblivion.scene-particles")
local vec = vector.create
local zero = vec(0, 0, 0)
local step, extent = 96, 9
local cells, offsets = {}, {}
local travel, clock = zero, 0
local east, north, up = vec(1, 0, 0), vec(0, 1, 0), vec(0, 0, 1)
local wallPicks, terrainPicks = 0, 0
local air
local bandHeight, reach = 84, 210

-- Probe the player's immediate surroundings first. Keep a spare ring around
-- the visible square for wind deflection and terrain gradients.
for x = -extent, extent do
    for y = -extent, extent do
        table.insert(offsets, vec(x, y, 0))
    end
end
table.sort(offsets, function(a, b) return vector.dot(a,a) < vector.dot(b,b) end)

local function key(p)
    return vec(math.round(p.x / step), math.round(p.y / step), 0)
end

local function probe(k, z, heading)
    local top = k*step + vec(0, 0, z + 4096)
    local hit = particles.cast(top, top - vec(0, 0, 4800))
    local upwind, ahead, front = 0, 0, nil
    if hit then
        local from = hit + up*24
        local back = particles.cast(from, from - heading*480)
        front = particles.cast(from, from + heading*reach)
        if back then upwind = 1 - math.min(1, vector.magnitude(back-from)/480) end
        if front then ahead = 1 - math.min(1, vector.magnitude(front-from)/reach) end
    end
    return {
        ground = if hit then hit.z else nil, height = z, heading = heading,
        wake = upwind, obstruction = ahead, refresh = clock + 2.5 + math.random(),
        slope = zero, high = zero, low = zero, loose = 1,
        center = k*step, front = front, faces = {},
    }
end

-- Cache a short patch of the windward face per occupied height band.
-- A pair of parallel hits gives the horizontal tangent even on angled walls.
-- A deferred query must not be cached as open air.
local function face(c, p)
    local floor = c.ground or c.height
    local band = math.max(0, math.floor((p.z-floor)/bandHeight))
    local saved = c.faces[band]
    if saved ~= nil then return saved end
    local from = c.center + up*(floor + (if band == 0 then 24 else (band+0.5)*bandHeight))
    local dir = c.heading
    local hit = c.front
    if band ~= 0 or not c.ground then
        if wallPicks < 4 then return nil end
        wallPicks -= 1
        hit = particles.cast(from, from + dir*reach)
    end
    if not hit then
        c.faces[band] = false
        return false
    end
    if wallPicks < 3 then return nil end
    wallPicks -= 3
    local side = vec(-dir.y, dir.x, 0)
    local parallel = from + side*20
    local other = particles.cast(parallel, parallel + dir*reach)
    local delta = if other then vector.dot(other-hit, dir) else 0
    if math.abs(delta) > 65 then other, delta = nil, 0 end
    local normal = vector.normalize(side*(delta/20) - dir)
    -- Find the lip just inside the face. A second short pass checks for
    -- a gap below an overhang, or for a wall continuing into the next band.
    local inset = hit - normal*4
    local cap = particles.cast(inset + up*(bandHeight+1), inset - up)
    local top = if cap and cap.z >= hit.z then cap.z else hit.z+bandHeight
    local check = hit + up*math.clamp(top-hit.z-2, 0, 38)
    local support = particles.cast(check + normal*12, check - normal*12)
    if not support then top = hit.z end
    local patch = {hit = hit, normal = normal, tangent = vec(-normal.y, normal.x, 0), floor = floor,
        top = top, lip = not support or (cap ~= nil and cap.z >= hit.z), width = if other then 65 else 12}
    c.faces[band] = patch
    return patch
end

local function covers(patch, p)
    return patch and p.z < patch.top and p.z >= math.max(patch.floor, patch.hit.z-bandHeight*0.5)
        and math.abs(vector.dot(p-patch.hit, patch.tangent)) <= patch.width
end

-- At a grid edge the closest probe can be behind the surface or on top
-- of it. Try the upstream cell before treating that gap as clear.
local function wall(c, p)
    local patch = face(c, p)
    if covers(patch, p) then return patch end
    local upstream = cells[key(p-c.heading*step)]
    if upstream and upstream ~= c then
        patch = face(upstream, p)
        if covers(patch, p) then return patch end
    end
    return nil
end

-- Estimate slopes only between connected surfaces. Never interpolate a
-- ramp through a wall from the street to a roof.
local function grade(other, z)
    if not other or not other.ground then return 0 end
    local rise = other.ground - z
    return if math.abs(rise) < step*0.8 then rise / step else 0
end

local function update(anchor, dt, heading, speed, gusts, intensity, reset, extended)
    if reset then
        table.clear(cells)
        clock, travel = 0, zero
    end
    clock += dt
    travel += heading * (speed*dt)
    local center = key(anchor)
    for k, c in cells do
        local d = k - center
        if math.max(math.abs(d.x), math.abs(d.y)) > extent or math.abs(anchor.z-c.height) > 192 then
            cells[k] = nil
        end
    end
    -- Leave room in the game's shared pick budget. Five terrain samples
    -- cost at most 15 picks. Share the rest between walls and distant terrain.
    local left = 5
    for _, offset in offsets do
        local k = center + offset
        if not cells[k] then
            cells[k] = probe(k, anchor.z, heading)
            left -= 1
            if left == 0 then break end
        end
    end
    local side = vec(-heading.y, heading.x, 0)
    local swayBase = 0.15*math.sin(clock*0.74)
    -- Advect the same two scales of gusts through all distance bands.
    air = function(center)
        local delta = center - travel
        local along = vector.dot(delta, heading)
        local across = vector.dot(delta, side)
        local wave = math.sin(along/365 + 0.75*math.sin(across/240 + clock*0.43))
        local curl = math.sin(along/116 - across/148 + clock*0.72)
        local pulse = math.clamp(1 + gusts*(0.42*wave + 0.19*curl), 0.18, 1.85)
        local sway = gusts*(swayBase + 0.09*curl)
        local free = math.min(1450, speed*pulse)
        return (heading + side*sway + vec(0, 0, 0.082*gusts*curl))*free, free, curl, sway
    end
    for _, offset in offsets do
        local k = center + offset
        local c = cells[k]
        if not c then continue end
        if left > 0 and (clock >= c.refresh or vector.dot(c.heading, heading) < 0.985) then
            local old = c
            c = probe(k, anchor.z, heading)
            if old.ground and c.ground and math.abs(old.ground-c.ground) < 32 then c.loose = old.loose end
            cells[k] = c
            left -= 1
        end
        local high, free, curl, sway = air(c.center)
        c.high = high
        if not c.ground then
            c.low = c.high
            continue
        end
        local e, w = cells[k+east], cells[k-east]
        local n, s = cells[k+north], cells[k-north]
        c.slope = vec(grade(e,c.ground)-grade(w,c.ground), grade(n,c.ground)-grade(s,c.ground), 0)*0.5
        -- Flow splits before a wall toward the less obstructed side. In
        -- its lee, slow the mean flow and let the crosswind eddy.
        local gradient = vec((e or c).obstruction - (w or c).obstruction,
            (n or c).obstruction - (s or c).obstruction, 0)
        local turn = math.clamp(-vector.dot(gradient, side)*1.4, -0.9, 0.9)
        local wake, block = c.wake, c.obstruction
        local forward = (1 - 0.93*wake)*(1 - 0.91*block)
        local lateral = sway*forward + turn + 0.17*curl*wake
        local flow = (heading*forward + side*lateral)*(free*0.78)
        local lift = vector.dot(flow, c.slope) + free*(0.21*block + 0.06*curl*gusts)
        c.low = flow + vec(0, 0, lift)
        -- Local supply of loose snow. Gusts scour exposed patches. Fresh
        -- snowfall replenishes them, and settling grains return snow below.
        local shear = math.clamp((vector.magnitude(flow)-105)/450, 0, 1.5)
        local erosion = 0.18*shear*shear*c.loose
        c.loose = math.clamp(c.loose + dt*(0.11*intensity - erosion), 0, 1)
    end
    -- Use spare terrain picks first. Borrow from the wall budget only
    -- while streaming new cells fast enough to exhaust those picks.
    terrainPicks = if extended then math.clamp(left*3, 4, 12) else 0
    wallPicks = 13 - math.max(terrainPicks-left*3, 0)
end

-- Distant bands only need the terrain surface and prevailing gusts.
-- Sample fixed world points lazily and interpolate between nearby heights.
local function node(band, k)
    local c = band.terrain[k]
    if terrainPicks > 0 and (not c or clock >= c.refresh) then
        terrainPicks -= 1
        local center = k*band.pitch
        local top = center + vec(0, 0, band.z + 4096)
        local hit = particles.cast(top, top - vec(0, 0, 8192))
        c = {ground = if hit then hit.z else nil, center = center, loose = 1,
            refresh = clock + 5 + math.random()}
        band.terrain[k] = c
    end
    return c
end

local function distant(band, p)
    local x, y = p.x/band.pitch, p.y/band.pitch
    local k = vec(math.floor(x), math.floor(y), 0)
    local a = node(band, k)
    if not a then return nil end
    if a.flowTime ~= clock then
        local b, c, d = node(band, k+east), node(band, k+north), node(band, k+east+north)
        if not (b and c and d) then return nil end
        a.e, a.n, a.ne = b.ground, c.ground, d.ground
        a.smooth = a.ground and a.e and a.n and a.ne and
            math.max(a.ground,a.e,a.n,a.ne) - math.min(a.ground,a.e,a.n,a.ne) <= band.pitch
        a.high = air(a.center)
        a.low, a.flowTime = a.high*0.78, clock
    end
    x, y = x-k.x, y-k.y
    if not a.smooth then
        return a, if y < 0.5 then (if x < 0.5 then a.ground else a.e) else (if x < 0.5 then a.n else a.ne)
    end
    local south = a.ground + (a.e-a.ground)*x
    local northZ = a.n + (a.ne-a.n)*x
    return a, south + (northZ-south)*y
end

local function sample(p, band)
    if band.terrain then return distant(band, p) end
    local k = key(p)
    local c = cells[k]
    if not c then return nil end
    local floor = if c.ground then c.ground + vector.dot(p-k*step, c.slope) else nil
    return c, floor
end

return {update = update, sample = sample, wall = wall, covers = covers, radius = step*(extent-1)}
