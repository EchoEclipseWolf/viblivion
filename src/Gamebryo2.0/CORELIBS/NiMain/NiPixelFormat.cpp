// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include <string.h>
#include <windows.h>

// Palettized formats
// GLOBAL PC1.2.1 0x00B25CE0 XB1.2.1 ? PC1.2 0x00B2C900 PC1.1 0x00AE4EE8 PC1.0 0x00ACF8D8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::PAL4(FORMAT_PAL, COMP_INDEX, REP_INDEX, 4);
// GLOBAL PC1.2.1 0x00B25D28 XB1.2.1 ? PC1.2 0x00B2C948 PC1.1 0x00AE4F30 PC1.0 0x00ACF920 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::PALA4(FORMAT_PALALPHA, COMP_INDEX,
    REP_INDEX, 4);
// GLOBAL PC1.2.1 0x00B25D70 XB1.2.1 ? PC1.2 0x00B2C990 PC1.1 0x00AE4F78 PC1.0 0x00ACF968 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::PAL8(FORMAT_PAL, COMP_INDEX, REP_INDEX, 8);
// GLOBAL PC1.2.1 0x00B25DB8 XB1.2.1 ? PC1.2 0x00B2C9D8 PC1.1 0x00AE4FC0 PC1.0 0x00ACF9B0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::PALA8(FORMAT_PALALPHA, COMP_INDEX,
    REP_INDEX, 8);

// Standard RGB formats
// GLOBAL PC1.2.1 0x00B25E00 XB1.2.1 0x82A4EED8 PC1.2 0x00B2CA20 PC1.1 0x00AE5008 PC1.0 0x00ACF9F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::RGBA32(FORMAT_RGBA,
    COMP_RED, REP_NORM_INT, 8, COMP_GREEN, REP_NORM_INT, 8,
    COMP_BLUE, REP_NORM_INT, 8, COMP_ALPHA, REP_NORM_INT, 8);
// GLOBAL PC1.2.1 0x00B25E48 XB1.2.1 0x82A4EF20 PC1.2 0x00B2CA68 PC1.1 0x00AE5050 PC1.0 0x00ACFA40 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::RGB24(FORMAT_RGB,
    COMP_RED, REP_NORM_INT, 8, COMP_GREEN, REP_NORM_INT, 8,
    COMP_BLUE, REP_NORM_INT, 8);
// GLOBAL PC1.2.1 0x00B25E90 XB1.2.1 ? PC1.2 0x00B2CAB0 PC1.1 0x00AE5098 PC1.0 0x00ACFA88 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::RGBA16(FORMAT_RGBA,
    COMP_RED, REP_NORM_INT, 5, COMP_GREEN, REP_NORM_INT, 5,
    COMP_BLUE, REP_NORM_INT, 5, COMP_ALPHA, REP_NORM_INT, 1);
// GLOBAL PC1.2.1 0x00B25ED8 XB1.2.1 ? PC1.2 0x00B2CAF8 PC1.1 0x00AE50E0 PC1.0 0x00ACFAD0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::BGRA16(FORMAT_RGBA,
    COMP_BLUE, REP_NORM_INT, 5, COMP_GREEN, REP_NORM_INT, 5,
    COMP_RED, REP_NORM_INT, 5, COMP_ALPHA, REP_NORM_INT, 1);
// GLOBAL PC1.2.1 0x00B263E8 XB1.2.1 ? PC1.2 0x00B2D008 PC1.1 0x00AE55F0 PC1.0 0x00ACFFE0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::BGR565(FORMAT_RGB,
    COMP_BLUE, REP_NORM_INT, 5, COMP_GREEN, REP_NORM_INT, 6,
    COMP_RED, REP_NORM_INT, 5);
// GLOBAL PC1.2.1 0x00B26598 XB1.2.1 ? PC1.2 0x00B2D1B8 PC1.1 0x00AE57A0 PC1.0 0x00AD0190 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::BGR888(FORMAT_RGB,
    COMP_BLUE, REP_NORM_INT, 8, COMP_GREEN, REP_NORM_INT, 8,
    COMP_RED, REP_NORM_INT, 8);
