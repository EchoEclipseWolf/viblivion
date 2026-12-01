// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkPredGskAgent3.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionQualityInfo.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/Cylinder/hkCylinderShape.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/agent3/predgskagent3/hkPredGskAgent3.h>
#include <hkinternal/collide/gjk/hkGsk.h>
#include <hkinternal/collide/gjk/hkGskCache.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

#include <hkinternal/collide/gjk/gskmanifold/hkGskManifold.inl>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FF060 XB1.2.1 ? PC1.2 0x00757230 PC1.1 0x007F0F30 PC1.0 0x007F0E40 XB1.0 ?.
void HK_CALL hkPredGskAgent3::removePoint(hkAgentEntry*, void* agentData, hkContactPointId idToRemove)
{
    hkGskManifold& manifold = static_cast<hkPredGskAgent3Data*>(agentData)->m_manifold;
    for (int i = 0; i < manifold.m_numContactPoints; ++i)
    {
        if (manifold.m_contactPoints[i].m_id == idToRemove)
        {
            hkGskManifold_removePoint(&manifold, i);
            return;
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FF0A0 XB1.2.1 ? PC1.2 0x00757270 PC1.1 0x007F0F70 PC1.0 0x007F0E80 XB1.0 ?.
void HK_CALL hkPredGskAgent3::commitPotential(hkAgentEntry*, void* agentData, hkContactPointId idToCommit)
{
    hkGskManifold& manifold = static_cast<hkPredGskAgent3Data*>(agentData)->m_manifold;
    for (int i = 0; i < manifold.m_numContactPoints; ++i)
    {
        if (manifold.m_contactPoints[i].m_id == 0xffff)
        {
            manifold.m_contactPoints[i].m_id = idToCommit;
            return;
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FF0D0 XB1.2.1 ? PC1.2 0x007572A0 PC1.1 0x007F0FA0 PC1.0 0x007F0EB0 XB1.0 ?.
void HK_CALL hkPredGskAgent3::createZombie(hkAgentEntry*, void* agentData, hkContactPointId idToConvert)
{
    hkGskManifold& manifold = static_cast<hkPredGskAgent3Data*>(agentData)->m_manifold;
    int i = 0;
    int count = manifold.m_numContactPoints;
    if (count > 0)
    {
        hkGskManifold::ContactPoint* point = manifold.m_contactPoints;
        do
        {
            if (point->m_id == idToConvert)
            {
                point->m_dimA = 0;
                point->m_dimB = 0;
                return;
            }
            i++;
            point++;
        }
        while (i < count);
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FF100 XB1.2.1 0x8281D430 PC1.2 0x007572D0 PC1.1 0x007F0FD0 PC1.0 0x007F0EE0 XB1.0 ?.
// The game function table merges this 22-byte function into createZombie's entry.
void HK_CALL hkPredGskAgent3::destroy(hkAgentEntry*, hkAgentData* agentData, hkContactMgr* mgr)
{
    hkGskManifold_cleanup(&reinterpret_cast<hkPredGskAgent3Data*>(agentData)->m_manifold, mgr);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FF120 XB1.2.1 0x8281D440 PC1.2 0x007572F0 PC1.1 0x007F0FF0 PC1.0 0x007F0F00 XB1.0 ?.
hkAgentData* HK_CALL hkPredGskAgent3::create(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* agentData)
{
    const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(input.m_bodyA->getShape());
    const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(input.m_bodyB->getShape());
    hkGskCache* gskCache = reinterpret_cast<hkGskCache*>(agentData);
    hkGskManifold& gskManifold = reinterpret_cast<hkPredGskAgent3Data*>(agentData)->m_manifold;
    if (shapeB->getType() == HK_SHAPE_TRIANGLE)
    {
        gskCache->initTriangle(shapeA, shapeB, input.m_aTb);
    }
    else
    {
        gskCache->init(shapeA, shapeB, input.m_aTb);
    }
    entry->m_numContactPoints = 0;
    gskManifold.init();
    return hkAddByteOffset(agentData, (sizeof(hkGskCache) + gskManifold.getTotalSizeInBytes() + 15) & ~15);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FF180 XB1.2.1 ? PC1.2 0x00757350 PC1.1 0x007F1050 PC1.0 0x007F0F60 XB1.0 ?.
hkAgentData* HK_CALL hkPredGskAgent3::cleanup(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr)
{
    hkGskManifold* manifold = &reinterpret_cast<hkPredGskAgent3Data*>(agentData)->m_manifold;
    hkGskManifold_cleanup(manifold, mgr);
    entry->m_numContactPoints = manifold->m_numContactPoints;
    return hkAddByteOffset(agentData, (sizeof(hkGskCache) + manifold->getTotalSizeInBytes() + 15) & ~15);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FF1C0 XB1.2.1 0x8281D540 PC1.2 0x00757390 PC1.1 0x007F1090 PC1.0 0x007F0FA0 XB1.0 ?.
void HK_CALL hkPredGskAgent3::sepNormal(const hkAgent3Input& input, hkAgentData* agentData, hkVector4& separatingNormalOut)
{
    hkConvexShape* shapeA = const_cast<hkConvexShape*>(static_cast<const hkConvexShape*>(input.m_bodyA->getShape()));
    hkConvexShape* shapeB = const_cast<hkConvexShape*>(static_cast<const hkConvexShape*>(input.m_bodyB->getShape()));
    hkGskCache* cache = reinterpret_cast<hkGskCache*>(agentData);
    hkGsk gsk(cache);
    shapeA->convertVertexIdsToVertices(cache->m_vertices, gsk.m_dimA, reinterpret_cast<hkCdVertex*>(gsk.m_verticesA));
    shapeB->convertVertexIdsToVertices(cache->m_vertices + gsk.m_dimA, gsk.m_dimB, reinterpret_cast<hkCdVertex*>(gsk.m_verticesBinB));
    hkVector4 separatingNormal;
    gsk.getClosestFeature(shapeA, shapeB, input.m_aTb, separatingNormal);
    gsk.exitAndExportCache(*cache);
    float distance = separatingNormal(3);
    separatingNormalOut._setRotatedDir(input.m_bodyA->getTransform().getRotation(), separatingNormal);
    separatingNormalOut(3) = distance - shapeA->getRadius() - shapeB->getRadius();
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008FFB30 XB1.2.1 0x8281DF90 PC1.2 0x00757D00 PC1.1 0x007F1A00 PC1.0 0x007F1910 XB1.0 ?.
void HK_CALL hkPredGskAgent3::registerAgent3(hkCollisionDispatcher* dispatcher, hkShapeType typeA, hkShapeType typeB)
{
    hkCollisionDispatcher::Agent3Funcs f;
    f.m_createFunc = create;
    f.m_processFunc = process;
    f.m_sepNormalFunc = sepNormal;
    f.m_cleanupFunc = cleanup;
    f.m_removePointFunc = removePoint;
    f.m_commitPotentialFunc = commitPotential;
    f.m_createZombieFunc = createZombie;
    f.m_destroyFunc = destroy;
    f.m_isPredictive = true;
    dispatcher->registerAgent3(f, (hkShapeType)typeA, (hkShapeType)typeB);
}

#include <hkinternal/collide/gjk/agent/hkGskAgentUtil.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FF2C0 XB1.2.1 0x8281D678 PC1.2 0x00757490 PC1.1 0x007F1190 PC1.0 0x007F10A0 XB1.0 ?.
hkAgentData* HK_CALL hkPredGskAgent3::process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, hkAgentData* agentData, hkVector4* separatingNormal, hkProcessCollisionOutput& output)
{
	HK_TIMER_BEGIN("PredGskf3", HK_NULL);
	HK_TIMER_BEGIN_LIST("intern", "init");
	hkPredGskAgent3Data* data = reinterpret_cast<hkPredGskAgent3Data*>(agentData);
	hkGskManifold& manifold = data->m_manifold;
	hkGskCache& cache = *reinterpret_cast<hkGskCache*>(data->m_cache);
	hkReal distAtT1 = input.m_distAtT1;
	const hkCollisionQualityInfo* qi = input.m_input->m_collisionQualityInfo;
	if (qi->m_useContinuousPhysics)
	{
		const hkCollidable* rootA = input.m_bodyA->getRootCollidable();
		const hkReal penA = rootA->m_allowedPenetrationDepth;
		const hkCollidable* rootB = input.m_bodyB->getRootCollidable();
		const hkReal penB = rootB->m_allowedPenetrationDepth;
		const hkReal allowedPenetration = (penA < penB) ? penA : penB;
		const hkReal w = (*separatingNormal)(3);
		const hkReal b = w + allowedPenetration * qi->m_minExtraSeparation;
		const hkReal a = allowedPenetration * qi->m_minSeparation;
		const hkReal minSeparation = (a < b) ? a : b;
		if (!(distAtT1 >= minSeparation))
		{
			const hkReal d = w + allowedPenetration * qi->m_toiExtraSeparation;
			const hkReal c = allowedPenetration * qi->m_toiSeparation;
			const hkReal toiSeparation = (c < d) ? c : d;
			HK_TIMER_SPLIT_LIST("toi");
			hk4dGskCollideCalcToi(input, allowedPenetration, minSeparation, toiSeparation, cache, *separatingNormal, output);
			goto process;
		}
	}
	if (distAtT1 > qi->m_manifoldTimDistance)
	{
		(*separatingNormal)(3) = distAtT1;
		if (manifold.m_numContactPoints)
		{
			HK_TIMER_SPLIT_LIST("getPoints");
			hkGskManifoldWork work;
			hkGskManifold_init(manifold, *separatingNormal, *input.m_bodyA, *input.m_bodyB, input.m_input->m_tolerance, work);
			hkGskManifold_verifyAndGetPoints(manifold, work, 0, output, input.m_contactMgr);
			if (manifold.m_numContactPoints && output.m_potentialContacts)
			{
				*output.m_potentialContacts->m_firstFreeRepresentativeContact = output.m_firstFreeContactPoint - manifold.m_numContactPoints;
				output.m_potentialContacts->m_firstFreeRepresentativeContact += 1;
			}
		}
	}
	else
	{
process:
		HK_TIMER_SPLIT_LIST("process");
		hkGskAgentUtil_processCollisionNoTim(input, entry, agentData, cache, manifold, *separatingNormal, output);
	}
	entry->m_numContactPoints = manifold.m_numContactPoints;
	HK_TIMER_END_LIST();
	HK_TIMER_END();
	return hkAddByteOffset(agentData, (sizeof(hkGskCache) + manifold.getTotalSizeInBytes() + 15) & ~15);
}
