// Included by MapMenu.cpp. Only the presentation of the open journal changes.
#include <map>
#include <vector>

namespace
{
bool gridIcon(VibMapIcon& icon, const NiPoint3& pos, unsigned type, bool alternate)
{
    // Moving quest targets need only sub-pixel accuracy on the world map.
    const int step = type == VIB_MAP_QUEST ? 16 : 1;
    const float x = std::round(pos.x / (8 * step)) * step;
    const float y = std::round(pos.y / (8 * step)) * step;
    if (!(x >= -32768 && x <= 32767 && y >= -32768 && y <= 32767) || (type >= 90 && type != VIB_MAP_QUEST))
        return false;
    icon = {int16_t(x), int16_t(y), uint16_t(type), uint16_t(alternate + 1)};
    return true;
}

uint64_t iconKey(const VibMapIcon& icon)
{
    return (uint64_t(icon.type) << 32) | (uint64_t(uint16_t(icon.x)) << 16) | uint16_t(icon.y);
}

struct JournalHistory
{
    struct Location
    {
        Tile* tile;
        unsigned original, shown;
    };
    MapMenu* owner = nullptr;
    bool active = false;
    float pulseX = 0, pulseY = 0, phase = -1;
    std::map<uint64_t, Location> places;
    std::vector<Tile*> live, extra;
    std::vector<VibMapIcon> previous;

    void location(Tile* tile, const NiPoint3& pos, MapMarkerData* data)
    {
        VibMapIcon icon;
        if (!gridIcon(icon, pos, data->GetMarkerType(), data->GetTravelLoc()) ||
            !places.emplace(iconKey(icon), Location{tile, icon.state, icon.state}).second)
            live.push_back(tile);
    }
} journalHistory;

// Remember only the projected icon between consecutive observations. Rebuild
// a path when either cell, the destination or the compass route changes.
struct QuestRoute
{
    unsigned frame = 0, source = 0, destination = 0, reference = 0, firstDoor = 0;
    bool ignoreLocks = false, valid = false;
    VibMapIcon icon{};

    bool project(TESWorldSpace* map, TESQuestTarget* target, TESObjectREFR* ref, VibMapIcon& out)
    {
        auto* door = target->GetClosestLoadDoor();
        auto* space = ref->GetWorldSpace();
        if (space && (space == map || space->GetParent() == map))
        {
            *this = {};
            return gridIcon(out, ref->GetLocationOnReference(), VIB_MAP_QUEST, door != nullptr);
        }
        const unsigned now = Main::QFrameCount();
        const unsigned from = pPlayer->GetParentCell()->GetFormID();
        const unsigned to = ref->GetParentCell() ? ref->GetParentCell()->GetFormID() : 0;
        const unsigned first = door ? door->GetFormID() : 0;
        if (now - frame > 1 || source != from || destination != to || reference != ref->GetFormID() ||
            firstDoor != first || ignoreLocks != target->GetIgnoreLocks())
        {
            source = from;
            destination = to;
            reference = ref->GetFormID();
            firstDoor = first;
            ignoreLocks = target->GetIgnoreLocks();
            auto* exit = JournalTargetDoor(map, target, ref);
            valid = exit && gridIcon(icon, exit->GetLocationOnReference(), VIB_MAP_QUEST, door != nullptr);
        }
        frame = now;
        out = icon;
        return valid;
    }
};
}

int MapMenu::Snapshot(VibMapIcon* out)
{
    if (!tes || !pPlayer || !pPlayer->GetParentCell() || !pSaveLoadGame || pSaveLoadGame->GetLoading() || tes->GetInterior())
        return -1;
    auto* world = pPlayer->GetWorldSpace();
    if (!world || world != tes->GetWorldSpace())
        return -1;
    auto* map = world->GetParent() ? world->GetParent() : world;
    unsigned count = 0;
    // This is the compass's already-built list, including child worldspaces.
    for (auto* node = pPlayer->GetMapMarkerStructList(); node && node->m_item; node = node->m_pkNext)
    {
        auto* marker = node->m_item;
        auto* data = marker->pData;
        if (!data || !data->GetVisible() || !marker->pRef || marker->pRef->GetDisabled())
            continue;
        if (count == VIB_MAP_MAX_ICONS)
            return -1;
        if (gridIcon(out[count], marker->pRef->GetLocationOnReference(), data->GetMarkerType(), data->GetTravelLoc()))
            ++count;
    }
    static std::vector<QuestRoute> routes;
    unsigned slot = 0;
    for (auto* node = pPlayer->GetCurrentTargetList(); node && node->m_item; node = node->m_pkNext)
    {
        auto* target = node->m_item;
        auto* ref = target->GetReference(true);
        if (!ref)
            continue;
        if (count == VIB_MAP_MAX_ICONS || slot == VIB_MAP_MAX_ICONS)
            return -1;
        if (slot == routes.size())
            routes.emplace_back();
        if (routes[slot++].project(map, target, ref, out[count]))
            ++count;
    }
    routes.resize(slot);
    return int(count);
}