// GLOBAL PC1.2.1 0x00B26508 XB1.2.1 ? PC1.2 0x00B2D128 PC1.1 0x00AE5710 PC1.0 0x00AD0100 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::BGRA4444(FORMAT_RGBA,
    COMP_BLUE, REP_NORM_INT, 4, COMP_GREEN, REP_NORM_INT, 4,
    COMP_RED, REP_NORM_INT, 4, COMP_ALPHA, REP_NORM_INT, 4);
// GLOBAL PC1.2.1 0x00B265E0 XB1.2.1 ? PC1.2 0x00B2D200 PC1.1 0x00AE57E8 PC1.0 0x00AD01D8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::BGRA8888(FORMAT_RGBA,
    COMP_BLUE, REP_NORM_INT, 8, COMP_GREEN, REP_NORM_INT, 8,
    COMP_RED, REP_NORM_INT, 8, COMP_ALPHA, REP_NORM_INT, 8);
// GLOBAL PC1.2.1 0x00B26628 XB1.2.1 ? PC1.2 0x00B2D248 PC1.1 0x00AE5830 PC1.0 0x00AD0220 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::BGRX8888(FORMAT_RGB,
    COMP_BLUE, REP_NORM_INT, 8, COMP_GREEN, REP_NORM_INT, 8,
    COMP_RED, REP_NORM_INT, 8, COMP_PADDING, REP_UNKNOWN, 8);

// GLOBAL PC1.2.1 0x00B263A0 XB1.2.1 ? PC1.2 0x00B2CFC0 PC1.1 0x00AE55A8 PC1.0 0x00ACFF98 XB1.0 ?. Name src: Gamebryo 2.3.0.1
const NiPixelFormat NiPixelFormat::BGR555(FORMAT_RGB,
    COMP_BLUE, REP_NORM_INT, 5, COMP_GREEN, REP_NORM_INT, 5,
    COMP_RED, REP_NORM_INT, 5, COMP_PADDING, REP_UNKNOWN, 1);
// GLOBAL PC1.2.1 0x00B26478 XB1.2.1 ? PC1.2 0x00B2D098 PC1.1 0x00AE5680 PC1.0 0x00AD0070 XB1.0 ?. Name src: Gamebryo 2.3.0.1
const NiPixelFormat NiPixelFormat::BGRA5551(FORMAT_RGBA,
    COMP_BLUE, REP_NORM_INT, 5, COMP_GREEN, REP_NORM_INT, 5,
    COMP_RED, REP_NORM_INT, 5, COMP_ALPHA, REP_NORM_INT, 1);
// GLOBAL PC1.2.1 0x00B26790 XB1.2.1 ? PC1.2 0x00B2D3B0 PC1.1 0x00AE5C20 PC1.0 0x00AD0610 XB1.0 ?. Name src: Gamebryo 2.3.0.1
const NiPixelFormat NiPixelFormat::BUMPLUMA556(FORMAT_BUMPLUMA, 16, TILE_NONE,
    true, INVALID_RENDERER_HINT,
    COMP_OFFSET_U, REP_NORM_INT, 5, true,
    COMP_OFFSET_V, REP_NORM_INT, 5, true,
    COMP_LUMA, REP_NORM_INT, 6, false,
    COMP_EMPTY, REP_UNKNOWN, 0, false);
// GLOBAL PC1.2.1 0x00B26238 XB1.2.1 ? PC1.2 0x00B2CE58 PC1.1 0x00AE5440 PC1.0 0x00ACFE30 XB1.0 ?. Name src: Gamebryo 2.3.0.1
const NiPixelFormat NiPixelFormat::I8(FORMAT_ONE_CHANNEL,
    COMP_INTENSITY, REP_NORM_INT, 8);
// GLOBAL PC1.2.1 0x00B26280 XB1.2.1 ? PC1.2 0x00B2CEA0 PC1.1 0x00AE5488 PC1.0 0x00ACFE78 XB1.0 ?. Name src: Gamebryo 2.3.0.1
const NiPixelFormat NiPixelFormat::A8(FORMAT_ONE_CHANNEL,
    COMP_ALPHA, REP_NORM_INT, 8);

