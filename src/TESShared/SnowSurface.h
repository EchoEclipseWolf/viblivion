#pragma once

// World-space compaction and the landscape material mask. Independent of scene
// objects so a trail can cross LAND quadrants without retaining streamed cells.
#include <cmath>
#include <cstdint>
#include <memory>
#include <cstring>
#include <initializer_list>
#include <vector>

namespace DynamicSnow
{
// Each LAND quadrant has 16x16 squares of 128 world units.
constexpr int TileSize = 128;
constexpr int Quadrant = 16 * TileSize;
constexpr int Pitch = 4;
constexpr int Samples = TileSize / Pitch;
constexpr int Span = 32;
constexpr int DistanceStep = 50;
constexpr int DefaultDistance = 1550;
constexpr int MaxDistance = 5000;
constexpr int Radius = (MaxDistance + TileSize + Quadrant - 1) / Quadrant;
constexpr int Grid = 2 * Radius + 1;

inline int VisibleDistance(int units)
{
    if (units <= DistanceStep)
        return DistanceStep;
    if (units >= MaxDistance)
        return MaxDistance;
    return (units + DistanceStep / 2) / DistanceStep * DistanceStep;
}
constexpr float MinSnowWeight = 0.37f;
constexpr float ClearPathWeight = 0.39f;

inline float Clamp(float value, float low = 0, float high = 1)
{
    return value < low ? low : value > high ? high : value;
}

inline float Smooth(float start, float end, float value)
{
    float t = Clamp((value - start) / (end - start));
    return t * t * (3 - 2 * t);
}

inline float Square(float value) { return value * value; }

// A small, periodic table keeps the same ridges on shared vertices even
// far from the origin and avoids evaluating trig at every normal sample.
inline float Wave(unsigned phase)
{
    struct Waves
    {
        float values[1024];
        Waves()
        {
            for (int i = 0; i < 1024; ++i)
                values[i] = sinf(i * (6.2831853f / 1024));
        }
    };
    static const Waves waves;
    return waves.values[phase & 1023];
}

inline void Basename(const char* file, char (&name)[260])
{
    int n = 0;
    for (const char* c = file; c && *c && n < 259; ++c)
    {
        if (*c == '/' || *c == '\\')
            n = 0;
        else
            name[n++] = *c >= 'A' && *c <= 'Z' ? *c + ('a' - 'A') : *c;
    }
    name[n] = 0;
}

// Negative values denote a cleared path. Mixed snow has less depth than
// powder, but contributes its full weight to the snow coverage test.
inline float Material(const char* file, bool snow)
{
    char name[260];
    Basename(file, name);
    if (strstr(name, "road") || strstr(name, "path") || strstr(name, "cobble") || strstr(name, "pav") ||
        strstr(name, "trail") || strstr(name, "brick") || strstr(name, "stair"))
        return -1;
    if (strstr(name, "rock") || strstr(name, "ice") || strstr(name, "gravel"))
        return 0;
    if (!snow)
        return 0;
    if (strstr(name, "stone"))
        return 0.42f;
    if (strstr(name, "grass") || strstr(name, "dirt"))
        return 0.75f;
    return 1;
}

// Avoid treating every orange light in a settlement as an open fire.
inline float FireRadius(const char* file)
{
    char name[260];
    Basename(file, name);
    if ((!strstr(name, "fireopen") && !strstr(name, "campfire") && !strstr(name, "bonfire")) || strstr(name, "off") ||
        strstr(name, "unlit") || strstr(name, "cold"))
        return 0;
    return strstr(name, "small") ? 76.f : strstr(name, "large") ? 142.f : 110.f;
}

struct Coverage
{
    float snow = 0, depth = 0, path = 0;
    float up = 1;

    void Add(float material, float weight)
    {
        if (material < 0)
            path += weight;
        else if (material > 0)
        {
            snow += weight;
            depth += weight * material;
        }
    }

    float Amount() const
    {
        return Smooth(MinSnowWeight, 0.98f, snow) * (1 - Smooth(0, ClearPathWeight, path)) * Smooth(0.52f, 0.87f, up) *
               Clamp(depth);
    }

