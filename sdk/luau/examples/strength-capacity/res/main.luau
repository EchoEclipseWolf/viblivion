local settings = require("viblivion.settings")
local actions = require("viblivion.actions")
assert(settings.add("strength-capacity", {
    label = "Strength multiplier", suffix = "x", minimum = 1, maximum = 20, step = 1, initial = 10,
}))
actions.on("OnCarryCapacityCalculation", function(event)
    if event.selfIsPlayer then
        return {amount = event.amount * settings.get("strength-capacity")}
    end
end)
return {}
