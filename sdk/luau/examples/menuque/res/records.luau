-- Extended skill records store a file-local token in the first DATA word.
return function(record)
    for _, chunk in record.chunks do
        if chunk.tag == "DATA" and buffer.len(chunk.data) >= 4 then
            local raw = buffer.readu32(chunk.data, 0)
            if raw >= 0x800 and raw ~= 0xffffffff then
                local token = record.resolveForm(raw)
                if token ~= 0 and token ~= 0xffffffff then
                    return { skill = { key = token, aliasForm = token, nameForm = token, first = 0x60, last = 0xfe } }
                end
            end
        end
    end
    return nil
end
