local host = require("viblivion.host")
local schema = 1
local maxBytes = 1024 * 1024
local generation, entries, byteCount

-- Each record holds a length-prefixed stable key and one float32 modifier.
local function decode(data)
    local values = {}
    local pos = 1
    while pos <= #data do
        local key, value, nextPos = string.unpack("<s2f", data, pos)
        if #key == 0 or values[key] ~= nil or value == 0 or not math.isfinite(value) then
            error("invalid actor-value save record")
        end
        values[key] = value
        pos = nextPos
    end
    return values
end

local function selectWorld(id)
    if generation ~= id then
        local version, data = host.readSave()
        local values
        if version == nil then
            values = {}
        elseif version == schema then
            local ok, parsed = pcall(decode, data)
            if ok then values = parsed end
        end
        entries, generation, byteCount = values, id, if data then #data else 0
        if not entries then host.log("Retaining an unrecognized actor-value save record") end
    end
    return entries ~= nil
end

local function put(key, value)
    local previous = entries[key] or 0
    -- The retail actor modifier collections use floats.
    value = string.unpack("<f", string.pack("<f", value))
    if not math.isfinite(value) then return nil end
    if previous == value then return value end
    local size = byteCount
    if previous == 0 then size += #key + 6 end
    if value == 0 then size -= #key + 6 end
    if size > maxBytes or #key > 65535 then return nil end

    if size == 0 then
        if not host.writeSave(0, nil) then return nil end
    else
        local rows = {}
        for k, n in entries do
            if k ~= key then table.insert(rows, string.pack("<s2f", k, n)) end
        end
        if value ~= 0 then table.insert(rows, string.pack("<s2f", key, value)) end
        table.sort(rows)
        if not host.writeSave(schema, table.concat(rows)) then return nil end
    end
    entries[key] = if value ~= 0 then value else nil
    byteCount = size
    return value
end

return { selectWorld = selectWorld, read = function(key) return entries[key] or 0 end, put = put }