// Bump formats
// GLOBAL PC1.2.1 0x00B25F20 XB1.2.1 ? PC1.2 0x00B2CB40 PC1.1 0x00AE5B48 PC1.0 0x00AD0538 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::BUMP16(FORMAT_BUMP, 16, TILE_NONE, true,
    INVALID_RENDERER_HINT,
    COMP_OFFSET_U, REP_NORM_INT, 8, true,
    COMP_OFFSET_V, REP_NORM_INT, 8, true,
    COMP_EMPTY, REP_UNKNOWN, 0, true,
    COMP_EMPTY, REP_UNKNOWN, 0, true);
// GLOBAL PC1.2.1 0x00B25F68 XB1.2.1 ? PC1.2 0x00B2CB88 PC1.1 0x00AE5170 PC1.0 0x00ACFB60 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::BUMPLUMA32(FORMAT_BUMPLUMA, 32, TILE_NONE,
    true, INVALID_RENDERER_HINT,
    COMP_OFFSET_U, REP_NORM_INT, 8, true,
    COMP_OFFSET_V, REP_NORM_INT, 8, true,
    COMP_LUMA, REP_NORM_INT, 8, false,
    COMP_PADDING, REP_UNKNOWN, 8, false);

// Compressed formats
// GLOBAL PC1.2.1 0x00B25FB0 XB1.2.1 ? PC1.2 0x00B2CBD0 PC1.1 0x00AE51B8 PC1.0 0x00ACFBA8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::DXT1(FORMAT_DXT1, COMP_COMPRESSED,
    REP_COMPRESSED, 0);
// GLOBAL PC1.2.1 0x00B25FF8 XB1.2.1 ? PC1.2 0x00B2CC18 PC1.1 0x00AE5200 PC1.0 0x00ACFBF0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::DXT3(FORMAT_DXT3, COMP_COMPRESSED,
    REP_COMPRESSED, 0);
// GLOBAL PC1.2.1 0x00B26040 XB1.2.1 ? PC1.2 0x00B2CC60 PC1.1 0x00AE5248 PC1.0 0x00ACFC38 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::DXT5(FORMAT_DXT5, COMP_COMPRESSED,
    REP_COMPRESSED, 0);

// Floating-point formats
// GLOBAL PC1.2.1 0x00B26088 XB1.2.1 ? PC1.2 0x00B2CCA8 PC1.1 0x00AE5290 PC1.0 0x00ACFC80 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::RGBA128(FORMAT_RGBA, 128, TILE_NONE, true,
    INVALID_RENDERER_HINT,
    COMP_RED, REP_FLOAT, 32, true, COMP_GREEN, REP_FLOAT, 32, true,
    COMP_BLUE, REP_FLOAT, 32, true, COMP_ALPHA, REP_FLOAT, 32, true);
// GLOBAL PC1.2.1 0x00B260D0 XB1.2.1 ? PC1.2 0x00B2CCF0 PC1.1 0x00AE59E0 PC1.0 0x00AD03D0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::RGBA64(FORMAT_RGBA, 64, TILE_NONE, true,
    INVALID_RENDERER_HINT,
    COMP_RED, REP_HALF, 16, true, COMP_GREEN, REP_HALF, 16, true,
    COMP_BLUE, REP_HALF, 16, true, COMP_ALPHA, REP_HALF, 16, true);
// GLOBAL PC1.2.1 0x00B261A8 XB1.2.1 ? PC1.2 0x00B2CDC8 PC1.1 0x00AE53B0 PC1.0 0x00ACFDA0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::RG64(FORMAT_TWO_CHANNEL, 64, TILE_NONE,
    true, INVALID_RENDERER_HINT,
    COMP_RED, REP_FLOAT, 32, true, COMP_GREEN, REP_FLOAT, 32, true,
    COMP_EMPTY, REP_UNKNOWN, 0, true, COMP_EMPTY, REP_UNKNOWN, 0, true);
// GLOBAL PC1.2.1 0x00B26160 XB1.2.1 ? PC1.2 0x00B2CD80 PC1.1 0x00AE52D8 PC1.0 0x00ACFCC8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::RG32(FORMAT_TWO_CHANNEL, 32, TILE_NONE,
    true, INVALID_RENDERER_HINT,
    COMP_RED, REP_HALF, 16, true, COMP_GREEN, REP_HALF, 16, true,
    COMP_EMPTY, REP_UNKNOWN, 0, true, COMP_EMPTY, REP_UNKNOWN, 0, true);
