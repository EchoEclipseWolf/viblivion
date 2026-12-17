local host = require("viblivion.host")
local map = require("viblivion.world-map")
local settings = require("viblivion.settings")
local page = require("viblivion.mod-page")
local trail = require("./trail")

local options = {}
local function option(key, label, lo, hi, step, initial, suffix)
    assert(settings.add(key, {label = label, minimum = lo, maximum = hi,
        step = step, initial = initial, suffix = suffix}))
    assert(settings.bind(key, options))
    if hi == 1 then assert(page.option(key)) else assert(page.slider(key)) end
end

assert(page.section("history", "This save"))
assert(page.status("summary", "Waiting for a world"))
assert(page.section("display", "World map"))
option("visible", "Show path", 0, 1, 1, 1)
option("opacity", "Trail opacity", 30, 100, 5, 95, "%")
option("width", "Trail width", 1, 5, 1, 2)
assert(page.section("pad", "Controller"))
assert(page.status("padhelp", "Click the left stick to show or hide. Use Y to play or pause. Hold the stick button and use left/right to seek, up/down for speed, or Y for the full path. Use Triangle on PlayStation or X on a Nintendo pad connected to PC."))

-- A parent alone is insufficient. Test levels and quest spaces can also
-- inherit Tamriel without being streets that belong on the map.
local districts = {
    0x01C318, 0x01C319, 0x01C31A, 0x01C31B, 0x01C31C, 0x01C31D, -- Bruma through Skingrad
    0x03633E, -- Chorrol
    0x032AFE, 0x05CF61, 0x071F7C, -- Kvatch
    0x02C107, 0x02C108, 0x02C109, 0x02C10A, 0x02C10B, 0x02C10C,
    0x02C10D, 0x02C10E, 0x02C10F, 0x04A250, 0x04A251, -- Imperial City
}
local tamriel, towns, lastTravel
local lastSecond, lastCount, lastActive, lastError
local cursor, playing, rate = nil, false, 2
local rates = {.5, 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024}
local previous, chord, hold, seeking = 0, false, 0, 0

local function resetPlayback()
    cursor, playing, previous, chord, hold, seeking = nil, false, 0, false, 0, 0
    trail.history.stop()
end

local function load()
    resetPlayback()
    trail.load()
    lastSecond, towns, lastTravel = nil, {}, nil
    local root = host.lookupForm("Oblivion.esm", 0x3C)
    tamriel = if root then root.id else 0
    for _, localId in districts do
        local town = host.lookupForm("Oblivion.esm", localId)
        if town then towns[town.id] = true end
    end
    -- Explicitly opted-in modded towns still need a direct Tamriel parent.
    local extra = host.config("towns", "extra") or ""
    for entry in string.gmatch(extra, "[^,]+") do
        local file, hex = string.match(entry, "^%s*(.-)%s*|%s*(%x+)%s*$")
        if file and #file > 0 and #file <= 255 and #hex <= 6 then
            local town = host.lookupForm(file, tonumber(hex, 16))
            if town then towns[town.id] = true end
        end
    end
end

local function clock(ms)
    local s = math.floor(ms / 1000)
    return string.format("%d:%02d:%02d", math.floor(s / 3600), math.floor(s / 60) % 60, s % 60)
end

local function updateSummary(active)
    local second = math.floor(trail.duration / 1000)
    if lastSecond == second and lastCount == trail.count and lastActive == active and lastError == trail.error then return end
    lastSecond, lastCount, lastActive, lastError = second, trail.count, active, trail.error
    local text = trail.error or string.format("%s   |   %s of movement   |   %d points",
        if active then "Recording while moving" else "Paused", clock(trail.duration), trail.count)
    page.update("summary", text)
end

local function controls(f)
    local action, fraction = map.playback("Hero's Path", options.visible == 1, playing,
        math.floor(cursor or trail.duration), trail.duration, rates[rate])
    local buttons = f.buttons
    local pressed = bit32.band(buttons, bit32.bnot(previous))
    local ls = bit32.btest(buttons, 1)
    if ls and bit32.btest(buttons, 62) then chord = true end
    local tap = not ls and bit32.btest(previous, 1) and not chord
    if not ls then chord = false end
    previous = buttons
    if action == "toggle" or tap then
        settings.toggle("visible")
        cursor, playing, hold, seeking = nil, false, 0, 0
    end
    if options.visible == 0 or trail.duration == 0 then
        cursor, playing = nil, false
        trail.history.stop()
        return
    end

    if action == "slower" or (ls and bit32.btest(pressed, 16)) then rate = math.max(rate - 1, 1) end
    if action == "faster" or (ls and bit32.btest(pressed, 32)) then rate = math.min(rate + 1, #rates) end
    if action == "seek" then
        playing, hold, seeking = false, 0, 0
        cursor = if fraction >= 1 then nil else math.clamp(fraction, 0, 1) * trail.duration
        return
    elseif ls and bit32.btest(pressed, 2) then
        cursor, playing = nil, false
    elseif action == "play" or bit32.btest(pressed, 2) then
        if not cursor or cursor >= trail.duration then
            cursor = 0
            trail.history.stop()
        end
        playing = not playing
    end

    local back = (ls and bit32.btest(buttons, 4))
    local forward = (ls and bit32.btest(buttons, 8))
    local direction = if back == forward then 0 elseif back then -1 else 1
    if direction ~= 0 then
        local step = 0
        if direction ~= seeking then
            hold = 0
            step = math.min(10000, math.max(100, trail.duration / 20))
        else
            hold += f.dt
            if hold > .25 then step = math.max(1000, trail.duration / 8) * f.dt end
        end
        local from = cursor or (if back or seeking == direction then trail.duration else 0)
        cursor = math.clamp(from + step * direction, 0, trail.duration)
        if cursor == trail.duration then cursor = nil end
    elseif playing then
        cursor = math.min(trail.duration, cursor + math.min(f.dt, .25) * 1000 * rates[rate])
    end
    seeking = direction
end

local function draw(f)
    local count, marker = trail.count, nil
    if cursor then
        local icons, pulse, phase = trail.history.seek(cursor, playing, f.dt)
        if cursor == trail.duration and not pulse then
            cursor, playing = nil, false
        else
            count, marker = trail.seek(cursor)
            map.replay(tamriel, icons, pulse, phase)
        end
    end
    if not cursor then trail.history.stop() end
    local layer = {
        mapId = tamriel, points = trail.data, units = trail.units, count = count, marker = marker,
        width = options.width, opacity = options.opacity / 100, color = 0x61FFBA, padChords = true,
    }
    layer.progress = if trail.duration == 0 then 0 else (cursor or trail.duration) / trail.duration
    map.draw(layer)
end

return {
    onEvent = function(e)
        if e.kind == "gameLoaded" or e.kind == "newGame" then load() end
    end,
    onDisable = function(changed)
        if not changed then trail.pause() end
    end,
    onFrame = function()
        if not towns then load() end
        local f = map.frame()
        if not f then
            trail.pause()
            resetPlayback()
            return
        end
        local onMap = tamriel ~= 0 and (f.worldId == tamriel or (towns[f.worldId] and f.parentId == tamriel))
        local arrived = lastTravel ~= nil and f.travel ~= lastTravel
        lastTravel = f.travel
        if onMap and (not f.paused or arrived) then trail.record(f, arrived) else trail.pause() end
        updateSummary(onMap)
        if tamriel == 0 or f.mapId ~= tamriel then
            resetPlayback()
            return
        end
        controls(f)
        if options.visible == 1 then draw(f) end
    end,
}
