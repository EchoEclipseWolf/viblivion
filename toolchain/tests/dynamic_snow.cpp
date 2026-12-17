// Standalone regression tests for the LAND mask, contact field and mesh.
// c++ -std=c++14 -O2 -Isrc toolchain/tests/dynamic_snow.cpp -o build/dynamic_snow
#include "TESShared/SnowMesh.h"

#include <cstdio>
#include <cstdlib>
#include <map>
#include <utility>

namespace
{
using namespace DynamicSnow;

void Check(bool condition, const char* description)
{
    if (!condition)
    {
        std::fprintf(stderr, "Failed: %s\n", description);
        std::exit(1);
    }
}

bool Near(float a, float b) { return std::fabs(a - b) < 0.001f; }

void Materials()
{
    Check(Material("Landscape\\TerrainSnow01.dds", true) == 1, "Jerall powder");
    Check(Material("TerrainJMgrassDirtSnow.dds", true) < 1, "mixed snow is shallower");
    Check(Material("TerrainSnowStone01.dds", true) > 0, "thin snowy stone");
    Check(Material("TerrainJMgrassDirt_Snow02.dds", false) == 0, "grass with snow in the filename");
    Check(Material("JMRockSnow03.dds", true) == 0 && Material("JMIce.dds", true) == 0, "rock and ice");
    for (const char* name : {"RoadStone01.dds", "mods/SnowPATH.dds", "JMPath01.dds", "BrumaCobbleStone01.dds"})
        Check(Material(name, true) < 0, "path takes priority over snow material");
    Check(FireRadius("Fire\\FireOpenMedium.nif") > 0, "open fire");
    Check(!FireRadius("Fire/Torch.nif") && !FireRadius(nullptr), "other lights");
    Check(!FireRadius("campfireOff.nif") && !FireRadius("coldBonfire.nif"), "unlit fires stay cold");

    const float materials[9] = {1, -1, 0, 0, 0, 0, 0, 0, 0.5f};
    float layers[8] = {};
    Check(Cover(materials, layers).Amount() == 1, "default LAND texture");
    layers[7] = 0.5f;
    Check(Near(Cover(materials, layers).Amount(), 0.75f), "all eight layer slots and residual base texture");
    layers[0] = 0.4f;
    Check(Cover(materials, layers).Amount() == 0, "mixed road stays open");
    Check(Coverage{1, 1, 0, 0.35f}.Amount() == 0, "cliff face");

    Map mask{};
    Coverage snow[289], road[289];
    for (int i = 0; i < 289; ++i)
    {
        snow[i] = {1, 1, 0, 1};
        road[i] = {0, 0, 1, 1};
    }
    mask.Set(0, 0, snow);
    mask.Set(1, 0, road);
    mask.Set(0, 1, snow);
    mask.Set(1, 1, snow);
    Check(mask.Amount(1920, 384) == 1 && mask.Amount(2112, 384) == 0, "snow beside road");
    Check(mask.Amount(2016, 384) == 0 && mask.Amount(2048, 2048) == 0, "shared boundaries prefer paths");
    Check(mask.Amount(-1, 0) == 0 && mask.Amount(Grid * Quadrant, 0) == 0, "unloaded terrain");
    mask.Set(0, 0, snow);
    mask.Set(1, 0, nullptr);
    Check(mask.Amount(2048, 128) == 0, "streamed out quadrant");
}

void Contacts()
{
    Field f;
    f.lifetime = 10;
    f.Press(-128, -128, 100, -128, 32, 0.9f);
    for (int x = -128; x < 100; x += Pitch)
        Check(Near(f.Read(x, -128).depth, 0.9f), "gapless sweep across negative tile coordinates");
    f.Press(0, -128, 0, -128, 28, 0.55f);
    Check(Near(f.Read(0, -128).depth, 0.9f), "overlapping contacts do not fill or over-deepen");
    f.Press(0, -128, 0, -128, 44, 1, Pressure::Fire);
    Check(f.Read(0, -128).heat == 1 && f.Read(0, -128).depth == 1, "fire melts to ground level");
    f.now = 6.25f;
    Check(Near(f.Read(0, -128).heat, 0.5f), "gradual recovery");
    f.SetLifetime(20);
    Check(Near(f.Read(0, -128).heat, 0.5f), "lifetime change preserves partial recovery");
    f.now += 7.5f;
    Check(!f.Find(0, -1) && !f.Read(0, -128).heat, "expiry");
    f.SetLifetime(600);
    Check(!f.Read(0, -128).heat, "expired marks stay gone");
    f.SetLifetime(10);

    constexpr int wrap = Span * TileSize;
    f.Press(-32, 0, -32, 0, 15, 1);
    Check(!f.Read(wrap - 32, 0).depth, "ring slots are tagged with world coordinates");
    f.Press(wrap - 32, 0, wrap - 32, 0, 15, 1);
    Check(!f.Read(-32, 0).depth, "replacement clears stale samples");

    Trail trail;
    trail.Move(f, 0, 512, 0, 1, false, false);
    trail.Move(f, 80, 512, 0, 1, false, true);
    Check(f.Read(40, 512).depth > 0.7f, "moving leaves a trench");
    trail.Move(f, 512, 512, 0, 1, false, false);
    Check(!f.Read(256, 512).depth, "teleport leaves no connecting trench");
    for (int i = 0; i < 12; ++i)
    {
        f.now += 1;
        trail.Move(f, 512, 512, 0, 1, false, false);
    }
    Check(f.Read(520, 512).depth > 0.9f && f.Read(40, 512).depth == 0, "standing preserves only planted feet");

    Foot foot;
    foot.Contact(f, 256, 768, 40, 0, 1);
    Check(!f.Read(256, 768).depth, "raised foot leaves no print");
    foot.Contact(f, 256, 768, 9, 0, 1);
    Check(f.Read(256, 780).depth == 1, "planted contact extends along the boot");
    unsigned first = f.revision;
    foot.Contact(f, 256, 768, 9, 0, 1);
    Check(first == f.revision, "no per-frame stamping of idle feet");
    Foot hoof;
    hoof.Contact(f, 128, 768, 8, 0, 1, true);
    Check(f.Read(128, 768).depth == 1 && f.Read(128, 780).depth < 0.6f, "rounded hoof contact");
    Trail horse;
    horse.Move(f, 640, 768, 0, 1, true, false);
    for (int x : {628, 652})
        for (int y : {724, 808})
            Check(f.Read(x, y).depth > 0.9f, "horse fallback plants four feet");
    Check(!f.Read(640, 768).depth, "no imprint beneath a stationary horse's belly");
}

void Clearance()
{
    Map mask{};
    mask.x = -Quadrant;
    for (auto& cell : mask.cells)
        cell = {1, 1, 0, 1};
    Field field;
    field.SetLifetime(5);
    Surface s{field, mask, 0, 256, 48};
    // A wolf on its side, with the head lying across a tile boundary.
    for (int i = 0; i <= 8; ++i)
    {
        field.now = float(i);
        field.Press(-32, 256, 32, 320, 46, 1, Pressure::Body);
        field.Press(-32, 256, 4, 236, 34, 1, Pressure::Body);
        Check(!s.Height(-32, 256) && !s.Height(8, 280) && !s.Height(32, 320) && !s.Height(4, 236),
              "resting body stays clear after earlier tracks expire");
    }
    Check(!field.Read(0, 288).heat && field.Read(-68, 256).depth > 0 && !field.Read(-116, 256).depth,
          "body compresses cold snow with a local taper");
    field.now += 5;
    Check(s.Height(0, 288) > 32, "body impression recovers after removal");

    float untouched = s.Height(128, 256);
    field.AddPlant(-1, 256, 22);
    field.FinishPlants();
    unsigned revision = field.revision;
    field.AddPlant(-1, 256, 22);
    field.FinishPlants();
    Check(field.revision == revision && !field.Find(0, 2), "static plant needs no repeated footprint writes");
    Check(!s.Height(-8, 248) && !s.Height(8, 264) && s.Height(36, 256) > 0 && s.Height(36, 256) < 30 &&
              s.Height(128, 256) == untouched,
          "small plant tapers across four tiles at maximum depth");
    Check(field.PlantsAt(Span * TileSize, 256).Cover(Span * TileSize, 256) == 1, "plant doesn't repeat at ring wrap");
    field.Press(28, 256, 28, 256, 26, 1);
    Check(!s.Height(0, 256), "a nearby raised lip cannot cover a plant");
    field.FinishPlants();
    Check(field.revision > revision && s.Height(0, 256) > 32 && !s.Height(28, 256),
          "removed plant releases only its own clearance");
}

void Source(Vertex* vertices, int x)
{
    for (int i = 0; i < 289; ++i)
    {
        Vertex& vertex = vertices[i];
        vertex.data[0] = float(x + (i % 17) * TileSize);
        vertex.data[1] = float((i / 17) * TileSize);
        vertex.data[2] = float(((i % 17) ^ (i / 17)) & 1) * 48;
        vertex.data[Vertex::Normal + 2] = 1;
        vertex.data[Vertex::Tangent] = 1;
        vertex.data[Vertex::Bitangent + 1] = 1;
        vertex.data[Vertex::Color] = 1;
        vertex.data[Vertex::UV] = vertex.data[0] / TileSize;
        vertex.data[Vertex::Layers + 7] = vertex.data[1] / Quadrant;
    }
}

// Cancel oppositely wound edges. This detects cracks and T-junctions at
// changes in detail, including the seam between two separate LAND draws.
using Point = std::pair<int, int>;
using Edge = std::pair<Point, Point>;
void Topology(const Mesh& west, const Mesh& east)
{
    std::map<Edge, int> edges;
    std::map<Point, float> heights;
    for (const Mesh* mesh : {&west, &east})
    {
        long long twiceArea = 0;
        Check(mesh->indices.size() % 3 == 0, "triangle list");
        for (const auto& v : mesh->vertices)
        {
            Point p{int(v.data[0]), int(v.data[1])};
            auto inserted = heights.emplace(p, v.data[2]);
            Check(Near(inserted.first->second, v.data[2]), "every shared vertex has the same height");
            Check(Near(v.data[Vertex::UV], v.data[0] / TileSize) &&
                      Near(v.data[Vertex::Layers + 7], v.data[1] / Quadrant),
                  "UV and splat weight interpolation");
            float length = Square(v.data[3]) + Square(v.data[4]) + Square(v.data[5]);
            Check(Near(length, 1), "displaced normals stay normalized");
        }
        for (size_t i = 0; i < mesh->indices.size(); i += 3)
        {
            Point corners[3];
            for (int k = 0; k < 3; ++k)
            {
                unsigned index = mesh->indices[i + k];
                Check(index < mesh->vertices.size(), "indices in bounds");
                const auto& v = mesh->vertices[index];
                corners[k] = {int(v.data[0]), int(v.data[1])};
            }
            int area = 0;
            for (int k = 0; k < 3; ++k)
            {
                Point a = corners[k], b = corners[(k + 1) % 3];
                area += a.first * b.second - b.first * a.second;
                ++edges[{a, b}];
                --edges[{b, a}];
            }
            Check(area > 0, "original winding and nondegenerate triangles");
            twiceArea += area;
        }
        Check(twiceArea == 2 * Quadrant * Quadrant, "exact area of a quadrant");
    }
    for (const auto& edge : edges)
    {
        Point a = edge.first.first, b = edge.first.second;
        if (edge.second)
            Check((a.first == b.first && std::abs(a.first) == Quadrant) ||
                      (a.second == b.second && (a.second == 0 || a.second == Quadrant)),
                  "unmatched interior edge");
    }
}

void CheckCached(Patch& patch, History& cache, const char* description)
{
    patch.Update(cache, false);
    History fresh{};
    patch.Update(fresh, true);
    const Mesh& m = cache.previous;
    const Mesh& expected = fresh.previous;
    Check(m.indices == expected.indices && m.vertices.size() == expected.vertices.size() &&
              !std::memcmp(m.vertices.data(), expected.vertices.data(), m.vertices.size() * sizeof(Vertex)),
          description);
}

void Meshes()
{
    Map mask{};
    mask.x = -Quadrant;
    for (auto& cell : mask.cells)
        cell = {1, 1, 0, 1};
    // A band of cleared road crosses the boundary and the blast radius.
    for (int i = 0; i < Map::Width; ++i)
        mask.cells[Map::Width * 5 + i] = {0, 0, 1, 1};
    Field field;
    field.lifetime = 10;
    Surface s{field, mask, 0, 384, 34};
    Check(VisibleDistance(-1) == 50 && VisibleDistance(5010) == 5000, "distance limits");
    for (int d = 50; d <= MaxDistance; d += DistanceStep)
    {
        Check(VisibleDistance(d) == d, "50 unit ticks");
        s.reach = float(d);
        Check(s.Height(0, 384) > 0 && s.Height(d - 4, 384) > 0 && s.Height(d, 384) == 0, "visible radius and fade");
    }
    Check(s.Height(4500, 384) > 0 && s.Height(4500, 640) == 0, "extended mask keeps distant roads clear");
    s.focusY = 576;
    s.reach = DefaultDistance;
    field.Press(-400, 500, 32, 500, 28, 0.8f);
    field.Press(-8, 640, -8, 640, 110, 1, Pressure::Fire);
    Check(s.Height(-8, 640) == 0 && s.Height(8, 640) == 0, "road preserved inside fire");
    Check(s.Height(-128, 500) < s.Height(-128, 400) * 0.4f, "compressed snow is lower than adjacent powder");
    Check(s.Height(0, 1000) > 0 && s.Height(1600, 576) == 0, "far terrain returns to vanilla");
    Vertex left[289]{}, right[289]{};
    Source(left, -Quadrant);
    Source(right, 0);
    History a{}, b{};
    Mesh scratch;
    Patch west{s, scratch, left, -Quadrant, 0}, east{s, scratch, right, 0, 0};
    Check(west.Update(a, true) && east.Update(b, true), "initial mesh");
    Check(!west.Update(a, false) && !east.Update(b, false), "stationary terrain is cached");
    Topology(a.previous, b.previous);
    field.AddPlant(-12, 384, 46);
    field.FinishPlants();
    CheckCached(east, b, "flora refreshes the adjacent quadrant across a seam");
    west.Update(a, false);
    Topology(a.previous, b.previous);
    field.FinishPlants();
    CheckCached(east, b, "harvest refreshes the adjacent quadrant");
    west.Update(a, false);
    for (const auto& v : b.previous.vertices)
    {
        if (v.data[1] != 640)
            continue;
        int x = int(v.data[0]) % 256;
        float height = float(std::abs(x - 128)) * 48 / 128;
        Check(Near(v.data[2], height) && v.data[Vertex::Color] == 1, "no path height or tint changes");
    }
    for (int i = 0; i <= 12; ++i)
    {
        field.now = float(i);
        s.focusX = i * 96 - 128;
        s.focusY = i * 32 + 576;
        if (i == 2)
            field.Press(180, 840, 196, 860, 35, 1);
        CheckCached(east, b, "cached mesh matches a fresh build while moving and recovering");
    }
    west.Update(a, false);
    Topology(a.previous, b.previous);
    // Snap one dot onto each side of a tile border and its shared corner.
    // With a fixed camera only the contact and seam invalidation can fire.
    s.focusX = 96;
    s.focusY = 1000;
    for (int i = -2 * Pitch; i <= 2 * Pitch; i += Pitch)
        for (int j = -2 * Pitch; j <= 2 * Pitch; j += Pitch)
        {
            field.Press(float(i), float(1024 + j), float(i), float(1024 + j), 2, 1);
            CheckCached(east, b, "changes refresh shared heights and normals at fixed focus");
        }
}
}  // namespace

int main()
{
    Materials();
    Contacts();
    Clearance();
    Meshes();
    std::puts("Dynamic snow tests passed");
}
