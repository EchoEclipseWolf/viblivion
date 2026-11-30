// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/dispatch/hkagentregisterutil.h).

#include <hkcollide/agent/bv/hkBvAgent.h>
#include <hkcollide/agent/bvtreestream/hkBvTreeStreamAgent.h>
#include <hkcollide/agent/bvtree/hkMoppAgent.h>
#include <hkcollide/agent/bvtreestream/hkMoppBvTreeStreamAgent.h>
#include <hkcollide/agent/list/hkListAgent.h>
#include <hkcollide/agent/shapecollection/hkShapeCollectionAgent.h>
#include <hkcollide/agent/boxbox/hkBoxBoxAgent.h>
#include <hkcollide/agent/capsulecapsule/hkCapsuleCapsuleAgent.h>
#include <hkcollide/agent/capsuletriangle/hkCapsuleTriangleAgent.h>
#include <hkcollide/agent/gjk/hkPredGskfAgent.h>
#include <hkcollide/agent/spherebox/hkSphereBoxAgent.h>
#include <hkcollide/agent/spherecapsule/hkSphereCapsuleAgent.h>
#include <hkcollide/agent/spheresphere/hkSphereSphereAgent.h>
#include <hkcollide/agent/spheretriangle/hkSphereTriangleAgent.h>
#include <hkcollide/agent/convexlist/hkConvexListAgent.h>
#include <hkcollide/agent/multisphere/hkMultiSphereAgent.h>
#include <hkcollide/agent/multispheretriangle/hkMultiSphereTriangleAgent.h>
#include <hkcollide/agent/heightfield/hkHeightFieldAgent.h>
#include <hkcollide/agent/multirayconvex/hkMultiRayConvexAgent.h>
#include <hkcollide/agent/phantom/hkPhantomAgent.h>
#include <hkcollide/agent/transform/hkTransformAgent.h>
#include <hkcollide/dispatch/hkAgentRegisterUtil.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkinternal/collide/agent3/boxbox/hkBoxBoxAgent3.h>
#include <hkinternal/collide/agent3/capsuletriangle/hkCapsuleTriangleAgent3.h>
#include <hkinternal/collide/agent3/predgskagent3/hkPredGskAgent3.h>

void HK_CALL hkRegisterAlternateShapeTypes(hkCollisionDispatcher*);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BBC60 XB1.2.1 0x827CC4B0 PC1.2 0x00714000 PC1.1 0x0078D290 PC1.0 0x0078D4F0 XB1.0 ?.
void HK_CALL hkAgentRegisterUtil::registerAllAgents(hkCollisionDispatcher* dispatcher)
{
	hkRegisterAlternateShapeTypes(dispatcher);
	hkBvAgent::registerAgent(dispatcher);
	hkMultiSphereAgent::registerAgent(dispatcher);
	dispatcher->setEnableChecks(false);
	hkBvTreeAgent::registerAgent(dispatcher);
	hkMoppAgent::registerAgent(dispatcher);
	hkBvTreeStreamAgent::registerAgent(dispatcher);
	hkMoppBvTreeStreamAgent::registerAgent(dispatcher);
	dispatcher->setEnableChecks(true);
	dispatcher->setEnableChecks(false);
	hkShapeCollectionAgent::registerAgent(dispatcher);
	dispatcher->setEnableChecks(true);
	hkTransformAgent::registerAgent(dispatcher);
	hkPhantomAgent::registerAgent(dispatcher);
	dispatcher->setEnableChecks(false);
	hkListAgent::registerAgent(dispatcher);
	dispatcher->setEnableChecks(true);
	hkConvexListAgent::registerAgent(dispatcher);
	hkBvTreeStreamAgent::registerConvexListAgent(dispatcher);
	hkHeightFieldAgent::registerAgent(dispatcher);
	hkPredGskfAgent::registerAgent(dispatcher);
	hkPredGskAgent3::registerAgent3(dispatcher, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX);
	hkPredGskCylinderAgent3::registerAgent3(dispatcher);
	hkBoxBoxAgent::registerAgent(dispatcher);
	hkBoxBoxAgent3::registerAgent3(dispatcher);
	hkSphereSphereAgent::registerAgent(dispatcher);
	hkSphereCapsuleAgent::registerAgent(dispatcher);
	hkSphereTriangleAgent::registerAgent(dispatcher);
	hkPredGskAgent3::registerAgent3(dispatcher, HK_SHAPE_TRIANGLE, HK_SHAPE_SPHERE);
	hkPredGskAgent3::registerAgent3(dispatcher, HK_SHAPE_SPHERE, HK_SHAPE_TRIANGLE);
	hkSphereBoxAgent::registerAgent(dispatcher);
	hkCapsuleCapsuleAgent::registerAgent(dispatcher);
	hkCapsuleTriangleAgent::registerAgent(dispatcher);
	hkCapsuleTriangleAgent3::registerAgent3(dispatcher);
	hkMultiSphereTriangleAgent::registerAgent(dispatcher);
	hkMultiRayConvexAgent::registerAgent(dispatcher);
	hkBvTreeStreamAgent::registerMultiRayAgent(dispatcher);
}
