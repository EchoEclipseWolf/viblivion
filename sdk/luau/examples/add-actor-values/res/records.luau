-- GetActorValue and GetBaseActorValue encode dynamic tokens as file-local IDs.
return function(query)
    if query.argument == 0 and (query.functionId == 14 or query.functionId == 277)
        and query.value >= 0x800 and query.value ~= 0xffffffff then
        return { formReference = true }
    end
end
