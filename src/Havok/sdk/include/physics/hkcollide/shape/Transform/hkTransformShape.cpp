// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/transform/hktransformshape.h).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <string.h>
#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkTransform.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8A90 XB1.2.1 ? PC1.2 0x00740C70 PC1.1 F0x00887340 PC1.0 F0x00888E80 XB1.0 ?.
hkShapeType hkTransformShape::getType() const { return HK_SHAPE_TRANSFORM; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8BB0 XB1.2.1 0x828111F8 PC1.2 0x00740D90 PC1.1 0x007B6310 PC1.0 0x007B6260 XB1.0 ?.
void hkTransformShape::getAabb(
    const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    hkTransform childToWorld;
    childToWorld.setMul(localToWorld, m_transform);
    m_childShape->getAabb(childToWorld, tolerance, out);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8AA0 XB1.2.1 0x82810FA8 PC1.2 0x00740C80 PC1.1 0x007B6200 PC1.0 0x007B6150 XB1.0 ?.
void hkTransformShape::calcStatistics(
    hkStatisticsCollector* collector) const
{
    collector->beginObject(
        "TransformShp", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->addChildObject(
        "ChildShape", hkStatisticsCollector::MEMORY_SHARED, m_childShape);
    collector->endObject();
}

// FUNCTION PC1.2.1 0x008E8AE0 XB1.2.1 ? PC1.2 0x00740CC0 PC1.1 0x007B6240 PC1.0 0x007B6190 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8B50 XB1.2.1 ? PC1.2 0x00740D30 PC1.1 0x007B62B0 PC1.0 0x007B6200 XB1.0 ?.
hkTransformShape::hkTransformShape(const hkShape* childShape, const hkTransform& transform)
	: m_childShape(childShape)
{
	m_transform = transform;
	m_rotation.set(m_transform.getRotation());
	m_childShape->addReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8BF0 XB1.2.1 0x82811268 PC1.2 0x00740DD0 PC1.1 0x007B6350 PC1.0 0x007B62A0 XB1.0 ?.
float hkTransformShape::getMaximumProjection(const hkVector4& direction) const
{
	hkVector4 localDir;
	localDir._setRotatedInverseDir(m_transform.getRotation(), direction);
	const float localProjection = m_childShape->getMaximumProjection(localDir);
	hkVector4 support;
	support.setMul4(localProjection, localDir);
	hkVector4 worldSupport;
	worldSupport._setTransformedPos(m_transform, support);
	return worldSupport.dot3(direction);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8CF0 XB1.2.1 ? PC1.2 0x00740ED0 PC1.1 0x007B6450 PC1.0 0x007B63A0 XB1.0 ?.
hkBool hkTransformShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const
{
	HK_TIMER_BEGIN("rcTransform", HK_NULL);
	hkShapeRayCastInput subInput;
	memcpy(&subInput, &input, sizeof(subInput));
	subInput.m_from._setTransformedInversePos(m_transform, input.m_from);
	subInput.m_to._setTransformedInversePos(m_transform, input.m_to);
	const hkBool hit = m_childShape->castRay(subInput, results);
	if (hit)
	{
		hkVector4 normal;
		memcpy(&normal, &results.m_normal, sizeof(normal));
		results.m_normal.setRotatedDir(m_transform.getRotation(), normal);
	}
	HK_TIMER_END();
	return hit;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8ED0 XB1.2.1 0x82811568 PC1.2 0x007410B0 PC1.1 0x007B6630 PC1.0 0x007B6580 XB1.0 ?.
void hkTransformShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& cdBody, hkRayHitCollector& collector) const
{
	HK_TIMER_BEGIN("rcTransform", HK_NULL);
	hkShapeRayCastInput subInput = input;
	subInput.m_from._setTransformedInversePos(m_transform, input.m_from);
	subInput.m_to._setTransformedInversePos(m_transform, input.m_to);
	hkTransform t;
	t.setMul(cdBody.getTransform(), m_transform);
	hkCdBody childBody(&cdBody, &t);
	childBody.setShape(m_childShape);
	m_childShape->castRayWithCollector(subInput, childBody, collector);
	HK_TIMER_END();
}
