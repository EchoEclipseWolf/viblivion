local nav = require("viblivion.navigation")
local edit = require("viblivion.navigation-edit")
local keys = require("viblivion.shortcuts")
local actors = require("viblivion.actors")
local details = require("viblivion.actor-details")
local host = require("viblivion.host")

assert(keys.add("edit", "Cut or restore one path edge", 0x42)) -- F8
local removed

local function gridId(cell)
    for _, entry in nav.cells() do
        if entry.id == cell then return entry.gridId end
    end
    return nil
end

local function restoreEdge()
    if not removed then return true end
    local id = gridId(removed.cell)
    if not id then return false end
    local graph = nav.read(removed.cell)
    if not graph then return false end
    local a, b = graph.points[removed.a], graph.points[removed.b]
    if id ~= removed.grid or not a or not b or a.position ~= removed.start or b.position ~= removed.finish then
        host.log("The original endpoints have changed; leaving the replacement grid alone")
    else
        local forward, reverse = false, false
        for _, edge in graph.edges do
            if edge.toCell ~= removed.cell then continue end
            if edge.from == removed.a and edge.to == removed.b then forward = true end
            if edge.from == removed.b and edge.to == removed.a then reverse = true end
        end
        if forward and reverse then
            removed = nil
            return true
        end
        if not edit.setEdge(removed.cell, removed.a, removed.cell, removed.b, true) then return false end
        host.log("Restored path edge")
    end
    removed = nil
    return true
end

return {
    onDisable = function(worldChanged)
        if worldChanged then removed = nil end
        return restoreEdge()
    end,
    onEvent = function(event)
        if event.kind == "gameLoaded" or event.kind == "newGame" then removed = nil end
    end,
    onFrame = function()
        if not keys.pressed("edit") then return end
        if removed then
            if not restoreEdge() then host.log("Return to the edited cell to restore its connection") end
            return
        end
        local player = actors.read(0x14)
        local graph = player and nav.read(player.cellId)
        if not graph then return end
        local x, y, z = details.anchor(0x14)
        local eye = if x then vector.create(x, y, z) else nil
        -- setEdge edits both directions. Only cut links it can restore exactly.
        local links = {}
        for _, edge in graph.edges do
            if edge.toCell == player.cellId then links[edge.from * 65536 + edge.to] = true end
        end
        local nearest, bestDistance = nil, math.huge
        for _, edge in graph.edges do
            if edge.toCell ~= player.cellId or not links[edge.to * 65536 + edge.from] then continue end
            if not eye then nearest = edge break end
            local start = graph.points[edge.from].position
            local delta = edge.position - start
            local lengthSquared = vector.dot(delta, delta)
            local t = if lengthSquared > 0 then math.clamp(vector.dot(eye - start, delta) / lengthSquared, 0, 1) else 0
            local gap = eye - (start + delta * t)
            local distance = vector.dot(gap, gap)
            if distance < bestDistance then
                nearest, bestDistance = edge, distance
            end
        end
        if nearest and edit.setEdge(player.cellId, nearest.from, player.cellId, nearest.to, false) then
            removed = {cell = player.cellId, grid = gridId(player.cellId), a = nearest.from, b = nearest.to,
                       start = graph.points[nearest.from].position, finish = nearest.position}
            host.log("Cut path edge")
        end
    end,
}
