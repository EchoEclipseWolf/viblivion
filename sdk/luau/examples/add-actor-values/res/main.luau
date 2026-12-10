local storage = require("./storage")

local actions = {
    [0x4000] = "dump", [0x4001] = "dump", [0x4002] = "read", [0x4003] = "add", [0x4004] = "set",
    [0x4005] = "read", [0x4006] = "add", [0x4007] = "set", [0x4008] = "base", [0x4009] = "base",
    [0x400a] = "maximum", [0x400b] = "maximum", [0x400c] = "current", [0x400d] = "current",
}
local parts = { base = "b", max = "m", offset = "o", script = "o", damage = "d" }
local builtinParts = { base = "template", offset = "script", script = "script", damage = "damage", max = "max" }
local calculating = {}

local function tokenCode(call, id)
    local flags, value, scriptId = call("form.misc", id)
    if not flags or bit32.band(flags, 0xc0) ~= 0xc0 then return nil end
    return if value < 0x800 then value else id, scriptId
end

local function findScript(call, code)
    local candidate, scriptId = 0, 0
    while true do
        candidate = call("form.miscByValue", code, candidate)
        if not candidate then return scriptId end
        local match, script = tokenCode(call, candidate)
        if match == code then scriptId = script end -- highest matching FormID wins
    end
end

local function calculate(call, actor, code, script)
    if not script or script == 0 then return 0 end
    local key = string.pack("<I4I4", actor, code)
    if calculating[key] then return 0 end
    calculating[key] = true
    local ok, result = pcall(call, "script.numeric", actor, script, "iif", code, 4, 0)
    calculating[key] = nil
    return if ok then result or 0 else 0
end

local function builtin(call, actor, code, op, modifier, amount)
    if op == "current" then return call("actor.current", actor, code) end
    if op == "base" then return call("actor.base", actor, code) end
    if op == "maximum" then
        return call("actor.base", actor, code) + math.max(0, call("actor.component", actor, code, "max"))
    end
    if modifier == "calcadd" or modifier == "calcmult" then
        if op ~= "read" then return 0 end
        local add, mult = call("actor.derived", actor, code)
        return if modifier == "calcadd" then add else mult
    end
    local source = builtinParts[modifier]
    if not source then return 0 end
    local old = call("actor.component", actor, code, source) or 0
    if op == "read" then return old end
    return call("actor.adjust", actor, code, source, if op == "set" then amount - old else amount)
end

local function command(opcode, args)
    local actor, call, code = args.refId, args.call, args.code
    local baseId, limit, invalid = call("actor.info", actor)
    if not baseId then return nil end
    local token = args.token or call("skill.key", code)
    local script
    if token then
        code, script = tokenCode(call, token)
        if not code then return nil end
    end
    local op, modifier = args.action or actions[opcode], string.lower(args.modifier or "")
    if op == "dump" then
        local values = {}
        for _, which in {"base", "maximum", "current"} do
            args.action = which
            table.insert(values, command(opcode, args) or 0)
        end
        call("console.print", string.format("AAV %08X on %08X: calculated base %g, maximum %g, current %g",
            code, actor, values[1], values[2], values[3]))
        return 0
    end
    if code < limit then return builtin(call, actor, code, op, modifier, args.value) end
    if code == limit or code == invalid then return nil end
    if code >= 0x800 and not token then
        local actual
        actual, script = tokenCode(call, code)
        if actual ~= code then return nil end
    end
    local valueKey = if code < 0x800 then tostring(code) else call("form.key", code)
    local actorKey, baseKey = call("form.key", actor), call("form.key", baseId)
    if actorKey == "" or valueKey == "" or not storage.selectWorld(args.saveGeneration) then return nil end
    local function key(part)
        local owner = if part == "b" and baseKey ~= "" then baseKey else actorKey
        return part .. string.pack("<s2", owner) .. valueKey
    end
    local function read(part) return storage.read(key(part)) end
    if op == "base" or op == "maximum" or op == "current" or (op == "read" and modifier == "calcadd") then
        local add = calculate(call, actor, code, script or findScript(call, code))
        if op == "read" then return add end
        local base = read("b") + add
        if op == "base" then return base end
        if op == "maximum" then return base + math.max(0, read("m")) end
        return base + read("m") + read("o") + read("d")
    end
    if op == "read" and modifier == "calcmult" then return 1 end
    local part = parts[modifier]
    if not part then return 0 end
    local index = key(part)
    local previous = storage.read(index)
    if op == "read" then return previous end
    if op ~= "add" and op ~= "set" then return nil end
    local value = if op == "add" then previous + args.value else args.value
    if part == "d" then value = math.min(value, 0) end
    return storage.put(index, value)
end

return { onScriptCommand = command }
