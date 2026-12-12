#pragma once
#include "viblivion_geography.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace atlas {
constexpr uint32_t tamriel = 0x3c;

struct Position {
    enum Kind { Unknown, Exterior, Town, Entrance } kind = Unknown;
    float x = 0, y = 0;
    std::string place;
};

// One cache per sample. No borrowed game data or door routes survive a world change.
class Geography {
    const VibGeographyService& api;
    std::unordered_map<uint32_t, VibCellInfo> cells;
    std::unordered_map<uint32_t, VibWorldInfo> worlds;
    std::unordered_map<uint32_t, Position> exits;

    const VibCellInfo& cell(uint32_t id) {
        auto entry = cells.try_emplace(id);
        if (entry.second && id) api.cell(id, &entry.first->second);
        return entry.first->second;
    }

    const VibWorldInfo& world(uint32_t id) {
        auto entry = worlds.try_emplace(id);
        if (entry.second && id) api.world(id, &entry.first->second);
        return entry.first->second;
    }

    Position outside(const VibCellInfo& c, float x, float y) {
        uint32_t id = c.world_id;
        Position pos;
        pos.place = *c.name ? c.name : world(id).name;
        // Town worldspaces share their parent's XY axes. Other realms don't.
        for (int i = 0; id && i < 16; ++i) {
            if (id == tamriel) {
                if (std::isfinite(x) && std::isfinite(y)) {
                    pos.kind = c.world_id == tamriel ? Position::Exterior : Position::Town;
                    pos.x = x;
                    pos.y = y;
                }
                break;
            }
            id = world(id).parent_id;
        }
        return pos;
    }

    Position entrance(uint32_t start) {
        // Breadth first, so a basement or deeper cave reaches the nearest
        // exterior by door count. Stable form IDs break ties between exits.
        std::vector<uint32_t> queue{start};
        std::unordered_set<uint32_t> seen{start};
        std::vector<VibDoorLink> links(8);
        for (size_t i = 0; i < queue.size(); ++i) {
            auto n = api.doors(queue[i], links.data(), uint32_t(links.size()));
            if (n > links.size()) {
                links.resize(n);
                n = std::min(n, api.doors(queue[i], links.data(), n));
            }
            std::sort(links.begin(), links.begin() + n, [](auto& a, auto& b) { return a.id < b.id; });
            for (size_t j = 0; j < n; ++j) {
                const auto& door = links[j];
                const auto& next = cell(door.target_cell_id);
                if (next.interior) {
                    if (seen.insert(door.target_cell_id).second) queue.push_back(door.target_cell_id);
                } else {
                    auto pos = outside(next, door.x, door.y);
                    if (pos.kind != Position::Unknown) {
                        pos.kind = Position::Entrance;
                        return pos;
                    }
                }
            }
        }
        return {};
    }

public:
    explicit Geography(const VibGeographyService& service) : api(service) {}

    Position locate(uint32_t id, float x, float y) {
        const auto& c = cell(id);
        if (!c.interior) return outside(c, x, y);
        auto entry = exits.try_emplace(id);
        if (entry.second) {
            auto& pos = entry.first->second;
            pos = entrance(id);
            pos.place = *c.name ? c.name : "Interior";
        }
        return entry.first->second;
    }
};

struct PlayerMarker {
    float x, y, heading;
    bool valid;
};

// Positions and bearings change every frame. Only resolve the route out of
// an interior when the player changes cells or the route expires.
class PlayerTracker {
    using Clock = std::chrono::steady_clock;
    uint32_t cell = 0;
    Position location;
    Clock::time_point expiry{};

public:
    PlayerMarker sample(const VibGeographyService11& api, Clock::time_point now) {
        VibActorPose pose{};
        if (!api.actor_pose(0, &pose)) return {};
        if (pose.cell_id != cell || now >= expiry) {
            cell = pose.cell_id;
            location = Geography(api.v1).locate(cell, pose.x, pose.y);
            expiry = now + std::chrono::seconds(1);
        }
        if (location.kind == Position::Unknown) return {};
        const bool door = location.kind == Position::Entrance;
        const float x = door ? location.x : pose.x;
        const float y = door ? location.y : pose.y;
        const float heading = pose.heading + pose.north_rotation;
        if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(heading)) return {};
        return {x, y, heading, true};
    }
};
} // namespace atlas
