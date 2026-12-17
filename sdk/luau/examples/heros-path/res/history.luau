local map = require("viblivion.world-map")

-- Schema 2 starts with an event count and 12-byte events, followed by the
-- unchanged schema 1 points. An event toggles one eight-byte journal icon.
-- Replaying it backwards undoes it. Type 100 is a one-shot arrival instead.
local MAX_EVENTS, ARRIVAL = 16384, 100
local data = buffer.create(1024 * 1024)
local history = {data = data}
local count, known, snapshot
local index, shown, icons, pulse, age

local function offset(i) return 4 + 12 * i end
local function time(i) return buffer.readu32(data, offset(i)) end
local function arrival(i) return buffer.readu16(data, offset(i) + 8) == ARRIVAL end
local function toggle(set, i)
    local key = buffer.readstring(data, offset(i) + 4, 8)
    if set[key] then
        set[key] = nil
        return -1
    end
    set[key] = true
    return 1
end

function history.stop()
    index, shown, icons, pulse, age = nil, nil, nil, nil, 0
end

function history.reset()
    history.stop()
    count, known, snapshot = 0, {}, nil
    history.dirty = false
end

function history.size()
    return if count == 0 then 0 else offset(count)
end

function history.load(bytes)
    if #bytes < 32 or #bytes > buffer.len(data) then return nil end
    buffer.writestring(data, 0, bytes)
    count = buffer.readu32(data, 0)
    if count == 0 or count >= MAX_EVENTS or offset(count) + 16 > #bytes then return nil end
    local previous, visible = 0, 0
    for i = 0, count - 1 do
        if time(i) < previous then return nil end
        previous = time(i)
        local kind = buffer.readu16(data, offset(i) + 8)
        local state = buffer.readu16(data, offset(i) + 10)
        if kind == ARRIVAL then
            if state ~= 0 then return nil end
        else
            if (kind >= 90 and kind ~= 99) or state < 1 or state > 2 then return nil end
            visible += toggle(known, i)
            if visible > 2048 then return nil end
        end
    end
    return string.sub(bytes, offset(count) + 1), previous
end

local function append(ms, icon)
    buffer.writeu32(data, offset(count), ms)
    buffer.writestring(data, offset(count) + 4, icon)
    count += 1
    history.dirty = true
end

function history.arrive(ms, x, y)
    local at = offset(count)
    buffer.writeu32(data, at, ms)
    buffer.writei16(data, at + 4, x)
    buffer.writei16(data, at + 6, y)
    buffer.writeu32(data, at + 8, ARRIVAL)
    count += 1
    history.dirty = true
end

function history.observe(ms)
    local nextSnapshot = map.snapshot()
    if not nextSnapshot or nextSnapshot == snapshot then return end
    snapshot = nextSnapshot
    -- Moving time stops at rest. Replace changes at this instant rather
    -- than accumulating every position of a wandering NPC while idle.
    while count > 0 and time(count - 1) == ms and not arrival(count - 1) do
        count -= 1
        toggle(known, count)
        history.dirty = true
    end
    local nextSet = {}
    for i = 1, #snapshot, 8 do nextSet[string.sub(snapshot, i, i + 7)] = true end
    for icon in known do
        if not nextSet[icon] then append(ms, icon) end
    end
    for icon in nextSet do
        if not known[icon] then append(ms, icon) end
    end
    known = nextSet
end

function history.cut()
    if count >= MAX_EVENTS then return time(math.floor(count / 2)) end
    return nil
end

function history.trim(base)
    -- Preserve the places already known and the quest in progress at the
    -- new start. Each surviving icon replaces at least one dropped event.
    local start, first = {}, 0
    while first < count and time(first) <= base do
        if not arrival(first) then toggle(start, first) end
        first += 1
    end
    local old = count
    count = 0
    for icon in start do append(0, icon) end
    buffer.copy(data, offset(count), data, offset(first), (old - first) * 12)
    for _ = first, old - 1 do
        buffer.writeu32(data, offset(count), time(count) - base)
        count += 1
    end
    history.dirty = true
end

function history.seek(ms, playing, dt)
    if not index then index, shown, icons = 0, {}, "" end
    if not playing then pulse = nil end
    if pulse then
        age += dt
        if age >= .65 then pulse = nil end
    end
    local before = index
    while index > 0 and time(index - 1) > ms do
        index -= 1
        if not arrival(index) then toggle(shown, index) end
    end
    while index < count and time(index) <= ms do
        if not arrival(index) then
            toggle(shown, index)
        elseif playing then
            local at = offset(index)
            pulse = vector.create(buffer.readi16(data, at + 4) * 8, buffer.readi16(data, at + 6) * 8, 0)
            age = 0
        end
        index += 1
    end
    if before ~= index then
        local list = {}
        for icon in shown do table.insert(list, icon) end
        icons = table.concat(list)
    end
    return icons, pulse, age / .65
end

return history
