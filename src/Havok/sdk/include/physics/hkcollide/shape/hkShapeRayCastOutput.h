// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/hkShapeRayCastOutput.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HKSHAPERAYCASTOUTPUT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HKSHAPERAYCASTOUTPUT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: TDU PDB.
// CLASS hkShapeRayCastOutput. Name src: TDU PDB
struct hkShapeRayCastOutput
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkShapeRayCastOutput();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reset();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00538A70 XB1.2.1 ? PC1.2 0x00538A60 PC1.1 0x0052D240 PC1.0 0x0052D7B0 XB1.0 ?.
    inline hkBool hasHit() const;
    hkVector4 m_normal;  // +0x0. Name src: OR PDB
    unsigned int m_shapeKey;  // +0x10. Name src: OR PDB
    float m_hitFraction;  // +0x14. Name src: OR PDB
};


#include <hkcollide/shape/hkShapeRayCastOutput.inl>

#endif
