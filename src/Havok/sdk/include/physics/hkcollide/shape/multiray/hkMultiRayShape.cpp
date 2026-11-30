// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiRayShape.obj).

#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/multiray/hkMultiRayShape.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/linear/hkTransform.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929960 XB1.2.1 0x8285A718 PC1.2 0x00781CD0 PC1.1 0x008164B0 PC1.0 0x00816470 XB1.0 ?.
void hkMultiRayShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("MultiRay", hkStatisticsCollector::MEMORY_SHARED,
                           this);
    collector->addArray("Rays", hkStatisticsCollector::MEMORY_SHARED,
                        m_rays);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00948CA0 XB1.2.1 ? PC1.2 0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void hkMultiRayShape::castRayWithCollector(
    const hkShapeRayCastInput&, const hkCdBody&, hkRayHitCollector&) const
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929920 XB1.2.1 ? PC1.2 0x00781C90 PC1.1 0x00816470 PC1.0 F0x007F3AD0 XB1.0 ?.
hkBool hkMultiRayShape::castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const
{
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929930 XB1.2.1 ? PC1.2 0x00781CA0 PC1.1 F0x00816480 PC1.0 F0x00816440 XB1.0 ?.
hkShapeType hkMultiRayShape::getType() const { return HK_SHAPE_MULTI_RAY; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929A30 XB1.2.1 0x8285A8C8 PC1.2 0x00781DA0 PC1.1 0x00816580 PC1.0 0x00816540 XB1.0 ?.
void hkMultiRayShape::getAabb(const hkTransform& localToWorld, hkReal tolerance, hkAabb& out) const
{
	hkInplaceArray<Ray, 16> world;
	int n = m_rays.getSize();
	if (n > world.getCapacity())
	{
		int cap2 = world.getCapacity() + world.getCapacity();
		hkArrayUtil::_reserve(&world, n < cap2 ? cap2 : n, sizeof(Ray));
	}
	world.m_size = n;
	{
		int remaining = m_rays.getSize() * 2;
		hkVector4* destination = &world[0].m_start;
		const hkVector4* source = &m_rays[0].m_start;
		const hkTransform t = localToWorld;
		do
		{
			destination->_setTransformedPos(t, *source);
			++destination;
			++source;
			--remaining;
		} while (remaining > 0);
	}
	hkVector4 minimum;
	hkVector4 maximum;
	minimum.setAll(3.402823466e+38F);
	maximum.setAll(-3.402823466e+38F);
	const Ray* ray = &world[0];
	for (int remaining = world.getSize(); remaining > 0; --remaining)
	{
		minimum.setMin4(minimum, ray->m_end);
		maximum.setMax4(maximum, ray->m_end);
		minimum.setMin4(minimum, ray->m_start);
		maximum.setMax4(maximum, ray->m_start);
		++ray;
	}
	out.m_min = minimum;
	out.m_max = maximum;
}

// FUNCTION PC1.2.1 0x009299B0 XB1.2.1 0x8285A860 PC1.2 0x00781D20 PC1.1 0x00816500 PC1.0 0x008164C0 XB1.0 ?.
