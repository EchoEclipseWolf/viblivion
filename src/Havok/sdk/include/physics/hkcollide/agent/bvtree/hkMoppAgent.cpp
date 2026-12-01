// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMoppAgent.obj).

#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/bvtreestream/hkBvTreeStreamAgent.h>
#include <hkcollide/agent/bvtree/hkMoppAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/null/hkNullAgent.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/Mopp/hkMoppBvTreeShape.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/linear/hkTransform.h>


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906390 XB1.2.1 0x82826730 PC1.2 0x0075E530 PC1.1 0x007F81F0 PC1.0 0x007F8180 XB1.0 ?.
hkCollisionAgent* HK_CALL hkMoppAgent::createBvBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    const int codeSizeA = static_cast<const hkMoppBvTreeShape*>(bodyA.getShape())->m_code->getCodeSize();
    const int codeSizeB = static_cast<const hkMoppBvTreeShape*>(bodyB.getShape())->m_code->getCodeSize();
    if (codeSizeA < codeSizeB)
    {
        return new hkMoppAgent(mgr);
    }
    return new hkSymmetricAgent<hkMoppAgent>(mgr);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906400 XB1.2.1 0x828267E8 PC1.2 0x0075E5A0 PC1.1 0x007F8260 PC1.0 0x007F81F0 XB1.0 ?.
void HK_CALL hkMoppAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = hkBvTreeAgent::createBvTreeShapeAgent;
    af.m_getPenetrationsFunc = hkSymmetricAgent<hkMoppAgent>::staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgent<hkMoppAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgent<hkMoppAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_MOPP, HK_SHAPE_ALL);

    af.m_createFunc = hkBvTreeAgent::createShapeBvAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_ALL, HK_SHAPE_MOPP);

    af.m_createFunc = createBvBvAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_MOPP, HK_SHAPE_MOPP);
}
