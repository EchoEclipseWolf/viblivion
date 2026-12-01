// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMoppBvTreeStreamAgent.obj).
// (registerAgent plus the hkSymmetricAgentLinearCast<hkMoppAgent> statics it registers). Name src: TDU map.

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/bvtreestream/hkBvTreeStreamAgent.h>
#include <hkcollide/agent/bvtree/hkMoppAgent.h>
#include <hkcollide/agent/bvtreestream/hkMoppBvTreeStreamAgent.h>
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
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/linear/hkTransform.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00905FD0 XB1.2.1 0x82826158 PC1.2 0x0075E170 PC1.1 0x007F7F00 PC1.0 0x007F7D80 XB1.0 ?.
void HK_CALL hkMoppBvTreeStreamAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = hkBvTreeStreamAgent::createBvTreeShapeAgent;
    af.m_getPenetrationsFunc = hkSymmetricAgent<hkMoppAgent>::staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgent<hkMoppAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgent<hkMoppAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_MOPP, HK_SHAPE_CONVEX);

    af.m_createFunc = hkBvTreeStreamAgent::createShapeBvAgent;
    af.m_getPenetrationsFunc = hkMoppAgent::staticGetPenetrations;
    af.m_getClosestPointFunc = hkMoppAgent::staticGetClosestPoints;
    af.m_linearCastFunc = hkMoppAgent::staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_CONVEX, HK_SHAPE_MOPP);

    af.m_createFunc = hkMoppAgent::createBvBvAgent;
    af.m_getPenetrationsFunc = hkMoppAgent::staticGetPenetrations;
    af.m_getClosestPointFunc = hkMoppAgent::staticGetClosestPoints;
    af.m_linearCastFunc = hkMoppAgent::staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_MOPP, HK_SHAPE_MOPP);
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00905EE0 XB1.2.1 0x82826070 PC1.2 0x0075E080 PC1.1 0x007F7E10 PC1.0 0x007F7C90 XB1.0 ?.
