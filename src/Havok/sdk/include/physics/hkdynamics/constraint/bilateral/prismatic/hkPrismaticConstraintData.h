// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/bilateral/prismatic/hkPrismaticConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_PRISMATIC_HKPRISMATICCONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_PRISMATIC_HKPRISMATICCONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>
#include <hkdynamics/constraint/motor/hkConstraintMotor.h>
struct hkConstraintInfo;
class hkConstraintMotor;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkPrismaticConstraintData. Name src: TDU PDB
class hkPrismaticConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    enum 
    {
        SOLVER_RESULT_ANG_0 = 0, SOLVER_RESULT_ANG_1 = 1, SOLVER_RESULT_ANG_2 = 2, SOLVER_RESULT_LIN_0 = 3, SOLVER_RESULT_LIN_1 = 4, SOLVER_RESULT_LIMIT = 5, SOLVER_RESULT_MOTOR = 6, SOLVER_RESULT_FRICTION = 6, SOLVER_RESULT_MAX = 7
    };
    // Type location src: inferred.
    struct Runtime
    {
    public:
        Runtime();
        hkSolverResults m_solverResults[7];  // +0x0. Name src: OR PDB
        float m_motorRuntimeData;  // +0x38. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ConstraintBasisA
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        ConstraintBasisA(const hkPrismaticConstraintData::ConstraintBasisA&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ConstraintBasisA() {}
        hkPrismaticConstraintData::ConstraintBasisA& operator=(const hkPrismaticConstraintData::ConstraintBasisA&);
        hkVector4 m_pivot;  // +0x0. Name src: OR PDB
        hkVector4 m_shaft;  // +0x10. Name src: OR PDB
        hkRotation m_BtoAoffsetRotation;  // +0x20. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ConstraintBasisB
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        ConstraintBasisB(const hkPrismaticConstraintData::ConstraintBasisB&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ConstraintBasisB() {}
        hkPrismaticConstraintData::ConstraintBasisB& operator=(const hkPrismaticConstraintData::ConstraintBasisB&);
        hkVector4 m_pivot;  // +0x0. Name src: OR PDB
        hkVector4 m_shaft;  // +0x10. Name src: OR PDB
        hkVector4 m_perpToShaft;  // +0x20. Name src: OR PDB
    };
    hkPrismaticConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009117E0 XB1.2.1 0x82835B70 PC1.2 0x00769A40 PC1.1 0x008036A0 PC1.0 0x00803560 XB1.0 ?.
    hkPrismaticConstraintData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkPrismaticConstraintData()
    {
        if (m_motor) m_motor->removeReference();
    }
    void setInWorldSpace(const hkTransform&, const hkTransform&, const hkVector4&, const hkVector4&);
    void setInBodySpace(const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&);
    void setMaxLinearLimit(float);
    void setMinLinearLimit(float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setMaxFrictionForce(float v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0094D1C0 XB1.2.1 ? PC1.2 0x007A5560 PC1.1 0x00840200 PC1.0 0x008400E0 XB1.0 ?.
    float getMaxLinearLimit() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0094D1B0 XB1.2.1 ? PC1.2 0x007A5550 PC1.1 0x008401F0 PC1.0 0x008400D0 XB1.0 ?.
    float getMinLinearLimit() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getMaxFrictionForce() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setMotor(hkConstraintMotor* v) { m_motor = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstraintMotor* getMotor() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setMotorTargetPosition(float v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getMotorTargetPosition();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00911880 XB1.2.1 ? PC1.2 0x00769AE0 PC1.1 0x00803740 PC1.0 0x00803600 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00911780 XB1.2.1 ? PC1.2 0x0076CB90 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009119A0 XB1.2.1 0x82835DA0 PC1.2 0x00769C00 PC1.1 0x00803860 PC1.0 0x00803720 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00911850 XB1.2.1 0x82835C48 PC1.2 0x00769AB0 PC1.1 0x00803710 PC1.0 0x008035D0 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B2350 XB1.2.1 ? PC1.2 0x00780860 PC1.1 0x00759B40 PC1.0 F0x00815030 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
    hkConstraintMotor* m_motor;  // +0xC. Name src: OR PDB
    hkPrismaticConstraintData::ConstraintBasisA m_basisA;  // +0x10. Name src: OR PDB
    hkPrismaticConstraintData::ConstraintBasisB m_basisB;  // +0x60. Name src: OR PDB
    float m_minLimit;  // +0x90. Name src: OR PDB
    float m_maxLimit;  // +0x94. Name src: OR PDB
    float m_maxFrictionForce;  // +0x98. Name src: OR PDB
    float m_motorTargetPosition;  // +0x9C. Name src: OR PDB
};


#include <hkdynamics/constraint/bilateral/prismatic/hkPrismaticConstraintData.inl>

#endif
