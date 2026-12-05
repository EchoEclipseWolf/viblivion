#include "NativeMods/Navigation.h"
#include "OBSE/Access.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESPathGridPoint.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <unordered_map>

static void ScanNavigation(NativeMods::NavigationSnapshot& snapshot)
{
    if (!tes || !pPlayer || !pSaveLoadGame || pSaveLoadGame->GetLoading()) return;
    struct Lock {
        Lock() { TESPathGrid::PointArrayCrit.Lock(); }
        ~Lock() { TESPathGrid::PointArrayCrit.Unlock(); }
    } lock;
    struct Grid { uint32_t cell; TESPathGrid* grid; };
    std::vector<Grid> grids;
    auto collect = [&](TESObjectCELL* cell) {
        if (!cell || !cell->GetAttached()) return;
        auto* grid = cell->GetPathGrid();
        if (grid && !grid->GetDelete() && grid->IsLoaded()) grids.push_back({cell->GetFormID(), grid});
    };
    if (tes->GetInterior()) collect(tes->GetInterior());
    else if (auto* cells = tes->GetGridCellA())
        for (unsigned x = 0; x < cells->GetDimension(); ++x)
            for (unsigned y = 0; y < cells->GetDimension(); ++y)
                if (auto* slot = cells->Get(x,y)) collect(slot->pCell);

    // Index both ends before reading connections, including links across cell boundaries.
    // Reuse the lookup across identical attached point arrays. Never dereference a cached pointer.
    struct Slot { TESPathGridPoint* point; uint32_t cell, index; };
    static std::vector<Slot> slots, previous;
    static std::unordered_map<TESPathGridPoint*, size_t> indices;
    slots.clear();
    for (auto g : grids) {
        auto* points = g.grid->GetPointArray();
        for (unsigned i = 0; i < points->GetSize(); ++i)
            if (auto* point = points->GetAt(i)) slots.push_back({point, g.cell, i});
    }
    if (slots.size() != previous.size() || !std::equal(slots.begin(), slots.end(), previous.begin(),
            [](const Slot& a, const Slot& b) { return a.point == b.point && a.cell == b.cell && a.index == b.index; })) {
        indices.clear();
        for (size_t i = 0; i < slots.size(); ++i) indices.emplace(slots[i].point, i);
        previous = slots;
    }
    static NativeMods::PathData sample;
    for (auto g : grids) {
        sample.clear();
        auto* points = g.grid->GetPointArray();
        for (unsigned i = 0; i < points->GetSize(); ++i) {
            auto* p = points->GetAt(i);
            if (!p) continue;
            const auto& pos = p->GetCoord();
            unsigned flags = (p->IsPreferredPoint() ? VIB_PATH_PREFERRED : 0) |
                             (p->IsDisabled() ? VIB_PATH_DISABLED : 0);
            sample.points.push_back({i, flags, pos.x, pos.y, pos.z});
            for (auto* n = p->GetConnections(); n && !n->IsEmpty(); n = n->GetNext()) {
                auto target = indices.find(n->GetItem());
                if (target == indices.end()) continue;
                const auto& slot = slots[target->second];
                const auto& end = slot.point->GetCoord();
                sample.edges.push_back({i, slot.cell, slot.index, end.x, end.y, end.z});
            }
        }
        auto& refs = OBSEAccess::TESPathGrid_LinkedPoints(g.grid);
        auto iter = refs.GetFirstPos();
        while (iter) {
            TESObjectREFR* ref;
            BSSimpleList<TESPathGridPoint*>* links;
            refs.GetNext(iter, ref, links);
            if (!ref || ref->GetDeleted()) continue;
            const auto& pos = ref->GetLocationOnReference();
            for (auto* n = links; n && !n->IsEmpty(); n = n->GetNext()) {
                auto it = indices.find(n->GetItem());
                if (it != indices.end())
                    sample.references.push_back({slots[it->second].index, ref->GetFormID(), pos.x, pos.y, pos.z});
            }
        }
        snapshot.update(g.cell, g.grid->GetFormID(), sample);
    }
}
