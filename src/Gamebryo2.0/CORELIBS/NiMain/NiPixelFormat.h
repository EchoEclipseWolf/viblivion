// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h).
#ifndef GAMEBRYO_NIPIXELFORMAT_H
#define GAMEBRYO_NIPIXELFORMAT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "Types.h"

class NiStream;

// Type location src: OR PDB.
// CLASS NiPixelFormat. Name src: Gamebryo 1.2.2.6
class NiPixelFormat
{
public:
    // FUNCTION PC1.2.1 0x0070F2E0 XB1.2.1 ? PC1.2 0x008DA940 PC1.1 0x00709900 PC1.0 0x00709AE0 XB1.0 ?.
    NiPixelFormat();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0070F010 XB1.2.1 0x82600B68 PC1.2 0x008DA670 PC1.1 0x00709630 PC1.0 0x00709810 XB1.0 ?.
    NiPixelFormat(const NiPixelFormat& other);

    // GLOBAL PC1.2.1 0x00B25E00 XB1.2.1 0x82A4EED8 PC1.2 0x00B2CA20 PC1.1 0x00AE5008 PC1.0 0x00ACF9F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPixelFormat RGBA32;
    // GLOBAL PC1.2.1 0x00B25E48 XB1.2.1 0x82A4EF20 PC1.2 0x00B2CA68 PC1.1 0x00AE5050 PC1.0 0x00ACFA40 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPixelFormat RGB24;
    // GLOBAL PC1.2.1 0x00B25D70 XB1.2.1 ? PC1.2 0x00B2C990 PC1.1 0x00AE4F78 PC1.0 0x00ACF968 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPixelFormat PAL8;
    // GLOBAL PC1.2.1 0x00B25CE0 XB1.2.1 ? PC1.2 0x00B2C900 PC1.1 0x00AE4EE8 PC1.0 0x00ACF8D8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPixelFormat PAL4;
    static const NiPixelFormat BGR888;
    // GLOBAL PC1.2.1 0x00B25D28 XB1.2.1 ? PC1.2 0x00B2C948 PC1.1 0x00AE4F30 PC1.0 0x00ACF920 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPixelFormat PALA4;
    // GLOBAL PC1.2.1 0x00B25DB8 XB1.2.1 ? PC1.2 0x00B2C9D8 PC1.1 0x00AE4FC0 PC1.0 0x00ACF9B0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPixelFormat PALA8;
    static const NiPixelFormat DXT1;
    static const NiPixelFormat DXT3;
    static const NiPixelFormat DXT5;
    static const NiPixelFormat R16;
    static const NiPixelFormat RG32;
    static const NiPixelFormat RGBA64;
    static const NiPixelFormat R32;
    static const NiPixelFormat RG64;
    static const NiPixelFormat RGBA128;
    static const NiPixelFormat BUMPLUMA32;
    static const NiPixelFormat BGR565;
    static const NiPixelFormat BGRA4444;
    static const NiPixelFormat BGRX8888;
    static const NiPixelFormat BGR555;
    static const NiPixelFormat BGRA5551;
    static const NiPixelFormat BUMPLUMA556;
    static const NiPixelFormat I8;
    static const NiPixelFormat A8;
    static const NiPixelFormat BGRA8888;
    static const NiPixelFormat BUMP16;
    static const NiPixelFormat RGBA16;
    static const NiPixelFormat BGRA16;

    // Type location src: OR PDB.
    enum Format
    {
        FORMAT_RGB = 0, FORMAT_RGBA, FORMAT_PAL, FORMAT_PALALPHA,
        FORMAT_DXT1, FORMAT_DXT3, FORMAT_DXT5, FORMAT_RGB24NONINTERLEAVED,
        FORMAT_BUMP, FORMAT_BUMPLUMA, FORMAT_RENDERERSPECIFIC,
        FORMAT_ONE_CHANNEL, FORMAT_TWO_CHANNEL, FORMAT_THREE_CHANNEL,
        FORMAT_FOUR_CHANNEL, FORMAT_DEPTH_STENCIL, FORMAT_UNKNOWN,
        FORMAT_MAX
    };