    void Intersect(const Coverage& other)
    {
        if (other.snow < snow)
            snow = other.snow;
        if (other.depth < depth)
            depth = other.depth;
        if (other.path > path)
            path = other.path;
        if (other.up < up)
            up = other.up;
    }
};

inline Coverage Cover(const float* materials, const float* layers)
{
    Coverage c;
    float remaining = 1;
    for (int i = 0; i < 8; ++i)
    {
        float weight = Clamp(layers[i]);
        c.Add(materials[i + 1], weight);
        remaining -= weight;
    }
    c.Add(materials[0], Clamp(remaining));
    return c;
}

// Interpolate over the same alternating diagonals as TESObjectLAND.
struct Triangle
{
    int a, b, c;
    float u, v;

    Triangle(int x, int y, float fx, float fy, int stride = 17)
    {
        int i = x + y * stride;
        bool flip = ((x ^ y) & 1) != 0;
        if (flip)
            fx = 1 - fx;
        a = i + int(flip);
        c = i + stride + 1 - int(flip);
        b = fx > fy ? i + 1 - int(flip) : i + stride + int(flip);
        u = fabsf(fx - fy);
        v = fx > fy ? fy : fx;
    }

    float Mix(float x, float y, float z) const { return x + u * (y - x) + v * (z - x); }
};

// The surrounding landscape quadrants share one vertex grid. LAND
// can paint a different blend on either side of the same edge. Accept
// only the snow both sides agree on, giving cleared ground priority.
struct Map
{
    int x, y;
    static constexpr int Width = Grid * 16 + 1;
    Coverage cells[Width * Width];

    void Set(int qx, int qy, const Coverage* mask)
    {
        for (int j = 0; j <= 16; ++j)
            for (int i = 0; i <= 16; ++i)
            {
                Coverage& dest = cells[(qy * 16 + j) * Width + qx * 16 + i];
                Coverage value = mask ? mask[j * 17 + i] : Coverage{};
                if ((!i && qx) || (!j && qy))
                    dest.Intersect(value);
                else
                    dest = value;
            }
    }

    bool HasSnow(int wx, int wy) const
    {
        int i = (wx - x) >> 7, j = (wy - y) >> 7;
        if (unsigned(i) >= Width - 1 || unsigned(j) >= Width - 1)
            return false;
        const Coverage* row = &cells[j * Width + i];
        return row[0].snow > MinSnowWeight || row[1].snow > MinSnowWeight || row[Width].snow > MinSnowWeight ||
               row[Width + 1].snow > MinSnowWeight;
    }

    float Amount(int wx, int wy) const
    {
        int i = (wx - x) >> 7, j = (wy - y) >> 7;
        if (unsigned(i) >= Width - 1 || unsigned(j) >= Width - 1)
            return 0;
        float u = (wx & 127) / 128.f, v = (wy & 127) / 128.f;
        const Coverage& a = cells[j * Width + i];
        const Coverage& b = cells[j * Width + i + 1];
        const Coverage& c = cells[j * Width + i + Width];
        const Coverage& d = cells[j * Width + i + Width + 1];
        // Round off the corners of the painted mask without extending
        // snow onto an exposed triangle or across a designated path.
        Triangle t(i, j, u, v, Width);
        float path = t.Mix(cells[t.a].path, cells[t.b].path, cells[t.c].path);
        float snow = t.Mix(cells[t.a].snow, cells[t.b].snow, cells[t.c].snow);
        if (path >= ClearPathWeight || snow <= MinSnowWeight)
            return 0;
        float wa = (1 - u) * (1 - v), wb = u * (1 - v), wc = (1 - u) * v, wd = u * v;
        Coverage result;
        result.snow = 0.5f * (snow + a.snow * wa + b.snow * wb + c.snow * wc + d.snow * wd);
        result.depth = a.depth * wa + b.depth * wb + c.depth * wc + d.depth * wd;
        result.up = a.up * wa + b.up * wb + c.up * wc + d.up * wd;
        result.path = 0.5f * (path + a.path * wa + b.path * wb + c.path * wc + d.path * wd);
        return result.Amount() * Smooth(MinSnowWeight, 0.57f, snow) * (1 - Smooth(0.27f, ClearPathWeight, path));
    }
};

struct Mark
{
    float depth = 0;  // fraction pressed down, negative for a raised lip
    float heat = 0;
    float time = 0;
};

// Flora limits the height of the bank itself. Keep it separate from dated
// footprints so a stationary plant doesn't continually retessellate the snow
// or leave a dark crater after harvesting.
struct Plant
{
    int x, y, radius;

