#pragma once

#include "TESShared/SnowSurface.h"
#include <array>
#include <vector>

namespace DynamicSnow
{
// ShadowLightShader's splat declaration, one interleaved stream of floats.
// Positions stay in cell space. Texture weights, UVs and vertex lighting
// come from the original triangles, including modded landscape painting.
struct Vertex
{
    enum
    {
        Position = 0,
        Normal = 3,
        Color = 6,
        UV = 10,
        Tangent = 12,
        Bitangent = 15,
        Layers = 18
    };
    float data[26];

    void Tilt(float dx, float dy)
    {
        data[Normal] -= dx * data[Normal + 2];
        data[Normal + 1] -= dy * data[Normal + 2];
        for (int axis : {Normal, Tangent, Bitangent})
        {
            float* v = data + axis;
            if (axis != Normal)
                v[2] += dx * v[0] + dy * v[1];
            float len = sqrtf(Square(v[0]) + Square(v[1]) + Square(v[2]));
            if (len > 0.001f)
            {
                v[0] /= len;
                v[1] /= len;
                v[2] /= len;
            }
        }
    }
};

struct Mesh
{
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;

    void Tri(unsigned a, unsigned b, unsigned c)
    {
        indices.push_back(a);
        indices.push_back(b);
        indices.push_back(c);
    }
};

struct Surface
{
    const Field& field;
    const Map& mask;
    int focusX, focusY;
    float depth;
    float reach = DefaultDistance;

    float FadeStart() const { return reach < DefaultDistance ? reach * 0.55f : reach - 700; }

    int Divisions(int x, int y) const
    {
        float r2 = Square(float(x + 64 - focusX)) + Square(float(y + 64 - focusY));
        if (r2 > Square(reach + 96) || !mask.HasSnow(x, y))
            return 1;
        if (field.Find(x >> 7, y >> 7))
        {
            if (r2 < Square(472))
                return Samples;
            if (r2 < Square(816))
                return 16;
            return r2 < Square(1600) ? 8 : 4;
        }
        if (r2 < Square(816) && !field.PlantsAt(x, y).current.empty())
            return r2 < Square(472) ? 16 : 8;
        return r2 < Square(672) ? 8 : r2 < Square(1184) ? 4 : r2 < Square(2048) ? 2 : 1;
    }

    // World-locked variations in the wind crust and the lip, independent
    // of framerate and of which cell supplied a shared edge.
    float Height(int x, int y, Vertex* vertex = nullptr) const
    {
        float r2 = Square(float(x - focusX)) + Square(float(y - focusY));
        if (r2 >= Square(reach))
            return 0;
        float amount = mask.Amount(x, y) * (1 - Smooth(Square(FadeStart()), Square(reach), r2));
        amount *= field.PlantsAt(x, y).Cover(x, y);
        if (amount <= 0)
            return 0;
        Mark mark = field.Filtered(x, y);
        float drift =
            0.98f + 0.09f * Wave(3u * x + 4u * y) + 0.055f * Wave(6u * x - 2u * y) + 0.028f * Wave(9u * x + 15u * y);
        float crust = Wave(63u * x + 37u * y) * Wave(21u * x - 45u * y);
        float pressed = Clamp(mark.depth);
        float height = depth * amount * drift * (1 - mark.depth + 0.25f * crust * fabsf(mark.depth) * (1 - pressed));
        if (!vertex)
            return height;
        vertex->data[2] += height;

        // Cool occlusion in compressed powder, dark wet slush under fire.
        float occlusion = amount * (0.15f + 0.37f * pressed + 0.32f * mark.heat);
        vertex->data[Vertex::Color] *= 1 - occlusion;
        vertex->data[Vertex::Color + 1] *= 1 - occlusion * 0.91f;
        vertex->data[Vertex::Color + 2] *= 1 - occlusion * 0.76f;
        return height;
    }

