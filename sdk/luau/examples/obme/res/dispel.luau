local handlerOf = require("./handler")
local DSPL = 0x4c505344 -- little-endian "DSPL"

local function hasBit(flags, bit)
    return bit32.extract(flags, bit) == 1
end

local function typeBit(effect)
    local kind = effect.spellType
    if kind <= 4 then return kind end
    if kind == 5 or kind == 7 then return 9 end
    if kind == 8 then return 10 end
    if kind == 6 and effect.enchantmentType < 4 then return 5 + effect.enchantmentType end
end

local function eligible(incoming, active, bySpell)
    local bit = typeBit(active)
    if bit == nil or not hasBit((incoming.metadata.parameterB or 0), bit) then return false end
    if incoming.hostility == 2 and active.hostility ~= 4 then return false end
    if incoming.hostility == 4 and active.hostility ~= 2 then return false end
    if bySpell then return active.spellId ~= incoming.spellId end
    local filter = incoming.associatedItem
    return filter == 0 or filter == 0xffffffff or
        filter == (if hasBit((incoming.metadata.flags or 0), 16) then handlerOf(active) else active.effectId)
end

local function cheaper(a, b)
    if a.cost == b.cost then return a.index < b.index end
    return a.cost < b.cost
end

local function collectGroups(event, bySpell)
    local groups, spells = {}, {}
    for handle, active in ipairs(event.activeEffects()) do
        if not eligible(event.effect, active, bySpell) then continue end
        local persistent = active.worn or active.spellType == 1 or active.spellType == 4
        local seconds = active.duration - active.elapsed
        if seconds <= 0 then seconds = if persistent then 60 else 0 end
        local cost = event.effectCost(active.baseCost, 0, seconds, math.abs(active.magnitude), false)
        if cost <= 0 then continue end
        local group = if bySpell then spells[active.spellId] else nil
        if not group then
            group = {index = handle, cost = 0, targets = {}}
            table.insert(groups, group)
            if bySpell then spells[active.spellId] = group end
        end
        group.cost += cost
        table.insert(group.targets, {
            index = handle, active = active, cost = cost, seconds = seconds, persistent = persistent,
        })
    end
    table.sort(groups, cheaper)
    return groups
end

local function spend(event, target, share, exponent)
    local effect, cost = target.active, target.cost
    if share >= cost then return {handle = target.index, kind = "remove"}, cost end
    local remaining = cost - share
    if not target.persistent and effect.hasDuration then
        local unit = event.effectCost(effect.baseCost, 0, 1, math.abs(effect.magnitude), false)
        if unit > 0 then
            return {handle = target.index, kind = "duration", value = effect.elapsed + remaining / unit}, share
        end
    elseif effect.hasMagnitude and exponent > 0 then
        local unit = event.effectCost(effect.baseCost, 0, target.seconds, 1, false)
        if unit > 0 then
            return {handle = target.index, kind = "magnitude", value = (remaining / unit) ^ (1 / exponent)}, share
        end
    end
    return nil, 0
end

return function(event)
    local incoming = event.effect
    if event.cancel or event.handled or incoming.metadata.obmeHandler ~= DSPL then return end
    local groups = collectGroups(event, hasBit((incoming.metadata.flags or 0), 20))
    local budget = event.amount * event.floatSetting("fMagicDispelMagnitudeMult")
    local exponent = event.floatSetting("fMagicCostScale")
    local atomic, distribute = hasBit((incoming.metadata.flags or 0), 2), hasBit((incoming.metadata.flags or 0), 19)
    local edits = {}
    for index, group in ipairs(groups) do
        local share = if distribute then budget / (#groups - index + 1) else budget
        if atomic and group.cost > share then continue end
        table.sort(group.targets, cheaper)
        for i, target in ipairs(group.targets) do
            local available = share / (#group.targets - i + 1)
            if available <= 0 then break end
            local edit, used = spend(event, target, available, exponent)
            if edit then table.insert(edits, edit) end
            if distribute then
                budget -= used
                share -= used
            end
        end
    end
    return {handled = true, edits = edits}
end
