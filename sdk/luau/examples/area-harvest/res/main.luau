local actions = require("viblivion.actions")
local host = require("viblivion.host")
local world = require("viblivion.world")
local settings = require("viblivion.settings")
local page = require("viblivion.mod-page")

local options = {}
assert(settings.add("distance", {
    label = "Distance between plants (units)",
    minimum = 50, maximum = 1000, step = 25, initial = 150,
}))
assert(settings.bind("distance", options))
assert(page.slider("distance"))

local batch
local messages = {}
local function enqueue(id, baseId)
    if not batch then
        batch = {
            distance = options.distance, queue = {}, seen = {}, next = 1,
            totals = {}, order = {},
            successShader = host.lookupForm("Oblivion.esm", 0x0C793E), -- effectSilence, green
            failureShader = host.lookupForm("Oblivion.esm", 0x08B95F), -- effectDrain, red (visual only)
        }
    end
    local plant = batch.seen[id]
    if not plant then
        plant = {id = id, baseId = baseId}
        batch.seen[id] = plant
        table.insert(batch.queue, plant)
    end
    return plant
end

-- The default action posts its notice before it returns. Keep the source
-- reference so a different plant's result can never light this one.
actions.on("OnMessage", function(e)
    if not e.isNotice or e.sourceId == 0 then return end
    if e.setting ~= "sFloraSuccessMessage" and e.setting ~= "sFloraFailureMessage" then return end
    messages[e.sourceId] = e
    return {cancel = true}
end)

actions.on("AfterActivate", function(e)
    if e.selfIsPlayer and e.recordType == "FLOR" then
        local plant = enqueue(e.targetId, e.itemId)
        plant.activated = true
        plant.message = messages[e.targetId]
        messages[e.targetId] = nil
    end
end)

local function record(plant)
    local message = plant.message
    if not message then return end
    plant.message = nil
    local failed = message.setting == "sFloraFailureMessage"
    local shader = if failed then batch.failureShader else batch.successShader
    if shader then world.playShader(plant.id, shader.id, 3) end
    if failed then
        if not message.cancel then batch.failure = message.text end
        return
    end
    if message.cancel then return end
    local total = batch.totals[message.itemId]
    if not total then
        total = {count = 0, name = message.argument, text = message.text}
        batch.totals[message.itemId] = total
        table.insert(batch.order, total)
    end
    total.count += 1
end

local function summarize()
    if #batch.order == 0 and batch.failure then world.notify(string.sub(batch.failure, 1, 2048), 5) end
    for _, total in batch.order do
        local text = total.text
        if total.count > 1 then
            -- Keep the game's localized wording. Item names may contain pattern characters.
            local at = total.name and string.find(text, total.name, 1, true)
            if at then
                text = string.sub(text, 1, at - 1) .. total.count .. " " .. string.sub(text, at)
            else
                text ..= " (x" .. total.count .. ")"
            end
        end
        if #text > 2048 then text = total.count .. " " .. string.sub(total.name or text, 1, 2032) end
        world.notify(text, 5)
    end
end

local function harvest()
    if not batch then return end
    -- Bound work per frame, not the field size. Mark on enqueue so loops
    -- and overlapping searches cannot activate a reference twice.
    for _ = 1, 32 do
        local plant = batch.queue[batch.next]
        if not plant then break end
        batch.next += 1
        if not plant.activated then world.activate(plant.id, plant.baseId) end
        -- AfterActivate fires even on a failed production roll. An unavailable
        -- or already depleted reference never reaches the default action.
        if not plant.activated then continue end
        record(plant)
        local nearby = world.nearby(batch.distance, {centerId = plant.id, type = "FLOR"})
        if not nearby then continue end
        for i = 1, #nearby do
            local id, baseId = nearby:get(i)
            if not batch.seen[id] then enqueue(id, baseId) end
        end
    end
    if batch.next > #batch.queue then
        summarize()
        batch = nil
    end
end

return {
    onFrame = harvest,
    onEvent = function(e)
        if e.kind == "gameLoaded" or e.kind == "newGame" then
            batch = nil
            table.clear(messages)
        end
    end,
}
