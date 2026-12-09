// MenuQue v16b commands. All tile pointers belong to the current UI tree.
#include "OBSE/Hooks.h"
#include <unordered_map>
#include <memory>
#include "TESShared/FileIO/BSFile.h"

namespace LuauMenuQue {
namespace {
using Field = NativeMods::ScriptCommandField;
constexpr const char* package = "menuque";
enum Opcode : UInt32 {
    InsertXML = 0x25e4, InsertXMLTemplate = 0x25ec, ShowGenericMenu = 0x26b2, MousePos = 0x26be, GetFloat = 0x26c4,
    GetString = 0x26c5, HasTrait = 0x26c6, SetFloat = 0x26c8, SetString = 0x26c9,
    GetInfo = 0x26cb, GetName = 0x26cc, GetMouseImage = 0x26ce, GetVar = 0x27ca
};

bool Dispatch(UInt32 opcode, std::initializer_list<Field> fields, double& result)
{
    return NativeMods::InvokeScriptCommand(package, opcode, fields.begin(), fields.size(), result);
}

// v16b assigns 1100 + slot, and reuses the lowest vacant slot after a tile dies.
constexpr UInt32 firstTileVar = 1100;
struct TileVariables;
TileVariables* activeVariables = nullptr;

struct TileVariables {
    std::vector<Tile*> slots;
    std::unordered_map<Tile*, size_t> indices;
    size_t firstFree = 0;

    TileVariables() { activeVariables = this; }
    ~TileVariables() { activeVariables = nullptr; }

    UInt32 Store(Tile* tile)
    {
        auto found = indices.find(tile);
        if (found != indices.end()) return firstTileVar + static_cast<UInt32>(found->second);
        if (firstFree >= UINT32_MAX - firstTileVar) return 0;
        const size_t index = firstFree;
        if (index == slots.size()) slots.push_back(tile);
        else slots[index] = tile;
        indices.emplace(tile, index);
        do { ++firstFree; } while (firstFree < slots.size() && slots[firstFree]);
        return firstTileVar + static_cast<UInt32>(index);
    }

