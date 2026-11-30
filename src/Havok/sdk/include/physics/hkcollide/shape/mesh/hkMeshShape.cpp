// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/mesh/hkmeshshape.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/mesh/hkMeshMaterial.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/mesh/hkMeshShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkcollide/util/hkTriangleUtil.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929D70 XB1.2.1 ? PC1.2 0x007820E0 PC1.1 0x008168B0 PC1.0 0x00816870 XB1.0 ?.
hkMeshShape::hkMeshShape(float radius, int numBitsForSubpartIndex)
    : hkShapeCollection(),
      m_subparts()
{
    m_scaling.setAll(1.0f);
    m_radius = radius;
    m_numBitsForSubpartIndex = numBitsForSubpartIndex;
}

// FUNCTION PC1.2.1 0x0092A2B0 XB1.2.1 0x8285B730 PC1.2 0x00782960 PC1.1 0x00816DF0 PC1.0 0x00816DB0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A1E0 XB1.2.1 0x8285B238 PC1.2 0x00782550 PC1.1 0x00816D20 PC1.0 0x00816CE0 XB1.0 ?.
void hkMeshShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("MeshShape",
                           hkStatisticsCollector::MEMORY_SHARED, this);
    if ((m_subparts.m_capacityAndFlags & 0x80000000) == 0)
    {
        int capacityBytes =
            m_subparts.m_capacityAndFlags & 0x3fffffff;
        capacityBytes += capacityBytes << 1;
        capacityBytes <<= 4;
        int sizeBytes = m_subparts.m_size;
        sizeBytes += sizeBytes << 1;
        sizeBytes <<= 4;
        const Subpart* data = m_subparts.m_data;
        collector->addChunk(
            "SubParts", hkStatisticsCollector::MEMORY_SHARED,
            data, sizeBytes, capacityBytes);
    }
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929B80 XB1.2.1 ? PC1.2 0x00781EF0 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
hkShapeType hkMeshShape::getType() const
{
	return HK_SHAPE_TRIANGLE_COLLECTION;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929DD0 XB1.2.1 ? PC1.2 0x00782140 PC1.1 0x00816910 PC1.0 0x008168D0 XB1.0 ?.
hkMeshShape::hkMeshShape(hkFinishLoadedObjectFlag flag)
    : hkShapeCollection(flag), m_subparts(flag)
{
    if (flag.m_finishing)
    {
        for (int i = 0; i < m_subparts.m_size; ++i)
        {
            const MaterialIndexStridingType materialIndexType =
                m_subparts.m_data[i].m_materialIndexStridingType;
            if (materialIndexType == MATERIAL_INDICES_INVALID)
            {
                m_subparts.m_data[i].m_materialIndexStridingType =
                    MATERIAL_INDICES_INT8;
            }
        }
    }
}

/* degenerate-triangle tolerance used by the key iteration (a variable in the x86 build) */
// GLOBAL PC1.2.1 0x00B3060C XB1.2.1 0x82A51F74 PC1.2 0x00B2641C PC1.1 0x00AE74FC PC1.0 0x00AD1EEC XB1.0 ?. Name src: OR PDB
hkReal hkDefaultTriangleDegeneracyTolerance = 1e-07f;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929B90 XB1.2.1 0x8285AA78 PC1.2 0x00781F00 PC1.1 0x008166D0 PC1.0 0x00816690 XB1.0 ?.
unsigned int hkMeshShape::getFirstKey() const
{
    hkShapeCollection::ShapeBuffer buffer;
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(getChildShape(0, buffer));
    if (hkTriangleUtil::isNonDegenerate(triangle->getVertex(0), triangle->getVertex(1), triangle->getVertex(2), hkDefaultTriangleDegeneracyTolerance).m_bool == 1)
    {
        return 0;
    }
    return getNextKey(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929C10 XB1.2.1 0x8285AB20 PC1.2 0x00781F80 PC1.1 0x00816750 PC1.0 0x00816710 XB1.0 ?.
unsigned int hkMeshShape::getNextKey(unsigned int oldKey) const
{
    unsigned int subPart = oldKey >> (32 - m_numBitsForSubpartIndex);
    int triIndex = oldKey & (~0U >> m_numBitsForSubpartIndex);
    while (1)
    {
        if (++triIndex >= m_subparts[subPart].m_numTriangles)
        {
            if (++subPart >= unsigned(m_subparts.getSize()))
            {
                return HK_INVALID_SHAPE_KEY;
            }
            triIndex = 0;
        }
        const unsigned int key = (subPart << (32 - m_numBitsForSubpartIndex)) | triIndex;
        hkShapeCollection::ShapeBuffer buffer;
        const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(getChildShape(key, buffer));
        if (hkTriangleUtil::isNonDegenerate(triangle->getVertex(0), triangle->getVertex(1), triangle->getVertex(2), hkDefaultTriangleDegeneracyTolerance).m_bool == 1)
        {
            return key;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929D00 XB1.2.1 ? PC1.2 0x00782070 PC1.1 0x00816840 PC1.0 0x00816800 XB1.0 ?.
unsigned int hkMeshShape::getCollisionFilterInfo(unsigned int key) const
{
    const unsigned int triangleIndex = key & (~0U >> m_numBitsForSubpartIndex);
    const unsigned int subPart = key >> (32 - m_numBitsForSubpartIndex);
    const Subpart& part = m_subparts[subPart];
    unsigned int materialId;
    if (part.m_materialIndexStridingType == MATERIAL_INDICES_INT8)
    {
        materialId = *(reinterpret_cast<const hkUint8*>(part.m_materialIndexBase) + triangleIndex * part.m_materialIndexStriding);
    }
    else
    {
        materialId = *reinterpret_cast<const hkUint16*>(reinterpret_cast<const char*>(part.m_materialIndexBase) + triangleIndex * part.m_materialIndexStriding);
    }
    const hkMeshMaterial* material = reinterpret_cast<const hkMeshMaterial*>(reinterpret_cast<const char*>(part.m_materialBase) + materialId * part.m_materialStriding);
    return material->m_filterInfo;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A180 XB1.2.1 0x8285B180 PC1.2 0x007824F0 PC1.1 0x00816CC0 PC1.0 0x00816C80 XB1.0 ?.
void hkMeshShape::addSubpart(const Subpart& part)
{
    Subpart& sp = m_subparts.expandOne();
    sp = part;
    if (sp.m_materialIndexBase == HK_NULL)
    {
        sp.m_numMaterials = 1;
        sp.m_materialBase = reinterpret_cast<const hkMeshMaterial*>(&hkVector4Zero);
        sp.m_materialIndexBase = const_cast<hkVector4*>(&hkVector4Zero);
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00929E20 XB1.2.1 ? PC1.2 0x00782190 PC1.1 0x00816960 PC1.0 0x00816920 XB1.0 ?.
const hkShape* hkMeshShape::getChildShape(hkShapeKey key, hkShapeCollection::ShapeBuffer& buffer) const
{
    unsigned int triangleIndex = key & (0xffffffffu >> m_numBitsForSubpartIndex);
    const Subpart& part = m_subparts[key >> (32 - m_numBitsForSubpartIndex)];
    const float *v0 = 0, *v1, *v2;
    if (part.m_stridingType == INDICES_INT16)
    {
        const hkUint16* indices = hkAddByteOffsetConst((const hkUint16*)part.m_indexBase, part.m_indexStriding * triangleIndex);
        v0 = hkAddByteOffsetConst(part.m_vertexBase, indices[0] * part.m_vertexStriding);
        v1 = hkAddByteOffsetConst(part.m_vertexBase, indices[1] * part.m_vertexStriding);
        v2 = hkAddByteOffsetConst(part.m_vertexBase, indices[2] * part.m_vertexStriding);
    }
    else
    {
        const hkUint32* indices = hkAddByteOffsetConst((const hkUint32*)part.m_indexBase, part.m_indexStriding * triangleIndex);
        v0 = hkAddByteOffsetConst(part.m_vertexBase, indices[0] * part.m_vertexStriding);
        v1 = hkAddByteOffsetConst(part.m_vertexBase, indices[1] * part.m_vertexStriding);
        v2 = hkAddByteOffsetConst(part.m_vertexBase, indices[2] * part.m_vertexStriding);
    }
    hkVector4 va; va.set(v0[0] * m_scaling(0), v0[1] * m_scaling(1), v0[2] * m_scaling(2));
    hkVector4 vbb; vbb.set(v1[0] * m_scaling(0), v1[1] * m_scaling(1), v1[2] * m_scaling(2));
    hkVector4 vc; vc.set(v2[0] * m_scaling(0), v2[1] * m_scaling(1), v2[2] * m_scaling(2));
    hkTriangleShape* t = new (buffer) hkTriangleShape(m_radius);
    t->setVertex(0, va); t->setVertex(1, vbb); t->setVertex(2, vc);
    return t;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void meshShape_addToAabb(hkAabb& aabb, const hkTransform& localToWorld, const hkReal* v, const hkVector4& scaling)
{
    hkVector4 vLocal;
    vLocal.set(v[0] * scaling(0), v[1] * scaling(1), v[2] * scaling(2));
    hkVector4 vWorld;
    vWorld.setTransformedPos(localToWorld, vLocal);
    aabb.m_min.setMin4(aabb.m_min, vWorld);
    aabb.m_max.setMax4(aabb.m_max, vWorld);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929F50 XB1.2.1 ? PC1.2 0x007822C0 PC1.1 0x00816A90 PC1.0 0x00816A50 XB1.0 ?.
void hkMeshShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    out.m_min.set(HK_REAL_MAX, HK_REAL_MAX, HK_REAL_MAX);
    out.m_max.set(-HK_REAL_MAX, -HK_REAL_MAX, -HK_REAL_MAX);
    for (int partIndex = 0; partIndex < m_subparts.m_size; ++partIndex)
    {
        const Subpart& part = m_subparts.m_data[partIndex];
        for (int face = 0; face < part.m_numTriangles; ++face)
        {
            const float *a, *b, *c;
            if (part.m_stridingType == INDICES_INT16)
            {
                const hkUint16* indices = hkAddByteOffsetConst((const hkUint16*)part.m_indexBase, part.m_indexStriding * face);
                a = hkAddByteOffsetConst(part.m_vertexBase, indices[0] * part.m_vertexStriding);
                b = hkAddByteOffsetConst(part.m_vertexBase, indices[1] * part.m_vertexStriding);
                c = hkAddByteOffsetConst(part.m_vertexBase, indices[2] * part.m_vertexStriding);
            }
            else
            {
                const hkUint32* indices = hkAddByteOffsetConst((const hkUint32*)part.m_indexBase, part.m_indexStriding * face);
                a = hkAddByteOffsetConst(part.m_vertexBase, indices[0] * part.m_vertexStriding);
                b = hkAddByteOffsetConst(part.m_vertexBase, indices[1] * part.m_vertexStriding);
                c = hkAddByteOffsetConst(part.m_vertexBase, indices[2] * part.m_vertexStriding);
            }
            meshShape_addToAabb(out, localToWorld, a, m_scaling);
            meshShape_addToAabb(out, localToWorld, b, m_scaling);
            meshShape_addToAabb(out, localToWorld, c, m_scaling);
        }
    }
    hkVector4 expansion;
    expansion.getQuad() = _mm_set1_ps(tolerance + m_radius);
    out.m_min.sub4(expansion); out.m_max.add4(expansion);
}
