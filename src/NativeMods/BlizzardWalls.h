#pragma once
#include "../../sdk/native/include/viblivion_effects.h"
#include "RHI/Blizzard.h"
#include <cmath>
#include <initializer_list>

namespace NativeMods
{
// One approach, one cap, up to four height checks and two side checks.
// The collidable is used only to compare hits within this call.
constexpr int kBlizzardWallRays = 8;

template <class Cast>
void MeasureBlizzardWall(VibEffectPoint ground, float dx, float dy, Cast cast, int& budget,
                         rhi::BlizzardFrame::Vec& wall, rhi::BlizzardFrame::Edge& edge)
{
    wall = {};
    edge = {};
    VibEffectPoint from{ground.x, ground.y, ground.z + 24.f}, hit, normal;
    const void* body = nullptr;
    --budget;
    if (!cast(from, {from.x + 210.f * dx, from.y + 210.f * dy, from.z}, hit, &normal, &body) || !body ||
        std::abs(normal.z) > .48f || dx * normal.x + dy * normal.y >= -.06f)
        return;
    float scale = 1.f / std::sqrt(normal.x * normal.x + normal.y * normal.y);
    float nx = normal.x * scale, ny = normal.y * scale;
    wall = {hit.x, hit.y, nx, ny};

    // A short ray across the *same* face rejects another building behind
    // a crate, a disconnected arch above the road, or the far side of a post.
    auto supported = [&](float side, float z) {
        float x = hit.x - ny * side, y = hit.y + nx * side;
        VibEffectPoint point, n;
        const void* other = nullptr;
        --budget;
        return cast({x + 14.f * nx, y + 14.f * ny, z}, {x - 14.f * nx, y - 14.f * ny, z}, point, &n, &other) &&
               other == body && n.x * nx + n.y * ny > .82f && std::abs(n.z) <= .48f;
    };

    // Look just inside the lip for the actual top. A roof or canopy may
    // obscure it, and a thin sheet may have no cap. In those cases stop
    // at the last verified height instead of inferring a tall wall.
    const float x = hit.x - 4.f * nx, y = hit.y - 4.f * ny;
    VibEffectPoint cap, up;
    const void* cover = nullptr;
    --budget;
    bool capped = cast({x, y, ground.z + 1536.f}, {x, y, hit.z - 1.f}, cap, &up, &cover) && body == cover &&
                  up.z > .25f && cap.z >= hit.z;
    float top = hit.z;
    for (float dz : {32.f, 112.f, 320.f, 896.f})
    {
        if (capped && cap.z <= hit.z + dz)
        {
            // A very close lip is already located precisely by the down ray.
            if (cap.z <= top + 32.f || supported(0.f, cap.z - 3.f))
                top = cap.z;
            break;
        }
        if (!supported(0.f, hit.z + dz))
            break;
        top = hit.z + dz;
        if (capped && dz == 896.f)
            top = cap.z;
    }
    edge.top = top;
    if (supported(-40.f, hit.z))
        edge.sides += 1.f;
    if (supported(40.f, hit.z))
        edge.sides += 2.f;
}
}  // namespace NativeMods
