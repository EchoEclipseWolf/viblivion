#pragma once
#include "NativeMods.h"
#include <algorithm>
#include <array>
#include <map>
#include <vector>
#include <unordered_set>

namespace NativeMods {
// Main-thread only. Keep the original rows alive until the frame ends, even as other
// packages request different filters. A broader tier snapshot retains the earlier spans.
class ActorQueries {
    using Key = std::array<uint32_t, 4>;
    std::array<std::vector<VibActiveActor>, 4> prefixes;
    std::array<uint32_t, 4> owner{};
    std::unordered_set<uint32_t> previousIds;
    int lastTier = -1;
    uint32_t writing = 0;
    std::array<uint32_t, 4> ends{};
    std::map<Key, std::vector<VibActiveActor>> filtered;
    size_t filteredRows = 0;
    uint64_t builtGeneration = 0;
    uint64_t generation = 1;
    static void append(void* context, const VibActiveActor& row) {
        auto& cache = *static_cast<ActorQueries*>(context);
        if (cache.lastTier >= 0 && cache.previousIds.count(row.id)) return;
        cache.prefixes[cache.writing].push_back(row);
        ++cache.ends[row.process_level];
    }
public:
    void invalidate() {
        ++generation;
    }
    uint64_t current() const { return generation; }

    bool query(ScanActors scan, const VibActorQuery& q, VibActorView& out) {
        if (!scan || q.min_process > VIB_PROCESS_LOW || q.kind > VIB_ACTOR_CREATURE) return false;
        if (builtGeneration != generation) {
            filtered.clear();
            filteredRows = 0;
            lastTier = -1;
            ends.fill(0);
            builtGeneration = generation;
        }
        if (int(q.min_process) > lastTier) {
            writing = q.min_process;
            auto& rows = prefixes[writing];
            rows.clear();
            if (lastTier >= 0) {
                // A broader request must keep every earlier borrowed span valid. An actor
                // demoted between callbacks retains its first observed tier in this frame.
                rows = prefixes[lastTier];
                previousIds.clear();
                for (const auto& row : rows) previousIds.insert(row.id);
            }
            scan(this, append, uint32_t(lastTier + 1), writing);
            for (uint32_t i = uint32_t(lastTier + 1); i <= writing; ++i) {
                owner[i] = writing;
                if (i) ends[i] += ends[i - 1];
            }
            lastTier = int(writing);
        }
        const auto& actors = prefixes[owner[q.min_process]];
        const uint32_t count = ends[q.min_process];
        if (!q.kind && !q.base_id && !q.cell_id) {
            out = {generation, count, actors.data()};
            return true;
        }
        const Key key{q.min_process, q.kind, q.base_id, q.cell_id};
        auto it = filtered.lower_bound(key);
        if (it == filtered.end() || it->first != key) {
            // Bound aggregate host memory across independent VMs. Existing views never move.
            if (filtered.size() >= 4096) return false;
            const size_t budget = (std::max)(size_t(1048576), actors.size() * 4);
            std::vector<VibActiveActor> matches;
            for (uint32_t i = 0; i < count; ++i) {
                const auto& row = actors[i];
                if ((!q.kind || q.kind == row.kind) && (!q.base_id || q.base_id == row.base_id) &&
                    (!q.cell_id || q.cell_id == row.cell_id)) {
                    if (filteredRows + matches.size() >= budget) return false;
                    matches.push_back(row);
                }
            }
            filteredRows += matches.size();
            it = filtered.emplace_hint(it, key, std::move(matches));
        }
        out = {generation, uint32_t(it->second.size()), it->second.data()};
        return true;
    }
};
}
