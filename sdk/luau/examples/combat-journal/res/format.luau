return function(actor)
    return string.format("%s health=%.2f cell=%08X", actor.name, actor.health, actor.cellId)
end
