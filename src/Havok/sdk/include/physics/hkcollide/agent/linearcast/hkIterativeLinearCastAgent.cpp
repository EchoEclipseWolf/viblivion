// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkIterativeLinearCastAgent.obj).
// Linear cast by repeated closest-point queries.

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/hkBase.h>
#include <hkcollide/agent/bvtreestream/hkBvTreeStreamAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollisionAgentConfig.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/collector/pointcollector/hkSimpleClosestContactCollector.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/shape/hkShape.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/hkMath.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00935CC0 XB1.2.1 0x8285EF68 PC1.2 0x0078DFE0 PC1.1 0x00828BF0 PC1.0 0x00828B70 XB1.0 ?.
// (inferred). Closest-point query at the start, then a bounded fraction-stepping loop moving a copy of bodyA along the path.
void hkIterativeLinearCastAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
	hkSimpleClosestContactCollector collector;
	hkCollisionInput modifiedInput = input;
	modifiedInput.m_tolerance += input.m_cachedPathLength;
	const hkShapeType typeA = bodyA.getShape()->getType();
	const hkShapeType typeB = bodyB.getShape()->getType();
	hkCollisionDispatcher::GetClosestPointsFunc getClosestPoints = input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB);

	getClosestPoints(bodyA, bodyB, modifiedInput, collector);
	if (!collector.hasHit())
	{
		return;
	}

	const hkContactPoint& contact = collector.getHitContact();
	hkCdPoint cdPoint(bodyA, bodyB);
	cdPoint.m_contact.setSeparatingNormal(contact.getSeparatingNormal());
	cdPoint.m_contact.setPosition(contact.getPosition());
	if (contact.getDistance() < input.m_tolerance && startCollector)
	{
		startCollector->addCdPoint(cdPoint);
	}

	hkVector4 path;
	path = input.m_path;

	const float projectedVelocity = contact.getNormal().dot3(path);
	const float distance = contact.getDistance();
	const float distanceAfter = distance + projectedVelocity;
	if (distanceAfter > 0.0f)
	{
		return;
	}
	if (projectedVelocity + input.m_maxExtraPenetration >= 0.0f)
	{
		return;
	}

	if (distance <= input.m_config->m_iterativeLinearCastEarlyOutDistance)
	{
		if (distance > 0.0f)
		{
			const float fraction = distance / (distance - distanceAfter);
			if (fraction > castCollector.getEarlyOutDistance())
			{
				return;
			}
			cdPoint.m_contact.setDistance(fraction);
		}
		else
		{
			cdPoint.m_contact.setDistance(0.0f);
		}
		castCollector.addCdPoint(cdPoint);
		return;
	}

	hkSimpleClosestContactCollector stepCollector;
	cdPoint.m_contact.setDistance(distance / (distance - distanceAfter));

	hkMotionState movedState(*bodyA.getMotionState());
	hkCdBody movedBody(&bodyA, &movedState);
	movedBody.setShape(bodyA.getShape());

	for (int i = input.m_config->m_iterativeLinearCastMaxIterations - 1; i >= 0; i--)
	{
		stepCollector.reset();
		movedState.getTransform().getTranslation().setAddMul4(bodyA.getMotionState()->getTransform().getTranslation(), path, cdPoint.m_contact.getDistance());
		getClosestPoints(movedBody, bodyB, modifiedInput, stepCollector);
		if (!stepCollector.hasHit())
		{
			return;
		}
		path = input.m_path;
		const hkContactPoint& hit = stepCollector.getHitContact();
		const float stepProjected = hit.getNormal().dot3(input.m_path);
		if (stepProjected >= 0.0f)
		{
			return;
		}
		const float negProjected = -stepProjected;
		if (cdPoint.m_contact.getDistance() * negProjected + hit.getDistance() > negProjected)
		{
			return;
		}
		const float newFraction = hit.getDistance() / negProjected + cdPoint.m_contact.getDistance();
		if (newFraction > castCollector.getEarlyOutDistance())
		{
			return;
		}
		cdPoint.m_contact = hit;
		cdPoint.m_contact.setDistance(newFraction);
		if (hit.getDistance() <= input.m_config->m_iterativeLinearCastEarlyOutDistance)
		{
			break;
		}
	}
	castCollector.addCdPoint(cdPoint);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00936050 XB1.2.1 0x8285F300 PC1.2 0x0078E370 PC1.1 0x00828F80 PC1.0 0x00828F00 XB1.0 ?.