    void Remove(Tile* tile)
    {
        auto found = indices.find(tile);
        if (found == indices.end()) return;
        slots[found->second] = nullptr;
        if (found->second < firstFree) firstFree = found->second;
        indices.erase(found);
    }
};

UInt32 TileVar(Tile* tile)
{
    static TileVariables variables;
    return variables.Store(tile);
}

Tile* Root(UInt32 menu)
{
    auto* manager = InterfaceManager::Instance(false, false);
    if (!manager) return nullptr;
    if (menu == 1) return manager->GetStringRoot();
    if (menu == 2) return GetActiveTile();
    if (menu >= firstTileVar) {
        auto index = menu - firstTileVar;
        return activeVariables && index < activeVariables->slots.size() ? activeVariables->slots[index] : nullptr;
    }
    auto* open = GetMenuByType(menu);
    return open ? open->GetMenuTile() : nullptr;
}

Tile* Child(Tile* parent, std::string_view component)
{
    if (component == "...") return parent->GetParent();
    const auto hash = component.rfind('#');
    if (hash == std::string_view::npos) return Tile_GetChildByName(parent, std::string(component).c_str());
    const auto name = component.substr(0, hash);
    auto ordinal = component.substr(hash + 1);
    int index = 0;
    const auto parsed = std::from_chars(ordinal.data(), ordinal.data() + ordinal.size(), index);
    if (parsed.ec != std::errc() || parsed.ptr != ordinal.data() + ordinal.size() || index == 0) return nullptr;
    const bool forward = index > 0;
    // Tiles are prepended by the engine, so #1 (XML order) starts at the tail.
    for (auto* node = forward ? parent->xChildren.m_pkTail : parent->xChildren.m_pkHead;
         node; node = forward ? node->m_pkPrev : node->m_pkNext) {
        auto* child = node->m_element;
        if (!child) continue;
        const char* actual = child->GetName();
        if (!name.empty() && (!actual || name.size() != std::strlen(actual) || _strnicmp(actual, name.data(), name.size()))) continue;
        if (forward ? --index == 0 : ++index == 0) return child;
    }
    return nullptr;
}

Tile* Resolve(Tile* tile, std::string_view path)
{
    size_t start = path.find_first_not_of("\\/");
    while (tile && start != std::string_view::npos) {
        size_t end = path.find_first_of("\\/", start);
        tile = Child(tile, path.substr(start, end - start));
        start = end == std::string_view::npos ? end : path.find_first_not_of("\\/", end);
    }
    return tile;
}

std::string FullName(Tile* tile)
{
    std::vector<const char*> names;
    do {
        names.push_back(tile->GetName() ? tile->GetName() : "");
        if (tile->GetType() == Tile::eMenu) break;
        tile = tile->GetParent();
    } while (tile && tile->GetType() != Tile::eMenu);
    std::string path;
    for (auto it = names.rbegin(); it != names.rend(); ++it) {
        if (it != names.rbegin()) path += '\\';
        path += *it;
    }
    return path;
}

Tile* TraitTile(UInt32 menu, std::string_view path, std::string& trait)
{
    const auto slash = path.find_last_of("\\/");
    trait.assign(path.substr(slash == std::string_view::npos ? 0 : slash + 1));
    Tile* root = Root(menu);
    return slash == std::string_view::npos ? root : Resolve(root, path.substr(0, slash));
}

void TileInfo(Tile* tile, SInt32 which, const char* childName, double& result)
{
    UInt32 children = tile ? tile->xChildren.GetSize() : 0;
    if (tile && !which && childName) {
        children = 0;
        for (auto* node = tile->xChildren.m_pkHead; node; node = node->m_pkNext) {
            auto* child = node->m_element;
            if (child && child->GetName() && !_stricmp(childName, child->GetName())) ++children;
        }
    }
    UInt32 siblings = 0, parentNamedChildren = 0;
    auto* parent = tile ? tile->GetParent() : nullptr;
    if (parent && which != 0) {
        const char* name = parent->GetName();
        for (auto* node = parent->xChildren.m_pkTail; node; node = node->m_pkPrev) {
            auto* sibling = node->m_element;
            if (!sibling) continue;
            ++siblings;
            const char* other = sibling->GetName();
            if (!_stricmp(name ? name : "", other ? other : "")) ++parentNamedChildren;
        }
    }
    Dispatch(GetInfo, {{"tileFound", double(tile != nullptr)}, {"which", double(which)}, {"children", double(children)},
             {"siblings", double(siblings)}, {"parentNamedChildren", double(parentNamedChildren)}}, result);
}

template<UInt32 op>
bool TileCommand(COMMAND_ARGS)
{
    result = 0;
    char buffer[kMaxMessageLength]{};
    UInt32 menu = 0, option = 0;
    float requested = 0;
    constexpr bool readingText = op == GetString || op == GetName;
    bool ok;
    if constexpr (op == SetFloat)
        ok = ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 24, &menu, &requested, &option);
    else if constexpr (op == GetString || op == GetFloat || op == HasTrait || op == GetVar)
        ok = ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 22, &menu);
    else
        ok = ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 23, &menu, &option);
    std::string text;
    if (ok && NativeMods::HasScriptCommands(package)) {
        std::string_view path(buffer);
        if constexpr (op == GetInfo || op == GetName || op == GetVar) {
            const char* filter = nullptr;
            if constexpr (op == GetInfo) {
                const auto split = path.find(IsConsoleMode() ? '@' : '|');
                if (split != path.npos) { filter = buffer + split + 1; path = path.substr(0, split); }
            }
            Tile* tile = Resolve(Root(menu), path);
            if constexpr (op == GetInfo) TileInfo(tile, static_cast<SInt32>(option), filter, result);
            else {
                double accepted = 0;
                if (tile && Dispatch(op, {{"tileFound", 1.0}}, accepted) && accepted == 1) {
                    if constexpr (op == GetVar) result = TileVar(tile);
                    else text = option ? FullName(tile) : (tile->GetName() ? tile->GetName() : "");
                }
            }
        } else {
            const char* newText = nullptr;
            if constexpr (op == SetString) {
                const auto split = path.find(IsConsoleMode() ? '@' : '|');
                if (split == std::string_view::npos) return true;
                newText = buffer + split + 1;
                path = path.substr(0, split);
            }
            std::string trait;
            Tile* tile = TraitTile(menu, path, trait);
            SInt32 id = tile && !trait.empty() ? Tile::TextToTrait(trait.c_str()) : 0;
            // Engine trait IDs start at 4001. Lower IDs are XML operators or tile types.
            const bool custom = trait.size() > 1 && trait.front() == '_' && Tile::xTextTableUser.GetSize() < 10000;
            const bool valid = id >= Tile::eFirstTrait || (!id && custom);
            auto* existing = tile && id >= Tile::eFirstTrait ? tile->GetValue(id) : nullptr;
            bool numeric = existing && TileValue_IsNum(existing);
            double reply = 0;
            if (Dispatch(op, {{"tileFound", double(tile != nullptr)}, {"traitFound", double(existing != nullptr)},
                              {"numeric", double(numeric)}, {"canCreate", double(option != 0)},
                              {"traitValid", double(valid)}, {"value", numeric ? double(existing->GetFloat()) : 0.0},
                              {"requested", double(requested)}}, reply)) {
                if constexpr (op == GetFloat || op == HasTrait) result = reply;
                if constexpr (op == GetString) {
                    if (reply == 1 && existing && !numeric && existing->xString.m_data) text = existing->xString.m_data;
                }
                if constexpr (op == SetString || op == SetFloat) {
                    if (reply == 1 && tile && valid && (existing || option) && std::isfinite(requested)) {
                        if (!id) id = Tile::AddNewTrait(trait.c_str(), -1);
                        if (auto* target = tile->GetOrCreateValue(id)) {
                            if constexpr (op == SetFloat) target->Set(requested);
                            else target->Set(newText);
                            result = 1;
                        }
                    }
                }
            }
        }
    }
    if constexpr (readingText) AssignToStringVar(PASS_COMMAND_ARGS, text.c_str());
    return true;
}