    void Normal(Vertex& v, int x, int y) const
    {
        float dx = (Height(x + Pitch, y) - Height(x - Pitch, y)) / (2 * Pitch);
        float dy = (Height(x, y + Pitch) - Height(x, y - Pitch)) / (2 * Pitch);
        if (dx || dy)
            v.Tilt(dx, dy);
    }
};

// Keep one packed mesh per visible quadrant. A step usually only changes
// one tile and its border. Reuse untouched vertices, normals and indices
// without adding a separate draw call per tile.
struct History
{
    struct Range
    {
        std::array<int, 5> divisions;
        unsigned vertex, count, index, size;
        unsigned revision;
        bool fading;
    };
    Range ranges[256]{};
    Mesh previous;
    int focusX = 0, focusY = 0;
    float time = 0;
};

struct Patch
{
    const Surface& surface;
    Mesh& mesh;
    const Vertex* source;
    int originX, originY;

    float Add(int tx, int ty, int sx, int sy)
    {
        Triangle t(tx, ty, sx / 128.f, sy / 128.f);
        const Vertex& a = source[t.a];
        const Vertex& b = source[t.b];
        const Vertex& c = source[t.c];
        Vertex v;
        for (int i = 0; i < 26; ++i)
            v.data[i] = t.Mix(a.data[i], b.data[i], c.data[i]);
        int x = originX + tx * TileSize + sx, y = originY + ty * TileSize + sy;
        float h = surface.Height(x, y, &v);
        if (sx == 0 || sx == TileSize || sy == 0 || sy == TileSize)
            surface.Normal(v, x, y);
        mesh.vertices.push_back(v);
        return h;
    }

    void Tile(int tx, int ty, const std::array<int, 5>& divisions)
    {
        int x = originX + tx * TileSize, y = originY + ty * TileSize;
        int n = divisions[0];
        int step = TileSize / n, row = n + 1;
        unsigned first = (unsigned)mesh.vertices.size();
        float heights[(Samples + 1) * (Samples + 1)];
        for (int j = 0; j <= n; ++j)
            for (int i = 0; i <= n; ++i)
                heights[j * row + i] = Add(tx, ty, i * step, j * step);

        // A finer neighbour supplies extra samples along the common edge.
        // Only the bordering small squares need a fan. Its centre lies on
        // the original diagonal, so even a sloping road keeps its height.
        const int* parts = divisions.data() + 1;
        for (int j = 0; j <= n; ++j)
        {
            for (int i = 0; i <= n; ++i)
            {
                int k = j * row + i;
                unsigned a = first + k;
                if (i && j && i < n && j < n)
                {
                    float dx = (heights[k + 1] - heights[k - 1]) / (2 * step);
                    float dy = (heights[k + row] - heights[k - row]) / (2 * step);
                    if (dx || dy)
                        mesh.vertices[a].Tilt(dx, dy);
                }
                if (i == n || j == n)
                    continue;
                unsigned b = a + 1, d = a + row, c = d + 1;
                int split[4] = {j == 0 ? parts[0] : 1, i == n - 1 ? parts[1] : 1, j == n - 1 ? parts[2] : 1,
                                i == 0 ? parts[3] : 1};
                if (split[0] > 1 || split[1] > 1 || split[2] > 1 || split[3] > 1)
                {
                    unsigned center = (unsigned)mesh.vertices.size();
                    Add(tx, ty, i * step + step / 2, j * step + step / 2);
                    surface.Normal(mesh.vertices.back(), x + i * step + step / 2, y + j * step + step / 2);
                    unsigned corner[5] = {a, b, c, d, a};
                    int cx[5] = {i, i + 1, i + 1, i, i}, cy[5] = {j, j, j + 1, j + 1, j};
                    for (int side = 0; side < 4; ++side)
                    {
                        unsigned prev = corner[side];
                        for (int p = 1; p < split[side]; ++p)
                        {
                            int delta = step * p / split[side];
                            unsigned next = (unsigned)mesh.vertices.size();
                            Add(tx, ty, cx[side] * step + (cx[side + 1] - cx[side]) * delta,
                                cy[side] * step + (cy[side + 1] - cy[side]) * delta);
                            mesh.Tri(center, prev, next);
                            prev = next;
                        }
                        mesh.Tri(center, prev, corner[side + 1]);
                    }
                }
                else if ((tx ^ ty) & 1)
                {
                    mesh.Tri(a, b, d);
                    mesh.Tri(d, b, c);
                }
                else
                {
                    mesh.Tri(a, b, c);
                    mesh.Tri(a, c, d);
                }
            }
        }
    }

