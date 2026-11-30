// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A16340 XB1.2.1 ? PC1.2 0x00A063D0 PC1.1 0x009DF2D0 PC1.0 0x009CDCA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BAA888 XB1.2.1 0x82A85764 PC1.2 0x00BA4EB0 PC1.1 0x00B63B00 PC1.0 0x00B49E88 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiRenderTargetGroup, NiObject);

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009A20A0 XB1.2.1 0x82627AD8 PC1.2 0x008FF860 PC1.1 0x00771F40 PC1.0 0x007721C0 XB1.0 ?.
NiRenderTargetGroup::NiRenderTargetGroup() : m_uiNumBuffers(0),
    m_pkRendererData(NULL)
{
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A1F20 XB1.2.1 0x82627A28 PC1.2 0x008FF6E0 PC1.1 0x00771D90 PC1.0 0x00772020 XB1.0 ?.
UInt32 NiRenderTargetGroup::GetWidth(UInt32 uiIndex) const
{
    if (m_aspBuffers[uiIndex])
        return m_aspBuffers[uiIndex]->GetWidth();
    else
        return 0;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A1F40 XB1.2.1 0x82627A50 PC1.2 0x008FF700 PC1.1 0x00771DB0 PC1.0 0x00772040 XB1.0 ?.
UInt32 NiRenderTargetGroup::GetHeight(UInt32 uiIndex) const
{
    if (m_aspBuffers[uiIndex])
        return m_aspBuffers[uiIndex]->GetHeight();
    else
        return 0;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009A1F60 XB1.2.1 0x82627A78 PC1.2 0x008FF720 PC1.1 0x00771DD0 PC1.0 0x00772060 XB1.0 ?.
UInt32 NiRenderTargetGroup::GetDepthStencilWidth() const
{
    if (m_spDepthStencilBuffer)
        return m_spDepthStencilBuffer->GetWidth();
    else
        return 0;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009A1F70 XB1.2.1 0x82627A98 PC1.2 0x008FF730 PC1.1 0x00771DE0 PC1.0 0x00772070 XB1.0 ?.
UInt32 NiRenderTargetGroup::GetDepthStencilHeight() const
{
    if (m_spDepthStencilBuffer)
        return m_spDepthStencilBuffer->GetHeight();
    else
        return 0;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A1F80 XB1.2.1 0x82627C50 PC1.2 0x008FF740 PC1.1 0x00771DF0 PC1.0 0x00772080 XB1.0 ?.
const NiPixelFormat* NiRenderTargetGroup::GetPixelFormat(UInt32 uiIndex) const
{
    if (m_aspBuffers[uiIndex])
        return m_aspBuffers[uiIndex]->GetPixelFormat();
    else
        return 0;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009A1FB0 XB1.2.1 0x82627CB0 PC1.2 0x008FF770 PC1.1 0x00771E10 PC1.0 0x007720A0 XB1.0 ?.
const NiPixelFormat* NiRenderTargetGroup::GetDepthStencilPixelFormat() const
{
    if (m_spDepthStencilBuffer)
        return m_spDepthStencilBuffer->GetPixelFormat();
    else
        return 0;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 ? PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
UInt32 NiRenderTargetGroup::GetBufferCount() const
{
    return m_uiNumBuffers;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x009A1FD0 XB1.2.1 0x82627D08 PC1.2 0x008FF790 PC1.1 0x00771E30 PC1.0 0x007720C0 XB1.0 ?.
bool NiRenderTargetGroup::AttachBuffer(Ni2DBuffer* pkBuffer, UInt32 uiIndex)
{
    SetRendererData(NULL); // changed the state, must clear render data.
    assert(m_uiNumBuffers <= MAX_RENDER_BUFFERS);
    if (uiIndex < m_uiNumBuffers)
    {
        m_aspBuffers[uiIndex] = pkBuffer;
        return true;
    }
    return false;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009A2000 XB1.2.1 0x82627D70 PC1.2 0x008FF7C0 PC1.1 0x00771EA0 PC1.0 0x00772130 XB1.0 ?.
bool NiRenderTargetGroup::AttachDepthStencilBuffer(NiDepthStencilBuffer* pkDepthBuffer)
{
    SetRendererData(NULL); // changed the state, must clear render data.
    m_spDepthStencilBuffer = pkDepthBuffer;
    return true;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A2060 XB1.2.1 ? PC1.2 0x008FF820 PC1.1 0x00771EF0 PC1.0 0x00772180 XB1.0 ?.
Ni2DBuffer* NiRenderTargetGroup::GetBuffer(UInt32 uiIndex) const
{
    return m_aspBuffers[uiIndex];
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x004D9B40 XB1.2.1 0x82627AD0 PC1.2 0x004D9B40 PC1.1 0x00771F00 PC1.0 F0x007FF0E0 XB1.0 ?.
NiDepthStencilBuffer* NiRenderTargetGroup::GetDepthStencilBuffer() const
{
    return m_spDepthStencilBuffer;
}

// Gamebryo 2.3.0.1.
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiRenderTargetGroup::HasDepthStencil() const
{
    return m_spDepthStencilBuffer != NULL;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
// FUNCTION PC1.2.1 0x009A1E30 XB1.2.1 0x826279A0 PC1.2 0x008FF5E0 PC1.1 0x00771CA0 PC1.0 0x00771F30 XB1.0 ?.
void NiRenderTargetGroup::SetRendererData(RendererData* pkRendererData)
{
    delete m_pkRendererData;
    m_pkRendererData = pkRendererData;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A2070 XB1.2.1 0x82627DC8 PC1.2 0x008FF830 PC1.1 0x00771F10 PC1.0 0x00772190 XB1.0 ?.
Ni2DBuffer::RendererData* NiRenderTargetGroup::GetBufferRendererData(unsigned int uiIndex) const
{
    if (m_aspBuffers[uiIndex])
        return m_aspBuffers[uiIndex]->GetRendererData();
    else
        return 0;
}

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NULL -> 0).
// FUNCTION PC1.2.1 0x009A2090 XB1.2.1 0x82627DF0 PC1.2 0x008FF850 PC1.1 0x00771F30 PC1.0 0x007721B0 XB1.0 ?.
Ni2DBuffer::RendererData* NiRenderTargetGroup::GetDepthStencilBufferRendererData() const
{
    if (m_spDepthStencilBuffer)
        return m_spDepthStencilBuffer->GetRendererData();
    else
        return 0;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x004B2360 XB1.2.1 0x8285A2A8 PC1.2 0x004A6BB0 PC1.1 0x00771C90 PC1.0 F0x0049F7A0 XB1.0 ?.
const NiRenderTargetGroup::RendererData* NiRenderTargetGroup::GetRendererData() const
{
    return m_pkRendererData;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009A2290 XB1.2.1 0x82627FB0 PC1.2 0x008FFA50 PC1.1 0x00772110 PC1.0 0x00772390 XB1.0 ?.
void NiRenderTargetGroup::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiRenderTargetGroup::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x009A2110 XB1.2.1 0x82627F60 PC1.2 0x008FF8D0 PC1.1 0x00771FB0 PC1.0 0x00772230 XB1.0 ?.

// FUNCTION PC1.2.1 0x009A1E60 XB1.2.1 0x82627B48 PC1.2 0x008FF620 PC1.1 0x00771CE0 PC1.0 0x00771F70 XB1.0 ?.
NiRenderTargetGroup::~NiRenderTargetGroup()
{
    delete m_pkRendererData;
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A2130 XB1.2.1 0x82627E10 PC1.2 0x008FF8F0 PC1.1 0x00771FD0 PC1.0 0x00772250 XB1.0 ?.
NiRenderTargetGroup* NiRenderTargetGroup::Create(unsigned int uiNumBuffers, NiRenderer* pkRenderer)
{
    if (!pkRenderer)
        return NULL;

    if (pkRenderer->GetMaxBuffersPerRenderTargetGroup() < uiNumBuffers)
        return 0;
    if (uiNumBuffers > 4)
        return 0;

    NiRenderTargetGroup* pkRenderTargetGroup = new NiRenderTargetGroup;
    pkRenderTargetGroup->m_uiNumBuffers = uiNumBuffers;
    return pkRenderTargetGroup;
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A21D0 XB1.2.1 0x82627EA0 PC1.2 0x008FF990 PC1.1 0x00772060 PC1.0 0x007722E0 XB1.0 ?.
NiRenderTargetGroup* NiRenderTargetGroup::Create(Ni2DBuffer* pkBuffer,
    NiRenderer* pkRenderer, NiDepthStencilBuffer* pkDepthStencilBuffer)
{
    if (!pkRenderer)
        return NULL;

    if (!pkBuffer)
        return NULL;

    if (pkRenderer->GetMaxBuffersPerRenderTargetGroup() < 1)
        return NULL;

    NiRenderTargetGroup* pkRenderTargetGroup = new NiRenderTargetGroup;
    pkRenderTargetGroup->m_uiNumBuffers = 1;
    pkRenderTargetGroup->AttachBuffer(pkBuffer, 0);
    if (pkDepthStencilBuffer)
        pkRenderTargetGroup->AttachDepthStencilBuffer(pkDepthStencilBuffer);
    return pkRenderTargetGroup;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006EBA80 XB1.2.1 ? PC1.2 F0x00907DF0 PC1.1 0x00771CD0 PC1.0 0x00771F60 XB1.0 ?.
void NiRenderTargetGroup::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00731E80 XB1.2.1 ? PC1.2 F0x009744E0 PC1.1 F0x007728F0 PC1.0 F0x00772B70 XB1.0 ?.
bool NiRenderTargetGroup::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00731E80 XB1.2.1 0x826279F8 PC1.2 F0x009744E0 PC1.1 0x007728F0 PC1.0 0x00772B70 XB1.0 ?.
bool NiAVObjectPalette::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;
    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (+{; +}).
// FUNCTION PC1.2.1 F0x00731E60 XB1.2.1 ? PC1.2 F0x008FAA10 PC1.1 F0x007728D0 PC1.0 F0x00772B50 XB1.0 ?.
bool NiRenderTargetGroup::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
    {
        return false;
    }
    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiRenderTargetGroup::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}
// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiRenderTargetGroup::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
}
