// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/bilateral/hinge/hkHingeConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_HINGE_HKHINGECONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_HINGE_HKHINGECONSTRAINTDATA_H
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
// CLASS hkHingeConstraintData. Name src: TDU PDB
class hkHingeConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    enum 
    {
        SOLVER_RESULT_ANG_0 = 0, SOLVER_RESULT_ANG_1 = 1, SOLVER_RESULT_LIN_0 = 2, SOLVER_RESULT_LIN_1 = 3, SOLVER_RESULT_LIN_2 = 4, SOLVER_RESULT_MAX = 5
    };
    // Type location src: inferred.
    struct Runtime
    {
    public:
        Runtime();
        hkSolverResults m_solverResults[5];  // +0x0. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ConstraintBasisA
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        ConstraintBasisA(const hkHingeConstraintData::ConstraintBasisA&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ConstraintBasisA();
        hkHingeConstraintData::ConstraintBasisA& operator=(const hkHingeConstraintData::ConstraintBasisA&);
        hkVector4 m_pivot;  // +0x0. Name src: OR PDB
        hkVector4 m_perpToAxle1;  // +0x10. Name src: OR PDB
        hkVector4 m_perpToAxle2;  // +0x20. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ConstraintBasisB
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        ConstraintBasisB(const hkHingeConstraintData::ConstraintBasisB&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ConstraintBasisB();
        hkHingeConstraintData::ConstraintBasisB& operator=(const hkHingeConstraintData::ConstraintBasisB&);
        hkVector4 m_pivot;  // +0x0. Name src: OR PDB
        hkVector4 m_axle;  // +0x10. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkHingeConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009138D0 XB1.2.1 ? PC1.2 0x0076BBB0 PC1.1 0x008057C0 PC1.0 0x00805690 XB1.0 ?.
    hkHingeConstraintData();
    void setInBodySpace(const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&);
    void setInWorldSpace(const hkTransform&, const hkTransform&, const hkVector4&, const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913900 XB1.2.1 ? PC1.2 0x0076BBE0 PC1.1 0x008057F0 PC1.0 0x008056C0 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913A20 XB1.2.1 0x828381C8 PC1.2 0x0076BD00 PC1.1 0x00805910 PC1.0 0x008057E0 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913870 XB1.2.1 ? PC1.2 0x0076BB50 PC1.1 0x00805760 PC1.0 0x00805630 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009138A0 XB1.2.1 ? PC1.2 0x0076BB80 PC1.1 0x00805790 PC1.0 0x00805660 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
    // FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
    virtual ~hkHingeConstraintData() {}
    hkHingeConstraintData::ConstraintBasisA m_basisA;  // +0x10. Name src: OR PDB
    hkHingeConstraintData::ConstraintBasisB m_basisB;  // +0x40. Name src: OR PDB
};


// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkHingeConstraintData::ConstraintBasisA::ConstraintBasisA() {}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkHingeConstraintData::ConstraintBasisB::ConstraintBasisB() {}

#endif
