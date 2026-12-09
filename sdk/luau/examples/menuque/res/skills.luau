local host = require("viblivion.host")
local loadedGeneration, values

local function load()
    local schema, data = host.readSave()
    local result = {}
    if schema == nil then return result end
    if schema ~= 1 or type(data) ~= "string" then return nil end
    local pos = 1
    while pos <= #data do
        local key, xp, nextPos = string.unpack("<s2f", data, pos)
        if key == "" or result[key] or not math.isfinite(xp) or xp < 0 then return nil end
        result[key] = xp
        pos = nextPos
    end
    return result
end

-- A token's defining plugin name and local form ID survive load-order changes.
return function(op, args)
    if loadedGeneration ~= args.saveGeneration then
        local ok, decoded = pcall(load)
        values = if ok then decoded else nil
        loadedGeneration = args.saveGeneration
    end
    if not values or not args.key then return nil end
    if op == 0x27b4 then return values[args.key] or 0 end
    local xp = string.unpack("<f", string.pack("<f", args.usage))
    if not math.isfinite(xp) or xp < 0 then return nil end
    if xp == (values[args.key] or 0) then return xp end
    local rows = {}
    for key, value in values do
        if key ~= args.key then table.insert(rows, string.pack("<s2f", key, value)) end
    end
    if xp > 0 then table.insert(rows, string.pack("<s2f", args.key, xp)) end
    table.sort(rows)
    local data = table.concat(rows)
    if not host.writeSave(if #data > 0 then 1 else 0, if #data > 0 then data else nil) then return nil end
    values[args.key] = if xp > 0 then xp else nil
    return xp
end
