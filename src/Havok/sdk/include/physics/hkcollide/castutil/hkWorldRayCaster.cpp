// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/castutil/hkworldraycaster.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/filter/hkRayCollidableFilter.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShape.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/basetypes/hkAabb.h>

/* the from point is taken from the first input, not input[castIndex] (as in the 3.1 source) */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BA470 XB1.2.1 0x827CA4F0 PC1.2 0x00712800 PC1.1 0x00770270 PC1.0 0x00770530 XB1.0 ?.
float hkWorldRayCaster::addBroadPhaseHandle(const hkBroadPhaseHandle* broadPhaseHandle, int castIndex)
{
	const hkCollidable* col = reinterpret_cast<const hkCollidable*>(reinterpret_cast<const char*>(broadPhaseHandle) + static_cast<const hkTypedBroadPhaseHandle*>(broadPhaseHandle)->m_ownerOffset);
	const hkShape* shape = col->getShape();
	hkRayHitCollector* collector = reinterpret_cast<hkRayHitCollector*>(reinterpret_cast<char*>(m_collectorBase) + m_collectorStriding * castIndex);
	if (shape)
	{
		const hkWorldRayCastInput& input = m_input[castIndex];
		if (m_filter->isCollisionEnabled(input, *col))
		{
			const hkTransform& t = col->getTransform();
			m_shapeInput.m_from._setTransformedInversePos(t, m_input->m_from);
			m_shapeInput.m_to._setTransformedInversePos(t, input.m_to);
			m_shapeInput.m_filterInfo = input.m_filterInfo;
			shape->castRayWithCollector(m_shapeInput, *col, *collector);
		}
	}
	return collector->m_earlyOutHitFraction;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BA1B0 XB1.2.1 0x827CA120 PC1.2 0x00712540 PC1.1 0x0076FFB0 PC1.0 0x00770270 XB1.0 ?.
void hkWorldRayCaster::castRay(hkBroadPhase& broadphase, const hkWorldRayCastInput& input, const hkCollisionFilter* filter, char* cache, hkRayHitCollector& collector)
{
	HK_TIMER_BEGIN("RayCstCached", HK_NULL);
	m_input = &input;
	m_collectorBase = &collector;
	m_collectorStriding = 0;
	m_filter = filter;
	if (input.m_enableShapeCollectionFilter)
	{
		m_shapeInput.m_rayShapeCollectionFilter = filter;
	}
	else
	{
		m_shapeInput.m_rayShapeCollectionFilter = HK_NULL;
	}
	hkBroadPhase::hkCastRayInput rayInput;
	rayInput.m_numCasts = 1;
	rayInput.m_toStriding = sizeof(hkVector4);
	rayInput.m_from = input.m_from;
	rayInput.m_toBase = &input.m_to;
	rayInput.m_aabbCacheInfo = cache;
	broadphase.castRay(rayInput, this, 0);
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BA2C0 XB1.2.1 0x827CA2A8 PC1.2 0x00712650 PC1.1 0x007700C0 PC1.0 0x00770380 XB1.0 ?.
void hkWorldRayCaster::castRayGroup(hkBroadPhase& broadphase, const hkWorldRayCastInput* inputArray, int numRays, const hkCollisionFilter* filter, hkRayHitCollector* collectorBase, int collectorStriding)
{
	HK_TIMER_BEGIN("RayCastGroup", HK_NULL);
	hkAabb aabb;
	{
		aabb.m_min.setMin4(inputArray->m_from, inputArray->m_to);
		aabb.m_max.setMax4(inputArray->m_from, inputArray->m_to);

		const hkWorldRayCastInput* in = inputArray;
		in++;
		for (int x = numRays - 2; x >= 0; x--)
		{
			aabb.m_min.setMin4(aabb.m_min, in->m_to);
			aabb.m_min.setMin4(aabb.m_min, in->m_from);

			aabb.m_max.setMax4(aabb.m_max, in->m_to);
			aabb.m_max.setMax4(aabb.m_max, in->m_from);
			in++;
		}
	}
	int cacheSize = broadphase.getAabbCacheSize();
	char* cache = static_cast<char*>(hkThreadMemory::getInstance().allocateStack(cacheSize));

	broadphase.calcAabbCache(aabb, cache);
	{
		const hkWorldRayCastInput* in = inputArray;
		hkRayHitCollector* collector = collectorBase;
		for (int x = numRays - 1; x >= 0; x--)
		{
			castRay(broadphase, *in, filter, cache, *collector);
			in++;
			collector = reinterpret_cast<hkRayHitCollector*>(reinterpret_cast<char*>(collector) + collectorStriding);
		}
	}
	hkThreadMemory::getInstance().deallocateStack(cache);
	HK_TIMER_END();
}
