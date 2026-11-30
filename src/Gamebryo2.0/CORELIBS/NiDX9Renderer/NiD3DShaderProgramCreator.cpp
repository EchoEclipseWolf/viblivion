// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderProgramCreator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreator.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreatorAsm.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreatorHLSL.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreatorObj.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramFactory.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/DirectX9/D3D9Device.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

// FUNCTION PC1.2.1 0x0077F220 XB1.2.1 ? PC1.2 0x008BD180 PC1.1 0x006E3EF0 PC1.0 0x006E4090 XB1.0 ?.

template <>

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTStringTemplateMap<NiTPointerMap<char const *, NiD3DShaderProgramCreator * >, NiD3DShaderProgramCreator * >::~NiTStringTemplateMap()

{

    if (m_bCopy)

    {

        for (UInt32 i = 0; i < m_uiHashSize; i++)

        {

            NiTMapItem<const char*, NiD3DShaderProgramCreator * >* pkItem = m_ppkHashTable[i];

            while (pkItem)

            {

                NiTMapItem<const char*, NiD3DShaderProgramCreator * >* save = pkItem;

                pkItem = pkItem->m_pkNext;

                delete[] (char*)save->m_key;

            }

        }

    }

}

// FUNCTION PC1.2.1 0x0077BD30 XB1.2.1 0x825D9858 PC1.2 0x008BB500 PC1.1 0x006E0A70 PC1.0 0x006E0AC0 XB1.0 ?.
namespace
{
// The base class is abstract; a concrete derived type forces its vtable (and
// scalar deleting destructor) to be emitted.
// Type location src: inferred.
struct ProgramCreatorEmit : public NiD3DShaderProgramCreator
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual unsigned int GetShaderCreationFlags() const { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void SetShaderCreationFlags(unsigned int) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual NiD3DVertexShader* CreateVertexShaderFromFile(const char*,
        const char*, const char*, const char*, NiD3DVertexDeclaration, UInt32, bool) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual NiD3DVertexShader* CreateVertexShaderFromBuffer(const void*,
        UInt32, const char*, const char*, const char*, NiD3DVertexDeclaration, UInt32, bool) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual NiD3DPixelShader* CreatePixelShaderFromFile(const char*,
        const char*, const char*, const char*) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual NiD3DPixelShader* CreatePixelShaderFromBuffer(const void*, UInt32,
        const char*, const char*, const char*) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool RecreateVertexShader(NiD3DVertexShader*) { return false; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool RecreatePixelShader(NiD3DPixelShader*) { return false; }
};
}

// GLOBAL PC1.2.1 0x00B428A8 XB1.2.1 0x82A84930 PC1.2 0x00BA3CB0 PC1.1 0x00B00EC8 PC1.0 0x00AE7248 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiD3DShaderProgramFactory* NiD3DShaderProgramFactory::ms_pkFactory;

// GLOBAL PC1.2.1 0x00B428C0 XB1.2.1 ? PC1.2 0x00BA3CC8 PC1.1 0x00B00EE0 PC1.0 0x00AE7260 XB1.0 ?. Name src: Gamebryo 1.2.2.6
D3DDevicePtr NiD3DShaderProgramCreator::ms_pkD3DDevice;

// GLOBAL PC1.2.1 0x00B428C4 XB1.2.1 ? PC1.2 0x00BA3CCC PC1.1 0x00B00EE4 PC1.0 0x00AE7264 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiD3DRenderer* NiD3DShaderProgramCreator::ms_pkD3DRenderer;

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0077F7E0 XB1.2.1 0x825E5460 PC1.2 0x008BD740 PC1.1 0x006E4740 PC1.0 0x006E48E0 XB1.0 ?.
void NiD3DShaderProgramCreator::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    ms_pkD3DRenderer = pkD3DRenderer;
    if (pkD3DRenderer)
    {
        IDirect3DDevice9* device =
            static_cast<IDirect3DDevice9*>(pkD3DRenderer->m_pkD3DDevice);
        if (ms_pkD3DDevice)
            static_cast<IDirect3DDevice9*>(ms_pkD3DDevice)->Release();
        ms_pkD3DDevice = device;
        if (device)
            device->AddRef();
    }
    else
    {
        if (ms_pkD3DDevice)
            static_cast<IDirect3DDevice9*>(ms_pkD3DDevice)->Release();
        ms_pkD3DDevice = 0;
    }
}

// GLOBAL PC1.2.1 0x00B428BC XB1.2.1 ? PC1.2 0x00BA3CC4 PC1.1 0x00B00EDC PC1.0 0x00AE725C XB1.0 ?. Name src: Gamebryo 1.2.2.6
UInt32 NiD3DShaderProgramCreator::ms_uiUniversalShaderCreationFlags;

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00783BF0 XB1.2.1 0x825EE628 PC1.2 0x008C4570 PC1.1 0x006E89A0 PC1.0 0x006E8B00 XB1.0 ?.
NiD3DVertexShaderHandle NiD3DShaderProgramCreator::CreateVertexShader(void* pvCode, NiD3DVertexDeclaration&, UInt32, void*, UInt32, bool)
{
    assert(ms_pkD3DDevice);

    NiD3DVertexShaderHandle hShader;

    HRESULT eResult = ms_pkD3DDevice->CreateVertexShader((const DWORD*)pvCode,
        &hShader);
    if (FAILED(eResult))
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed to create vertex shader\nError 0x%08x\n", eResult);
        return 0;
    }

    return hShader;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00783C30 XB1.2.1 0x825EE678 PC1.2 0x008C45B0 PC1.1 0x006E89E0 PC1.0 0x006E8B40 XB1.0 ?.
NiD3DPixelShaderHandle NiD3DShaderProgramCreator::CreatePixelShader(void* pvCode)
{
    assert(ms_pkD3DDevice);

    NiD3DPixelShaderHandle hShader;

    HRESULT eResult = ms_pkD3DDevice->CreatePixelShader((const DWORD*)pvCode, 
        &hShader);
    if (FAILED(eResult))
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed to create pixel shader\nError 0x%08x\n", eResult);
        return 0;
    }

    return hShader;}

// FUNCTION PC1.2.1 0x0077F330 XB1.2.1 ? PC1.2 0x008BD290 PC1.1 F0x006E40B0 PC1.0 0x006E4250 XB1.0 ?.
template class NiTPointerMap<char const *,NiD3DShaderProgramCreator *>;

// FUNCTION PC1.2.1 0x0077EF40 XB1.2.1 ? PC1.2 0x008BCEA0 PC1.1 F0x006E4070 PC1.0 0x006E4210 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, NiD3DShaderProgramCreator * >;

// FUNCTION PC1.2.1 0x0077F4E0 XB1.2.1 ? PC1.2 0x008BD2D0 PC1.1 0x006E4480 PC1.0 0x006E4620 XB1.0 ?.
template class NiTStringTemplateMap<NiTPointerMap<char const *, NiD3DShaderProgramCreator * >, NiD3DShaderProgramCreator * >;

template class NiTStringPointerMap<NiD3DShaderProgramCreator * >;

