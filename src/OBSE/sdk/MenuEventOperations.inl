// Included by the OBSE runtime with the native UI and script interfaces.
namespace MenuEventOperations {
namespace {
enum Kind : UInt32 { Open = 1, Close = 2, Click = 3, Mouseover = 4 };
struct Handler {
    Kind kind;
    UInt32 menu;
    UInt32 tileFilter;
    UInt32 formId;
    bool fullPath;
    UInt64 serial;
    std::string owner, signature;
};
struct Invocation {
    Handler handler;
    TileContext tile;
    UInt32 formID;
};
std::vector<Handler> handlers;
std::vector<Invocation> pending;
UInt64 nextSerial = 0;
UInt64 worldGeneration = 0;
const Invocation* current = nullptr;

bool MatchesSignature(Script* script, const std::string& signature)
{
    if (!script || !PluginAPI::IsUserFunction(script) || signature.size() > 3) return false;
    UInt8 types[256];
    if (UserFunctionManager::GetFunctionParamTypes(script, types) != signature.size()) return false;
    for (size_t i = 0; i < signature.size(); ++i) {
        switch (signature[i]) {
        case 'm': case 'i': if (types[i] != Script::eVarType_Integer) return false; break;
        case 's': if (types[i] != Script::eVarType_String) return false; break;
        default: return false;
        }
    }
    return true;
}

void Capture(Kind kind, UInt32 menu, Tile* tile, SInt32 id)
{
    for (const Handler& h : handlers) {
        if (h.kind != kind || h.menu != menu || (h.tileFilter && h.tileFilter != UInt32(id))) continue;
        const char* name = tile ? tile->GetName() : nullptr;
        pending.push_back({h, {name ? name : "", tile ? Tile_GetQualifiedName(tile) : "", id},
            kind == Open || kind == Close ? MenuSourceID(menu) : 0});
    }
}
}

void Notify(OperationEvent event)
{
    if (event == OperationEvent::Frame) DispatchPending();
    if (event == OperationEvent::WorldReset) ClearPending();
}

void Invoke(NativeMods::GameCall& c)
{
    if (c.name == "ui.event") { c.add(current ? UInt32(current->handler.kind) : 0); return; }
    const auto kind = Kind(c.id(0));
    const auto formId = c.id(1), menu = c.id(2), filter = c.id(3);
    if (kind < Open || kind > Mouseover || !menu || menu > 0xffff || !formId) return;
    bool remove = c.name == "ui.event.remove";
    auto matches = [&](const Handler& h) {
        return h.owner == c.owner && h.kind == kind && h.menu == menu && h.formId == formId &&
            (h.tileFilter == filter || (remove && !filter));
    };
    if (remove) c.add(std::erase_if(handlers, matches) != 0);
    else if (c.name == "ui.event.add" && !std::any_of(handlers.begin(), handlers.end(), matches) &&
             MatchesSignature(dynamic_cast<Script*>(LookupFormByID(formId)), c.text(5))) {
        handlers.push_back({kind, menu, filter, formId, c.id(4) != 0, ++nextSerial, c.owner, c.text(5)});
        c.add(1);
    }
}

const TileContext* CurrentTile()
{
    return current && (current->handler.kind == Click || current->handler.kind == Mouseover) ? &current->tile : nullptr;
}

bool CurrentMenuSource(UInt32 menu, UInt32& formID)
{
    if (!current || (current->handler.kind != Open && current->handler.kind != Close) ||
        (menu != UINT32_MAX && menu != current->handler.menu)) return false;
    formID = current->formID;
    return true;
}

void DispatchPending()
{
    if (current || pending.empty()) return;
    // A handler can replace the menu, remove another handler, or generate a click.
    // Run after input has released its tile references, using copied arguments.
    std::vector<Invocation> work;
    work.swap(pending);
    const UInt64 generation = worldGeneration;
    for (const auto& call : work) {
        if (generation != worldGeneration) break;
        const Handler& h = call.handler;
        if (std::none_of(handlers.begin(), handlers.end(), [&](const Handler& live) { return h.serial == live.serial; })) continue;
        auto* script = dynamic_cast<Script*>(LookupFormByID(h.formId));
        if (!MatchesSignature(script, h.signature) || !NativeMods::IsCommandProviderActive(h.owner.c_str())) continue;
        current = &call;
        OBSEArrayVarInterface::Element ignored;
        const auto& text = h.fullPath ? call.tile.path : call.tile.name;
        void* args[3]{};
        for (size_t i = 0; i < h.signature.size(); ++i) {
            if (h.signature[i] == 'm') args[i] = reinterpret_cast<void*>(uintptr_t(h.menu));
            if (h.signature[i] == 'i') args[i] = reinterpret_cast<void*>(intptr_t(call.tile.id));
            if (h.signature[i] == 's') args[i] = const_cast<char*>(text.c_str());
        }
        PluginAPI::CallFunctionScript(script, nullptr, nullptr, &ignored, UInt8(h.signature.size()), args[0], args[1], args[2]);
        current = nullptr;
    }
}

void ClearPending()
{
    ++worldGeneration;
    pending.clear();
    current = nullptr;
}

void Reset()
{
    handlers.clear();
    ClearPending();
}
}

void OBSEHooks::MenuTileClick(UInt32 menu, Tile* tile, SInt32 id)
{
    MenuEventOperations::Capture(MenuEventOperations::Click, menu, tile, id);
}

void OBSEHooks::MenuTileMouseover(UInt32 menu, Tile* tile, SInt32 id)
{
    MenuEventOperations::Capture(MenuEventOperations::Mouseover, menu, tile, id);
}

void OBSEHooks::MenuVisibilityChanged(UInt32 menu, bool open)
{
    MenuEventOperations::Capture(open ? MenuEventOperations::Open : MenuEventOperations::Close, menu, nullptr, 0);
}
