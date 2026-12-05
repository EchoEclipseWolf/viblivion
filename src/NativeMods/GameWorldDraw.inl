#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"

static void AddWorldPrimitives(NiNode* group, const std::vector<VibDrawVertex>& vertices, bool triangles)
{
    // Both SceneGraph formats use 16-bit vertex counts. Split at a complete primitive.
    for (size_t offset = 0; offset < vertices.size();) {
        const auto count = UInt16((std::min)(vertices.size() - offset, size_t(65532)));
        auto* positions = new NiPoint3[count];
        auto* colors = new NiColorA[count];
        for (unsigned i = 0; i < count; ++i) {
            const auto& v = vertices[offset+i];
            positions[i] = NiPoint3(v.x, v.y, v.z);
            colors[i] = NiColorA(float(v.rgb >> 16) / 255, float((v.rgb >> 8) & 255) / 255,
                                 float(v.rgb & 255) / 255, 1);
        }
        if (triangles) {
            auto* indices = new UInt16[count];
            for (unsigned i = 0; i < count; ++i) indices[i] = UInt16(i);
            group->AttachChild(new NiTriShape(count, positions, nullptr, colors, nullptr, 0,
                NiGeometryData::NBT_METHOD_NONE, count / 3, indices), true);
        } else {
            auto* connected = new UInt8[count];
            for (unsigned i = 0; i < count; ++i) connected[i] = (i % 2 == 0);
            group->AttachChild(new NiLines(count, positions, colors, nullptr, 0,
                NiGeometryData::NBT_METHOD_NONE, connected), true);
        }
        offset += count;
    }
}

static void* BuildWorldGeometry(const std::vector<VibDrawVertex>& lines, const std::vector<VibDrawVertex>& triangles)
{
    if (!tes || !tes->GetRoot()) return nullptr;
    auto* group = new NiNode(0);
    group->IncRefCount();
    auto* color = new NiVertexColorProperty;
    color->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    color->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    group->AttachProperty(color);
    AddWorldPrimitives(group, triangles, true);
    AddWorldPrimitives(group, lines, false);
    tes->GetRoot()->AttachChild(group, true);
    group->UpdateProperties();
    group->Update(0, false);
    return group;
}

static void DropWorldGeometry(void* handle)
{
    auto* group = static_cast<NiNode*>(handle);
    if (auto* parent = group->GetParent()) parent->DetachChild(group);
    group->DecRefCount();
}
