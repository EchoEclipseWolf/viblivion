// Included in the MenuQue adapter's anonymous namespace.
bool FadeFloat(COMMAND_ARGS)
{
    result = 0;
    char path[kMaxMessageLength]{};
    UInt32 menu = 0, flags = 0;
    float start = 0, end = 0, duration = 0;
    constexpr UInt32 paramCount = SIZEOF_FMT_STRING_PARAMS + 5;
    if (!ExtractFormatStringArgs(0, path, paramInfo, arg1, opcodeOffset, scriptObj, eventList,
                                 paramCount, &menu, &start, &end, &duration, &flags))
        return true;
    std::string trait;
    Tile* tile = TraitTile(menu, path, trait);
    auto id = tile && !trait.empty() ? Tile::TextToTrait(trait.c_str()) : 0;
    auto* value = tile && id >= Tile::eFirstTrait ? tile->GetValue(id) : nullptr;
    double action = 0;
    if (!Dispatch(0x26ca, {{"traitFound", double(value != nullptr)}, {"numeric", double(value && TileValue_IsNum(value))},
                           {"duration", double(duration)}, {"flags", double(flags)}}, action))
        return true;
    if (!value || !TileValue_IsNum(value)) return true;
    if ((action != 1 && action != 2 && action != 3) || flags || !std::isfinite(start) || !std::isfinite(end)) {
        result = -1;
        return true;
    }
    auto* active = tile->FindFadeControl(id);
    if (action == 2 || action == 3) {
        if (active) {
            InterfaceManager::ClearTimer(active);
            active->Terminate();
        }
        if (action == 2) {
            result = active ? 1 : -1;
            return true;
        }
        // A negative duration in v16b forces the engine to start a fresh fade.
        // AddFadeControl otherwise skips a trait that already equals its end.
        value->fValue = end - 1.0f;
    }
    tile->AddFadeControl(id, start, end, std::fabs(duration));
    result = tile->FindFadeControl(id) ? 1 : -1;
    return true;
}

void DescribeFade(PortableCommands& commands)
{
    static ParamInfo params[] = {
        FORMAT_STRING_PARAMS,
        {"menuType", kParamType_Integer, 0}, {"startFloat", kParamType_Float, 0},
        {"endFloat", kParamType_Float, 0}, {"speedFloat", kParamType_Float, 0},
        {"fadeFlags", kParamType_Integer, 1}
    };
    static CommandInfo command = {
        "tile_FadeFloat", "", 0x26ca, "animate a numeric UI trait", 0, NUM_PARAMS(params), params,
        HANDLER(FadeFloat), Cmd_Default_Parse, nullptr, 0
    };
    commands.push_back({&command});
}
