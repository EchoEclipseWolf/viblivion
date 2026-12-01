// File src: inferred.
#ifndef HK_GSK_AGENT_UTIL_H
#define HK_GSK_AGENT_UTIL_H

#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/gjk/hkGsk.h>
#include <hkinternal/collide/gjk/gskmanifold/hkGskManifold.inl>

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void hkGskAgentUtil_processCollisionNoTim(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* agentData, hkGskCache& cache, hkGskManifold& manifold, hkVector4& separatingNormal, hkProcessCollisionOutput& output)
{
	hkGsk::GetClosesetPointInput gcpi;
	gcpi.m_shapeA = static_cast<const hkConvexShape*>(input.m_bodyA->getShape());
	gcpi.m_shapeB = static_cast<const hkConvexShape*>(input.m_bodyB->getShape());
	gcpi.m_aTb = &input.m_aTb;
	gcpi.m_transformA = &input.m_bodyA->getTransform();
	gcpi.m_collisionTolerance = input.m_input->m_tolerance;
	hkVector4 closestPointOnB;
	if (hkGsk::getClosestPoint(gcpi, cache, separatingNormal, closestPointOnB) == HK_FAILURE)
	{
		if (manifold.m_numContactPoints)
		{
			hkGskManifold_cleanup(&manifold, input.m_contactMgr);
		}
		return;
	}
	const int exists = hkGskManifold_doesPointExistAndResort(manifold, cache);
	hkProcessCdPoint* resultPointArray = output.m_firstFreeContactPoint;
	if (manifold.m_numContactPoints > exists)
	{
		hkGskManifoldWork work;
		hkGskManifold_init(manifold, separatingNormal, *input.m_bodyA, *input.m_bodyB, input.m_input->m_tolerance, work);
		hkGskManifold_verifyAndGetPoints(manifold, work, exists, output, input.m_contactMgr);
	}
	hkProcessCdPoint* newPoint = output.m_firstFreeContactPoint;
	newPoint->m_contact.setPosition(closestPointOnB);
	newPoint->m_contact.setSeparatingNormal(separatingNormal);
	if (exists)
	{
		newPoint->m_contactPointId = manifold.m_contactPoints[0].m_id;
		output.m_firstFreeContactPoint += 1;
	}
	else
	{
		const hkCollisionQualityInfo* qi = input.m_input->m_collisionQualityInfo;
		const int dims = static_cast<hkInt8>(cache.m_dimA) + static_cast<hkInt8>(cache.m_dimB);
		const hkReal createDistance = (dims == 4) ? qi->m_create4dContact : qi->m_createContact;
		if (createDistance > separatingNormal(3))
		{
			const hkGskManifoldAddStatus status = hkGskManifold_addPoint(manifold, *input.m_bodyA, *input.m_bodyB, *input.m_input, cache, newPoint, resultPointArray, input.m_contactMgr, HK_GSK_MANIFOLD_NO_ID_FOR_POTENTIALS);
			if (status == HK_GSK_MANIFOLD_POINT_ADDED)
			{
				if (newPoint->m_contactPointId != HK_INVALID_CONTACT_POINT)
				{
					output.m_firstFreeContactPoint += 1;
				}
				else
				{
					if (output.m_potentialContacts && entry)
					{
						if (input.m_contactMgr->reserveContactPoints(1) == HK_SUCCESS)
						{
							hkProcessCollisionOutput::ContactRef* ref = output.m_potentialContacts->m_firstFreePotentialContact++;
							ref->m_contactPoint = newPoint;
							ref->m_agentEntry = entry;
							ref->m_agentData = agentData;
						}
						else
						{
							goto REMOVE_POINT;
						}
					}
					else
					{
						hkContactPointId id;   // assigned, not initialised: the goto above jumps past it
						id = input.m_contactMgr->addContactPoint(*input.m_bodyA, *input.m_bodyB, *input.m_input, newPoint->m_contact);
						newPoint->m_contactPointId = id;
						if (id == HK_INVALID_CONTACT_POINT)
						{
					REMOVE_POINT:
							hkGskManifold_removePoint(&manifold, 0);
							goto REJECTED_POINT;
						}
						else
						{
							manifold.m_contactPoints[0].m_id = id;
						}
					}
					output.m_firstFreeContactPoint += 1;
				}
			}
			else if (status == HK_GSK_MANIFOLD_POINT_REJECTED)
			{
			REJECTED_POINT:
				newPoint = resultPointArray;
			}
			else if (status == HK_GSK_MANIFOLD_TWO_POINT2_REJECTED)
			{
				output.m_firstFreeContactPoint -= 1;
				newPoint = resultPointArray;
			}
			else
			{
				newPoint = resultPointArray + status;
			}
		}
	}
	if (output.m_potentialContacts && newPoint < output.m_firstFreeContactPoint)
	{
		*output.m_potentialContacts->m_firstFreeRepresentativeContact = newPoint;
		output.m_potentialContacts->m_firstFreeRepresentativeContact += 1;
	}
}

#endif