    // Type location src: OR PDB.
    enum Component
    {
        COMP_RED = 0, COMP_GREEN, COMP_BLUE, COMP_ALPHA, COMP_COMPRESSED,
        COMP_OFFSET_U, COMP_OFFSET_V, COMP_OFFSET_W, COMP_OFFSET_Q,
        COMP_LUMA, COMP_HEIGHT, COMP_VECTOR_X, COMP_VECTOR_Y, COMP_VECTOR_Z,
        COMP_PADDING, COMP_INTENSITY, COMP_INDEX, COMP_DEPTH, COMP_STENCIL,
        COMP_EMPTY, COMP_MAX, NUM_COMPS = 4
    };

    // Type location src: OR PDB.
    enum Representation
    {
        REP_NORM_INT = 0, REP_HALF, REP_FLOAT, REP_INDEX, REP_COMPRESSED,
        REP_UNKNOWN, REP_INT, REP_MAX
    };

    // Type location src: OR PDB.
    enum Tiling { TILE_NONE = 0, TILE_XENON, TILE_MAX };

    enum { INVALID_RENDERER_HINT = 0xFFFFFFFF };

    // Type location src: inferred.
    // CLASS NiPixelFormat::NiComponentSpec. Name src: FNV PDB
    class NiComponentSpec
    {
    public:
        Component m_eComponent;  // Name src: Gamebryo 2.3.0.1
        Representation m_eRepresentation;  // Name src: Gamebryo 2.3.0.1
        UInt8 m_ucBitsPerComponent;  // Name src: Gamebryo 2.3.0.1
        bool m_bSigned;  // Name src: Gamebryo 2.3.0.1
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPixelFormat(Format eFormat, Component eComp,
        Representation eRep, UInt8 ucBPP);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPixelFormat(Format eFormat, Component eComp0, Representation eRep0,
        UInt8 ucBPC0, Component eComp1, Representation eRep1, UInt8 ucBPC1);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPixelFormat(Format eFormat, Component eComp0, Representation eRep0,
        UInt8 ucBPC0, Component eComp1, Representation eRep1, UInt8 ucBPC1,
        Component eComp2, Representation eRep2, UInt8 ucBPC2);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPixelFormat(Format eFormat, Component eComp0, Representation eRep0,
        UInt8 ucBPC0, Component eComp1, Representation eRep1, UInt8 ucBPC1,
        Component eComp2, Representation eRep2, UInt8 ucBPC2,
        Component eComp3, Representation eRep3, UInt8 ucBPC3);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPixelFormat(Format eFormat, UInt8 ucBPP, Tiling eTiled,
        bool bLittleEndian, UInt32 uiRendererHint,
        Component eComp0, Representation eRep0, UInt8 ucBPC0, bool bSigned0,
        Component eComp1, Representation eRep1, UInt8 ucBPC1, bool bSigned1,
        Component eComp2, Representation eRep2, UInt8 ucBPC2, bool bSigned2,
        Component eComp3, Representation eRep3, UInt8 ucBPC3, bool bSigned3);

