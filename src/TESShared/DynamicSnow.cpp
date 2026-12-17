#ifdef VIBLIVION
#include "TESShared/DynamicSnow.h"
#include "TESShared/SnowMesh.h"

#include <atomic>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TES.h"
#include "TESShared/TESFlora.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESObjectCELL.h"
#include "RHI/RHI.h"
#include "RenderThread.h"

namespace DynamicSnow
{
static SettingT<INISettingCollection> enabled("bDynamicSnow:Landscape", true);
static SettingT<INISettingCollection> depthSetting("fDynamicSnowDepth:Landscape", 34.f);
static SettingT<INISettingCollection> lifeSetting("fDynamicSnowLifetime:Landscape", 100.f);

static SettingT<INISettingCollection> distanceSetting("iDynamicSnowDistance:Landscape", DefaultDistance);

int Distance() { return VisibleDistance(distanceSetting.uValue.i); }
void AdjustDistance(int direction) { distanceSetting.uValue.i = VisibleDistance(Distance() + direction * DistanceStep); }

bool Enabled() { return enabled.uValue.b && depthSetting.uValue.f > 0; }
float Depth() { return Clamp(depthSetting.uValue.f, 0, 48); }
float Lifetime() { return Clamp(lifeSetting.uValue.f, 5, 600); }

void Toggle()
{
    enabled.uValue.b = !Enabled();
    if (Depth() <= 0)
        depthSetting.uValue.f = 34;
}

void AdjustDepth(int direction) { depthSetting.uValue.f = Clamp(Depth() + direction * 2, 2, 48); }

void AdjustLifetime(int direction) { lifeSetting.uValue.f = Clamp(Lifetime() + direction * 5, 5, 600); }

struct SnowData
{
    unsigned id;
    int x, y;
    Coverage mask[LandVertexCount];
};

static constexpr const char* key = "Viblivion.Snow";
static std::atomic<unsigned> nextId{0};

// Keep just the material classification on the render object. Neither the
// renderer nor the trail history borrows pointers to streamed LAND records.
void Attach(NiGeometry* geometry, TESLandTexture* base, TESLandTexture* const* layers, float* const* weights)
{
    if (!geometry || !layers || !weights || !geometry->GetModelData() || !geometry->GetModelData()->GetVertices() ||
        geometry->GetModelData()->GetVertexCount() != LandVertexCount || geometry->GetExtraData(key))
        return;
    float materials[9]{};
    bool snow = false;
    for (int i = 0; i < 9; ++i)
    {
        TESLandTexture* t = i == 0 ? base : layers[i - 1];
        if (t)
            materials[i] = Material(t->GetTextureName(), t->GetHavokMaterialType() == MT_SNOW);
        snow |= materials[i] > 0;
    }
    if (!snow)
        return;
    auto* data = new SnowData;
    data->id = ++nextId;
    NiPoint3 origin = geometry->GetTranslate() + geometry->GetModelData()->GetVertices()[0];
    data->x = int(origin.x);
    data->y = int(origin.y);
    auto* normals = geometry->GetModelData()->GetNormals();
    for (int i = 0; i < LandVertexCount; ++i)
    {
        data->mask[i] = Cover(materials, weights[i]);
        if (normals)
            data->mask[i].up = normals[i].z;
    }
    NiPointer<NiBinaryExtraData> extra = new NiBinaryExtraData(sizeof(SnowData), reinterpret_cast<char*>(data));
    if (!geometry->AddExtraData(key, extra))
        return;
    NiBound& bound = geometry->GetModelData()->GetBound();
    bound.SetRadius(bound.GetRadius() + 80);
}

static const SnowData* Data(NiGeometry* geometry)
{
    auto* extra = geometry ? geometry->GetExtraData(key) : nullptr;
    if (!extra || !extra->IsKindOf(&NiBinaryExtraData::ms_RTTI))
        return nullptr;
    UInt32 size;
    char* bytes;
    static_cast<NiBinaryExtraData*>(extra)->GetValue(size, bytes);
    return size == sizeof(SnowData) ? reinterpret_cast<const SnowData*>(bytes) : nullptr;
}

struct Buffers
{
    rhi::VertexBuffer* vb = nullptr;
    rhi::IndexBuffer* ib = nullptr;
    unsigned vertexBytes = 0, indexBytes = 0;
    unsigned vertices = 0, triangles = 0;
    unsigned id = 0, revision = 0;
    History history;
    Vertex source[LandVertexCount];

