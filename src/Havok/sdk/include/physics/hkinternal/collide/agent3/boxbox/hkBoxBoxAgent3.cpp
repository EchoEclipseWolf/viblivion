// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkBoxBoxAgent3.obj).

#include <string.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkinternal/collide/boxbox/hkBoxBoxCollisionDetection.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Box/hkBoxShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkinternal/collide/agent3/boxbox/hkBoxBoxAgent3.h>
#include <hkinternal/collide/agent3/hkAgent3.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FD6D0 XB1.2.1 ? PC1.2 0x007558A0 PC1.1 0x007EF5A0 PC1.0 0x007EF4B0 XB1.0 ?.
void HK_CALL hkBoxBoxAgent3::removePoint(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idToRemove)
{
    hkBoxBoxManifold& manifold = *reinterpret_cast<hkBoxBoxManifold*>(agentData);
    for (int i = 0; i < manifold.m_numPoints; ++i)
    {
        if (manifold.m_contactPoints[i].m_contactPointId == idToRemove)
        {
            manifold.removePoint(i);
            --entry->m_numContactPoints;
            return;
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FD710 XB1.2.1 ? PC1.2 0x007558E0 PC1.1 0x007EF5E0 PC1.0 0x007EF4F0 XB1.0 ?.
void HK_CALL hkBoxBoxAgent3::commitPotential(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idToCommit)
{
    hkBoxBoxManifold& manifold = *reinterpret_cast<hkBoxBoxManifold*>(agentData);
    for (int i = 0; i < manifold.m_numPoints; ++i)
    {
        if (manifold.m_contactPoints[i].m_contactPointId == HK_INVALID_CONTACT_POINT)
        {
            manifold.m_contactPoints[i].m_contactPointId = idToCommit;
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void HK_CALL hkBoxBoxAgent3::createZombie(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idTobecomeZombie)
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FD740 XB1.2.1 0x8281B5E8 PC1.2 0x00755910 PC1.1 0x007EF610 PC1.0 0x007EF520 XB1.0 ?.
hkAgentData* HK_CALL hkBoxBoxAgent3::create(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* agentData)
{
    if (agentData)
    {
        new (agentData) hkBoxBoxManifold();
    }
    return hkAddByteOffset(agentData, sizeof(hkBoxBoxManifold));  /* includes m_manifoldNormalInB */
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FD760 XB1.2.1 0x8281B628 PC1.2 0x00755930 PC1.1 0x007EF630 PC1.0 0x007EF540 XB1.0 ?.
hkAgentData* HK_CALL hkBoxBoxAgent3::cleanup(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr)
{
    hkBoxBoxManifold& manifold = *reinterpret_cast<hkBoxBoxManifold*>(agentData);
    for (int i = 0; i < manifold.m_numPoints; ++i)
    {
        hkContactPointId id = manifold.m_contactPoints[i].m_contactPointId;
        if (id != HK_INVALID_CONTACT_POINT)
        {
            mgr->removeContactPoint(id);
        }
    }
    manifold.m_numPoints = 0;
    entry->m_numContactPoints = 0;
    return hkAddByteOffset(agentData, sizeof(hkBoxBoxManifold));  /* includes m_manifoldNormalInB */
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FD7C0 XB1.2.1 ? PC1.2 0x00755990 PC1.1 0x007EF690 PC1.0 0x007EF5A0 XB1.0 ?.
void HK_CALL hkBoxBoxAgent3::destroy(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr)
{
    cleanup(entry, agentData, mgr);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBoxBoxCollisionDetection::hkBoxBoxCollisionDetection(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput* env, hkContactMgr* mgr, hkProcessCollisionOutput* result, const hkTransform& aTb, const hkTransform& wTa, const hkVector4& radiusA, const hkTransform& wTb, const hkVector4& radiusB, hkReal tolerance)
    : m_bodyA(&bodyA), m_bodyB(&bodyB), m_env(env), m_contactMgr(mgr), m_result(result), m_wTa(&wTa), m_wTb(&wTb), m_aTb(aTb)
{
    memcpy(&m_radiusA, &radiusA, sizeof(m_radiusA));
    memcpy(&m_radiusB, &radiusB, sizeof(m_radiusB));
    m_tolerance = tolerance;
    m_tolerance4.setAll(m_tolerance);
    m_boundaryTolerance = 0.01f;
    m_keepRadiusA.setAdd4(m_tolerance4, m_radiusA);
    m_keepRadiusB.setAdd4(m_tolerance4, m_radiusB);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FD7D0 XB1.2.1 0x8281B6A8 PC1.2 0x007559A0 PC1.1 0x007EF6A0 PC1.0 0x007EF5B0 XB1.0 ?.
hkAgentData* HK_CALL hkBoxBoxAgent3::process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, hkAgentData* agentData, hkVector4* separatingNormal, hkProcessCollisionOutput& output)
{
    HK_TIMER_BEGIN("BoxBox3", HK_NULL);
    hkBoxBoxManifold& manifold = *reinterpret_cast<hkBoxBoxManifold*>(agentData);
    const hkBoxShape* boxA = static_cast<const hkBoxShape*>(input.m_bodyA->getShape());
    const hkBoxShape* boxB = static_cast<const hkBoxShape*>(input.m_bodyB->getShape());
    hkVector4 radiusA; radiusA.setAll(boxA->getRadius());
    hkVector4 rA; rA.setAdd4(boxA->getHalfExtents(), radiusA);
    hkVector4 radiusB; radiusB.setAll(boxB->getRadius());
    hkVector4 rB; rB.setAdd4(boxB->getHalfExtents(), radiusB);
    const hkReal tolerance = input.m_input->m_tolerance;
    hkBoxBoxCollisionDetection bbcd(*input.m_bodyA, *input.m_bodyB, input.m_input, input.m_contactMgr, &output, input.m_aTb, input.m_bodyA->getTransform(), rA, input.m_bodyB->getTransform(), rB, tolerance);
    bbcd.calcManifold(manifold);
    entry->m_numContactPoints = manifold.m_numPoints;
    HK_TIMER_END();
    return hkAddByteOffset(agentData, sizeof(hkBoxBoxManifold));  /* includes m_manifoldNormalInB */
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008FD9C0 XB1.2.1 0x8281B8F0 PC1.2 0x00755B90 PC1.1 0x007EF890 PC1.0 0x007EF7A0 XB1.0 ?.
void HK_CALL hkBoxBoxAgent3::registerAgent3(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::Agent3Funcs f;
    f.m_createFunc = create;
    f.m_processFunc = process;
    f.m_sepNormalFunc = HK_NULL;
    f.m_cleanupFunc = cleanup;
    f.m_removePointFunc = removePoint;
    f.m_commitPotentialFunc = commitPotential;
    f.m_createZombieFunc = createZombie;
    f.m_updateFilterFunc = HK_NULL;
    f.m_destroyFunc = destroy;
    f.m_isPredictive = false;
    dispatcher->registerAgent3(f, HK_SHAPE_BOX, HK_SHAPE_BOX);
}
