// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/pointcollector/hkRootCdPoint.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_POINTCOLLECTOR_HKROOTCDPOINT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_POINTCOLLECTOR_HKROOTCDPOINT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/basetypes/hkContactPoint.h>
class hkCollidable;

// Type location src: TDU PDB.
// CLASS hkRootCdPoint. Name src: TDU PDB
struct hkRootCdPoint
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool operator<(const hkRootCdPoint& b) const;
    hkContactPoint m_contact;  // +0x0. Name src: OR PDB
    const hkCollidable* m_rootCollidableA;  // +0x20. Name src: OR PDB
    unsigned int m_shapeKeyA;  // +0x24. Name src: OR PDB
    const hkCollidable* m_rootCollidableB;  // +0x28. Name src: OR PDB
    unsigned int m_shapeKeyB;  // +0x2C. Name src: OR PDB
};


#include <hkcollide/collector/pointcollector/hkRootCdPoint.inl>

#endif