bool MapMenu::Replay(const VibMapReplay* state)
{
    auto& h = journalHistory;
    auto* menu = h.owner;
    if (!menu)
        return false;
    settingsui::MapView view{};
    if (state)
    {
        if (!GetWorldMapView(view) || view.id != state->map_id)
            return false;
        h.pulseX = state->pulse_x;
        h.pulseY = state->pulse_y;
        h.phase = state->pulse_phase;
        if (h.active && state->count == h.previous.size() &&
            (!state->count || !memcmp(h.previous.data(), state->icons, state->count * sizeof(VibMapIcon))))
            return true;
    }
    else if (!h.active)
        return true;

    // Reuse real place tiles so the installed UI supplies its normal icons,
    // location labels and hover behavior. Hide the live arrows and custom pin.
    if (h.active != bool(state))
        for (auto* tile : h.live)
            tile->Set(Tile::eVisible, state ? 1 : 2);
    h.active = state != nullptr;
    h.previous.clear();
    if (state && state->count)
        h.previous.assign(state->icons, state->icons + state->count);
    std::map<uint64_t, unsigned> visible;
    size_t used = 0;
    for (const auto& icon : h.previous)
    {
        if (icon.type != VIB_MAP_QUEST && h.places.count(iconKey(icon)))
        {
            visible[iconKey(icon)] = icon.state;
            continue;
        }
        // Quest arrows and places since removed from the live map use a pool
        // of non-interactive journal icons owned by this world page.
        if (used == h.extra.size())
        {
            auto* tile = menu->RenderTemplate(menu->pWorldMap, "map_world_icon", nullptr);
            if (!tile)
                continue;
            tile->Set(Tile::eUser0, 2);
            tile->Set(Tile::eUser8, 1);
            tile->Set(Tile::eUser12, 1);
            h.extra.push_back(tile);
        }
        auto* tile = h.extra[used++];
        const bool quest = icon.type == VIB_MAP_QUEST;
        tile->Set(Tile::eUser1, (icon.x * 8.f - menu->iWorldMapXMin) * menu->iWorldMapWidth /
                                    (menu->iWorldMapXMax - menu->iWorldMapXMin));
        tile->Set(Tile::eUser2, (menu->iWorldMapYMax - icon.y * 8.f) * menu->iWorldMapHeight /
                                    (menu->iWorldMapYMax - menu->iWorldMapYMin));
        tile->Set(Tile::eUser5, icon.type);
        tile->Set(Tile::eUser6, quest ? 2 : icon.state);
        tile->Set(Tile::eUser7, quest ? 2 : 1);
        tile->Set(Tile::eUser10, quest ? icon.state : 1);
        tile->Set(Tile::eUser11, quest ? 2 : 1);
        tile->Set(Tile::eVisible, 2);
    }
    for (; used < h.extra.size(); ++used)
        h.extra[used]->Set(Tile::eVisible, 1);
    for (auto& entry : h.places)
    {
        auto& place = entry.second;
        const auto found = visible.find(entry.first);
        const unsigned next = !state ? place.original : found == visible.end() ? 0 : found->second;
        if (place.shown == next)
            continue;
        if (menu->pLastWorldFocus == place.tile)
        {
            if (!next)
                menu->DoLeave(eWorldMapIcon, place.tile);
            else
                menu->pWorldFocus->Set(Tile::eUser6, float(next));
        }
        place.tile->Set(Tile::eVisible, next ? 2 : 1);
        place.tile->Set(Tile::eUser6, float(next ? next : place.original));
        place.shown = next;
    }
    return true;
}