bool MousePosition(COMMAND_ARGS)
{
    result = -1;
    char axis = 0;
    UInt32 mode = 1;
    if (!ExtractArgs(PASS_EXTRACT_ARGS, &axis, &mode) || (axis != 'X' && axis != 'Y')) return true;
    auto* manager = InterfaceManager::Instance(false, false);
    if (!manager || !manager->IsInMenuMode()) return true;
    auto* cursor = manager->GetCursor();
    auto* model = cursor ? cursor->GetModel() : nullptr;
    if (!model) return true;
    const auto& translation = model->GetTranslate();
    const bool x = axis == 'X';
    const float canvas = x ? InterfaceManager::GetScreenWidth() : InterfaceManager::GetScreenHeight();
    const float pixels = x ? InterfaceManager::GetRealScreenWidth() : InterfaceManager::GetRealScreenHeight();
    const double position = canvas * 0.5 + (x ? translation.x + 2.0 : 1.0 - translation.z);
    Dispatch(MousePos, {{"position", position}, {"canvas", double(canvas)}, {"pixels", double(pixels)}, {"mode", double(mode)}}, result);
    return true;
}

bool MouseImage(COMMAND_ARGS)
{
    auto* manager = InterfaceManager::Instance(false, false);
    Tile* cursor = manager ? manager->GetCursor() : nullptr;
    double accepted = 0;
    const char* image = nullptr;
    if (cursor && Dispatch(GetMouseImage, {{"tileFound", 1.0}}, accepted) && accepted == 1)
        Tile_GetStringValue(cursor, Tile::eFilename, &image);
    AssignToStringVar(PASS_COMMAND_ARGS, image ? image : "");
    return true;
}

