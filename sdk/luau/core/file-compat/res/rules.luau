-- Optional compatibility rules run before the main game scripts.
local aliases = { ["oblivion.esm"] = "OblivionSE.esm", ["oblivionse.esm"] = "Oblivion.esm" }

return function(query)
    local name = string.lower(query.name)
    if query.event == "alias" and aliases[name] then
        return { alias = aliases[name] }
    elseif query.event == "asset" and name == "mergedlod.esm" then
        local hex = string.match(query.description, "load order position (%x%x) ")
        local slot = if hex then tonumber(hex, 16) else nil
        if slot and slot > 0 and slot < 255 then
            return { assetSlot = slot }
        end
    elseif query.event == "model" and name == "mergedlod.esm" and query.count == 1 then
        local expected = string.format("MergedLOD\\%s_%d_%d.nif", query.world, query.cellX, query.cellY)
        local centered = math.abs(query.x - (query.cellX + 0.5) * 4096) <= 1
            and math.abs(query.y - (query.cellY + 0.5) * 4096) <= 1
        return { acceptModel = centered and math.isfinite(query.z) and string.lower(expected) == string.lower(query.model)
            and query.rx == 0 and query.ry == 0 and query.rz == 0 and math.floor(query.scale) == 100 }
    elseif query.event == "compiler" and name == "cse" then
        return { compilerErrors = true, compilerWarnings = bit32.rshift(query.value, 24) >= 11 }
    end
end
