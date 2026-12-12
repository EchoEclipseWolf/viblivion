#include "TESShared/TeleportData.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include <memory>
#include <string>

static int VIB_MOD_CALL ReadActorPose(uint32_t id, VibActorPose* out)
{
    Actor* actor = id ? dynamic_cast<Actor*>(LookupFormByID(id)) : pPlayer;
    if (!actor || actor->GetDeleted()) return 0;
    auto* cell = actor->GetParentCell();
    if (!cell) cell = actor->GetSaveParentCell();
    if (!cell || cell->GetDeleted()) return 0;
    const auto& pos = actor->GetLocationOnReference();
    *out = {actor->GetFormID(), cell->GetFormID(), pos.x, pos.y, pos.z,
            actor->GetHeading(), cell->GetNorthRotation()};
    return 1;
}

static int VIB_MOD_CALL ReadCellInfo(uint32_t id, VibCellInfo* out)
{
    auto* cell = dynamic_cast<TESObjectCELL*>(LookupFormByID(id));
    if (!cell || cell->GetDeleted()) return 0;
    if (auto* world = cell->GetWorldSpace()) out->world_id = world->GetFormID();
    out->interior = cell->GetInterior();
    std::snprintf(out->name, sizeof(out->name), "%s", cell->TESFullName::GetFullName());
    return 1;
}

static int VIB_MOD_CALL ReadWorldInfo(uint32_t id, VibWorldInfo* out)
{
    auto* world = dynamic_cast<TESWorldSpace*>(LookupFormByID(id));
    if (!world || world->GetDeleted()) return 0;
    if (auto* parent = world->GetParentWorld()) out->parent_id = parent->GetFormID();
    const auto* map = world->GetWorldMapData();
    out->nw_x = map->sNWCellX;
    out->nw_y = map->sNWCellY;
    out->se_x = map->sSECellX;
    out->se_y = map->sSECellY;
    out->width = map->iUsableWidth;
    out->height = map->iUsableHeight;
    std::snprintf(out->name, sizeof(out->name), "%s", world->TESFullName::GetFullName());
    return 1;
}

static uint32_t VIB_MOD_CALL ReadDoorLinks(uint32_t id, VibDoorLink* out, uint32_t capacity)
{
    auto* cell = dynamic_cast<TESObjectCELL*>(LookupFormByID(id));
    if (!cell || cell->GetDeleted()) return 0;
    BSSimpleList<TESObjectREFR*> doors;
    cell->BuildTeleportDoorList(&doors);
    uint32_t count = 0;
    for (auto* node = &doors; node && node->m_item; node = node->m_pkNext) {
        auto* door = node->m_item;
        auto* teleport = door->GetTeleport();
        auto* linked = teleport ? teleport->GetLinkedDoor() : nullptr;
        if (!linked || linked->GetDeleted() || linked->GetDisabled()) continue;
        auto* target = linked->GetParentCell();
        if (!target) target = linked->GetSaveParentCell();
        if (!target) continue;
        if (out && count < capacity) {
            const auto& pos = linked->GetLocationOnReference();
            out[count] = {door->GetFormID(), linked->GetFormID(), target->GetFormID(),
                          pos.x, pos.y, pos.z};
        }
        ++count;
    }
    doors.RemoveAll();
    return count;
}

static uint32_t VIB_MOD_CALL ReadWorldTexture(uint32_t id, uint8_t* out, uint32_t capacity)
{
    auto* world = dynamic_cast<TESWorldSpace*>(LookupFormByID(id));
    if (!world || world->GetDeleted()) return 0;
    const char* name = world->GetWorldMapTextureName();
    if (!name || !*name) return 0;
    // Resolve the same full-size menu texture as TileImage, including loose overrides.
    std::string path(name);
    for (auto& ch : path) if (ch == '/') ch = '\\';
    if (path.front() == '\\') path.erase(0, 1);
    if (path.find("..") != std::string::npos || path.find(':') != std::string::npos) return 0;
    if (_strnicmp(path.c_str(), "data\\", 5) != 0) {
        if (_strnicmp(path.c_str(), "textures\\", 9) != 0) {
            if (_strnicmp(path.c_str(), "menus\\", 6) != 0) path = "Menus\\" + path;
            path = "Textures\\" + path;
        }
        path = "Data\\" + path;
    }
    if (path.size() >= 260) return 0;
    std::unique_ptr<BSFile> file(FileFinder::GetBSFile(path.c_str(), NiFile::READ_ONLY, 0x2800, 2));
    if (!file || !*file) return 0;
    const uint32_t size = file->GetSize();
    if (out && capacity >= size) {
        unsigned stride = 1;
        if (file->BinaryRead(out, size, &stride, 1) != size) return 0;
    }
    return size;
}

static const VibGeographyService gameGeography{ReadCellInfo, ReadWorldInfo, ReadDoorLinks, ReadWorldTexture};
