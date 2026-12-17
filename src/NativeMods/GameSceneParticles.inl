#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"

static NiTriShape* CreateSpriteMesh(const char* texture, unsigned count)
{
    unsigned capacity = 16;
    while (capacity < count) capacity *= 2;
    auto* positions = new NiPoint3[capacity * 4];
    auto* colors = new NiColorA[capacity * 4];
    auto* uv = new NiPoint2[capacity * 4];
    auto* indices = new UInt16[capacity * 6];
    for (unsigned i = 0; i < capacity; ++i) {
        unsigned v = i * 4;
        for (unsigned j = 0; j < 4; ++j) {
            positions[v+j] = NiPoint3::ZERO;
            colors[v+j] = NiColorA(0, 0, 0, 0);
            uv[v+j] = NiPoint2(0, 0);
        }
        const unsigned corners[] = {0, 1, 2, 0, 2, 3};
        for (unsigned j = 0; j < 6; ++j) indices[i*6+j] = UInt16(v + corners[j]);
    }
    auto* data = new NiTriShapeDynamicData(UInt16(capacity*4), positions, nullptr, colors, uv, 1,
        NiGeometryData::NBT_METHOD_NONE, UInt16(capacity*2), indices, 0, 0);
    data->SetConsistency(NiGeometryData::VOLATILE);
    auto* mesh = new NiTriShape(data);
    mesh->IncRefCount();
    auto* tint = new NiVertexColorProperty;
    tint->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    tint->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    mesh->AttachProperty(tint);
    auto* alpha = new NiAlphaProperty;
    alpha->SetAlphaBlending(true);
    alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    mesh->AttachProperty(alpha);
    auto* depth = new NiZBufferProperty;
    depth->SetZBufferTest(true);
    depth->SetZBufferWrite(false);
    mesh->AttachProperty(depth);
    auto* stencil = new NiStencilProperty;
    stencil->SetDrawMode(NiStencilProperty::DRAW_BOTH);
    mesh->AttachProperty(stencil);
    auto* material = new NiTexturingProperty;
    std::string path(texture);
    std::replace(path.begin(), path.end(), '/', '\\');
    material->SetBaseTexture(NiSourceTexture::Create(path.c_str()));
    mesh->AttachProperty(material);
    tes->GetRoot()->AttachChild(mesh, true);
    mesh->UpdateProperties();
    return mesh;
}

static void* UpdateSceneSprites(void* previous, const char* texture, const std::vector<VibSceneSprite>& sprites)
{
    auto* mesh = static_cast<NiTriShape*>(previous);
    auto* camera = Main::WorldRootCamera();
    if (!camera || !tes || !tes->GetRoot()) {
        if (mesh) DropSceneObject(mesh);
        return nullptr;
    }
    if (mesh && (mesh->GetModelData()->GetVertexCount() < sprites.size()*4 || mesh->GetParent() != tes->GetRoot())) {
        DropSceneObject(mesh);
        mesh = nullptr;
    }
    if (!mesh) mesh = CreateSpriteMesh(texture, unsigned(sprites.size()));
    auto* data = mesh->GetModelData();
    auto* points = data->GetVertices();
    auto* colors = data->GetColors();
    auto* uv = data->GetTextures();
    const auto right = camera->GetWorldRightVector(), up = camera->GetWorldUpVector();
    for (const auto& s : sprites) {
        const NiPoint3 center(s.position.x, s.position.y, s.position.z);
        const auto r = right*s.radius, u = up*s.radius;
        *points++ = center-r-u;
        *points++ = center+r-u;
        *points++ = center+r+u;
        *points++ = center-r+u;
        *uv++ = NiPoint2(s.u0, s.v1);
        *uv++ = NiPoint2(s.u1, s.v1);
        *uv++ = NiPoint2(s.u1, s.v0);
        *uv++ = NiPoint2(s.u0, s.v0);
        NiColorA color(float(s.rgb >> 16)/255, float((s.rgb >> 8)&255)/255, float(s.rgb&255)/255, s.opacity);
        for (unsigned j = 0; j < 4; ++j) *colors++ = color;
    }
    data->SetActiveVertexCount(UInt16(sprites.size()*4));
    static_cast<NiTriShapeDynamicData*>(data)->SetActiveTriangleCount(UInt16(sprites.size()*2));
    data->GetBound().ComputeFromData(int(sprites.size()*4), data->GetVertices());
    data->MarkAsChanged(NiGeometryData::VERTEX_MASK | NiGeometryData::COLOR_MASK | NiGeometryData::TEXTURE_MASK);
    mesh->Update(0, false);
    return mesh;
}

static bool CastSceneSurface(VibEffectPoint from, VibEffectPoint to, VibEffectPoint& hit, VibEffectPoint* normal,
                             const void** body = nullptr)
{
    auto* cell = pPlayer ? pPlayer->GetParentCell() : nullptr;
    if (!cell) return false;
    auto* world = cell->GetBHKWorld();
    if (!world) return false;
    bhkPickData pick;
    pick.SetFrom(NiPoint3(from.x, from.y, from.z));
    pick.SetTo(NiPoint3(to.x, to.y, to.z));
    pick.m_filterInfo = CFilter(L_DROPPINGPICK, pPlayer->GetCollisionFilter().GetGroup(), P_OTHER).iFilter;
    if (!world->PickObject(pick)) return false;
    NiPoint3 position;
    pick.CalcHitPoint(position);
    hit = {position.x, position.y, position.z};
    if (normal)
        *normal = {pick.m_normal(0), pick.m_normal(1), pick.m_normal(2)};
    if (body)
        *body = pick.m_rootCollidable;
    return true;
}

static bool CastSceneSegment(VibEffectPoint from, VibEffectPoint to, VibEffectPoint& hit)
{
    return CastSceneSurface(from, to, hit, nullptr);
}
