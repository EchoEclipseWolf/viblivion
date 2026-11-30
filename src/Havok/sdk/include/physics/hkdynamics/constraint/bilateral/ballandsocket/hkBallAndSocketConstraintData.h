// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/bilateral/ballandsocket/hkBallAndSocketConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_BALLANDSOCKET_HKBALLANDSOCKETCONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_BALLANDSOCKET_HKBALLANDSOCKETCONSTRAINTDATA_H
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
// CLASS hkBallAndSocketConstraintData. Name src: TDU PDB
class hkBallAndSocketConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    enum 
    {
        SOLVER_RESULT_LIN_0 = 0, SOLVER_RESULT_LIN_1 = 1, SOLVER_RESULT_LIN_2 = 2, SOLVER_RESULT_MAX = 3
    };
    // Type location src: inferred.
    struct Runtime
    {
    public:
        Runtime();
        hkSolverResults m_solverResults[3];  // +0x0. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBallAndSocketConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913C30 XB1.2.1 ? PC1.2 0x0076BF10 PC1.1 0x00805B20 PC1.0 0x00805A00 XB1.0 ?.
    hkBallAndSocketConstraintData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913C50 XB1.2.1 ? PC1.2 0x0076BF30 PC1.1 0x00805B40 PC1.0 0x00805A20 XB1.0 ?.
    void setInBodySpace(const hkVector4&, const hkVector4&);
    void setInWorldSpace(const hkTransform&, const hkTransform&, const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A380 XB1.2.1 ? PC1.2 0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913C70 XB1.2.1 0x828384C0 PC1.2 0x0076BF80 PC1.1 0x00805B60 PC1.0 0x00805A40 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913BB0 XB1.2.1 ? PC1.2 0x0076BE90 PC1.1 0x00805AA0 PC1.0 0x00805970 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913BE0 XB1.2.1 ? PC1.2 0x0076BEC0 PC1.1 0x00805AD0 PC1.0 0x008059A0 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
    // FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
    virtual ~hkBallAndSocketConstraintData() {}
    hkVector4 m_pivotInA;  // +0x10. Name src: OR PDB
    hkVector4 m_pivotInB;  // +0x20. Name src: OR PDB
};


#endif
