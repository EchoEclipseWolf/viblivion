local u8, u32, size = buffer.readu8, buffer.readu32, buffer.len
local function text(data)
    local value = buffer.tostring(data)
    local terminator = string.find(value, "\0", 1, true)
    return if terminator then string.sub(value, 1, terminator - 1) else value
end

-- An OBME effect code stores a master ordinal in its low byte. Form IDs
-- use the game's regular file-local resolution, including extended load orders.
local function effectCode(r, value)
    if value < 0x80000000 or value == 0xffffffff then return value end
    local ordinal = bit32.band(value, 255)
    local slot = if ordinal == #r.masters then r.slot else r.masters[ordinal + 1]
    if not slot or slot > 0xfe then return 0xffffffff end
    return bit32.bor(bit32.band(value, 0xffffff00), slot)
end

local function resolve(r, value, kind)
    if kind == 2 then return effectCode(r, value) end
    if kind == 1 or (kind == 3 and value >= 0x800) then return r.resolveForm(value) end
    return value
end

local function remap(r, codes, raw)
    local resolved = effectCode(r, raw)
    if raw ~= resolved then codes[raw] = resolved end
    return resolved
end

local function setting(r)
    local codes, result = {}, nil
    local edid = r.chunks[1]
    for i, chunk in r.chunks do
        local data = chunk.data
        if chunk.tag == "OBME" and i == 2 and edid.tag == "EDID" and size(edid.data) >= 4 and size(data) >= 20 then
            local code = effectCode(r, u32(edid.data, 0))
            if code == 0 or code == 0xffffffff then return end
            result = {code = code,
                beneficial = bit32.btest(u32(data,12), 8),
                metadata = { obmeHandler = u32(data,8), flags = u32(data,12), parameterB = resolve(r, u32(data,16), u8(data,5)) }}
        elseif result and chunk.tag == "EDDX" then
            result.editorId = text(data)
        elseif result and chunk.tag == "DATA" and size(data) >= 20 then
            result.flags = bit32.band(u32(data,0), bit32.bnot(0x200000)) -- player knowledge is runtime state
            result.associatedItem = resolve(r, u32(data,8), u8(r.chunks[2].data,4))
            result.resistance = resolve(r, u32(data,16), 3)
        elseif chunk.tag == "ESCE" then
            for offset = 0, size(data) - 4, 4 do remap(r, codes, u32(data, offset)) end
        end
    end
    if result or next(codes) then return {magicSetting = result, effectCodes = codes} end
end

local function effect(r, first)
    local chunks = r.chunks
    local descriptor, id, body = chunks[first].data, chunks[first+1], chunks[first+2]
    if size(descriptor) < 6 or not id or id.tag ~= "EFID" or size(id.data) < 4
        or not body or body.tag ~= "EFIT" or size(body.data) ~= 24 then return end
    local data = body.data
    local code = effectCode(r, u32(id.data,0))
    if effectCode(r,u32(data,0)) ~= code then code = 0 end
    local item = {first=first, last=first+2, code=code, magnitude=u32(data,4), area=u32(data,8),
        duration=u32(data,12), range=u32(data,16), actorValue=resolve(r,u32(data,20),u8(descriptor,4))}
    local fields = {mask=0, flags=0}
    for i = first+3, #chunks do
        local chunk = chunks[i]
        local d = chunk.data
        if chunk.tag == "SCIT" and size(d) >= 12 then
            fields.script = resolve(r,u32(d,0),u8(descriptor,5))
            fields.school = u32(d,4)
            fields.visual = effectCode(r,u32(d,8))
            fields.flags = if size(d) > 12 and u8(d,12) ~= 0 then 1 else 0
            fields.mask = bit32.bor(fields.mask,0xb9)
            item.scriptData = true
        elseif chunk.tag == "EFIX" and size(d) >= 16 then
            fields.mask = u32(d,0)
            fields.flags = bit32.bor(bit32.band(u32(d,4),0xfffffffe),bit32.band(fields.flags,1))
            fields.cost = buffer.readf32(d,8)
            fields.resistance = resolve(r,u32(d,12),3)
        elseif chunk.tag == "EFII" then
            fields.icon = text(d)
            fields.mask = bit32.bor(fields.mask,0x800)
        elseif chunk.tag == "FULL" then
            fields.name = text(d)
            fields.mask = bit32.bor(fields.mask,0x40)
            item.scriptName = true
        else break end
        item.properties = fields
        item.last = i
    end
    if item.properties then
        local mask = fields.mask
        fields.overrides = {
            hostile = bit32.btest(mask, 1), beneficial = bit32.btest(mask, 8),
            script = bit32.btest(mask, 0x10), school = bit32.btest(mask, 0x20),
            name = bit32.btest(mask, 0x40), visual = bit32.btest(mask, 0x80),
            cost = bit32.btest(mask, 0x100), resistance = bit32.btest(mask, 0x200),
            icon = bit32.btest(mask, 0x800),
        }
        fields.hostile = bit32.btest(fields.flags, 1)
        fields.beneficial = bit32.btest(fields.flags, 8)
        fields.mask, fields.flags = nil, nil
    end
    if chunks[item.last+1] and chunks[item.last+1].tag == "EFXX" then item.last += 1 end
    return item
end

return function(r)
    if r.type == "MGEF" then return setting(r) end
    local effects, codes, i = {}, {}, 1
    while i <= #r.chunks do
        local chunk = r.chunks[i]
        if chunk.tag == "EFME" then
            local item = effect(r,i)
            if item then table.insert(effects,item) i = item.last end
        elseif (chunk.tag == "EFID" or chunk.tag == "EFIT") and size(chunk.data) >= 4 then
            remap(r,codes,u32(chunk.data,0))
        end
        i += 1
    end
    if #effects > 0 or next(codes) then return {effects=effects, effectCodes=codes} end
end
