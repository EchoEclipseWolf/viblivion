local handlerOf = require("./handler")
local function fourCC(s)
    local a, b, c, d = string.byte(s, 1, 4)
    return a + b * 256 + c * 65536 + d * 16777216
end

local dispelTypes = {
    dispelspell = 0, dispeldisease = 1, dispelpower = 2, dispellesserpower = 3,
    dispelability = 4, dispelscrollenchantment = 5, dispelstaffenchantment = 6,
    dispelweaponenchantment = 7, dispelapparelenchantment = 8,
    dispelalchemyitem = 9, dispelingredient = 10,
}
local dispelFlags = { atomicdispel = 2, atomicmagicitem = 20, distributemagicka = 19 }

local function updateBit(n, bit, value)
    return bit32.replace(n, if value == 0 then 0 else 1, bit)
end

local function settingEdit(record)
    if record["data.obmeHandler"] ~= nil then return {} end
    local handler = handlerOf(record)
    local flags = if record.beneficial == 1 then 8 else 0
    local types = 255
    if handler == fourCC("DSPL") then
        flags += 0x100004
        types = 1
    elseif handler == fourCC("SMAC") or handler == fourCC("SMBO") then
        flags += 0x80000
    elseif handler == fourCC("MDAV") or handler == fourCC("SHLD") or handler == fourCC("ABSB") then
        flags += if record.recover == 1 then 0x10000 else 0x100000
    end
    return {["data.obmeHandler"] = handler, ["data.flags"] = flags, ["data.parameterB"] = types}
end

local function command(opcode, args, record)
    if opcode == 0x2602 then return handlerOf(record) end
    if opcode == 0x2603 then
        local edit = settingEdit(record)
        edit["data.obmeHandler"] = args.value
        return 0, edit
    end
    if opcode == 0x2604 then
        if record.hostile == 1 then return 2 end
        return if record.beneficial == 1 then 4 else 1
    end
    if opcode == 0x2605 then
        local edit = settingEdit(record)
        edit.beneficial = if args.value == 4 then 1 else 0
        edit.hostile = if args.value == 2 then 1 else 0
        edit["data.flags"] = updateBit(edit["data.flags"] or record["data.flags"] or 0, 3, if args.value == 4 then 1 else 0)
        return 0, edit
    end
    if opcode == 0x2607 or opcode == 0x2608 then
        local key = string.lower(args.key)
        local handler = handlerOf(record)
        local edit = settingEdit(record)
        if opcode == 0x2608 then
            if not ((handler == fourCC("SEFF") and key == "script")
                or ((handler == fourCC("SMBO") or handler == fourCC("SMAC")) and key == "summon")) then return 0 end
            edit.associatedItem = args.value
        elseif handler == fourCC("MDAV") and key == "defaultav" then
            edit.associatedItem = args.value
        elseif handler == fourCC("DSPL") then
            if dispelTypes[key] then
                edit["data.parameterB"] = updateBit(edit["data.parameterB"] or record["data.parameterB"] or 0, dispelTypes[key], args.value)
            elseif dispelFlags[key] then
                edit["data.flags"] = updateBit(edit["data.flags"] or record["data.flags"] or 0, dispelFlags[key], args.value)
            else return 0 end
        else return 0 end
        return 1, edit
    end
    if opcode == 0x2613 then return record.icon or "" end
    if opcode == 0x2614 then return 0, {icon = args.path} end
    if opcode == 0x2619 then return record.cost end
    if opcode == 0x2622 then return if record.visual >= 2^31 then record.visual - 2^32 else record.visual end
    if opcode == 0x2623 then return 0, {visual = args.code, overrideVisual = 1} end
    if opcode == 0x2624 then return 0, {visual = 0, overrideVisual = 0} end
end

local actions = require("viblivion.actions")
actions.on("OnResolveMagicEffect", require("./effect-properties"))
actions.on("OnMagicEffect", require("./dispel"))

return { onScriptCommand = command }
