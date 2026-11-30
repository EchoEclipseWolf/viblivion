// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/castutil/hkWorldRayCastInput.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_CASTUTIL_HKWORLDRAYCASTINPUT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_CASTUTIL_HKWORLDRAYCASTINPUT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: OR PDB.
// CLASS hkWorldRayCastInput. Name src: TDU PDB
struct hkWorldRayCastInput
{
    // FUNCTION PC1.2.1 0x004F5E80 XB1.2.1 ? PC1.2 0x004F5F10 PC1.1 0x004E9DA0 PC1.0 0x004EA260 XB1.0 ?.
    HK_FORCE_INLINE hkWorldRayCastInput() : m_enableShapeCollectionFilter(false), m_filterInfo(0) {}
    hkVector4 m_from;  // +0x0. Name src: OR PDB
    hkVector4 m_to;  // +0x10. Name src: OR PDB
    hkBool m_enableShapeCollectionFilter;  // +0x20. Name src: OR PDB
    unsigned int m_filterInfo;  // +0x24. Name src: OR PDB
};


#endif
