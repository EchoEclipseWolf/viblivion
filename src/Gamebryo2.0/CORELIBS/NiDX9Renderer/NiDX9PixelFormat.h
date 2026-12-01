// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9PixelFormat.h).
#ifndef GAMEBRYO_NIDX9PIXELFORMAT_H
#define GAMEBRYO_NIDX9PIXELFORMAT_H

#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiDX9PixelFormat. Name src: Gamebryo 1.2.2.6
class NiDX9PixelFormat
{
public:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x0076BEF0 XB1.2.1 0x825C0AD8 PC1.2 0x008A4F00 PC1.1 0x006D0BA0 PC1.0 0x006D0B70 XB1.0 ?.
    static SInt32 DetermineD3DFormat(const NiPixelFormat& kDesc);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
    // FUNCTION PC1.2.1 0x0076C6D0 XB1.2.1 0x825C1660 PC1.2 0x008A56E0 PC1.1 0x006D1380 PC1.0 0x006D1350 XB1.0 ?.
    static NiPixelFormat* CreateFromD3DFormat(SInt32 format);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076C3B0 XB1.2.1 ? PC1.2 0x008A53C0 PC1.1 0x006D1060 PC1.0 0x006D1030 XB1.0 ?.
    static void InitFromD3DFormat(SInt32 format, NiPixelFormat& result);

public:
    // Donor API declarations (NiDX9PixelFormat; Gamebryo 2.3.0.1 / 1.2.2.6).
    unsigned int GetExtraData() const;
    void SetExtraData(unsigned int uiExtraData);
    D3DFORMAT GetD3DFormat() const;
    void SetD3DFormat(D3DFORMAT eD3DFmt);
};

#endif
