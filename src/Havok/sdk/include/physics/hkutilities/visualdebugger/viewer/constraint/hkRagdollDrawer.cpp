// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkRagdollDrawer.obj).

#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkinternal/dynamics/constraint/bilateral/ragdoll/hkRagdollConstraintData.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkRagdollDrawer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/type/hkColor.h>

// FUNCTION PC1.2.1 0x0091E0B0 XB1.2.1 0x82844F58 PC1.2 0x007763E0 PC1.1 0x0080FDF0 PC1.0 0x0080FCC0 XB1.0 ?.
hkRagdollDrawer::hkRagdollDrawer()
{
}

// FUNCTION PC1.2.1 0x0091E0F0 XB1.2.1 ? PC1.2 0x00776420 PC1.1 0x0080FE30 PC1.0 0x0080FD00 XB1.0 ?.
hkRagdollDrawer::~hkRagdollDrawer()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094E0A0 XB1.2.1 0x8287B6B8 PC1.2 0x007A6440 PC1.1 0x008410C0 PC1.0 0x00840FA0 XB1.0 ?.
void hkRagdollDrawer::drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag)
{
	hkRagdollConstraintData* ragdoll = static_cast<hkRagdollConstraintData*>(constraint->getData());

	m_primitiveDrawer.setDisplayHandler(displayHandler);

	{
		hkTransform refLocalToWorld;
		hkTransform attLocalToWorld;
		updateCommonParameters(constraint, refLocalToWorld, attLocalToWorld);
		m_bodyBWPivot.setTransformedPos(refLocalToWorld, ragdoll->m_basisB.m_pivot);
		m_bodyAWPivot.setTransformedPos(attLocalToWorld, ragdoll->m_basisA.m_pivot);
	}

	drawPivots(tag);

	hkVector4 refTwistAxisWorld;
	refTwistAxisWorld.setRotatedDir(m_RB, ragdoll->m_basisB.m_twistAxis);

	hkVector4 refCrossedWorld;
	refCrossedWorld.setCross(ragdoll->m_basisB.m_twistAxis, ragdoll->m_basisB.m_planeAxis);
	refCrossedWorld.normalize3();
	refCrossedWorld.setRotatedDir(m_RB, refCrossedWorld);

	hkVector4 refPlaneNormalWorld;
	refPlaneNormalWorld.setRotatedDir(m_RB, ragdoll->m_basisB.m_planeAxis);

	hkVector4 cross;
	cross.setCross(ragdoll->m_basisA.m_planeAxis, ragdoll->m_basisA.m_twistAxis);
	cross.normalize3();
	hkVector4 attCrossedWorld;
	attCrossedWorld.setRotatedDir(m_RA, cross);

	hkVector4 attTwistAxisWorld;
	attTwistAxisWorld.setRotatedDir(m_RA, ragdoll->m_basisA.m_twistAxis);

	m_primitiveDrawer.displayArrow(m_bodyBWPivot, refTwistAxisWorld, refCrossedWorld, hkColor::GREEN, m_arrowSize, tag);
	m_primitiveDrawer.displayArrow(m_bodyAWPivot, attTwistAxisWorld, attCrossedWorld, hkColor::rgbFromChars(255, 255, 0, 255), m_arrowSize, tag);

	hkReal coneHeight = 0.5f;
	m_twistCone.setParameters(ragdoll->m_coneMinAngle, coneHeight, 24, refTwistAxisWorld, m_bodyBWPivot);

	hkVector4 ext; ext.setAll(coneHeight * 0.5f);
	m_plane.setParameters(refPlaneNormalWorld, refCrossedWorld, m_bodyBWPivot, ext);

	{
		hkReal planeMaxLimit = ragdoll->m_planeMaxAngle;
		hkReal planeMinLimit = ragdoll->m_planeMinAngle;
		m_planeCone1.setParameters((1.57079637f - hkMath::fabs(planeMaxLimit)), coneHeight, 24, refPlaneNormalWorld, m_bodyBWPivot);
		refPlaneNormalWorld.setNeg4(refPlaneNormalWorld);
		m_planeCone2.setParameters((1.57079637f - hkMath::fabs(planeMinLimit)), coneHeight, 24, refPlaneNormalWorld, m_bodyBWPivot);
	}

	{
		hkArray<hkDisplayGeometry*> twist;
		hkArray<hkDisplayGeometry*> planeCones;
		hkArray<hkDisplayGeometry*> plane;
		twist.setSize(1);
		plane.setSize(1);
		planeCones.setSize(2);
		twist[0] = &m_twistCone;
		planeCones[0] = &m_planeCone1;
		planeCones[1] = &m_planeCone2;
		plane[0] = &m_plane;
		displayHandler->displayGeometry(twist, hkColor::YELLOW, tag);
		displayHandler->displayGeometry(planeCones, hkColor::RED, tag);
		displayHandler->displayGeometry(plane, hkColor::rgbFromChars(255, 0, 255, 255), tag);
	}
}
