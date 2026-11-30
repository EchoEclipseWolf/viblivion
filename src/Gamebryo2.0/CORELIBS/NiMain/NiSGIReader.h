// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSGIReader.h).
#ifndef GAMEBRYO_NISGIREADER_H
#define GAMEBRYO_NISGIREADER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include <stddef.h>

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiSGIReader. Name src: EXE
class NiSGIReader : public NiImageReader
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00735990 XB1.2.1 0x8262F640 PC1.2 0x00905350 PC1.1 0x007B91A0 PC1.0 0x007B90E0 XB1.0 ?.
    NiSGIReader();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiSGIReader();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00735920 XB1.2.1 0x8262F598 PC1.2 0x009052E0 PC1.1 0x007B9130 PC1.0 0x007B9070 XB1.0 ?.
    virtual bool CanReadFile(const char* pFileExtension) const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x00735CD0 XB1.2.1 0x8262FA08 PC1.2 0x009056C0 PC1.1 0x007B94C0 PC1.0 0x007B9400 XB1.0 ?.
    virtual NiPixelData* ReadFile(NiFile& ist, NiPixelData* pOptDest);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00735A70 XB1.2.1 0x8262F6C0 PC1.2 0x00905460 PC1.1 0x007B9270 PC1.0 0x007B91B0 XB1.0 ?.
    virtual bool ReadHeader(NiFile& ist, UInt32& uiWidth, UInt32& uiHeight,
        NiPixelFormat& kFormat, bool& bMipmap, UInt32& uiFaces);

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00735800 XB1.2.1 ? PC1.2 0x009051C0 PC1.1 0x007B9030 PC1.0 0x007B8F70 XB1.0 ?.
    void ProcessRLERowByte(UInt8* pOutputImageData, UInt8* pInputImageData, SInt32 iImageStep);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00735890 XB1.2.1 ? PC1.2 0x00905250 PC1.1 0x007B90B0 PC1.0 0x007B8FF0 XB1.0 ?.
    void ProcessRLERowWord(UInt8* pOutputImageData, UInt8* pInputImageData, SInt32 iImageStep);

    UInt16 m_usWidth;              // 100. Name src: Gamebryo 1.2.2.6
    UInt16 m_usHeight;             // 102. Name src: Gamebryo 1.2.2.6
    UInt16 m_usDepth;              // 104. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucBytesPerComponent;   // 106. Name src: Gamebryo 1.2.2.6
    bool m_bRLE;                   // 107. Name src: Gamebryo 1.2.2.6
    NiPixelFormat m_kFormat;       // 108. Name src: Gamebryo 1.2.2.6
public:
    enum
    {
        SGI_MAGIC = 474,
    };
public:
    enum
    {
        SGI_VERBATIM = 0,
        SGI_RLE = 1,
    };
};

#endif
