// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkPhantomAgent.obj).
// Agent between a phantom-callback shape and any other body; fires enter/leave events on the shape.

#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/phantom/hkPhantomAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/phantomcallback/hkPhantomCallbackShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00903D20 XB1.2.1 0x828230D8 PC1.2 0x0075BF00 PC1.1 0x007F5C50 PC1.0 0x007F5B10 XB1.0 ?.
void hkPhantomAgent::cleanup()
{
    if (m_bodyTypeA == HK_SHAPE_PHANTOM_CALLBACK)
    {
        m_shapeA->phantomLeaveEvent(m_collidableA, m_collidableB);
    }
    if (m_bodyTypeB == HK_SHAPE_PHANTOM_CALLBACK)
    {
        m_shapeB->phantomLeaveEvent(m_collidableB, m_collidableA);
    }
    delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7CC0 XB1.2.1 ? PC1.2 0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
// FOLDED: processCollision (vtable slot 6 of 0x00A9BD10) is the same empty body and shares this address (ICF).
void hkPhantomAgent::getClosestPoints(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdPointCollector&)
{
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
void hkPhantomAgent::processCollision(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkProcessCollisionOutput&)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903D60 XB1.2.1 0x82823168 PC1.2 0x0075BF40 PC1.1 0x007F5C90 PC1.0 0x007F5B50 XB1.0 ?.
void hkPhantomAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput&, hkCdBodyPairCollector& collector)
{
    collector.addCdBodyPair(bodyA, bodyB);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903D80 XB1.2.1 ? PC1.2 0x0075BF60 PC1.1 0x007F5CB0 PC1.0 0x007F5B70 XB1.0 ?.
void HK_CALL hkPhantomAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput&, hkCdBodyPairCollector& collector)
{
    collector.addCdBodyPair(bodyA, bodyB);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903DA0 XB1.2.1 ? PC1.2 0x0075BF80 PC1.1 F0x005D61E0 PC1.0 F0x007C8D30 XB1.0 ?.
void hkPhantomAgent::linearCast(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, hkCdPointCollector&, hkCdPointCollector*)
{
}

// FUNCTION PC1.2.1 0x00903DB0 XB1.2.1 ? PC1.2 0x0075BF90 PC1.1 0x007F5CD0 PC1.0 0x007F5B90 XB1.0 ?.
hkPhantomAgent::hkPhantomAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* mgr)
:   hkCollisionAgent(mgr)
{
    m_collidableA = bodyA.getRootCollidable();
    m_collidableB = bodyB.getRootCollidable();
    m_bodyTypeA = bodyA.getShape()->getType();
    m_bodyTypeB = bodyB.getShape()->getType();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903E20 XB1.2.1 0x82823268 PC1.2 0x0075C000 PC1.1 0x007F5D40 PC1.0 0x007F5C00 XB1.0 ?.
hkCollisionAgent* HK_CALL hkPhantomAgent::createPhantomAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    hkPhantomAgent* agent = new hkPhantomAgent(bodyA, bodyB, mgr);
    if (agent->m_bodyTypeA == HK_SHAPE_PHANTOM_CALLBACK)
    {
        hkPhantomCallbackShape* shape = static_cast<hkPhantomCallbackShape*>(const_cast<hkShape*>(bodyA.getShape()));
        shape->phantomEnterEvent(bodyA.getRootCollidable(), bodyB.getRootCollidable(), input);
        agent->m_shapeA = shape;
    }
    if (agent->m_bodyTypeB == HK_SHAPE_PHANTOM_CALLBACK)
    {
        hkPhantomCallbackShape* shape = static_cast<hkPhantomCallbackShape*>(const_cast<hkShape*>(bodyB.getShape()));
        shape->phantomEnterEvent(bodyB.getRootCollidable(), bodyA.getRootCollidable(), input);
        agent->m_shapeB = shape;
    }
    return agent;
}

// FOLDED: staticGetClosestPoints / staticLinearCast are empty and share 0x00918000 (ICF) with hkProcess::init.
void HK_CALL hkPhantomAgent::staticGetClosestPoints(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdPointCollector&)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void HK_CALL hkPhantomAgent::staticLinearCast(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, hkCdPointCollector&, hkCdPointCollector*)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903EE0 XB1.2.1 0x82823398 PC1.2 0x0075C0C0 PC1.1 0x007F5E00 PC1.0 0x007F5CC0 XB1.0 ?.
void HK_CALL hkPhantomAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createPhantomAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_PHANTOM_CALLBACK, HK_SHAPE_ALL);
    dispatcher->registerCollisionAgent(af, HK_SHAPE_ALL, HK_SHAPE_PHANTOM_CALLBACK);
}
