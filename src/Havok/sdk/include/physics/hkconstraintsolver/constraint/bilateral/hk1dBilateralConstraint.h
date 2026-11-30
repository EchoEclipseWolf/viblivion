// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h).
// Constraint atoms' solver setup.
#ifndef HK_CONSTRAINTSOLVER_1D_BILATERAL_CONSTRAINT_H
#define HK_CONSTRAINTSOLVER_1D_BILATERAL_CONSTRAINT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkConstraintQueryIn;
class hkConstraintQueryOut;

// Type location src: inferred.
struct hk1dLinearBilateralConstraintInfo
{
	hkVector4 m_pivotA;  // Name src: inferred
	hkVector4 m_pivotB;  // Name src: inferred
	hkVector4 m_constrainedDofW;  // Name src: inferred
};

// Type location src: inferred.
struct hk1dLinearLimitInfo
{
	hkVector4 m_pivotA;  // Name src: inferred
	hkVector4 m_pivotB;  // Name src: inferred
	hkVector4 m_constrainedDofW;  // Name src: inferred
	hkReal m_min;  // Name src: inferred
	hkReal m_max;  // Name src: inferred
};

// Type location src: inferred.
struct hk1dAngularBilateralConstraintInfo
{
	hkVector4 m_zeroErrorAxisAinW;  // Name src: inferred
	hkVector4 m_constrainedDofW;  // Name src: inferred
	hkVector4 m_perpZeroErrorAxisBinW;  // Name src: inferred
};

// Type location src: inferred.
struct hk1dAngularLimitInfo
{
	hkVector4 m_constrainedDofW;  // Name src: inferred
	hkReal m_min;  // Name src: inferred
	hkReal m_max;  // Name src: inferred
	hkReal m_computedAngle;  // Name src: inferred
	hkReal m_tau;  // Name src: inferred
};

// Motor commit input. Name src: TDU PDB.
class hkSolverResults;
// Type location src: inferred.
class hk1dConstraintMotorInfo
{
public:
	// Type location src: inferred.
	enum OnForceExceedMotorType { ON_FORCE_EXCEED_SCALE_POSITION = 1 };
	hkReal m_targetPosition;  // Name src: OR PDB
	hkReal m_targetVelocity;  // Name src: OR PDB
	hkReal m_maxPosForce;  // Name src: OR PDB
	hkReal m_maxNegForce;  // Name src: OR PDB
	hkReal m_tau;  // Name src: OR PDB
	hkReal m_damping;  // Name src: OR PDB
	hkUint32 m_onForceExceedFlags;  // Name src: OR PDB
};

// Friction input ( ; members follow the call sites). Name src: TDU PDB.
// Type location src: inferred.
struct hk1dAngularFrictionInfo
{
	const hkVector4* m_constrainedDofW;  // +0x0. Name src: inferred
	const hkSolverResults* m_lastSolverResults;  // +0x4. Name src: inferred
	hkReal m_maxFrictionTorque;  // +0x8. Name src: inferred
	int m_numFriction;  // +0xC. Name src: inferred
};

// Linear friction input ( ; members follow hkGenericConstraintData::setLinearFrictionW). Name src: TDU PDB.
// Type location src: inferred.
struct hk1dLinearFrictionInfo
{
	hkVector4 m_pivot;  // +0x0. Name src: inferred
	hkVector4 m_constrainedDofW;  // +0x10. Name src: inferred
	hkReal m_maxFrictionForce;  // +0x20. Name src: inferred
	const hkSolverResults* m_lastSolverResults;  // +0x24. Name src: inferred
};

