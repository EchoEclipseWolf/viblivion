local world = require("example.world")
local page = require("viblivion.mod-page")
local settings = require("viblivion.settings")

assert(settings.add("goal", {label = "Visit goal", minimum = 1, maximum = 20, step = 1, initial = 5}))
assert(page.section("journal", "Journal"))
assert(page.status("visits", "Waiting for a world"))
assert(page.progress("progress", "Visit goal"))
assert(page.button("record", "Record a visit"))
assert(page.section("preferences", "Notebook"))
assert(page.textField("name", "Journal name", "My travels"))
assert(page.option("goal"))

local recorded = 0
local previousGoal, previousName
local function render(goal, name)
    local entries = world.snapshot().entries
    page.update("visits", string.format("%s | %d world %s, %d recorded %s",
        name, entries, if entries == 1 then "entry" else "entries",
        recorded, if recorded == 1 then "visit" else "visits"))
    page.update("progress", string.format("%d / %d", recorded, goal), math.min(recorded / goal, 1))
    previousGoal, previousName = goal, name
end

return {
    onDisable = function() previousGoal = nil end,
    onEvent = function(event)
        if event.kind == "gameLoaded" or event.kind == "newGame" then
            previousGoal = nil
        end
    end,
    onFrame = function()
        local goal, name = settings.get("goal"), page.getText("name")
        local pressed = page.pressed("record")
        if pressed then recorded += 1 end
        if pressed or goal ~= previousGoal or name ~= previousName then
            render(goal, name)
        end
    end,
}
