local host = require("viblivion.host")
local actors = require("viblivion.actors")
local describe = require("./format")
local logDamage = host.config("events", "log_damage") ~= "false"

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
            if logDamage then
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
