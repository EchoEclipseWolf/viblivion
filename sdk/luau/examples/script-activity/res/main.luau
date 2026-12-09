local host = require("viblivion.host")
local activity = require("viblivion.activity")
local menu = require("viblivion.mod-page")
local overlay = require("viblivion.overlay")
local settings = require("viblivion.settings")
local keys = require("viblivion.shortcuts")

local f10 = 0x44
assert(keys.add("display", "Show or hide profiler", f10))
assert(keys.add("sort", "Change ranking", 512 + f10)) -- Ctrl+F10
assert(keys.add("page", "Next page", 256 + f10)) -- Shift+F10
local state = {}
assert(settings.add("active", {
    label = "Show", minimum = 0, maximum = 1, step = 1, initial = if host.config("defaults", "show") == "1" then 1 else 0,
}))
assert(settings.bind("active", state))
assert(settings.add("native", {label = "Include C++ mod callbacks", minimum = 0, maximum = 1, step = 1, initial = 0}))
assert(menu.option("active"))
assert(menu.option("native"))
assert(menu.button("change-ranking", "Switch ranking"))
assert(menu.button("advance-page", "Next results page"))

local pageSize = 10
local page = 1
local metric = "selfNs"
local ranked, lines = {}, {}
local previousSample, previousNative, caption

local function rank(sample, includeNative)
    table.clear(ranked)
    for _, row in sample.rows do
        if includeNative or row.kind ~= 2 then table.insert(ranked, row) end
    end
    table.sort(ranked, function(a, b)
        if a[metric] ~= b[metric] then return a[metric] > b[metric] end
        if a.name ~= b.name then return a.name < b.name end
        return a.formId < b.formId
    end)
end

local function populate(seconds)
    table.clear(lines)
    if #ranked == 0 then
        page = 1
        caption = if seconds == 0 then "Sampling first second..." else "No calls in this window"
        return
    end
    if (page - 1) * pageSize >= #ranked then page = 1 end
    local first = (page - 1) * pageSize + 1
    local last = math.min(first + pageSize - 1, #ranked)
    local byCalls = metric == "calls"
    caption = string.format("%s   /   %d-%d of %d", if byCalls then "Calls per second" else "Self time per second", first, last, #ranked)
    local peak = ranked[1][metric]
    for i = first, last do
        local value = ranked[i][metric]
        local rate = if byCalls then string.format("%.1f/s", value / seconds) else string.format("%.3f ms/s", value / seconds / 1e6)
        table.insert(lines, {ranked[i].name, rate, if peak > 0 then value / peak else 0})
    end
end

return {
    onFrame = function()
        if keys.pressed("display") then settings.toggle("active") end
        if state.active == 0 then
            previousSample = nil
            page = 1
            return
        end
        local sample = activity.sample()
        if not sample then return end
        local sort = menu.pressed("change-ranking") or keys.pressed("sort")
        local nextPage = menu.pressed("advance-page") or keys.pressed("page")
        local includeNative = settings.get("native") == 1
        if sort then metric = if metric == "calls" then "selfNs" else "calls" end
        if sort or includeNative ~= previousNative then page = 1 end
        if nextPage then page += 1 end
        if sample ~= previousSample or sort or includeNative ~= previousNative then
            rank(sample, includeNative)
            populate(sample.seconds)
            previousSample, previousNative = sample, includeNative
        elseif nextPage then
            populate(sample.seconds)
        end
        overlay.panel(1, 0.018, 0.055, false, "Script activity", caption, lines)
    end,
}