    bool operator==(const Plant& other) const { return x == other.x && y == other.y && radius == other.radius; }
};

struct PlantTile
{
    std::vector<Plant> current, pending;
    unsigned revision = 0;

    float Cover(int x, int y) const
    {
        float cover = 1;
        for (const Plant& plant : current)
        {
            float r2 = Square(float(x - plant.x)) + Square(float(y - plant.y));
            if (r2 < Square(float(plant.radius)))
            {
                float taper = Smooth(plant.radius * 0.28f, float(plant.radius), sqrtf(r2));
                if (taper < cover)
                    cover = taper;
            }
        }
        return cover;
    }
};

enum class Pressure { Step, Fire, Body };

struct Field
{
    struct Tile
    {
        int x, y;
        float first, last;
        // Only wake a neighbouring mesh when it can see the edit. The
        // normal and its filtered contact each sample one pitch away.
        unsigned revisions[3][3];
        Mark marks[Samples][Samples];

        void Touch(int wx, int wy, unsigned revision)
        {
            int u = wx & (TileSize - 1), v = wy & (TileSize - 1);
            for (int j = v <= 2 * Pitch ? 0 : 1; j <= (v >= TileSize - 2 * Pitch ? 2 : 1); ++j)
                for (int i = u <= 2 * Pitch ? 0 : 1; i <= (u >= TileSize - 2 * Pitch ? 2 : 1); ++i)
                    revisions[j][i] = revision;
        }
    };

    // The slot is reused only on a write and only for the matching world
    // coordinates. Empty terrain and untouched tiles allocate no samples.
    std::unique_ptr<Tile> tiles[Span][Span];
    PlantTile plants[Span][Span];
    float now = 0;
    float lifetime = 100;
    unsigned revision = 1;

    const PlantTile& PlantsAt(int x, int y) const { return plants[(y >> 7) & (Span - 1)][(x >> 7) & (Span - 1)]; }

    void AddPlant(int x, int y, float boundRadius)
    {
        // Leave room for a line of sight over the bank even for tiny mushrooms.
        Plant plant{x, y, int(Clamp(62 + 0.4f * boundRadius, 68, 104))};
        int extent = plant.radius + Pitch; // include neighbouring normal samples
        for (int j = (y - extent) >> 7; j <= (y + extent) >> 7; ++j)
            for (int i = (x - extent) >> 7; i <= (x + extent) >> 7; ++i)
                plants[j & (Span - 1)][i & (Span - 1)].pending.push_back(plant);
    }

    void FinishPlants()
    {
        for (auto& row : plants)
            for (auto& tile : row)
            {
                if (tile.current != tile.pending)
                {
                    tile.current.swap(tile.pending);
                    tile.revision = ++revision;
                }
                tile.pending.clear();
            }
    }

    // Preserve the fraction already filled in on a live settings change.
    // Scaling sample ages also keeps expired prints from coming back.
    void SetLifetime(float seconds)
    {
        if (seconds == lifetime)
            return;
        float ratio = seconds / lifetime;
        auto rescale = [&](float time) { return now - (now - time) * ratio; };
        for (auto& row : tiles)
            for (auto& tile : row)
                if (tile)
                {
                    tile->first = rescale(tile->first);
                    tile->last = rescale(tile->last);
                    for (auto& line : tile->marks)
                        for (Mark& mark : line)
                            mark.time = rescale(mark.time);
                }
        lifetime = seconds;
        ++revision;
    }