bool Generic(COMMAND_ARGS)
{
    result = 0;
    char filename[0x8000]{};
    SInt32 closing = 0;
    if (!ExtractArgs(PASS_EXTRACT_ARGS, filename, &closing) || !NativeMods::HasScriptCommands(package)) return true;
    std::string name(filename);
    std::replace(name.begin(), name.end(), '/', '\\');
    // This command addresses XML under Data/Menus/Generic, including archived assets.
    if (name.size() < 5 || name.size() + sizeof("Data\\Menus\\Generic\\") >= 260 ||
        name.front() == '\\' || name.find(':') != name.npos ||
        ("\\" + name + "\\").find("\\..\\") != name.npos || _stricmp(name.c_str() + name.size() - 4, ".xml")) return true;
    auto* manager = InterfaceManager::Instance(false, false);
    bool available = manager && manager->GetMenusRoot() &&
        FileFinder::Locate(("Data\\Menus\\Generic\\" + name).c_str(), nullptr, FileFinder::SKIP_NONE, 4) != FileFinder::NOTFOUND;
    double accepted = 0;
    if (Dispatch(ShowGenericMenu, {{"canOpen", double(available)}, {"path", name.c_str()}, {"closingID", double(closing)}}, accepted) &&
        available && accepted == 1 && GenericMenu::ShowScriptMenu(name.c_str(), closing)) result = 1;
    return true;
}

bool InsertMarkup(COMMAND_ARGS)
{
    result = 0;
    char buffer[kMaxMessageLength]{};
    UInt32 menuID = 0, keepRoot = 0;
    // v16b reads the menu ID and one optional flag from its three trailing descriptors.
    if (!ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 23, &menuID, &keepRoot))
        return true;
    const char separator = IsConsoleMode() && !std::strchr(buffer, '|') ? '@' : '|';
    char* component = std::strchr(buffer, separator);
    if (component) *component++ = 0;
    auto* target = Resolve(Root(menuID), component ? component : "");
    if (!target || !*buffer) return true;

    std::string source(buffer);
    std::string markup;
    if (source.size() >= 4 && !_stricmp(source.c_str() + source.size() - 4, ".xml")) {
        std::replace(source.begin(), source.end(), '/', '\\');
        if (source.front() == '\\' || source.find(':') != source.npos ||
            ("\\" + source + "\\").find("\\..\\") != source.npos) return true;
        source.insert(0, "Data\\Menus\\Prefabs\\");
        if (source.size() >= 260) return true;
        std::unique_ptr<BSFile> file(FileFinder::GetBSFile(source.c_str(), NiFile::READ_ONLY, 0x2800, 4));
        if (!file || !*file) return true;
        UInt32 size = file->GetSize();
        if (!size || size > 0x100000) return true;
        markup.resize(size);
        unsigned int byteSize = 1;
        if (file->BinaryRead(markup.data(), size, &byteSize, 1) != size) return true;
    } else {
        markup = std::move(source);
        source = "MenuQue.xml";
    }
    double accepted = 0;
    if (!Dispatch(InsertXML, {{"tileFound", 1.0}, {"hasXML", double(!markup.empty())}}, accepted) || accepted != 1) return true;
    // A temporary first element lets the native parser apply subsequent top-level
    // traits to the target and create all remaining elements as its children.
    if (!keepRoot) markup.insert(0, "<rect name=\"_MenuQue_Dummy\"></rect>\n");
    if (auto* first = target->ReadXMLText(source.c_str(), markup.c_str())) {
        if (!keepRoot) delete first;
        target->UpdateChildren(false);
        result = 1;
    }
    return true;
}

bool InsertTemplate(COMMAND_ARGS)
{
    result = 0;
    char buffer[kMaxMessageLength]{};
    UInt32 menuID = 0;
    // v16b reads only the menu after the format arguments. Its two extra descriptors are unused.
    if (!ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 22, &menuID) ||
        !NativeMods::HasScriptCommands(package)) return true;
    // LINK uses component|template|name. The published example also accepts template|component|name.
    char separator = IsConsoleMode() && !std::strchr(buffer, '|') ? '@' : '|';
    char* second = std::strchr(buffer, separator);
    if (!second) return true;
    *second++ = 0;
    char* name = std::strchr(second, separator);
    if (name) *name++ = 0;
    Tile* root = Root(menuID);
    Menu* menu = root ? root->GetMenu() : nullptr;
    if (!menu) return true;
    const char* component = buffer;
    const char* templ = second;
    if (!menu->FindTemplate(templ)) std::swap(component, templ);
    Tile* parent = Resolve(root, component);
    bool found = menu->FindTemplate(templ) != nullptr;
    double accepted = 0;
    if (Dispatch(InsertXMLTemplate, {{"tileFound", double(parent != nullptr)}, {"templateFound", double(found)}}, accepted) &&
        accepted == 1 && parent && found) {
        if (Tile* added = menu->RenderTemplate(parent, templ, nullptr)) {
            if (name && *name) added->SetName(name);
            added->UpdateChildren(false);
            result = TileVar(added);
        }
    }
    return true;
}

