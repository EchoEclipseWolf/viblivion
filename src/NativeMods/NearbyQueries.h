#pragma once
#include "NativeMods.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <tuple>
#include <unordered_map>
#include <vector>

namespace NativeMods {
// One flat index resolves the center ID. A second visits nearby 64-unit squares.
// Exact 3D distance is tested after the broad phase, including across cell boundaries.
class NearbyQueries {
    using Key = std::tuple<uint32_t, float, uint32_t, uint32_t, uint32_t, uint32_t>;
    struct Entry { uint32_t nextId, nextSquare; int32_t x, y; bool first; };
    std::vector<VibActiveActor> rows;
    std::vector<Entry> entries;
    std::vector<uint32_t> ids, squares; // one-based links, zero ends a chain
    std::map<Key, std::vector<VibActiveActor>> results;
    std::unordered_map<uint64_t, bool> hostility;
    uint64_t epoch = 0;
    size_t resultRows = 0;
    size_t scanned = 0;
    size_t uniqueCount = 0;
    bool idsChanged = false, squaresChanged = false;
    static int32_t coordinate(double pos) {
        return static_cast<int32_t>(std::clamp(std::floor(pos / 64.), double(INT32_MIN), double(INT32_MAX)));
    }
    size_t square(int32_t x, int32_t y) const {
        return ((uint32_t(x) * 73856093u) ^ (uint32_t(y) * 19349663u)) & (squares.size() - 1);
    }
    uint32_t find(uint32_t id) const {
        for (uint32_t n = ids[id & (ids.size() - 1)]; n; n = entries[n-1].nextId)
            if (rows[n-1].id == id) return n;
        return 0;
    }
    void refresh(const VibActiveActor& row) {
        if (!row.id || !std::isfinite(row.x) || !std::isfinite(row.y) || !std::isfinite(row.z)) return;
        if (scanned == entries.size()) {
            rows.push_back(row);
            entries.push_back({0, 0, coordinate(row.x), coordinate(row.y), true});
            idsChanged = true;
        } else {
            auto& entry = entries[scanned];
            auto& stored = rows[scanned];
            if (row.id != stored.id) idsChanged = true;
            if (row.x != stored.x || row.y != stored.y) {
                const auto x = coordinate(row.x), y = coordinate(row.y);
                if (entry.first && (x != entry.x || y != entry.y)) squaresChanged = true;
                entry.x = x;
                entry.y = y;
            }
            stored = row;
        }
        ++scanned;
    }
    void build(ScanWorld scan, uint64_t frame) {
        results.clear();
        hostility.clear();
        resultRows = 0;
        scanned = 0;
        idsChanged = ids.empty();
        squaresChanged = false;
        ActorBatch batch(this, [](void* self, const VibActiveActor* input, size_t count) {
            auto& cache = *static_cast<NearbyQueries*>(self);
            // Static scenery is common. Compare the full fresh rows, including
            // process level and base form, before keeping the existing block.
            if (count <= cache.rows.size() - cache.scanned &&
                std::memcmp(cache.rows.data() + cache.scanned, input, count * sizeof(*input)) == 0) {
                cache.scanned += count;
            } else {
                for (size_t i = 0; i < count; ++i) cache.refresh(input[i]);
            }
        });
        scan(batch);
        batch.flush();
        // The scan refreshes every row. Only the links can cross frame boundaries.
        // Reordering or removing a reference can also change which duplicate wins.
        if (idsChanged || scanned != entries.size()) {
            entries.resize(scanned);
            rows.resize(scanned);
            size_t buckets = 32;
            while (buckets < scanned) buckets *= 2;
            ids.assign(buckets, 0);
            squares.resize(buckets);
            uniqueCount = 0;
            for (size_t i = 0; i < scanned; ++i) {
                auto& entry = entries[i];
                entry.first = !find(rows[i].id);
                if (!entry.first) continue;
                ++uniqueCount;
                auto& head = ids[rows[i].id & (buckets - 1)];
                entry.nextId = head;
                head = uint32_t(i + 1);
            }
            squaresChanged = true;
        }
        if (squaresChanged) {
            std::fill(squares.begin(), squares.end(), 0);
            for (size_t i = 0; i < scanned; ++i) {
                auto& entry = entries[i];
                if (!entry.first) continue;
                auto& head = squares[square(entry.x, entry.y)];
                entry.nextSquare = head;
                head = uint32_t(i + 1);
            }
        }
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
            const auto origin = find(center);
            if (!origin || results.size() >= 4096) return false;
            const auto& pos = rows[origin - 1];
            if (q.kind == VIB_NEARBY_ENEMY && (!enemy || !pos.kind)) return false;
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
            if (squareCount > (std::max)(size_t(8), uniqueCount/4)) {
                for (size_t i = 0; i < rows.size(); ++i) if (entries[i].first) visit(rows[i]);
            } else {
                for (int64_t x=left; x<=right; ++x) for (int64_t y=bottom; y<=top; ++y) {
                    for (uint32_t n=squares[square(int32_t(x), int32_t(y))]; n; n=entries[n-1].nextSquare) {
                        const auto& entry = entries[n-1];
                        if (entry.x == x && entry.y == y) visit(rows[n-1]);
                    }
                }
            }
            const size_t budget = (std::max)(size_t(1048576), uniqueCount * 4);
            if (matches.size() > budget - resultRows) return false;
            resultRows += matches.size();
            cached = results.emplace_hint(cached, key, std::move(matches));
        }
        out = {frame, uint32_t(cached->second.size()), cached->second.data()};
        return true;
    }
};
}