// GLOBAL PC1.2.1 0x00B26118 XB1.2.1 ? PC1.2 0x00B2CD38 PC1.1 0x00AE5320 PC1.0 0x00ACFD10 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::R32(FORMAT_ONE_CHANNEL, 32, TILE_NONE,
    true, INVALID_RENDERER_HINT,
    COMP_RED, REP_FLOAT, 32, true, COMP_EMPTY, REP_UNKNOWN, 0, true,
    COMP_EMPTY, REP_UNKNOWN, 0, true, COMP_EMPTY, REP_UNKNOWN, 0, true);
// GLOBAL PC1.2.1 0x00B261F0 XB1.2.1 ? PC1.2 0x00B2CE10 PC1.1 0x00AE5368 PC1.0 0x00ACFD58 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPixelFormat NiPixelFormat::R16(FORMAT_ONE_CHANNEL, 16, TILE_NONE,
    true, INVALID_RENDERER_HINT,
    COMP_RED, REP_HALF, 16, true, COMP_EMPTY, REP_UNKNOWN, 0, true,
    COMP_EMPTY, REP_UNKNOWN, 0, true, COMP_EMPTY, REP_UNKNOWN, 0, true);

// FUNCTION PC1.2.1 0x0070F2E0 XB1.2.1 ? PC1.2 0x008DA940 PC1.1 0x00709900 PC1.0 0x00709AE0 XB1.0 ?.
NiPixelFormat::NiPixelFormat()
{
    m_ucBitsPerPixel = 8;
    m_eFormat = FORMAT_PAL;
    m_uiRendererHint = 0xFFFFFFFF;
    m_uiExtraData = 0;
    m_uFlags = 1;
    m_eTiling = TILE_NONE;
    m_akComponents[0].m_eComponent = COMP_INDEX;
    m_akComponents[0].m_eRepresentation = REP_INDEX;
    m_akComponents[0].m_ucBitsPerComponent = 8;
    m_akComponents[0].m_bSigned = true;
    m_akComponents[1].m_eComponent = COMP_EMPTY;
    m_akComponents[1].m_eRepresentation = REP_UNKNOWN;
    m_akComponents[1].m_ucBitsPerComponent = 0;
    m_akComponents[1].m_bSigned = true;
    m_akComponents[2].m_eComponent = COMP_EMPTY;
    m_akComponents[2].m_eRepresentation = REP_UNKNOWN;
    m_akComponents[2].m_ucBitsPerComponent = 0;
    m_akComponents[2].m_bSigned = true;
    m_akComponents[3].m_eComponent = COMP_EMPTY;
    m_akComponents[3].m_eRepresentation = REP_UNKNOWN;
    m_akComponents[3].m_ucBitsPerComponent = 0;
    m_akComponents[3].m_bSigned = true;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0070F010 XB1.2.1 0x82600B68 PC1.2 0x008DA670 PC1.1 0x00709630 PC1.0 0x00709810 XB1.0 ?.
NiPixelFormat::NiPixelFormat(const NiPixelFormat& kFormat)
{
    memcpy(this, &kFormat, sizeof(NiPixelFormat));
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (false -> true; false -> true).
// FUNCTION PC1.2.1 0x0070F360 XB1.2.1 0x82600F10 PC1.2 0x008DA9C0 PC1.1 0x00709980 PC1.0 0x00709B60 XB1.0 ?.
NiPixelFormat NiPixelFormat::CreateFromRGBAMasks(UInt8 ucBitsPerPixel, UInt32 uiMaskRed, UInt32 uiMaskGreen, UInt32 uiMaskBlue, UInt32 uiMaskAlpha)
{
    NiPixelFormat kFormat = NiPixelFormat();
    kFormat.SetBitsPerPixel(ucBitsPerPixel);
    if (uiMaskAlpha == 0x00000000)
        kFormat.SetFormat(FORMAT_RGB);
    else
        kFormat.SetFormat(FORMAT_RGBA);
    kFormat.SetLittleEndian(true);
    kFormat.SetRendererHint(NiPixelFormat::INVALID_RENDERER_HINT);
    kFormat.SetTiling(TILE_NONE);
    
    NiPixelFormat::Component aeComps[4];
    unsigned char aucSizes[4];
    unsigned int auiMasks[4];

    auiMasks[0] = uiMaskRed;
    aeComps[0]  = COMP_RED;
    aucSizes[0] = CalcMaskSize(uiMaskRed);
    
    auiMasks[1] = uiMaskGreen;
    aeComps[1]  = COMP_GREEN;
    aucSizes[1] = CalcMaskSize(uiMaskGreen);
    
    auiMasks[2] = uiMaskBlue;
    aeComps[2]  = COMP_BLUE;
    aucSizes[2] = CalcMaskSize(uiMaskBlue);
    
    auiMasks[3] = uiMaskAlpha;
    aeComps[3]  = COMP_ALPHA;
    aucSizes[3] = CalcMaskSize(uiMaskAlpha);

    for (int i = 0; i < 3; i++)
    {
        if (auiMasks[i] != 0)
        {
            for (int j = i + 1; j < 3; j++)
            {
                if (auiMasks[i] > auiMasks[j])
                {
                    unsigned int uiTempMask = auiMasks[j];
                    unsigned char ucTempSize = aucSizes[j];
                    NiPixelFormat::Component eTempComp = aeComps[j];
                    auiMasks[j] = auiMasks[i];
                    aucSizes[j] = aucSizes[i];
                    aeComps[j] = aeComps[i];
                    auiMasks[i] = uiTempMask;
                    aucSizes[i] = ucTempSize;
                    aeComps[i] = eTempComp;
                }
            }
        }
    }

    unsigned int uiComponent = 0;
    for (unsigned int ui = 0; ui < 4; ui++)
    {
        if (auiMasks[ui] != 0)
        {
            kFormat.SetComponent(uiComponent, aeComps[ui],
                REP_NORM_INT, aucSizes[ui], true);
            uiComponent++;
        }
    }

    for (unsigned int uj = uiComponent; uj < 4; uj++)
    {
        kFormat.SetComponent(uiComponent, COMP_EMPTY,
            REP_UNKNOWN, 0, true);
        uiComponent++;
    }

    return kFormat;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 NiPixelFormat::CalcMaskSize(UInt32 uiMask)
{
    UInt32 uiTotal = 0;
    while (uiMask != 0)
    {
        uiTotal += uiMask & 1;
        uiMask >>= 1;
    }
    return uiTotal;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0070E260 XB1.2.1 0x826016D8 PC1.2 0x0089A980 PC1.1 0x006C65C0 PC1.0 0x006C64A0 XB1.0 ?.
bool NiPixelFormat::operator!=(const NiPixelFormat& Rhs) const
{
    if (Rhs.m_eFormat != m_eFormat || Rhs.m_uFlags != m_uFlags ||
        Rhs.m_eTiling != m_eTiling ||
        Rhs.m_ucBitsPerPixel != m_ucBitsPerPixel)
        return true;

    if (Rhs.m_uiRendererHint != m_uiRendererHint &&
        m_uiRendererHint != INVALID_RENDERER_HINT &&
        Rhs.m_uiRendererHint != INVALID_RENDERER_HINT)
        return true;

    for (int i = 0; i < NUM_COMPS; ++i)
    {
        if (Rhs.m_akComponents[i].m_eComponent !=
            m_akComponents[i].m_eComponent ||
            Rhs.m_akComponents[i].m_eRepresentation !=
            m_akComponents[i].m_eRepresentation ||
            Rhs.m_akComponents[i].m_ucBitsPerComponent !=
            m_akComponents[i].m_ucBitsPerComponent ||
            Rhs.m_akComponents[i].m_bSigned !=
            m_akComponents[i].m_bSigned)
            return true;
    }
    return false;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPixelFormat::NiPixelFormat(Format format, Component component,
    Representation representation, UInt8 bitsPerPixel)
{
    InitPixelFormat(format, bitsPerPixel, TILE_NONE, true,
        INVALID_RENDERER_HINT,
        component, representation, bitsPerPixel, true,
        COMP_EMPTY, REP_UNKNOWN, 0, true,
        COMP_EMPTY, REP_UNKNOWN, 0, true,
        COMP_EMPTY, REP_UNKNOWN, 0, true);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPixelFormat::NiPixelFormat(Format format, Component comp0,
    Representation rep0, UInt8 bits0, Component comp1, Representation rep1,
    UInt8 bits1)
{
    InitPixelFormat(format, bits0 + bits1, TILE_NONE, true,
        INVALID_RENDERER_HINT,
        comp0, rep0, bits0, true,
        comp1, rep1, bits1, true,
        COMP_EMPTY, REP_UNKNOWN, 0, true,
        COMP_EMPTY, REP_UNKNOWN, 0, true);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPixelFormat::NiPixelFormat(Format format, Component comp0,
    Representation rep0, UInt8 bits0, Component comp1, Representation rep1,
    UInt8 bits1, Component comp2, Representation rep2, UInt8 bits2)
{
    InitPixelFormat(format, bits0 + bits1 + bits2, TILE_NONE, true,
        INVALID_RENDERER_HINT,
        comp0, rep0, bits0, true,
        comp1, rep1, bits1, true,
        comp2, rep2, bits2, true,
        COMP_EMPTY, REP_UNKNOWN, 0, true);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPixelFormat::NiPixelFormat(Format format, Component comp0,
    Representation rep0, UInt8 bits0, Component comp1, Representation rep1,
    UInt8 bits1, Component comp2, Representation rep2, UInt8 bits2,
    Component comp3, Representation rep3, UInt8 bits3)
{
    InitPixelFormat(format, bits0 + bits1 + bits2 + bits3, TILE_NONE, true,
        INVALID_RENDERER_HINT,
        comp0, rep0, bits0, true,
        comp1, rep1, bits1, true,
        comp2, rep2, bits2, true,
        comp3, rep3, bits3, true);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPixelFormat::NiPixelFormat(Format format, UInt8 bitsPerPixel, Tiling tiling,
    bool littleEndian, UInt32 rendererHint,
    Component comp0, Representation rep0, UInt8 bits0, bool signed0,
    Component comp1, Representation rep1, UInt8 bits1, bool signed1,
    Component comp2, Representation rep2, UInt8 bits2, bool signed2,
    Component comp3, Representation rep3, UInt8 bits3, bool signed3)
{
    InitPixelFormat(format, bitsPerPixel, tiling, littleEndian, rendererHint,
        comp0, rep0, bits0, signed0,
        comp1, rep1, bits1, signed1,
        comp2, rep2, bits2, signed2,
        comp3, rep3, bits3, signed3);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPixelFormat::InitPixelFormat(Format format, UInt8 bitsPerPixel,
    Tiling tiling, bool littleEndian, UInt32 rendererHint,
    Component comp0, Representation rep0, UInt8 bits0, bool signed0,
    Component comp1, Representation rep1, UInt8 bits1, bool signed1,
    Component comp2, Representation rep2, UInt8 bits2, bool signed2,
    Component comp3, Representation rep3, UInt8 bits3, bool signed3)
{
    m_uFlags = 0;
    m_ucBitsPerPixel = bitsPerPixel;
    m_eFormat = format;
    m_uiRendererHint = rendererHint;
    m_uiExtraData = 0;
    SetLittleEndian(littleEndian);
    m_eTiling = tiling;

    m_akComponents[0].m_eComponent = comp0;
    m_akComponents[0].m_eRepresentation = rep0;
    m_akComponents[0].m_ucBitsPerComponent = bits0;
    m_akComponents[0].m_bSigned = signed0;

    m_akComponents[1].m_eComponent = comp1;
    m_akComponents[1].m_eRepresentation = rep1;
    m_akComponents[1].m_ucBitsPerComponent = bits1;
    m_akComponents[1].m_bSigned = signed1;

    m_akComponents[2].m_eComponent = comp2;
    m_akComponents[2].m_eRepresentation = rep2;
    m_akComponents[2].m_ucBitsPerComponent = bits2;
    m_akComponents[2].m_bSigned = signed2;

    m_akComponents[3].m_eComponent = comp3;
    m_akComponents[3].m_eRepresentation = rep3;
    m_akComponents[3].m_ucBitsPerComponent = bits3;
    m_akComponents[3].m_bSigned = signed3;
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0070F520 XB1.2.1 0x826011A8 PC1.2 0x008DAB80 PC1.1 0x00709B60 PC1.0 0x00709D40 XB1.0 ?.
void NiPixelFormat::LoadBinary(NiStream& kStream)
{
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 3, 0, 3))
    {
        NiStreamLoadEnum(kStream, m_eFormat);
        unsigned int auiColorMasks[4];

        for(unsigned int i = 0; i < 4; i++)
        {
            NiStreamLoadBinary(kStream, auiColorMasks[i]);
        }

        unsigned int uiBPP;
        NiStreamLoadBinary(kStream, uiBPP);
        m_ucBitsPerPixel = (unsigned char)uiBPP;
        unsigned int uiOldFastCompare;
        NiStreamLoadBinary(kStream, uiOldFastCompare);
        NiStreamLoadBinary(kStream, uiOldFastCompare);

        if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 11))
        {
            Tiling eTiling;
            NiStreamLoadEnum(kStream, eTiling);
        }

        ConvertOldPixelFormat(m_eFormat, m_ucBitsPerPixel, auiColorMasks);
    }
    else
    {
        NiStreamLoadEnum(kStream, m_eFormat);
        NiStreamLoadBinary(kStream, m_ucBitsPerPixel);
        NiStreamLoadBinary(kStream, m_uiRendererHint);
        NiStreamLoadBinary(kStream, m_uiExtraData);
        NiStreamLoadBinary(kStream, m_uFlags);
        NiStreamLoadEnum(kStream, m_eTiling);
               
        for (unsigned int ui = 0; ui < NUM_COMPS; ui++)
        {
            NiStreamLoadEnum(kStream, 
                m_akComponents[ui].m_eComponent);
            NiStreamLoadEnum(kStream, 
                m_akComponents[ui].m_eRepresentation);
            NiStreamLoadBinary(kStream, 
                m_akComponents[ui].m_ucBitsPerComponent);
            NiBool kBool;
            NiStreamLoadBinary(kStream, kBool);
            m_akComponents[ui].m_bSigned = kBool > 0 ? true : false;
        }
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0070F030 XB1.2.1 ? PC1.2 0x008DA690 PC1.1 0x00709650 PC1.0 0x00709830 XB1.0 ?.
void NiPixelFormat::ConvertOldPixelFormat(Format eFormat, UInt8 ucBPP, UInt32 auiColorMasks[4])
{
    m_uFlags = 0;
    m_ucBitsPerPixel = ucBPP;
    m_eFormat = eFormat;
    m_uiRendererHint = INVALID_RENDERER_HINT;
    m_uiExtraData = 0;
    SetLittleEndian(true);
    m_eTiling = TILE_NONE;

#ifdef _DEBUG
    const char* pcInvalidString = 
        "Invalid Pre-Gamebryo 2.0 pixel format found!\n"
        "Please re-export this asset.\n";
#endif

    switch(eFormat)
    {
    case FORMAT_RGB:
        switch (ucBPP)
        {
        case 24:
                    if (auiColorMasks[0] == 0x000000ff && 
                        auiColorMasks[1] == 0x0000ff00 &&
                        auiColorMasks[2] == 0x00ff0000 && 
                        auiColorMasks[3] == 0x00000000)
                    {
                        *(this) = RGB24;
                    }
            else if (auiColorMasks[0] == 0x00ff0000 &&
                        auiColorMasks[1] == 0x0000ff00 &&
                        auiColorMasks[2] == 0x000000ff && 
                auiColorMasks[3] == 0x00000000)
                    {
                        *(this) = BGR888;
                    }
            else
                    {
                        SetFormat(FORMAT_UNKNOWN);
                        ((void)0);
                    }
            break;
        case 16:
                    if (auiColorMasks[0] == 0x0000f800 && 
                        auiColorMasks[1] == 0x000007e0 &&
                        auiColorMasks[2] == 0x0000001f && 
                        auiColorMasks[3] == 0x00000000)
                    {
                        *(this) = BGR565;
                    }
            else
                    {
                        SetFormat(FORMAT_UNKNOWN);
                        ((void)0);
                    }
            break;
        default:
                    SetFormat(FORMAT_UNKNOWN);
                    ((void)0);
            break;
        }
        break;
    case FORMAT_RGBA:
        switch (ucBPP)
        {
        case 32:
                    if (auiColorMasks[0] == 0x00ff0000 && 
                        auiColorMasks[1] == 0x0000ff00 &&
                        auiColorMasks[2] == 0x000000ff && 
                        auiColorMasks[3] == 0xff000000)
                    {
                        *(this) = BGRA8888;
                    }
            else
                    {
                        *(this) = RGBA32;
                    }
            break;
        case 16:
                    if (auiColorMasks[0] == 0x0000001f && 
                        auiColorMasks[1] == 0x000003e0 &&
                        auiColorMasks[2] == 0x00007c00 && 
                        auiColorMasks[3] == 0x00008000)
                    {
                        *(this) = RGBA16;
                    }
            else if (auiColorMasks[0] == 0x00007c00 &&
                        auiColorMasks[1] == 0x000003e0 &&
                        auiColorMasks[2] == 0x0000001f && 
                auiColorMasks[3] == 0x00008000)
                    {
                        *(this) = BGRA16;
                    }
            else if (auiColorMasks[0] == 0x0000f00 &&
                        auiColorMasks[1] == 0x000000f0 &&
                        auiColorMasks[2] == 0x0000000f && 
                auiColorMasks[3] == 0x0000f000)
                    {
                        *(this) = BGRA4444;
                    }
            else
                    {
                        SetFormat(FORMAT_UNKNOWN);
                        ((void)0);
                    }
            break;
        default:
                    SetFormat(FORMAT_UNKNOWN);
                    ((void)0);
            break;
        }
        break;
    case FORMAT_PAL:
            switch(ucBPP)
            {
                case 8:
                    *(this) = PAL8;
                    break;
                default:
                    SetFormat(FORMAT_UNKNOWN);
                    ((void)0);
                    break;
            }
        break;
    case FORMAT_PALALPHA:
            switch(ucBPP)
            {
                case 8:
                    *(this) = PALA8;
                    break;
                default:                    
                    SetFormat(FORMAT_UNKNOWN);
                    ((void)0);
                    break;
            }
        break;
    case FORMAT_DXT1:
            *(this) = DXT1;
        break;
    case FORMAT_DXT3:
            *(this) = DXT3;
        break;
    case FORMAT_DXT5:
            *(this) = DXT5;
        break;
    case FORMAT_BUMP:
            assert(ucBPP == 16);
            *(this) = BUMP16;
        break;
    case FORMAT_BUMPLUMA:
            assert(ucBPP == 32);
            *(this) = BUMPLUMA32;
        break;
    default:
            SetFormat(FORMAT_UNKNOWN);
            ((void)0);
        break;
    }
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0070F7B0 XB1.2.1 0x826014B8 PC1.2 0x008DAE10 PC1.1 0x00709DE0 PC1.0 0x00709FC0 XB1.0 ?.
void NiPixelFormat::SaveBinary(NiStream& kStream)
{
    NiStreamSaveEnum(kStream, m_eFormat);
    NiStreamSaveBinary(kStream, m_ucBitsPerPixel);
    NiStreamSaveBinary(kStream, m_uiRendererHint);
    NiStreamSaveBinary(kStream, m_uiExtraData);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveEnum(kStream, m_eTiling);

    for (UInt32 i = 0; i < NUM_COMPS; ++i)
    {
        NiStreamSaveEnum(kStream, m_akComponents[i].m_eComponent);
        NiStreamSaveEnum(kStream, m_akComponents[i].m_eRepresentation);
        NiStreamSaveBinary(kStream, m_akComponents[i].m_ucBitsPerComponent);
        UInt8 kBool = m_akComponents[i].m_bSigned;
        NiStreamSaveBinary(kStream, kBool);
    }
}
