local nav = require("viblivion.navigation")
local edit = require("viblivion.navigation-edit")
local keys = require("viblivion.shortcuts")
local actors = require("viblivion.actors")
local details = require("viblivion.actor-details")
local host = require("viblivion.host")

assert(keys.add("edit", "Cut or restore one path edge", 0x42)) -- F8
local removed

return {
    onEvent = function(event)
        if event.kind == "gameLoaded" or event.kind == "newGame" then removed = nil end
    end,
    onFrame = function()
        if not keys.pressed("edit") then return end
        if removed then
            local graph = nav.read(removed.cell)
            if not graph or not graph.points[removed.a] or not graph.points[removed.b] then
                host.log("Return to the edited cell to restore its connection")
                return
            end
            if graph.points[removed.a].position ~= removed.start or graph.points[removed.b].position ~= removed.finish then
                host.log("The original endpoints have changed")
                removed = nil
                return
            end
            if edit.setEdge(removed.cell, removed.a, removed.cell, removed.b, true) then
                host.log("Restored path edge")
            end
            removed = nil
            return
        end
        local player = actors.read(0x14)
        local graph = player and nav.read(player.cellId)
        if not graph then return end
        local x, y, z = details.anchor(0x14)
        local eye = if x then vector.create(x, y, z) else nil
        local nearest, bestDistance = nil, math.huge
        for _, edge in graph.edges do
            if edge.toCell ~= player.cellId then continue end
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
            removed = {cell = player.cellId, a = nearest.from, b = nearest.to,
                       start = graph.points[nearest.from].position, finish = nearest.position}
            host.log("Cut path edge")
        end
    end,
}