ParamInfo getTile[] = {FORMAT_STRING_PARAMS, {"menuType", kParamType_Integer, 0}};
ParamInfo getInfo[] = {FORMAT_STRING_PARAMS, {"menuType", kParamType_Integer, 0}, {"whichInfo", kParamType_Integer, 0}};
ParamInfo setNumber[] = {FORMAT_STRING_PARAMS, {"menuType", kParamType_Integer, 0}, {"newFloat", kParamType_Float, 1}, {"canCreateNew", kParamType_Integer, 1}};
ParamInfo setText[] = {FORMAT_STRING_PARAMS, {"menuType", kParamType_Integer, 0}, {"canCreateNew", kParamType_Integer, 1}};
ParamInfo mouseAxis[] = {{"axis", kParamType_Axis, 0}, {"int", kParamType_Integer, 1}};
ParamInfo genericMenu[] = {{"filePath", kParamType_String, 0}, {"closingID", kParamType_Integer, 1}};
ParamInfo insert[] = {FORMAT_STRING_PARAMS, {"int", kParamType_Integer, 0}, {"int", kParamType_Integer, 1}, {"int", kParamType_Integer, 1}};

CommandInfo ui[] = {
    {"InsertXML", "mqInsertXML", InsertXML, "", 0, NUM_PARAMS(insert), insert, InsertMarkup},
    {"InsertXMLTemplate", "", InsertXMLTemplate, "", 0, NUM_PARAMS(insert), insert, InsertTemplate},
    {"ShowGenericMenu", "", ShowGenericMenu, "", 0, NUM_PARAMS(genericMenu), genericMenu, Generic},
    {"GetMousePos", "", MousePos, "", 0, NUM_PARAMS(mouseAxis), mouseAxis, MousePosition},
    {"tile_GetFloat", "", GetFloat, "", 0, NUM_PARAMS(getTile), getTile, TileCommand<GetFloat>},
    {"tile_GetString", "", GetString, "", 0, NUM_PARAMS(getTile), getTile, TileCommand<GetString>},
    {"tile_HasTrait", "", HasTrait, "", 0, NUM_PARAMS(getTile), getTile, TileCommand<HasTrait>},
    {"tile_SetFloat", "", SetFloat, "", 0, NUM_PARAMS(setNumber), setNumber, TileCommand<SetFloat>},
    {"tile_SetString", "", SetString, "", 0, NUM_PARAMS(setText), setText, TileCommand<SetString>},
    {"tile_GetInfo", "", GetInfo, "", 0, NUM_PARAMS(getInfo), getInfo, TileCommand<GetInfo>},
    {"tile_GetName", "", GetName, "", 0, NUM_PARAMS(getInfo), getInfo, TileCommand<GetName>},
    {"GetMouseImage", "", GetMouseImage, "", 0, 0, nullptr, MouseImage},
    {"tile_GetVar", "", GetVar, "", 0, NUM_PARAMS(getTile), getTile, TileCommand<GetVar>}
};

#include "OBSE/LuauMenuQueTraits.inl"
}

void Describe(PortableCommands& commands)
{
    for (auto& cmd : ui) {
        bool text = cmd.opcode == GetString || cmd.opcode == GetName || cmd.opcode == GetMouseImage;
        commands.push_back({&cmd, text ? kRetnType_String : kRetnType_Default});
    }
    DescribeFade(commands);
    LuauMenuQueQuest::Describe(commands);
    LuauMenuQueEvents::Describe(commands);
}

void ResetWorld()
{
    if (activeVariables) {
        activeVariables->slots.clear();
        activeVariables->indices.clear();
        activeVariables->firstFree = 0;
    }
    LuauMenuQueEvents::ClearPending();
}

void Reset()
{
    ResetWorld();
    LuauMenuQueEvents::Reset();
}
}

void OBSEHooks::MenuTileDestroyed(Tile* tile)
{
    if (LuauMenuQue::activeVariables) LuauMenuQue::activeVariables->Remove(tile);
}
