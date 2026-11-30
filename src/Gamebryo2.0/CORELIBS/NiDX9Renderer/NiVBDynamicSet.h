// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiVBDynamicSet.h).
#ifndef GAMEBRYO_NIVBDYNAMICSET_H
#define GAMEBRYO_NIVBDYNAMICSET_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Types.h"

// Donor: Gamebryo 2.3 CoreLibs/NiDX9Renderer/NiVBDynamicSet.{h,inl}.
// Type location src: FNV PDB.
// CLASS NiVBDynamicSet. Name src: Gamebryo 1.2.2.6
class NiVBDynamicSet
{
public:
    enum { DEFAULT_BLOCK_SIZE = 2048 };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiVBDynamicSet()
    {
        //  Free the vertex buffer, and the D3DDevice
        if (m_pkVB)
            NiD3DRenderer::ReleaseVBResource(m_pkVB);
        if (m_pkD3DDevice)
            NiD3DRenderer::ReleaseDevice(m_pkD3DDevice);
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077E0A0 XB1.2.1 ? PC1.2 0x008C0160 PC1.1 0x006E2EE0 PC1.0 0x006E3040 XB1.0 ?.
    static NiVBDynamicSet* Create(UInt32 uiBlockSize, D3DDevicePtr pkD3DDevice,
        UInt32 uiFVF, UInt32 uiIndex);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetBlockSize() const { return m_uiBlockSize; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFVF() const { return m_uiFVF; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetIndex() const { return m_uiIndex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetCurrOffset() const { return m_uiCurrOffset; }

    //  Grab a section of this buffer...
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x007829A0 XB1.2.1 ? PC1.2 0x008C3AB0 PC1.1 0x006E7720 PC1.0 0x006E7880 XB1.0 ?.
    D3DVertexBufferPtr AllocateBufferSpace(UInt32 uiSize, UInt32& uiOffset,
        UInt32& uiFlags, bool bForceDiscard = false, bool bSoftwareVP = false);

    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    void FreeBufferSpace(D3DVertexBufferPtr pkVB);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBlockSize(UInt32 blockSize)
    {
        if ((blockSize & 0x0000000f) != 0)
            blockSize = (blockSize & 0xfffffff0) + 32;
        m_uiBlockSize = blockSize;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetD3DDevice(D3DDevicePtr device)
    {
        if (m_pkD3DDevice)
            NiD3DRenderer::ReleaseDevice(m_pkD3DDevice);
        if (device)
        {
            m_pkD3DDevice = device;
            D3D_POINTER_REFERENCE(m_pkD3DDevice);
        }
        else
        {
            m_pkD3DDevice = 0;
        }
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFVF(UInt32 fvf) { m_uiFVF = fvf; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIndex(UInt32 index) { m_uiIndex = index; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CreateVertexBuffer(bool bSoftwareVP = false);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReleaseVertexBuffer();

private:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBDynamicSet();
    UInt32 m_uiIndex;                    // 00. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFVF;                      // 04. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiBlockSize;                // 08. Name src: Gamebryo 1.2.2.6
    D3DDevicePtr m_pkD3DDevice;                 // 0C. Name src: Gamebryo 1.2.2.6
    LPDIRECT3DVERTEXBUFFER9 m_pkVB;                        // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCurrOffset;               // 14. Name src: Gamebryo 1.2.2.6

public:
    static unsigned int ms_uiDefBlockSize;
    void GetStats( unsigned int& uiTotalBlockCount, unsigned int& uiTotalBlockBytesAllocated, unsigned int& uiRunningBlockCount, unsigned int& uiRunningBlockBytesAllocated, unsigned int& uiRunningChipCount, unsigned int& uiRunningChipSize);
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiVBDynamicSet::NiVBDynamicSet()
{
    m_uiIndex = 0;
    m_uiFVF = 0;
    m_uiBlockSize = 0;
    m_pkD3DDevice = 0;
    m_pkVB = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077E0A0 XB1.2.1 ? PC1.2 0x008C0160 PC1.1 0x006E2EE0 PC1.0 0x006E3040 XB1.0 ?.
inline NiVBDynamicSet* NiVBDynamicSet::Create(UInt32 uiBlockSize, D3DDevicePtr pkD3DDevice, UInt32 uiFVF, UInt32 uiIndex)
{
    NiVBDynamicSet* pkSet = new NiVBDynamicSet();
    if (pkSet)
    {
        pkSet->SetBlockSize(uiBlockSize);
        pkSet->SetD3DDevice(pkD3DDevice);
        pkSet->SetFVF(uiFVF);
        pkSet->SetIndex(uiIndex);
    }
    return pkSet;
}

#endif