    ~Buffers()
    {
        if (vb)
            vb->Release();
        if (ib)
            ib->Release();
    }

    bool Load(NiGeometryBufferData* buffer)
    {
        auto* chip = buffer->GetVBChip(0);
        if (!chip || !chip->GetVB() || chip->GetSize() < sizeof(source))
            return false;
        void* bytes = nullptr;
        if (chip->GetVB()->Lock(chip->GetOffset(), sizeof(source), &bytes, D3DLOCK_READONLY) != D3D_OK)
            return false;
        memcpy(source, bytes, sizeof(source));
        return chip->GetVB()->Unlock() == D3D_OK;
    }

    template <class Buffer> static bool Upload(Buffer* buffer, const void* data, unsigned bytes)
    {
        void* dest = nullptr;
        if (buffer->Lock(0, bytes, &dest, D3DLOCK_DISCARD) != D3D_OK)
            return false;
        memcpy(dest, data, bytes);
        return buffer->Unlock() == D3D_OK;
    }

    bool Store(rhi::Device* device, const Mesh& mesh)
    {
        unsigned v = unsigned(mesh.vertices.size() * sizeof(Vertex));
        unsigned i = unsigned(mesh.indices.size() * sizeof(uint32_t));
        constexpr DWORD usage = D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY;
        if (!vb || v > vertexBytes)
        {
            if (vb)
                vb->Release();
            vb = nullptr;
            vertexBytes = v + v / 3;
            if (device->CreateVertexBuffer(vertexBytes, usage, 0, D3DPOOL_DEFAULT, &vb, nullptr) != D3D_OK)
                return false;
        }
        if (!ib || i > indexBytes)
        {
            if (ib)
                ib->Release();
            ib = nullptr;
            indexBytes = i + i / 3;
            if (device->CreateIndexBuffer(indexBytes, usage, D3DFMT_INDEX32, D3DPOOL_DEFAULT, &ib, nullptr) != D3D_OK)
                return false;
        }
        vertices = unsigned(mesh.vertices.size());
        triangles = unsigned(mesh.indices.size() / 3);
        return Upload(vb, mesh.vertices.data(), v) && Upload(ib, mesh.indices.data(), i);
    }
};

struct Walker
{
    unsigned form = 0, frame = 0;
    Trail trail;
    Foot feet[4];
};

struct State
{
    TESWorldSpace* world = nullptr;
    int x = 0, y = 0;
    float depth = 0;
    float reach = DefaultDistance;
    double clock = 0;
    float nextScan = 0, nextStaticScan = 0;
    unsigned frame = 0;
    Field field;
    Map mask{};
    unsigned quadrants[Grid][Grid]{};
    Walker actors[48];
    std::unique_ptr<Buffers> cache[Grid][Grid];
    Mesh scratch;