    const Tile* Find(int x, int y) const
    {
        const Tile* tile = tiles[y & (Span - 1)][x & (Span - 1)].get();
        return tile && tile->x == x && tile->y == y && now - tile->last < lifetime ? tile : nullptr;
    }

    Mark Faded(Mark mark) const
    {
        float age = (now - mark.time) / lifetime;
        float keep = 1 - Smooth(0.25f, 1, age);
        mark.depth *= keep;
        mark.heat *= keep;
        return mark;
    }

    Mark Read(int x, int y) const
    {
        const Tile* tile = Find(x >> 7, y >> 7);
        if (!tile)
            return {};
        return Faded(tile->marks[(y & 127) / Pitch][(x & 127) / Pitch]);
    }

    Mark Filtered(int x, int y) const
    {
        Mark mark = Read(x, y);
        // Round the transition from packed snow to the pushed-up lip.
        // Keep the impact center and the unwritten terrain intact.
        if (mark.depth != 0 && mark.depth < 0.99f)
        {
            float sum = Read(x + Pitch, y).depth + Read(x - Pitch, y).depth + Read(x, y + Pitch).depth +
                        Read(x, y - Pitch).depth;
            mark.depth = 0.52f * mark.depth + 0.12f * sum;
        }
        return mark;
    }

    void Write(int x, int y, float depth, float heat)
    {
        int tx = x >> 7, ty = y >> 7;
        auto& slot = tiles[ty & (Span - 1)][tx & (Span - 1)];
        if (!slot || slot->x != tx || slot->y != ty)
        {
            slot.reset(new Tile{});
            slot->x = tx;
            slot->y = ty;
            slot->first = now;
        }
        else if (now - slot->last >= lifetime)
            slot->first = now;
        Mark& sample = slot->marks[(y & 127) / Pitch][(x & 127) / Pitch];
        Mark old = Faded(sample);
        // A boot punches through a rim. A later rim cannot plug a trench.
        bool deeper = depth > 0 ? depth >= old.depth : old.depth <= 0 && depth <= old.depth;
        if (!deeper && heat <= old.heat)
            return;
        Mark next{deeper ? depth : old.depth, heat > old.heat ? heat : old.heat, now};
        if (sample.depth == next.depth && sample.heat == next.heat && sample.time == now)
            return;
        sample = next;
        slot->last = now;
        slot->Touch(x, y, revision);
    }

    // A swept capsule avoids gaps at low frame rates. Repeated contacts
    // take the deepest imprint rather than adding depth every frame.
    void Press(float x, float y, float endX, float endY, float radius, float strength, Pressure kind = Pressure::Step)
    {
        ++revision;
        const bool fire = kind == Pressure::Fire;
        const float dx = endX - x, dy = endY - y;
        const float length2 = dx * dx + dy * dy;
        const float inv = length2 > 0 ? 1 / length2 : 0;
        const float border = kind == Pressure::Body ? radius + 32 : radius * 1.7f;
        const int left = int(floorf(((dx < 0 ? endX : x) - border) / Pitch)) * Pitch;
        const int bottom = int(floorf(((dy < 0 ? endY : y) - border) / Pitch)) * Pitch;
        const float right = (dx < 0 ? x : endX) + border;
        const float top = (dy < 0 ? y : endY) + border;
        for (int j = bottom; j <= top; j += Pitch)
            for (int i = left; i <= right; i += Pitch)
            {
                float t = Clamp(((i - x) * dx + (j - y) * dy) * inv);
                float dist = Square(i - x - t * dx) + Square(j - y - t * dy);
                if (dist >= border * border)
                    continue;
                if (kind == Pressure::Body)
                {
                    // A resting body packs a broader floor without kicking up a lip.
                    float taper = Smooth(0.46f * radius, border, sqrtf(dist));
                    if (taper < 1)
                        Write(i, j, strength * (1 - taper), 0);
                    continue;
                }
                // Chunks of crust break off asymmetrically along the rim.
                // Use world coordinates so retracing a step cannot churn
                // a fresh random pattern every frame.
                float clump = Wave(11u * i - 7u * j) * Wave(5u * i + 21u * j);
                float variation = 1 + 0.10f * clump + 0.06f * Wave(32u * i + 13u * j);
                float d = sqrtf(dist) / radius * variation;
                float core = 1 - Smooth(fire ? 0.38f : 0.32f, 1, d);
                float lip = 1 - Smooth(0, 0.35f, fabsf(d - 1.055f));
                float amount = strength * (core - (fire ? 0.045f : 0.19f + 0.07f * clump) * lip);
                if (fabsf(amount) > 0.001f)
                    Write(i, j, amount, fire ? core : 0);
            }
    }
};

struct Foot
{
    float x = 0, y = 0, time = 0, pressure = 0;

