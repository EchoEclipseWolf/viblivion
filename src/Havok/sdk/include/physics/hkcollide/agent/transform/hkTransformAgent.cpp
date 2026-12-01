// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTransformAgent.obj).
/* Havok 3.1 hkTransformAgent: agent for a transform shape; re-expresses body A in the child shape's frame and forwards to the
   child agent. */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/transform/hkTransformAgent.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <hkmath/basetypes/hkMotionState.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00903F40 XB1.2.1 0x82823420 PC1.2 0x0075C120 PC1.1 0x007F5E60 PC1.0 0x007F5D20 XB1.0 ?.
void hkTransformAgent::cleanup()
{
    m_childAgent->cleanup();
    delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903F60 XB1.2.1 ? PC1.2 0x0075C140 PC1.1 0x007F5E80 PC1.0 0x007F5D40 XB1.0 ?.
void hkTransformAgent::warpTime(float oldTime, float newTime, hkCollisionInput& input)
{
    m_childAgent->warpTime(oldTime, newTime, input);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903F70 XB1.2.1 ? PC1.2 0x0075C150 PC1.1 0x007F5E90 PC1.0 0x007F5D50 XB1.0 ?.
void hkTransformAgent::removePoint(unsigned short idToRemove)
{
    m_childAgent->removePoint(idToRemove);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903F80 XB1.2.1 ? PC1.2 0x0075C160 PC1.1 0x007F5EA0 PC1.0 0x007F5D60 XB1.0 ?.
void hkTransformAgent::commitPotential(unsigned short newId)
{
    m_childAgent->commitPotential(newId);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903F90 XB1.2.1 ? PC1.2 0x0075C170 PC1.1 0x007F5EB0 PC1.0 0x007F5D70 XB1.0 ?.
void hkTransformAgent::createZombie(unsigned short idToBecomeZombie)
{
    m_childAgent->createZombie(idToBecomeZombie);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910550 XB1.2.1 ? PC1.2 0x007687E0 PC1.1 0x008024A0 PC1.0 0x00802330 XB1.0 ?.
void hkTransformAgent::invalidateTim(hkCollisionInput& input)
{
    m_childAgent->invalidateTim(input);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00904130 XB1.2.1 0x828236E0 PC1.2 0x0075C310 PC1.1 0x007F6050 PC1.0 0x007F5F10 XB1.0 ?.
void hkTransformAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
    HK_TIMER_BEGIN("Transform", HK_NULL);
    const hkTransformShape* transformShape = static_cast<const hkTransformShape*>(bodyA.getShape());
    const hkTransform& shapeTransform = transformShape->getTransform();
    hkMotionState transformed;
    transformed.getTransform().setMul(bodyA.getTransform(), shapeTransform);
    const hkMotionState& source = *bodyA.getMotionState();
    transformed.getSweptTransform().m_centerOfMass0 = source.getSweptTransform().m_centerOfMass0;
    transformed.getSweptTransform().m_centerOfMass1 = source.getSweptTransform().m_centerOfMass1;
    transformed.getSweptTransform().m_rotation0.setMul(source.getSweptTransform().m_rotation0, transformShape->getRotation());
    transformed.getSweptTransform().m_rotation1.setMul(source.getSweptTransform().m_rotation1, transformShape->getRotation());
    hkVector4 relativeCenter;
    relativeCenter.setSub4(source.getSweptTransform().m_centerOfMassLocal, shapeTransform.getTranslation());
    transformed.getSweptTransform().m_centerOfMassLocal._setRotatedInverseDir(shapeTransform.getRotation(), relativeCenter);
    transformed.m_deltaAngle = source.m_deltaAngle;
    transformed.m_objectRadius = source.m_objectRadius;

    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(&transformed);
    const hkShape* childShape = transformShape->getChildShape();
    child.setShape(childShape);
    hkCollisionDispatcher* dispatcher = input.m_dispatcher;
    m_childAgent->processCollision(child, bodyB, input, result);
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00904300 XB1.2.1 0x828239A0 PC1.2 0x0075C4E0 PC1.1 0x007F6220 PC1.0 0x007F60E0 XB1.0 ?.
void hkTransformAgent::linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
    HK_TIMER_BEGIN("Transform", HK_NULL);
    const hkTransformShape* transformShape = static_cast<const hkTransformShape*>(bodyA.getShape());
    hkTransform transform;
    transform.setMul(bodyA.getTransform(), transformShape->getTransform());
    hkCdBody child;
    child.m_parent = &bodyA;
    child.m_motion = &transform;
    const hkShape* childShape = transformShape->getChildShape();
    child.setShape(childShape);
    hkCollisionDispatcher* dispatcher = input.m_dispatcher;
    m_childAgent->linearCast(child, bodyB, input, castCollector, startCollector);
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009044F0 XB1.2.1 0x82823C80 PC1.2 0x0075C6D0 PC1.1 0x007F6410 PC1.0 0x007F62D0 XB1.0 ?.
void hkTransformAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("Transform", HK_NULL);
    const hkTransformShape* transformShape = static_cast<const hkTransformShape*>(bodyA.getShape());
    hkTransform transform;
    transform.setMul(bodyA.getTransform(), transformShape->getTransform());
    hkCdBody child;
    child.m_parent = &bodyA;
    child.m_motion = &transform;
    const hkShape* childShape = transformShape->getChildShape();
    child.setShape(childShape);
    hkCollisionDispatcher* dispatcher = input.m_dispatcher;
    m_childAgent->getClosestPoints(child, bodyB, input, collector);
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009046E0 XB1.2.1 0x82823F50 PC1.2 0x0075C8C0 PC1.1 0x007F6600 PC1.0 0x007F64C0 XB1.0 ?.
void hkTransformAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("Transform", HK_NULL);
    const hkTransformShape* transformShape = static_cast<const hkTransformShape*>(bodyA.getShape());
    hkTransform transform;
    transform.setMul(bodyA.getTransform(), transformShape->getTransform());
    hkCdBody child;
    child.m_parent = &bodyA;
    child.m_motion = &transform;
    const hkShape* childShape = transformShape->getChildShape();
    child.setShape(childShape);
    hkCollisionDispatcher* dispatcher = input.m_dispatcher;
    HK_TIMER_END();
    m_childAgent->getPenetrations(child, bodyB, input, collector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009048D0 XB1.2.1 0x82824220 PC1.2 0x0075CAB0 PC1.1 0x007F67F0 PC1.0 0x007F66B0 XB1.0 ?.
void hkTransformAgent::updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input)
{
    const hkTransformShape* transformShape = static_cast<const hkTransformShape*>(bodyA.getShape());
    hkTransform childTransform;
    childTransform.setMul(bodyA.getTransform(), transformShape->getTransform());
    hkCdBody childBody;
    childBody.m_parent = &bodyA;
    childBody.m_motion = &childTransform;
    const hkShape* childShape = transformShape->getChildShape();
    childBody.setShape(childShape);
    m_childAgent->updateShapeCollectionFilter(childBody, bodyB, input);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkTransformAgent::hkTransformAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
    : hkCollisionAgent(mgr)
{
    const hkShape* shape = bodyA.getShape();
    const hkShape* childShape = static_cast<const hkTransformShape*>(shape)->getChildShape();
    hkMotionState childMotion = *bodyA.getMotionState();
    childMotion.getTransform().setMul(bodyA.getTransform(), static_cast<const hkTransformShape*>(bodyA.getShape())->getTransform());
    hkCdBody child(&bodyA);
    child.setMotionState(&childMotion);
    child.setShape(childShape);
    hkCollisionDispatcher* dispatcher = input.m_dispatcher;
    m_childAgent = dispatcher->getNewCollisionAgent(child, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00904040 XB1.2.1 0x828235A0 PC1.2 0x0075C220 PC1.1 0x007F5F60 PC1.0 0x007F5E20 XB1.0 ?.
hkCollisionAgent* HK_CALL hkTransformAgent::createTransformAAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkTransformAgent(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00904CB0 XB1.2.1 0x82824680 PC1.2 0x0075CE90 PC1.1 0x007F6BD0 PC1.0 0x007F6A90 XB1.0 ?.
hkCollisionAgent* HK_CALL hkTransformAgent::createTransformBAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkTransformAgent>(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00904DA0 XB1.2.1 0x828247D0 PC1.2 0x0075CF80 PC1.1 0x007F6CC0 PC1.0 0x007F6B80 XB1.0 ?.
void HK_CALL hkTransformAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createTransformBAgent;
    af.m_getPenetrationsFunc = hkSymmetricAgent<hkTransformAgent>::staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgent<hkTransformAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgent<hkTransformAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_ALL, HK_SHAPE_TRANSFORM);

    af.m_createFunc = createTransformAAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_TRANSFORM, HK_SHAPE_ALL);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009047D0 XB1.2.1 0x82824098 PC1.2 0x0075C9B0 PC1.1 0x007F66F0 PC1.0 0x007F65B0 XB1.0 ?.
void HK_CALL hkTransformAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("Transform", HK_NULL);
    const hkTransformShape* transformShape = static_cast<const hkTransformShape*>(bodyA.getShape());
    hkTransform transform;
    transform.setMul(bodyA.getTransform(), transformShape->getTransform());
    hkCdBody child;
    child.m_parent = &bodyA;
    child.m_motion = &transform;
    const hkShape* childShape = transformShape->getChildShape();
    child.setShape(childShape);
    hkCollisionDispatcher* dispatcher = input.m_dispatcher;
    hkShapeType typeA = child.getShape()->getType();
    hkShapeType typeB = bodyB.getShape()->getType();
    hkCollisionDispatcher::GetPenetrationsFunc func = input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB);
    func(child, bodyB, input, collector);
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009045E0 XB1.2.1 0x82823DC8 PC1.2 0x0075C7C0 PC1.1 0x007F6500 PC1.0 0x007F63C0 XB1.0 ?.
void HK_CALL hkTransformAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("Transform", HK_NULL);
    const hkTransformShape* transformShape = static_cast<const hkTransformShape*>(bodyA.getShape());
    hkTransform transform;
    transform.setMul(bodyA.getTransform(), transformShape->getTransform());
    hkCdBody child;
    child.m_parent = &bodyA;
    child.m_motion = &transform;
    const hkShape* childShape = transformShape->getChildShape();
    child.setShape(childShape);
    hkCollisionDispatcher* dispatcher = input.m_dispatcher;
    hkShapeType typeA = child.getShape()->getType();
    hkShapeType typeB = bodyB.getShape()->getType();
    hkCollisionDispatcher::GetClosestPointsFunc func = input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB);
    func(child, bodyB, input, collector);
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009043F0 XB1.2.1 0x82823AF0 PC1.2 0x0075C5D0 PC1.1 0x007F6310 PC1.0 0x007F61D0 XB1.0 ?.
void HK_CALL hkTransformAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
    HK_TIMER_BEGIN("Transform", HK_NULL);
    const hkTransformShape* transformShape = static_cast<const hkTransformShape*>(bodyA.getShape());
    hkTransform transform;
    transform.setMul(bodyA.getTransform(), transformShape->getTransform());
    hkCdBody child;
    child.m_parent = &bodyA;
    child.m_motion = &transform;
    const hkShape* childShape = transformShape->getChildShape();
    child.setShape(childShape);
    hkCollisionDispatcher* dispatcher = input.m_dispatcher;
    hkShapeType typeA = child.getShape()->getType();
    hkShapeType typeB = bodyB.getShape()->getType();
    hkCollisionDispatcher::LinearCastFunc func = input.m_dispatcher->getLinearCastFunc(typeA, typeB);
    func(child, bodyB, input, castCollector, startCollector);
    HK_TIMER_END();
}

template class hkSymmetricAgentLinearCast<hkTransformAgent>;

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00904930 XB1.2.1 0x82824298 PC1.2 0x0075CB10 PC1.1 0x007F6850 PC1.0 0x007F6710 XB1.0 ?.
// FUNCTION PC1.2.1 0x00904970 XB1.2.1 0x828242E8 PC1.2 0x0075CB50 PC1.1 0x007F6890 PC1.0 0x007F6750 XB1.0 ?.
// FUNCTION PC1.2.1 0x009049B0 XB1.2.1 0x82824338 PC1.2 0x0075CB90 PC1.1 0x007F68D0 PC1.0 0x007F6790 XB1.0 ?.
// FUNCTION PC1.2.1 0x00904AA0 XB1.2.1 0x82824420 PC1.2 F0x0075C8C0 PC1.1 0x007F69C0 PC1.0 0x007F6880 XB1.0 ?.
// FUNCTION PC1.2.1 0x00904AE0 XB1.2.1 0x82824470 PC1.2 F0x0075C6D0 PC1.1 0x007F6A00 PC1.0 0x007F68C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00904B20 XB1.2.1 0x828244C0 PC1.2 F0x0075C310 PC1.1 0x007F6A40 PC1.0 0x007F6900 XB1.0 ?.
// FUNCTION PC1.2.1 0x00904BC0 XB1.2.1 0x82824580 PC1.2 F0x0075CAB0 PC1.1 0x007F6AE0 PC1.0 0x007F69A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00904BE0 XB1.2.1 0x82824590 PC1.2 F0x0075C4E0 PC1.1 0x007F6B00 PC1.0 0x007F69C0 XB1.0 ?.

// Name src: OR PDB; the implicit copy constructor's COMDAT.
// FUNCTION PC1.2.1 0x00903FA0 XB1.2.1 ? PC1.2 0x0075C180 PC1.1 0x007F5EC0 PC1.0 0x007F5D80 XB1.0 ?.

