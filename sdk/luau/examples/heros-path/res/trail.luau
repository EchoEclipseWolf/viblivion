local host = require("viblivion.host")

-- Each fix is two signed grid coordinates and cumulative moving milliseconds.
-- Eight game units are about 1/30 of a pixel on the stock Cyrodiil map.
-- Even a full buffer of 16-second segments fits in the 31-bit time field.
local GRID, MOVE, CAPACITY, MAX_SPAN = 8, 0x80000000, 131072, 16000
local data = buffer.create(CAPACITY * 8)
local trail = {data = data, units = GRID, count = 0, duration = 0}
local lastX, lastY, world, lastFrame
local still, elapsed, startX, startY
local anchorX, anchorY, anchorTime, lowX, highX, lowY, highY
local continuing = false

local function time(i)
    return bit32.band(buffer.readu32(data, 8 * i + 4), MOVE - 1)
end

local function point(i)
    return buffer.readi16(data, i * 8), buffer.readi16(data, i * 8 + 2)
end

local function write(i, x, y, stamp)
    buffer.writei16(data, i * 8, x)
    buffer.writei16(data, i * 8 + 2, y)
    buffer.writeu32(data, i * 8 + 4, stamp)
end

-- Leave room for the next stretch while staying inside the 1 MiB co-save.
-- Rebase the surviving times and start with a pen lift, never a new chord.
local function trim()
    local drop = math.max(1, math.floor(trail.count / 16))
    while drop < trail.count - 1 and buffer.readu32(data, (drop + 1) * 8 + 4) >= MOVE do
        drop += 1
    end
    local base = time(drop)
    trail.count -= drop
    buffer.copy(data, 0, data, drop * 8, trail.count * 8)
    buffer.writeu32(data, 4, MOVE)
    for i = 1, trail.count - 1 do
        local offset = i * 8 + 4
        buffer.writeu32(data, offset, buffer.readu32(data, offset) - base)
    end
    trail.duration -= base
    if anchorTime then anchorTime -= base end
    elapsed -= base
end

function trail.pause()
    lastX, world, lastFrame, anchorTime, continuing = nil, nil, nil, nil, false
end

local function valid(bytes)
    if #bytes < 16 or #bytes > CAPACITY * 8 or #bytes % 8 ~= 0 then return false end
    buffer.writestring(data, 0, bytes)
    if buffer.readu32(data, 4) ~= MOVE then return false end
    local previous, lifted = 0, true
    for i = 1, #bytes / 8 - 1 do
        local raw = buffer.readu32(data, 8 * i + 4)
        if raw >= MOVE then
            if lifted or raw - MOVE ~= previous then return false end
            lifted = true
        else
            if raw <= previous or raw - previous > MAX_SPAN then return false end
            previous, lifted = raw, false
        end
    end
    return not lifted
end

function trail.load()
    -- Also used on the first frame after a live F11 enable.
    trail.pause()
    trail.count, trail.duration, trail.error = 0, 0, nil
    local schema, bytes = host.readSave()
    if not schema then return end
    if schema ~= 1 or not valid(bytes) then
        trail.error = "Unrecognized trail data. Original record preserved."
        host.log(trail.error)
        return
    end
    trail.count = #bytes / 8
    trail.duration = time(trail.count - 1)
end

local function anchor()
    anchorX, anchorY = point(trail.count - 1)
    anchorTime = time(trail.count - 1)
    lowX, highX, lowY, highY = -math.huge, math.huge, -math.huge, math.huge
end

-- A new endpoint may replace the previous one only when its timed line
-- passes within two grid steps of every sample since the anchor, on both
-- axes. A bend OR a change of pace narrows the allowed velocity interval.
local function sample(x, y)
    if not anchorTime and x == startX and y == startY then
        -- Ignore sub-grid jitter around a resting point.
        if elapsed - trail.duration >= 500 then elapsed = trail.duration end
        return
    end
    local unchanged = trail.count
    if trail.count >= CAPACITY - 1 then
        trim()
        unchanged = 0
    end
    local stamp = math.max(trail.duration + 1, math.round(elapsed))
    if not anchorTime then
        if not continuing then
            write(trail.count, startX, startY, MOVE + trail.duration)
            trail.count += 1
        end
        anchor()
        trail.count += 1
        continuing = true
    else
        local dt = stamp - anchorTime
        local vx, vy = (x - anchorX) / dt, (y - anchorY) / dt
        if dt >= MAX_SPAN or vx < lowX or vx > highX or vy < lowY or vy > highY then
            anchor()
            trail.count += 1
        end
    end
    local dt = stamp - anchorTime
    lowX = math.max(lowX, (x - anchorX - 2) / dt)
    highX = math.min(highX, (x - anchorX + 2) / dt)
    lowY = math.max(lowY, (y - anchorY - 2) / dt)
    highY = math.min(highY, (y - anchorY + 2) / dt)
    write(trail.count - 1, x, y, stamp)
    trail.duration = stamp
    -- Publish just the changed tail on each moving frame. An immediate
    -- quicksave sees the latest endpoint. Only game saves touch the disk.
    unchanged = math.min(unchanged, trail.count - 1)
    if not host.writeSave(1, data, trail.count * 8, unchanged * 8) then
        trail.error = "Could not save the trail"
        host.log(trail.error)
    end
end

local function begin(frame, x, y)
    lastX, lastY, world, lastFrame = frame.x, frame.y, frame.worldId, frame.frame
    still, elapsed, startX, startY = 0, trail.duration, x, y
    anchorTime = nil
end

function trail.record(frame)
    if trail.error then return end
    local x, y = math.round(frame.x / GRID), math.round(frame.y / GRID)
    if x < -32768 or x > 32767 or y < -32768 or y > 32767 then
        trail.pause()
        return
    end
    if frame.worldId ~= world or frame.frame ~= lastFrame + 1 or frame.dt > .5 then
        trail.pause()
        begin(frame, x, y)
        return
    end
    lastFrame = frame.frame
    local dx, dy = frame.x - lastX, frame.y - lastY
    local distance2 = dx * dx + dy * dy
    still += frame.dt
    -- Physics may not tick on every rendered frame. Accumulate short gaps
    -- but never attach seconds spent standing still to the next stride.
    if distance2 < .25 then
        if still >= .1 then
            anchorTime, elapsed, startX, startY = nil, trail.duration, x, y
        end
        return
    end
    local dt = if still > .1 then frame.dt else still
    if distance2 > math.max(192, dt * 3200) ^ 2 then
        trail.pause()
        begin(frame, x, y)
        return
    end
    lastX, lastY, still = frame.x, frame.y, 0
    elapsed += dt * 1000
    sample(x, y)
end

-- Return the completed prefix and a continuous marker position. At equal
-- timestamps jump to the beginning of the new stroke without drawing a link.
function trail.seek(ms)
    local lo, hi = 0, trail.count - 1
    while lo < hi do
        local mid = math.ceil((lo + hi) / 2)
        if time(mid) <= ms then lo = mid else hi = mid - 1 end
    end
    local x, y = point(lo)
    if lo + 1 < trail.count then
        local x2, y2 = point(lo + 1)
        local t = time(lo)
        local fraction = (ms - t) / (time(lo + 1) - t)
        x, y = x + fraction * (x2 - x), y + fraction * (y2 - y)
    end
    return lo + 1, vector.create(x * GRID, y * GRID, 0)
end

return trail
