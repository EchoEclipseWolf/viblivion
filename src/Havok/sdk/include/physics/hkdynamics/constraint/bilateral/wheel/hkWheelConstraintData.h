// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/bilateral/wheel/hkWheelConstraintData.h).
#ifndef HK_SDK_HKDYNAMICS_CONSTRAINT_BILATERAL_WHEEL_HKWHEELCONSTRAINTDATA_H
#define HK_SDK_HKDYNAMICS_CONSTRAINT_BILATERAL_WHEEL_HKWHEELCONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
struct hkConstraintInfo;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;

// Type location src: TDU PDB.
class hkWheelConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONSTRAINT)  // Memory class: game new in hkWheelConstraintCinfo::CreateData pushes 0x29.
    enum { SOLVER_RESULT_ANG_0 = 0, SOLVER_RESULT_ANG_1 = 1, SOLVER_RESULT_LIMIT = 2, SOLVER_RESULT_LIN_0 = 3, SOLVER_RESULT_LIN_1 = 4, SOLVER_RESULT_TAU_AND_DAMP = 5, SOLVER_RESULT_MAX = 6 };
    // Type location src: inferred.
    struct ConstraintBasisA
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        // Type location src: inferred.
        struct DefaultStruct
        {
        public:
        };
        ConstraintBasisA(hkWheelConstraintData::ConstraintBasisA*);
        ConstraintBasisA(const hkWheelConstraintData::ConstraintBasisA&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ConstraintBasisA();
        hkVector4 m_pivot;  // x64 +0x0. Name src: OR PDB
        hkVector4 m_axle;  // x64 +0x10. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ConstraintBasisB
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        // Type location src: inferred.
        struct DefaultStruct
        {
        public:
        };
        ConstraintBasisB(hkWheelConstraintData::ConstraintBasisB*);
        ConstraintBasisB(const hkWheelConstraintData::ConstraintBasisB&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ConstraintBasisB();
        hkVector4 m_pivot;  // x64 +0x0. Name src: OR PDB
        hkVector4 m_steeringAxis;  // x64 +0x10. Name src: OR PDB
        hkVector4 m_perpToSteeringAxis;  // x64 +0x20. Name src: OR PDB
        hkVector4 m_suspensionAxis;  // x64 +0x30. Name src: OR PDB
        hkVector4 m_perpToSuspensionAxis;  // x64 +0x40. Name src: OR PDB
        hkVector4 m_referenceAxle;  // x64 +0x50. Name src: OR PDB
    };
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    // Type location src: inferred.
    struct Runtime
    {
    public:
        Runtime();
        hkSolverResults m_solverResults[6];  // +0x0. Name src: OR PDB
    };
    hkWheelConstraintData(hkWheelConstraintData*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkWheelConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009107C0 XB1.2.1 ? PC1.2 0x00768A50 PC1.1 0x008026F0 PC1.0 0x00802590 XB1.0 ?.
    hkWheelConstraintData();
    void setInWorldSpace(const hkTransform&,const hkTransform&,const hkVector4&,const hkVector4&,const hkVector4&,const hkVector4&);
    void setInBodySpace(const hkVector4&,const hkVector4&,const hkVector4&,const hkVector4&,const hkVector4&,const hkVector4&);
    void computeSecondaryValues();
    void setSteeringAngle(float);
    static hkWheelConstraintData::Runtime* getRuntime(void*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910820 XB1.2.1 ? PC1.2 0x00768AB0 PC1.1 0x00802750 PC1.0 0x008025F0 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009107B0 XB1.2.1 ? PC1.2 0x00768A40 PC1.1 F0x00405350 PC1.0 0x00802580 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910A40 XB1.2.1 0x82834D78 PC1.2 0x00768CD0 PC1.1 0x00802970 PC1.0 0x00802810 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&,hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910750 XB1.2.1 0x82834A18 PC1.2 0x007689E0 PC1.1 0x00802690 PC1.0 0x00802520 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910780 XB1.2.1 0x82834A40 PC1.2 0x00768A10 PC1.1 0x008026C0 PC1.0 0x00802550 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool,hkConstraintData::RuntimeInfo&) const;
    // FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
    virtual ~hkWheelConstraintData() {}
    hkWheelConstraintData::ConstraintBasisA m_basisA;  // x64 +0x20. Name src: OR PDB
    hkWheelConstraintData::ConstraintBasisB m_basisB;  // x64 +0x40. Name src: OR PDB
    float m_suspensionMinLimit;  // x64 +0xA0. Name src: OR PDB
    float m_suspensionMaxLimit;  // x64 +0xA4. Name src: OR PDB
    float m_suspensionStrength;  // x64 +0xA8. Name src: OR PDB
    float m_suspensionDamping;  // x64 +0xAC. Name src: OR PDB
};


// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkWheelConstraintData::ConstraintBasisA::ConstraintBasisA() {}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkWheelConstraintData::ConstraintBasisB::ConstraintBasisB() {}

#endif
