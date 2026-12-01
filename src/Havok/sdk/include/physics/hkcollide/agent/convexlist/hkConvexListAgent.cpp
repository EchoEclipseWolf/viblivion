// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexListAgent.obj).
/* Havok 3.1 hkConvexListAgent (hkcollide/agent/deprecated/convexlist/hkConvexListAgent.cpp): the static queries, factories, registration
   and the symmetric wrapper. The queries first test the convex hull of the list (a temporary hkConvexListConvexShape on a wrapped body)
   and only walk the children through the shape-collection agent when the hull is hit. */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkcollide/agent/shapecollection/hkShapeCollectionAgent.h>
#include <hkcollide/agent/convexlist/hkConvexListAgent.h>
#include <hkcollide/agent/convexlist/hkConvexListUtils.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/collector/bodypaircollector/hkFlagCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkClosestCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkcollide/collector/pointcollector/hkSimpleClosestContactCollector.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/ConvexList/hkConvexListShape.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/agent3/machine/1n/hkAgent1nTrack.h>
#include <hkinternal/collide/gjk/gskmanifold/hkGskManifold.h>
#include <hkinternal/collide/gjk/hkGsk.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkTransform.h>



// Name src: TDU PDB the list seen as one convex shape.
// Type location src: inferred.
class hkConvexListConvexShape : public hkConvexShape
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkConvexListConvexShape(hkReal radius) : hkConvexShape(radius) {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkConvexListConvexShape(const hkListShape::ChildInfo* childInfo, int numChildren, hkReal radius) : hkConvexShape(radius), m_childInfo(childInfo), m_numChildren(numChildren) {}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
	virtual hkShapeType getType() const { return HK_SHAPE_CONVEX; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x00948CA0 XB1.2.1 ? PC1.2 F0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
	virtual void getAabb(const hkTransform& localToWorld, hkReal tolerance, hkAabb& out) const {}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x00929920 XB1.2.1 ? PC1.2 F0x00781C90 PC1.1 F0x00816470 PC1.0 0x007F3AD0 XB1.0 ?.
	virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const { return false; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901F30 XB1.2.1 0x82820B80 PC1.2 0x0075A0E0 PC1.1 0x007F3E60 PC1.0 0x007F3D20 XB1.0 ?.
	virtual void getSupportingVertex(const hkVector4& direction, hkCdVertex& supportingVertexOut) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901CF0 XB1.2.1 0x828207A8 PC1.2 0x00759EA0 PC1.1 0x007F3BC0 PC1.0 0x007F3AE0 XB1.0 ?.
	virtual void convertVertexIdsToVertices(const hkUint16* ids, int numIds, hkCdVertex* verticesOut) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
	virtual void getFirstVertex(hkVector4& v) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901D70 XB1.2.1 0x82820838 PC1.2 0x00759F20 PC1.1 0x007F3C40 PC1.0 0x007F3B60 XB1.0 ?.
	virtual void getCollisionSpheresInfo(hkCollisionSpheresInfo& info) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901B20 XB1.2.1 0x82820580 PC1.2 0x00759CD0 PC1.1 0x007F39F0 PC1.0 0x007F3900 XB1.0 ?.
	virtual const hkSphere* getCollisionSpheres(hkSphere* sphereBuffer) const;
	const hkListShape::ChildInfo* m_childInfo;  // +0x10. Name src: inferred
	int m_numChildren;  // +0x14. Name src: inferred
};

// The hull radius is read after the default-radius construction (the store is not dead: the child read may alias it).
// Name src: TDU PDB.
// Type location src: inferred.
class hkConvexListCdBodyWrapper : public hkCdBody
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkConvexListCdBodyWrapper(const hkCdBody& body)
		: hkCdBody(&body), m_hull(hkConvexShapeDefaultRadius)
	{
		const hkConvexListShape* list = static_cast<const hkConvexListShape*>(body.getShape());
		hkReal radius = static_cast<const hkConvexShape*>(list->m_childInfo[0].m_shape)->getRadius();
		m_hull.m_childInfo = list->m_childInfo.begin();
		m_hull.m_numChildren = list->m_childInfo.getSize();
		m_hull.setRadius(radius);
		setShape(&m_hull, body.getShapeKey());
	}
	hkConvexListConvexShape m_hull;  // Name src: inferred
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00901B10 XB1.2.1 ? PC1.2 0x00759CC0 PC1.1 0x007F39E0 PC1.0 0x007F38F0 XB1.0 ?.
void hkConvexListConvexShape::getFirstVertex(hkVector4& v) const
{
	static_cast<const hkConvexShape*>(m_childInfo[0].m_shape)->getFirstVertex(v);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901B20 XB1.2.1 0x82820580 PC1.2 0x00759CD0 PC1.1 0x007F39F0 PC1.0 0x007F3900 XB1.0 ?.
const hkSphere* hkConvexListConvexShape::getCollisionSpheres(hkSphere* sphereBuffer) const
{
	hkSphere* next = sphereBuffer;
	for (int i = 0; i < m_numChildren; ++i)
	{
		const hkConvexShape* child = static_cast<const hkConvexShape*>(m_childInfo[i].m_shape);
		child->getCollisionSpheres(next);
		hkCollisionSpheresInfo info;
		child->getCollisionSpheresInfo(info);
		next += info.m_numSpheres;
	}
	return sphereBuffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901CF0 XB1.2.1 0x828207A8 PC1.2 0x00759EA0 PC1.1 0x007F3BC0 PC1.0 0x007F3AE0 XB1.0 ?.
void hkConvexListConvexShape::convertVertexIdsToVertices(const hkUint16* ids, int numIds, hkCdVertex* verticesOut) const
{
	while (numIds-- > 0)
	{
		const hkUint16 encoded = *ids;
		const unsigned int childIndex = encoded >> 8;
		const hkUint16 childId = encoded & 0xff;
		static_cast<const hkConvexShape*>(m_childInfo[childIndex].m_shape)->convertVertexIdsToVertices(&childId, 1, verticesOut);
		verticesOut->setInt24W(verticesOut->getInt24W() + (childIndex << 8));
		++ids;
		++verticesOut;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901D70 XB1.2.1 0x82820838 PC1.2 0x00759F20 PC1.1 0x007F3C40 PC1.0 0x007F3B60 XB1.0 ?.
void hkConvexListConvexShape::getCollisionSpheresInfo(hkCollisionSpheresInfo& info) const
{
	info.m_numSpheres = 0;
	info.m_useBuffer = true;
	for (int i = 0; i < m_numChildren; ++i)
	{
		hkCollisionSpheresInfo childInfo;
		static_cast<const hkConvexShape*>(m_childInfo[i].m_shape)->getCollisionSpheresInfo(childInfo);
		info.m_numSpheres += childInfo.m_numSpheres;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901F30 XB1.2.1 0x82820B80 PC1.2 0x0075A0E0 PC1.1 0x007F3E60 PC1.0 0x007F3D20 XB1.0 ?.
void hkConvexListConvexShape::getSupportingVertex(const hkVector4& direction, hkCdVertex& supportingVertexOut) const
{
	float best = -3.402823466e+38F;
	int bestChild = 0;
	for (int i = 0; i < m_numChildren; ++i)
	{
		hkCdVertex childVertex;
		static_cast<const hkConvexShape*>(m_childInfo[i].m_shape)->getSupportingVertex(direction, childVertex);
		const hkReal projection = childVertex.dot3(direction);
		if (projection > best)
		{
			best = projection;
			supportingVertexOut.getQuad() = childVertex.getQuad();
			bestChild = i;
		}
	}
	supportingVertexOut.setInt24W(((supportingVertexOut.getInt24W() + (bestChild << 8))));
}

// FUNCTION PC1.2.1 0x00901C90 XB1.2.1 0x828208B8 PC1.2 0x00759E40 PC1.1 0x007F3B60 PC1.0 0x007F3A70 XB1.0 ?.
hkProcessCollisionOutputBackup::hkProcessCollisionOutputBackup(const hkProcessCollisionOutput& output)
{
	m_firstPoint = output.m_firstFreeContactPoint;
	m_toi = output.m_toi;
	m_toiContactPoint = output.m_toiContactPoint;
	m_toiSeperatingVelocity = output.m_toiSeperatingVelocity;
	if (output.m_potentialContacts)
	{
		m_weldingInformation = *output.m_potentialContacts;
	}
}

// Vtable slot 7: the game points at the shared empty three-argument stub, so this 3.1.1 override does nothing.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00948CA0 XB1.2.1 ? PC1.2 F0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void hkConvexListAgent::updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901B80 XB1.2.1 ? PC1.2 0x00759D30 PC1.1 0x007F3A50 PC1.0 0x007F3960 XB1.0 ?.
void hkConvexListAgent::invalidateTim(hkCollisionInput& input)
{
	if (m_inGskMode)
	{
		hkGskBaseAgent::invalidateTim(input);
	}
	else
	{
		hkAgent1nMachine_InvalidateTim(getStream().m_agentTrack, input);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901BB0 XB1.2.1 ? PC1.2 0x00759D60 PC1.1 0x007F3A80 PC1.0 0x007F3990 XB1.0 ?.
void hkConvexListAgent::warpTime(float oldTime, float newTime, hkCollisionInput& input)
{
	if (m_inGskMode)
	{
		hkGskBaseAgent::warpTime(oldTime, newTime, input);
	}
	else
	{
		hkAgent1nMachine_WarpTime(getStream().m_agentTrack, oldTime, newTime, input);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901BE0 XB1.2.1 ? PC1.2 0x00759D90 PC1.1 0x007F3AB0 PC1.0 0x007F39C0 XB1.0 ?.
void hkConvexListAgent::removePoint(hkContactPointId idToRemove)
{
	if (m_inGskMode)
	{
		hkGskfAgent::removePoint(idToRemove);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901C00 XB1.2.1 ? PC1.2 0x00759DB0 PC1.1 0x007F3AD0 PC1.0 0x007F39E0 XB1.0 ?.
void hkConvexListAgent::commitPotential(hkContactPointId newId)
{
	if (m_inGskMode)
	{
		hkGskfAgent::commitPotential(newId);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901C20 XB1.2.1 ? PC1.2 0x00759DD0 PC1.1 0x007F3AF0 PC1.0 0x007F3A00 XB1.0 ?.
void hkConvexListAgent::createZombie(hkContactPointId idTobecomeZombie)
{
	if (m_inGskMode)
	{
		hkGskfAgent::createZombie(idTobecomeZombie);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901C40 XB1.2.1 0x82820730 PC1.2 0x00759DF0 PC1.1 0x007F3B10 PC1.0 0x007F3A20 XB1.0 ?.
void hkConvexListAgent::cleanup()
{
	if (m_inGskMode)
	{
		hkGskManifold_cleanup(&m_manifold, m_contactMgr);
	}
	else
	{
		hkAgent1nMachine_Destroy(getStream().m_agentTrack, m_dispatcher, m_contactMgr);
	}
	delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00902570 XB1.2.1 0x82821398 PC1.2 0x0075A750 PC1.1 0x007F44A0 PC1.0 0x007F4360 XB1.0 ?.
void hkConvexListAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	staticGetPenetrations(bodyA, bodyB, input, collector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009023D0 XB1.2.1 0x82821148 PC1.2 0x0075A5B0 PC1.1 0x007F4300 PC1.0 0x007F41C0 XB1.0 ?.
void hkConvexListAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	staticGetClosestPoints(bodyA, bodyB, input, collector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00902710 XB1.2.1 0x828215F0 PC1.2 0x0075A8F0 PC1.1 0x007F4640 PC1.0 0x007F4500 XB1.0 ?.
void hkConvexListAgent::linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
	staticLinearCast(bodyA, bodyB, input, castCollector, startCollector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901FF0 XB1.2.1 0x82820C48 PC1.2 0x0075A1A0 PC1.1 0x007F3F20 PC1.0 0x007F3DE0 XB1.0 ?.
hkConvexListAgent::hkConvexListAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
	: hkPredGskfAgent(bodyA, hkConvexListCdBodyWrapper(bodyB), mgr)
{
	m_dispatcher = input.m_dispatcher;
	m_inGskMode = true;
	const hkConvexListShape* list = static_cast<const hkConvexListShape*>(bodyB.getShape());
	const hkListShape::ChildInfo* childInfo = list->m_childInfo.begin();
	const hkReal radius = static_cast<const hkConvexShape*>(childInfo[0].m_shape)->getRadius();
	hkConvexListConvexShape hull(childInfo, list->m_childInfo.getSize(), radius);
	const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
	hkTransform t;
	t.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
	m_cache.init(shapeA, &hull, t);
	m_separatingNormal(3) = -1.0f;
	m_timeOfSeparatingNormal = -1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00902100 XB1.2.1 0x82820D68 PC1.2 0x0075A2E0 PC1.1 0x007F4030 PC1.0 0x007F3EF0 XB1.0 ?.
hkCollisionAgent* HK_CALL hkConvexListAgent::createConvexListAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
	if (mgr)
	{
		return new hkConvexListAgent(bodyA, bodyB, input, mgr);
	}
	return new hkGskBaseAgent(bodyA, bodyB, HK_NULL);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00902160 XB1.2.1 0x82820DF8 PC1.2 0x0075A340 PC1.1 0x007F4090 PC1.0 0x007F3F50 XB1.0 ?.
void HK_CALL hkConvexListAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN_LIST("CvxList", "checkHull");
	hkConvexListCdBodyWrapper hullBody(bodyB);
	hkFlagCdBodyPairCollector checker;
	hkGskBaseAgent::staticGetPenetrations(bodyA, hullBody, input, checker);
	if (checker.hasHit())
	{
		HK_TIMER_SPLIT_LIST("children");
		hkSymmetricAgentFlipCollector flip(collector);
		hkShapeCollectionAgent::staticGetClosestPoints(bodyB, bodyA, input, flip);
	}
	else
	{
		hkClosestCdPointCollector closestPoint;
		hkGskBaseAgent::staticGetClosestPoints(bodyA, hullBody, input, closestPoint);
		if (closestPoint.hasHit())
		{
			if (closestPoint.getHitContact().getDistance() > static_cast<const hkConvexListShape*>(bodyB.getShape())->m_minDistanceToUseConvexHullForGetClosestPoints)
			{
				hkCdPoint point(bodyA, bodyB);
				point.m_contact = closestPoint.getHitContact();
				collector.addCdPoint(point);
			}
			else
			{
				HK_TIMER_SPLIT_LIST("children");
				hkSymmetricAgent<hkShapeCollectionAgent>::staticGetClosestPoints(bodyA, bodyB, input, collector);
			}
		}
	}
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009023F0 XB1.2.1 0x82821160 PC1.2 0x0075A5D0 PC1.1 0x007F4320 PC1.0 0x007F41E0 XB1.0 ?.
void HK_CALL hkConvexListAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	HK_TIMER_BEGIN_LIST("CvxList", "checkHull");
	{
		hkConvexListCdBodyWrapper hullBody(bodyB);
		hkFlagCdBodyPairCollector checker;
		hkGskBaseAgent::staticGetPenetrations(bodyA, hullBody, input, checker);
		if (checker.hasHit())
		{
			HK_TIMER_SPLIT_LIST("children");
			hkSymmetricAgentFlipBodyCollector flip(collector);
			hkShapeCollectionAgent::staticGetPenetrations(bodyB, bodyA, input, flip);
		}
	}
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00902590 XB1.2.1 0x828213B0 PC1.2 0x0075A770 PC1.1 0x007F44C0 PC1.0 0x007F4380 XB1.0 ?.
void HK_CALL hkConvexListAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
	HK_TIMER_BEGIN_LIST("CvsListAgent", "checkHull");
	hkConvexListCdBodyWrapper hullBody(bodyB);
	hkSimpleClosestContactCollector checker;
	hkIterativeLinearCastAgent::staticLinearCast(bodyA, hullBody, input, checker, &checker);
	if (checker.hasHit())
	{
		HK_TIMER_SPLIT_LIST("child");
		hkSymmetricAgent<hkShapeCollectionAgent>::staticLinearCast(bodyA, bodyB, input, collector, startCollector);
	}
	HK_TIMER_END_LIST();
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00902740 XB1.2.1 0x82821608 PC1.2 0x0075A920 PC1.1 0x007F4670 PC1.0 0x007F4530 XB1.0 ?.
// FUNCTION PC1.2.1 0x00902780 XB1.2.1 0x82821650 PC1.2 0x0075A960 PC1.1 0x007F46B0 PC1.0 0x007F4570 XB1.0 ?.
// FUNCTION PC1.2.1 0x009027C0 XB1.2.1 0x828216A0 PC1.2 0x0075A9A0 PC1.1 0x007F46F0 PC1.0 0x007F45B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00902800 XB1.2.1 0x828216E8 PC1.2 0x0075A9E0 PC1.1 0x007F4730 PC1.0 0x007F45F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00902840 XB1.2.1 0x82821738 PC1.2 0x0075AA20 PC1.1 0x007F4770 PC1.0 0x007F4630 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00902930 XB1.2.1 0x82821820 PC1.2 0x0075AB10 PC1.1 0x007F4860 PC1.0 0x007F4720 XB1.0 ?.
hkCollisionAgent* HK_CALL hkConvexListAgent::createListConvexAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
	if (mgr)
	{
		return new hkSymmetricAgentLinearCast<hkConvexListAgent>(bodyA, bodyB, input, mgr);
	}
	return new hkGskBaseAgent(bodyA, bodyB, HK_NULL);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009029A0 XB1.2.1 0x828218C8 PC1.2 0x0075AB80 PC1.1 0x007F48D0 PC1.0 0x007F4790 XB1.0 ?.
void HK_CALL hkConvexListAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createListConvexAgent;
		af.m_getPenetrationsFunc = hkSymmetricAgentLinearCast<hkConvexListAgent>::staticGetPenetrations;
		af.m_getClosestPointFunc = hkSymmetricAgentLinearCast<hkConvexListAgent>::staticGetClosestPoints;
		af.m_linearCastFunc = hkSymmetricAgentLinearCast<hkConvexListAgent>::staticLinearCast;
		af.m_isFlipped = true;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_CONVEX_LIST, HK_SHAPE_CONVEX);
	}
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createConvexListAgent;
		af.m_getPenetrationsFunc = staticGetPenetrations;
		af.m_getClosestPointFunc = staticGetClosestPoints;
		af.m_linearCastFunc = staticLinearCast;
		af.m_isFlipped = false;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX_LIST);
	}
}

void HK_CALL hkAgent1nMachine_Process(hkAgent1nTrack& track, const hkAgent3ProcessInput& input, const hkShapeCollection* collection, const unsigned int* keys, int numKeys, hkProcessCollisionOutput& output);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00902A30 XB1.2.1 0x82821A20 PC1.2 0x0075AC10 PC1.1 0x007F4960 PC1.0 0x007F4820 XB1.0 ?.
void hkConvexListAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output)
{
	HK_TIMER_BEGIN_LIST("CvxLst", "Tim");
	const hkConvexListShape* listShape = static_cast<const hkConvexListShape*>(bodyB.getShape());
	hkVector4 relMotion;
	hkSweptTransformUtil::calcTimInfo(*bodyA.getMotionState(), *bodyB.getMotionState(), input.m_stepInfo.m_deltaTime, relMotion);

	hkProcessCollisionOutputBackup backup(output);

	if (m_inGskMode)
	{
		goto gskMode;
	}
streamMode:
	{
		{
			HK_TIMER_SPLIT_LIST("Stream");
			if (m_inStreamModeCounter-- < 0)
			{
				m_inStreamModeCounter = 0x19;
				hkTransform aTb;
				hkConvexListConvexShape hull(0.0f);
				hull.m_childInfo = listShape->m_childInfo.begin();
				hull.m_numChildren = listShape->m_childInfo.getSize();
				aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
				hkGsk::GetClosesetPointInput hullInput;
				hullInput.m_shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
				hullInput.m_shapeB = &hull;
				hullInput.m_aTb = &aTb;
				hullInput.m_transformA = &bodyA.getTransform();
				hullInput.m_collisionTolerance = input.m_tolerance;
				hkVector4 pointOnB;
				if (hkGsk::getClosestPoint(hullInput, m_cache, m_separatingNormal, pointOnB) != HK_SUCCESS)
				{
					/* the hull is penetrated: back to GSK mode */
					hkAgent1nMachine_Destroy(getStream().m_agentTrack, m_dispatcher, m_contactMgr);
					/* the manifold header (three counts and the pad byte) is cleared as one dword */
					m_manifold.init();
					m_inGskMode = true;
					backup.rollbackOutput(output);
					goto gskMode;
				}
				getStream().m_inStreamModeTimDist = -m_separatingNormal(3);
			}
			getStream().m_inStreamModeTimDist -= relMotion.length3();

			hkAgent3ProcessInput agentInput;
			agentInput.m_contactMgr = m_contactMgr;
			agentInput.m_bodyA = &bodyA;
			agentInput.m_bodyB = &bodyB;
			agentInput.m_linearTimInfo = relMotion;
			agentInput.m_input = &input;
			agentInput.m_aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());

			const int numChildren = listShape->m_childInfo.getSize();
			hkUint32* keys = static_cast<hkUint32*>(hkThreadMemory::getInstance().allocateStack((numChildren + 1) * sizeof(hkUint32)));
			for (int i = 0; i < numChildren; i++)
			{
				keys[i] = i;
			}
			keys[numChildren] = 0xffffffff;
			hkAgent1nMachine_Process(getStream().m_agentTrack, agentInput, listShape, keys, numChildren, output);
			hkThreadMemory::getInstance().deallocateStack(keys);
			goto END;
		}
	}
gskMode:
	{
		/* GSK mode: the separating distance only decays by the relative motion while the hull stays far away */
		if (m_separatingNormal(3) > input.m_tolerance)
		{
			m_separatingNormal(3) -= relMotion.dot4xyz1(m_separatingNormal);
			if (m_separatingNormal(3) > input.m_tolerance)
			{
				if (m_manifold.m_numContactPoints)
				{
					hkGskManifold_cleanup(&m_manifold, m_contactMgr);
				}
				goto END;
			}
		}
		HK_TIMER_SPLIT_LIST("Gsk");
		{
		hkConvexListCdBodyWrapper hullBody(bodyB);
		hkPredGskfAgent::processCollision(bodyA, hullBody, input, output);
		/* stay in GSK mode while the time of impact is unchanged and every manifold point sits on one child */
		if (output.m_toi == backup.m_toi)
		{
			if (!m_manifold.m_numContactPoints)
			{
				goto END;
			}
			const hkGskManifold::ContactPoint& first = m_manifold.m_contactPoints[0];
			const int firstBVertex = first.m_dimA;
			const unsigned int child = m_manifold.getVertexId(first, firstBVertex) & 0xff00;
			for (int k = firstBVertex + 1; k < firstBVertex + first.m_dimB; k++)
			{
				if (child != (m_manifold.getVertexId(first, k) & 0xff00))
				{
					goto leaveGsk;
				}
			}
			goto END;
		}
	leaveGsk:
		/* leave GSK mode and run the stream path in this call */
		hkGskManifold_cleanup(&m_manifold, m_contactMgr);
		m_inGskMode = false;
		new (&getStream().m_agentTrack) hkInplaceArray<hkAgent1nSector*, 1>();
		hkAgent1nMachine_Create(getStream().m_agentTrack);
		m_inStreamModeCounter = 0x19;
		getStream().m_inStreamModeTimDist = 0.0f;
		backup.rollbackOutput(output);
		goto streamMode;
		}
	}
END:
	HK_TIMER_END_LIST();
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00903120 XB1.2.1 0x828220A0 PC1.2 F0x0075AC10 PC1.1 0x007F5050 PC1.0 0x007F4F10 XB1.0 ?.
template class hkSymmetricAgentLinearCast<hkConvexListAgent>;

