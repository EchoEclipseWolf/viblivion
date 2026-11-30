// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPointToPlaneConstraintData.obj).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_POINTTOPLANE_HKPOINTTOPLANECONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_POINTTOPLANE_HKPOINTTOPLANECONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;
extern const hkClass hkPointToPlaneConstraintDataClass;

// Type location src: TDU PDB.
class hkPointToPlaneConstraintData : public hkConstraintData
{
public:
    enum { SOLVER_RESULT_LIN_0 = 0, SOLVER_RESULT_MAX = 1 };
    hkPointToPlaneConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00928430 XB1.2.1 ? PC1.2 0x00780770 PC1.1 0x00814FB0 PC1.0 0x00814F10 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00928450 XB1.2.1 ? PC1.2 0x00780790 PC1.1 F0x008171E0 PC1.0 F0x00814F30 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00928480 XB1.2.1 ? PC1.2 0x007807C0 PC1.1 0x00814FF0 PC1.0 0x00814F60 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00910D60 XB1.2.1 ? PC1.2 F0x00780740 PC1.1 F0x00814F80 PC1.0 F0x00802B30 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00910D90 XB1.2.1 ? PC1.2 F0x00768FF0 PC1.1 F0x00802C90 PC1.0 F0x00814EE0 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkPointToPlaneConstraintData() {}

    hkVector4 m_pivotInA;  // +0x10. Name src: inferred
    hkVector4 m_pivotInB;  // +0x20. Name src: inferred
    hkVector4 m_planeNormalA;  // +0x30. Name src: inferred
};


#endif
