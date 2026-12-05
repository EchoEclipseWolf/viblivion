#pragma once
#include "NativeMods.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <tuple>
#include <unordered_map>
#include <vector>

namespace NativeMods {
// One flat index resolves the center ID. A second visits nearby 256-unit squares.
// Exact 3D distance is tested after the broad phase, including across cell boundaries.
class NearbyQueries {
    using Key = std::tuple<uint32_t, float, uint32_t, uint32_t, uint32_t, uint32_t>;
    struct Entry { VibActiveActor row; uint32_t nextId, nextSquare; int32_t x, y; };
    std::vector<Entry> entries;
    std::vector<uint32_t> ids, squares; // one-based links, zero ends a chain
    std::map<Key, std::vector<VibActiveActor>> results;
    std::unordered_map<uint64_t, bool> hostility;
    uint64_t epoch = 0;
    size_t resultRows = 0;
    static int32_t coordinate(double pos) {
        return static_cast<int32_t>(std::clamp(std::floor(pos / 256.), double(INT32_MIN), double(INT32_MAX)));
    }
    size_t square(int32_t x, int32_t y) const {
        return ((uint32_t(x) * 73856093u) ^ (uint32_t(y) * 19349663u)) & (squares.size() - 1);
    }
    const Entry* find(uint32_t id) const {
        for (uint32_t n = ids[id & (ids.size() - 1)]; n; n = entries[n-1].nextId)
            if (entries[n-1].row.id == id) return &entries[n-1];
        return nullptr;
    }
    void build(ScanWorld scan, uint64_t frame) {
        entries.clear();
        results.clear();
        hostility.clear();
        resultRows = 0;
        scan(this, [](void* self, const VibActiveActor& row) {
            if (row.id && std::isfinite(row.x) && std::isfinite(row.y) && std::isfinite(row.z))
                static_cast<NearbyQueries*>(self)->entries.push_back({row, 0, 0, coordinate(row.x), coordinate(row.y)});
        });
        size_t buckets = 32;
        while (buckets < entries.size()) buckets *= 2;
        ids.assign(buckets, 0);
        squares.assign(buckets, 0);
        size_t kept = 0;
        for (const auto& src : entries) {
            if (find(src.row.id)) continue; // persistent references can also occur in a grid cell
            auto& dst = entries[kept++];
            dst = src;
            auto& idHead = ids[dst.row.id & (buckets - 1)];
            auto& squareHead = squares[square(dst.x, dst.y)];
            dst.nextId = idHead;
            dst.nextSquare = squareHead;
            idHead = squareHead = uint32_t(kept);
        }
        entries.resize(kept);
        epoch = frame;
    }
public:
    bool query(ScanWorld scan, IsEnemy enemy, uint64_t frame, const VibNearbyQuery& q, VibActorView& out) {
        if (!scan || !frame || !std::isfinite(q.radius) || q.radius < 0 ||
            q.kind > VIB_NEARBY_ACTOR || q.min_process > VIB_PROCESS_ANY) return false;
        if (epoch != frame) build(scan, frame);
        const uint32_t center = q.center_id ? q.center_id : 0x14;
        const Key key{center, q.radius, q.kind, q.min_process, q.record_type, q.base_id};
        auto cached = results.lower_bound(key);
        if (cached == results.end() || cached->first != key) {
            const auto* origin = find(center);
            if (!origin || (q.kind == VIB_NEARBY_ENEMY && (!enemy || !origin->row.kind)) || results.size() >= 4096) return false;
            const auto& pos = origin->row;
            const double r = q.radius;
            const auto left = coordinate(pos.x - r), right = coordinate(pos.x + r);
            const auto bottom = coordinate(pos.y - r), top = coordinate(pos.y + r);
            std::vector<VibActiveActor> matches;
            auto visit = [&](const VibActiveActor& row) {
                if (row.id == center || row.process_level > q.min_process ||
                    (q.record_type && row.record_type != q.record_type) || (q.base_id && row.base_id != q.base_id)) return;
                if (q.kind && (!row.kind || (q.kind <= VIB_NEARBY_CREATURE && row.kind != q.kind))) return;
                const double dx = double(row.x)-pos.x, dy = double(row.y)-pos.y, dz = double(row.z)-pos.z;
                if (dx*dx + dy*dy + dz*dz > r*r) return;
                if (q.kind == VIB_NEARBY_ENEMY) {
                    const uint64_t pair = (uint64_t(center) << 32) | row.id;
                    auto it = hostility.find(pair);
                    if (it != hostility.end()) { if (!it->second) return; }
                    else {
                        bool hostile = enemy(row.id, center);
                        if (hostility.size() < 65536) hostility.emplace(pair, hostile);
                        if (!hostile) return;
                    }
                }
                matches.push_back(row);
            };
            const double squareCount = (double(right)-left+1) * (double(top)-bottom+1);
            if (squareCount > (std::max)(size_t(8), entries.size()/4)) {
                for (const auto& entry : entries) visit(entry.row);
            } else {
                for (int64_t x=left; x<=right; ++x) for (int64_t y=bottom; y<=top; ++y) {
                    for (uint32_t n=squares[square(int32_t(x), int32_t(y))]; n; n=entries[n-1].nextSquare) {
                        const auto& entry = entries[n-1];
                        if (entry.x == x && entry.y == y) visit(entry.row);
                    }
                }
            }
            const size_t budget = (std::max)(size_t(1048576), entries.size() * 4);
            if (matches.size() > budget - resultRows) return false;
            resultRows += matches.size();
            cached = results.emplace_hint(cached, key, std::move(matches));
        }
        out = {frame, uint32_t(cached->second.size()), cached->second.data()};
        return true;
    }
};
}
