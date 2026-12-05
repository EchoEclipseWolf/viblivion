#pragma once
#include "NativeMods.h"
#include <algorithm>
#include <array>
#include <cstring>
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
    int firstTier = -1;
    size_t scanned = 0;
    bool filtersValid = false;
    uint32_t writing = 0;
    std::array<uint32_t, 4> ends{};
    std::map<Key, std::vector<VibActiveActor>> filtered, previousFilters;
    size_t filteredRows = 0;
    uint64_t builtGeneration = 0;
    uint64_t generation = 1;
    static void append(void* context, const VibActiveActor* rows, size_t count) {
        auto& cache = *static_cast<ActorQueries*>(context);
        auto& out = cache.prefixes[cache.writing];
        if (cache.lastTier < 0) {
            const size_t available = out.size() - cache.scanned;
            if (count > available || std::memcmp(out.data() + cache.scanned, rows, count * sizeof(*rows))) {
                cache.filtersValid = false;
                const auto overlap = (std::min)(available, count);
                std::copy_n(rows, overlap, out.begin() + cache.scanned);
                out.insert(out.end(), rows + overlap, rows + count);
            }
            cache.scanned += count;
            // The scanner emits contiguous process tiers from High to Low.
            if (rows[0].process_level == rows[count-1].process_level)
                cache.ends[rows[0].process_level] += static_cast<uint32_t>(count);
            else
                for (size_t i = 0; i < count; ++i) ++cache.ends[rows[i].process_level];
        } else {
            for (size_t i = 0; i < count; ++i) {
                if (cache.previousIds.count(rows[i].id)) continue;
                out.push_back(rows[i]);
                ++cache.ends[rows[i].process_level];
            }
        }
    }
public:
    void invalidate() {
        ++generation;
    }
    uint64_t current() const { return generation; }

    bool query(ScanActors scan, const VibActorQuery& q, VibActorView& out) {
        if (!scan || q.min_process > VIB_PROCESS_LOW || q.kind > VIB_ACTOR_CREATURE) return false;
        if (builtGeneration != generation) {
            previousFilters.clear();
            previousFilters.swap(filtered);
            filteredRows = 0;
            lastTier = -1;
            ends.fill(0);
            builtGeneration = generation;
        }
        if (int(q.min_process) > lastTier) {
            writing = q.min_process;
            auto& rows = prefixes[writing];
            if (lastTier < 0) {
                filtersValid = firstTier == int(writing);
                if (!filtersValid) rows.clear();
                firstTier = int(writing);
                scanned = 0;
            } else {
                // A broader request must keep every earlier borrowed span valid. An actor
                // demoted between callbacks retains its first observed tier in this frame.
                filtersValid = false;
                rows = prefixes[lastTier];
                previousIds.clear();
                for (const auto& row : rows) previousIds.insert(row.id);
            }
            ActorBatch batch(this, append);
            scan(batch, uint32_t(lastTier + 1), writing);
            batch.flush();
            if (lastTier < 0 && rows.size() != scanned) {
                rows.resize(scanned);
                filtersValid = false;
            }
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
            // Reuse a filter only after comparing the entire source prefix for
            // this frame. Wider snapshots can include newly visited tiers.
            auto saved = previousFilters.extract(key);
            if (filtersValid && !saved.empty()) {
                if (filteredRows + saved.mapped().size() > budget) return false;
                filteredRows += saved.mapped().size();
                it = filtered.insert(it, std::move(saved));
                out = {generation, uint32_t(it->second.size()), it->second.data()};
                return true;
            }
            // Release unmatched old buffers before allocating new results. The
            // aggregate cache does not grow with filters used in past frames.
            previousFilters.clear();
            std::vector<VibActiveActor> matches;
            if (!saved.empty()) {
                matches = std::move(saved.mapped());
                matches.clear();
            }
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
