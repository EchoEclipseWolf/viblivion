// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkPredGskfAgent.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkTraceStream.h>
#include <hkcollide/agent/gjk/hkPredGskfAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollisionQualityInfo.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/agent3/predgskagent3/hkPredGskAgent3.h>
#include <hkinternal/collide/gjk/gskmanifold/hkGskManifold.inl>
#include <hkinternal/collide/gjk/hkGsk.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/linear/hkSweptTransformUtil.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FFBB0 XB1.2.1 0x8281E030 PC1.2 0x00757D80 PC1.1 0x007F1A80 PC1.0 0x007F1990 XB1.0 ?.
hkCollisionAgent* HK_CALL hkPredGskfAgent::createPredGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    if (mgr)
    {
        return new hkPredGskfAgent(bodyA, bodyB, mgr);
    }
    return new hkGskBaseAgent(bodyA, bodyB, HK_NULL);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FFC20 XB1.2.1 0x8281E0D0 PC1.2 0x00757DF0 PC1.1 0x007F1AF0 PC1.0 0x007F1A00 XB1.0 ?.
void HK_CALL hkPredGskfAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createPredGskfAgent;
    af.m_getPenetrationsFunc = hkGskBaseAgent::staticGetPenetrations;
    af.m_getClosestPointFunc = hkGskBaseAgent::staticGetClosestPoints;
    af.m_linearCastFunc = hkIterativeLinearCastAgent::staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FFC70 XB1.2.1 0x8281E140 PC1.2 0x00757E40 PC1.1 0x007F1B40 PC1.0 0x007F1A50 XB1.0 ?.
void hkPredGskfAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
	HK_TIMER_BEGIN_LIST("PredGskf", "init");
	char names[2][128];
	if (m_timeOfSeparatingNormal == input.m_stepInfo.m_startTime)
	{
		goto haveNormal;
	}
	if (!input.m_collisionQualityInfo->m_useContinuousPhysics)
	{
		m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
		goto process;
	}
	{
		HK_TIMER_BEGIN("recalcT0", HK_NULL);
		hkTransform tA;
		hkTransform tB;
		hkCdBody bodyA0(&bodyA, &tA);
		bodyA0.setShape(bodyA.getShape(), bodyA.getShapeKey());
		hkCdBody bodyB0(&bodyB, &tB);
		bodyB0.setShape(bodyB.getShape(), bodyB.getShapeKey());
		hkSweptTransformUtil::lerp2(bodyA.getMotionState()->getSweptTransform(), input.m_stepInfo.m_startTime, tA);
		hkSweptTransformUtil::lerp2(bodyB.getMotionState()->getSweptTransform(), input.m_stepInfo.m_startTime, tB);
		const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
		const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.getShape());
		hkGsk gsk;
		gsk.init(shapeA, shapeB, m_cache);
		calcSeparatingNormal(bodyA0, bodyB0, input.m_collisionQualityInfo->m_keepContact, gsk, m_separatingNormal);
		gsk.exitAndExportCache(m_cache);
		HK_TIMER_END();
	}
haveNormal:
	m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
	{
		const hkMotionState* msA = bodyA.getMotionState();
		const hkMotionState* msB = bodyB.getMotionState();
		hkVector4 timInfo;
		hkSweptTransformUtil::calcTimInfo(*msA, *msB, input.m_stepInfo.m_deltaTime, timInfo);
		const hkReal projectedLinearDelta = timInfo.dot3(m_separatingNormal);
		const hkReal distAtT1 = m_separatingNormal(3) - projectedLinearDelta - timInfo(3);
		if (distAtT1 > input.m_collisionQualityInfo->m_keepContact && m_allowedPenetration * 0.5f < distAtT1)
		{
			HK_TIMER_SPLIT_LIST("tim");
			hkToiPrintf("Tim", "# Tim %-6s %-6s dist:%2.4f \n", names[0], names[1], distAtT1);
			m_separatingNormal(3) = distAtT1;
			if (m_manifold.m_numContactPoints)
			{
				hkGskManifold_cleanup(&m_manifold, m_contactMgr);
			}
			goto end;
		}
		if (input.m_collisionQualityInfo->m_useContinuousPhysics)
		{
			HK_TIMER_SPLIT_LIST("toi");
			hkAgent3ProcessInput in3;
			in3.m_bodyA = &bodyA;
			in3.m_bodyB = &bodyB;
			in3.m_input = &input;
			in3.m_contactMgr = m_contactMgr;
			in3.m_distAtT1 = distAtT1;
			in3.m_linearTimInfo = timInfo;
			const hkCollisionQualityInfo* qi = input.m_collisionQualityInfo;
			const hkReal w = m_separatingNormal(3);
			const hkReal minSeparation = hkMath::min2(qi->m_minSeparation * m_allowedPenetration, w + qi->m_minExtraSeparation * m_allowedPenetration);
			if (!(distAtT1 >= minSeparation))
			{
				const hkReal toiSeparation = hkMath::min2(qi->m_toiSeparation * m_allowedPenetration, w + qi->m_toiExtraSeparation * m_allowedPenetration);
				hk4dGskCollideCalcToi(in3, m_allowedPenetration, minSeparation, toiSeparation, m_cache, m_separatingNormal, result);
				goto process;
			}
		}
		if (distAtT1 > input.m_collisionQualityInfo->m_manifoldTimDistance)
		{
			HK_TIMER_SPLIT_LIST("getPoints");
			hkToiPrintf("Pts", "# Pts %-6s %-6s dist:%2.4f \n", names[0], names[1], distAtT1);
			m_separatingNormal(3) = distAtT1;
			hkGskManifoldWork work;
			hkGskManifold_init(m_manifold, m_separatingNormal, bodyA, bodyB, input.m_tolerance, work);
			hkGskManifold_verifyAndGetPoints(m_manifold, work, 0, result, m_contactMgr);
			goto end;
		}
	}
process:
	HK_TIMER_SPLIT_LIST("process");
	processCollisionNoTim(bodyA, bodyB, input, result);
end:
	HK_TIMER_END_LIST();
}
