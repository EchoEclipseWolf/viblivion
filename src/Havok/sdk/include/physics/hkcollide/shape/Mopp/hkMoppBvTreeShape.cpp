// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/mopp/hkmoppbvtreeshape.h).

#include <string.h>
#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/Mopp/hkMoppBvTreeShape.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <hkinternal/collide/mopp/machine/hkMoppLongRayVirtualMachine.h>
#include <hkinternal/collide/mopp/machine/hkMoppObbVirtualMachine.h>
#include <hkinternal/collide/mopp/machine/hkMoppSphereVirtualMachine.h>
#include <hkmath/basetypes/hkSphere.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914390 XB1.2.1 ? PC1.2 0x0076C6A0 PC1.1 F0x00806170 PC1.0 F0x00806050 XB1.0 ?.
hkShapeType hkMoppBvTreeShape::getType() const { return HK_SHAPE_MOPP; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009143A0 XB1.2.1 0x82831F48 PC1.2 0x0076C6B0 PC1.1 0x00806180 PC1.0 0x00806060 XB1.0 ?.
void hkMoppBvTreeShape::querySphere(
    const hkSphere& sphere, hkArray<hkShapeKey>& hits) const
{
    hkMoppSphereVirtualMachine machine;
    machine.querySphere(m_code, sphere, &hits);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009143D0 XB1.2.1 0x82831F80 PC1.2 0x0076C6E0 PC1.1 0x008061B0 PC1.0 0x00806090 XB1.0 ?.
void hkMoppBvTreeShape::queryObb(
    const hkTransform& transform, const hkVector4& extent, float tolerance,
    hkArray<hkShapeKey>& hits) const
{
    hkMoppObbVirtualMachine machine;
    machine.queryObb(m_code, transform, extent, tolerance, reinterpret_cast<hkArray<hkMoppPrimitiveInfo>*>(&hits));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009144C0 XB1.2.1 0x828321B0 PC1.2 0x0076C7D0 PC1.1 0x008062A0 PC1.0 0x00806180 XB1.0 ?.
hkBool hkMoppBvTreeShape::castRay(
    const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
    HK_TIMER_BEGIN("rcMopp", HK_NULL);
    hkMoppLongRayVirtualMachine machine;
    hkBool result = machine.queryLongRay(m_shapeCollection, m_code, input, output);
    HK_TIMER_END();
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009145A0 XB1.2.1 0x828322C0 PC1.2 0x0076C8B0 PC1.1 0x00806380 PC1.0 0x00806260 XB1.0 ?.
void hkMoppBvTreeShape::castRayWithCollector(
    const hkShapeRayCastInput& input, const hkCdBody& body,
    hkRayHitCollector& collector) const
{
    HK_TIMER_BEGIN("rcMopp", HK_NULL);
    hkMoppLongRayVirtualMachine machine;
    machine.queryLongRay(m_shapeCollection, m_code, input, body, collector);
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914420 XB1.2.1 ? PC1.2 0x0076C730 PC1.1 0x00806200 PC1.0 0x008060E0 XB1.0 ?.
hkMoppBvTreeShape::hkMoppBvTreeShape(const hkShapeCollection* collection, const hkMoppCode* code)
    : hkBvTreeShape(collection), m_code(code)
{
    m_code->addReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914470 XB1.2.1 0x82832040 PC1.2 0x0076C780 PC1.1 0x00806250 PC1.0 0x00806130 XB1.0 ?.
hkMoppBvTreeShape::~hkMoppBvTreeShape()
{
    m_code->removeReference();
}

// FUNCTION PC1.2.1 0x009146B0 XB1.2.1 ? PC1.2 0x0076C9C0 PC1.1 0x00806490 PC1.0 0x00806370 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009146E0 XB1.2.1 0x828320B8 PC1.2 0x0076C9F0 PC1.1 0x008064C0 PC1.0 0x008063A0 XB1.0 ?.
void hkMoppBvTreeShape::queryAabb(
    const hkAabb& aabb, hkArray<hkShapeKey>& hits) const
{
    /* plain-data copies: the target moves the offset as four dwords and the aabb with rep movsd */
    hkVector4 extent;
    memcpy(&extent, &m_code->m_info.m_offset, sizeof(extent));
    const __m128 offset = extent.getQuad();
    const float scale = 16777216.0f / m_code->m_info.m_offset(3);
    extent.set(scale, scale, scale, 0.0f);
    hkAabb moppAabb;
    moppAabb.m_min.getQuad() = offset;
    moppAabb.m_max.setAdd4(moppAabb.m_min, extent);
    hkAabb clipped;
    memcpy(&clipped, &moppAabb, sizeof(clipped));
    clipped.m_min.setMax4(clipped.m_min, aabb.m_min);
    clipped.m_max.setMin4(clipped.m_max, aabb.m_max);
    hkMoppObbVirtualMachine machine;
    machine.queryAabb(m_code, clipped, reinterpret_cast<hkArray<hkMoppPrimitiveInfo>*>(&hits));
}

// Name src: OR PDB; exe hkMoppBvTreeShape vtable slot 1.
// FUNCTION PC1.2.1 0x00914660 XB1.2.1 0x828323C8 PC1.2 0x0076C970 PC1.1 0x00806440 PC1.0 0x00806320 XB1.0 ?.
void hkMoppBvTreeShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("MoppShape", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->addChildObject("Mesh", hkStatisticsCollector::MEMORY_SHARED, m_shapeCollection);
    collector->addChunk("Mopp", hkStatisticsCollector::MEMORY_SHARED, m_code, m_code->m_data.m_size, 0);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092B1F0 XB1.2.1 ? PC1.2 F0x00783520 PC1.1 F0x00817D20 PC1.0 F0x00817CD0 XB1.0 ?.
void hkMoppBvTreeShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    m_shapeCollection->getAabb(localToWorld, tolerance, out);
}
