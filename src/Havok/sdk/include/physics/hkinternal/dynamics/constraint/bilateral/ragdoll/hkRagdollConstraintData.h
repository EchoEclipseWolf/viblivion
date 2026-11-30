// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkinternal/dynamics/constraint/bilateral/ragdoll/hkRagdollConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_DYNAMICS_CONSTRAINT_BILATERAL_RAGDOLL_HKRAGDOLLCONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKINTERNAL_DYNAMICS_CONSTRAINT_BILATERAL_RAGDOLL_HKRAGDOLLCONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>
struct hkConstraintInfo;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkRigidBody;

// Type location src: TDU PDB.
// CLASS hkRagdollConstraintData. Name src: TDU PDB
class hkRagdollConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
    enum 
    {
        SOLVER_RESULT_ANG_CONE_0 = 0, SOLVER_RESULT_ANG_CONE_1 = 1, SOLVER_RESULT_TWIST = 2, SOLVER_RESULT_LIN_0 = 3, SOLVER_RESULT_LIN_1 = 4, SOLVER_RESULT_LIN_2 = 5, SOLVER_RESULT_FRICTION_0 = 6, SOLVER_RESULT_FRICTION_1 = 7, SOLVER_RESULT_FRICTION_2 = 8, SOLVER_RESULT_MAX = 9
    };
    // Type location src: inferred.
    struct Runtime
    {
    public:
        Runtime();
        hkSolverResults m_solverResults[9];  // +0x0. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ConstraintBasisA
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        ConstraintBasisA(const hkRagdollConstraintData::ConstraintBasisA&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ConstraintBasisA();
        hkRagdollConstraintData::ConstraintBasisA& operator=(const hkRagdollConstraintData::ConstraintBasisA&);
        hkVector4 m_pivot;  // +0x0. Name src: OR PDB
        hkVector4 m_planeAxis;  // +0x10. Name src: OR PDB
        hkVector4 m_twistAxis;  // +0x20. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ConstraintBasisB
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        ConstraintBasisB(const hkRagdollConstraintData::ConstraintBasisB&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ConstraintBasisB();
        hkRagdollConstraintData::ConstraintBasisB& operator=(const hkRagdollConstraintData::ConstraintBasisB&);
        hkVector4 m_pivot;  // +0x0. Name src: OR PDB
        hkVector4 m_planeAxis;  // +0x10. Name src: OR PDB
        hkVector4 m_twistAxis;  // +0x20. Name src: OR PDB
    };
    hkRagdollConstraintData(hkFinishLoadedObjectFlag);
protected:
    hkRagdollConstraintData(hkRigidBody*, hkRigidBody*);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00911000 XB1.2.1 ? PC1.2 0x00769270 PC1.1 0x00802F00 PC1.0 0x00802DB0 XB1.0 ?.
    hkRagdollConstraintData();
    void setInWorldSpace(const hkTransform&, const hkTransform&, const hkVector4&, const hkVector4&, const hkVector4&);
    void setInBodySpace(const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00911060 XB1.2.1 0x82835368 PC1.2 0x007692D0 PC1.1 0x00802F60 PC1.0 0x00802E10 XB1.0 ?.
    void buildLimits(const hkVector4& twistAxisA, const hkVector4& twistAxisB, const hkVector4& planeAxisB, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
    void getConstraintFrameA(hkMatrix3&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setMaxFrictionTorque(float v) { m_maxFrictionTorque = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getMaxFrictionTorque() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00911280 XB1.2.1 ? PC1.2 0x007694F0 PC1.1 0x00803180 PC1.0 0x00803030 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004059C0 XB1.2.1 ? PC1.2 F0x004129A0 PC1.1 F0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910FA0 XB1.2.1 0x82835228 PC1.2 0x00769210 PC1.1 0x00802EA0 PC1.0 0x00802D50 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00911480 XB1.2.1 0x82835798 PC1.2 0x007696F0 PC1.1 0x00803350 PC1.0 0x00803200 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910F70 XB1.2.1 0x82835200 PC1.2 0x007691E0 PC1.1 0x00802E70 PC1.0 0x00802D20 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
protected:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkRagdollConstraintData() {}
    hkBool m_anglesAreNotStoredInHavok30Format;  // +0xC. Name src: OR PDB
    hkRagdollConstraintData::ConstraintBasisA m_basisA;  // +0x10. Name src: OR PDB
    hkRagdollConstraintData::ConstraintBasisB m_basisB;  // +0x40. Name src: OR PDB
    float m_coneMinAngle;  // +0x70. Name src: OR PDB
    float m_planeMinAngle;  // +0x74. Name src: OR PDB
    float m_planeMaxAngle;  // +0x78. Name src: OR PDB
    float m_twistMinAngle;  // +0x7C. Name src: OR PDB
    float m_twistMaxAngle;  // +0x80. Name src: OR PDB
    float m_maxFrictionTorque;  // +0x84. Name src: OR PDB
};


// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRagdollConstraintData::ConstraintBasisA::ConstraintBasisA() {}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRagdollConstraintData::ConstraintBasisB::ConstraintBasisB() {}

#include <hkinternal/dynamics/constraint/bilateral/ragdoll/hkRagdollConstraintData.inl>

#endif
