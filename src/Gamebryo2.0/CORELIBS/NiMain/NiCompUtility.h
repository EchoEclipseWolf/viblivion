// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiCompUtility.h).
#ifndef GAMEBRYO_NICOMPUTILITY_H
#define GAMEBRYO_NICOMPUTILITY_H

#include "Types.h"

// Type location src: OR PDB.
// CLASS NiCompUtility. Name src: Gamebryo 1.2.2.6
class NiCompUtility
{
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730840 XB1.2.1 ? PC1.2 0x009A97C0 PC1.1 0x007DF3D0 PC1.0 0x007DF330 XB1.0 ?.
    static void DecompressFloatArray(const SInt16* psSrcArray,
        UInt32 uiSrcCount, float fOffset, float fHalfRange,
        float* pfDestArray, UInt32 uiDestCount);

protected:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void GetMinMax(const float* pfArray, 
                unsigned int uiCount, float& fMin, float& fMax);
};

#endif
