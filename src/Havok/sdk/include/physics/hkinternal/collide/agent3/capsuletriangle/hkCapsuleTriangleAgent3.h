// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkCapsuleTriangleAgent3.obj).
// Streamed capsule/triangle agent.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_CAPSULETRIANGLE_HKCAPSULETRIANGLEAGENT3_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_CAPSULETRIANGLE_HKCAPSULETRIANGLEAGENT3_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
class hkCollisionDispatcher;
class hkCollisionConstraintOwner;
class hkContactMgr;
struct hkAgent3ProcessInput;
struct hkProcessCollisionOutput;

// Type location src: inferred.
struct hkCapsuleTriangleCache3
{
    hkContactPointId m_contactPointId[3];  // Name src: inferred
    hkCollideTriangleUtil::PointTriangleDistanceCache m_triangleCache;  // Name src: inferred
};

namespace hkCapsuleTriangleAgent3
{
    hkAgentData* HK_CALL create(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* freeMemory);
    hkAgentData* HK_CALL process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, hkAgentData* agentData, hkVector4* separatingNormal, hkProcessCollisionOutput& result);
    void HK_CALL sepNormal(const hkAgent3Input& input, hkAgentData* agentData, hkVector4& separatingNormalOut);  // 3.1: no entry argument.
    hkAgentData* HK_CALL cleanup(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr);
    void HK_CALL removePoint(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idToRemove);
    void HK_CALL commitPotential(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idToRemove);
    void HK_CALL createZombie(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idToConvert);
    void HK_CALL destroy(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr);
    void HK_CALL registerAgent3(hkCollisionDispatcher* dispatcher);
}
#endif
