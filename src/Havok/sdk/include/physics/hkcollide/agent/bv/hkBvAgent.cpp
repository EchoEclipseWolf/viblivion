// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBvAgent.obj).
/* Havok 3.1 hkBvAgent (hkcollide/agent/bv/hkBvAgent.h): bounding-volume agent; runs the child agent only while the
   bounding volume overlaps. */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/bv/hkBvAgent.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/collector/bodypaircollector/hkFlagCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkSimpleClosestContactCollector.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/bv/hkBvShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A8B0 XB1.2.1 0x8282BCF0 PC1.2 0x00762A90 PC1.1 0x007FC850 PC1.0 0x007FC6D0 XB1.0 ?.
hkBvAgent::hkBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
	: hkCollisionAgent(mgr)
{
	const hkBvShape* bvShape = static_cast<const hkBvShape*>(bodyA.getShape());
	hkCdBody bvBody;
	bvBody.m_parent = &bodyA;
	bvBody.setMotionState(bodyA.getMotionState());
	const hkShape* s0 = bvShape->m_boundingVolumeShape;
	bvBody.setShape(s0);
	m_boundingVolumeAgent = input.m_dispatcher->getNewCollisionAgent(bvBody, bodyB, input, mgr);
	m_childAgent = HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090AF60 XB1.2.1 0x8282C688 PC1.2 0x00763140 PC1.1 0x007FCF00 PC1.0 0x007FCD80 XB1.0 ?.
void hkBvAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN_LIST("hkBvAgent", "checkBvShape");
	{

	const hkBvShape* bvShape = static_cast<const hkBvShape*>(bodyA.getShape());
	hkCdBody bvBody(&bodyA);
	const hkShape* s1 = bvShape->m_boundingVolumeShape;
	bvBody.setShape(s1);

	hkFlagCdBodyPairCollector checker;
	m_boundingVolumeAgent->getPenetrations(bvBody, bodyB, input, checker);
	if (checker.hasHit())
	{
		HK_TIMER_SPLIT_LIST("child");
		const hkShape* s2 = bvShape->m_childShape;
		bvBody.setShape(s2);
		if (!m_childAgent)
		{
			m_childAgent = input.m_dispatcher->getNewCollisionAgent(bvBody, bodyB, input, m_contactMgr);
		}
		m_childAgent->getClosestPoints(bvBody, bodyB, input, collector);
	}
	else if (m_childAgent)
	{
		m_childAgent->cleanup();
		m_childAgent = HK_NULL;
	}

	}
	HK_TIMER_END_LIST();
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A9A0 XB1.2.1 0x8282BE50 PC1.2 0x00762B80 PC1.1 0x007FC940 PC1.0 0x007FC7C0 XB1.0 ?.
void hkBvAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& collector)
{
	HK_TIMER_BEGIN_LIST("hkBvAgent", "checkBvShape");

	const hkBvShape* bvShape = static_cast<const hkBvShape*>(bodyA.getShape());
	hkCdBody bvBody(&bodyA);
	const hkShape* s3 = bvShape->m_boundingVolumeShape;
	bvBody.setShape(s3);

	hkFlagCdBodyPairCollector checker;
	m_boundingVolumeAgent->getPenetrations(bvBody, bodyB, input, checker);
	if (checker.hasHit())
	{
		HK_TIMER_SPLIT_LIST("child");
		const hkShape* s4 = bvShape->m_childShape;
		bvBody.setShape(s4);
		if (!m_childAgent)
		{
			m_childAgent = input.m_dispatcher->getNewCollisionAgent(bvBody, bodyB, input, m_contactMgr);
		}
		m_childAgent->processCollision(bvBody, bodyB, input, collector);
	}
	else if (m_childAgent)
	{
		m_childAgent->cleanup();
		m_childAgent = HK_NULL;
	}

	HK_TIMER_END_LIST();
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090AB90 XB1.2.1 0x8282C118 PC1.2 0x00762D70 PC1.1 0x007FCB30 PC1.0 0x007FC9B0 XB1.0 ?.
void hkBvAgent::linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
	HK_TIMER_BEGIN_LIST("hkBvAgent", "checkBvShape");
	{

	const hkBvShape* bvShape = static_cast<const hkBvShape*>(bodyA.getShape());
	hkCdBody bvBody(&bodyA);
	const hkShape* s5 = bvShape->m_boundingVolumeShape;
	bvBody.setShape(s5);

	hkSimpleClosestContactCollector checker;
	m_boundingVolumeAgent->linearCast(bvBody, bodyB, input, checker, &checker);
	if (checker.hasHit())
	{
		HK_TIMER_SPLIT_LIST("child");
		const hkShape* s6 = bvShape->m_childShape;
		bvBody.setShape(s6);
		if (!m_childAgent)
		{
			m_childAgent = input.m_dispatcher->getNewCollisionAgent(bvBody, bodyB, input, m_contactMgr);
		}
		m_childAgent->linearCast(bvBody, bodyB, input, collector, startCollector);
	}
	else if (m_childAgent)
	{
		m_childAgent->cleanup();
		m_childAgent = HK_NULL;
	}

	}
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090B4B0 XB1.2.1 0x8282CE60 PC1.2 0x00763690 PC1.1 0x007FD450 PC1.0 0x007FD2D0 XB1.0 ?.
void hkBvAgent::updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input)
{
	const hkBvShape* bvShape = static_cast<const hkBvShape*>(bodyA.getShape());
	hkCdBody bvBody(&bodyA);
	const hkShape* s0 = bvShape->m_boundingVolumeShape;
	bvBody.setShape(s0);
	m_boundingVolumeAgent->updateShapeCollectionFilter(bvBody, bodyB, input);
	if (m_childAgent)
	{
		const hkShape* s1 = bvShape->m_childShape;
		bvBody.setShape(s1);
		m_childAgent->updateShapeCollectionFilter(bvBody, bodyB, input);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A960 XB1.2.1 0x8282BDF0 PC1.2 0x00762B40 PC1.1 0x007FC900 PC1.0 0x007FC780 XB1.0 ?.
hkCollisionAgent* HK_CALL hkBvAgent::createBvShapeAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
	return new hkBvAgent(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090B150 XB1.2.1 0x8282C958 PC1.2 0x00763330 PC1.1 0x007FD0F0 PC1.0 0x007FCF70 XB1.0 ?.
void HK_CALL hkBvAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN_LIST("hkBvAgent", "checkBvShape");
	{

	const hkBvShape* bvShape = static_cast<const hkBvShape*>(bodyA.getShape());
	hkCdBody bvBody;
	bvBody.m_parent = &bodyA;
	bvBody.setMotionState(bodyA.getMotionState());
	const hkShape* s1 = bvShape->m_boundingVolumeShape;
	bvBody.setShape(s1);
	hkShapeType typeA = bvBody.getShape()->getType();
	hkShapeType typeB = bodyB.getShape()->getType();

	hkCollisionDispatcher::GetPenetrationsFunc checkFunc = input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB);
	hkFlagCdBodyPairCollector checker;
	checkFunc(bvBody, bodyB, input, checker);
	if (checker.hasHit())
	{
		HK_TIMER_SPLIT_LIST("child");
		const hkShape* s2 = bvShape->m_childShape;
		bvBody.setShape(s2);
		typeA = bvBody.getShape()->getType();
		input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB)(bvBody, bodyB, input, collector);
	}

	}
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090ADA0 XB1.2.1 0x8282C3F8 PC1.2 0x00762F80 PC1.1 0x007FCD40 PC1.0 0x007FCBC0 XB1.0 ?.
void HK_CALL hkBvAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
	HK_TIMER_BEGIN_LIST("hkBvAgent", "checkBvShape");
	{

	const hkBvShape* bvShape = static_cast<const hkBvShape*>(bodyA.getShape());
	hkCdBody bvBody;
	bvBody.m_parent = &bodyA;
	bvBody.setMotionState(bodyA.getMotionState());
	const hkShape* s5 = bvShape->m_boundingVolumeShape;
	bvBody.setShape(s5);
	hkShapeType typeA = bvBody.getShape()->getType();
	hkShapeType typeB = bodyB.getShape()->getType();

	hkCollisionDispatcher::LinearCastFunc checkFunc = input.m_dispatcher->getLinearCastFunc(typeA, typeB);
	hkSimpleClosestContactCollector checker;
	checkFunc(bvBody, bodyB, input, checker, &checker);
	if (checker.hasHit())
	{
		HK_TIMER_SPLIT_LIST("child");
		const hkShape* s6 = bvShape->m_childShape;
		bvBody.setShape(s6);
		typeA = bvBody.getShape()->getType();
		input.m_dispatcher->getLinearCastFunc(typeA, typeB)(bvBody, bodyB, input, collector, startCollector);
	}

	}
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090B3C0 XB1.2.1 0x8282CCE8 PC1.2 0x007635A0 PC1.1 0x007FD360 PC1.0 0x007FD1E0 XB1.0 ?.
void HK_CALL hkBvAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	HK_TIMER_BEGIN("hkBvAgent", HK_NULL);
	const hkBvShape* bvShape = static_cast<const hkBvShape*>(bodyA.getShape());
	hkCdBody bvBody;
	bvBody.m_parent = &bodyA;
	bvBody.setMotionState(bodyA.getMotionState());
	const hkShape* s = bvShape->m_boundingVolumeShape;
	bvBody.setShape(s);
	hkShapeType typeA = bvBody.getShape()->getType();
	hkShapeType typeB = bodyB.getShape()->getType();
	input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB)(bvBody, bodyB, input, collector);
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090B2F0 XB1.2.1 0x8282CBD0 PC1.2 0x007634D0 PC1.1 0x007FD290 PC1.0 0x007FD110 XB1.0 ?.
void hkBvAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	HK_TIMER_BEGIN("hkBvAgent", HK_NULL);
	const hkBvShape* bvShape = static_cast<const hkBvShape*>(bodyA.getShape());
	hkCdBody bvBody;
	bvBody.m_parent = &bodyA;
	bvBody.setMotionState(bodyA.getMotionState());
	const hkShape* s0 = bvShape->m_boundingVolumeShape;
	bvBody.setShape(s0);
	m_boundingVolumeAgent->getPenetrations(bvBody, bodyB, input, collector);
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A7B0 XB1.2.1 0x8282BB00 PC1.2 0x00762990 PC1.1 0x007FC750 PC1.0 0x007FC5D0 XB1.0 ?.
void hkBvAgent::cleanup()
{
    m_boundingVolumeAgent->cleanup();
    if (m_childAgent)
    {
        m_childAgent->cleanup();
        m_childAgent = HK_NULL;
    }
    delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A7E0 XB1.2.1 0x8282BB78 PC1.2 0x007629C0 PC1.1 0x007FC780 PC1.0 0x007FC600 XB1.0 ?.
void hkBvAgent::invalidateTim(hkCollisionInput& input)
{
    m_boundingVolumeAgent->invalidateTim(input);
    if (m_childAgent)
    {
        m_childAgent->invalidateTim(input);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A810 XB1.2.1 0x8282BBE8 PC1.2 0x007629F0 PC1.1 0x007FC7B0 PC1.0 0x007FC630 XB1.0 ?.
void hkBvAgent::warpTime(float oldTime, float newTime, hkCollisionInput& input)
{
    m_boundingVolumeAgent->warpTime(oldTime, newTime, input);
    if (m_childAgent)
    {
        m_childAgent->warpTime(oldTime, newTime, input);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A850 XB1.2.1 0x8282BC78 PC1.2 0x00762A30 PC1.1 0x007FC7F0 PC1.0 0x007FC670 XB1.0 ?.
void hkBvAgent::removePoint(hkContactPointId idToRemove)
{
    if (m_childAgent)
    {
        m_childAgent->removePoint(idToRemove);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A870 XB1.2.1 0x8282BCA0 PC1.2 0x00762A50 PC1.1 0x007FC810 PC1.0 0x007FC690 XB1.0 ?.
void hkBvAgent::commitPotential(hkContactPointId newId)
{
    if (m_childAgent)
    {
        m_childAgent->commitPotential(newId);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A890 XB1.2.1 0x8282BCC8 PC1.2 0x00762A70 PC1.1 0x007FC830 PC1.0 0x007FC6B0 XB1.0 ?.
void hkBvAgent::createZombie(hkContactPointId idTobeZombified)
{
    if (m_childAgent)
    {
        m_childAgent->createZombie(idTobeZombified);
    }
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090B6A0 XB1.2.1 0x8282D088 PC1.2 F0x007634D0 PC1.1 0x007FD640 PC1.0 0x007FD4C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090B6E0 XB1.2.1 0x8282D0D8 PC1.2 F0x00763140 PC1.1 0x007FD680 PC1.0 0x007FD500 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090B720 XB1.2.1 0x8282D128 PC1.2 F0x00762B80 PC1.1 0x007FD6C0 PC1.0 0x007FD540 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090B7C0 XB1.2.1 0x8282D1E8 PC1.2 F0x00763690 PC1.1 0x007FD760 PC1.0 0x007FD5E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090B7E0 XB1.2.1 0x8282D1F8 PC1.2 F0x00762D70 PC1.1 0x007FD780 PC1.0 0x007FD600 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090B530 XB1.2.1 0x8282CF00 PC1.2 0x00763710 PC1.1 0x007FD4D0 PC1.0 0x007FD350 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090B570 XB1.2.1 0x8282CF50 PC1.2 0x00763750 PC1.1 0x007FD510 PC1.0 0x007FD390 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090B5B0 XB1.2.1 0x8282CFA0 PC1.2 0x00763790 PC1.1 0x007FD550 PC1.0 0x007FD3D0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090B8B0 XB1.2.1 0x8282D2E8 PC1.2 0x00763A90 PC1.1 0x007FD850 PC1.0 0x007FD6D0 XB1.0 ?.
hkCollisionAgent* HK_CALL hkBvAgent::createShapeBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
	return new hkSymmetricAgent<hkBvAgent>(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090B8F0 XB1.2.1 0x8282D360 PC1.2 0x00763AD0 PC1.1 0x007FD890 PC1.0 0x007FD710 XB1.0 ?.
void HK_CALL hkBvAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createShapeBvAgent;
		af.m_getPenetrationsFunc = hkSymmetricAgent<hkBvAgent>::staticGetPenetrations;
		af.m_getClosestPointFunc = hkSymmetricAgent<hkBvAgent>::staticGetClosestPoints;
		af.m_linearCastFunc = hkSymmetricAgent<hkBvAgent>::staticLinearCast;
		af.m_isFlipped = true;
		af.m_isPredictive = false;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_ALL, HK_SHAPE_BV);
	}
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createBvShapeAgent;
		af.m_getPenetrationsFunc = staticGetPenetrations;
		af.m_getClosestPointFunc = staticGetClosestPoints;
		af.m_linearCastFunc = staticLinearCast;
		af.m_isFlipped = false;
		af.m_isPredictive = false;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_BV, HK_SHAPE_ALL);
	}
}

