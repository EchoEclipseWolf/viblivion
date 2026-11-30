// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiSphereAgent.obj).
/* Havok 3.1 hkMultiSphereAgent (hkcollide/agent/deprecated/multisphere/hkMultiSphereAgent.h): one child agent per sphere,
   each run against a temporary sphere body placed at the sphere centre. */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/multisphere/hkMultiSphereAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/MultiSphere/hkMultiSphereShape.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkmath/basetypes/hkMotionState.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00909650 XB1.2.1 0x8282A5D0 PC1.2 0x007617C0 PC1.1 0x007FB580 PC1.0 0x007FB400 XB1.0 ?.
void hkMultiSphereAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
    HK_TIMER_BEGIN("MultiSphere", HK_NULL);
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    hkMotionState motion;
    motion = *bodyA.getMotionState();
    hkSphereShape sphere(0.0f);
    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(&motion);
    const KeyAgentPair* e = m_agents.m_data;
    for (int i = m_agents.m_size - 1; i >= 0; ++e, --i)
    {
        const hkVector4& s = shape->getSpheres()[e->m_key];
        hkVector4 rot;
        rot._setRotatedDir(motion.getTransform().getRotation(), s);
        const hkMotionState* parent = bodyA.getMotionState();
        motion.getTransform().getTranslation().setAdd4(parent->getTransform().getTranslation(), rot);
        motion.getSweptTransform().m_centerOfMass0.setAdd4(parent->getSweptTransform().m_centerOfMass0, rot);
        motion.getSweptTransform().m_centerOfMass1.setAdd4(parent->getSweptTransform().m_centerOfMass1, rot);
        sphere.setRadius(s(3));
        child.setShape(&sphere);
        child.m_shapeKey = i;
        e->m_agent->processCollision(child, bodyB, input, result);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009097D0 XB1.2.1 0x8282A7C8 PC1.2 0x00761940 PC1.1 0x007FB700 PC1.0 0x007FB580 XB1.0 ?.
void hkMultiSphereAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("MultiSphere", HK_NULL);
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    hkMotionState motion;
    motion = *bodyA.getMotionState();
    hkSphereShape sphere(0.0f);
    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(&motion);
    const KeyAgentPair* e = m_agents.m_data;
    for (int i = m_agents.m_size - 1; i >= 0; ++e, --i)
    {
        const hkVector4& s = shape->getSpheres()[e->m_key];
        hkVector4 rot;
        rot._setRotatedDir(motion.getTransform().getRotation(), s);
        const hkMotionState* parent = bodyA.getMotionState();
        motion.getTransform().getTranslation().setAdd4(parent->getTransform().getTranslation(), rot);
        sphere.setRadius(s(3));
        child.setShape(&sphere);
        child.m_shapeKey = i;
        e->m_agent->getClosestPoints(child, bodyB, input, collector);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00909DE0 XB1.2.1 0x8282AF60 PC1.2 0x00761F50 PC1.1 0x007FBD10 PC1.0 0x007FBB90 XB1.0 ?.
void hkMultiSphereAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("MultiSphere", HK_NULL);
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    hkMotionState motion;
    motion = *bodyA.getMotionState();
    hkSphereShape sphere(0.0f);
    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(&motion);
    const KeyAgentPair* e = m_agents.m_data;
    for (int i = m_agents.m_size - 1; i >= 0; ++e, --i)
    {
        const hkVector4& s = shape->getSpheres()[e->m_key];
        hkVector4 rot;
        rot._setRotatedDir(motion.getTransform().getRotation(), s);
        const hkMotionState* parent = bodyA.getMotionState();
        motion.getTransform().getTranslation().setAdd4(parent->getTransform().getTranslation(), rot);
        sphere.setRadius(s(3));
        child.setShape(&sphere);
        child.m_shapeKey = i;
        e->m_agent->getPenetrations(child, bodyB, input, collector);
        if (collector.m_earlyOut)
        {
            break;
        }
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00909AD0 XB1.2.1 0x8282AB90 PC1.2 0x00761C40 PC1.1 0x007FBA00 PC1.0 0x007FB880 XB1.0 ?.
void hkMultiSphereAgent::linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
    HK_TIMER_BEGIN("MultiSphere", HK_NULL);
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    hkMotionState motion;
    motion = *bodyA.getMotionState();
    hkSphereShape sphere(0.0f);
    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(&motion);
    const KeyAgentPair* entries = m_agents.m_data;
    for (int i = m_agents.m_size - 1; i >= 0; --i)
    {
        const hkVector4& s = shape->getSpheres()[i];
        hkVector4 rot;
        rot._setRotatedDir(motion.getTransform().getRotation(), s);
        const hkMotionState* parent = bodyA.getMotionState();
        motion.getTransform().getTranslation().setAdd4(parent->getTransform().getTranslation(), rot);
        sphere.setRadius(s(3));
        child.setShape(&sphere);
        child.m_shapeKey = i;
        entries->m_agent->linearCast(child, bodyB, input, castCollector, startCollector);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00909940 XB1.2.1 0x8282A998 PC1.2 0x00761AB0 PC1.1 0x007FB870 PC1.0 0x007FB6F0 XB1.0 ?.
void HK_CALL hkMultiSphereAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("MultiSphere", HK_NULL);
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    hkMotionState motion(*bodyA.getMotionState());
    hkSphereShape sphere(0.0f);
    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(&motion);
    hkShapeType typeB = bodyB.getShape()->getType();
    for (int i = 0; i < shape->getNumSpheres(); ++i)
    {
        const hkVector4& s = shape->getSpheres()[i];
        hkVector4 rot;
        rot._setRotatedDir(motion.getTransform().getRotation(), s);
        const hkMotionState* parent = bodyA.getMotionState();
        motion.getTransform().getTranslation().setAdd4(parent->getTransform().getTranslation(), rot);
        sphere.setRadius(s(3));
        child.setShape(&sphere);
        child.m_shapeKey = i;
        hkShapeType typeA = sphere.hkSphereShape::getType();
        input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB)(child, bodyB, input, collector);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00909C40 XB1.2.1 0x8282AD60 PC1.2 0x00761DB0 PC1.1 0x007FBB70 PC1.0 0x007FB9F0 XB1.0 ?.
void HK_CALL hkMultiSphereAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
    HK_TIMER_BEGIN("MultiSphere", HK_NULL);
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    hkMotionState motion(*bodyA.getMotionState());
    hkSphereShape sphere(0.0f);
    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(&motion);
    hkShapeType typeB = bodyB.getShape()->getType();
    for (int i = 0; i < shape->getNumSpheres(); ++i)
    {
        const hkVector4& s = shape->getSpheres()[i];
        hkVector4 rot;
        rot._setRotatedDir(motion.getTransform().getRotation(), s);
        const hkMotionState* parent = bodyA.getMotionState();
        motion.getTransform().getTranslation().setAdd4(parent->getTransform().getTranslation(), rot);
        sphere.setRadius(s(3));
        child.setShape(&sphere);
        child.m_shapeKey = i;
        hkShapeType typeA = sphere.hkSphereShape::getType();
        input.m_dispatcher->getLinearCastFunc(typeA, typeB)(child, bodyB, input, collector, startCollector);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00909F50 XB1.2.1 0x8282B148 PC1.2 0x007620C0 PC1.1 0x007FBE80 PC1.0 0x007FBD00 XB1.0 ?.
void HK_CALL hkMultiSphereAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("MultiSphere", HK_NULL);
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    hkMotionState motion(*bodyA.getMotionState());
    hkSphereShape sphere(0.0f);
    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(&motion);
    hkShapeType typeB = bodyB.getShape()->getType();
    for (int i = 0; i < shape->getNumSpheres(); ++i)
    {
        const hkVector4& s = shape->getSpheres()[i];
        hkVector4 rot;
        rot._setRotatedDir(motion.getTransform().getRotation(), s);
        const hkMotionState* parent = bodyA.getMotionState();
        motion.getTransform().getTranslation().setAdd4(parent->getTransform().getTranslation(), rot);
        sphere.setRadius(s(3));
        child.setShape(&sphere);
        child.m_shapeKey = i;
        hkShapeType typeA = sphere.hkSphereShape::getType();
        input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB)(child, bodyB, input, collector);
        if (collector.m_earlyOut) { break; }
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A260 XB1.2.1 0x8282B4E8 PC1.2 0x007623D0 PC1.1 0x007FC190 PC1.0 0x007FC010 XB1.0 ?.
// b3/f90A260.cpp. Creates one child agent per sphere, placing a temporary sphere shape at the sphere's world position.
hkMultiSphereAgent::hkMultiSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
	: hkCollisionAgent(mgr)
{
	const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
	const int numSpheres = shape->getNumSpheres();
	hkArray<KeyAgentPair>& agents = m_agents;
	agents.reserve(numSpheres);
	hkSphereShape sphere(0.0f);
	hkMotionState motion;
	motion = *bodyA.getMotionState();
	hkCdBody child;
	child.setMotionState(&motion);
	child.m_parent = &bodyA;
	const hkVector4* s = shape->getSpheres();
	for (int i = 0; i < numSpheres; i++)
	{
		hkVector4 rot;
		rot._setRotatedDir(motion.getTransform().getRotation(), *s);
		const hkMotionState* parent = bodyA.getMotionState();
		motion.getTransform().getTranslation().setAdd4(parent->getTransform().getTranslation(), rot);
		motion.getSweptTransform().m_centerOfMass0.setAdd4(parent->getSweptTransform().m_centerOfMass0, rot);
		motion.getSweptTransform().m_centerOfMass1.setAdd4(parent->getSweptTransform().m_centerOfMass1, rot);
		sphere.setRadius((*s)(3));
		child.setShape(&sphere);
		KeyAgentPair& pair = agents[agents.m_size++];
		child.m_shapeKey = i;
		pair.m_agent = input.m_dispatcher->getNewCollisionAgent(child, bodyB, input, mgr);
		pair.m_key = i;
		s++;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A5A0 XB1.2.1 0x8282B868 PC1.2 0x00762710 PC1.1 0x007FC4D0 PC1.0 0x007FC350 XB1.0 ?.
hkCollisionAgent* HK_CALL hkMultiSphereAgent::createListBAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
	return new hkMultiSphereAgent(bodyA, bodyB, input, mgr);
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090A0F0 XB1.2.1 0x8282B360 PC1.2 0x00762260 PC1.1 0x007FC020 PC1.0 0x007FBEA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090A130 XB1.2.1 0x8282B3B0 PC1.2 0x007622A0 PC1.1 0x007FC060 PC1.0 0x007FBEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090A170 XB1.2.1 0x8282B400 PC1.2 0x007622E0 PC1.1 0x007FC0A0 PC1.0 0x007FBF20 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090A480 XB1.2.1 0x8282B708 PC1.2 0x007625F0 PC1.1 0x007FC3B0 PC1.0 0x007FC230 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090A4C0 XB1.2.1 0x8282B758 PC1.2 0x00762630 PC1.1 0x007FC3F0 PC1.0 0x007FC270 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090A500 XB1.2.1 0x8282B7A8 PC1.2 0x00762670 PC1.1 0x007FC430 PC1.0 0x007FC2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090A5E0 XB1.2.1 0x8282B8C8 PC1.2 0x007627C0 PC1.1 0x007FC580 PC1.0 0x007FC400 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A6E0 XB1.2.1 0x8282B9B8 PC1.2 0x007628C0 PC1.1 0x007FC680 PC1.0 0x007FC500 XB1.0 ?.
hkCollisionAgent* HK_CALL hkMultiSphereAgent::createListAAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkMultiSphereAgent>(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090A720 XB1.2.1 0x8282BA30 PC1.2 0x00762900 PC1.1 0x007FC6C0 PC1.0 0x007FC540 XB1.0 ?.
void HK_CALL hkMultiSphereAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createListAAgent;
		af.m_getPenetrationsFunc = hkSymmetricAgent<hkMultiSphereAgent>::staticGetPenetrations;
		af.m_getClosestPointFunc = hkSymmetricAgent<hkMultiSphereAgent>::staticGetClosestPoints;
		af.m_linearCastFunc = hkSymmetricAgent<hkMultiSphereAgent>::staticLinearCast;
		af.m_isFlipped = true;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_ALL, HK_SHAPE_MULTI_SPHERE);
	}
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createListBAgent;
		af.m_getPenetrationsFunc = staticGetPenetrations;
		af.m_getClosestPointFunc = staticGetClosestPoints;
		af.m_linearCastFunc = staticLinearCast;
		af.m_isFlipped = false;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_MULTI_SPHERE, HK_SHAPE_ALL);
	}
}

// FUNCTION PC1.2.1 F0x0090A430 XB1.2.1 ? PC1.2 F0x007625A0 PC1.1 F0x007FC360 PC1.0 F0x007FC1E0 XB1.0 ?.
hkMultiSphereAgent::~hkMultiSphereAgent()
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00909620 XB1.2.1 ? PC1.2 F0x0075D010 PC1.1 F0x007FB550 PC1.0 F0x007FB3D0 XB1.0 ?.
void hkMultiSphereAgent::cleanup()
{
	for (int index = 0; index < m_agents.m_size; ++index)
	{
		m_agents.m_data[index].m_agent->cleanup();
	}
	delete this;
}
