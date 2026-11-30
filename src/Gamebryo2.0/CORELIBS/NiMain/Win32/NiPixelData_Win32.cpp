// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiPixelData_Win32.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00732280 XB1.2.1 0x8262B208 PC1.2 0x00901EE0 PC1.1 0x007A09E0 PC1.0 0x007A0B90 XB1.0 ?.
void NiPixelData::AllocateData(unsigned int uiLevels, unsigned int uiFaces, unsigned int uiBytes)
{
    assert(uiFaces > 0);
    assert(uiLevels > 0);

    // Rounding up for multiple of 4 for pointer allignment.
    uiBytes = (uiBytes + 3) & ~3;

    // uiLevels * 3     (Levels for each: Width,Height,OffsetInBytes)
    // << 2             ( * 4 to make room for unsigned int )
    // + uiBytes        (plus the space allocated for pixels)
    // * uiFaces        (* the number of faces for this pixel data)
    m_pucPixels = 
        NiAlloc(unsigned char, ((uiLevels * 3 + 1) << 2) + uiBytes*uiFaces);
    m_puiWidth = (unsigned int*)(m_pucPixels + uiBytes*uiFaces);
    m_puiHeight = m_puiWidth + uiLevels;
    m_puiOffsetInBytes = m_puiHeight + uiLevels;
    assert(m_pucPixels != NULL);
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007322D0 XB1.2.1 0x8262B268 PC1.2 0x00901F30 PC1.1 0x007A0A30 PC1.0 0x007A0BE0 XB1.0 ?.
void NiPixelData::FreeData()
{
    NiFree(m_pucPixels);
    m_puiWidth = m_puiHeight = m_puiOffsetInBytes = 0;
    m_pucPixels = 0;
}
