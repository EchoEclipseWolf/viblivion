local actions = require("viblivion.actions")
local settings = require("viblivion.settings")

assert(settings.add("spell-cost", {
    label = "Magicka discount", suffix = "%", minimum = 0, maximum = 100, step = 5, initial = 50,
}))

actions.on("OnSpellCostCalculation", function(cast)
    if cast.selfIsPlayer and cast.spellType == 0 then -- regular spell
        return {amount = cast.amount * ((100 - settings.get("spell-cost")) / 100)}
    end
end)

return {}
