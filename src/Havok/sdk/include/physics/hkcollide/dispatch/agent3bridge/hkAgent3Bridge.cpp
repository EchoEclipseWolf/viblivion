// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkAgent3Bridge.obj).

#include <hkcollide/dispatch/agent3bridge/hkAgent3Bridge.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkinternal/collide/agent3/hkAgent3.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00925510 XB1.2.1 0x8284CA68 PC1.2 0x0077D800 PC1.1 0x0081D200 PC1.0 0x0081D1A0 XB1.0 ?.
void* HK_CALL hkAgent3Bridge::process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, void* agentData, hkVector4* separatingNormalOut, hkProcessCollisionOutput& result)
{
    reinterpret_cast<hkCollisionAgent*>(entry->m_userData)->processCollision(*input.m_bodyA, *input.m_bodyB, *input.m_input, result);
    return agentData;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00925540 XB1.2.1 ? PC1.2 0x0077D830 PC1.1 0x0081D230 PC1.0 0x0081D1D0 XB1.0 ?.
void HK_CALL hkAgent3Bridge::destroy(hkAgentEntry* entry, void* agentData, hkContactMgr* mgr)
{
    reinterpret_cast<hkCollisionAgent*>(entry->m_userData)->cleanup();
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00925550 XB1.2.1 ? PC1.2 0x0077D840 PC1.1 0x0081D240 PC1.0 0x0081D1E0 XB1.0 ?.
void HK_CALL hkAgent3Bridge::updateFilter(hkAgentEntry* entry, void* agentData, hkCdBody& bodyA, hkCdBody& bodyB, const hkCollisionInput& input)
{
    reinterpret_cast<hkCollisionAgent*>(entry->m_userData)->updateShapeCollectionFilter(bodyA, bodyB, input);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00925570 XB1.2.1 ? PC1.2 0x0077D860 PC1.1 0x0081D260 PC1.0 0x0081D200 XB1.0 ?.
void HK_CALL hkAgent3Bridge::invalidateTim(hkAgentEntry* entry, void* agentData, hkCollisionInput& input)
{
    reinterpret_cast<hkCollisionAgent*>(entry->m_userData)->invalidateTim(input);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00925590 XB1.2.1 ? PC1.2 0x0077D880 PC1.1 0x0081D280 PC1.0 0x0081D220 XB1.0 ?.
void HK_CALL hkAgent3Bridge::warpTime(hkAgentEntry* entry, void* agentData, hkReal oldTime, hkReal newTime, hkCollisionInput& input)
{
    reinterpret_cast<hkCollisionAgent*>(entry->m_userData)->warpTime(oldTime, newTime, input);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009255B0 XB1.2.1 ? PC1.2 0x0077D8A0 PC1.1 0x0081D2A0 PC1.0 0x0081D240 XB1.0 ?.
void HK_CALL hkAgent3Bridge::removePoint(hkAgentEntry* entry, void* agentData, hkContactPointId idToRemove)
{
    reinterpret_cast<hkCollisionAgent*>(entry->m_userData)->removePoint(idToRemove);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009255D0 XB1.2.1 ? PC1.2 0x0077D8C0 PC1.1 0x0081D2C0 PC1.0 0x0081D260 XB1.0 ?.
void HK_CALL hkAgent3Bridge::commitPotential(hkAgentEntry* entry, void* agentData, hkContactPointId newId)
{
    reinterpret_cast<hkCollisionAgent*>(entry->m_userData)->commitPotential(newId);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009255F0 XB1.2.1 ? PC1.2 0x0077D8E0 PC1.1 0x0081D2E0 PC1.0 0x0081D280 XB1.0 ?.
void HK_CALL hkAgent3Bridge::createZombie(hkAgentEntry* entry, void* agentData, hkContactPointId idTobecomeZombie)
{
    reinterpret_cast<hkCollisionAgent*>(entry->m_userData)->createZombie(idTobecomeZombie);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00925610 XB1.2.1 0x8284CB68 PC1.2 0x0077D900 PC1.1 0x0081D300 PC1.0 0x0081D2A0 XB1.0 ?.
void* HK_CALL hkAgent3Bridge::create(const hkAgent3Input& input, hkAgentEntry* entry, void* agentData)
{
    hkCollisionAgent* agent = input.m_input->m_dispatcher->getNewCollisionAgent(*input.m_bodyA, *input.m_bodyB, *input.m_input, input.m_contactMgr);
    entry->m_userData = reinterpret_cast<unsigned long>(agent);
    entry->m_streamCommand = hkAgent3::STREAM_CALL_AGENT;
    return agentData;
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00925690 XB1.2.1 0x8284CC38 PC1.2 0x0077D980 PC1.1 0x0081D380 PC1.0 0x0081D320 XB1.0 ?.
int HK_CALL hkAgent3Bridge::registerAgent3(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::Agent3Funcs f;
    f.m_sepNormalFunc = HK_NULL;
    f.m_cleanupFunc = HK_NULL;
    f.m_commitPotentialFunc = commitPotential;
    f.m_createZombieFunc = createZombie;
    f.m_removePointFunc = removePoint;
    f.m_createFunc = create;
    f.m_processFunc = process;
    f.m_destroyFunc = destroy;
    f.m_updateFilterFunc = updateFilter;
    f.m_invalidateTimFunc = invalidateTim;
    f.m_warpTimeFunc = warpTime;
    f.m_isPredictive = true;
    return dispatcher->registerAgent3(f, HK_SHAPE_ALL, HK_SHAPE_ALL);
}
