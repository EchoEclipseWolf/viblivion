// File src: FNV PDB (d:/_fallout3/platforms/common/code/gamebryo2.2/corelibs/nimain/nirenderedcubemap.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "BSShader/BSTextureManager.h"

// INIT PC1.2.1 0x00A16320 XB1.2.1 ? PC1.2 0x00A06380 PC1.1 0x009DF2B0 PC1.0 0x009CDC80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BAA880 XB1.2.1 0x82AEF1C0 PC1.2 0x00BA4E9C PC1.1 0x00B63AF8 PC1.0 0x00B49E80 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiRenderedCubeMap, NiRenderedTexture);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00700FC0 XB1.2.1 0x825EFD30 PC1.2 0x00974470 PC1.1 0x00777E40 PC1.0 0x007780D0 XB1.0 ?.
void NiRenderedCubeMap::LoadBinary(NiStream& stream)
{
    NiObjectNET::LoadBinary(stream);
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x009A1B90 XB1.2.1 ? PC1.2 0x008FED00 PC1.1 0x00771A10 PC1.0 0x00771CB0 XB1.0 ?.
UInt32 NiRenderedCubeMap::GetWidth() const
{
    assert(m_aspFaceBuffers[0]);
    return m_aspFaceBuffers[0]->GetWidth();
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x009A1BA0 XB1.2.1 ? PC1.2 F0x008CC390 PC1.1 0x00771A20 PC1.0 0x00771CC0 XB1.0 ?.
UInt32 NiRenderedCubeMap::GetHeight() const
{
    assert(m_aspFaceBuffers[0]);
    return m_aspFaceBuffers[0]->GetHeight();
}

// FUNCTION PC1.2.1 0x009A1C50 XB1.2.1 ? PC1.2 0x008FEDC0 PC1.1 0x00771AD0 PC1.0 0x00771D70 XB1.0 ?.
void EmitNiRenderedCubeMapDtor(NiRenderedCubeMap* apThis)
{
    apThis->NiRenderedCubeMap::~NiRenderedCubeMap();
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A1BB0 XB1.2.1 ? PC1.2 0x008FED20 PC1.1 0x00771A30 PC1.0 0x00771CD0 XB1.0 ?.
NiRenderedCubeMap::NiRenderedCubeMap()
{
    m_eFace = FACE_POS_X;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool NiIsPowerOf2(unsigned int uiI)
{
    if (!uiI)
        return false;

    return (uiI & (uiI - 1)) == 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A1CE0 XB1.2.1 0x829D9CF0 PC1.2 0x008FEE50 PC1.1 0x00771B30 PC1.0 0x00771DD0 XB1.0 ?.
NiRenderedCubeMap* NiRenderedCubeMap::Create(UInt32 uiSize, NiRenderer* apkRenderer, FormatPrefs& kPrefs)
{
    if (!(apkRenderer && NiIsPowerOf2(uiSize)))
        return NULL;

    NiRenderedCubeMap* pkThis = new NiRenderedCubeMap;
    pkThis->m_kFormatPrefs = kPrefs;
    for (unsigned int ui = 0; ui < FACE_NUM; ui++)
    {
        pkThis->m_aspFaceBuffers[ui] = Ni2DBuffer::Create(uiSize, uiSize);
    }
    pkThis->m_ucUnrecovered34 = NiRenderedTexture::bStaticRenderedTexture;
    pkThis->m_uiUnrecovered38 = g_uiRenderedTextureD3DFormat;
    pkThis->m_ucUnrecovered3C = g_ucRenderedTextureDefaultFormat;

    if (!apkRenderer->CreateRenderedCubeMapRendererData(pkThis))
    {
        delete pkThis;
        return NULL;
    }
    return pkThis;
}

// FUNCTION PC1.2.1 0x009A1CC0 XB1.2.1 ? PC1.2 0x008FEE30 PC1.1 0x00771AB0 PC1.0 0x00771D50 XB1.0 ?.
