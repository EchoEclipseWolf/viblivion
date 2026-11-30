// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h).
#ifndef GAMEBRYO_NIENDIAN_H
#define GAMEBRYO_NIENDIAN_H

#include "Types.h"

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void _NiSwap(char* pcA, char* pcB)
{
    char acValue = pcA[0];
    pcA[0] = pcB[0];
    pcB[0] = acValue;
}

namespace NiEndian
{
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void Swap16(char* pcValue, unsigned int uiCount)
    {
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
#ifdef XENON
            // Xenon: the PowerPC byte-reversed load does the swap.
            *(unsigned short*)pcValue = __loadshortbytereverse(0, pcValue);
#else
            _NiSwap(&pcValue[0], &pcValue[1]);
#endif
            pcValue += 2;
        }
    }

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void Swap32(char* pcValue, unsigned int uiCount)
    {
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
#ifdef XENON
            // Xenon: the PowerPC byte-reversed load does the swap.
            *(unsigned int*)pcValue = __loadwordbytereverse(0, pcValue);
#else
            _NiSwap(&pcValue[0], &pcValue[3]);
            _NiSwap(&pcValue[1], &pcValue[2]);
#endif
            pcValue += 4;
        }
    }

    void Swap64(char* pcValue, unsigned int uiCount);
}

#endif
