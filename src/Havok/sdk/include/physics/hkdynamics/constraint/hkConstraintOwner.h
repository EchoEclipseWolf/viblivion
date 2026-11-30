// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/hkConstraintOwner.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKCONSTRAINTOWNER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKCONSTRAINTOWNER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkConstraintInfo;
class hkConstraintInstance;

// Type location src: TDU PDB.
// CLASS hkConstraintOwner. Name src: TDU PDB
class hkConstraintOwner : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_DYNAMICS)
    virtual void removeConstraint(hkConstraintInstance*) = 0;
    virtual void addConstraintInfo(hkConstraintInstance*, hkConstraintInfo&) = 0;
    virtual void subConstraintInfo(hkConstraintInstance*, hkConstraintInfo&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintOwner();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkConstraintOwner() {}
};


#endif
