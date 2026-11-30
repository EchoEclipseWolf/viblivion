// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/hkSimpleConstraintOwner.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKSIMPLECONSTRAINTOWNER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKSIMPLECONSTRAINTOWNER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/hkConstraintOwner.h>
struct hkConstraintInfo;
class hkConstraintInstance;

// Type location src: TDU PDB.
// CLASS hkSimpleConstraintOwner. Name src: TDU PDB
class hkSimpleConstraintOwner : public hkConstraintOwner
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DDBD0 XB1.2.1 ? PC1.2 0x00735E10 PC1.1 0x007C60C0 PC1.0 0x007C6020 XB1.0 ?.
    virtual void addConstraintInfo(hkConstraintInstance*, hkConstraintInfo&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DDB80 XB1.2.1 ? PC1.2 0x00735DC0 PC1.1 0x007C6070 PC1.0 0x007C5FE0 XB1.0 ?.
    virtual void subConstraintInfo(hkConstraintInstance*, hkConstraintInfo&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DDBB0 XB1.2.1 ? PC1.2 0x00735DF0 PC1.1 0x007C60A0 PC1.0 F0x0044CD90 XB1.0 ?.
    virtual void addMotionInfo(int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DDBC0 XB1.2.1 ? PC1.2 0x00735E00 PC1.1 0x007C60B0 PC1.0 0x007C6010 XB1.0 ?.
    virtual void subMotionInfo(int);
    virtual void removeConstraint(hkConstraintInstance*) = 0;
    // Name src: OR PDB; no exe copy, internalMergeTwoIslands 0x008CC050 expands it.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void mergeConstraintInfo(hkSimpleConstraintOwner& other)
    {
        m_maxSizeOfJacobians = hkMath::max2(m_maxSizeOfJacobians, other.m_maxSizeOfJacobians);
        m_sumSizeOfJacobians += other.m_sumSizeOfJacobians;
        m_sumSizeOfSchemas += other.m_sumSizeOfSchemas;
        m_sumNumSolverResults += other.m_sumNumSolverResults;
        m_sumSizeOfMotions += other.m_sumSizeOfMotions;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSimpleConstraintOwner();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkSimpleConstraintOwner() {}
    int m_maxSizeOfJacobians;  // +0x8. Name src: OR PDB
    int m_sumSizeOfJacobians;  // +0xC. Name src: OR PDB
    int m_sumSizeOfSchemas;  // +0x10. Name src: OR PDB
    int m_sumSizeOfMotions;  // +0x14. Name src: OR PDB
    int m_sumNumSolverResults;  // +0x18. Name src: OR PDB
};


#endif
