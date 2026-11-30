// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkGskBaseAgent.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/gjk/hkGskBaseAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkinternal/collide/gjk/hkGsk.h>
#include <hkinternal/collide/gjk/hkGskCache.h>
#include <hkmath/linear/hkTransform.h>

// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// Name src: TH1 PDB.
// Type location src: inferred.
struct hkExtendedGskOut : public hkGskOut
{
    hkVector4 m_pointBinB;  // +0x30. Name src: inferred
    hkVector4 m_normalInWorld;  // +0x40. Name src: inferred
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093F0E0 XB1.2.1 0x82868D38 PC1.2 0x00797410 PC1.1 0x00832010 PC1.0 0x00831F90 XB1.0 ?.
hkGskBaseAgent::hkGskBaseAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* mgr)
    : hkIterativeLinearCastAgent(mgr)
{
    const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
    const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.getShape());
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    if (shapeB->getType() == HK_SHAPE_TRIANGLE)
    {
        m_cache.initTriangle(shapeA, shapeB, aTb);
    }
    else
    {
        m_cache.init(shapeA, shapeB, aTb);
    }
    m_separatingNormal.setZero4();
    m_separatingNormal(3) = -1.0f;
    m_timeOfSeparatingNormal = -1.0f;
    const float allowedPenetrationA = bodyA.getRootCollidable()->m_allowedPenetrationDepth;
    const float allowedPenetrationB = bodyB.getRootCollidable()->m_allowedPenetrationDepth;
    m_allowedPenetration = allowedPenetrationA < allowedPenetrationB ? allowedPenetrationA : allowedPenetrationB;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093F080 XB1.2.1 ? PC1.2 0x007973B0 PC1.1 0x00831FB0 PC1.0 0x00831F30 XB1.0 ?.
void hkGskBaseAgent::invalidateTim(hkCollisionInput& input)
{
    m_separatingNormal.setZero4();
    m_timeOfSeparatingNormal = -1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093F0A0 XB1.2.1 ? PC1.2 0x007973D0 PC1.1 0x00831FD0 PC1.0 0x00831F50 XB1.0 ?.
void hkGskBaseAgent::warpTime(float oldTime, float newTime, hkCollisionInput& input)
{
    if (m_timeOfSeparatingNormal == oldTime)
    {
        m_timeOfSeparatingNormal = newTime;
    }
    else
    {
        m_timeOfSeparatingNormal = -1.0f;
        m_separatingNormal.setZero4();
    }
}

// Name src: TDU PDB. The GSK plane in A space rotated to world, its distance reduced by both.
// FUNCTION PC1.2.1 0x0093F1C0 XB1.2.1 0x82868E90 PC1.2 0x007974F0 PC1.1 0x008320F0 PC1.0 0x00832070 XB1.0 ?.
// The GSK plane in A space rotated to world, its distance reduced by both
// convex radii.
void HK_CALL hkGskBaseAgent::calcSeparatingNormal(const hkCdBody& bodyA, const hkCdBody& bodyB, hkReal earlyOutTolerance, hkGsk& gsk, hkVector4& separatingNormalOut)
{
	const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
	const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.getShape());
	hkTransform btoa;
	btoa.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
	hkVector4 separatingNormal;
	gsk.getClosestFeature(shapeA, shapeB, btoa, separatingNormal);
	const hkReal distance = separatingNormal(3);
	separatingNormalOut._setRotatedDir(bodyA.getTransform().getRotation(), separatingNormal);
	separatingNormalOut(3) = distance - shapeA->getRadius() - shapeB->getRadius();
}

// Name src: TDU PDB. One GSK query through the agent's cache; a successful query reports the.
// FUNCTION PC1.2.1 0x0093F9C0 XB1.2.1 0x828697F0 PC1.2 0x00797CF0 PC1.1 0x008328F0 PC1.0 0x00832870 XB1.0 ?.
// One GSK query through the agent's cache; a successful query reports the
// point on B with the separating normal.
void hkGskBaseAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN("Gsk", HK_NULL);
	hkTransform btoa;
	btoa.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
	hkVector4 pointOnB;
	hkVector4 separatingNormal;
	hkGsk::GetClosesetPointInput gskInput;
	gskInput.m_shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
	gskInput.m_shapeB = static_cast<const hkConvexShape*>(bodyB.getShape());
	gskInput.m_aTb = &btoa;
	gskInput.m_transformA = &bodyA.getTransform();
	gskInput.m_collisionTolerance = input.m_tolerance;
	if (hkGsk::getClosestPoint(gskInput, m_cache, separatingNormal, pointOnB) == HK_SUCCESS)
	{
		hkCdPoint point(bodyA, bodyB);
		point.m_contact.setPosition(pointOnB);
		point.m_contact.setSeparatingNormal(separatingNormal);
		collector.addCdPoint(point);
	}
	HK_TIMER_END();
}