    bool InTransition(int x, int y) const
    {
        float r2 = Square(float(x + 64)) + Square(float(y + 64));
        float start = surface.FadeStart();
        return (start <= 96 || r2 > Square(start - 96)) && r2 < Square(surface.reach + 96);
    }

    bool Update(History& history, bool reset)
    {
        bool moved = history.focusX != surface.focusX || history.focusY != surface.focusY;
        const Field& field = surface.field;
        bool rebuild[256]{};
        bool dirty = false;
        for (int i = 0; i < 256; ++i)
        {
            int x = originX + (i % 16) * TileSize, y = originY + (i / 16) * TileSize;
            int n = surface.Divisions(x, y);
            std::array<int, 5> divisions = {
                n, surface.Divisions(x, y - TileSize) / n, surface.Divisions(x + TileSize, y) / n,
                surface.Divisions(x, y + TileSize) / n, surface.Divisions(x - TileSize, y) / n};

            // Border normals read a sample on both sides. Also expire
            // tiles when a neighbour's last impression has faded away.
            unsigned revision = field.PlantsAt(x, y).revision;
            bool fading = false;
            for (int ty = (y >> 7) - 1; ty <= (y >> 7) + 1; ++ty)
                for (int tx = (x >> 7) - 1; tx <= (x >> 7) + 1; ++tx)
                    if (const auto* tile = field.Find(tx, ty))
                    {
                        unsigned stamp = tile->revisions[(y >> 7) - ty + 1][(x >> 7) - tx + 1];
                        if (stamp > revision)
                            revision = stamp;
                        fading |= stamp && field.now - tile->first >= field.lifetime * 0.25f;
                    }
            auto& range = history.ranges[i];
            rebuild[i] = reset || range.divisions != divisions || revision != range.revision ||
                         ((range.fading || fading) && history.time != field.now) ||
                         (moved && (InTransition(x - surface.focusX, y - surface.focusY) ||
                                    InTransition(x - history.focusX, y - history.focusY)));
            dirty |= rebuild[i];
            range.divisions = divisions;
            range.revision = revision;
            range.fading = fading;
        }
        history.focusX = surface.focusX;
        history.focusY = surface.focusY;
        history.time = field.now;
        if (!dirty)
            return false;

        mesh.vertices.clear();
        mesh.indices.clear();
        Mesh& old = history.previous;
        for (int i = 0; i < 256; ++i)
        {
            auto& range = history.ranges[i];
            unsigned first = unsigned(mesh.vertices.size()), index = unsigned(mesh.indices.size());
            if (rebuild[i])
                Tile(i % 16, i / 16, range.divisions);
            else
            {
                auto start = old.vertices.begin() + range.vertex;
                mesh.vertices.insert(mesh.vertices.end(), start, start + range.count);
                for (unsigned j = 0; j < range.size; ++j)
                    mesh.indices.push_back(old.indices[range.index + j] - range.vertex + first);
            }
            range.vertex = first;
            range.index = index;
            range.count = unsigned(mesh.vertices.size()) - first;
            range.size = unsigned(mesh.indices.size()) - index;
        }
        old.vertices.swap(mesh.vertices);
        old.indices.swap(mesh.indices);
        return true;
    }
};
}  // namespace DynamicSnow
