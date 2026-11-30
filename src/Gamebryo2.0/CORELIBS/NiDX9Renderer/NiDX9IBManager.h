// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9IBManager.h).
#ifndef GAMEBRYO_NIDX9IBMANAGER_H
#define GAMEBRYO_NIDX9IBMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9VBManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBool.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Types.h"

// Type location src: inferred.
// CLASS NiDX9IndexBufferManager. Name src: EXE
class NiDX9IndexBufferManager : public NiRefObject
{
public:
    // Type location src: inferred.
    class NiDX9IBInfo
    {
    public:
        UInt32 m_uiIBID;                                          // 00. Name src: Gamebryo 1.2.2.6
        UInt8 m_ucIndex;                                         // 04. Name src: Gamebryo 1.2.2.6
        UInt8 m_aucPad[3];                                       // 05. Name src: inferred
        NiDX9VertexBufferManager::NiDX9VBResource* m_apkIBRes[5]; // 08. Name src: Gamebryo 1.2.2.6
    };
    typedef NiTPointerMap<UInt32, NiDX9IBInfo*> NiDX9IBInfoMap;
    // FUNCTION PC1.2.1 0x007787E0 XB1.2.1 0x825D72F8 PC1.2 0x008B9980 PC1.1 0x006DD6F0 PC1.0 0x006DD740 XB1.0 ?.
    NiDX9IndexBufferManager(void* device = 0) throw();
    // Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00778910 XB1.2.1 0x825D7438 PC1.2 0x008B9AB0 PC1.1 0x006DD490 PC1.0 0x006DD4E0 XB1.0 ?.
    virtual ~NiDX9IndexBufferManager() throw();

    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+((void)0);).
    // FUNCTION PC1.2.1 0x00778180 XB1.2.1 ? PC1.2 0x008B9320 PC1.1 - PC1.0 - XB1.0 ?.
    LPDIRECT3DINDEXBUFFER9 CreateIndexBuffer(unsigned int uiLength,
        unsigned int uiUsage, D3DFORMAT eFormat, D3DPOOL ePool,
        D3DINDEXBUFFER_DESC* pkDesc = NULL);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00778350 XB1.2.1 0x825D78B0 PC1.2 0x008B94F0 PC1.1 0x006DCFE0 PC1.0 0x006DD030 XB1.0 ?.
    LPDIRECT3DINDEXBUFFER9 ResizeTempPointConnectivity(unsigned int uiPoints,
        bool bRefill = false, unsigned int uiUsage = 0,
        D3DPOOL ePool = D3DPOOL_MANAGED);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00778500 XB1.2.1 0x825D7A80 PC1.2 0x008B96A0 PC1.1 0x006DD190 PC1.0 0x006DD1E0 XB1.0 ?.
    LPDIRECT3DINDEXBUFFER9 ResizeTempLineConnectivity(unsigned int uiPoints,
        NiBool* pbFlags, unsigned int& uiConn, unsigned int uiUsage = 0,
        D3DPOOL ePool = D3DPOOL_MANAGED);
    // Packs the triangle list into an index buffer.
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x007781F0 XB1.2.1 0x825D7788 PC1.2 0x008B9390 PC1.1 0x006DCE80 PC1.0 0x006DCED0 XB1.0 ?.
    LPDIRECT3DINDEXBUFFER9 PackBuffer(const unsigned short* pusTriList,
        unsigned int uiLength, unsigned int uiMaxLength,
        LPDIRECT3DINDEXBUFFER9 pkOldIB, unsigned int& uiIBSize,
        D3DPOOL ePool, unsigned int uiUsage);

    D3DDevicePtr m_pkD3DDevice9;                 // 08. Name src: Gamebryo 1.2.2.6
    LPDIRECT3DINDEXBUFFER9 m_pkTempPointConnIB;            // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiTempPointConnLen;           // 10. Name src: Gamebryo 1.2.2.6
    LPDIRECT3DINDEXBUFFER9 m_pkTempLineConnIB;             // 14. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiTempLineConnLen;            // 18. Name src: Gamebryo 1.2.2.6
    NiDX9IBInfoMap m_kDefaultResources;    // 1C. Name src: Gamebryo 1.2.2.6
    NiDX9IBInfoMap m_kManagedResources;    // 2C. Name src: Gamebryo 1.2.2.6
    NiDX9IBInfoMap m_kSystemMemResources;  // 3C. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiDX9IndexBufferManager; Gamebryo 2.3.0.1 / 1.2.2.6).
    enum { DX9_MAX_IBS = 5 };
    LPDIRECT3DINDEXBUFFER9 GetIndexBuffer(unsigned int uiLength, unsigned int uiUsage, D3DFORMAT eFormat, D3DPOOL ePool);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007786C0 XB1.2.1 ? PC1.2 0x008B9860 PC1.1 0x006DD360 PC1.0 0x006DD3B0 XB1.0 ?.
    void DestroyDefaultBuffers();
    NiDX9IBInfo* GetIBInfo(unsigned int uiUsage, D3DFORMAT eFormat, D3DPOOL ePool);
    NiDX9IBInfo* CreateIBInfo();
};

#endif
