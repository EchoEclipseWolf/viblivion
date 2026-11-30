// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h).
#ifndef GAMEBRYO_NIDEPTHSTENCILBUFFER_H
#define GAMEBRYO_NIDEPTHSTENCILBUFFER_H

#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"

class NiRenderer;

// Type location src: FNV PDB.
// CLASS NiDepthStencilBuffer. Name src: EXE
class NiDepthStencilBuffer : public Ni2DBuffer
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070BC60 XB1.2.1 ? PC1.2 0x008D73C0 PC1.1 0x00702A10 PC1.0 0x00702C70 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00702A20 PC1.0 0x00702C80 XB1.0 ?.
    virtual ~NiDepthStencilBuffer();
protected:
    NiDepthStencilBuffer();

public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0070BC70 XB1.2.1 0x826280D8 PC1.2 0x008D73D0 PC1.1 0x00702A60 PC1.0 0x00702CC0 XB1.0 ?.
    static NiDepthStencilBuffer* Create(UInt32 width, UInt32 height,
        NiRenderer* renderer, const NiPixelFormat& format);
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0070BE00 XB1.2.1 0x826281E8 PC1.2 0x008D7510 PC1.1 0x00702B70 PC1.0 0x00702DD0 XB1.0 ?.
    static NiDepthStencilBuffer* CreateCompatible(Ni2DBuffer* pkBuffer,
        NiRenderer* apkRenderer);
    // Name & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0070BE70 XB1.2.1 0x82628290 PC1.2 0x008D7580 PC1.1 0x00702BD0 PC1.0 0x00702E30 XB1.0 ?.
    static NiDepthStencilBuffer* Create(UInt32 width, UInt32 height,
        RendererData* rendererData);

    UInt32 ulDepthStencilMemorySize; // 14. Name src: OR PDB
};

extern UInt32 g_uiDepthStencilMemory;

#endif
