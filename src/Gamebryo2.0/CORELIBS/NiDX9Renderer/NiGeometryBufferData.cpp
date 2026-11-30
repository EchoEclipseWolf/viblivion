// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiGeometryBufferData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"

// Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00778110 XB1.2.1 0x825D54E0 PC1.2 0x008B92B0 PC1.1 0x006DCE10 PC1.0 0x006DCE60 XB1.0 ?.
NiGeometryBufferData::~NiGeometryBufferData()
{
    if (m_pkGeometryGroup)
    {
        for (unsigned int i = 0; i < m_uiStreamCount; i++)
            m_pkGeometryGroup->ReleaseChip(this, i);
    }

    RemoveIB();

    NiFree(m_ppkVBChip);
    NiFree(m_puiVertexStride);

    if (m_hDeclaration)
    {
        NiD3DRenderer::ReleaseVertexDecl(m_hDeclaration);
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00777F10 XB1.2.1 0x825D5238 PC1.2 0x008B90B0 PC1.1 0x006DCC20 PC1.0 0x006DCC70 XB1.0 ?.
bool NiGeometryBufferData::IsVBChipValid() const
{
    if (m_uiStreamCount == 0)
        return false;

    for (unsigned int i = 0; i < m_uiStreamCount; i++)
    {
        if (m_ppkVBChip[i] == NULL || 
            m_ppkVBChip[i]->GetVB() == NULL)
        {
            return false;
        }
    }
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00777F70 XB1.2.1 0x825D52E0 PC1.2 0x008B9110 PC1.1 0x006DCC80 PC1.0 0x006DCCD0 XB1.0 ?.
void NiGeometryBufferData::SetStreamCount(UInt32 uiStreamCount)
{
    if (uiStreamCount == m_uiStreamCount)
        return;

    assert(uiStreamCount > 0);

    NiVBChip** ppkVBChip = new NiVBChip*[uiStreamCount];
    unsigned int* puiVertexStride = new unsigned int[uiStreamCount];
    if (uiStreamCount < m_uiStreamCount)
    {
        memcpy(ppkVBChip, m_ppkVBChip, uiStreamCount * sizeof(*ppkVBChip));
        memcpy(puiVertexStride, m_puiVertexStride, 
            uiStreamCount * sizeof(*puiVertexStride));
        if (m_pkGeometryGroup)
        {
            for (unsigned int i = uiStreamCount; i < m_uiStreamCount; i++)
                m_pkGeometryGroup->ReleaseChip(this, i);
        }
    }
    else
    {
        memcpy(ppkVBChip, m_ppkVBChip, m_uiStreamCount * sizeof(*ppkVBChip));
        memcpy(puiVertexStride, m_puiVertexStride, 
            m_uiStreamCount * sizeof(*puiVertexStride));
        memset(ppkVBChip + m_uiStreamCount, 0, 
            (uiStreamCount - m_uiStreamCount) * sizeof(*ppkVBChip)); 
        memset(puiVertexStride + m_uiStreamCount, 0, 
            (uiStreamCount - m_uiStreamCount) * sizeof(*puiVertexStride)); 
    }

    delete[] m_ppkVBChip;
    NiFree(m_puiVertexStride);
    m_ppkVBChip = ppkVBChip;
    m_puiVertexStride = puiVertexStride;
    m_uiStreamCount = uiStreamCount;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007780A0 XB1.2.1 0x825D5430 PC1.2 0x008B9240 PC1.1 0x006DCDA0 PC1.0 0x006DCDF0 XB1.0 ?.
void NiGeometryBufferData::SetFVF(unsigned int uiFVF)
{
    m_uiFVF = uiFVF;
    if (m_hDeclaration)
    {
        NiD3DRenderer::ReleaseVertexDecl(m_hDeclaration);
        m_hDeclaration = NULL;
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007780D0 XB1.2.1 0x825D5478 PC1.2 0x008B9270 PC1.1 0x006DCDD0 PC1.0 0x006DCE20 XB1.0 ?.
void NiGeometryBufferData::SetVertexDeclaration(NiD3DVertexDeclaration hDecl)
{
    if (hDecl != m_hDeclaration)
    {
        if (m_hDeclaration)
        {
            NiD3DRenderer::ReleaseVertexDecl(m_hDeclaration);
        }

        m_hDeclaration = hDecl;

        if (m_hDeclaration)
        {
            D3D_POINTER_REFERENCE(m_hDeclaration);
        }
    }
    m_uiFVF = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00777F40 XB1.2.1 0x825D5290 PC1.2 0x008B90E0 PC1.1 0x006DCC60 PC1.0 0x006DCCB0 XB1.0 ?.
void NiGeometryBufferData::RemoveIB()
{
    m_uiIBSize = 0;
    if (m_pkIB)
    {
        NiD3DRenderer::ReleaseIBResource(m_pkIB);
        m_pkIB = NULL;
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiGeometryBufferData::ContainsVertexData(UInt32) const
{
    return m_uiVertCount != 0;
}
