// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9TextureManager.h).
#ifndef GAMEBRYO_NIDX9TEXTUREMANAGER_H
#define GAMEBRYO_NIDX9TEXTUREMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "SDK/DirectX9/D3D9Device.h"
#include "Types.h"

class NiDX9Renderer;
class NiTexture;

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiDX9TextureManager. Name src: EXE
class NiDX9TextureManager : public NiRefObject
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9TextureManager() {}
    // Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077ABF0 XB1.2.1 0x825D8C40 PC1.2 0x008BA3A0 PC1.1 0x006DFA10 PC1.0 0x006DFA50 XB1.0 ?.
    NiDX9TextureManager(NiDX9Renderer* pkRenderer);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) inline virtual ~NiDX9TextureManager()
    {
        m_pkD3DDevice9->Release();
        m_pkD3DDevice9 = 0;
    }
    // Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077AC30 XB1.2.1 ? PC1.2 0x008BA3E0 PC1.1 0x006DFA50 PC1.0 0x006DFA90 XB1.0 ?.
    virtual UInt32 GetTexture(UInt32 width, UInt32 height, UInt32 levels,
        UInt32 usage, UInt32 format, UInt32 pool);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077AC90 XB1.2.1 0x825D8D88 PC1.2 0x008BA440 PC1.1 0x006DFAA0 PC1.0 0x006DFAE0 XB1.0 ?.
    virtual D3DBaseTexturePtr PrepareTextureForRendering(NiTexture* texture,
        bool* pbChanged, bool* pbMipmap, bool* pbNonPow2);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x0077AE10 XB1.2.1 0x825D8FA0 PC1.2 0x008BA5C0 PC1.1 0x006DFC10 PC1.0 0x006DFC50 XB1.0 ?.
    virtual bool PrecacheTexture(NiTexture* pkIm, bool bForceLoad, bool bLocked);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077AEE0 XB1.2.1 ? PC1.2 0x008BA690 PC1.1 0x006DFCE0 PC1.0 0x006DFD20 XB1.0 ?.
    virtual UInt32 GetFormatFromTexture(NiTexture* texture);

    IDirect3DDevice9* m_pkD3DDevice9;  // 08. Name src: Gamebryo 1.2.2.6
    NiDX9Renderer* m_pkRenderer;      // 0C. Name src: Gamebryo 1.2.2.6
};

#endif
