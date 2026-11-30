// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiVBDynamicSet.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x007829A0 XB1.2.1 ? PC1.2 0x008C3AB0 PC1.1 0x006E7720 PC1.0 0x006E7880 XB1.0 ?.
D3DVertexBufferPtr NiVBDynamicSet::AllocateBufferSpace(UInt32 uiSize, UInt32& uiOffset, UInt32& uiFlags, bool bForceDiscard, bool bSoftwareVP)
{
    //  Make sure the block is big enough to begin with...
    if (m_uiBlockSize < uiSize)
    {
        //  It's not, release it...
        ReleaseVertexBuffer();
        //  Bump the block size. Make sure to note this in the stats tracking
        SetBlockSize(uiSize);
    }

    //  Create the vertex buffer, if needed
    if (m_pkVB == 0)
        CreateVertexBuffer(bSoftwareVP);

    assert(m_pkVB);

    //  Is there enough space in the current buffer?
    if (bForceDiscard || (m_uiBlockSize - m_uiCurrOffset) < uiSize)
    {
        //  Not enough space... tell the system to discard the old one
        uiOffset = 0;
        m_uiCurrOffset = uiSize;
        uiFlags = D3DLOCK_DISCARD;
    }
    else
    {
        //  Enough space.
        uiOffset = m_uiCurrOffset;
        m_uiCurrOffset += uiSize;

        //  Safety check...
        assert(m_uiCurrOffset <= m_uiBlockSize);

        uiFlags = D3DLOCK_NOOVERWRITE;
    }

    // DISCARD needs to be specified on the first object of the block
    if (uiOffset == 0)
        uiFlags = D3DLOCK_DISCARD;

    return m_pkVB;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiVBDynamicSet::FreeBufferSpace(D3DVertexBufferPtr pkVB)
{
    // Do nothing on DX9
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiVBDynamicSet::CreateVertexBuffer(bool softwareVP)
{
    UInt32 usage = D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY;
    if (softwareVP)
        usage |= D3DUSAGE_SOFTWAREPROCESSING;

    HRESULT d3dRet = m_pkD3DDevice->CreateVertexBuffer(m_uiBlockSize,
        usage, m_uiFVF, D3DPOOL_DEFAULT, &m_pkVB, NULL);
    if (FAILED(d3dRet))
        return;

    //  Ensure that we start at the beginning of the buffer
    m_uiCurrOffset = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiVBDynamicSet::ReleaseVertexBuffer()
{
    if (m_pkVB)
        NiD3DRenderer::ReleaseVBResource(m_pkVB);
    m_pkVB = 0;
}
