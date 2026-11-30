// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiCompUtility.cpp).
#include <assert.h>
#include <limits.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCompUtility.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730840 XB1.2.1 ? PC1.2 0x009A97C0 PC1.1 0x007DF3D0 PC1.0 0x007DF330 XB1.0 ?.
void NiCompUtility::DecompressFloatArray(const SInt16* psSrcArray, UInt32 uiSrcCount, float fOffset, float fHalfRange, float* pfDestArray, UInt32 uiDestCount)
{
    assert(uiSrcCount >= uiDestCount);
    for (unsigned int ui = 0; ui < uiDestCount; ui++)
    {
        pfDestArray[ui] = ((((float)psSrcArray[ui]) / ((float)SHRT_MAX)) *
            fHalfRange) + fOffset;
    }
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCompUtility::GetMinMax(const float* pfArray, unsigned int uiCount, 
    float& fMin, float& fMax)
{
    fMin = NI_INFINITY;
    fMax = -NI_INFINITY;
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        if (pfArray[ui] < fMin)
            fMin = pfArray[ui];
        if (pfArray[ui] > fMax)
            fMax = pfArray[ui];
    }

}
