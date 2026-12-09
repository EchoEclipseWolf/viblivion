local storage = require("./storage")

-- C and F opcodes take different arguments in ESP bytecode. Both arrive with
-- the resolved actor and value keys, including the defining file of a dynamic token.
local parts = { base = "b", max = "m", offset = "o", script = "o", damage = "d" }

local function command(opcode, args)
    if not args.actorKey or not args.valueKey or not storage.selectWorld(args.saveGeneration) then
        return nil
    end
    local function key(part)
        local owner = if part == "b" then args.actorBaseKey or args.actorKey else args.actorKey
        return part .. string.pack("<s2", owner) .. args.valueKey
    end
    local function read(part)
        return storage.read(key(part))
    end
    if opcode >= 0x4008 and opcode <= 0x400d then
        -- The engine has evaluated any token-attached ESP calculation script.
        local base = read("b") + args.base
        if opcode <= 0x4009 then return base end
        if opcode <= 0x400b then return base + math.max(0, read("m")) end
        return base + read("m") + read("o") + read("d")
    end

    local get = opcode == 0x4002 or opcode == 0x4005
    local mod = opcode == 0x4003 or opcode == 0x4006
    local set = opcode == 0x4004 or opcode == 0x4007
    if not (get or mod or set) then return nil end
    local modifier = string.lower(args.modifier or "")
    if get and modifier == "calcadd" then return args.base end
    if get and modifier == "calcmult" then return 1 end
    local part = parts[modifier]
    if not part then return 0 end
    local index = key(part)
    local previous = storage.read(index)
    if get then return previous end
    local value = if mod then previous + args.value else args.value
    if part == "d" then value = math.min(value, 0) end
    return storage.put(index, value)
end

return { onScriptCommand = command }
