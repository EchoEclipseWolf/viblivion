// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkAgent3Bridge.obj).
// ( ). Wraps a classic hkCollisionAgent in an agent3 stream entry: the entry is tagged STREAM_CALL_AGENT and the
// agent pointer lives in the entry's second dword. Name src: TDU PDB.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKAGENT3BRIDGE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKAGENT3BRIDGE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
class hkCdBody;
class hkCollisionAgent;
class hkCollisionDispatcher;
class hkContactMgr;
struct hkCollisionInput;
struct hkAgent3ProcessInput;
struct hkProcessCollisionOutput;

namespace hkAgent3Bridge
{
    void* HK_CALL create(const hkAgent3Input& input, hkAgentEntry* entry, void* freeMemory);
    void* HK_CALL process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, void* agentData, hkVector4* separatingNormal, hkProcessCollisionOutput& result);
    void HK_CALL destroy(hkAgentEntry* entry, void* agentData, hkContactMgr* mgr);
    void HK_CALL updateFilter(hkAgentEntry* entry, void* agentData, hkCdBody& bodyA, hkCdBody& bodyB, const hkCollisionInput& input);
    void HK_CALL invalidateTim(hkAgentEntry* entry, void* agentData, hkCollisionInput& input);
    void HK_CALL warpTime(hkAgentEntry* entry, void* agentData, hkReal oldTime, hkReal newTime, hkCollisionInput& input);
    void HK_CALL removePoint(hkAgentEntry* entry, void* agentData, hkContactPointId idToRemove);
    void HK_CALL commitPotential(hkAgentEntry* entry, void* agentData, hkContactPointId idToCommit);
    void HK_CALL createZombie(hkAgentEntry* entry, void* agentData, hkContactPointId idToConvert);
    int HK_CALL registerAgent3(hkCollisionDispatcher* dispatcher);
}
#endif
