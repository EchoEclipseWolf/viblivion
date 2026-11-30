// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkPredGskAgent3.obj).
// Predictive GSK agent3 contact-id callbacks.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_PREDGSKAGENT3_HKPREDGSKAGENT3_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_PREDGSKAGENT3_HKPREDGSKAGENT3_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/gjk/gskmanifold/hkGskManifold.h>

class hkCollisionDispatcher;
class hkCollisionConstraintOwner;
class hkContactMgr;
struct hkAgent3ProcessInput;
struct hkProcessCollisionOutput;

// Name src: TH1 PDB.
class hkGskCache;
extern "C" void HK_CALL hk4dGskCollideCalcToi(const hkAgent3ProcessInput& input, hkReal allowedPenetration, hkReal minSeparation, hkReal toiSeparation, hkGskCache& cache, hkVector4& separatingNormal, hkProcessCollisionOutput& result);

// Type location src: inferred.
struct hkPredGskAgent3Data
{
    hkUint8 m_cache[12];  // Name src: inferred
    hkGskManifold m_manifold;  // Name src: inferred
};

namespace hkPredGskAgent3
{
    void HK_CALL removePoint(hkAgentEntry* entry, void* agentData, hkContactPointId idToRemove);
    void HK_CALL commitPotential(hkAgentEntry* entry, void* agentData, hkContactPointId newId);
    void HK_CALL createZombie(hkAgentEntry* entry, void* agentData, hkContactPointId idToBecomeZombie);
    void HK_CALL registerAgent3(hkCollisionDispatcher* dispatcher, hkShapeType typeA, hkShapeType typeB);
    /* callbacks of the family that are not recovered yet (addresses given through RES) */
    hkAgentData* HK_CALL create(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* freeMemory);
    hkAgentData* HK_CALL process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, hkAgentData* agentData, hkVector4* separatingNormal, hkProcessCollisionOutput& result);
    hkAgentData* HK_CALL cleanup(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr);
    void HK_CALL destroy(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr);
    void HK_CALL sepNormal(const hkAgent3Input& input, hkAgentData* agentData, hkVector4& separatingNormalOut);
}

/* the cylinder/convex variant (shape type 5 = HK_SHAPE_CYLINDER): create records which body is the cylinder in the entry flags, then chains to hkPredGskAgent3::create */
namespace hkPredGskCylinderAgent3
{
    hkAgentData* HK_CALL create(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* freeMemory);
    hkAgentData* HK_CALL process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, hkAgentData* agentData, hkVector4* separatingNormal, hkProcessCollisionOutput& result);
    void HK_CALL registerAgent3(hkCollisionDispatcher* dispatcher);
}

#endif
