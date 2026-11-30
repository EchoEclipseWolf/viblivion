// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9IBManager.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9IBManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include <string.h>

namespace
{

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> void ComRelease(T*& object)
{
    if (!object)
        return;
    D3D_POINTER_RELEASE(object);
    object = 0;
}

}

// FUNCTION PC1.2.1 0x007787E0 XB1.2.1 0x825D72F8 PC1.2 0x008B9980 PC1.1 0x006DD6F0 PC1.0 0x006DD740 XB1.0 ?.
NiDX9IndexBufferManager::NiDX9IndexBufferManager(void* device) throw()
{
    m_pkD3DDevice9 = static_cast<D3DDevicePtr>(device);
    m_pkD3DDevice9->AddRef();
    m_pkTempPointConnIB = 0;
    m_uiTempPointConnLen = 0;
    m_pkTempLineConnIB = 0;
    m_uiTempLineConnLen = 0;

    m_kDefaultResources.RemoveAll();
    m_kManagedResources.RemoveAll();
    m_kSystemMemResources.RemoveAll();
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00778910 XB1.2.1 0x825D7438 PC1.2 0x008B9AB0 PC1.1 0x006DD490 PC1.0 0x006DD4E0 XB1.0 ?.
NiDX9IndexBufferManager::~NiDX9IndexBufferManager() throw()
{
    //  Cycle through all lists, and free the resources
    NiTMapIterator kPos;

    NiTPointerMap<unsigned int, NiDX9IBInfo*>* pkResourceMap;
    
    for (unsigned int ui = 0; ui < 3; ui++)
    {
        switch (ui)
        {
        case 0:
            pkResourceMap = &m_kDefaultResources;
            break;
        case 1:
            pkResourceMap = &m_kManagedResources;
            break;
        case 2:
            pkResourceMap = &m_kSystemMemResources;
            break;
        }
        kPos = pkResourceMap->GetFirstPos();
        while (kPos)
        {
            unsigned int uiKey;
            NiDX9IBInfo* pkIBInfo;
            pkResourceMap->GetNext(kPos, uiKey, pkIBInfo);

            //  Kill the vertex buffers...
            if (pkIBInfo)
            {
                NiDX9VertexBufferManager::NiDX9VBResource* pkIBRes;
                for (unsigned int uj = 0; uj < 5; uj++)
                {
                    pkIBRes = pkIBInfo->m_apkIBRes[uj];
                    if (pkIBRes)
                    {
                        if (pkIBRes->m_pkVB)
                            D3D_POINTER_RELEASE(pkIBRes->m_pkVB);
                        pkIBRes->ReleaseManaged();
                        delete pkIBRes;
                    }
                }
                delete pkIBInfo;
            }
        }
    }

    m_kDefaultResources.RemoveAll();
    m_kManagedResources.RemoveAll();
    m_kSystemMemResources.RemoveAll();
    
    m_pkD3DDevice9->SetIndices(0);

    if (m_pkTempPointConnIB != 0)
    {
        NiD3DRenderer::ReleaseIBResource(m_pkTempPointConnIB);
    }

    if (m_pkTempLineConnIB != 0)
    {
        NiD3DRenderer::ReleaseIBResource(m_pkTempLineConnIB);
    }

    if (m_pkD3DDevice9)
    {
        NiD3DRenderer::ReleaseDevice(m_pkD3DDevice9);
        m_pkD3DDevice9 = 0;
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007786C0 XB1.2.1 ? PC1.2 0x008B9860 PC1.1 0x006DD360 PC1.0 0x006DD3B0 XB1.0 ?.
void NiDX9IndexBufferManager::DestroyDefaultBuffers()
{
    NiTMapIterator kPos = m_kDefaultResources.GetFirstPos();
    while (kPos)
    {
        unsigned int uiKey;
        NiDX9IBInfo* pkIBInfo;
        m_kDefaultResources.GetNext(kPos, uiKey, pkIBInfo);
        if (pkIBInfo)
        {
            for (unsigned int uj = 0; uj < 5; uj++)
            {
                NiDX9VertexBufferManager::NiDX9VBResource* pkIBRes = pkIBInfo->m_apkIBRes[uj];
                if (pkIBRes)
                {
                    if (pkIBRes->m_pkVB)
                        pkIBRes->m_pkVB->Release();
                    pkIBRes->ReleaseManaged();
                    delete pkIBRes;
                }
            }
            delete pkIBInfo;
        }
    }
    m_kDefaultResources.RemoveAll();
    ComRelease(m_pkTempPointConnIB);
    ComRelease(m_pkTempLineConnIB);
}

// FUNCTION PC1.2.1 0x00778B90 XB1.2.1 0x825D7C28 PC1.2 0x008B9D30 PC1.1 0x006DD820 PC1.0 0x006DD870 XB1.0 ?.

// FUNCTION PC1.2.1 0x007787B0 XB1.2.1 ? PC1.2 0x008B9950 PC1.1 0x006DD450 PC1.0 0x006DD4A0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,unsigned int,NiDX9IndexBufferManager::NiDX9IBInfo *>;

// FUNCTION PC1.2.1 0x00778B50 XB1.2.1 ? PC1.2 0x008B9CF0 PC1.1 0x006DD6B0 PC1.0 0x006DD700 XB1.0 ?.
template class NiTPointerMap<unsigned int,NiDX9IndexBufferManager::NiDX9IBInfo *>;

extern void NiDX9Warning(const char* format, ...);

namespace
{
// Type location src: inferred.
struct IndexBufferDesc
{
    UInt32 Format;  // Name src: inferred
    UInt32 Type;  // Name src: inferred
    UInt32 Usage;  // Name src: inferred
    UInt32 Pool;  // Name src: inferred
    UInt32 Size;  // Name src: inferred
};

}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+((void)0);).
// FUNCTION PC1.2.1 0x00778180 XB1.2.1 ? PC1.2 0x008B9320 PC1.1 - PC1.0 - XB1.0 ?.
LPDIRECT3DINDEXBUFFER9 NiDX9IndexBufferManager::CreateIndexBuffer(unsigned int uiLength, unsigned int uiUsage, D3DFORMAT eFormat, D3DPOOL ePool, D3DINDEXBUFFER_DESC* pkDesc)
{
    LPDIRECT3DINDEXBUFFER9 pkIB9 = NULL;

    assert(m_pkD3DDevice9);

    HRESULT eD3dRet = m_pkD3DDevice9->CreateIndexBuffer(uiLength, uiUsage, 
        eFormat, ePool, &pkIB9, NULL);
    if (SUCCEEDED(eD3dRet))
    {
        if (pkDesc)
        {
            pkIB9->GetDesc(pkDesc);
        }

        ((void)0);
    }
    else
    {
        (NiD3DRenderer::Error)("NiDX9IndexBufferManager::CreateIndexBuffer "
            "FAILED");
        pkIB9 = NULL;
    }

    return pkIB9;
}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x007781F0 XB1.2.1 0x825D7788 PC1.2 0x008B9390 PC1.1 0x006DCE80 PC1.0 0x006DCED0 XB1.0 ?.
LPDIRECT3DINDEXBUFFER9 NiDX9IndexBufferManager::PackBuffer(const unsigned short* pusTriList, unsigned int uiLength, unsigned int uiMaxLength, LPDIRECT3DINDEXBUFFER9 pkOldIB, unsigned int& uiIBSize, D3DPOOL ePool, unsigned int uiUsage)
{
    if (m_pkD3DDevice9 == 0)
        return NULL;

    if (pusTriList == NULL)
        return NULL;

    LPDIRECT3DINDEXBUFFER9 pkD3DIB9 = NULL;
    HRESULT eD3dRet;

    //  Calculate the length
    unsigned int uiCreateSize = uiMaxLength * sizeof(unsigned short);
    unsigned int uiCopySize = uiLength * sizeof(unsigned short);
    assert(uiCreateSize >= uiCopySize);

    //  If there's an old one, see if it's compatible
    if (pkOldIB)
    {
        D3DINDEXBUFFER_DESC kIBDesc;

        memset((void*)&kIBDesc, 0, sizeof(kIBDesc));

        eD3dRet = pkOldIB->GetDesc(&kIBDesc);
        if (SUCCEEDED(eD3dRet))
        {
            if (   (kIBDesc.Format == D3DFMT_INDEX16) 
                && (kIBDesc.Type == D3DRTYPE_INDEXBUFFER) 
                && (kIBDesc.Usage == uiUsage) 
                && (kIBDesc.Pool == ePool) 
                && (kIBDesc.Size >= uiCreateSize)
               )
            {
                pkD3DIB9 = pkOldIB;
            }
        }
    }

    if (!pkD3DIB9)
    {
        pkD3DIB9 = CreateIndexBuffer(uiCreateSize, uiUsage, D3DFMT_INDEX16, 
            ePool);
        if (!pkD3DIB9)
        {
            (NiD3DRenderer::Error)("NiDX9IndexBufferManager::PackBuffer> "
                "Failed to create index buffer\n");
            return NULL;
        }
        uiIBSize = uiCreateSize;
    }

    if (pkD3DIB9 && uiCopySize > 0)
    {
        //  Lock it, pack it, unlock, return...
        void* pvData = NULL;

        eD3dRet = pkD3DIB9->Lock(0, uiCopySize, &pvData, 0);
        if (SUCCEEDED(eD3dRet))
        {
            assert(pvData);

            NiMemcpy(pvData, (const void*)pusTriList, uiCopySize);
            pkD3DIB9->Unlock();
        }
        else
        {
            (NiD3DRenderer::Error)("NiDX9IndexBufferManager::PackBuffer> "
                "Failed to lock index buffer\n");
            pkD3DIB9->Unlock();
            NiD3DRenderer::ReleaseIBResource(pkD3DIB9);
        }
    }

    return pkD3DIB9;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00778350 XB1.2.1 0x825D78B0 PC1.2 0x008B94F0 PC1.1 0x006DCFE0 PC1.0 0x006DD030 XB1.0 ?.
LPDIRECT3DINDEXBUFFER9 NiDX9IndexBufferManager::ResizeTempPointConnectivity(
    unsigned int uiPoints, bool bRefill, unsigned int uiUsage, D3DPOOL ePool)
{
    if (m_pkD3DDevice9 == 0)
        return NULL;

    if (uiPoints == 0)
        return NULL;

    LPDIRECT3DINDEXBUFFER9 pkD3DIB9 = NULL;
    LPDIRECT3DINDEXBUFFER9 pkOldIB = NULL;
    HRESULT eD3dRet;

    //  Calculate the length
    unsigned int uiSize = uiPoints * sizeof(unsigned short) * 6;

    pkOldIB = m_pkTempPointConnIB;
    //  If there's an old one, see if it's compatible
    if (pkOldIB)
    {
        D3DINDEXBUFFER_DESC kIBDesc;

        memset((void*)&kIBDesc, 0, sizeof(kIBDesc));

        eD3dRet = pkOldIB->GetDesc(&kIBDesc);
        if (SUCCEEDED(eD3dRet))
        {
            if (   (kIBDesc.Format == D3DFMT_INDEX16) 
                && (kIBDesc.Type == D3DRTYPE_INDEXBUFFER) 
                && (kIBDesc.Usage == uiUsage) 
                && (kIBDesc.Pool == ePool) 
                && (kIBDesc.Size >= uiSize)
               )
            {
                pkD3DIB9 = pkOldIB;
                //  No need to repack...
                if (!bRefill)
                    return pkD3DIB9;
            }
            else
            {
                //  Assume it's no good
                NiD3DRenderer::ReleaseIBResource(pkOldIB);
            }
        }
    }

    if (!pkD3DIB9)
    {
        pkD3DIB9 = CreateIndexBuffer(uiSize, uiUsage, 
            D3DFMT_INDEX16, ePool);
        if (!pkD3DIB9)
        {
            (NiD3DRenderer::Error)("NiDX9IndexBufferManager::"
                "ResizeTempPointConnectivity> Failed to create index "
                "buffer\n");
            return NULL;
        }
        //  Force a refill
        bRefill = true;
    }

    if (pkD3DIB9 && bRefill)
    {
        //  Lock it, pack it, unlock, return...
        void* pvData = NULL;

        eD3dRet = pkD3DIB9->Lock(0, uiSize, &pvData, 0);
        if (SUCCEEDED(eD3dRet))
        {
            unsigned short* pusTemp = (unsigned short*)pvData;
            unsigned int uiBase = 0;
            unsigned int ui;
            for (ui = 0; ui < uiPoints; ui++)
            {
                *(pusTemp++) = uiBase + 0;
                *(pusTemp++) = uiBase + 1;
                *(pusTemp++) = uiBase + 2;
                *(pusTemp++) = uiBase + 0;
                *(pusTemp++) = uiBase + 2;
                *(pusTemp++) = uiBase + 3;

                uiBase += 4;
            }
            pkD3DIB9->Unlock();
        }
        else
        {
            (NiD3DRenderer::Error)("NiDX9IndexBufferManager::PackBuffer> "
                "Failed to lock index buffer\n");
            pkD3DIB9->Unlock();
            NiD3DRenderer::ReleaseIBResource(pkD3DIB9);
            pkD3DIB9 = 0;
        }
    }

    m_pkTempPointConnIB = pkD3DIB9;
    m_uiTempPointConnLen = uiSize;
    return pkD3DIB9;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00778500 XB1.2.1 0x825D7A80 PC1.2 0x008B96A0 PC1.1 0x006DD190 PC1.0 0x006DD1E0 XB1.0 ?.
LPDIRECT3DINDEXBUFFER9 NiDX9IndexBufferManager::ResizeTempLineConnectivity(
    unsigned int uiPoints, NiBool* pbFlags, unsigned int& uiConn, 
    unsigned int uiUsage, D3DPOOL ePool)
{
    if (m_pkD3DDevice9 == 0)
        return NULL;

    if (uiPoints == 0)
        return NULL;
    if (pbFlags == 0)
        return NULL;

    LPDIRECT3DINDEXBUFFER9 pkD3DIB9 = NULL;
    LPDIRECT3DINDEXBUFFER9 pkOldIB = NULL;
    HRESULT eD3dRet;

    //  Calculate the length
    unsigned int uiSize = (uiPoints * 2 + 2) * sizeof(unsigned short);

    pkOldIB = m_pkTempLineConnIB;
    //  If there's an old one, see if it's compatible
    if (pkOldIB)
    {
        D3DINDEXBUFFER_DESC kIBDesc;

        memset((void*)&kIBDesc, 0, sizeof(kIBDesc));

        eD3dRet = pkOldIB->GetDesc(&kIBDesc);
        if (SUCCEEDED(eD3dRet))
        {
            if (   (kIBDesc.Format == D3DFMT_INDEX16) 
                && (kIBDesc.Type == D3DRTYPE_INDEXBUFFER) 
                && (kIBDesc.Usage == uiUsage) 
                && (kIBDesc.Pool == ePool) 
                && (kIBDesc.Size >= uiSize)
               )
            {
                pkD3DIB9 = pkOldIB;
            }
            else
            {
                //  Assume it's no good
                NiD3DRenderer::ReleaseIBResource(pkOldIB);
            }
        }
    }

    if (!pkD3DIB9)
    {
        pkD3DIB9 = CreateIndexBuffer(uiSize, uiUsage, 
            D3DFMT_INDEX16, ePool);
        if (!pkD3DIB9)
        {
            (NiD3DRenderer::Error)("NiDX9IndexBufferManager::"
                "ResizeTempLineConnectivity> Failed to create index "
                "buffer\n");
            return NULL;
        }
    }

    if (pkD3DIB9)
    {
        //  Lock it, pack it, unlock, return...
        void* pvData = NULL;
        uiConn = 0;

        eD3dRet = pkD3DIB9->Lock(0, uiSize, &pvData, 0);
        if (SUCCEEDED(eD3dRet))
        {
            unsigned short* pusConnTmp = (unsigned short*)pvData;
            unsigned int i;
            unsigned int uiMax = uiPoints - 1;
            for (i = 0; i < uiMax; i++)
            {
                if (*pbFlags)
                {
                    pusConnTmp[0] = (unsigned short)i;
                    pusConnTmp[1] = (unsigned short)(i+1);
                    pusConnTmp +=2;
                    uiConn +=2;
                }
                pbFlags++;
            }

            if (*pbFlags)
            {
                pusConnTmp[0] = (unsigned short)uiMax;
                pusConnTmp[1] = (unsigned short)0;
                pusConnTmp +=2;
                uiConn +=2;
            }

            pkD3DIB9->Unlock();
        }
        else
        {
            (NiD3DRenderer::Error)("NiDX9IndexBufferManager::PackBuffer> "
                "Failed to lock index buffer\n");
            pkD3DIB9->Unlock();
            NiD3DRenderer::ReleaseIBResource(pkD3DIB9);
            pkD3DIB9 = 0;
        }
    }

    m_pkTempLineConnIB = pkD3DIB9;
    m_uiTempLineConnLen = uiSize;
    return pkD3DIB9;
}

