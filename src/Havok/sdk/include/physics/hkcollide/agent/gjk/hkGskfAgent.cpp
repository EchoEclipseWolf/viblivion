// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkGskfAgent.obj).

#include <hkmath/linear/hkVector4Util.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/gjk/hkGskfAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollisionQualityInfo.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCdPoint.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkinternal/collide/gjk/gskmanifold/hkGskManifold.inl>
#include <hkinternal/collide/gjk/hkGsk.h>
#include <hkinternal/collide/gjk/hkGskCache.h>
#include <hkmath/basetypes/hkMotionState.h>

// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009392E0 XB1.2.1 0x82862DF0 PC1.2 0x00791600 PC1.1 0x0082C210 PC1.0 0x0082C190 XB1.0 ?.
void hkGskfAgent::cleanup()
{
    hkGskManifold_cleanup(&m_manifold, m_contactMgr);
    delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00939300 XB1.2.1 ? PC1.2 0x00791620 PC1.1 0x0082C230 PC1.0 0x0082C1B0 XB1.0 ?.
void hkGskfAgent::removePoint(hkContactPointId idToRemove)
{
    for (int i = 0; i < m_manifold.m_numContactPoints; ++i)
    {
        if (m_manifold.m_contactPoints[i].m_id == idToRemove)
        {
            hkGskManifold_removePoint(&m_manifold, i);
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00939340 XB1.2.1 ? PC1.2 0x00791660 PC1.1 0x0082C270 PC1.0 0x0082C1F0 XB1.0 ?.
void hkGskfAgent::commitPotential(hkContactPointId newId)
{
    for (int i = 0; i < m_manifold.m_numContactPoints; ++i)
    {
        if (m_manifold.m_contactPoints[i].m_id == 0xffff)
        {
            m_manifold.m_contactPoints[i].m_id = newId;
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00939380 XB1.2.1 ? PC1.2 0x007916A0 PC1.1 0x0082C2B0 PC1.0 0x0082C230 XB1.0 ?.
void hkGskfAgent::createZombie(hkContactPointId idTobecomeZombie)
{
    for (int i = 0; i < m_manifold.m_numContactPoints; ++i)
    {
        hkGskManifold::ContactPoint& point = m_manifold.m_contactPoints[i];
        if (point.m_id == idTobecomeZombie)
        {
            point.m_dimA = 0;
            point.m_dimB = 0;
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009393B0 XB1.2.1 0x82862F18 PC1.2 0x007916D0 PC1.1 0x0082C2E0 PC1.0 0x0082C260 XB1.0 ?.
hkGskfAgent::hkGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* mgr)
    : hkGskBaseAgent(bodyA, bodyB, mgr)
{
    *reinterpret_cast<hkUint32*>(&m_manifold) = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009393E0 XB1.2.1 0x82862F60 PC1.2 0x00791700 PC1.1 0x0082C310 PC1.0 0x0082C290 XB1.0 ?.
hkCollisionAgent* HK_CALL hkGskfAgent::createGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    if (mgr)
    {
        return new hkGskfAgent(bodyA, bodyB, mgr);
    }
    return new hkGskBaseAgent(bodyA, bodyB, HK_NULL);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void hkGskAgentUtil_processCollisionNoTim(const hkAgent3ProcessInput& in3, hkAgentEntry* entry, hkGskCache& gskCache, hkGskManifold& manifold, hkVector4& separatingNormal, hkProcessCollisionOutput& output)
{
	hkGsk::GetClosesetPointInput gskInput;
	gskInput.m_shapeA = static_cast<const hkConvexShape*>(in3.m_bodyA->getShape());
	gskInput.m_shapeB = static_cast<const hkConvexShape*>(in3.m_bodyB->getShape());
	gskInput.m_aTb = &in3.m_aTb;
	gskInput.m_transformA = &in3.m_bodyA->getTransform();
	gskInput.m_collisionTolerance = in3.m_input->m_tolerance;
	hkVector4 pointOnB;
	if (hkGsk::getClosestPoint(gskInput, gskCache, separatingNormal, pointOnB) == HK_FAILURE)
	{
		if (manifold.m_numContactPoints)
		{
			hkGskManifold_cleanup(&manifold, in3.m_contactMgr);
		}
		return;
	}
	const int pointExists = hkGskManifold_doesPointExistAndResort(manifold, gskCache);
	hkProcessCdPoint* const resultPointArray = output.m_firstFreeContactPoint;
	if (manifold.m_numContactPoints > pointExists)
	{
		hkGskManifoldWork work;
		hkGskManifold_init(manifold, separatingNormal, *in3.m_bodyA, *in3.m_bodyB, in3.m_input->m_tolerance, work);
		hkGskManifold_verifyAndGetPoints(manifold, work, pointExists, output, in3.m_contactMgr);
	}
	hkProcessCdPoint* point = output.m_firstFreeContactPoint;
	point->m_contact.setPosition(pointOnB);
	point->m_contact.setSeparatingNormal(separatingNormal);
	if (pointExists)
	{
		point->m_contactPointId = manifold.m_contactPoints[0].m_id;
		output.m_firstFreeContactPoint++;
	}
	else
	{
		const hkCollisionQualityInfo* qi = in3.m_input->m_collisionQualityInfo;
		const int dims = static_cast<hkInt8>(gskCache.m_dimA) + static_cast<hkInt8>(gskCache.m_dimB);
		const hkReal createDistance = (dims == 4) ? qi->m_create4dContact : qi->m_createContact;
		if (separatingNormal(3) < createDistance)
		{
			const hkGskManifoldAddStatus status = hkGskManifold_addPoint(manifold, *in3.m_bodyA, *in3.m_bodyB, *in3.m_input, gskCache, point, resultPointArray, in3.m_contactMgr, HK_GSK_MANIFOLD_NO_ID_FOR_POTENTIALS);
			if (status == HK_GSK_MANIFOLD_POINT_ADDED)
			{
				if (point->m_contactPointId != 0xffff)
				{
					output.m_firstFreeContactPoint++;
				}
				else
				{
					const hkContactPointId id = in3.m_contactMgr->addContactPoint(*in3.m_bodyA, *in3.m_bodyB, *in3.m_input, point->m_contact);
					point->m_contactPointId = id;
					if (id == 0xffff)
					{
						hkGskManifold_removePoint(&manifold, 0);
						point = resultPointArray;
					}
					else
					{
						manifold.m_contactPoints[0].m_id = id;
						output.m_firstFreeContactPoint++;
					}
				}
			}
			else if (status == HK_GSK_MANIFOLD_POINT_REJECTED)
			{
				point = resultPointArray;
			}
			else if (status == HK_GSK_MANIFOLD_TWO_POINT2_REJECTED)
			{
				output.m_firstFreeContactPoint--;
				point = resultPointArray;
			}
			else
			{
				point = resultPointArray + status;
			}
		}
	}
	if (output.m_potentialContacts && point < output.m_firstFreeContactPoint)
	{
		*output.m_potentialContacts->m_firstFreeRepresentativeContact = point;
		output.m_potentialContacts->m_firstFreeRepresentativeContact++;
	}
}

// Name src: TDU map. One GSK query; the manifold points other than the current closest one are.
// FUNCTION PC1.2.1 0x00939450 XB1.2.1 0x82863008 PC1.2 0x00791770 PC1.1 0x0082C380 PC1.0 0x0082C300 XB1.0 ?.
// One GSK query; the manifold points other than the current closest one are
// re-verified (in world space) and reported, then the closest point is reported directly when it is already in the manifold, or offered
// to the manifold when closer than the create distance (4d distance for full-dimension features).
void hkGskfAgent::processCollisionNoTim(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output)
{
	hkAgent3ProcessInput in3;
	in3.m_bodyA = &bodyA;
	in3.m_bodyB = &bodyB;
	in3.m_contactMgr = m_contactMgr;
	in3.m_input = &input;
	in3.m_aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
	hkAgentEntry dummyEntry;
	hkGskAgentUtil_processCollisionNoTim(in3, &dummyEntry, m_cache, m_manifold, m_separatingNormal, output);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009397F0 XB1.2.1 0x828633B8 PC1.2 0x00791B10 PC1.1 0x0082C720 PC1.0 0x0082C6A0 XB1.0 ?.
void hkGskfAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
	HK_TIMER_BEGIN_LIST("GskAgent", "Tim");
	if (m_timeOfSeparatingNormal != input.m_stepInfo.m_startTime)
	{
		hkVector4 timInfo;
		hkSweptTransformUtil::calcTimInfo(*bodyA.getMotionState(), *bodyB.getMotionState(), input.m_stepInfo.m_deltaTime, timInfo);

		if (m_separatingNormal(3) > input.m_tolerance)
		{
			m_separatingNormal(3) -= timInfo.dot4xyz1(m_separatingNormal);
			if (m_separatingNormal(3) > input.m_tolerance)
			{
				goto end;
			}
		}
	}
	HK_TIMER_SPLIT_LIST("Gsk");
	m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
	processCollisionNoTim(bodyA, bodyB, input, result);
end:
	HK_TIMER_END_LIST();
}