    void Invalidate()
    {
        for (auto& row : cache)
            for (auto& gpu : row)
                if (gpu)
                    gpu->revision = 0;
    }
};

static std::unique_ptr<State> state;
struct Hit
{
    NiPoint3 position;
    float radius;
    bool fire;
};
static Hit hits[32];
static int pending;

void Reset()
{
    if (state)
    {
        // A save can be loaded outside the normal per-frame update.
        RenderThreadTouch(RT_TOUCH_GENERAL);
        state.reset();
    }
    pending = 0;
}

// Simulation can overlap rendering. Only queue impacts here. Update consumes
// them at the same synchronization point as actor transforms.
void Impact(const NiPoint3& position, float area, bool fire)
{
    if (pending < 32)
        hits[pending++] = {position, 46.f + 86.f * Clamp(area / 15.f), fire};
}

static bool OnLand(const NiPoint3& pos, float tolerance)
{
    TESObjectCELL* cell = tes->GetGridCellCell(int(floorf(pos.x / 4096)), int(floorf(pos.y / 4096)));
    TESObjectLAND* land = cell && cell->GetState() == TESObjectCELL::CS_ATTACHED ? cell->GetLand() : nullptr;
    float ground;
    return land && land->GetLandHeight(pos, ground) && fabsf(ground - pos.z) <= tolerance;
}

// The reference origin can be well above LAND, or several feet away from
// the head after a ragdoll slides. Test each joint against the local slope.
static void PressBody(State& s, Actor* actor, NiAVObject* root)
{
    const NiPoint3& pos = actor->GetLocationOnReference();
    float scale = Clamp(actor->GetScale(), 0.6f, 1.6f);
    float tolerance = s.depth + 18 * scale;
    auto joint = [&](char* name) -> const NiPoint3* {
        NiAVObject* bone = actor->GetActorBone(root, name);
        if (!bone)
            return nullptr;
        const NiPoint3& p = bone->GetWorldTranslate();
        if (!((p - pos).SqrLength() <= Square(240 * scale)) || !OnLand(p, tolerance))
            return nullptr;
        return &p;
    };
    auto press = [&](const NiPoint3* a, const NiPoint3* b, float radius) {
        if (!b)
            return;
        if (!a)
            a = b;
        if (s.mask.HasSnow(int(a->x), int(a->y)) || s.mask.HasSnow(int(b->x), int(b->y)))
            s.field.Press(a->x, a->y, b->x, b->y, radius * scale, 1, Pressure::Body);
    };

    const NiPoint3* hips = joint("Bip01 Pelvis");
    const NiPoint3* chest = joint("Bip01 Spine1");
    if (!chest)
        chest = joint("Bip01 Spine");
    const NiPoint3* head = joint("Bip01 Head");
    if (hips || chest || head)
    {
        press(hips, chest ? chest : hips, 52);
        press(chest ? chest : hips, head, 46);
        press(hips, joint("Bip01 L Foot"), 34);
        press(hips, joint("Bip01 R Foot"), 34);
        press(chest, joint("Bip01 L Hand"), 34);
        press(chest, joint("Bip01 R Hand"), 34);
        return;
    }

    // Some creature and modded skeletons don't expose the biped joints.
    const NiBound& bound = root->GetWorldBound();
    const NiPoint3& center = bound.GetCenter();
    if ((center - pos).SqrLength() < Square(192 * scale) && OnLand(center, tolerance))
        press(nullptr, &center, Clamp(bound.GetRadius() / scale + 24, 52, 116));
    else if (OnLand(pos, tolerance))
        press(nullptr, &pos, 60);
}

// Include bodies which have already left the high-process walking list.
// Only retain world coordinates, never references into streamed cells.
static void GatherNearby(State& s)
{
    if (s.field.now < s.nextScan)
        return;
    s.nextScan = s.field.now + 0.25f;
    bool stationary = s.field.now >= s.nextStaticScan;
    if (stationary)
        s.nextStaticScan = s.field.now + 1;
    constexpr int reach = 1280;
    for (int y = (s.y - reach) >> 12; y <= (s.y + reach) >> 12; ++y)
        for (int x = (s.x - reach) >> 12; x <= (s.x + reach) >> 12; ++x)
        {
            TESObjectCELL* cell = tes->GetGridCellCell(x, y);
            if (!cell || cell->GetState() != TESObjectCELL::CS_ATTACHED)
                continue;
            for (auto* node = cell->GetRefList(); node; node = node->m_pkNext)
            {
                TESObjectREFR* ref = node->m_item;
                auto* base = ref ? ref->GetObjectReference() : nullptr;
                if (!base || ref->GetDeleted() || ref->GetDisabled())
                    continue;
                bool actor = ref->IsActor();
                auto type = base->GetFormType();
                if (!actor && (!stationary || (type != FLOR_ID && type != LIGH_ID && type != ACTI_ID && type != STAT_ID)))
                    continue;
                const NiPoint3& p = ref->GetLocationOnReference();
                if (Square(p.x - s.x) + Square(p.y - s.y) > Square(reach))
                    continue;
                NiAVObject* root = ref->Get3D();
                if (!root)
                    continue;
                if (actor)
                {
                    Actor* body = static_cast<Actor*>(ref);
                    if (body->IsDead(false) || body->IsKnockedOut())
                        PressBody(s, body, root);
                    continue;
                }
                if (type == FLOR_ID)
                {
                    if (!ref->GetEmpty() && static_cast<TESFlora*>(base)->GetFormIngredient() &&
                        s.mask.HasSnow(int(p.x), int(p.y)) && OnLand(p, 64))
                    {
                        const NiBound& bound = root->GetWorldBound();
                        const NiPoint3& center = bound.GetCenter();
                        const NiPoint3& stem = (center - p).SqrLength() < Square(96) ? center : p;
                        s.field.AddPlant(int(stem.x), int(stem.y), bound.GetRadius());
                    }
                    continue;
                }
                if (ref->GetFireOff() || (type == LIGH_ID && static_cast<TESObjectLIGH*>(base)->GetCanCarry()))
                    continue;
                float radius = FireRadius(TESModel::GetModel(base)) * Clamp(ref->GetScale(), 0.5f, 2);
                if (radius > 0 && OnLand(p, 80))
                    s.field.Press(p.x, p.y, p.x, p.y, radius, 1, Pressure::Fire);
            }
        }
    if (stationary)
        s.field.FinishPlants();
}

static bool Gather(State& s)
{
    const SnowData* sections[Grid][Grid]{};
    int baseX = (s.x & ~2047) - Radius * Quadrant, baseY = (s.y & ~2047) - Radius * Quadrant;
    bool changed = baseX != s.mask.x || baseY != s.mask.y;
    bool any = false;
    for (int j = 0; j < Grid; ++j)
        for (int i = 0; i < Grid; ++i)
        {
            int x = baseX + 2048 * i, y = baseY + 2048 * j;
            if (abs(x + 1024 - s.x) < s.reach + 1152 && abs(y + 1024 - s.y) < s.reach + 1152)
            {
                TESObjectCELL* cell = tes->GetGridCellCell(x >> 12, y >> 12);
                auto* land = cell && cell->GetState() == TESObjectCELL::CS_ATTACHED ? cell->GetLand() : nullptr;
                if (land)
                    sections[j][i] = Data(land->GetGeometry(NiPoint3(float(x + 1024), float(y + 1024), 0)));
            }
            unsigned id = sections[j][i] ? sections[j][i]->id : 0;
            any |= id != 0;
            changed |= id != s.quadrants[j][i];
            s.quadrants[j][i] = id;
            if (!id && s.cache[j][i])
                s.cache[j][i].reset();
        }
    if (changed)
    {
        s.mask.x = baseX;
        s.mask.y = baseY;
        for (int j = 0; j < Grid; ++j)
            for (int i = 0; i < Grid; ++i)
                s.mask.Set(i, j, sections[j][i] ? sections[j][i]->mask : nullptr);
        if (any)
            s.Invalidate();
        else
        {
            // Drop all render allocations on leaving the snowy region.
            // The bounded trail field can still be revisited on foot.
            s.scratch = {};
        }
    }
    return any;
}

// The horse skeleton's Hand and Foot joints sit near the knees. The last
// finger and toe joints are the four tips that actually meet the ground.
static bool TrackHooves(Walker& walker, Field& field, NiAVObject* root, const NiPoint3& pos, float heading, float scale)
{
    static const char* const names[] = {"Bip02 L Finger01", "Bip02 R Finger01", "Bip02 L Toe01", "Bip02 R Toe01"};
    NiPoint3 hooves[4];
    for (int i = 0; i < 4; ++i)
    {
        auto* bone = root->GetObjectByName(names[i]);
        if (!bone)
            return false;
        hooves[i] = bone->GetWorldTranslate();
        if ((hooves[i] - pos).SqrLength() > Square(128 * scale))
            return false;
    }
    for (int i = 0; i < 4; ++i)
    {
        const NiPoint3& p = hooves[i];
        walker.feet[i].Contact(field, p.x, p.y, p.z - pos.z, heading, scale, true);
    }
    return true;
}

static void Track(State& s, Actor* actor)
{
    NiPoint3 pos = actor->GetLocationOnReference();
    if (!(Square(pos.x - s.x) + Square(pos.y - s.y) <= Square(1152)) || s.mask.Amount(int(pos.x), int(pos.y)) <= 0 ||
        actor->GetHorse() || actor->GetDisabled() || actor->IsInAir() || actor->IsSwimming() || actor->IsDead(false) ||
        actor->IsKnockedOut() || !OnLand(pos, 14))
        return;
    Walker* best = &s.actors[0];
    for (Walker& walker : s.actors)
    {
        if (walker.form == actor->GetFormID())
        {
            best = &walker;
            break;
        }
        if (walker.frame < best->frame)
            best = &walker;
    }
    if (best->frame == s.frame)
        return;
    if (best->form != actor->GetFormID() || best->frame + 1 != s.frame)
        *best = {};
    best->form = actor->GetFormID();
    best->frame = s.frame;
    float scale = Clamp(actor->GetScale(), 0.6f, 1.6f);
    float heading = actor->GetHeading();
    bool horse = actor->IsHorse();
    // First-person rigs can have dummy feet at camera height. Use the
    // distance-based gait for those, creatures and non-standard rigs.
    NiAVObject* root = actor->Get3D();
    bool animated = false;
    if (root && horse)
        animated = TrackHooves(*best, s.field, root, pos, heading, scale);
    else if (root && !actor->IsCreature() && (actor != pPlayer || pPlayer->Is3rdPerson()))
    {
        auto* left = root->GetObjectByName("Bip01 L Foot");
        auto* right = root->GetObjectByName("Bip01 R Foot");
        if (left && right)
        {
            const auto& a = left->GetWorldTranslate();
            const auto& b = right->GetWorldTranslate();
            if ((a - pos).SqrLength() < Square(80 * scale) && (b - pos).SqrLength() < Square(80 * scale))
            {
                best->feet[0].Contact(s.field, a.x, a.y, a.z - pos.z, heading, scale);
                best->feet[1].Contact(s.field, b.x, b.y, b.z - pos.z, heading, scale);
                // Follow the lateral weight transfer onto the lower foot.
                float shift = 0.32f * (Smooth(-15, 15, b.z - a.z) * 2 - 1);
                float dx = cosf(heading), dy = -sinf(heading);
                float side = ((a.x - b.x) * dx + (a.y - b.y) * dy) * shift;
                pos.x += side * dx;
                pos.y += side * dy;
                animated = true;
            }
        }
    }
    best->trail.Move(s.field, pos.x, pos.y, heading, scale, horse, actor->IsRunning(), animated);
}

void Update(PlayerCharacter* player, float seconds)
{
    TESObjectCELL* cell = player ? player->GetParentCell() : nullptr;
    TESWorldSpace* world = cell ? cell->GetWorldSpace() : nullptr;
    if (state && state->world != world)
        Reset();
    if (!world || !tes || !Enabled())
    {
        Reset();
        return;
    }
    if (seconds <= 0)
        return;
    if (!state)
        state.reset(new State);
    State& s = *state;
    s.world = world;
    ++s.frame;
    float lifetime = Lifetime();
    float depth = Depth();
    float reach = float(Distance());
    if (lifetime != s.field.lifetime || depth != s.depth || reach != s.reach)
    {
        s.field.SetLifetime(lifetime);
        s.depth = depth;
        s.reach = reach;
        s.Invalidate();
    }
    s.clock += seconds;
    // Match recovery on either side of a seam even when one patch was
    // culled. Contacts still stamp every step between these ticks.
    float tick = lifetime < 25 ? lifetime * 0.01f : 0.25f;
    float now = float(floor(s.clock / tick) * tick);
    if (now > s.field.now)
        s.field.now = now;
    NiPoint3 pos = player->GetLocationOnReference();
    s.x = int(floorf(pos.x / 32 + 0.5f)) * 32;
    s.y = int(floorf(pos.y / 32 + 0.5f)) * 32;
    if (!Gather(s))
    {
        pending = 0;
        return;
    }
    GatherNearby(s);
    Track(s, player);
    auto* actors = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
    for (auto* node = actors->GetHead(); node; node = node->m_pkNext)
    {
        TESObjectREFR* ref = node->m_item;
        if (ref && ref != player && ref->IsActor() && ref->Get3D() && ref->GetWorldSpace() == world)
            Track(s, static_cast<Actor*>(ref));
    }
    for (int i = 0; i < pending; ++i)
    {
        const NiPoint3& p = hits[i].position;
        if (Square(p.x - s.x) + Square(p.y - s.y) < Square(1536) && OnLand(p, 40))
            s.field.Press(p.x, p.y, p.x, p.y, hits[i].radius, 1, hits[i].fire ? Pressure::Fire : Pressure::Step);
    }
    pending = 0;
}

bool Draw(rhi::Device* device, NiGeometry* geometry, NiGeometryBufferData* buffer)
{
    if (!state || buffer->GetStreamCount() != 1 || buffer->GetVertexStride(0) != sizeof(Vertex) ||
        buffer->GetType() != D3DPT_TRIANGLESTRIP || !buffer->GetIB())
        return false;
    const SnowData* info = Data(geometry);
    if (!info)
        return false;
    const SnowData& data = *info;
    State& s = *state;
    int qx = (data.x - s.mask.x) >> 11, qy = (data.y - s.mask.y) >> 11;
    if (unsigned(qx) >= Grid || unsigned(qy) >= Grid || s.quadrants[qy][qx] != data.id ||
        abs(data.x + 1024 - s.x) >= s.reach + 1024 || abs(data.y + 1024 - s.y) >= s.reach + 1024)
        return false;
    auto& slot = s.cache[qy][qx];
    if (!slot)
        slot.reset(new Buffers);
    Buffers& gpu = *slot;
    if (gpu.id != data.id)
    {
        if (!gpu.Load(buffer))
            return false;
        gpu.id = data.id;
        gpu.revision = 0;
    }
    if (gpu.revision != s.field.revision || gpu.history.focusX != s.x || gpu.history.focusY != s.y ||
        gpu.history.time != s.field.now)
    {
        Surface surface{s.field, s.mask, s.x, s.y, s.depth, s.reach};
        Patch patch{surface, s.scratch, gpu.source, data.x, data.y};
        if (patch.Update(gpu.history, gpu.revision == 0) && !gpu.Store(device, gpu.history.previous))
        {
            gpu.revision = 0;
            return false;
        }
        gpu.revision = s.field.revision;
    }
    device->SetStreamSource(0, gpu.vb, 0, sizeof(Vertex));
    device->SetIndices(gpu.ib);
    device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, gpu.vertices, 0, gpu.triangles);
    device->SetStreamSource(0, buffer->GetVBChip(0)->GetVB(), 0, sizeof(Vertex));
    device->SetIndices(buffer->GetIB());
    return true;
}
}  // namespace DynamicSnow
#endif