    void Contact(Field& field, float px, float py, float height, float heading, float scale, bool hoof = false)
    {
        // The foot bone is at ankle height. A swinging foot skims the
        // powder before the sole is fully planted.
        float force = 1 - Smooth(11, hoof ? 25.f : 33.f, height / scale);
        if (force < 0.25f)
        {
            pressure = 0;
            return;
        }
        if (Square(px - x) + Square(py - y) < Square(3 * scale) && force <= pressure + 0.05f &&
            field.now - time < field.lifetime * 0.2f)
            return;
        x = px;
        y = py;
        time = field.now;
        pressure = force;
        float dx = sinf(heading) * scale, dy = cosf(heading) * scale;
        float toe = hoof ? 2.f : 13.f;
        field.Press(x - 2 * dx, y - 2 * dy, x + toe * dx, y + toe * dy, 13 * scale, force);
    }
};

struct Trail
{
    float x = 0, y = 0, stride = 0, last = 0;
    int side = 1;
    bool planted = false;

    void Move(Field& field, float px, float py, float heading, float scale, bool hoof, bool running,
              bool animated = false)
    {
        float dx = px - x, dy = py - y;
        float length = sqrtf(dx * dx + dy * dy);
        if (!planted || length > 96 * scale || field.now - last >= field.lifetime * 0.2f)
        {
            last = field.now;
            x = px;
            y = py;
            stride = 0;
            planted = true;
            if (animated)
                return;
            float sx = cosf(heading) * scale, sy = -sinf(heading) * scale;
            for (int s : {-1, 1})
            {
                float bx = x + s * (hoof ? 13 : 8) * sx, by = y + s * (hoof ? 13 : 8) * sy;
                if (hoof)
                {
                    for (int offset : {-44, 40})
                        field.Press(bx - offset * sy, by + offset * sx, bx - offset * sy, by + offset * sx, 13 * scale,
                                    1);
                }
                else
                    field.Press(bx, by, bx - 8 * sy, by + 8 * sx, 14 * scale, 0.97f);
            }
            return;
        }
        if (length < 2)
            return;
        last = field.now;
        dx /= length;
        dy /= length;
        float sweep = running ? 0.72f : 0.56f;
        if (animated)
            sweep -= 0.12f;
        field.Press(x, y, px, py, (hoof ? 38 : 34) * scale, hoof ? 0.42f : sweep);
        if (animated)
        {
            x = px;
            y = py;
            return;
        }
        float step = (hoof ? 46 : running ? 94 : 58) * scale;
        // Keep a fraction of a step when the gait changes.
        for (float t = (1 - stride) * step; t <= length; t += step)
        {
            float offset = side * (hoof ? 14 : 8 + 2 * Wave(int(x + t * dx) * 7u + int(y + t * dy) * 5u)) * scale;
            float bx = x + t * dx + offset * dy, by = y + t * dy - offset * dx;
            float half = (hoof ? 2 : 8) * scale;
            field.Press(bx - half * dx, by - half * dy, bx + half * dx, by + half * dy, 12 * scale, 1);
            side = -side;
        }
        stride = fmodf(stride + length / step, 1.f);
        x = px;
        y = py;
    }
};
}  // namespace DynamicSnow