// Motor begin output ( ; the virtual mass is the reciprocal written to the jacobian). Name src: TDU PDB.
// Type location src: inferred.
class hk1dBilateralConstraintStatus
{
public:
	hkReal m_virtualMass;  // Name src: OR PDB
};
class hk2AngJacobian;
class hk1Lin2AngJacobian;
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1070 XB1.2.1 0x8280A400 PC1.2 0x007492A0 PC1.1 0x007D7AC0 PC1.0 0x007D7A70 XB1.0 ?.
extern "C" void HK_CALL hk1dAngularBuildConstraintMatrixBlock(const hkVector4& direction, const hkConstraintQueryIn& in, hk2AngJacobian& jac, hk1dBilateralConstraintStatus& status);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1190 XB1.2.1 ? PC1.2 0x007493C0 PC1.1 0x007D7BE0 PC1.0 0x007D7B90 XB1.0 ?.
extern "C" void HK_CALL hk1dLinearBuildConstraintMatrixBlock(const hkVector4& direction, const hkVector4& pivot, const hkConstraintQueryIn& in, hk1Lin2AngJacobian& jac, hk1dBilateralConstraintStatus& status);

extern "C" void HK_CALL hk1dAngularFrictionBuildJacobian(const hk1dAngularFrictionInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F15F0 XB1.2.1 0x8280A7E0 PC1.2 0x00749820 PC1.1 0x007D8040 PC1.0 0x007D7FF0 XB1.0 ?.
extern "C" void HK_CALL hk1dLinearFrictionBuildJacobian(const hk1dLinearFrictionInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);

// Schema bracket helpers ( ; x86 3.1 signatures from the call sites).
class hkSolverResults;
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0F70 XB1.2.1 ? PC1.2 0x007491A0 PC1.1 0x007D79C0 PC1.0 0x007D7970 XB1.0 ?.
void HK_CALL hkBeginConstraints(const hkConstraintQueryIn& in, hkConstraintQueryOut& out, hkSolverResults* sr, int solverResultStriding);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0F20 XB1.2.1 0x8280A6D0 PC1.2 0x00749150 PC1.1 0x007D7970 PC1.0 0x007D7920 XB1.0 ?.
void HK_CALL hkSetTauAndDamping(hkReal tau, hkReal damping, hkConstraintQueryOut& out);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0F50 XB1.2.1 ? PC1.2 0x00749180 PC1.1 0x007D79A0 PC1.0 0x007D7950 XB1.0 ?.
void HK_CALL hkRestoreTauAndDamping(hkConstraintQueryOut& out);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1CC0 XB1.2.1 0x8280AE68 PC1.2 0x00749EF0 PC1.1 0x007D8710 PC1.0 0x007D86C0 XB1.0 ?.
void HK_CALL hkBallSocketConstraintBuildJacobian(const hkVector4& pivotAws, const hkVector4& pivotBws, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1790 XB1.2.1 0x8280A998 PC1.2 0x007499C0 PC1.1 0x007D81E0 PC1.0 0x007D8190 XB1.0 ?.
void HK_CALL hk1dLinearBilateralConstraintBuildJacobian(const hk1dLinearBilateralConstraintInfo&, const hkConstraintQueryIn&, hkConstraintQueryOut&);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1970 XB1.2.1 0x8280AB30 PC1.2 0x00749BA0 PC1.1 0x007D83C0 PC1.0 0x007D8370 XB1.0 ?.
void HK_CALL hk1dLinearLimitBuildJacobian(const hk1dLinearLimitInfo&, const hkConstraintQueryIn&, hkConstraintQueryOut&);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1310 XB1.2.1 0x8280B0F8 PC1.2 0x00749540 PC1.1 0x007D7D60 PC1.0 0x007D7D10 XB1.0 ?.
void HK_CALL hk1dAngularBilateralConstraintBuildJacobian(const hk1dAngularBilateralConstraintInfo&, const hkConstraintQueryIn&, hkConstraintQueryOut&);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1B60 XB1.2.1 0x8280ACE8 PC1.2 0x00749D90 PC1.1 0x007D85B0 PC1.0 0x007D8560 XB1.0 ?.
void HK_CALL hk1dAngularLimitBuildJacobian(const hk1dAngularLimitInfo&, const hkConstraintQueryIn&, hkConstraintQueryOut&);

#endif
