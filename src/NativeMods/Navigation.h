#pragma once
#include "../../sdk/native/include/viblivion_navigation.h"
#include <cstring>
#include <map>
#include <vector>

namespace NativeMods {
struct PathData {
    std::vector<VibPathPoint> points;
    std::vector<VibPathEdge> edges;
    std::vector<VibPathReference> references;
    void clear() { points.clear(); edges.clear(); references.clear(); }
};

// Copies are shared by every reader for the frame. Each cell keeps its revision
// until its record, point flags, adjacency or linked reference positions change.
class NavigationSnapshot {
    struct Entry { VibPathCell cell{}; PathData data; bool seen = false; };
    std::map<uint32_t, Entry> entries;
    std::vector<VibPathCell> cells;
    uint32_t revision = 0;
    bool scanned = false;

    template<class T> static bool equal(const std::vector<T>& a, const std::vector<T>& b) {
        return a.size() == b.size() && (a.empty() || std::memcmp(a.data(), b.data(), a.size()*sizeof(T)) == 0);
    }
public:
    void nextFrame() { scanned = false; }
    void clear() { entries.clear(); cells.clear(); scanned = false; }
    void update(uint32_t cell, uint32_t grid, PathData& sample) {
        auto& entry = entries[cell];
        if (entry.cell.grid_id != grid || !entry.cell.revision || !equal(entry.data.points, sample.points) ||
            !equal(entry.data.edges, sample.edges) || !equal(entry.data.references, sample.references)) {
            entry.cell = {cell, grid, ++revision, sample.points.empty() ? 0u : sample.points.back().index + 1};
            std::swap(entry.data, sample);
        }
        entry.seen = true;
        cells.push_back(entry.cell);
    }
    void prepare(void (*scan)(NavigationSnapshot&)) {
        if (scanned) return;
        cells.clear();
        for (auto& e : entries) e.second.seen = false;
        scan(*this);
        for (auto it = entries.begin(); it != entries.end();)
            if (!it->second.seen) it = entries.erase(it); else ++it;
        scanned = true;
    }
    uint32_t list(const VibPathCell** out) const { *out = cells.data(); return uint32_t(cells.size()); }
    int read(uint32_t id, VibPathGraph* out) const {
        auto it = entries.find(id);
        if (it == entries.end()) return 0;
        const auto& d = it->second.data;
        *out = {uint32_t(d.points.size()), uint32_t(d.edges.size()), uint32_t(d.references.size()),
                d.points.data(), d.edges.data(), d.references.data()};
        return 1;
    }
};
}
