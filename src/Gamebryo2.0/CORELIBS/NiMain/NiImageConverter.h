// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h).
#ifndef GAMEBRYO_NIIMAGECONVERTER_H
#define GAMEBRYO_NIIMAGECONVERTER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiNIFImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTextureCodec.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Types.h"

class NiImageReader;
class NiPixelData;
class NiPalette;

typedef NiTPointerList<NiImageReader*> NiImageReaderList;

// Type location src: OR PDB.
// CLASS NiImageConverter. Name src: EXE
class NiImageConverter : public NiRefObject
{
public:
    // Name & locals src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (+,uiNumFaces).
    // FUNCTION PC1.2.1 0x0071AEC0 XB1.2.1 0x8260F590 PC1.2 0x008E68B0 PC1.1 0x00738BC0 PC1.0 0x00738D70 XB1.0 ?.
    virtual bool ReadImageFileInfo(const char* pcFilename,
        NiPixelFormat& kFmt, bool& bMipmap, UInt32& uiWidth, UInt32& uiHeight,
        UInt32& uiNumFaces);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071AFB0 XB1.2.1 0x8260F6A8 PC1.2 0x008E69A0 PC1.1 0x00738C90 PC1.0 0x00738E40 XB1.0 ?.
    virtual NiPixelData* ReadImageFile(const char* pcFilename,
        NiPixelData* pkOptDest);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071B070 XB1.2.1 0x8260F7A0 PC1.2 0x008E6A60 PC1.1 0x00738D40 PC1.0 0x00738EF0 XB1.0 ?.
    virtual bool CanConvertPixelData(const NiPixelFormat& kSrcFmt,
        const NiPixelFormat& kDestFmt) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (memcpy -> NiMemcpy).
    // FUNCTION PC1.2.1 0x0071B300 XB1.2.1 0x8260F910 PC1.2 0x008E6CF0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual NiPixelData* ConvertPixelData(const NiPixelData& kSrc,
        const NiPixelFormat& kDestFmt, NiPixelData* pkOptDest,
        bool bMipmap);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071ADD0 XB1.2.1 0x8260F488 PC1.2 0x008E67C0 PC1.1 0x00738AE0 PC1.0 0x00738C90 XB1.0 ?.
    NiImageConverter();
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0071AE40 XB1.2.1 0x8260F500 PC1.2 0x008E6830 PC1.1 0x00738B40 PC1.0 0x00738CF0 XB1.0 ?.
    virtual ~NiImageConverter();
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071B090 XB1.2.1 0x8260F7B0 PC1.2 0x008E6A80 PC1.1 0x00738D60 PC1.0 0x00738F10 XB1.0 ?.
    static char* ConvertFilenameToPlatformSpecific(const char* pcPath);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071B190 XB1.2.1 0x8260F858 PC1.2 0x008E6B80 PC1.1 0x00738E80 PC1.0 0x00739030 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071B240 XB1.2.1 ? PC1.2 0x008E6C30 PC1.1 0x00738F20 PC1.0 0x007390D0 XB1.0 ?.
    static void _SDMShutdown();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071B280 XB1.2.1 0x8260F478 PC1.2 0x008E6C70 PC1.1 0x00738F60 PC1.0 0x00739110 XB1.0 ?.
    static NiImageConverter* GetImageConverter();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071B290 XB1.2.1 ? PC1.2 0x008E6C80 PC1.1 0x00738F70 PC1.0 0x00739120 XB1.0 ?.
    static void SetImageConverter(NiImageConverter* pkConverter);
protected:
    // GLOBAL PC1.2.1 0x00B3FD28 XB1.2.1 0x82A85550 PC1.2 0x00BA4C28 PC1.1 0x00B62F98 PC1.0 0x00B49318 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiImageConverter> ms_spConverter;

    static char* ms_pcPlatformSubDir;
    // Lands at +0x80 and the class ends at 0x680: NiImageReader (through
    // NiCriticalSection) is 128-byte aligned.
    NiNIFImageReader m_kReader;    // 080. Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetPlatformSpecificSubdirectory();
};

// Type location src: inferred.
// CLASS NiDevImageConverter. Name src: EXE
class NiDevImageConverter : public NiImageConverter
{
public:
    // Type location src: inferred.
    // CLASS PixelBits. Name src: Gamebryo 1.2.2.6
    class PixelBits
    {
    public:
        // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x0071B4D0 XB1.2.1 0x826108F0 PC1.2 0x008E6E50 PC1.1 0x00739180 PC1.0 0x00739330 XB1.0 ?.
        PixelBits(const NiPixelFormat& kFmt);

