// Native UI operations. All tile pointers belong to the current UI tree.
#include "OBSE/Hooks.h"
#include <unordered_map>
#include <memory>
#include "TESShared/FileIO/BSFile.h"

namespace MenuOperations {
void ResetWorld();
namespace {
// The live handle table is separate from persistent package-owned slots.
constexpr UInt32 firstTileVar = 1;
struct TileVariables;
TileVariables* activeVariables = nullptr;

struct TileVariables {
    std::vector<Tile*> slots;
    std::unordered_map<Tile*, size_t> indices;
    size_t firstFree = 0;

    Tile* Get(UInt32 handle) const
    {
        return handle && handle <= slots.size() ? slots[handle - 1] : nullptr;
    }
    UInt32 Store(Tile* tile)
    {
        if (!tile) return 0;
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

struct Registry {
    TileVariables handles;
    std::map<std::string, TileVariables> pins;
    Registry() { activeVariables = &handles; }
    ~Registry() { activeVariables = nullptr; }
};
Registry& Tiles() { static Registry registry; return registry; }

Tile* Child(Tile* parent, std::string_view name, int index)
{
    if (!index) return Tile_GetChildByName(parent, std::string(name).c_str());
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

bool XmlPath(std::string& name)
{
    std::replace(name.begin(), name.end(), '/', '\\');
    if (name.size() < 5 || name.size() >= 260 || name.front() == '\\' || name.find(':') != name.npos ||
        _stricmp(name.c_str() + name.size() - 4, ".xml")) return false;
    for (size_t pos = 0; pos < name.size();) {
        auto end = name.find('\\', pos);
        auto component = name.substr(pos, end - pos);
        if (component.empty() || component.back() == '.' || component.back() == ' ') return false;
        if (end == name.npos) break;
        pos = end + 1;
    }
    return true;
}

bool MenuPath(std::string& path)
{
    return XmlPath(path) && !_strnicmp(path.c_str(), "Data\\Menus\\", 11);
}

bool Insert(Tile* target, std::string source, bool fileMode, bool keepRoot)
{
    if (source.empty()) return false;
    std::string markup;
    if (fileMode) {
        if (!MenuPath(source)) return false;
        std::unique_ptr<BSFile> file(FileFinder::GetBSFile(source.c_str(), NiFile::READ_ONLY, 0x2800, 4));
        if (!file || !*file) return false;
        UInt32 size = file->GetSize();
        if (!size || size > 0x100000) return false;
        markup.resize(size);
        unsigned int byteSize = 1;
        if (file->BinaryRead(markup.data(), size, &byteSize, 1) != size) return false;
    } else {
        markup = std::move(source);
        source = "InlineMenu.xml";
    }
    if (!keepRoot) markup.insert(0, "<rect name=\"_InsertedMarkupRoot\"></rect>\n");
    if (auto* first = target->ReadXMLText(source.c_str(), markup.c_str())) {
        if (!keepRoot) delete first;
        target->UpdateChildren(false);
        return true;
    }
    return false;
}

#include "OBSE/sdk/MenuTraitOperations.inl"
}

void Invoke(NativeMods::GameCall& c)
{
    auto& registry = Tiles();
    auto& handles = registry.handles;
    auto give = [&](Tile* tile) { if (tile) c.add(handles.Store(tile)); };
    auto* manager = InterfaceManager::Instance(false, false);
    if (!manager) return;
    if (c.name == "ui.root") {
        if (auto* open = GetMenuByType(c.id(0))) give(open->GetMenuTile());
    } else if (c.name == "ui.strings") give(manager->GetStringRoot());
    else if (c.name == "ui.active") give(GetActiveTile());
    else if (c.name == "ui.pinned") give(registry.pins[c.owner].Get(c.id(0)));
    else if (c.name == "ui.cursor") give(manager->GetCursor());
    else if (c.name == "ui.mouse") {
        auto* cursor = manager->GetCursor();
        auto* model = cursor ? cursor->GetModel() : nullptr;
        if (!model || !manager->IsInMenuMode()) return;
        const auto& translation = model->GetTranslate();
        c.add(translation.x); c.add(translation.z);
        c.add(InterfaceManager::GetScreenWidth()); c.add(InterfaceManager::GetScreenHeight());
        c.add(InterfaceManager::GetRealScreenWidth()); c.add(InterfaceManager::GetRealScreenHeight());
    } else if (c.name == "ui.exists") {
        std::string path = c.text(0);
        c.add(MenuPath(path) && FileFinder::Locate(path.c_str(), nullptr, FileFinder::SKIP_NONE, 4) != FileFinder::NOTFOUND);
    } else if (c.name == "ui.open") {
        std::string path = c.text(0);
        c.add(XmlPath(path) && path.size() < 240 && manager->GetMenusRoot() &&
            GenericMenu::ShowScriptMenu(path.c_str(), SInt32(c.id(1))));
    } else if (auto* tile = handles.Get(c.id(0))) {
        if (c.name == "ui.pin") c.add(registry.pins[c.owner].Store(tile));
        else if (c.name == "ui.parent") give(tile->GetParent());
        else if (c.name == "ui.child") {
            auto n = c.number(2);
            if (n >= INT32_MIN && n <= INT32_MAX && std::trunc(n) == n) give(Child(tile, c.text(1), int(n)));
        } else if (c.name == "ui.name") c.string(tile->GetName());
        else if (c.name == "ui.path") c.string(FullName(tile).c_str());
        else if (c.name == "ui.count") {
            if (c.input.size() == 1) { c.add(tile->xChildren.GetSize()); return; }
            unsigned count = 0;
            for (auto* node = tile->xChildren.m_pkHead; node; node = node->m_pkNext) {
                auto* child = node->m_element;
                if (child && !_stricmp(c.text(1), child->GetName() ? child->GetName() : "")) ++count;
            }
            c.add(count);
        } else if (c.name == "ui.insert") c.add(Insert(tile, c.text(1), c.id(2) != 0, c.id(3) != 0));
        else if (c.name == "ui.template" || c.name == "ui.render") {
            auto* menu = tile->GetMenu();
            bool found = menu && *c.text(1) && menu->FindTemplate(c.text(1));
            if (c.name == "ui.template") c.add(found);
            else if (found) {
                if (auto* added = menu->RenderTemplate(tile, c.text(1), nullptr)) {
                    if (*c.text(2)) added->SetName(c.text(2));
                    added->UpdateChildren(false);
                    give(added);
                }
            }
        } else Trait(c, tile);
    }
}

void ResetWorld()
{
    if (activeVariables) {
        Tiles().pins.clear();
        *activeVariables = {};
    }
}
}

void OBSEHooks::MenuTileDestroyed(Tile* tile)
{
    if (!MenuOperations::activeVariables) return;
    auto& registry = MenuOperations::Tiles();
    registry.handles.Remove(tile);
    for (auto& entry : registry.pins) entry.second.Remove(tile);
}