void hkIterativeLinearCastAgent::linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
	hkCollisionInput modifiedInput = input;
	modifiedInput.m_tolerance += input.m_cachedPathLength;

	hkSimpleClosestContactCollector collector;
	getClosestPoints(bodyA, bodyB, modifiedInput, collector);
	if (!collector.hasHit())
	{
		return;
	}

	const hkContactPoint& contact = collector.getHitContact();
	hkCdPoint cdPoint(bodyA, bodyB);
	cdPoint.m_contact = contact;
	if (contact.getDistance() < input.m_tolerance && startCollector)
	{
		startCollector->addCdPoint(cdPoint);
	}

	hkVector4 path;
	path = input.m_path;

	const float projectedVelocity = contact.getNormal().dot3(path);
	const float distance = contact.getDistance();
	const float distanceAfter = distance + projectedVelocity;
	if (distanceAfter > 0.0f)
	{
		return;
	}
	if (projectedVelocity + input.m_maxExtraPenetration >= 0.0f)
	{
		return;
	}

	if (distance <= input.m_config->m_iterativeLinearCastEarlyOutDistance)
	{
		if (distance > 0.0f)
		{
			const float fraction = distance / (distance - distanceAfter);
			if (fraction > castCollector.getEarlyOutDistance())
			{
				return;
			}
			cdPoint.m_contact.setDistance(fraction);
		}
		else
		{
			cdPoint.m_contact.setDistance(0.0f);
		}
		castCollector.addCdPoint(cdPoint);
		return;
	}

	hkSimpleClosestContactCollector stepCollector;
	cdPoint.m_contact.setDistance(distance / (distance - distanceAfter));

	hkMotionState movedState(*bodyA.getMotionState());
	hkCdBody movedBody(&bodyA, &movedState);
	movedBody.setShape(bodyA.getShape());

	for (int i = input.m_config->m_iterativeLinearCastMaxIterations - 1; i >= 0; i--)
	{
		stepCollector.reset();
		movedState.getTransform().getTranslation().setAddMul4(bodyA.getMotionState()->getTransform().getTranslation(), path, cdPoint.m_contact.getDistance());
		getClosestPoints(movedBody, bodyB, modifiedInput, stepCollector);
		path = input.m_path;
		const hkContactPoint& hit = stepCollector.getHitContact();
		const float stepProjected = hit.getNormal().dot3(input.m_path);
		if (stepProjected >= 0.0f)
		{
			return;
		}
		const float negProjected = -stepProjected;
		if (cdPoint.m_contact.getDistance() * negProjected + hit.getDistance() > negProjected)
		{
			return;
		}
		const float newFraction = hit.getDistance() / negProjected + cdPoint.m_contact.getDistance();
		if (newFraction > castCollector.getEarlyOutDistance())
		{
			return;
		}
		cdPoint.m_contact = hit;
		cdPoint.m_contact.setDistance(newFraction);
		if (hit.getDistance() <= input.m_config->m_iterativeLinearCastEarlyOutDistance)
		{
			break;
		}
	}
	castCollector.addCdPoint(cdPoint);
}




// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F6E80 XB1.2.1 0x82813230 PC1.2 0x0074F080 PC1.1 0x007E8D60 PC1.0 0x007E8C70 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F6EC0 XB1.2.1 0x82813278 PC1.2 0x0074F0C0 PC1.1 0x007E8DA0 PC1.0 0x007E8CB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F6F00 XB1.2.1 ? PC1.2 0x0074F100 PC1.1 0x007E8DE0 PC1.0 0x007E8CF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F6F60 XB1.2.1 0x828132D0 PC1.2 0x0074F160 PC1.1 0x007E8E40 PC1.0 0x007E8D50 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F7020 XB1.2.1 0x82813390 PC1.2 0x0074F220 PC1.1 0x007E8F00 PC1.0 0x007E8E10 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F6410 XB1.2.1 0x82825FD0 PC1.2 0x0074E610 PC1.1 0x007F7D90 PC1.0 0x007F7C50 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F6450 XB1.2.1 0x828125F8 PC1.2 0x0074E650 PC1.1 0x007F7DD0 PC1.0 0x007E82A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F6490 XB1.2.1 0x82812648 PC1.2 0x0074E690 PC1.1 0x007E83D0 PC1.0 0x007E82E0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008F6630 XB1.2.1 ? PC1.2 F0x0074E830 PC1.1 F0x007F3E00 PC1.0 F0x0052BA70 XB1.0 ?.
// FUNCTION PC1.2.1 0x00935C90 XB1.2.1 0x8285EF10 PC1.2 0x0078DFB0 PC1.1 0x00828BC0 PC1.0 0x00828B40 XB1.0 ?.
void hkSymmetricAgentFlipBodyCollector::addCdBodyPair(const hkCdBody& bodyA, const hkCdBody& bodyB)
{
	m_collector.addCdBodyPair(bodyB, bodyA);
	m_earlyOut = m_collector.getEarlyOut();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008F6600 XB1.2.1 ? PC1.2 F0x0074E800 PC1.1 F0x007F3E30 PC1.0 F0x00526D50 XB1.0 ?.
// FUNCTION PC1.2.1 0x00935BB0 XB1.2.1 0x8285EDC8 PC1.2 0x0078DED0 PC1.1 0x00828AE0 PC1.0 0x00828A60 XB1.0 ?.
void hkSymmetricAgentFlipCollector::addCdPoint(const hkCdPoint& point)
{
	hkCdPoint flipped(point.m_cdBodyB, point.m_cdBodyA);
	flipped.m_contact.getPosition().setAddMul4(point.m_contact.getPosition(), point.m_contact.getSeparatingNormal(), point.m_contact.getSeparatingNormal().getSimdAt(3));
	flipped.m_contact.setSeparatingNormal(point.m_contact.getSeparatingNormal());
	flipped.m_contact.getSeparatingNormal().neg3();
	m_collector.addCdPoint(flipped);
	m_earlyOutDistance = m_collector.m_earlyOutDistance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008F6600 XB1.2.1 ? PC1.2 F0x0074E800 PC1.1 F0x007F3E30 PC1.0 F0x00526D50 XB1.0 ?.
// FUNCTION PC1.2.1 0x00935C20 XB1.2.1 0x8285EE68 PC1.2 0x0078DF40 PC1.1 0x00828B50 PC1.0 0x00828AD0 XB1.0 ?.
void hkSymmetricAgentFlipCastCollector::addCdPoint(const hkCdPoint& point)
{
	hkCdPoint flipped(point.m_cdBodyB, point.m_cdBodyA);
	flipped.m_contact.getPosition().setAddMul4(point.m_contact.getPosition(), m_path, point.m_contact.getSeparatingNormal().getSimdAt(3));
	flipped.m_contact.getSeparatingNormal() = point.m_contact.getSeparatingNormal();
	flipped.m_contact.getSeparatingNormal().neg3();
	m_collector.addCdPoint(flipped);
	m_earlyOutDistance = m_collector.m_earlyOutDistance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7140 XB1.2.1 0x828134D0 PC1.2 0x0074F340 PC1.1 0x007E9020 PC1.0 0x007E8F30 XB1.0 ?.
hkCollisionAgent* HK_CALL hkBvTreeStreamAgent::createBvTreeShapeAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
	return new hkSymmetricAgent<hkBvTreeStreamAgent>(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7180 XB1.2.1 0x82813548 PC1.2 0x0074F380 PC1.1 0x007E9060 PC1.0 0x007E8F70 XB1.0 ?.
void HK_CALL hkBvTreeStreamAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createBvTreeShapeAgent;
		af.m_getPenetrationsFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetPenetrations;
		af.m_getClosestPointFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetClosestPoints;
		af.m_linearCastFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticLinearCast;
		af.m_isFlipped = true;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_BV_TREE, HK_SHAPE_CONVEX);
	}
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createShapeBvAgent;
		af.m_getPenetrationsFunc = hkBvTreeAgent::staticGetPenetrations;
		af.m_getClosestPointFunc = hkBvTreeAgent::staticGetClosestPoints;
		af.m_linearCastFunc = hkBvTreeAgent::staticLinearCast;
		af.m_isFlipped = false;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_CONVEX, HK_SHAPE_BV_TREE);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7210 XB1.2.1 0x82813618 PC1.2 0x0074F410 PC1.1 0x007E90F0 PC1.0 0x007E9000 XB1.0 ?.
void HK_CALL hkBvTreeStreamAgent::registerConvexListAgent(hkCollisionDispatcher* dispatcher)
{
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createBvTreeShapeAgent;
		af.m_getPenetrationsFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetPenetrations;
		af.m_getClosestPointFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetClosestPoints;
		af.m_linearCastFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticLinearCast;
		af.m_isFlipped = true;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_BV_TREE, HK_SHAPE_CONVEX_LIST);
	}
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createShapeBvAgent;
		af.m_getPenetrationsFunc = hkBvTreeAgent::staticGetPenetrations;
		af.m_getClosestPointFunc = hkBvTreeAgent::staticGetClosestPoints;
		af.m_linearCastFunc = hkBvTreeAgent::staticLinearCast;
		af.m_isFlipped = false;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_CONVEX_LIST, HK_SHAPE_BV_TREE);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F72A0 XB1.2.1 0x828136E8 PC1.2 0x0074F4A0 PC1.1 0x007E9180 PC1.0 0x007E9090 XB1.0 ?.
void HK_CALL hkBvTreeStreamAgent::registerMultiRayAgent(hkCollisionDispatcher* dispatcher)
{
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createBvTreeShapeAgent;
		af.m_getPenetrationsFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetPenetrations;
		af.m_getClosestPointFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetClosestPoints;
		af.m_linearCastFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticLinearCast;
		af.m_isFlipped = true;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_BV_TREE, HK_SHAPE_MULTI_RAY);
	}
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createShapeBvAgent;
		af.m_getPenetrationsFunc = hkBvTreeAgent::staticGetPenetrations;
		af.m_getClosestPointFunc = hkBvTreeAgent::staticGetClosestPoints;
		af.m_linearCastFunc = hkBvTreeAgent::staticLinearCast;
		af.m_isFlipped = false;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_MULTI_RAY, HK_SHAPE_BV_TREE);
	}
}

// FUNCTION PC1.2.1 0x008F7110 XB1.2.1 0x82813468 PC1.2 0x0074F310 PC1.1 0x007E8FF0 PC1.0 0x007E8F00 XB1.0 ?.
