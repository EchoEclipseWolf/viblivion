// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/constraintkit/hkgenericconstraintdata.h).

#include <string.h>
#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryOut.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>
#include <hkconstraintsolver/jacobian/hkJacobianElement.h>
#include <hkdynamics/constraint/constraintkit/hkConstraintModifier.h>
#include <hkdynamics/constraint/constraintkit/hkGenericConstraintData.h>
#include <hkdynamics/constraint/constraintkit/hkGenericConstraintParameters.h>
#include <hkdynamics/constraint/constraintkit/hkGenericConstraintScheme.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/motor/hkConstraintMotor.h>
#include <hkdynamics/constraint/util/hkInternalConstraintUtils.h>
#include <hkserialize/copier/hkObjectCopier.h>

// GLOBAL PC1.2.1 0x00B2FF9C XB1.2.1 ? PC1.2 0x00B25DAC PC1.1 0x00AE6EC8 PC1.0 0x00AD18B8 XB1.0 ? hkGenericConstraintData_s_axes. Name src: inferred
int hkGenericConstraintData_s_axes[4] = { 1, 2, 0, 1 };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00911FD0 XB1.2.1 ? PC1.2 0x0076A2A0 PC1.1 0x00803EC0 PC1.0 0x00803D80 XB1.0 ?.
void hkGenericConstraintData::getConstraintInfo(hkConstraintInfo& infoOut) const
{
    infoOut.m_maxSizeOfJacobians = 0;
    infoOut.m_sizeOfJacobians = 0;
    infoOut.m_sizeOfSchemas = 0;
    infoOut.m_numSolverResults = 0;
    infoOut = m_scheme.m_info;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00912000 XB1.2.1 ? PC1.2 0x0076A2D0 PC1.1 0x00803EF0 PC1.0 0x00803DB0 XB1.0 ?.
void hkGenericConstraintData::getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo& info) const
{
    const int n = m_scheme.m_info.m_numSolverResults;
    info.m_numSolverResults = n;
    info.m_sizeOfExternalRuntime = n * 8;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00912030 XB1.2.1 0x82836430 PC1.2 0x0076A310 PC1.1 0x00803F20 PC1.0 0x00803DF0 XB1.0 ?.
void hkGenericConstraintData::constrainAllLinearW(int*& commands, hkVector4*& runtime,
    const hkGenericConstraintDataScheme& scheme, hkGenericConstraintDataParameters& parameters,
    const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    hk1dLinearBilateralConstraintInfo info;
    info.m_pivotA.getQuad() = parameters.m_pivotAw.getQuad();
    info.m_pivotB.getQuad() = parameters.m_pivotBw.getQuad();
    info.m_constrainedDofW.getQuad() = _mm_setzero_ps();
    ((float*)&info.m_constrainedDofW)[0] = 1.0f;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    ((float*)&info.m_constrainedDofW)[0] = 0.0f;
    ((float*)&info.m_constrainedDofW)[1] = 1.0f;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    ((float*)&info.m_constrainedDofW)[1] = 0.0f;
    ((float*)&info.m_constrainedDofW)[2] = 1.0f;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    parameters.m_currentResult += 3;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009120D0 XB1.2.1 0x828364F0 PC1.2 0x0076A3B0 PC1.1 0x00803FC0 PC1.0 0x00803E90 XB1.0 ?.
void hkGenericConstraintData::constrainLinearW(int*& commands, hkVector4*& runtime,
    const hkGenericConstraintDataScheme& scheme, hkGenericConstraintDataParameters& parameters,
    const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    commands++;
    int dof = *commands;
    hk1dLinearBilateralConstraintInfo info;
    info.m_constrainedDofW.getQuad() = (&parameters.m_pivotAw)[dof + 2].getQuad();
    info.m_pivotA.getQuad() = parameters.m_pivotAw.getQuad();
    info.m_pivotB.getQuad() = parameters.m_pivotBw.getQuad();
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    parameters.m_currentResult++;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00912280 XB1.2.1 0x82836660 PC1.2 0x0076A560 PC1.1 0x00804170 PC1.0 0x00804040 XB1.0 ?.
void hkGenericConstraintData::constrainAllAngularW(int*& commands, hkVector4*& runtime,
    const hkGenericConstraintDataScheme& scheme, hkGenericConstraintDataParameters& parameters,
    const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    /* Target semantics: every info is (Aw axis i, Aw axis j, Bw axis k) with
       (0,2,1), (1,0,2), (2,1,0); the second info is reused for the third
       Jacobian and the stores are issued v0, v2, v1 (v2, v1, v0 for the reuse). */
    hk1dAngularBilateralConstraintInfo a;
    a.m_zeroErrorAxisAinW.getQuad() = parameters.m_angularBasisAw.getColumn(0).getQuad();
    a.m_perpZeroErrorAxisBinW.getQuad() = parameters.m_angularBasisBw.getColumn(1).getQuad();
    a.m_constrainedDofW.getQuad() = parameters.m_angularBasisAw.getColumn(2).getQuad();
    hk1dAngularBilateralConstraintBuildJacobian(a, in, out);
    hk1dAngularBilateralConstraintInfo b;
    b.m_zeroErrorAxisAinW.getQuad() = parameters.m_angularBasisAw.getColumn(1).getQuad();
    b.m_perpZeroErrorAxisBinW.getQuad() = parameters.m_angularBasisBw.getColumn(2).getQuad();
    b.m_constrainedDofW.getQuad() = a.m_zeroErrorAxisAinW.getQuad();
    hk1dAngularBilateralConstraintBuildJacobian(b, in, out);
    b.m_perpZeroErrorAxisBinW.getQuad() = parameters.m_angularBasisBw.getColumn(0).getQuad();
    b.m_constrainedDofW.getQuad() = b.m_zeroErrorAxisAinW.getQuad();
    b.m_zeroErrorAxisAinW.getQuad() = a.m_constrainedDofW.getQuad();
    hk1dAngularBilateralConstraintBuildJacobian(b, in, out);
    parameters.m_currentResult += 3;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00912340 XB1.2.1 0x82836750 PC1.2 0x0076A620 PC1.1 0x00804230 PC1.0 0x00804100 XB1.0 ?.
void hkGenericConstraintData::setLinearLimitW(int*& commands, hkVector4*& runtime,
    const hkGenericConstraintDataScheme& scheme, hkGenericConstraintDataParameters& parameters,
    const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    commands++;
    int dof = *commands;
    hk1dLinearLimitInfo info;
    info.m_constrainedDofW.getQuad() = (&parameters.m_pivotAw)[dof + 2].getQuad();
    info.m_pivotA.getQuad() = parameters.m_pivotAw.getQuad();
    info.m_pivotB.getQuad() = parameters.m_pivotBw.getQuad();
    const float* limits = (const float*)runtime;
    runtime++;
    info.m_min = limits[0];
    info.m_max = limits[1];
    hk1dLinearLimitBuildJacobian(info, in, out);
    parameters.m_currentResult++;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009121D0 XB1.2.1 0x82836578 PC1.2 0x0076A4B0 PC1.1 0x008040C0 PC1.0 0x00803F90 XB1.0 ?.
void hkGenericConstraintData::constrainToAngularW(int*& commands, hkVector4*& runtime,
    const hkGenericConstraintDataScheme& scheme, hkGenericConstraintDataParameters& parameters,
    const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    commands++;
    int idx = *commands;
    int a = hkGenericConstraintData_s_axes[idx];
    int b = hkGenericConstraintData_s_axes[idx + 1];
    hk1dAngularBilateralConstraintInfo info;
    info.m_constrainedDofW.getQuad() = (&parameters.m_pivotAw)[a + 5].getQuad();
    info.m_zeroErrorAxisAinW.getQuad() = (&parameters.m_pivotAw)[b + 5].getQuad();
    info.m_perpZeroErrorAxisBinW.getQuad() = (&parameters.m_pivotAw)[idx + 8].getQuad();
    hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
    hkVector4 t; t.setNeg4(info.m_constrainedDofW);
    info.m_constrainedDofW = info.m_zeroErrorAxisAinW;
    info.m_zeroErrorAxisAinW = t;
    hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
    parameters.m_currentResult += 2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009124B0 XB1.2.1 0x82836958 PC1.2 0x0076A790 PC1.1 0x008043A0 PC1.0 0x00804270 XB1.0 ?.
void hkGenericConstraintData::setTwistLimitW(int*& commands, hkVector4*& runtime, const hkGenericConstraintDataScheme& scheme,
    hkGenericConstraintDataParameters& parameters, const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    commands++;
    int a = *commands;
    commands++;
    int b = *commands;

    hk1dAngularLimitInfo info;
    hkInternalConstraintUtils::calcRelativeAngle((&parameters.m_pivotAw)[a + 5], (&parameters.m_pivotAw)[a + 8],
        (&parameters.m_pivotAw)[b + 5], (&parameters.m_pivotAw)[b + 8], info.m_constrainedDofW, info.m_computedAngle);

    const float* limits = (const float*)runtime;
    runtime++;
    info.m_min = limits[0];
    info.m_max = limits[1];
    hk1dAngularLimitBuildJacobian(info, in, out);
    parameters.m_currentResult++;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913180 XB1.2.1 0x82837528 PC1.2 0x0076B460 PC1.1 0x00805070 PC1.0 0x00804F40 XB1.0 ?.
hkGenericConstraintData::hkGenericConstraintData()
{
    m_scheme.m_info.clear();
    m_scheme.m_info.addHeader();
}

// FUNCTION PC1.2.1 0x009131D0 XB1.2.1 0x82837598 PC1.2 0x0076B4B0 PC1.1 0x008050C0 PC1.0 0x00804F90 XB1.0 ?.
hkGenericConstraintData::~hkGenericConstraintData()
{
    for (int i = 0; i < m_scheme.m_motors.m_size; i++)
    {
        m_scheme.m_motors.m_data[i]->removeReference();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913220 XB1.2.1 0x82837638 PC1.2 0x0076B500 PC1.1 0x00805110 PC1.0 0x00804FE0 XB1.0 ?.
void hkGenericConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hkBeginConstraints(in, out, (hkSolverResults*)in.m_constraintRuntime, 8);
    hatchScheme(&m_scheme, in, out);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00950C10 XB1.2.1 ? PC1.2 0x0076A300 PC1.1 F0x008427D0 PC1.0 F0x00803DE0 XB1.0 ?.
/* CONSTRAINT_TYPE_GENERIC */
int hkGenericConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_GENERIC;
}

// FUNCTION PC1.2.1 0x00913250 XB1.2.1 0x82837680 PC1.2 0x0076B530 PC1.1 0x00805140 PC1.0 0x00805010 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00912690 XB1.2.1 0x82836D40 PC1.2 0x0076A970 PC1.1 0x00804580 PC1.0 0x00804450 XB1.0 ?.
void hkGenericConstraintData::setAngularFrictionW(int*& commands, hkVector4*& runtime, hkGenericConstraintDataScheme& scheme,
    hkGenericConstraintDataParameters& parameters, const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    const hkSolverResults* results = static_cast<const hkSolverResults*>(in.m_constraintRuntime);
    hk1dAngularFrictionInfo info;
    commands++;
    info.m_constrainedDofW = &parameters.m_angularBasisAw.getColumn(*commands);
    const float* friction = (const float*)runtime;
    runtime++;
    info.m_maxFrictionTorque = friction[0];
    info.m_numFriction = 1;
    info.m_lastSolverResults = results + parameters.m_currentResult;
    hk1dAngularFrictionBuildJacobian(info, in, out);
    parameters.m_currentResult++;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00912710 XB1.2.1 0x82836DE0 PC1.2 0x0076A9F0 PC1.1 0x00804600 PC1.0 0x008044D0 XB1.0 ?.
void hkGenericConstraintData::setLinearFrictionW(int*& commands, hkVector4*& runtime, hkGenericConstraintDataScheme& scheme,
    hkGenericConstraintDataParameters& parameters, const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    const hkSolverResults* results = static_cast<const hkSolverResults*>(in.m_constraintRuntime);
    hk1dLinearFrictionInfo info;
    commands++;
    info.m_constrainedDofW = parameters.m_linearBasisW.getColumn(*commands);
    info.m_pivot.setSub4(parameters.m_pivotAw, parameters.m_pivotBw);
    const float* friction = (const float*)runtime;
    runtime++;
    info.m_maxFrictionForce = friction[0];
    info.m_lastSolverResults = results + parameters.m_currentResult;
    hk1dLinearFrictionBuildJacobian(info, in, out);
    parameters.m_currentResult++;
}

// File-local constant next to the vtable.

// File-local helper ( ): angle of the A basis axis around the given axis, as seen from the B basis. Called only by
// setAngularLimitW, with the parameters in ecx and the axis in esi (static custom convention).
// Name src: TDU map.
// FUNCTION PC1.2.1 0x00912140 XB1.2.1 ? PC1.2 0x0076A420 PC1.1 0x00804030 PC1.0 0x00803F00 XB1.0 ?.
static float calcDeltaAngleAroundAxis(hkGenericConstraintDataParameters& parameters, int axis)
{
    int a = hkGenericConstraintData_s_axes[axis];
    int b = hkGenericConstraintData_s_axes[axis + 1];
    const hkVector4& n = (&parameters.m_pivotAw)[a + 5];
    float cosB = (&parameters.m_pivotAw)[b + 8].dot3(n);
    float cosA = (&parameters.m_pivotAw)[a + 8].dot3(n);
    return hkMath::atan2fApproximation(cosB, cosA);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009123C0 XB1.2.1 0x828367F8 PC1.2 0x0076A6A0 PC1.1 0x008042B0 PC1.0 0x00804180 XB1.0 ?.
// The third runtime float keeps the previous angle so the limit
// does not jump when the angle wraps around +-pi.
void hkGenericConstraintData::setAngularLimitW(int*& commands, hkVector4*& runtime, const hkGenericConstraintDataScheme& scheme,
    hkGenericConstraintDataParameters& parameters, const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    commands++;
    int axis = *commands;
    hk1dAngularLimitInfo info;
    info.m_constrainedDofW.getQuad() = (&parameters.m_pivotAw)[axis + 5].getQuad();
    float angle = calcDeltaAngleAroundAxis(parameters, axis);
    info.m_computedAngle = angle;
    float* limits = (float*)runtime;
    runtime++;
    info.m_min = limits[0];
    info.m_max = limits[1];
    if (angle < 0.0f && limits[2] > 0.0f && limits[2] - angle > 3.14159265f)
    {
        angle += 6.2831855f;
        info.m_computedAngle = angle;
    }
    if (angle > 0.0f && limits[2] < 0.0f && angle - limits[2] > 3.14159265f)
    {
        angle -= 6.2831855f;
        info.m_computedAngle = angle;
    }
    limits[2] = angle;
    hk1dAngularLimitBuildJacobian(info, in, out);
    parameters.m_currentResult++;
}

extern "C" void HK_CALL hkReplacePreviousRhs(hkReal rhs, const hkConstraintQueryIn& in, hkConstraintQueryOut& out, int numJacobiansBack);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00912B30 XB1.2.1 0x82837018 PC1.2 0x0076AE10 PC1.1 0x00804A20 PC1.0 0x008048F0 XB1.0 ?.
// Interprets the scheme's command stream: basis/pivot setup commands
// consume the data vectors, constraint commands build their jacobians and modifier commands call the stored modifiers.
void hkGenericConstraintData::hatchScheme(hkGenericConstraintDataScheme* scheme, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hkGenericConstraintDataParameters vars;
    vars.m_rbA = in.m_transformA;
    vars.m_rbB = in.m_transformB;
    vars.m_currentResult = 0;
    hkVector4* currentData = scheme->m_data.begin();
    int* currentCommand = scheme->m_commands.begin();
    hkConstraintModifier** currentModifier = scheme->m_modifiers.begin();
    for (;;)
    {
        switch (*currentCommand)
        {
        case hkGenericConstraintDataScheme::e_endScheme:
            return;
        case hkGenericConstraintDataScheme::e_setLinearDofA:
            currentCommand++;
            vars.m_linearBasisW.getColumn(*currentCommand)._setRotatedDir(vars.m_rbA->getRotation(), *currentData);
            currentData++;
            break;
        case hkGenericConstraintDataScheme::e_setLinearDofB:
            currentCommand++;
            vars.m_linearBasisW.getColumn(*currentCommand)._setRotatedDir(vars.m_rbB->getRotation(), *currentData);
            currentData++;
            break;
        case hkGenericConstraintDataScheme::e_setLinearDofW:
            currentCommand++;
            vars.m_linearBasisW.getColumn(*currentCommand) = *currentData;
            currentData++;
            break;
        case hkGenericConstraintDataScheme::e_constrainLinearW:
            constrainLinearW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_constrainAllLinearW:
            constrainAllLinearW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_setAngularBasisA:
            {
                const hkMatrix3* basis = reinterpret_cast<hkMatrix3*>(currentData);
                currentData += 3;
                vars.m_angularBasisAw.setMul(vars.m_rbA->getRotation(), *basis);
            }
            break;
        case hkGenericConstraintDataScheme::e_setAngularBasisB:
            {
                const hkMatrix3* basis = reinterpret_cast<hkMatrix3*>(currentData);
                currentData += 3;
                vars.m_angularBasisBw.setMul(vars.m_rbB->getRotation(), *basis);
            }
            break;
        case hkGenericConstraintDataScheme::e_setAngularBasisAidentity:
            vars.m_angularBasisAw = vars.m_rbA->getRotation();
            break;
        case hkGenericConstraintDataScheme::e_setAngularBasisBidentity:
            vars.m_angularBasisBw = vars.m_rbB->getRotation();
            break;
        case hkGenericConstraintDataScheme::e_constrainToAngularW:
            constrainToAngularW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_constrainAllAngularW:
            constrainAllAngularW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_setLinearLimit:
            setLinearLimitW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_setAngularLimit:
            setAngularLimitW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_setConeLimit:
            setConeLimitW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_setTwistLimit:
            setTwistLimitW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_setAngularMotor:
            setAngularMotorW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_setLinearMotor:
            setLinearMotorW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_setAngularFriction:
            setAngularFrictionW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_setLinearFriction:
            setLinearFrictionW(currentCommand, currentData, *scheme, vars, in, out);
            break;
        case hkGenericConstraintDataScheme::e_setPivotA:
            vars.m_pivotAw.setTransformedPos(*vars.m_rbA, *currentData);
            currentData++;
            break;
        case hkGenericConstraintDataScheme::e_setPivotB:
            vars.m_pivotBw.setTransformedPos(*vars.m_rbB, *currentData);
            currentData++;
            break;
        case hkGenericConstraintDataScheme::e_setTauAndDamping:
            hkSetTauAndDamping((*currentData)(0), (*currentData)(1), out);
            currentData++;
            break;
        case hkGenericConstraintDataScheme::e_restoreTauAndDamping:
            hkRestoreTauAndDamping(out);
            break;
        case hkGenericConstraintDataScheme::e_doConstraintModifier:
            currentCommand++;
            (*currentModifier)->modify(vars, *currentCommand);
            currentModifier++;
            break;
        case hkGenericConstraintDataScheme::e_doRhsModifier:
            {
                currentCommand++;
                const hkReal rhs = (*currentModifier)->modifyRhs(vars, *currentCommand);
                hkReplacePreviousRhs(rhs, in, out, 1);
                currentModifier++;
                break;
            }
        }
        currentCommand++;
    }
}

extern "C" void HK_CALL hk1dLinearVelocityMotorCommitJacobian(hk1dConstraintMotorInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void HK_CALL hk1dAngularVelocityMotorCommitJacobian(hk1dConstraintMotorInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00912550 XB1.2.1 0x82836C00 PC1.2 0x0076A830 PC1.1 0x00804440 PC1.0 0x00804310 XB1.0 ?.
void hkGenericConstraintData::setLinearMotorW(int*& commands, hkVector4*& runtime, hkGenericConstraintDataScheme& scheme,
    hkGenericConstraintDataParameters& parameters, const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    commands++;
    const int axis = *commands;
    const float* data = (const float*)runtime;
    const hkSolverResults* results = static_cast<const hkSolverResults*>(in.m_constraintRuntime);
    runtime++;
    hkConstraintMotor* motor = scheme.m_motors[(int)data[0]];
    hkVector4 direction;
    memcpy(&direction, &parameters.m_linearBasisW.getColumn(axis), sizeof(direction));
    hkVector4 separation; separation.setSub4(parameters.m_pivotAw, parameters.m_pivotBw);
    const hkReal currentPosition = separation.dot3(direction);
    if (motor)
    {
        hkConstraintMotorInput input;
        hk1dLinearBuildConstraintMatrixBlock(direction, parameters.m_pivotBw, in, *out.m_jacobians->as1Lin2Ang(), input);
        input.m_lastResults = results[parameters.m_currentResult];
        input.m_currentPosition = currentPosition;
        input.m_motorRuntimeData = HK_NULL;
        input.m_targetPosition = 0.0f;
        input.m_stepInfo = &in;
        hkConstraintMotorOutput output;
        motor->calcMotorData(input, output);
        hk1dLinearVelocityMotorCommitJacobian(output, in, out);
    }
    parameters.m_currentResult++;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009127A0 XB1.2.1 0x82836E98 PC1.2 0x0076AA80 PC1.1 0x00804690 PC1.0 0x00804560 XB1.0 ?.
// Limits the cosine between the A and B basis axes around their normalised cross product; skipped when they are parallel.
void hkGenericConstraintData::setConeLimitW(int*& commands, hkVector4*& runtime, const hkGenericConstraintDataScheme& scheme,
    hkGenericConstraintDataParameters& parameters, const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    commands++;
    const int axis = *commands;
    hkVector4 axisB;
    hkVector4 axisA;
    memcpy(&axisA, &(&parameters.m_pivotAw)[axis + 5], sizeof(axisA));
    memcpy(&axisB, &(&parameters.m_pivotAw)[axis + 8], sizeof(axisB));
    hkVector4 cross; cross.setCross(axisA, axisB);
    const hkReal len2 = cross.lengthSquared3();
    if (!(len2 < 1.1920929e-07f))
    {
        hk1dAngularLimitInfo info;
        info.m_constrainedDofW = cross;
        info.m_constrainedDofW.normalize3();
        info.m_computedAngle = (axisB(0) * axisA(0)) + ((axisB(1) * axisA(1)) + (axisB(2) * axisA(2)));
        const float* limits = (const float*)runtime;
        runtime++;
        info.m_min = limits[0];
        info.m_max = limits[1];
        hk1dAngularLimitBuildJacobian(info, in, out);
        parameters.m_currentResult++;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00912940 XB1.2.1 0x82836A10 PC1.2 0x0076AC20 PC1.1 0x00804830 PC1.0 0x00804700 XB1.0 ?.
// Runtime: motor index, previous
// angle, revolution count; the angle in [0, 2pi) is unwrapped across steps before the motor sees it.
void hkGenericConstraintData::setAngularMotorW(int*& commands, hkVector4*& runtime, hkGenericConstraintDataScheme& scheme,
    hkGenericConstraintDataParameters& parameters, const hkConstraintQueryIn& in, hkConstraintQueryOut& out) const
{
    commands++;
    const int axis = *commands;
    hkVector4& data = *runtime;
    const hkSolverResults* results = static_cast<const hkSolverResults*>(in.m_constraintRuntime);
    runtime++;
    const float previousAngle = data(1);
    float revolutions = data(2);
    hkConstraintMotor* motor = scheme.m_motors[(int)data(0)];
    const hkVector4& direction = (&parameters.m_pivotAw)[axis + 5];
    const int a = hkGenericConstraintData_s_axes[axis];
    const int b = hkGenericConstraintData_s_axes[axis + 1];
    const hkVector4& n = (&parameters.m_pivotAw)[a + 5];
    const float y = (&parameters.m_pivotAw)[b + 8].dot3(n);
    const float x = (&parameters.m_pivotAw)[a + 8].dot3(n);
    const float angle = hkMath::atan2fApproximation(-y, -x) + 3.14159265f;
    const float delta = angle - previousAngle;
    if (delta < -3.14159265f)
    {
        revolutions += 1.0f;
    }
    else if (delta > 3.14159265f)
    {
        revolutions -= 1.0f;
    }
    data(1) = angle;
    data(2) = revolutions;
    data(3) = 0.0f;
    if (motor)
    {
        hkConstraintMotorInput input;
        hk1dAngularBuildConstraintMatrixBlock(direction, in, *out.m_jacobians->as2Ang(), input);
        input.m_stepInfo = &in;
        input.m_lastResults = results[parameters.m_currentResult];
        input.m_currentPosition = revolutions * 6.2831855f + angle;
        input.m_targetPosition = 0.0f;
        hkConstraintMotorOutput output;
        motor->calcMotorData(input, output);
        hk1dAngularVelocityMotorCommitJacobian(output, in, out);
    }
    parameters.m_currentResult++;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00912020 XB1.2.1 ? PC1.2 0x0076A2F0 PC1.1 0x00803F10 PC1.0 F0x00803DD0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009130B0 XB1.2.1 0x82837400 PC1.2 0x0076B390 PC1.1 0x00804FA0 PC1.0 0x00804E70 XB1.0 ?.
hkGenericConstraintDataScheme::~hkGenericConstraintDataScheme() {}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkGenericConstraintData::isValid() const
{
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00912020 XB1.2.1 ? PC1.2 F0x0076A2F0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkGenericConstraintDataScheme* hkGenericConstraintData::getScheme()
{
    return &m_scheme;
}
