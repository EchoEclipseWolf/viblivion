// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/breakable/hkbreakablelistener.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BREAKABLE_HKBREAKABLELISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BREAKABLE_HKBREAKABLELISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

class hkConstraintInstance;
// Type location src: inferred.
class hkBreakableConstraintEvent
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBreakableConstraintEvent() {}
    hkConstraintInstance* m_constraintInstance;  // +0x0. Name src: TDU PDB
    float m_forceMagnitude;  // +0x4. Name src: TDU PDB
    hkBool m_removed;  // +0x8. Name src: TDU PDB
};


// Type location src: TDU PDB.
// CLASS hkBreakableListener. Name src: TDU PDB
class hkBreakableListener
{
public:
    virtual void constraintBrokenCallback(hkBreakableConstraintEvent&);
    virtual ~hkBreakableListener();
    hkBreakableListener();
};


#endif