// Name src: TDU PDB. Agentless GSK query: a fresh cache (triangle-aware for triangle B.
// FUNCTION PC1.2.1 0x0093F250 XB1.2.1 0x82868F38 PC1.2 0x00797580 PC1.1 0x00832180 PC1.0 0x00832100 XB1.0 ?.
// Agentless GSK query: a fresh cache (triangle-aware for triangle B
// shapes), one closest-feature search, and a point on B (shifted by both radii) when closer than the collision tolerance.
void HK_CALL hkGskBaseAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN("Gsk", HK_NULL);
	hkTransform aTb;
	hkGskCache cache;
	hkExtendedGskOut output;
	{
		const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.getShape());
		const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
		aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
		if (shapeB->getType() == HK_SHAPE_TRIANGLE)
		{
			cache.initTriangle(shapeA, shapeB, aTb);
		}
		else
		{
			cache.init(shapeA, shapeB, aTb);
		}
	}
	HK_TIMER_SPLIT_LIST("Gsk");
	const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
	const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.getShape());
	{
		hkGsk gsk;
		gsk.init(shapeA, shapeB, cache);
		hkVector4 feature;
		if (gsk.getClosestFeature(shapeA, shapeB, aTb, feature) == HK_GSK_OK)
		{
			gsk.convertFeatureToClosestDistance(feature, output);
			output.m_normalInWorld.setRotatedDir(bodyA.getTransform().getRotation(), output.m_normalInA);
			const hkReal distance = output.m_distance - shapeA->getRadius() - shapeB->getRadius();
			output.m_distance = distance;
			if (distance < input.m_tolerance)
			{
				output.m_pointAinA.addMul4(-shapeA->getRadius(), output.m_normalInA);
				hkVector4 pointInB = output.m_pointAinA;
				pointInB.addMul4(-distance, output.m_normalInA);
				output.m_pointBinB._setTransformedInversePos(aTb, pointInB);
				hkCdPoint point(bodyA, bodyB);
				point.m_contact.getPosition()._setTransformedPos(bodyB.getTransform(), output.m_pointBinB);
				point.m_contact.setSeparatingNormal(output.m_normalInWorld);
				point.m_contact.setDistance(distance);
				collector.addCdPoint(point);
			}
		}
	}
	HK_TIMER_END();
}

// Name src: TDU PDB. A fresh cache (triangle-aware for a triangle B), one GSK query,.
// FUNCTION PC1.2.1 0x0093F800 XB1.2.1 0x828695D0 PC1.2 0x00797B30 PC1.1 0x00832730 PC1.0 0x008326B0 XB1.0 ?.
// A fresh cache (triangle-aware for a triangle B), one GSK query,
// and a reported pair when the GSK says penetrating or the radius-reduced distance is negative.
void HK_CALL hkGskBaseAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	HK_TIMER_BEGIN("Gsk", HK_NULL);
	const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
	const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.getShape());
	hkTransform btoa;
	btoa.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());

	hkGskCache cache;
	if (shapeB->getType() == HK_SHAPE_TRIANGLE)
	{
		cache.initTriangle(shapeA, shapeB, btoa);
	}
	else
	{
		cache.init(shapeA, shapeB, btoa);
	}

	hkGsk gsk;
	union { hkUint32 m_word; signed char m_dims[4]; } dims;
	dims.m_word = *reinterpret_cast<const hkUint32*>(&cache.m_dimA);
	gsk.m_dimA = dims.m_dims[0];
	gsk.m_dimB = dims.m_dims[1];
	union { hkUint16 m_half; signed char m_dims[2]; } maxDims;
	maxDims.m_half = *reinterpret_cast<const hkUint16*>(&cache.m_maxDimA);
	gsk.m_doNotHandlePenetration = true;
	gsk.m_maxDimA = maxDims.m_dims[0];
	gsk.m_maxDimB = maxDims.m_dims[1];
	gsk.m_featureChange = 0;
	shapeA->convertVertexIdsToVertices(cache.m_vertices, gsk.m_dimA, reinterpret_cast<hkCdVertex*>(gsk.m_verticesA));
	shapeB->convertVertexIdsToVertices(&cache.m_vertices[gsk.m_dimA], gsk.m_dimB, reinterpret_cast<hkCdVertex*>(gsk.m_verticesBinB));

	hkVector4 separatingNormal;
	const hkGskStatus status = gsk.getClosestFeature(shapeA, shapeB, btoa, separatingNormal);
	HK_TIMER_END();
	if (status || separatingNormal(3) - shapeA->getRadius() - shapeB->getRadius() < 0.0f)
	{
		collector.addCdBodyPair(bodyA, bodyB);
	}
}

// Name src: TDU PDB. The cached GSK query of.
// FUNCTION PC1.2.1 0x0093F5E0 XB1.2.1 0x82869308 PC1.2 0x00797910 PC1.1 0x00832510 PC1.0 0x00832490 XB1.0 ?.
// The cached GSK query of
// staticGetPenetrations, which also refreshes the agent's cache and separating normal.
void hkGskBaseAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	HK_TIMER_BEGIN_LIST("Gsk", "tim");
	HK_TIMER_SPLIT_LIST("SepNormal");
	{
		const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
		const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.getShape());
		hkVector4 separatingNormalInA;
		hkGskStatus status;
		hkTransform aTb;
		aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());

		hkGsk gsk;
		gsk.m_doNotHandlePenetration = true;
		gsk.init(shapeA, shapeB, m_cache);
		status = gsk.getClosestFeature(shapeA, shapeB, aTb, separatingNormalInA);
		gsk.exitAndExportCache(m_cache);
		if (!status)
		{
			const hkReal distance = separatingNormalInA(3) - shapeA->getRadius() - shapeB->getRadius();
			m_separatingNormal._setRotatedDir(bodyA.getTransform().getRotation(), separatingNormalInA);
			m_separatingNormal(3) = distance;
			if (distance < 0.0f)
			{
				collector.addCdBodyPair(bodyA, bodyB);
			}
		}
		else
		{
			m_separatingNormal.setZero4();
			collector.addCdBodyPair(bodyA, bodyB);
		}
	}
	HK_TIMER_END_LIST();
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
void hkGskBaseAgent::processCollision(class hkCdBody const &,class hkCdBody const &,struct hkProcessCollisionInput const &,struct hkProcessCollisionOutput &)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008DB500 XB1.2.1 ? PC1.2 F0x007973A0 PC1.1 F0x007C5100 PC1.0 F0x007C5070 XB1.0 ?.
void hkGskBaseAgent::cleanup()
{
    delete this;
}
