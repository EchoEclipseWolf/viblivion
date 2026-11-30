// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/bilateral/stiffspring/hkStiffSpringConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_STIFFSPRING_HKSTIFFSPRINGCONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_STIFFSPRING_HKSTIFFSPRINGCONSTRAINTDATA_H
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
// CLASS hkStiffSpringConstraintData. Name src: TDU PDB
class hkStiffSpringConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    enum 
    {
        SOLVER_RESULT_LIN_0 = 0, SOLVER_RESULT_MAX = 1
    };
    // Type location src: inferred.
    struct Runtime
    {
    public:
        Runtime();
        hkSolverResults m_solverResults[1];  // +0x0. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkStiffSpringConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910E00 XB1.2.1 ? PC1.2 0x00769070 PC1.1 0x00802D00 PC1.0 0x00802BB0 XB1.0 ?.
    hkStiffSpringConstraintData();
    void setInWorldSpace(const hkTransform&, const hkTransform&, const hkVector4&, const hkVector4&);
    void setInBodySpace(const hkTransform&, const hkTransform&, const hkVector4&, const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getSpringLength();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setSpringLength(float v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910DC0 XB1.2.1 ? PC1.2 0x00769020 PC1.1 0x00802CC0 PC1.0 0x00802B60 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008F3440 XB1.2.1 ? PC1.2 0x00769040 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910E30 XB1.2.1 ? PC1.2 0x007690A0 PC1.1 0x00802D30 PC1.0 0x00802BE0 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910D60 XB1.2.1 0x82835038 PC1.2 0x00780740 PC1.1 0x00814F80 PC1.0 0x00802B30 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910D90 XB1.2.1 ? PC1.2 0x00768FF0 PC1.1 0x00802C90 PC1.0 0x00814EE0 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
    // FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
    virtual ~hkStiffSpringConstraintData() {}
    float m_springLength;  // +0xC. Name src: OR PDB
    hkVector4 m_pivotInA;  // +0x10. Name src: OR PDB
    hkVector4 m_pivotInB;  // +0x20. Name src: OR PDB
};


#include <hkdynamics/constraint/bilateral/stiffspring/hkStiffSpringConstraintData.inl>

#endif
