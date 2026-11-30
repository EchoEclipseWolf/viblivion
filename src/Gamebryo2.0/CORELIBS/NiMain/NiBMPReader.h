// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBMPReader.h).
#ifndef GAMEBRYO_NIBMPREADER_H
#define GAMEBRYO_NIBMPREADER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiBMPReader. Name src: EXE
class NiBMPReader : public NiImageReader
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00737750 XB1.2.1 0x82631850 PC1.2 0x00907140 PC1.1 0x007BAFA0 PC1.0 0x007BAF00 XB1.0 ?.
    NiBMPReader();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiBMPReader();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00737730 XB1.2.1 0x82631818 PC1.2 0x00907120 PC1.1 0x007BAF80 PC1.0 0x007BAEE0 XB1.0 ?.
    virtual bool CanReadFile(const char* pcFileExtension) const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new; NIASSERT -> assert; NIASSERT -> assert; NiNew -> new).
    // FUNCTION PC1.2.1 0x00737B60 XB1.2.1 0x82631D58 PC1.2 0x00907550 PC1.1 0x007BB3A0 PC1.0 0x007BB300 XB1.0 ?.
    virtual NiPixelData* ReadFile(NiFile& kIst, NiPixelData* pkOptDest);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00737800 XB1.2.1 0x826318D8 PC1.2 0x009071F0 PC1.1 0x007BB060 PC1.0 0x007BAFC0 XB1.0 ?.
    virtual bool ReadHeader(NiFile& kIst, UInt32& uiWidth, UInt32& uiHeight,
        NiPixelFormat& kFormat, bool& bMipmap, UInt32& uiFaces);

protected:
    // Type location src: inferred.
    class WINDOWS_RGBQUAD
    {
    public:
        unsigned char m_ucBlue;  // Name src: Gamebryo 1.2.2.6
        unsigned char m_ucGreen;  // Name src: Gamebryo 1.2.2.6
        unsigned char m_ucRed;  // Name src: Gamebryo 1.2.2.6
        unsigned char m_ucReserved;  // Name src: inferred
    };
    enum { WINDOWS_BMPCOREHEADER_SIZE = 12 };
    enum { WINDOWS_BMPTOTALHEADER_SIZE = 54 };
    enum { WINDOWS_BI_RGB = 0, WINDOWS_BI_RLE8 = 1, WINDOWS_BI_RLE4 = 2, WINDOWS_BI_BITFIELDS = 3 };
    UInt32 m_uiWidth;       // 100. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiHeight;      // 104. Name src: Gamebryo 1.2.2.6
    NiPixelFormat m_kFormat;// 108. Name src: Gamebryo 1.2.2.6
    UInt16 m_usBPP;         // 14C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiClrUsed;     // 150. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiOffBits;     // 154. Name src: Gamebryo 1.2.2.6
    bool m_bFlipVert;       // 158. Name src: Gamebryo 1.2.2.6
    bool m_bRLE;            // 159. Name src: Gamebryo 1.2.2.6
};

#endif
