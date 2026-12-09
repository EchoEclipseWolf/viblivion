// Included by the OBSE runtime with the native UI and script interfaces.
namespace LuauMenuQueEvents {
namespace {
enum Kind : UInt32 { Click = 3, Mouseover = 4 };
constexpr UInt32 setHandler = 0x26B6, removeHandler = 0x26B7, getType = 0x26B8;

struct Handler {
    Kind kind;
    UInt32 menu;
    UInt32 tileFilter;
    UInt32 formId;
    bool fullPath;
    UInt64 serial;
};
struct Invocation {
    Handler handler;
    TileContext tile;
};
std::vector<Handler> handlers;
std::vector<Invocation> pending;
UInt64 nextSerial = 0;
const Invocation* current = nullptr;

bool MatchesSignature(Script* script)
{
    if (!PluginAPI::IsUserFunction(script)) return false;
    UInt8 types[256]; // The UDF bytecode stores a single-byte parameter count.
    return UserFunctionManager::GetFunctionParamTypes(script, types) == 3 &&
        types[0] == Script::eVarType_Integer && types[1] == Script::eVarType_String && types[2] == Script::eVarType_Integer;
}

template<bool remove>
bool ChangeHandler(COMMAND_ARGS)
{
    result = 0;
    std::vector<char> name(0x10000); // ExtractArgsEx reads a 16-bit string length.
    TESForm* form = nullptr;
    UInt32 menu = 0, tileFilter = 0, fullPath = 1;
    if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, name.data(), &form, &menu, &tileFilter, &fullPath) ||
        !menu || menu > 0xffff || !form) return true;

    NativeMods::ScriptCommandField field{"event", name.data()};
    double code = 0;
    if (!NativeMods::InvokeScriptCommand("menuque", remove ? removeHandler : setHandler, &field, 1, code) ||
        (code != double(Click) && code != double(Mouseover))) return true;
    const auto kind = static_cast<Kind>(code);
    const UInt32 formId = form->GetFormID();
    auto matches = [&](const Handler& h) {
        return h.kind == kind && h.menu == menu && h.formId == formId &&
            (h.tileFilter == tileFilter || (remove && !tileFilter));
    };
    if constexpr (remove) {
        result = std::erase_if(handlers, matches) != 0;
    } else {
        if (std::any_of(handlers.begin(), handlers.end(), matches)) return true;
        auto* script = dynamic_cast<Script*>(form);
        if (!MatchesSignature(script)) return true;
        handlers.push_back({kind, menu, tileFilter, formId, fullPath != 0, ++nextSerial});
        result = 1;
    }
    return true;
}

bool GetType(COMMAND_ARGS)
{
    NativeMods::ScriptCommandField field{"kind", current ? double(current->handler.kind) : 0.0};
    double code = 0;
    NativeMods::InvokeScriptCommand("menuque", getType, &field, 1, code);
    AssignToStringVar(PASS_COMMAND_ARGS, code == double(Click) ? "OnClick" : code == double(Mouseover) ? "OnMouseover" : "");
    return true;
}

ParamInfo eventParams[] = {
    {"eventID", kParamType_String, 0}, {"script", kParamType_MagicItem, 0}, {"menuType", kParamType_Integer, 0},
    {"param1", kParamType_Integer, 1}, {"param2", kParamType_Integer, 1}
};
CommandInfo setCommand{"SetMenuEventHandler", "", setHandler, "", 0, 5, eventParams, ChangeHandler<false>};
CommandInfo removeCommand{"RemoveMenuEventHandler", "", removeHandler, "", 0, 5, eventParams, ChangeHandler<true>};
CommandInfo typeCommand{"GetMenuEventType", "", getType, "", 0, 0, nullptr, GetType};

void Capture(Kind kind, UInt32 menu, Tile* tile, SInt32 id)
{
    for (const Handler& h : handlers) {
        if (h.kind != kind || h.menu != menu || (h.tileFilter && h.tileFilter != UInt32(id))) continue;
        const char* name = tile ? tile->GetName() : nullptr;
        pending.push_back({h, {name ? name : "", tile ? Tile_GetQualifiedName(tile) : "", id}});
    }
}
}

const TileContext* CurrentTile()
{
    return current ? &current->tile : nullptr;
}

void Describe(PortableCommands& out)
{
    out.push_back({&setCommand});
    out.push_back({&removeCommand});
    out.push_back({&typeCommand, kRetnType_String});
}

void DispatchPending()
{
    if (current || pending.empty()) return;
    // A handler can replace the menu, remove another handler, or generate a click.
    // Run after input has released its tile references, using copied arguments.
    std::vector<Invocation> work;
    work.swap(pending);
    for (const auto& call : work) {
        const Handler& h = call.handler;
        if (std::none_of(handlers.begin(), handlers.end(), [&](const Handler& live) { return h.serial == live.serial; })) continue;
        auto* script = dynamic_cast<Script*>(LookupFormByID(h.formId));
        if (!script) continue;
        current = &call;
        const auto& argument = h.fullPath ? call.tile.path : call.tile.name;
        OBSEArrayVarInterface::Element ignored;
        PluginAPI::CallFunctionScript(script, nullptr, nullptr, &ignored, 3,
            reinterpret_cast<void*>(uintptr_t(h.menu)), static_cast<void*>(const_cast<char*>(argument.c_str())),
            reinterpret_cast<void*>(intptr_t(call.tile.id)));
        current = nullptr;
    }
}

void Reset()
{
    handlers.clear();
    pending.clear();
    current = nullptr;
}
}

void OBSEHooks::MenuTileClick(UInt32 menu, Tile* tile, SInt32 id)
{
    LuauMenuQueEvents::Capture(LuauMenuQueEvents::Click, menu, tile, id);
}

void OBSEHooks::MenuTileMouseover(UInt32 menu, Tile* tile, SInt32 id)
{
    LuauMenuQueEvents::Capture(LuauMenuQueEvents::Mouseover, menu, tile, id);
}
