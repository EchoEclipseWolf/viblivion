// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTextureCodec.h).
#ifndef GAMEBRYO_NITEXTURECODEC_H
#define GAMEBRYO_NITEXTURECODEC_H

#include "Types.h"

class NiPixelData;

// Type location src: FNV PDB.
// CLASS NiTextureCodec. Name src: Gamebryo 1.2.2.6
class NiTextureCodec
{
public:
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00734710 XB1.2.1 ? PC1.2 0x00904100 PC1.1 0x007B7F40 PC1.0 0x007B7E80 XB1.0 ?.
    NiTextureCodec();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiTextureCodec();

    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
    // FUNCTION PC1.2.1 0x00734460 XB1.2.1 0x8262DEF0 PC1.2 0x00903E50 PC1.1 0x007B7C30 PC1.0 0x007B7B70 XB1.0 ?.
    NiPixelData* ExpandCompressedData(const NiPixelData& kSrc);

protected:
    enum { DEST_PIXEL_STRIDE = 4 };

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733B70 XB1.2.1 ? PC1.2 0x00903560 PC1.1 0x007B7400 PC1.0 0x007B7340 XB1.0 ?.
    void DecodeT3AlphaBlock(UInt8* pucAlphas);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733CA0 XB1.2.1 0x8262D538 PC1.2 0x00903690 PC1.1 0x007B7520 PC1.0 0x007B7460 XB1.0 ?.
    void DecodeT5AlphaBlock(UInt8* pucAlphas);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733F90 XB1.2.1 0x8262D900 PC1.2 0x00903980 PC1.1 0x007B77E0 PC1.0 0x007B7720 XB1.0 ?.
    void DecodeColorBlock(UInt8* pucColors);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00734170 XB1.2.1 0x8262DB10 PC1.2 0x00903B60 PC1.1 0x007B7990 PC1.0 0x007B78D0 XB1.0 ?.
    void DecodeColorAlphaBlock(UInt8* pucDest);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007343E0 XB1.2.1 0x8262DE68 PC1.2 0x00903DD0 PC1.1 0x007B7BB0 PC1.0 0x007B7AF0 XB1.0 ?.
    void DecodeBlock(UInt8* pucDest, UInt32 uiCols, UInt32 uiRows);

    typedef void (NiTextureCodec::*BlockDecoder)(UInt8* destination);
    BlockDecoder m_pfnAlphaBlockDecoder; // 000. Name src: OR PDB
    BlockDecoder m_pfnColorBlockDecoder; // 004. Name src: OR PDB
    const UInt8* m_pucSrcPtr;            // 008. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiDestRowStride;            // 00C. Name src: Gamebryo 1.2.2.6
    UInt8 m_aaucExplicitAlphaLookup[256][2]; // 010. Name src: Gamebryo 1.2.2.6
};

#endif
