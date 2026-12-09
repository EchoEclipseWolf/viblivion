local host = require("viblivion.host")
local world = require("viblivion.world")
local actors = require("viblivion.actor-details")
local overlay = require("viblivion.overlay")
local settings = require("viblivion.settings")
local keys = require("viblivion.shortcuts")

assert(keys.add("display", "Show or hide actor labels", 1024 + 0x44)) -- Alt+F10
local state = {}
assert(settings.add("active", {
    label = "Show", minimum = 0, maximum = 1, step = 1, initial = if host.config("defaults", "show") == "1" then 1 else 0,
}))
assert(settings.bind("active", state))
assert(settings.add("stats", {label = "Show attributes", minimum = 0, maximum = 1, step = 1, initial = 0}))

local function packageLabel(actor)
    if actor.packageName ~= "" then return actor.packageType .. " / " .. actor.packageName end
    if actor.packageType ~= "" then return actor.packageType end
    if actor.packageId ~= 0 then return string.format("Package %08X", actor.packageId) end
    return "No active package"
end

local function showActor(id, showAttributes)
    local x, y, z = actors.anchor(id)
    if x == nil then return end
    local sx, sy = overlay.project(x, y, z)
    if sx == nil then return end
    local actor = actors.inspect(id)
    if not actor then return end

    local lines = {}
    if showAttributes then
        local a = actor.attributes
        table.insert(lines, {string.format("STR %.0f   END %.0f   AGI %.0f   SPD %.0f", a.strength, a.endurance, a.agility, a.speed), ""})
        table.insert(lines, {string.format("INT %.0f   WIL %.0f   PER %.0f   LCK %.0f", a.intelligence, a.willpower, a.personality, a.luck), ""})
    end
    table.insert(lines, {packageLabel(actor), ""})
    local name = if actor.name ~= "" then actor.name else "Unnamed"
    overlay.panel(id, sx, sy, true, string.format("Lv %d  %s", actor.level, name),
        string.format("HP %.0f   MP %.0f   Fatigue %.0f", actor.health, actor.magicka, actor.fatigue), lines)
end

local maxRadius = 3.4028234663852886e38 -- largest finite float, covers all attached cells
local filter = {kind = "Actor"}
return {
    onFrame = function()
        if keys.pressed("display") then settings.toggle("active") end
        if state.active == 0 then return end
        local view = world.nearby(maxRadius, filter)
        if not view then return end
        local attributes = settings.get("stats") == 1
        for i = 1, #view do
            showActor(view:id(i), attributes)
        end
    end,
}
