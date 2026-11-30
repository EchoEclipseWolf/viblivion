// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/hkRayHitCollector.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HKRAYHITCOLLECTOR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HKRAYHITCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCdBody;
struct hkShapeRayCastOutput;

// Type location src: TDU PDB.
// CLASS hkRayHitCollector. Name src: TDU PDB
class hkRayHitCollector
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkRayHitCollector();
    virtual void addRayHit(const hkCdBody&, const hkShapeRayCastOutput&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reset();
    // FUNCTION PC1.2.1 F0x005359E0 XB1.2.1 ? PC1.2 F0x00535990 PC1.1 F0x007F22D0 PC1.0 F0x007F21E0 XB1.0 ?.
    // FUNCTION PC1.2.1 F0x005359E0 XB1.2.1 ? PC1.2 F0x00535990 PC1.1 F0x007F22D0 PC1.0 F0x007F21E0 XB1.0 ?.
    virtual ~hkRayHitCollector() {}
    float m_earlyOutHitFraction;  // +0x4. Name src: OR PDB
};


// FUNCTION PC1.2.1 0x005359E0 XB1.2.1 0x82289E78 PC1.2 0x00535990 PC1.1 F0x007F22D0 PC1.0 F0x007F21E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004F5E90 XB1.2.1 ? PC1.2 0x004F5F50 PC1.1 0x004E9DB0 PC1.0 0x004EA270 XB1.0 ?.

#include <hkcollide/shape/hkRayHitCollector.inl>

#endif
