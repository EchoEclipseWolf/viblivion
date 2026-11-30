// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSimpleWorldRayCaster.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkSimpleWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/castutil/hkWorldRayCastOutput.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/filter/hkRayCollidableFilter.h>
#include <hkcollide/shape/hkShape.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D96B0 XB1.2.1 0x827F0708 PC1.2 0x007318F0 PC1.1 0x007C2B80 PC1.0 0x007C2B00 XB1.0 ?.
float hkSimpleWorldRayCaster::addBroadPhaseHandle(const hkBroadPhaseHandle* broadPhaseHandle, int castIndex)
{
	const hkCollidable* col = reinterpret_cast<const hkCollidable*>(reinterpret_cast<const char*>(broadPhaseHandle) + static_cast<const hkTypedBroadPhaseHandle*>(broadPhaseHandle)->m_ownerOffset);
	const hkShape* shape = col->getShape();
	if (shape)
	{
		if (m_filter->isCollisionEnabled(m_input[castIndex], *col))
		{
			const hkTransform& t = col->getTransform();
			m_shapeInput.m_from._setTransformedInversePos(t, m_input[castIndex].m_from);
			m_shapeInput.m_to._setTransformedInversePos(t, m_input[castIndex].m_to);
			m_shapeInput.m_filterInfo = m_input[castIndex].m_filterInfo;
			if (shape->castRay(m_shapeInput, *m_result))
			{
				m_result->m_rootCollidable = col;
				m_result->m_normal._setRotatedDir(t.getRotation(), m_result->m_normal);
			}
		}
	}
	return m_result->m_hitFraction;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D95A0 XB1.2.1 0x827F0590 PC1.2 0x007317E0 PC1.1 0x007C2A70 PC1.0 0x007C29F0 XB1.0 ?.
void hkSimpleWorldRayCaster::castRay(hkBroadPhase& broadphase, const hkWorldRayCastInput& input, const hkCollisionFilter* filter, char* cache, hkWorldRayCastOutput& output)
{
	HK_TIMER_BEGIN("RayCstCchSim", HK_NULL);
	m_input = &input;
	m_result = &output;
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
