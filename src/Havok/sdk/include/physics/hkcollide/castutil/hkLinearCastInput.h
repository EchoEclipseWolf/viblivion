// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/castutil/hkLinearCastInput.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_CASTUTIL_HKLINEARCASTINPUT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_CASTUTIL_HKLINEARCASTINPUT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: OR PDB.
// CLASS hkLinearCastInput. Name src: TDU PDB
struct hkLinearCastInput
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkLinearCastInput() {}
    hkVector4 m_to;  // +0x0. Name src: OR PDB
    float m_maxExtraPenetration;  // +0x10. Name src: OR PDB
    float m_startPointTolerance;  // +0x14. Name src: OR PDB
};


#endif
