#include "geography.h"
#include <cstdlib>
#include <cstring>
#include <limits>

using namespace atlas;

static void check(bool ok) { if (!ok) std::abort(); }

int main() {
    // Exterior 1, child town 2, unrelated realm 3, interior cells 4..7.
    const VibGeographyService service{
        [](uint32_t id, VibCellInfo* c) {
            if (id <= 3) c->world_id = id == 1 ? tamriel : id;
            else c->interior = 1;
            if (id == 4) std::strcpy(c->name, "Inn");
            return 1;
        },
        [](uint32_t id, VibWorldInfo* w) {
            if (id == 2) w->parent_id = tamriel;
            return 1;
        },
        [](uint32_t id, VibDoorLink* links, uint32_t capacity) -> uint32_t {
            check(capacity >= 2);
            if (id == 4) {
                links[0] = {9, 10, 1, 100, 200, 0};
                links[1] = {1, 2, 5, 0, 0, 0};
                return 2;
            }
            if (id == 5 || id == 6 || id == 7) {
                links[0] = {1, 2, id == 5 ? 4u : id == 6 ? 7u : 6u, 0, 0, 0};
                return 1;
            }
            return 0;
        }, nullptr};
    Geography map(service);
    const auto town = map.locate(2, 71, -12);
    check(town.kind == Position::Town && town.x == 71 && town.y == -12);
    check(map.locate(1, 0, 0).kind == Position::Exterior);
    check(map.locate(3, 0, 0).kind == Position::Unknown);
    check(map.locate(6, 0, 0).kind == Position::Unknown); // cycle without an exit
    const auto basement = map.locate(5, 90, 80);
    check(basement.kind == Position::Entrance && basement.x == 100 && basement.y == 200);
    const auto inn = map.locate(4, -90, -80);
    check(inn.kind == Position::Entrance && inn.place == "Inn" && inn.x == basement.x && inn.y == basement.y);

    // Movement within a cached cell and a turn inside an inn must update
    // immediately, even if no NPC snapshot is requested.
    static VibActorPose pose{20, 2, 71, -12, 0, 1.25f, -0.25f};
    const VibGeographyService11 api{service, [](uint32_t id, VibActorPose* out) {
        check(id == 0);
        *out = pose;
        return pose.cell_id ? 1 : 0;
    }};
    PlayerTracker tracker;
    const auto now = std::chrono::steady_clock::now();
    auto p = tracker.sample(api, now);
    check(p.valid && p.x == 71 && p.y == -12 && p.heading == 1);
    pose.x = 73.5f;
    check(tracker.sample(api, now).x == 73.5f);
    pose.cell_id = 5;
    p = tracker.sample(api, now);
    check(p.valid && p.x == 100 && p.y == 200);
    pose.heading = 0;
    check(tracker.sample(api, now).heading == -0.25f);
    pose.heading = std::numeric_limits<float>::quiet_NaN();
    check(!tracker.sample(api, now).valid);
    pose.heading = 0;
    pose.cell_id = 3;
    check(!tracker.sample(api, now).valid);
    pose.cell_id = 0;
    check(!tracker.sample(api, now).valid);
}
