// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/bodypaircollector/hkRootCdBodyPair.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_BODYPAIRCOLLECTOR_HKROOTCDBODYPAIR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_BODYPAIRCOLLECTOR_HKROOTCDBODYPAIR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCollidable;

// Type location src: TDU PDB.
// CLASS hkRootCdBodyPair. Name src: TDU PDB
struct hkRootCdBodyPair
{
    const hkCollidable* m_rootCollidableA;  // +0x0. Name src: OR PDB
    unsigned int m_shapeKeyA;  // +0x4. Name src: OR PDB
    const hkCollidable* m_rootCollidableB;  // +0x8. Name src: OR PDB
    unsigned int m_shapeKeyB;  // +0xC. Name src: OR PDB
};


#endif
