// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBvTreeAgent.obj).
#include <hkbase/htl/hkArray.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkCollisionQualityInfo.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>

extern const hkReal hkRealHalf;

// The aabb of A in B space expanded by the tolerance (and, with continuous physics, by the swept motion); the tree is
// re-queried only when that aabb escaped the cached one, which is then enlarged (-2 * positive motion, 40% of the
// extent). HK_SUCCESS = re-queried. 3.1 adds B's rotational motion into a copy of the linearTimInfo.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkResult HK_CALL hkBvTreeAgent::calcAabbAndQueryTree(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkTransform& bTa, const hkVector4& linearTimInfo, const hkProcessCollisionInput& input, hkAabb* cachedAabb, hkArray<unsigned int>& hitListOut)
{
	hkAabb aabb;
	hkVector4 extent;
	hkVector4 timInfo;
	const hkMotionState& motionA = *bodyA.getMotionState();
	const hkMotionState& motionB = *bodyB.getMotionState();
	timInfo = linearTimInfo;
	if (input.m_collisionQualityInfo->m_useContinuousPhysics)
	{
		const hkReal angularExpansionB = motionB.m_objectRadius * motionB.m_deltaAngle(3) * motionB.m_deltaAngle(3);
		const hkReal angularExpansion = input.m_tolerance * 0.5f + (motionA.m_objectRadius * (motionA.m_deltaAngle(3) + motionB.m_deltaAngle(3)) + angularExpansionB);
		bodyA.getShape()->getAabb(bTa, angularExpansion, aabb);

		hkVector4 centerRadius;
		centerRadius.setAll(input.m_tolerance * 0.5f + motionA.m_objectRadius + angularExpansionB);
		hkVector4 centerInB;
		centerInB._setTransformedInversePos(bodyB.getMotionState()->getTransform(), motionA.getSweptTransform().m_centerOfMass1);
		hkVector4 low; low.setSub4(centerInB, centerRadius);
		hkVector4 high; high.setAdd4(centerInB, centerRadius);
		aabb.m_min.setMax4(aabb.m_min, low);
		aabb.m_max.setMin4(aabb.m_max, high);
		extent.setSub4(aabb.m_max, aabb.m_min);

		if (motionB.m_deltaAngle(3) > 0.0f)
		{
			hkVector4 arm; arm.setSub4(centerInB, motionB.getSweptTransform().m_centerOfMassLocal);
			const hkReal fractionB = input.m_stepInfo.m_deltaTime * motionB.getSweptTransform().m_centerOfMass1(3);
			hkVector4 rotational; rotational.setCross(arm, motionB.m_deltaAngle);
			hkVector4 scaled; scaled.setMul4(fractionB, rotational);
			timInfo.add4(scaled);
		}
		hkVector4 zero; zero.setZero4();
		hkVector4 minTim; minTim.setMin4(zero, timInfo);
		hkVector4 maxTim; maxTim.setMax4(zero, timInfo);
		aabb.m_min.add4(minTim);
		aabb.m_max.add4(maxTim);
	}
	else
	{
		bodyA.getShape()->getAabb(bTa, input.m_tolerance * 0.5f, aabb);
		extent.setSub4(aabb.m_max, aabb.m_min);
	}
	if (cachedAabb)
	{
		if (cachedAabb->contains(aabb))
			return HK_FAILURE;
		hkVector4 zero; zero.setZero4();
		hkVector4 halfTolerance; halfTolerance.setAll(input.m_tolerance * 0.5f);
		aabb.m_min.sub4(halfTolerance);
		aabb.m_max.add4(halfTolerance);
		const hkReal negativeTwo = -2.0f;
		hkVector4 negativeTim; negativeTim.setMin4(zero, timInfo);
		hkVector4 positiveTim; positiveTim.setMax4(zero, timInfo);
		hkVector4 a; a.setMul4(negativeTwo, positiveTim);
		const hkReal fortyPercent = 0.4f;
		hkVector4 d; d.setMul4(fortyPercent, extent);
		hkVector4 b; b.setNeg4(d);
		hkVector4 c; c.setMul4(negativeTwo, negativeTim);
		hkVector4 lowerOffset; lowerOffset.setMax4(a, b);
		aabb.m_min.add4(lowerOffset);
		hkVector4 upperOffset; upperOffset.setMin4(c, d);
		aabb.m_max.add4(upperOffset);
		*cachedAabb = aabb;
	}
	const hkBvTreeShape& tree = *static_cast<const hkBvTreeShape*>(bodyB.getShape());
	tree.queryAabb(aabb, hitListOut);
	return HK_SUCCESS;
}
