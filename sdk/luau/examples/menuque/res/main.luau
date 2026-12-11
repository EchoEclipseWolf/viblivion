local skillProgress = require("./skills")
local firstVariable = 1100
local names = { "OnOpen", "OnClose", "OnClick", "OnMouseover" }
local kinds = { onopen = 1, onclose = 2, onclick = 3, onmouseover = 4 }

local function root(call, menu)
    if menu == 1 then return call("ui.strings") end
    if menu == 2 then return call("ui.active") end
    if menu >= firstVariable then return call("ui.pinned", menu - firstVariable + 1) end
    return call("ui.root", menu)
end

local function pin(call, tile)
    if not tile then return 0 end
    local id = call("ui.pin", tile)
    return if id then firstVariable + id - 1 else 0
end

local function resolve(call, tile, path)
    for part in string.gmatch(path, "[^/\\]+") do
        if not tile then return nil end
        if part == "..." then
            tile = call("ui.parent", tile)
        else
            local name, ordinal = string.match(part, "^(.*)#([^#]*)$")
            if name then
                if not string.match(ordinal, "^%-?%d+$") or tonumber(ordinal) == 0 then return nil end
                tile = call("ui.child", tile, name, tonumber(ordinal))
            else
                tile = call("ui.child", tile, part)
            end
        end
    end
    return tile
end

local function split(value, separator)
    local pos = string.find(value, separator, 1, true)
    if not pos then return value, nil end
    return string.sub(value, 1, pos - 1), string.sub(value, pos + 1)
end

local function insert(op, a, tile)
    local call = a.call
    local sep = if a.console == 1 and not string.find(a.path, "|", 1, true) then "@" else "|"
    local first, second = split(a.path, sep)
    if op == 0x25e4 then
        local target = resolve(call, tile, second or "")
        if not target or first == "" then return 0 end
        local file = string.lower(string.sub(first, -4)) == ".xml"
        if file then
            if string.match(first, "^[/\\]") then return 0 end
            first = "Data\\Menus\\Prefabs\\" .. first
        end
        return call("ui.insert", target, first, if file then 1 else 0, a.keep) or 0
    end
    if not second then return 0 end
    local template, name = split(second, sep)
    -- Both component|template and template|component appear in published scripts.
    if call("ui.template", tile, template) ~= 1 then first, template = template, first end
    local parent = resolve(call, tile, first)
    if not parent then return 0 end
    return pin(call, call("ui.render", parent, template, name or ""))
end

local function tileCommand(op, a)
    local call, path = a.call, a.path
    local tile = root(call, a.menu)
    local sep = if a.console == 1 then "@" else "|"
    if op == 0x25e4 or op == 0x25ec then return if tile then insert(op, a, tile) else 0 end
    if op == 0x26cb then
        local component, filter = split(path, sep)
        tile = resolve(call, tile, component)
        if not tile then return if a.which == 0 then -1 else 0 end
        if a.which == 0 then
            if filter then return call("ui.count", tile, filter) end
            return call("ui.count", tile)
        end
        local parent = call("ui.parent", tile)
        if not parent then return 0 end
        -- The original sibling scan compares against the parent's name.
        if a.which == 1 or a.which == 0xffffffff then return call("ui.count", parent, call("ui.name", parent)) end
        return call("ui.count", parent)
    end
    if op == 0x26cc or op == 0x27ca then
        tile = resolve(call, tile, path)
        if op == 0x27ca then return pin(call, tile) end
        if not tile then return "" end
        return call(if a.which == 0 then "ui.name" else "ui.path", tile) or ""
    end
    local requested = a.value
    if op == 0x26c9 then
        path, requested = split(path, sep)
        if requested == nil then return 0 end
    end
    local component, trait = string.match(path, "^(.*)[/\\]([^/\\]*)$")
    tile = resolve(call, tile, component or "")
    trait = trait or path
    if not tile then return if op == 0x26c5 then "" else 0 end
    local current = call("ui.get", tile, trait)
    if op == 0x26c5 then return if type(current) == "string" then current else "" end
    if op == 0x26c6 then return if current ~= nil then 1 else 0 end
    if op == 0x26c8 or op == 0x26c9 then return call("ui.set", tile, trait, requested, a.create) or 0 end
    if type(current) ~= "number" then return 0 end
    if op == 0x26c4 then return current end
    if op ~= 0x26ca or a.flags ~= 0 then return -1 end
    if a.duration <= 0 then
        local stopped = call("ui.stopFade", tile, trait)
        if a.duration == 0 then return if stopped == 1 then 1 else -1 end
        call("ui.set", tile, trait, a.finish - 1, 0)
    end
    return if call("ui.fade", tile, trait, a.start, a.finish, math.abs(a.duration)) == 1 then 1 else -1
