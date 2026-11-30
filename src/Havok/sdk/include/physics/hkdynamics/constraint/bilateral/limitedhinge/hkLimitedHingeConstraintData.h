// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/bilateral/limitedhinge/hkLimitedHingeConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_LIMITEDHINGE_HKLIMITEDHINGECONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_LIMITEDHINGE_HKLIMITEDHINGECONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>
struct hkConstraintInfo;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkLimitedHingeConstraintData. Name src: TDU PDB
class hkLimitedHingeConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    enum 
    {
        SOLVER_RESULT_ANG_AXIS_1 = 0, SOLVER_RESULT_ANG_AXIS_2 = 1, SOLVER_RESULT_LIMITS = 2, SOLVER_RESULT_LIN_0 = 3, SOLVER_RESULT_LIN_1 = 4, SOLVER_RESULT_LIN_2 = 5, SOLVER_RESULT_FRICTION = 6, SOLVER_RESULT_MAX = 7
    };
    // Type location src: inferred.
    struct Runtime
    {
    public:
        Runtime();
        hkSolverResults m_solverResults[7];  // +0x0. Name src: OR PDB
        float m_lastAngle;  // +0x38. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ConstraintBasisA
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        ConstraintBasisA(const hkLimitedHingeConstraintData::ConstraintBasisA&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ConstraintBasisA() {}
        hkLimitedHingeConstraintData::ConstraintBasisA& operator=(const hkLimitedHingeConstraintData::ConstraintBasisA&);
        hkVector4 m_pivot;  // +0x0. Name src: OR PDB
        hkVector4 m_axle;  // +0x10. Name src: OR PDB
        hkVector4 m_perpToAxle1;  // +0x20. Name src: OR PDB
        hkVector4 m_perpToAxle2;  // +0x30. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ConstraintBasisB
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        ConstraintBasisB(const hkLimitedHingeConstraintData::ConstraintBasisB&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ConstraintBasisB() {}
        hkLimitedHingeConstraintData::ConstraintBasisB& operator=(const hkLimitedHingeConstraintData::ConstraintBasisB&);
        hkVector4 m_pivot;  // +0x0. Name src: OR PDB
        hkVector4 m_axle;  // +0x10. Name src: OR PDB
        hkVector4 m_perp2FreeAxis;  // +0x20. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkLimitedHingeConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B2390 XB1.2.1 0x827C06A0 PC1.2 0x0070A7B0 PC1.1 0x00759B90 PC1.0 0x00759B70 XB1.0 ?.
    hkLimitedHingeConstraintData();
    void setInBodySpace(const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B23E0 XB1.2.1 0x827C0750 PC1.2 0x0070A800 PC1.1 0x00759BE0 PC1.0 0x00759BC0 XB1.0 ?.
    void setInWorldSpace(const hkTransform&, const hkTransform&, const hkVector4&, const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B2620 XB1.2.1 ? PC1.2 0x0070AA40 PC1.1 0x00759E20 PC1.0 0x00759E00 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setMaxFrictionTorque(float v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getMaxFrictionTorque() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B2820 XB1.2.1 0x827C0B50 PC1.2 0x0070AC40 PC1.1 0x0075A020 PC1.0 0x0075A000 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B2350 XB1.2.1 ? PC1.2 F0x00780860 PC1.1 F0x00759B40 PC1.0 F0x00815030 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkLimitedHingeConstraintData() {}
    float m_minAngle;  // +0xC. Name src: OR PDB
    float m_maxAngle;  // +0x10. Name src: OR PDB
    float m_maxFrictionTorque;  // +0x14. Name src: OR PDB
    hkLimitedHingeConstraintData::ConstraintBasisA m_basisA;  // +0x20. Name src: OR PDB
    hkLimitedHingeConstraintData::ConstraintBasisB m_basisB;  // +0x60. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkLimitedHingeConstraintData::hkLimitedHingeConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag)
{
}

#include <hkdynamics/constraint/bilateral/limitedhinge/hkLimitedHingeConstraintData.inl>

#endif
