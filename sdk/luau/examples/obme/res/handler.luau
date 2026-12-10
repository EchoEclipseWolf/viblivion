local function code(text)
    local a, b, c, d = string.byte(text, 1, 4)
    return a + b * 256 + c * 65536 + d * 16777216
end

local handlerOf = {}
for _, name in {"ABHE", "ABFA", "ABSP", "ABAT", "ABSK"} do handlerOf[code(name)] = code("ABSB") end
for _, name in {"FISH", "FRSH", "LISH", "SHLD"} do handlerOf[code(name)] = code("SHLD") end
local script = code("SEFF")
local summon, bound, modifier = code("SMAC"), code("SMBO"), code("MDAV")

return function(event)
    local authored = if event.metadata then event.metadata.obmeHandler else event["data.obmeHandler"]
    if authored ~= nil then return authored end
    local handler = handlerOf[event.effectId]
    if handler then return handler end
    if event.effectId == script then return script end
    if bit32.btest(event.settingFlags, 0x40000) then return summon end
    if bit32.btest(event.settingFlags, 0x30000) then return bound end
    if bit32.btest(event.settingFlags, 0x1180000) then return modifier end
    return event.effectId
end
