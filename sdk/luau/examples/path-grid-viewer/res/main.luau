local views = require("viblivion.debug-views")
local keys = require("viblivion.shortcuts")

assert(keys.add("display", "Show or hide path grid", 0x41)) -- F7
local visible = false

return {
    onFrame = function()
        if keys.pressed("display") then visible = not visible end
        if visible then views.show("pathGrid") end
    end,
}
