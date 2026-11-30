// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkBoxBoxAgent3.obj).
// Streamed box/box agent. The agent data is the hkBoxBoxManifold followed by the cached separating normal (0x50
// bytes).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_BOXBOXAGENT3_HKBOXBOXAGENT3_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_BOXBOXAGENT3_HKBOXBOXAGENT3_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/boxbox/hkBoxBoxManifold.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
class hkCollisionDispatcher;
class hkCollisionConstraintOwner;
class hkContactMgr;
struct hkAgent3ProcessInput;
struct hkProcessCollisionOutput;

namespace hkBoxBoxAgent3
{
    hkAgentData* HK_CALL create(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* freeMemory);
    hkAgentData* HK_CALL process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, hkAgentData* agentData, hkVector4* separatingNormal, hkProcessCollisionOutput& result);
    hkAgentData* HK_CALL cleanup(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr);
    void HK_CALL removePoint(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idToRemove);
    void HK_CALL commitPotential(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idToCommit);
    void HK_CALL createZombie(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idTobecomeZombie);  // Name src: OR PDB.
    void HK_CALL destroy(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr);
    void HK_CALL registerAgent3(hkCollisionDispatcher* dispatcher);
}
#endif
