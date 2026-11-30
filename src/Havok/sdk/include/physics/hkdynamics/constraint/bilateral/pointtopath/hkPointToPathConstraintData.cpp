// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/bilateral/pointtopath/hkpointtopathconstraintdata.h).

#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkdynamics/constraint/bilateral/pointtopath/hkPointToPathConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009284F0 XB1.2.1 ? PC1.2 0x00780830 PC1.1 0x00815060 PC1.0 0x00815000 XB1.0 ?.
void hkPointToPathConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x40;
    info.m_sizeOfJacobians = 0x120;
    info.m_numSolverResults = 7;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928590 XB1.2.1 ? PC1.2 0x00780900 PC1.1 0x00815100 PC1.0 0x008150C0 XB1.0 ?.
hkBool hkPointToPathConstraintData::isValid() const
{
    return m_path && m_angularConstrainedDOF != CONSTRAIN_ORIENTATION_INVALID;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009285E0 XB1.2.1 ? PC1.2 0x00780950 PC1.1 0x00815150 PC1.0 0x00815110 XB1.0 ?.
hkPointToPathConstraintData::hkPointToPathConstraintData()
{
    m_path = HK_NULL;
    m_maxFrictionForce = 0.0f;
    m_angularConstrainedDOF = CONSTRAIN_ORIENTATION_NONE;
    m_transform_OS_KS[0].setIdentity();
    m_transform_OS_KS[1].setIdentity();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928570 XB1.2.1 ? PC1.2 0x007808E0 PC1.1 0x008150E0 PC1.0 0x008150A0 XB1.0 ?.
void hkPointToPathConstraintData::calcPivot(const hkTransform& transformBodyA, hkVector4& pivotOut) const
{
	pivotOut.setTransformedPos(transformBodyA, m_transform_OS_KS[0].getTranslation());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928640 XB1.2.1 0x82859338 PC1.2 0x007809B0 PC1.1 0x008151B0 PC1.0 0x00815170 XB1.0 ?.
void hkPointToPathConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	hkBeginConstraints(in, out, static_cast<hkSolverResults*>(in.m_constraintRuntime), 8);

	hkTransform worldFromPath;
	worldFromPath.setMul(*in.m_transformB, m_transform_OS_KS[1]);
	hkTransform worldFromAttachment;
	worldFromAttachment.setMul(*in.m_transformA, m_transform_OS_KS[0]);

	Runtime* runtime = static_cast<Runtime*>(in.m_constraintRuntime);
	const hkVector4& pivotWorld = worldFromAttachment.getTranslation();
	hkVector4 pathPointWorld;
	hkVector4 tangentWorld;
	{
	hkVector4 pivotPath;
	pivotPath.setTransformedInversePos(worldFromPath, pivotWorld);
	runtime->m_parametricPosition = m_path->getNearestPoint(runtime->m_parametricPosition, pivotPath, pivotPath);

	pathPointWorld.setTransformedPos(worldFromPath, pivotPath);
	hkVector4 tangentPath;
	m_path->getTangent(runtime->m_parametricPosition, tangentPath);
	tangentWorld.setRotatedDir(worldFromPath.getRotation(), tangentPath);
	}

	hkVector4 perpendicular;
	hkVector4Util::calculatePerpendicularVector(tangentWorld, perpendicular);
	perpendicular.normalize3();
	hkVector4 binormal;
	binormal.setCross(tangentWorld, perpendicular);

	const hkReal currentLength = m_path->getLengthFromStart(runtime->m_parametricPosition);
	hkVector4 frictionPivot;
	frictionPivot.setAddMul4(pivotWorld, tangentWorld, -currentLength);

	if (m_maxFrictionForce > 0.0f)
	{
		hk1dLinearFrictionInfo friction;
		friction.m_constrainedDofW = tangentWorld;
		friction.m_pivot = frictionPivot;
		friction.m_maxFrictionForce = m_maxFrictionForce;
		friction.m_lastSolverResults = &runtime->m_solverResults[0];
		hk1dLinearFrictionBuildJacobian(friction, in, out);
	}

	hk1dLinearBilateralConstraintInfo linear;
	linear.m_pivotA = pivotWorld;
	linear.m_pivotB = pathPointWorld;
	linear.m_constrainedDofW = perpendicular;
	hk1dLinearBilateralConstraintBuildJacobian(linear, in, out);
	linear.m_constrainedDofW = binormal;
	hk1dLinearBilateralConstraintBuildJacobian(linear, in, out);

	if (m_angularConstrainedDOF >= CONSTRAIN_ORIENTATION_NONE)
	{
		hk1dAngularBilateralConstraintInfo angular;
		angular.m_zeroErrorAxisAinW = tangentWorld;
		angular.m_perpZeroErrorAxisBinW = worldFromAttachment.getColumn(2);
		angular.m_constrainedDofW = worldFromAttachment.getColumn(1);
		hk1dAngularBilateralConstraintBuildJacobian(angular, in, out);
		angular.m_perpZeroErrorAxisBinW = worldFromAttachment.getColumn(1);
		angular.m_constrainedDofW.setNeg4(worldFromAttachment.getColumn(2));
		hk1dAngularBilateralConstraintBuildJacobian(angular, in, out);

		if (m_angularConstrainedDOF == CONSTRAIN_ORIENTATION_TO_PATH)
		{
			hkVector4 curveBinormalPath;
			m_path->getBinormal(runtime->m_parametricPosition, curveBinormalPath);
			hkVector4 curveBinormalWorld;
			curveBinormalWorld.setRotatedDir(worldFromPath.getRotation(), curveBinormalPath);
			angular.m_zeroErrorAxisAinW = worldFromAttachment.getColumn(2);
			angular.m_perpZeroErrorAxisBinW.setNeg4(curveBinormalWorld);
			angular.m_constrainedDofW = worldFromAttachment.getColumn(0);
			hk1dAngularBilateralConstraintBuildJacobian(angular, in, out);
		}
	}

	if (!m_path->isClosedLoop())
	{
		hk1dLinearLimitInfo limit;
		limit.m_pivotA = pivotWorld;
		limit.m_pivotB = frictionPivot;
		limit.m_min = m_path->getLengthFromStart(m_path->getStart());
		limit.m_max = m_path->getLengthFromStart(m_path->getEnd());
		limit.m_constrainedDofW = tangentWorld;
		hk1dLinearLimitBuildJacobian(limit, in, out);
	}
}

// FUNCTION PC1.2.1 0x00928520 XB1.2.1 ? PC1.2 0x00780890 PC1.1 0x00815090 PC1.0 0x00815050 XB1.0 ?.
inline hkPointToPathConstraintData::hkPointToPathConstraintData(hkFinishLoadedObjectFlag f) : hkConstraintData(f)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092B530 XB1.2.1 ? PC1.2 F0x00780880 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
int hkPointToPathConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_POINTTOPATH;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008B2350 XB1.2.1 ? PC1.2 F0x00780860 PC1.1 F0x00759B40 PC1.0 0x00815030 XB1.0 ?.
void hkPointToPathConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintData::RuntimeInfo& info) const
{
    info.m_numSolverResults = 7;
    info.m_sizeOfExternalRuntime = 0x3c;
}
