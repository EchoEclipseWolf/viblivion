// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTGAReader.h).
#ifndef GAMEBRYO_NITGAREADER_H
#define GAMEBRYO_NITGAREADER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPalette.h"

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiTGAReader. Name src: EXE
class NiTGAReader : public NiImageReader
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00734B00 XB1.2.1 0x8262E500 PC1.2 0x009044F0 PC1.1 0x007B82E0 PC1.0 0x007B8220 XB1.0 ?.
    NiTGAReader();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007B7FD0 PC1.0 0x007B7F10 XB1.0 ?.
    virtual ~NiTGAReader();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00734AC0 XB1.2.1 0x8262E4A0 PC1.2 0x009044B0 PC1.1 0x007B82A0 PC1.0 0x007B81E0 XB1.0 ?.
    virtual bool CanReadFile(const char* pcFileExtension) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007354B0 XB1.2.1 0x8262F080 PC1.2 0x00904E70 PC1.1 0x007B8CD0 PC1.0 0x007B8C10 XB1.0 ?.
    virtual NiPixelData* ReadFile(NiFile& kIst, NiPixelData* pkOptDest);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00735090 XB1.2.1 0x8262EB00 PC1.2 0x00904A50 PC1.1 0x007B88A0 PC1.0 0x007B87E0 XB1.0 ?.
    virtual bool ReadHeader(NiFile& kIst, UInt32& uiWidth, UInt32& uiHeight,
        NiPixelFormat& kFormat, bool& bMipmap, UInt32& uiFaces);

private:
    typedef void (NiTGAReader::*Unpacker)(UInt8*, UInt8*);
protected:
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00734CB0 XB1.2.1 0x8262E650 PC1.2 0x00904670 PC1.1 0x007B8430 PC1.0 0x007B8370 XB1.0 ?.
    void LoadRLERow(NiFile& kIst, UInt8* pucDest, UInt32 uiDestSize);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x007347E0 XB1.2.1 ? PC1.2 0x009041D0 PC1.1 0x007B8010 PC1.0 0x007B7F50 XB1.0 ?.
    void Unpack4BitSourceRowPal(UInt8* pucSrc, UInt8* pucDest);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00734830 XB1.2.1 ? PC1.2 0x00904220 PC1.1 0x007B8050 PC1.0 0x007B7F90 XB1.0 ?.
    void Unpack8BitSourceRowPal(UInt8* pucSrc, UInt8* pucDest);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00734870 XB1.2.1 ? PC1.2 0x00904260 PC1.1 0x007B8090 PC1.0 0x007B7FD0 XB1.0 ?.
    void Unpack8BitSourceRowGray(UInt8* pucSrc, UInt8* pucDest);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007348B0 XB1.2.1 ? PC1.2 0x009042A0 PC1.1 0x007B80D0 PC1.0 0x007B8010 XB1.0 ?.
    void Unpack16BitSourceRowRGB(UInt8* pucSrc, UInt8* pucDest);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00734920 XB1.2.1 ? PC1.2 0x00904310 PC1.1 0x007B8130 PC1.0 0x007B8070 XB1.0 ?.
    void Unpack16BitSourceRowIndexed(UInt8* pucSrc, UInt8* pucDest);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00734990 XB1.2.1 ? PC1.2 0x00904380 PC1.1 0x007B81A0 PC1.0 0x007B80E0 XB1.0 ?.
    void Unpack16BitSourceRowIndexedAlpha(UInt8* pucSrc, UInt8* pucDest);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00734A10 XB1.2.1 ? PC1.2 0x00904400 PC1.1 0x007B8210 PC1.0 0x007B8150 XB1.0 ?.
    void Unpack24BitSourceRow(UInt8* pucSrc, UInt8* pucDest);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00734A60 XB1.2.1 ? PC1.2 0x00904450 PC1.1 0x007B8250 PC1.0 0x007B8190 XB1.0 ?.
    void Unpack32BitSourceRow(UInt8* pucSrc, UInt8* pucDest);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00734E10 XB1.2.1 0x8262E7C8 PC1.2 0x009047D0 PC1.1 0x007B85A0 PC1.0 0x007B84E0 XB1.0 ?.
    void GetColormap(NiFile& file);

protected:
    UInt8 m_ucIDLength;          // 100. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucCoMapType;         // 101. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucImgType;           // 102. Name src: Gamebryo 1.2.2.6
    UInt16 m_usMinPalIndex;      // 104. Name src: Gamebryo 1.2.2.6
    UInt16 m_usPalLength;        // 106. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucCoSize;            // 108. Name src: Gamebryo 1.2.2.6
    UInt16 m_usXOrigin;          // 10A. Name src: Gamebryo 1.2.2.6
    UInt16 m_usYOrigin;          // 10C. Name src: Gamebryo 1.2.2.6
    UInt16 m_usWidth;            // 10E. Name src: Gamebryo 1.2.2.6
    UInt16 m_usHeight;           // 110. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucPixelSize;         // 112. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucAttBits;           // 113. Name src: Gamebryo 1.2.2.6
    UInt8 m_uiBytesPerPixel;     // 114. Name src: Gamebryo 1.2.2.6
    bool m_bAlpha;               // 115. Name src: Gamebryo 1.2.2.6
    bool m_bColormapped;         // 116. Name src: Gamebryo 1.2.2.6
    bool m_bFlipVert;            // 117. Name src: Gamebryo 1.2.2.6
    bool m_bRLE;                 // 118. Name src: Gamebryo 1.2.2.6
    NiPixelFormat m_kFormat;     // 11C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRawDataMax;       // 160. Name src: Gamebryo 1.2.2.6
    UInt8* m_pucRawData;         // 164. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiColorMapMax;      // 168. Name src: Gamebryo 1.2.2.6
    NiPalette::PaletteEntry* m_pkColorMap; // 16C. Name src: Gamebryo 1.2.2.6
    Unpacker m_pfnUnpacker;      // 170. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRLECount;         // 174. Name src: Gamebryo 1.2.2.6
    bool m_bRLEncodedRun;        // 178. Name src: Gamebryo 1.2.2.6
    UInt8 m_aucRLEBits[4];       // 179. Name src: Gamebryo 1.2.2.6
public:
    typedef void (NiTGAReader::*Unpacker)(unsigned char*, unsigned char*);
public:
    enum
    {
        MAXCOLORS = 16384,
    };
public:
    enum
    {
        TGA_Map = 1,
        TGA_RGB = 2,
        TGA_Mono = 3,
        TGA_RLEMap = 9,
        TGA_RLERGB = 10,
        TGA_RLEMono = 11,
    };
};

#endif