    NiDeclareFlags(UInt8);                  // 00
protected:
    UInt8 m_ucBitsPerPixel;          // 01. Name src: Gamebryo 2.3.0.1
public:
    bool m_bSRGBSpace;               // 02. Name src: Gamebryo 2.3.0.1
protected:
    Format m_eFormat;                // 04. Name src: Gamebryo 1.2.2.6
    Tiling m_eTiling;                // 08. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiRendererHint;         // 0C. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiExtraData;            // 10. Name src: Gamebryo 2.3.0.1
    NiComponentSpec m_akComponents[4]; // 14. Name src: Gamebryo 2.3.0.1

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetBitsPerPixel() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Format GetFormat() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetRendererHint() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetExtraData() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRendererHint(UInt32 uiHint);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetExtraData(UInt32 uiData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070E240 XB1.2.1 ? PC1.2 0x008995A0 PC1.1 0x006C5100 PC1.0 0x006C4FE0 XB1.0 ?.
    bool GetCompressed() const;
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0071B480 XB1.2.1 ? PC1.2 0x008A4E10 PC1.1 0x006D0AB0 PC1.0 0x006D0A80 XB1.0 ?.
    bool GetPalettized() const;
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0071B4A0 XB1.2.1 ? PC1.2 0x008A4ED0 PC1.1 0x006D0B70 PC1.0 0x006D0B40 XB1.0 ?.
    UInt8 GetBits(Component eComp) const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007738C0 XB1.2.1 ? PC1.2 0x008B4AE0 PC1.1 0x006D8680 PC1.0 0x006D86D0 XB1.0 ?.
    UInt32 GetNumComponents() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00773870 XB1.2.1 ? PC1.2 0x008B4A90 PC1.1 0x006D8630 PC1.0 0x006D8680 XB1.0 ?.
    bool GetComponent(UInt32 uiWhichComponent, Component& eComponent,
        Representation& eRep, UInt8& ucBPC, bool& bSigned) const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00700B60 XB1.2.1 ? PC1.2 0x008A4E30 PC1.1 0x006D0AD0 PC1.0 0x006D0AA0 XB1.0 ?.
    UInt32 GetMask(Component eComp) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00700C00 XB1.2.1 ? PC1.2 0x008CC460 PC1.1 0x006F2500 PC1.0 0x006F26E0 XB1.0 ?.
    UInt8 GetShift(Component eComp) const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLittleEndian(bool little);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLittleEndian() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetComponent(UInt32 uiWhichComponent, Component eComponent, Representation eRep, UInt8 ucBPC, bool bSigned);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBitsPerPixel(UInt8 ucBits);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFormat(Format eFormat);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTiling(Tiling eTiling);
protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 CalcMaskSize(UInt32 uiMask);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (false -> true; false -> true).
    // FUNCTION PC1.2.1 0x0070F360 XB1.2.1 0x82600F10 PC1.2 0x008DA9C0 PC1.1 0x00709980 PC1.0 0x00709B60 XB1.0 ?.
    static NiPixelFormat CreateFromRGBAMasks(UInt8 ucBitsPerPixel, UInt32 uiRedMask,
        UInt32 uiGreenMask, UInt32 uiBlueMask, UInt32 uiAlphaMask);

    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0070F520 XB1.2.1 0x826011A8 PC1.2 0x008DAB80 PC1.1 0x00709B60 PC1.0 0x00709D40 XB1.0 ?.
    void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0070F7B0 XB1.2.1 0x826014B8 PC1.2 0x008DAE10 PC1.1 0x00709DE0 PC1.0 0x00709FC0 XB1.0 ?.
    void SaveBinary(NiStream& kStream);
protected:
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0070F030 XB1.2.1 ? PC1.2 0x008DA690 PC1.1 0x00709650 PC1.0 0x00709830 XB1.0 ?.
    void ConvertOldPixelFormat(Format eFormat, UInt8 ucBPP,
        UInt32 auiColorMasks[4]);

public:
    bool operator==(const NiPixelFormat& kPixDesc) const;
    bool operator!=(const NiPixelFormat& kPixDesc) const;

protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void InitPixelFormat(Format format, UInt8 bitsPerPixel, Tiling tiling,
        bool littleEndian, UInt32 rendererHint,
        Component comp0, Representation rep0, UInt8 bits0, bool signed0,
        Component comp1, Representation rep1, UInt8 bits1, bool signed1,
        Component comp2, Representation rep2, UInt8 bits2, bool signed2,
        Component comp3, Representation rep3, UInt8 bits3, bool signed3);

public:
    // Type location src: OR PDB.
    enum SwizzleType
        {
            SWIZZLE_NONE,
            SWIZZLE_PS2,
            SWIZZLE_XBOX
        };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned int GetLeastSignificant1Bit(unsigned int uiArg);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned int GetLeastSignificant0Bit(unsigned int uiArg);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPixelFormat::Tiling GetTiling() const { return m_eTiling; }
public:
    enum
    {
        ENDIAN_MASK = 1,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPaletteHasAlpha() const;
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiPixelFormat::GetPaletteHasAlpha() const
{
    return m_eFormat == FORMAT_PALALPHA;
}

#endif
