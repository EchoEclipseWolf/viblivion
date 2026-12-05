local host = require("viblivion.host")
local navigation = require("viblivion.navigation")
local draw = require("viblivion.world-draw")
local settings = require("viblivion.settings")
local keys = require("viblivion.shortcuts")

local vec = vector.create
local offset = vec(0, 0, 5)
local ring = {vec(-1, 1, 0), vec(1, 1, 0), vec(1, -1, 0), vec(-1, -1, 0)}
local height = vec(0, 0, math.sqrt(2))

local function marker(center, size, color, wire)
    local top, bottom = center + height * size, center - height * size
    for i = 1, 4 do
        local a = center + ring[i] * size
        local b = center + ring[i % 4 + 1] * size
        if wire then
            draw.line(a, b, color)
            draw.line(a, top, color)
            draw.line(a, bottom, color)
        else
            draw.triangle(top, b, a, color)
            draw.triangle(a, b, bottom, color)
        end
    end
end

local function referenceBox(center)
    local half = 32.5
    local dz = vec(0, 0, half)
    for i = 1, 4 do
        local a = center + ring[i] * half
        local b = center + ring[i % 4 + 1] * half
        draw.line(a + dz, b + dz, 0xff00ff)
        draw.line(a - dz, b - dz, 0xff00ff)
        draw.line(a - dz, a + dz, 0xff00ff)
    end
end

local pageSize = 256
local function drawCell(cellId, first)
    local graph = navigation.read(cellId, first, pageSize)
    if not graph then return end
    for _, node in graph.points do
        marker(node.position + offset, 30, if node.preferred then 0x0000ff else 0xff0000, node.disabled)
    end
    local localEdges = {}
    for _, edge in graph.edges do
        if edge.toCell == cellId then
            local key = math.min(edge.from, edge.to) * 65536 + math.max(edge.from, edge.to)
            if localEdges[key] then continue end
            localEdges[key] = true
        end
        draw.line(graph.points[edge.from].position + offset, edge.position + offset, 0xffff00)
    end
    local marked = {}
    for _, ref in graph.references do
        local node = graph.points[ref.point]
        if not marked[ref.id] then
            marker(ref.position, 10, 0xff00ff, false)
            marked[ref.id] = true
        end
        draw.line(ref.position, node.position, 0xff00ff)
        referenceBox(node.position)
    end
end

assert(keys.add("display", "Show or hide path grid", 0x41)) -- F7
local state = {}
assert(settings.add("active", {label = "Show", minimum = 0, maximum = 1, step = 1, initial = if host.config("defaults", "show") == "1" then 1 else 0}))
assert(settings.bind("active", state))
return {
    onFrame = function()
        if keys.pressed("display") then settings.toggle("active") end
        if state.active == 0 then return end
        local buildsLeft = 6
        for _, cell in navigation.cells() do
            for first = 1, cell.pointSlots, pageSize do
                local key = cell.id * 65536 + first - 1
                if draw.group(key, cell.revision) or buildsLeft == 0 then continue end
                buildsLeft -= 1
                draw.group(key, cell.revision, function() drawCell(cell.id, first) end)
            end
        end
    end,
}
