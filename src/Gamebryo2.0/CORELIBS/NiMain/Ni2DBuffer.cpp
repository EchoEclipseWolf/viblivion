// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A3A0 XB1.2.1 ? PC1.2 F0x00A06480 PC1.1 0x009DF370 PC1.0 0x009CDD40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FFC0 XB1.2.1 0x82A857E8 PC1.2 0x00BA4F08 PC1.1 0x00B63B58 PC1.0 0x00B49EE0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(Ni2DBuffer, NiObject);

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007321B0 XB1.2.1 0x826294C8 PC1.2 0x00900680 PC1.1 0x00772BF0 PC1.0 0x00772E70 XB1.0 ?.
void Ni2DBuffer::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(Ni2DBuffer::ms_RTTI.GetName()));
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00731EA0 XB1.2.1 0x82629268 PC1.2 0x00900370 PC1.1 0x00772910 PC1.0 0x00772B90 XB1.0 ?.
Ni2DBuffer::Ni2DBuffer() : m_uiWidth(0), m_uiHeight(0)
{
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
// FUNCTION PC1.2.1 0x00732050 XB1.2.1 0x82629370 PC1.2 0x00900520 PC1.1 0x00772AB0 PC1.0 0x00772D30 XB1.0 ?.
Ni2DBuffer* Ni2DBuffer::Create(UInt32 uiWidth, UInt32 uiHeight)
{
    Ni2DBuffer* pkBuffer = new Ni2DBuffer();
    pkBuffer->m_uiWidth = uiWidth;
    pkBuffer->m_uiHeight = uiHeight;
    return pkBuffer;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
// FUNCTION PC1.2.1 0x007320D0 XB1.2.1 0x826293E0 PC1.2 0x009005A0 PC1.1 0x00772B20 PC1.0 0x00772DA0 XB1.0 ?.
Ni2DBuffer* Ni2DBuffer::Create(UInt32 uiWidth, UInt32 uiHeight, RendererData* pkData)
{
    if (pkData == NULL)
        return NULL;

    const NiPixelFormat* pkFormat = pkData->GetPixelFormat();
    if (pkFormat == NULL)
        return NULL;

    Ni2DBuffer* pkBuffer = new Ni2DBuffer();
    pkBuffer->m_uiWidth = uiWidth;
    pkBuffer->m_uiHeight = uiHeight;
    pkBuffer->m_spRendererData = pkData;
    pkBuffer->SetRendererData(pkData);
    return pkBuffer;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0070BD60 XB1.2.1 ? PC1.2 F0x0089CEC0 PC1.1 F0x006C8C00 PC1.0 F0x006C8AD0 XB1.0 ?.
void Ni2DBuffer::SetRendererData(RendererData* pkRendererData)
{
    m_spRendererData = pkRendererData;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00731FB0 XB1.2.1 0x826291B8 PC1.2 0x00900480 PC1.1 0x00772A10 PC1.0 0x00772C90 XB1.0 ?.
bool Ni2DBuffer::FastCopy(Ni2DBuffer* pkDest, const NiRect<UInt32>* pkSrcRect, UInt32 uiDestX, UInt32 uiDestY) const
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (!m_spRendererData || !pkRenderer || !pkDest->m_spRendererData)
    {
        return false;
    }
    else
    {
        return pkRenderer->FastCopy(this, pkDest, pkSrcRect, uiDestX, 
            uiDestY);
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00732000 XB1.2.1 0x82629210 PC1.2 0x009004D0 PC1.1 0x00772A60 PC1.0 0x00772CE0 XB1.0 ?.
bool Ni2DBuffer::Copy(Ni2DBuffer* pkDest, const NiRect<UInt32>* pkSrcRect, const NiRect<UInt32>* pkDestRect, CopyFilterPreference ePref) const
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (!m_spRendererData || !pkRenderer || !pkDest->m_spRendererData)
    {
        return false;
    }
    else
    {
        return pkRenderer->Copy(this, pkDest, pkSrcRect, pkDestRect, 
            ePref);
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00731F80 XB1.2.1 0x82629150 PC1.2 0x00900450 PC1.1 0x007729E0 PC1.0 0x00772C60 XB1.0 ?.
bool Ni2DBuffer::CreateRendererData(const NiPixelFormat& format)
{
    if (!m_spRendererData && NiRenderer::GetRenderer() &&
        !NiRenderer::GetRenderer()->Create2DBufferRendererData(this, &format))
        return false;
    return true;
}

// FUNCTION PC1.2.1 0x00731ED0 XB1.2.1 0x826292C8 PC1.2 0x009003A0 PC1.1 0x00772940 PC1.0 0x00772BC0 XB1.0 ?.
Ni2DBuffer::~Ni2DBuffer()
{
    m_spRendererData = static_cast<RendererData*>(0);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006EBA80 XB1.2.1 0x82632738 PC1.2 F0x00907DF0 PC1.1 F0x00771CD0 PC1.0 F0x00771F60 XB1.0 ?.
void Ni2DBuffer::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
}
// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00731E40 XB1.2.1 ? PC1.2 0x00900350 PC1.1 0x007728B0 PC1.0 0x00772B30 XB1.0 ?.
void Ni2DBuffer::ResetDimensions(UInt32 uiWidth, UInt32 uiHeight)
{
    m_uiWidth = uiWidth;
    m_uiHeight = uiHeight;
}

// FUNCTION PC1.2.1 0x00732190 XB1.2.1 0x826284D0 PC1.2 0x00900660 PC1.1 0x00772BD0 PC1.0 0x00772E50 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 2.3.0.1 (+{; +}).
// FUNCTION PC1.2.1 F0x00731E60 XB1.2.1 ? PC1.2 F0x008FAA10 PC1.1 F0x007728D0 PC1.0 F0x00772B50 XB1.0 ?.
bool Ni2DBuffer::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
    {
        return false;
    }
    return true;
}
// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00731E80 XB1.2.1 ? PC1.2 F0x009744E0 PC1.1 F0x007728F0 PC1.0 F0x00772B70 XB1.0 ?.
bool Ni2DBuffer::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;
    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void Ni2DBuffer::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}
// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void Ni2DBuffer::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
}
