// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkCapsuleTriangleAgent3.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkinternal/collide/agent3/capsuletriangle/hkCapsuleTriangleAgent3.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/util/hkCollideCapsuleUtil.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F8D20 XB1.2.1 ? PC1.2 0x00751010 PC1.1 0x007EACE0 PC1.0 0x007EAB00 XB1.0 ?.
void HK_CALL hkCapsuleTriangleAgent3::removePoint(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idToRemove)
{
    hkCapsuleTriangleCache3* cache = reinterpret_cast<hkCapsuleTriangleCache3*>(agentData);
    for (int i = 0; i < 3; i++)
    {
        if (cache->m_contactPointId[i] == idToRemove)
        {
            cache->m_contactPointId[i] = HK_INVALID_CONTACT_POINT;
            return;
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F8D50 XB1.2.1 ? PC1.2 0x00751040 PC1.1 0x007EAD10 PC1.0 0x007EAB30 XB1.0 ?.
void HK_CALL hkCapsuleTriangleAgent3::commitPotential(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idToCommit)
{
    hkCapsuleTriangleCache3* cache = reinterpret_cast<hkCapsuleTriangleCache3*>(agentData);
    for (int i = 0; i < 3; i++)
    {
        if (cache->m_contactPointId[i] == HK_INVALID_CONTACT_POINT)
        {
            cache->m_contactPointId[i] = idToCommit;
            return;
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F8D70 XB1.2.1 0x82815878 PC1.2 0x00751060 PC1.1 0x007EAD30 PC1.0 0x007EAB50 XB1.0 ?.
hkAgentData* HK_CALL hkCapsuleTriangleAgent3::create(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* agentData)
{
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(input.m_bodyB->getShape());
    hkCapsuleTriangleCache3* cache = reinterpret_cast<hkCapsuleTriangleCache3*>(agentData);
    entry->m_numContactPoints = 0;
    cache->m_contactPointId[0] = HK_INVALID_CONTACT_POINT;
    cache->m_contactPointId[1] = HK_INVALID_CONTACT_POINT;
    cache->m_contactPointId[2] = HK_INVALID_CONTACT_POINT;
    hkCollideTriangleUtil::setupPointTriangleDistanceCache(&triangle->getVertex(0), cache->m_triangleCache);
    return hkAddByteOffset(agentData, 0x20);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F8DB0 XB1.2.1 0x828158E8 PC1.2 0x007510A0 PC1.1 0x007EAD70 PC1.0 0x007EAB90 XB1.0 ?.
hkAgentData* HK_CALL hkCapsuleTriangleAgent3::cleanup(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr)
{
    hkCapsuleTriangleCache3* cache = reinterpret_cast<hkCapsuleTriangleCache3*>(agentData);
    for (int i = 0; i < 3; i++)
    {
        if (cache->m_contactPointId[i] != HK_INVALID_CONTACT_POINT)
        {
            mgr->removeContactPoint(cache->m_contactPointId[i]);
            cache->m_contactPointId[i] = HK_INVALID_CONTACT_POINT;
        }
    }
    return hkAddByteOffset(agentData, 0x20);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void HK_CALL hkCapsuleTriangleAgent3::createZombie(hkAgentEntry* entry, hkAgentData* agentData, hkContactPointId idToConvert)
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F8DF0 XB1.2.1 ? PC1.2 0x007510E0 PC1.1 0x007EADB0 PC1.0 0x007EABD0 XB1.0 ?.
void HK_CALL hkCapsuleTriangleAgent3::destroy(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr)
{
    cleanup(entry, agentData, mgr);
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008F9250 XB1.2.1 0x82815E00 PC1.2 0x00751540 PC1.1 0x007EB210 PC1.0 0x007EB030 XB1.0 ?.
void HK_CALL hkCapsuleTriangleAgent3::registerAgent3(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::Agent3Funcs f;
    f.m_createFunc = create;
    f.m_processFunc = process;
    f.m_sepNormalFunc = sepNormal;
    f.m_cleanupFunc = cleanup;
    f.m_removePointFunc = removePoint;
    f.m_commitPotentialFunc = commitPotential;
    f.m_createZombieFunc = createZombie;
    f.m_updateFilterFunc = HK_NULL;
    f.m_destroyFunc = destroy;
    f.m_isPredictive = false;
    dispatcher->registerAgent3(f, HK_SHAPE_CAPSULE, HK_SHAPE_TRIANGLE);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F8E00 XB1.2.1 0x82815950 PC1.2 0x007510F0 PC1.1 0x007EADC0 PC1.0 0x007EABE0 XB1.0 ?.
void HK_CALL hkCapsuleTriangleAgent3::sepNormal(const hkAgent3Input& input, hkAgentData* agentData, hkVector4& separatingNormalOut)
{
	hkCapsuleTriangleCache3* cache = reinterpret_cast<hkCapsuleTriangleCache3*>(agentData);
	const hkCdBody& capsuleBody = *input.m_bodyA;
	const hkCdBody& triangleBody = *input.m_bodyB;
	const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(capsuleBody.getShape());
	const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(triangleBody.getShape());

	hkVector4 capsuleInWorld[2];
	hkVector4Util::transformPoints(capsuleBody.getTransform(), &capsule->getVertex(0), 2, capsuleInWorld);

	hkVector4 triangleInWorld[3];
	hkVector4Util::transformPoints(triangleBody.getTransform(), &triangle->getVertex(0), 3, triangleInWorld);

	hkContactPoint points[3];
	hkCollideCapsuleUtilCapsVsTri(capsuleInWorld, capsule->getRadius(), triangleInWorld, triangle->getRadius(), cache->m_triangleCache, HK_REAL_MAX, 0, points);

	if (points[0].getSeparatingNormal()(3) < points[1].getSeparatingNormal()(3))
	{
		separatingNormalOut.getQuad() = points[0].getSeparatingNormal().getQuad();
	}
	else
	{
		separatingNormalOut.getQuad() = points[1].getSeparatingNormal().getQuad();
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F8F50 XB1.2.1 0x82815A98 PC1.2 0x00751240 PC1.1 0x007EAF10 PC1.0 0x007EAD30 XB1.0 ?.
hkAgentData* HK_CALL hkCapsuleTriangleAgent3::process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, hkAgentData* agentData, hkVector4* separatingNormal, hkProcessCollisionOutput& output)
{
	HK_TIMER_BEGIN("CapsTri3", HK_NULL);
	hkCapsuleTriangleCache3* cache = reinterpret_cast<hkCapsuleTriangleCache3*>(agentData);
	const hkCdBody& capsuleBody = *input.m_bodyA;
	const hkCdBody& triangleBody = *input.m_bodyB;
	const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(capsuleBody.getShape());
	const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(triangleBody.getShape());
	int numPoints = 0;

	hkVector4 capsuleInWorld[2];
	hkVector4Util::transformPoints(capsuleBody.getTransform(), &capsule->getVertex(0), 2, capsuleInWorld);

	hkVector4 triangleInWorld[3];
	hkVector4Util::transformPoints(triangleBody.getTransform(), &triangle->getVertex(0), 3, triangleInWorld);

	hkContactPoint points[3];
	hkCollideCapsuleUtilCapsVsTri(capsuleInWorld, capsule->getRadius(), triangleInWorld, triangle->getRadius(), cache->m_triangleCache, HK_REAL_MAX, 1, points);

	int closest;
	if (points[0].getSeparatingNormal()(3) < points[1].getSeparatingNormal()(3))
	{
		closest = 0;
		separatingNormal->getQuad() = points[0].getSeparatingNormal().getQuad();
	}
	else
	{
		closest = 1;
		separatingNormal->getQuad() = points[1].getSeparatingNormal().getQuad();
	}

	for (int i = 0; i < 3; i++)
	{
		hkContactPointId id = cache->m_contactPointId[i];
		if (points[i].getSeparatingNormal()(3) < input.m_input->m_tolerance)
		{
			bool commit = true;
			if (id == HK_INVALID_CONTACT_POINT)
			{
				if (output.m_potentialContacts)
				{
					if (input.m_contactMgr->reserveContactPoints(1) != HK_SUCCESS)
					{
						commit = false;
					}
					else
					{
						hkProcessCollisionOutput::ContactRef* ref = output.m_potentialContacts->m_firstFreePotentialContact++;
						ref->m_contactPoint = output.m_firstFreeContactPoint;
						ref->m_agentData = agentData;
						ref->m_agentEntry = entry;
					}
				}
				else
				{
					id = input.m_contactMgr->addContactPoint(*input.m_bodyA, *input.m_bodyB, *input.m_input, points[i]);
					if (id == HK_INVALID_CONTACT_POINT)
					{
						commit = false;
					}
				}
			}
			if (commit)
			{
				hkProcessCdPoint* out = output.m_firstFreeContactPoint++;
				numPoints++;
				out->m_contact = points[i];
				out->m_contactPointId = id;
				if (i == closest && output.m_potentialContacts)
				{
					*output.m_potentialContacts->m_firstFreeRepresentativeContact++ = out;
				}
			}
		}
		else if (id != HK_INVALID_CONTACT_POINT)
		{
			input.m_contactMgr->removeContactPoint(id);
			id = HK_INVALID_CONTACT_POINT;
		}
		cache->m_contactPointId[i] = id;
	}
	entry->m_numContactPoints = (unsigned char)numPoints;
	HK_TIMER_END();
	return hkAddByteOffset(agentData, 0x20);
}