        UInt32 m_uiRM;  // Name src: Gamebryo 1.2.2.6
        UInt32 m_uiGM;  // Name src: Gamebryo 1.2.2.6
        UInt32 m_uiBM;  // Name src: Gamebryo 1.2.2.6
        UInt32 m_uiAM;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucRS;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucGS;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucBS;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucAS;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucRQ;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucGQ;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucBQ;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucAQ;  // Name src: Gamebryo 1.2.2.6
    };

    // Expands a masked channel to 8 bits, replicating its top bits into the
    // low bits.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt8 UnpackRedChannel(UInt32 source, PixelBits& bits)
    {
        UInt32 temp = source & bits.m_uiRM;
        temp = temp >> bits.m_ucRS;

        UInt32 fillBits = 0x00;
        UInt8 loop = bits.m_ucRQ;
        UInt8 quantum = 8 - bits.m_ucRQ;
        while (quantum <= loop)
        {
            fillBits |= temp;
            fillBits = fillBits << quantum;
            loop -= quantum;
        }
        fillBits = fillBits >> quantum;
        fillBits |= temp >> ((8 - bits.m_ucRQ) - loop);

        temp = temp << bits.m_ucRQ;
        return (UInt8)(temp | fillBits);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt8 UnpackGreenChannel(UInt32 source, PixelBits& bits)
    {
        UInt32 temp = source & bits.m_uiGM;
        temp = temp >> bits.m_ucGS;

        UInt32 fillBits = 0x00;
        UInt8 loop = bits.m_ucGQ;
        UInt8 quantum = 8 - bits.m_ucGQ;
        while (quantum <= loop)
        {
            fillBits |= temp;
            fillBits = fillBits << quantum;
            loop -= quantum;
        }
        fillBits = fillBits >> quantum;
        fillBits |= temp >> ((8 - bits.m_ucGQ) - loop);

        temp = temp << bits.m_ucGQ;
        return (UInt8)(temp | fillBits);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt8 UnpackBlueChannel(UInt32 source, PixelBits& bits)
    {
        UInt32 temp = source & bits.m_uiBM;
        temp = temp >> bits.m_ucBS;

        UInt32 fillBits = 0x00;
        UInt8 loop = bits.m_ucBQ;
        UInt8 quantum = 8 - bits.m_ucBQ;
        while (quantum <= loop)
        {
            fillBits |= temp;
            fillBits = fillBits << quantum;
            loop -= quantum;
        }
        fillBits = fillBits >> quantum;
        fillBits |= temp >> ((8 - bits.m_ucBQ) - loop);

        temp = temp << bits.m_ucBQ;
        return (UInt8)(temp | fillBits);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt8 UnpackAlphaChannel(UInt32 source, PixelBits& bits)
    {
        UInt32 temp = source & bits.m_uiAM;
        temp = temp >> bits.m_ucAS;

        UInt32 fillBits = 0x00;
        UInt8 loop = bits.m_ucAQ;
        UInt8 quantum = 8 - bits.m_ucAQ;
        while (quantum <= loop)
        {
            fillBits |= temp;
            fillBits = fillBits << quantum;
            loop -= quantum;
        }
        fillBits = fillBits >> quantum;
        fillBits |= temp >> ((8 - bits.m_ucAQ) - loop);

        temp = temp << bits.m_ucAQ;
        return (UInt8)(temp | fillBits);
    }

    typedef void (*ConverterFunc)(UInt32 width, UInt32 height,
        UInt32 destinationSize, UInt8* destination,
        const NiPalette* sourcePalette, const PixelBits& destinationBits,
        const UInt8* source, const PixelBits& sourceBits);

    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071C490 XB1.2.1 0x8260FB18 PC1.2 0x008E7E10 PC1.1 0x0073A160 PC1.0 0x0073A310 XB1.0 ?.
    static void ConvertRGBA16ToBGRA16(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0071C5B0 XB1.2.1 ? PC1.2 0x008E7F30 PC1.1 0x0073A270 PC1.0 0x0073A420 XB1.0 ?.
    static void ConvertBGRA16ToRGBA16(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* pucSrc, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071C5C0 XB1.2.1 0x82612298 PC1.2 0x008E8080 PC1.1 0x0073A280 PC1.0 0x0073A430 XB1.0 ?.
    static void ConvertPAL4To32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0071C840 XB1.2.1 0x826120F8 PC1.2 0x008E7F40 PC1.1 0x0073A4F0 PC1.0 0x0073A6A0 XB1.0 ?.
    static void ConvertPAL4To24(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* pucSrc, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071C980 XB1.2.1 0x82612750 PC1.2 0x008E8300 PC1.1 0x0073A600 PC1.0 0x0073A7B0 XB1.0 ?.
    static void ConvertPALA4To32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071CC50 XB1.2.1 0x82612AA8 PC1.2 0x008E85D0 PC1.1 0x0073A8B0 PC1.0 0x0073AA60 XB1.0 ?.
    static void ConvertPAL8To16(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071CF40 XB1.2.1 0x82612E38 PC1.2 0x008E89A0 PC1.1 0x0073AC00 PC1.0 0x0073ACF0 XB1.0 ?.
    static void ConvertPAL8To32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071D160 XB1.2.1 0x826130E0 PC1.2 0x008E8BC0 PC1.1 0x0073AE20 PC1.0 0x0073AF10 XB1.0 ?.
    static void ConvertPALA8To16(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071D4A0 XB1.2.1 ? PC1.2 0x008E88C0 PC1.1 0x0073AB40 PC1.0 0x0073B1F0 XB1.0 ?.
    static void ConvertPALA8To24(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* pucSrc, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071D580 XB1.2.1 0x826134B8 PC1.2 0x008E8F00 PC1.1 0x0073B100 PC1.0 0x0073B2B0 XB1.0 ?.
    static void ConvertPALA8To32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071D7F0 XB1.2.1 0x8260FC98 PC1.2 0x008E9170 PC1.1 0x0073B360 PC1.0 0x0073B510 XB1.0 ?.
    static void ConvertRGB24To16(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
    // FUNCTION PC1.2.1 0x0071D8D0 XB1.2.1 ? PC1.2 0x008E9250 PC1.1 - PC1.0 - XB1.0 ?.
    static void ConvertRGB24To24(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071D960 XB1.2.1 0x8260FD78 PC1.2 0x008E92E0 PC1.1 0x0073B4B0 PC1.0 0x0073B660 XB1.0 ?.
    static void ConvertRGB24To32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071DA20 XB1.2.1 0x8260FE48 PC1.2 0x008E93A0 PC1.1 0x0073B570 PC1.0 0x0073B720 XB1.0 ?.
    static void ConvertRGBA32To16(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071DB00 XB1.2.1 ? PC1.2 0x008E9480 PC1.1 0x0073B630 PC1.0 0x0073B7E0 XB1.0 ?.
    static void ConvertRGBA32To24(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* pucSrc, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071DBD0 XB1.2.1 0x82610008 PC1.2 0x008E9550 PC1.1 0x0073B6E0 PC1.0 0x0073B890 XB1.0 ?.
    static void ConvertRGBA32To32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071DCB0 XB1.2.1 ? PC1.2 0x008E9630 PC1.1 0x0073B7A0 PC1.0 0x0073B950 XB1.0 ?.
    static void Convert16ToRGB24(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071DD40 XB1.2.1 ? PC1.2 0x008E96C0 PC1.1 0x0073B820 PC1.0 0x0073B9D0 XB1.0 ?.
    static void Convert16AlphaToRGBA32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071DDF0 XB1.2.1 0x82610248 PC1.2 0x008E9770 PC1.1 0x0073B8B0 PC1.0 0x0073BA60 XB1.0 ?.
    static void Convert16NoAlphaToRGBA32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
    // FUNCTION PC1.2.1 0x0071DE80 XB1.2.1 ? PC1.2 0x008E9800 PC1.1 - PC1.0 - XB1.0 ?.
    static void Convert24ToRGB24(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071DF10 XB1.2.1 ? PC1.2 0x008E9890 PC1.1 0x0073B9C0 PC1.0 0x0073BB70 XB1.0 ?.
    static void Convert24ToRGBA32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* pucSrc, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071DFE0 XB1.2.1 ? PC1.2 0x008E9960 PC1.1 0x0073BA60 PC1.0 0x0073BC10 XB1.0 ?.
    static void Convert32ToRGB24(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071E060 XB1.2.1 ? PC1.2 0x008E99E0 PC1.1 0x0073BAE0 PC1.0 0x0073BC90 XB1.0 ?.
    static void Convert32AlphaToRGBA32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071E110 XB1.2.1 0x82610560 PC1.2 0x008E9A90 PC1.1 0x0073BB70 PC1.0 0x0073BD20 XB1.0 ?.
    static void Convert32NoAlphaToRGBA32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071E1A0 XB1.2.1 0x82610618 PC1.2 0x008E9B20 PC1.1 0x0073BBF0 PC1.0 0x0073BDA0 XB1.0 ?.
    static void ConvertBUMPLUMA32To32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071E240 XB1.2.1 0x826106C8 PC1.2 0x008E9BC0 PC1.1 0x0073BC80 PC1.0 0x0073BE30 XB1.0 ?.
    static void ConvertBUMPLUMA32To16(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071E300 XB1.2.1 0x82610788 PC1.2 0x008E9C80 PC1.1 0x0073BD20 PC1.0 0x0073BED0 XB1.0 ?.
    static void ConvertBUMP16To32(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071E390 XB1.2.1 0x82610838 PC1.2 0x008E9D10 PC1.1 0x0073BDA0 PC1.0 0x0073BF50 XB1.0 ?.
    static void ConvertBUMP16To16(UInt32 uiWidth, UInt32 uiHeight,
        UInt32 uiDestSize, UInt8* pucDest,
        const NiPalette* pkSrcPal, const PixelBits& kDestBits,
        const UInt8* source, const PixelBits& kSrcBits);

    // Type location src: OR PDB.
// The game build defines XENON as a platform macro; keep Gamebryo's enumerator name.
#pragma push_macro("XENON")
#undef XENON
    // Type location src: inferred.
    enum Platform
    {
        ANY,
        PLAYSTATION2,
        XBOX,
        GAMECUBE,
        XENON,
        NUM_PLATFORMS
    };
#pragma pop_macro("XENON")

    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (NI_MAX_PATH -> 260; strcpy -> NiStrcpy; +,sizeof(acStandardFilename); +,uiNumFaces).
    // FUNCTION PC1.2.1 0x0071E550 XB1.2.1 0x82610BD8 PC1.2 0x008E9ED0 PC1.1 0x0073BF40 PC1.0 0x0073C0F0 XB1.0 ?.
    virtual bool ReadImageFileInfo(const char* pcFilename,
        NiPixelFormat& kFmt, bool& bMipmap, UInt32& uiWidth, UInt32& uiHeight,
        UInt32& uiNumFaces);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NI_MAX_PATH -> 260; strcpy -> NiStrcpy; +,sizeof(acStandardFilename)).
    // FUNCTION PC1.2.1 0x0071E690 XB1.2.1 0x82610D38 PC1.2 0x008EA010 PC1.1 0x0073C070 PC1.0 0x0073C220 XB1.0 ?.
    virtual NiPixelData* ReadImageFile(const char* pcFilename,
        NiPixelData* pkOptDest);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071B600 XB1.2.1 0x82610E78 PC1.2 0x008E6F80 PC1.1 0x007392B0 PC1.0 0x00739460 XB1.0 ?.
    virtual bool CanConvertPixelData(const NiPixelFormat& source,
        const NiPixelFormat& kDestFmt) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071E790 XB1.2.1 0x82613A58 PC1.2 0x008EA110 PC1.1 0x0073C180 PC1.0 0x0073C330 XB1.0 ?.
    virtual NiPixelData* ConvertPixelData(const NiPixelData& kSrc,
        const NiPixelFormat& kDestFmt, NiPixelData* pkOptDest,
        bool bMipmap);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (strcpy -> NiStrcpy; +,NI_MAX_PATH).
    // FUNCTION PC1.2.1 0x0071E460 XB1.2.1 0x82610AD8 PC1.2 0x008E9DE0 PC1.1 0x0073BE50 PC1.0 0x0073C000 XB1.0 ?.
    virtual bool CanReadImageFile(const char* pcFilename) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071B820 XB1.2.1 0x8260FA98 PC1.2 0x008E71A0 PC1.1 0x007394D0 PC1.0 0x00739680 XB1.0 ?.
    virtual bool IsASupportedMipmapGenerationFormat(
        const NiPixelFormat& source) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071B850 XB1.2.1 ? PC1.2 0x008E71D0 PC1.1 0x00739500 PC1.0 0x007396B0 XB1.0 ?.
    virtual bool IsAnAlphaSupportedMipmapGenerationFormat(
        const NiPixelFormat& source) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071B890 XB1.2.1 ? PC1.2 0x008E7210 PC1.1 0x00739540 PC1.0 0x007396F0 XB1.0 ?.
    virtual bool IsANonAlphaSupportedMipmapGenerationFormat(
        const NiPixelFormat& source) const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x0071B8D0 XB1.2.1 0x82611280 PC1.2 0x008E7250 PC1.1 0x00739580 PC1.0 0x00739730 XB1.0 ?.
    virtual NiPixelData* GenerateMipmapLevels(const NiPixelData* pkSrc,
        NiPixelData* pkOptDest);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0071F4A0 XB1.2.1 0x82614918 PC1.2 0x008EAE20 PC1.1 0x0073CEF0 PC1.0 0x0073D0A0 XB1.0 ?.
    virtual NiPixelData* GenerateMipmapPyramidFromFiles(
        const char* apcFilenames[], UInt32 uiNumLevels,
        const NiPixelData* pkSrc = 0);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0071EA60 XB1.2.1 0x82613D48 PC1.2 0x008EA3E0 PC1.1 0x0073C470 PC1.0 0x0073C620 XB1.0 ?.
    virtual bool ConvertPixelDataFormat(NiPixelData& kDest,
        const NiPixelData& kSrc, int iMipmapLevel = 0);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0071C0B0 XB1.2.1 0x82611CB0 PC1.2 0x008E7A30 PC1.1 0x00739D80 PC1.0 0x00739F30 XB1.0 ?.
    virtual NiPixelData* GenerateBumpMap(const NiPixelData& kSrc,
        const NiPixelFormat& kDestFmt);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071F810 XB1.2.1 0x82613A28 PC1.2 0x008EB190 PC1.1 0x0073D260 PC1.0 0x0073D410 XB1.0 ?.
    virtual void AddReader(NiImageReader* pkReader);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071BF20 XB1.2.1 ? PC1.2 0x008E78A0 PC1.1 0x00739BE0 PC1.0 0x00739D90 XB1.0 ?.
    virtual const NiPixelFormat* FindClosestPixelFormat(Platform ePlatform,
        const NiTexture::FormatPrefs& kFmtPrefs,
        const NiPixelFormat& kSrcFmt,
        const NiPixelFormat& kDesiredFmt) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiNew -> new).
    // FUNCTION PC1.2.1 0x0071BE30 XB1.2.1 0x826118E8 PC1.2 0x008E77B0 PC1.1 0x00739AE0 PC1.0 0x00739C90 XB1.0 ?.
    virtual NiPixelData* ConvertForPlatform(Platform ePlatform,
        const NiTexture::FormatPrefs& kPrefs, const NiPixelData* pkSrc,
        const NiPixelFormat& kDesiredFormat);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071F800 XB1.2.1 ? PC1.2 0x008EB180 PC1.1 0x0073D250 PC1.0 0x0073D400 XB1.0 ?.
    virtual NiImageReaderList& GetImageReaderList();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0071BF70 XB1.2.1 ? PC1.2 0x008E78F0 PC1.1 0x00739C40 PC1.0 0x00739DF0 XB1.0 ?.
    virtual const NiPixelFormat* FindClosestPixelFormatDX9(
        const NiTexture::FormatPrefs& kFmtPrefs,
        const NiPixelFormat& kSrcFmt,
        const NiPixelFormat& kDesiredFmt) const;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071F860 XB1.2.1 0x82614B28 PC1.2 0x008EB1E0 PC1.1 0x0073D2B0 PC1.0 0x0073D460 XB1.0 ?.
    NiDevImageConverter();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071F730 XB1.2.1 0x82613940 PC1.2 0x008EB0B0 PC1.1 0x0073D180 PC1.0 0x0073D330 XB1.0 ?.
    virtual ~NiDevImageConverter();

protected:
    NiTextureCodec m_kCodec;          // 680. Name src: Gamebryo 1.2.2.6
    NiImageReaderList m_kReaders;   // 890. Name src: Gamebryo 1.2.2.6
};

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0071B4D0 XB1.2.1 0x826108F0 PC1.2 0x008E6E50 PC1.1 0x00739180 PC1.0 0x00739330 XB1.0 ?.
inline NiDevImageConverter::PixelBits::PixelBits(const NiPixelFormat& kFmt)
{
    m_uiRM = kFmt.GetMask(NiPixelFormat::COMP_RED);
    m_ucRS = kFmt.GetShift(NiPixelFormat::COMP_RED);
    m_ucRQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_RED);

    m_uiGM = kFmt.GetMask(NiPixelFormat::COMP_GREEN);
    m_ucGS = kFmt.GetShift(NiPixelFormat::COMP_GREEN);
    m_ucGQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_GREEN);

    m_uiBM = kFmt.GetMask(NiPixelFormat::COMP_BLUE);
    m_ucBS = kFmt.GetShift(NiPixelFormat::COMP_BLUE);
    m_ucBQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_BLUE);

    m_uiAM = kFmt.GetMask(NiPixelFormat::COMP_ALPHA);
    m_ucAS = kFmt.GetShift(NiPixelFormat::COMP_ALPHA);
    m_ucAQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_ALPHA);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiImageConverter::GetPlatformSpecificSubdirectory() 
{
    return ms_pcPlatformSubDir;
}

#endif
