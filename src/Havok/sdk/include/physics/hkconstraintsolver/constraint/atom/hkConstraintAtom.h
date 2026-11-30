// File src: inferred.
#ifndef HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_CONSTRAINT_ATOM_HKCONSTRAINTATOM_H
#define HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_CONSTRAINT_ATOM_HKCONSTRAINTATOM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

class hkConstraintRuntime;
// Type location src: TDU PDB.
struct hkConstraintAtom
{
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstraintAtom() {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstraintAtom(hkFinishLoadedObjectFlag) {}
};
// Type location src: inferred.
struct hkSetLocalTransformsConstraintAtom : public hkConstraintAtom
{
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSetLocalTransformsConstraintAtom() {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSetLocalTransformsConstraintAtom(hkFinishLoadedObjectFlag f) : hkConstraintAtom(f) {}
};
// Type location src: inferred.
struct hkLinConstraintAtom : public hkConstraintAtom
{
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkLinConstraintAtom() {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkLinConstraintAtom(hkFinishLoadedObjectFlag f) : hkConstraintAtom(f) {}
};
#endif
