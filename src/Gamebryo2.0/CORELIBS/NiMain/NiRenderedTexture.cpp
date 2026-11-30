// File src: FNV PDB (d:/_fallout3/platforms/common/code/gamebryo2.2/corelibs/nimain/nirenderedtexture.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "BSShader/BSTextureManager.h"

// INIT PC1.2.1 0x00A0A160 XB1.2.1 ? PC1.2 0x00A06170 PC1.1 0x009DDA00 PC1.0 0x009CC3B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FF04 XB1.2.1 ? PC1.2 0x00BA4E04 PC1.1 0x00B63410 PC1.0 0x00B49790 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiRenderedTexture, NiTexture);

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0072A990 XB1.2.1 ? PC1.2 0x008F6350 PC1.1 0x0074BCF0 PC1.0 0x0074BD90 XB1.0 ?.
UInt32 NiRenderedTexture::GetWidth() const
{
    if (m_spBuffer)
        return m_spBuffer->GetWidth();
    else
        return 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0072A9A0 XB1.2.1 ? PC1.2 F0x008CC390 PC1.1 0x0074BD10 PC1.0 0x0074BDB0 XB1.0 ?.
UInt32 NiRenderedTexture::GetHeight() const
{
    if (m_spBuffer)
        return m_spBuffer->GetHeight();
    else
        return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool NiIsPowerOf2(unsigned int uiI)
{
    if (!uiI)
        return false;

    return (uiI & (uiI - 1)) == 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0072A9B0 XB1.2.1 0x826210D8 PC1.2 0x008F6370 PC1.1 0x0074BD30 PC1.0 0x0074BDD0 XB1.0 ?.
NiRenderedTexture* NiRenderedTexture::Create(UInt32 uiWidth, UInt32 uiHeight, NiRenderer* pkRenderer, FormatPrefs& kPrefs)
{
    if (!pkRenderer)
        return 0;
    if (!(NiIsPowerOf2(uiWidth) && NiIsPowerOf2(uiHeight)) &&
        !(pkRenderer->GetFlags() & 8) && !(pkRenderer->GetFlags() & 4))
        return 0;
    NiRenderedTexture* pkThis = new NiRenderedTexture;
    pkThis->m_kFormatPrefs = kPrefs;
    pkThis->m_spBuffer = Ni2DBuffer::Create(uiWidth, uiHeight);
    pkThis->m_ucUnrecovered34 = NiRenderedTexture::bStaticRenderedTexture;
    pkThis->m_uiUnrecovered38 = g_uiRenderedTextureD3DFormat;
    pkThis->m_ucUnrecovered3C = g_ucRenderedTextureDefaultFormat;
    if (!pkRenderer->CreateRenderedTextureRendererData(pkThis))
    {
        delete pkThis;
        return NULL;
    }

    return pkThis;
}
