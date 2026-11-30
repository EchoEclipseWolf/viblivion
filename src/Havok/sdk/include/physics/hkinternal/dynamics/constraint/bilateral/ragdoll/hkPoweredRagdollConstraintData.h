// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkPoweredRagdollConstraintData.obj).
// Members: the game's hkClass reflection table.
#ifndef HK_SDK_HKPOWEREDRAGDOLLCONSTRAINTDATA_H
#define HK_SDK_HKPOWEREDRAGDOLLCONSTRAINTDATA_H
#include <hkinternal/dynamics/constraint/bilateral/ragdoll/hkRagdollConstraintData.h>
#include <hkmath/linear/hkMatrix3.h>

class hkConstraintMotor;

// Type location src: OR PDB.
class hkPoweredRagdollConstraintData : public hkRagdollConstraintData
{
public:
    // Name src: OR PDB
    HK_DECLARE_REFLECTION();
    hkPoweredRagdollConstraintData(hkFinishLoadedObjectFlag);
    /* layout from getRuntimeInfo (9 solver results, 0x54 bytes); member names as 3.1 hkPoweredHingeConstraintData::Runtime */
    // Type location src: inferred.
    struct Runtime
    {
        hkSolverResults m_solverResults[9];  // +0x0. Name src: OR PDB
        hkReal m_motorRuntimeData[3];  // +0x48 twist, plane, cone. Name src: OR PDB
    };
    // Name src: TDU map.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline Runtime* HK_CALL getRuntime(void* runtime) { return reinterpret_cast<Runtime*>(runtime); }
    // FUNCTION PC1.2.1 0x00924E40 XB1.2.1 ? PC1.2 0x0077D130 PC1.1 0x00812BA0 PC1.0 0x00812AF0 XB1.0 ?.
    virtual ~hkPoweredRagdollConstraintData();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00924E10 XB1.2.1 ? PC1.2 0x0077D110 PC1.1 0x00812B80 PC1.0 0x00812AD0 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00924EC0 XB1.2.1 ? PC1.2 0x0077D1B0 PC1.1 0x00812C20 PC1.0 0x00812B70 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00924F40 XB1.2.1 0x8284C570 PC1.2 0x0077D230 PC1.1 0x00812CA0 PC1.0 0x00812BF0 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Members from the game's hkPoweredRagdollConstraintDataClass member table.
    hkBool m_motorsActive;  // +0x90. Name src: inferred
    hkMatrix3 m_targetFrameAinB;  // +0xA0. Name src: inferred
    hkConstraintMotor* m_twistMotor;  // +0xD0. Name src: inferred
    hkConstraintMotor* m_coneMotor;  // +0xD4. Name src: inferred
    hkConstraintMotor* m_planeMotor;  // +0xD8. Name src: inferred
};

#endif
