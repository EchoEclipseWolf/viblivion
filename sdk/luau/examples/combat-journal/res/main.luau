local host = require("viblivion.host")
local actors = require("viblivion.actors")
local describe = require("./format")
local settings = require("viblivion.settings")
assert(settings.add("log-damage", {
    label = "Log health damage", minimum = 0, maximum = 1, step = 1,
    initial = if host.config("events", "log_damage") == "false" then 0 else 1,
}))

local function visit()
    local schema, bytes = host.readSave()
    local visits = if schema == nil then 0 else tonumber(bytes)
    if schema ~= nil and (schema ~= 1 or not visits or visits < 0 or visits % 1 ~= 0) then
        host.log("preserving unknown visit record")
        return
    end
    visits += 1
    if host.writeSave(1, tostring(visits)) then
        host.log("world visits " .. visits)
    end
end

return {
    onEvent = function(event)
        if event.kind == "healthDamage" then
            if settings.get("log-damage") == 1 then
                local actor = actors.read(event.actorId)
                if actor then host.log("damage " .. describe(actor)) end
            end
        else
            visit()
            local player = host.lookupForm("Oblivion.esm", 0x14)
            local actor = player and actors.read(player.id)
            if actor then host.log(event.kind .. " " .. describe(actor)) end
        end
    end,
}
