local skillProgress = require("./skills")

local function mousePosition(args)
    if not args.canvas or args.canvas <= 0 or not args.position then return -1 end
    if args.mode == 2 then return args.position end
    local fraction = args.position / args.canvas
    if args.mode == 0 then return fraction end
    if args.mode == 1 and args.pixels and args.pixels > 0 then
        return fraction * args.pixels
    end
    return -1
end

local function tileInfo(args)
    if args.tileFound ~= 1 then return if args.which == 0 then -1 else 0 end
    if args.which == 0 then return args.children end
    -- v16b replaces the selected tile with its parent before scanning siblings.
    -- Existing ESPs can observe this quirk on both forward and backward scans.
    if args.which == 1 or args.which == -1 then return args.parentNamedChildren end
    return args.siblings
end

local events = { onopen = 1, onclose = 2, onclick = 3, onmouseover = 4 }

local function command(opcode, args)
    if opcode == 0x27b2 or opcode == 0x27b4 then return skillProgress(opcode, args) end
    if opcode == 0x25e4 then
        return if args.tileFound == 1 and args.hasXML == 1 then 1 else 0
    end
    if opcode == 0x25ec then
        return if args.tileFound == 1 and args.templateFound == 1 then 1 else 0
    end
    if opcode == 0x26b2 then
        if args.canOpen ~= 1 or not args.path or args.path == "" then return 0 end
        return 1
    end
    if opcode == 0x26b6 or opcode == 0x26b7 then
        return events[string.lower(args.event or "")] or 0
    end
    if opcode == 0x26b8 then
        return if args.kind and args.kind >= 1 and args.kind <= 4 then args.kind else 0
    end
    if opcode == 0x26be then return mousePosition(args) end
    if opcode == 0x26cb then return tileInfo(args) end
    if opcode == 0x26cc or opcode == 0x26ce or opcode == 0x27ca then
        -- The engine owns these strings and the tile handle's lifetime.
        return if args.tileFound == 1 then 1 else 0
    end
    if opcode == 0x26c4 then
        return if args.tileFound == 1 and args.traitFound == 1 and args.numeric == 1 then args.value else 0
    end
    if opcode == 0x26c5 then
        return if args.tileFound == 1 and args.traitFound == 1 and args.numeric == 0 then 1 else 0
    end
    if opcode == 0x26c6 then
        return if args.tileFound == 1 and args.traitFound == 1 then 1 else 0
    end
    if opcode == 0x26ca then
        if args.traitFound ~= 1 or args.numeric ~= 1 then return 0 end
        if args.flags ~= 0 or args.duration == nil then return -1 end
        if args.duration == 0 then return 2 end -- cancel the existing fade
        if args.duration < 0 then return 3 end -- restart, even at the same end value
        return 1
    end
    if opcode == 0x26c8 or opcode == 0x26c9 then
        -- A setter can change an existing trait's type. A new trait needs canCreate.
        if args.tileFound ~= 1 or args.traitValid ~= 1 then return 0 end
        return if args.traitFound == 1 or args.canCreate == 1 then 1 else 0
    end
    return nil
end

return { onScriptCommand = command }
