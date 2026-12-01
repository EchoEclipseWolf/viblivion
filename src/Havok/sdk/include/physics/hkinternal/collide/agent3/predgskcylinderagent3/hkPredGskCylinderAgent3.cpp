// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkPredGskCylinderAgent3.obj).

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
// FUNCTION PC1.2.1 0x008FE280 XB1.2.1 0x8281C398 PC1.2 0x00756450 PC1.1 0x007F0150 PC1.0 0x007F0060 XB1.0 ?.
hkAgentData* HK_CALL hkPredGskCylinderAgent3::create(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* agentData)
{
    entry->m_userData = 0;
    if (input.m_bodyA->getShape()->getType() == HK_SHAPE_CYLINDER)
    {
        entry->m_userData |= 1;
    }
    if (input.m_bodyB->getShape()->getType() == HK_SHAPE_CYLINDER)
    {
        entry->m_userData |= 2;
    }
    return hkPredGskAgent3::create(input, entry, agentData);
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008FEFD0 XB1.2.1 0x8281D2A0 PC1.2 0x007571A0 PC1.1 0x007F0EA0 PC1.0 0x007F0DB0 XB1.0 ?.
void HK_CALL hkPredGskCylinderAgent3::registerAgent3(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::Agent3Funcs f;
    f.m_createFunc = hkPredGskCylinderAgent3::create;
    f.m_processFunc = hkPredGskCylinderAgent3::process;
    f.m_sepNormalFunc = hkPredGskAgent3::sepNormal;
    f.m_cleanupFunc = hkPredGskAgent3::cleanup;
    f.m_removePointFunc = hkPredGskAgent3::removePoint;
    f.m_commitPotentialFunc = hkPredGskAgent3::commitPotential;
    f.m_createZombieFunc = hkPredGskAgent3::createZombie;
    f.m_destroyFunc = hkPredGskAgent3::destroy;
    f.m_isPredictive = true;
    f.m_ignoreSymmetricVersion = true;
    dispatcher->registerAgent3(f, HK_SHAPE_CYLINDER, HK_SHAPE_CONVEX);
    dispatcher->registerAgent3(f, HK_SHAPE_CONVEX, HK_SHAPE_CYLINDER);
}

#include <hkinternal/collide/gjk/agent/hkGskAgentUtil.h>

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void resetGskManifold(hkGskManifold* gskManifold, hkAgentEntry* entry, hkContactMgr* mgr)
{
	hkGskManifold_cleanup(gskManifold, mgr);
	entry->m_numContactPoints = gskManifold->m_numContactPoints;
	gskManifold->init();
}

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void convertCylinderCacheToCapsuleCache(hkGskCache& gskCache, const hkBool* isReplacedWithCapsule)
{
	if (isReplacedWithCapsule[0])
	{
		gskCache.m_vertices[0] = static_cast<hkUint16>((1 - ((gskCache.m_vertices[0] >> 7) & 1)) << 4);
		if (gskCache.m_dimA > 1)
		{
			gskCache.m_vertices[0] = 0x10;
			gskCache.m_vertices[1] = 0;
			if (gskCache.m_dimA == 3)
			{
				gskCache.m_dimA = 2;
				gskCache.m_vertices[2] = gskCache.m_vertices[3];
			}
		}
	}
	if (isReplacedWithCapsule[1])
	{
		hkUint16* verticesB = gskCache.m_vertices + static_cast<hkInt8>(gskCache.m_dimA);
		verticesB[0] = static_cast<hkUint16>((1 - ((verticesB[0] >> 7) & 1)) << 4);
		if (gskCache.m_dimB > 1)
		{
			gskCache.m_vertices[static_cast<hkInt8>(gskCache.m_dimA)] = 0x10;
			gskCache.m_vertices[static_cast<hkInt8>(gskCache.m_dimA) + 1] = 0;
			if (gskCache.m_dimB == 3)
			{
				gskCache.m_dimB = 2;
			}
		}
	}
}

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void replaceCylindersWithCapsulesInCdBodies(const hkCdBody*** bodies, const hkBool* useCapsule, hkCdBody* tempBodies, const hkCdBody** savedBodies)
{
	for (int i = 0; i < 2; i++)
	{
		if (useCapsule[i])
		{
			const hkCylinderShape* cylinder = static_cast<const hkCylinderShape*>((*bodies[i])->getShape());
			hkCapsuleShape* capsule = new hkCapsuleShape(cylinder->getVertex(0), cylinder->getVertex(1), cylinder->getCylinderRadius() + cylinder->getRadius() + 0.002f);
			hkCdBody* temp = &tempBodies[i];
			new (temp) hkCdBody(*bodies[i], (*bodies[i])->getMotionState());
			temp->setShape(capsule);
			savedBodies[i] = *bodies[i];
			*bodies[i] = temp;
		}
		else
		{
			savedBodies[i] = HK_NULL;
		}
	}
}

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void restoreOriginalShapesInCdBodies(const hkCdBody*** bodies, const hkCdBody** savedBodies)
{
	for (int i = 0; i < 2; i++)
	{
		if (savedBodies[i])
		{
			const hkShape* capsule = (*bodies[i])->getShape();
			capsule->removeReference();
			*bodies[i] = savedBodies[i];
		}
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008FE2D0 XB1.2.1 0x8281C428 PC1.2 0x007564A0 PC1.1 0x007F01A0 PC1.0 0x007F00B0 XB1.0 ?.
hkAgentData* HK_CALL hkPredGskCylinderAgent3::process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, hkAgentData* agentData, hkVector4* separatingNormal, hkProcessCollisionOutput& output)
{
	HK_TIMER_BEGIN("PredGskf3", HK_NULL);
	HK_TIMER_BEGIN_LIST("intern", "init");
	hkPredGskAgent3Data* data = reinterpret_cast<hkPredGskAgent3Data*>(agentData);
	hkGskManifold& manifold = data->m_manifold;
	hkReal distAtT1 = input.m_distAtT1;
	const hkCdBody** bodies[2];
	bodies[0] = const_cast<const hkCdBody**>(&input.m_bodyA);
	bodies[1] = const_cast<const hkCdBody**>(&input.m_bodyB);
	hkBool isCylinder[2];
	hkBool useCapsule[2];
	isCylinder[0] = (entry->m_userData & 1) != 0;
	isCylinder[1] = ((entry->m_userData >> 1) & 1) != 0;
	useCapsule[0] = ((entry->m_userData >> 2) & 1) != 0;
	useCapsule[1] = ((entry->m_userData >> 3) & 1) != 0;
	const hkCdBody* savedBodies[2];
	savedBodies[0] = HK_NULL;
	savedBodies[1] = HK_NULL;
	hkCdBody tempBodies[2];
	hkVector4 checkForCylinderSeparatingNormal;
	hkPredGskAgent3::sepNormal(input, agentData, checkForCylinderSeparatingNormal);

	for (int i = 0; i < 2; i++)
	{
		if (isCylinder[i])
		{
			const hkCylinderShape* cylinder = static_cast<const hkCylinderShape*>((*bodies[i])->getShape());
			hkVector4 axis;
			axis.setSub4(cylinder->getVertex(1), cylinder->getVertex(0));
			axis.normalize3();
			axis.setRotatedDir((*bodies[i])->getTransform().getRotation(), axis);
			const hkReal absAxisDotNormal = hkMath::fabs(axis.dot3(checkForCylinderSeparatingNormal));
			if (useCapsule[i])
			{
				if (absAxisDotNormal > 0.17f)
				{
					useCapsule[i] = false;
					entry->m_userData &= ~(4 << i);
					resetGskManifold(&manifold, entry, input.m_contactMgr);
				}
			}
			else if (absAxisDotNormal < 0.085f)
			{
				useCapsule[i] = true;
				entry->m_userData |= (4 << i);
				resetGskManifold(&manifold, entry, input.m_contactMgr);
			}
		}
	}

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
			hk4dGskCollideCalcToi(input, allowedPenetration, minSeparation, toiSeparation, *reinterpret_cast<hkGskCache*>(agentData), *separatingNormal, output);
			goto process;
		}
	}
	if (distAtT1 > qi->m_manifoldTimDistance)
	{
		(*separatingNormal)(3) = distAtT1;
		if (manifold.m_numContactPoints)
		{
			HK_TIMER_SPLIT_LIST("getPoints");
			replaceCylindersWithCapsulesInCdBodies(bodies, useCapsule, tempBodies, savedBodies);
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
		replaceCylindersWithCapsulesInCdBodies(bodies, useCapsule, tempBodies, savedBodies);
		hkGskCache* cache = reinterpret_cast<hkGskCache*>(agentData);
		hkGskCache capsuleCache;
		if (useCapsule[0] || useCapsule[1])
		{
			cache = &capsuleCache;
			capsuleCache = *reinterpret_cast<const hkGskCache*>(agentData);
			convertCylinderCacheToCapsuleCache(capsuleCache, useCapsule);
		}
		hkGskAgentUtil_processCollisionNoTim(input, entry, agentData, *cache, manifold, *separatingNormal, output);
		*separatingNormal = checkForCylinderSeparatingNormal;
	}

	restoreOriginalShapesInCdBodies(bodies, savedBodies);
	entry->m_numContactPoints = manifold.m_numContactPoints;
	HK_TIMER_END_LIST();
	HK_TIMER_END();
	return hkAddByteOffset(agentData, (sizeof(hkGskCache) + manifold.getTotalSizeInBytes() + 15) & ~15);
}