end

local function quests(op, a)
    local rows = {}
    if op == 0x25eb then
        for _, row in a.call("quest.targets") do
            table.insert(rows, {target = row.reference, door = row.door})
        end
    else
        local state = a.state
        for _, q in a.call("quest.list") do
            if state == 5 or (state == 4 and q.completed ~= 0) or
                (q.enabled ~= 0 and (state == 0 or (state == 1 and q.logged ~= 0)
                or (state == 2 and q.done ~= 0) or (state == 3 and q.logged == 0))) then
                table.insert(rows, q.id)
            end
        end
    end
    return rows
end

local function progress(a, token, usage)
    local key = a.call("form.key", token)
    if not key or key == "" then return nil end
    return skillProgress(if usage then 0x27b2 else 0x27b4,
        {saveGeneration = a.saveGeneration, key = key, usage = usage})
end

local function skill(op, a)
    local call = a.call
    if a.hook == "skill.validate" then
        local flags = call("form.misc", a.key)
        return if flags and bit32.band(flags, 0xc0) == 0xc0 then 1 else 0
    elseif a.hook == "skill.value" then
        local level = call("actor.custom", a.refId, a.key, "read", "base", 0)
        if not level or a.advance == 0 then return level end
        if level >= 100 then return nil end
        return call("actor.custom", a.refId, a.key, "add", "base", 1)
    elseif a.hook == "skill.progress" then
        return progress(a, a.key)
    end
    if op == 0x27c7 then return call("skill.form", a.code) or 0 end
    if op == 0x27c0 then
        call("skill.trainer", a.code, a.npc or a.refId or 0)
        return 0
    end
    local index, builtin, token = call("skill.info", a.form)
    if op == 0x27b0 then return index or -1 end
    if not index then return 0 end
    if op == 0x27b8 then return call("skill.increment", a.form, a.index) or 0 end
    local level = if builtin == 1 then 0 else math.clamp(math.floor(call("skill.level", a.form) or 0), 0, 100)
    if op == 0x27b7 then return call("skill.required", a.form, level) or 0 end
    local uses = a.uses or 1
    if builtin == 1 then
        if op == 0x27b2 then
            if a.index > 1 or uses <= 0 then return 0 end
            call("skill.use", a.form, a.index, uses)
        end
        return call("skill.usage", a.form)
    end
    local xp = progress(a, token)
    if not xp or op == 0x27b4 or a.index > 1 or uses <= 0 or level >= 100 then return xp or 0 end
    local gain = (call("skill.increment", a.form, a.index) or 0) * uses
    if gain <= 0 or not math.isfinite(gain) then return xp end
    local newLevel, remaining = level, xp + gain
    while newLevel < 100 do
        local required = call("skill.required", a.form, newLevel)
        if not required or remaining < required then break end
        remaining -= required
        newLevel += 1
    end
    local saved = progress(a, token, remaining)
    if not saved then return xp end
    for _ = level + 1, newLevel do call("skill.advance", a.form) end
    return saved
end

local function command(op, a)
    local call = a.call
    if op == 0x25e5 or op == 0x25eb then return quests(op, a) end
    if (op >= 0x27b0 and op <= 0x27c0) or op == 0x27c7 then return skill(op, a) end
    if op == 0x26b2 then
        if call("ui.exists", "Data\\Menus\\Generic\\" .. a.path) ~= 1 then return 0 end
        return call("ui.open", a.path, a.closing) or 0
    end
    if op == 0x26b6 or op == 0x26b7 then
        local kind = kinds[string.lower(a.event)]
        if not kind then return 0 end
        return call(if op == 0x26b6 then "ui.event.add" else "ui.event.remove",
            kind, a.handler, a.menu, if kind <= 2 then 0 else a.filter, a.full, if kind <= 2 then "m" else "msi") or 0
    end
    if op == 0x26b8 then return names[call("ui.event")] or "" end
    if op == 0x26ce then
        local cursor = call("ui.cursor")
        if not cursor then return "" end
        local file = call("ui.get", cursor, "filename")
        return if type(file) == "string" then file else ""
    end
    if op == 0x26be then
        local x, z, w, h, realW, realH = call("ui.mouse")
        if not x or (a.axis ~= 88 and a.axis ~= 89) then return -1 end
        local horizontal = a.axis == 88
        local canvas = if horizontal then w else h
        local pixels = if horizontal then realW else realH
        if canvas <= 0 then return -1 end
        local position = 0.5 * canvas + (if horizontal then x + 2 else 1 - z)
        if a.mode == 2 then return position end
        if a.mode == 0 then return position / canvas end
        if a.mode == 1 and pixels > 0 then return position / canvas * pixels end
        return -1
    end
    return tileCommand(op, a)
end

return { onScriptCommand = command }
