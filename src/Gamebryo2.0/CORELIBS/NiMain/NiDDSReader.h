// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDDSReader.h).
#ifndef GAMEBRYO_NIDDSREADER_H
#define GAMEBRYO_NIDDSREADER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"

// Type location src: FNV PDB.
// CLASS NiDDSReader. Name src: EXE
class NiDDSReader : public NiImageReader
{
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00736360 XB1.2.1 0x82630088 PC1.2 0x00905D50 PC1.1 0x007B9B50 PC1.0 0x007B9A90 XB1.0 ?.
    NiDDSReader();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiDDSReader();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007362A0 XB1.2.1 0x8262FFC0 PC1.2 0x00905C90 PC1.1 0x007B9A90 PC1.0 0x007B99D0 XB1.0 ?.
    virtual bool CanReadFile(const char* pcFileExtension) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00737330 XB1.2.1 0x82631410 PC1.2 0x00906D20 PC1.1 0x007BAB90 PC1.0 0x007BAAD0 XB1.0 ?.
    virtual NiPixelData* ReadFile(NiFile& kIst, NiPixelData* pkOptDest);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007363F0 XB1.2.1 0x826300F8 PC1.2 0x00905DE0 PC1.1 0x007B9BD0 PC1.0 0x007B9B10 XB1.0 ?.
    virtual bool ReadHeader(NiFile& kIst, UInt32& uiWidth, UInt32& uiHeight,
        NiPixelFormat& kFormat, bool& bMipmap, UInt32& uiFaces);

protected:
    UInt32 m_uiHeight;                 // 100. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiWidth;                  // 104. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMipmapLevels;           // 108. Name src: Gamebryo 1.2.2.6
    bool m_bIsEndianConverted;                // 10C (cleared by ReadHeader). Name src: OR PDB
    NiPixelFormat m_kOriginalFormat;   // 110. Name src: Gamebryo 2.3.0.1

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007362C0 XB1.2.1 ? PC1.2 0x00905CB0 PC1.1 0x007B9AB0 PC1.0 0x007B99F0 XB1.0 ?.
    bool ValidateRGBABitmasks(UInt32 uiRedMask, UInt32 uiGreenMask,
        UInt32 uiBlueMask, UInt32 uiAlphaMask, UInt32 uiBitsPerPixel);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007362E0 XB1.2.1 0x8262FFF8 PC1.2 0x00905CD0 PC1.1 0x007B9AD0 PC1.0 0x007B9A10 XB1.0 ?.
    NiPixelFormat ComputeFinalFormat(NiPixelFormat source);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 RemapFace(UInt32 uiDDSFace);
    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00736950 XB1.2.1 0x826308C0 PC1.2 0x00906340 PC1.1 0x007BA100 PC1.0 0x007BA040 XB1.0 ?.
    static void Read24Bit(NiFile& kIst, NiPixelData* pkDest,
        NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt,
        UInt32 uiMipMapIdx, UInt32 uiFaceIdx, bool bIsEndianConverted);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00736A20 XB1.2.1 0x826309D8 PC1.2 0x00906410 PC1.1 0x007BA1C0 PC1.0 0x007BA100 XB1.0 ?.
    static void Read32Bit(NiFile& kIst, NiPixelData* pkDest,
        NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt,
        UInt32 uiMipMapIdx, UInt32 uiFaceIdx, bool bIsEndianConverted);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00736EB0 XB1.2.1 0x82630F00 PC1.2 0x009068A0 PC1.1 0x007BA6E0 PC1.0 0x007BA620 XB1.0 ?.
    static void Read16Bit(NiFile& kIst, NiPixelData* pkDest,
        NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt,
        UInt32 uiMipMapIdx, UInt32 uiFaceIdx, bool bIsEndianConverted);
public:
    enum
    {
        NI_ALPHAPIXELS = 1,
        NI_FOURCC = 4,
        NI_RGB = 64,
    };
public:
    enum
    {
        NI_DDS = 542327876,
    };
public:
    enum
    {
        NI_DDSCAPS2_CUBEMAP = 512,
        NI_DDSCAPS2_CUBEMAP_POSITIVEX = 1024,
        NI_DDSCAPS2_CUBEMAP_NEGATIVEX = 2048,
        NI_DDSCAPS2_CUBEMAP_POSITIVEY = 4096,
        NI_DDSCAPS2_CUBEMAP_NEGATIVEY = 8192,
        NI_DDSCAPS2_CUBEMAP_POSITIVEZ = 16384,
        NI_DDSCAPS2_CUBEMAP_NEGATIVEZ = 32768,
        NI_DDSCAPS2_VOLUME = 2097152,
    };
public:
    enum
    {
        NI_DDSCAPS_COMPLEX = 8,
        NI_DDSCAPS_TEXTURE = 4096,
        NI_DDSCAPS_MIPMAP = 4194304,
    };
public:
    enum
    {
        NI_DDSD_CAPS = 1,
        NI_DDSD_HEIGHT = 2,
        NI_DDSD_WIDTH = 4,
        NI_DDSD_PIXELFORMAT = 4096,
        NI_DDSD_LINEARSIZE = 524288,
        NI_DDSD_DEPTH = 8388608,
    };
public:
    enum
    {
        NI_DXTC1 = 827611204,
        NI_DXTC3 = 861165636,
        NI_DXTC5 = 894720068,
        NI_R16 = 111,
        NI_RG32 = 112,
        NI_RGBA64 = 113,
        NI_R32 = 114,
        NI_RG64 = 115,
        NI_RGBA128 = 116,
    };
};

#endif
