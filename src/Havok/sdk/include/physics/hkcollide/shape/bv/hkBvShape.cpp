// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/bv/hkbvshape.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/bv/hkBvShape.h>
#include <hkmath/basetypes/hkAabb.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092B200 XB1.2.1 0x8285C818 PC1.2 0x00783530 PC1.1 0x00817D30 PC1.0 F0x00852C00 XB1.0 ?.
hkShapeType hkBvShape::getType() const { return HK_SHAPE_BV; }

// FUNCTION PC1.2.1 0x0092B420 XB1.2.1 ? PC1.2 0x00783750 PC1.1 0x00817F50 PC1.0 0x00817EF0 XB1.0 ?.
hkBvShape::~hkBvShape()
{
    ((hkShape*)m_childShape)->removeReference();
    ((hkShape*)m_boundingVolumeShape)->removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092B1F0 XB1.2.1 ? PC1.2 0x00783520 PC1.1 0x00817D20 PC1.0 0x00817CD0 XB1.0 ?.
void hkBvShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    m_boundingVolumeShape->getAabb(localToWorld, tolerance, out);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092B210 XB1.2.1 0x8285C820 PC1.2 0x00783540 PC1.1 0x00817D40 PC1.0 0x00817CE0 XB1.0 ?.
void hkBvShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("BvShape", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->addChildObject("Child", hkStatisticsCollector::MEMORY_SHARED, m_childShape);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092B270 XB1.2.1 ? PC1.2 0x007835A0 PC1.1 0x00817DA0 PC1.0 0x00817D40 XB1.0 ?.
hkBool hkBvShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const
{
    HK_TIMER_BEGIN("rcBvShape", HK_NULL);
    const hkBool result = m_childShape->castRay(input, results);
    HK_TIMER_END();
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092B330 XB1.2.1 ? PC1.2 0x00783660 PC1.1 0x00817E60 PC1.0 0x00817E00 XB1.0 ?.
void hkBvShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& body, hkRayHitCollector& collector) const
{
    HK_TIMER_BEGIN("rcBvShape", HK_NULL);
    hkCdBody childBody(&body, body.getMotionState());
    childBody.setShape(m_childShape);
    m_childShape->castRayWithCollector(input, childBody, collector);
    HK_TIMER_END();
}
