local function code(text)
    local a, b, c, d = string.byte(text, 1, 4)
    return a + b * 256 + c * 65536 + d * 16777216
end

local neutral = {}
for _, name in {"CHRM", "LGHT", "DARK", "CALM", "RALY", "FRNZ", "DEMO", "COCR",
                 "COHU", "DSPL", "OPEN", "LOCK", "POSN", "DISE", "SEFF", "TELE"} do
    neutral[code(name)] = true
end
local script = code("SEFF")
local factories = {
    [code("MDAV")] = -2, [code("SMAC")] = -3, [code("SMBO")] = -4, [code("ACTV")] = -1,
    [code("ABSB")] = code("ABHE"),
}
local sharedGroup = 0xffffffff

local function resolve(event)
    local field = event.property
    local handler = event.metadata.obmeHandler
    if field == "beneficial" then
        if neutral[event.effectId] then return {value = 0} end
    elseif field == "limit" then
        if handler ~= nil and not bit32.btest((event.metadata.flags or 0), 0x80000) and (event.metadata.parameterB or 0) ~= sharedGroup then
            local maximum = event.globalValue((event.metadata.parameterB or 0))
            return {value = if maximum and maximum >= 0 then math.min(math.floor(maximum), 0x7fffffff) else sharedGroup}
        end
        if event.value < 0 then return {value = sharedGroup} end
    elseif handler ~= nil then
        if field == "factory" then return {value = factories[handler] or handler} end
        if field == "scriptId" and handler == script then
            return {value = event.itemScriptId or event.associatedItem}
        end
        if field == "actorValue" then
            local low = event.associatedItem
            local high = if (event.metadata.parameterB or 0) == 0xff then low else (event.metadata.parameterB or 0)
            local av = event.itemActorValue
            return {value = if av >= low and av <= high then av else low}
        end
        if field == "modifierPart" then
            local part = bit32.extract((event.metadata.flags or 0), 19, 2)
            if bit32.btest((event.metadata.flags or 0), 0x10000) and event.selfIsPlayer and event.spellType == 4 then part = 3 end
            return {value = part}
        end
        if field == "limitGroup" and not bit32.btest((event.metadata.flags or 0), 0x80000) then
            return {value = (event.metadata.parameterB or 0)}
        end
    end
end

return resolve
