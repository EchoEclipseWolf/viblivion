// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkCollide/castutil/hkWorldRayCastOutput.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_CASTUTIL_HKWORLDRAYCASTOUTPUT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_CASTUTIL_HKWORLDRAYCASTOUTPUT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
class hkCollidable;

// Type location src: TDU PDB.
// CLASS hkWorldRayCastOutput. Name src: TDU PDB
struct hkWorldRayCastOutput : public hkShapeRayCastOutput
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkWorldRayCastOutput();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reset();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBool hasHit() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool operator<(const hkWorldRayCastOutput& b) const { return m_hitFraction < b.m_hitFraction; }
    const hkCollidable* m_rootCollidable;  // +0x20. Name src: OR PDB
};


#include <hkcollide/castutil/hkWorldRayCastOutput.inl>

#endif
