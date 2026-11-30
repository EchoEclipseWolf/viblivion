// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9PixelFormat.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x0076BEF0 XB1.2.1 0x825C0AD8 PC1.2 0x008A4F00 PC1.1 0x006D0BA0 PC1.0 0x006D0B70 XB1.0 ?.
SInt32 NiDX9PixelFormat::DetermineD3DFormat(const NiPixelFormat& kDesc)
{
    D3DFORMAT eD3DFmt = (D3DFORMAT)kDesc.GetRendererHint();
    NiPixelFormat::Format eFormat = kDesc.GetFormat();
    unsigned char ucBPP = kDesc.GetBitsPerPixel();

    if (eD3DFmt != NiPixelFormat::INVALID_RENDERER_HINT)
        return eD3DFmt;

    eD3DFmt = D3DFMT_UNKNOWN;
    switch (eFormat)
    {
    case NiPixelFormat::FORMAT_RGB:
        switch (ucBPP)
        {
        case 8:
            if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0xE0)
                eD3DFmt = D3DFMT_R3G3B2;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x00)
                eD3DFmt = D3DFMT_L8;
            break;
        case 16:
            if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0xF800)
                eD3DFmt = D3DFMT_R5G6B5;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x7C00)
                eD3DFmt = D3DFMT_X1R5G5B5;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x0F00)
                eD3DFmt = D3DFMT_X4R4G4B4;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0)
                eD3DFmt = D3DFMT_L16;
            break;
        case 24:
            eD3DFmt = D3DFMT_R8G8B8;
            break;
        case 32:
            if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x00FF0000)
                eD3DFmt = D3DFMT_X8R8G8B8;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x000000FF)
                eD3DFmt = D3DFMT_X8B8G8R8;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0xFFFF0000)
                eD3DFmt = D3DFMT_G16R16;

            break;
        default:
            eD3DFmt = D3DFMT_UNKNOWN;
            break;
        }
        break;
    case NiPixelFormat::FORMAT_RGBA:
        switch (ucBPP)
        {
        case 8:
            if (kDesc.GetMask(NiPixelFormat::COMP_LUMA) == 0)
                eD3DFmt = D3DFMT_A8;
            else if (kDesc.GetMask(NiPixelFormat::COMP_LUMA) == 0x0F)
                eD3DFmt = D3DFMT_A4L4;
            break;
        case 16:
            if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x7C00)
                eD3DFmt = D3DFMT_A1R5G5B5;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x0F00)
                eD3DFmt = D3DFMT_A4R4G4B4;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x00E0)
                eD3DFmt = D3DFMT_A8R3G3B2;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0)
                eD3DFmt = D3DFMT_A8L8;
            break;
        case 24:
            eD3DFmt = D3DFMT_UNKNOWN;
            break;
        case 32:
            if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x00FF0000)
                eD3DFmt = D3DFMT_A8R8G8B8;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x000003FF)
                eD3DFmt = D3DFMT_A2B10G10R10;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x000000FF)
                eD3DFmt = D3DFMT_A8B8G8R8;
            else if (kDesc.GetMask(NiPixelFormat::COMP_RED) == 0x3FF00000)
                eD3DFmt = D3DFMT_A2R10G10B10;
            break;
        case 64:
            eD3DFmt = D3DFMT_A16B16G16R16F;
            break;
        case 128:
            eD3DFmt = D3DFMT_A32B32G32R32F;
            break;
        default:
            eD3DFmt = D3DFMT_UNKNOWN;
            break;
        }
        break;
    case NiPixelFormat::FORMAT_PAL:
        //  Make sure there is a palette
        if (kDesc.GetPalettized() == false)
        {
            ((void)0);
        }
        eD3DFmt = D3DFMT_P8;
        break;
    case NiPixelFormat::FORMAT_PALALPHA:
        eD3DFmt = D3DFMT_UNKNOWN;
        break;
    case NiPixelFormat::FORMAT_DXT1:
        eD3DFmt = D3DFMT_DXT1;
        break;
    case NiPixelFormat::FORMAT_DXT3:
        eD3DFmt = D3DFMT_DXT3;
        break;
    case NiPixelFormat::FORMAT_DXT5:
        eD3DFmt = D3DFMT_DXT5;
        break;
    case NiPixelFormat::FORMAT_BUMP:
        eD3DFmt = D3DFMT_V8U8;
        break;
    case NiPixelFormat::FORMAT_BUMPLUMA:
        if (ucBPP == 16)
            eD3DFmt = D3DFMT_L6V5U5;
        else if (ucBPP == 32)
            eD3DFmt = D3DFMT_X8L8V8U8;
        break;
    case NiPixelFormat::FORMAT_RENDERERSPECIFIC:
        eD3DFmt = D3DFMT_UNKNOWN;
        break;
    case NiPixelFormat::FORMAT_ONE_CHANNEL:
        switch(ucBPP)
        {
            case 8:
                if (kDesc.GetMask(NiPixelFormat::COMP_ALPHA) == 0)
                    eD3DFmt = D3DFMT_L8;
                else
                    eD3DFmt = D3DFMT_A8;
                break;
            case 16:
                eD3DFmt = D3DFMT_R16F;
                break;
            case 32:
                eD3DFmt = D3DFMT_R32F;
                break;
        }
        break;
    case NiPixelFormat::FORMAT_TWO_CHANNEL:
        switch(ucBPP)
        {
            case 16:
                eD3DFmt = D3DFMT_A8L8;
                break;
            case 32:
                eD3DFmt = D3DFMT_G16R16F;
                break;
            case 64:
                eD3DFmt = D3DFMT_G32R32F;
                break;
        }
        break;
    case NiPixelFormat::FORMAT_THREE_CHANNEL:
        eD3DFmt = D3DFMT_UNKNOWN;
        break;
    case NiPixelFormat::FORMAT_FOUR_CHANNEL:
        switch(ucBPP)
        {
            case 32:
                eD3DFmt = D3DFMT_A8R8G8B8;
                break;
            case 64:
                eD3DFmt = D3DFMT_A16B16G16R16F;
                break;
            case 128:
                eD3DFmt = D3DFMT_A32B32G32R32F;
                break;
        }
        break;
    case NiPixelFormat::FORMAT_DEPTH_STENCIL:
        switch(ucBPP)
        {
            case 32:
            {
                switch(kDesc.GetBits(NiPixelFormat::COMP_STENCIL))
                {
                default:
                case 0:
                    if (kDesc.GetBits(NiPixelFormat::COMP_DEPTH) == 24)
                        return D3DFMT_D24X8;
                    return D3DFMT_D32;
                case 4:
                    return D3DFMT_D24X4S4;
                case 8:
                    return D3DFMT_D24S8;
                }
            }
            break;
            case 16:
            {
                if (kDesc.GetBits(NiPixelFormat::COMP_STENCIL) == 1)
                    return D3DFMT_D15S1;
                else 
                    return D3DFMT_D16;
            }
            break;
        }
        break;
    }

    return eD3DFmt;
}

// The D3D formats the NiPixelFormat statics do not cover.
// GLOBAL PC1.2.1 0x00B264C0 XB1.2.1 ? PC1.2 0x00B2D0E0 PC1.1 0x00AE56C8 PC1.0 0x00AD00B8 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_X1R5G5B5(NiPixelFormat::FORMAT_RGB, 16,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_BLUE, NiPixelFormat::REP_NORM_INT, 5, true,
    NiPixelFormat::COMP_GREEN, NiPixelFormat::REP_NORM_INT, 5, true,
    NiPixelFormat::COMP_RED, NiPixelFormat::REP_NORM_INT, 5, true,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_UNKNOWN, 1, true);

// GLOBAL PC1.2.1 0x00B262C8 XB1.2.1 ? PC1.2 0x00B2CEE8 PC1.1 0x00AE54D0 PC1.0 0x00ACFEC0 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_R3G3B2(NiPixelFormat::FORMAT_RGB, 10,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_BLUE, NiPixelFormat::REP_NORM_INT, 2, true,
    NiPixelFormat::COMP_GREEN, NiPixelFormat::REP_NORM_INT, 3, true,
    NiPixelFormat::COMP_RED, NiPixelFormat::REP_NORM_INT, 3, true,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_UNKNOWN, 2, true);

// GLOBAL PC1.2.1 0x00B26310 XB1.2.1 ? PC1.2 0x00B2CF30 PC1.1 0x00AE5518 PC1.0 0x00ACFF08 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_A8R3G3B2(NiPixelFormat::FORMAT_RGBA, 16,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_BLUE, NiPixelFormat::REP_NORM_INT, 2, true,
    NiPixelFormat::COMP_GREEN, NiPixelFormat::REP_NORM_INT, 3, true,
    NiPixelFormat::COMP_RED, NiPixelFormat::REP_NORM_INT, 3, true,
    NiPixelFormat::COMP_ALPHA, NiPixelFormat::REP_NORM_INT, 8, true);

// GLOBAL PC1.2.1 0x00B26550 XB1.2.1 ? PC1.2 0x00B2D170 PC1.1 0x00AE5758 PC1.0 0x00AD0148 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_X4R4G4B4(NiPixelFormat::FORMAT_RGB, 16,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_BLUE, NiPixelFormat::REP_NORM_INT, 4, true,
    NiPixelFormat::COMP_GREEN, NiPixelFormat::REP_NORM_INT, 4, true,
    NiPixelFormat::COMP_RED, NiPixelFormat::REP_NORM_INT, 4, true,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_NORM_INT, 4, true);

// GLOBAL PC1.2.1 0x00B266B8 XB1.2.1 ? PC1.2 0x00B2D2D8 PC1.1 0x00AE58C0 PC1.0 0x00AD02B0 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_A2B10G10R10(NiPixelFormat::FORMAT_RGBA, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_RED, NiPixelFormat::REP_NORM_INT, 10, true,
    NiPixelFormat::COMP_GREEN, NiPixelFormat::REP_NORM_INT, 10, true,
    NiPixelFormat::COMP_BLUE, NiPixelFormat::REP_NORM_INT, 10, true,
    NiPixelFormat::COMP_ALPHA, NiPixelFormat::REP_NORM_INT, 2, true);

// GLOBAL PC1.2.1 0x00B26670 XB1.2.1 ? PC1.2 0x00B2D290 PC1.1 0x00AE5878 PC1.0 0x00AD0268 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_X8B8G8R8(NiPixelFormat::FORMAT_RGB, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_RED, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_GREEN, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_BLUE, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_UNKNOWN, 8, true);

// GLOBAL PC1.2.1 0x00B26748 XB1.2.1 ? PC1.2 0x00B2D368 PC1.1 0x00AE5950 PC1.0 0x00AD0340 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_G16R16(NiPixelFormat::FORMAT_TWO_CHANNEL, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_GREEN, NiPixelFormat::REP_NORM_INT, 16, true,
    NiPixelFormat::COMP_RED, NiPixelFormat::REP_NORM_INT, 16, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26700 XB1.2.1 ? PC1.2 0x00B2D320 PC1.1 0x00AE5908 PC1.0 0x00AD02F8 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_A2R10G10B10(NiPixelFormat::FORMAT_RGBA, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_BLUE, NiPixelFormat::REP_NORM_INT, 10, true,
    NiPixelFormat::COMP_GREEN, NiPixelFormat::REP_NORM_INT, 10, true,
    NiPixelFormat::COMP_RED, NiPixelFormat::REP_NORM_INT, 10, true,
    NiPixelFormat::COMP_ALPHA, NiPixelFormat::REP_NORM_INT, 2, true);

// GLOBAL PC1.2.1 0x00B267D8 XB1.2.1 ? PC1.2 0x00B2D3F8 PC1.1 0x00AE4F78 PC1.0 0x00ACF968 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_A8P8(NiPixelFormat::FORMAT_TWO_CHANNEL, 16,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_INDEX, NiPixelFormat::REP_INDEX, 8, true,
    NiPixelFormat::COMP_ALPHA, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26820 XB1.2.1 ? PC1.2 0x00B2D440 PC1.1 0x00AE5A70 PC1.0 0x00AD0460 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_L8(NiPixelFormat::FORMAT_ONE_CHANNEL, 8,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_LUMA, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26868 XB1.2.1 ? PC1.2 0x00B2D488 PC1.1 0x00AE5AB8 PC1.0 0x00AD04A8 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_L16(NiPixelFormat::FORMAT_ONE_CHANNEL, 16,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_LUMA, NiPixelFormat::REP_NORM_INT, 16, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B268B0 XB1.2.1 ? PC1.2 0x00B2D4D0 PC1.1 0x00AE5B00 PC1.0 0x00AD04F0 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_A8L8(NiPixelFormat::FORMAT_TWO_CHANNEL, 16,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_LUMA, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_ALPHA, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B268F8 XB1.2.1 ? PC1.2 0x00B2D518 PC1.1 0x00AE5128 PC1.0 0x00ACFB18 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_A4L4(NiPixelFormat::FORMAT_TWO_CHANNEL, 8,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_LUMA, NiPixelFormat::REP_NORM_INT, 4, true,
    NiPixelFormat::COMP_ALPHA, NiPixelFormat::REP_NORM_INT, 4, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26940 XB1.2.1 ? PC1.2 0x00B2D560 PC1.1 0x00AE5B90 PC1.0 0x00AD0580 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_Q8W8V8U8(NiPixelFormat::FORMAT_BUMP, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_OFFSET_U, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_OFFSET_V, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_OFFSET_W, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_OFFSET_Q, NiPixelFormat::REP_NORM_INT, 8, true);

// GLOBAL PC1.2.1 0x00B26988 XB1.2.1 ? PC1.2 0x00B2D5A8 PC1.1 0x00AE5D88 PC1.0 0x00AD0778 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_V16U16(NiPixelFormat::FORMAT_BUMP, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_OFFSET_U, NiPixelFormat::REP_NORM_INT, 16, true,
    NiPixelFormat::COMP_OFFSET_V, NiPixelFormat::REP_NORM_INT, 16, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26B80 XB1.2.1 ? PC1.2 0x00B2D7A0 PC1.1 0x00AE5CF8 PC1.0 0x00AD06E8 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_Q16W16V16U16(NiPixelFormat::FORMAT_ONE_CHANNEL, 64,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_UNKNOWN, 64, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26AF0 XB1.2.1 ? PC1.2 0x00B2D710 PC1.1 0x00AE5998 PC1.0 0x00AD0388 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_CxV8U8(NiPixelFormat::FORMAT_ONE_CHANNEL, 16,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_UNKNOWN, 16, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26A18 XB1.2.1 ? PC1.2 0x00B2D638 PC1.1 0x00AE5BD8 PC1.0 0x00AD05C8 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_X8L8V8U8(NiPixelFormat::FORMAT_BUMPLUMA, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_OFFSET_U, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_OFFSET_V, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_LUMA, NiPixelFormat::REP_NORM_INT, 8, false,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_UNKNOWN, 8, false);

// GLOBAL PC1.2.1 0x00B269D0 XB1.2.1 ? PC1.2 0x00B2D5F0 PC1.1 0x00AE5E18 PC1.0 0x00AD0808 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_A2W10V10U10(NiPixelFormat::FORMAT_BUMP, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_OFFSET_U, NiPixelFormat::REP_NORM_INT, 10, true,
    NiPixelFormat::COMP_OFFSET_V, NiPixelFormat::REP_NORM_INT, 11, true,
    NiPixelFormat::COMP_OFFSET_W, NiPixelFormat::REP_NORM_INT, 11, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26BC8 XB1.2.1 ? PC1.2 0x00B2D7E8 PC1.1 0x00AE5E60 PC1.0 0x00AD0850 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_D16_LOCKABLE(NiPixelFormat::FORMAT_DEPTH_STENCIL, 16,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_DEPTH, NiPixelFormat::REP_NORM_INT, 16, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26C10 XB1.2.1 ? PC1.2 0x00B2D830 PC1.1 0x00AE5EA8 PC1.0 0x00AD0898 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_D32(NiPixelFormat::FORMAT_DEPTH_STENCIL, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_DEPTH, NiPixelFormat::REP_NORM_INT, 32, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26C58 XB1.2.1 ? PC1.2 0x00B2D878 PC1.1 0x00AE5F38 PC1.0 0x00AD0928 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_D15S1(NiPixelFormat::FORMAT_DEPTH_STENCIL, 16,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_STENCIL, NiPixelFormat::REP_NORM_INT, 1, true,
    NiPixelFormat::COMP_DEPTH, NiPixelFormat::REP_NORM_INT, 15, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26CA0 XB1.2.1 ? PC1.2 0x00B2D8C0 PC1.1 0x00AE5F80 PC1.0 0x00AD0970 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_D24S8(NiPixelFormat::FORMAT_DEPTH_STENCIL, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_STENCIL, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_DEPTH, NiPixelFormat::REP_NORM_INT, 24, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26D30 XB1.2.1 ? PC1.2 0x00B2D950 PC1.1 0x00AE5D40 PC1.0 0x00AD0730 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_D24X8(NiPixelFormat::FORMAT_DEPTH_STENCIL, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_NORM_INT, 8, true,
    NiPixelFormat::COMP_DEPTH, NiPixelFormat::REP_NORM_INT, 24, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26D78 XB1.2.1 ? PC1.2 0x00B2D998 PC1.1 0x00AE5DD0 PC1.0 0x00AD07C0 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_D24X4S4(NiPixelFormat::FORMAT_DEPTH_STENCIL, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_STENCIL, NiPixelFormat::REP_NORM_INT, 4, true,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_NORM_INT, 4, true,
    NiPixelFormat::COMP_DEPTH, NiPixelFormat::REP_NORM_INT, 24, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26B38 XB1.2.1 ? PC1.2 0x00B2D758 PC1.1 0x00AE53F8 PC1.0 0x00ACFDE8 XB1.0 ?. Name src: inferred
static const NiPixelFormat kD3DFMT_D32F_LOCKABLE(NiPixelFormat::FORMAT_ONE_CHANNEL, 32,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_UNKNOWN, 32, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// GLOBAL PC1.2.1 0x00B26AA8 XB1.2.1 ? PC1.2 0x00B2D6C8 PC1.1 0x00AE5CB0 PC1.0 0x00AD06A0 XB1.0 ?. Name src: inferred
static const NiPixelFormat kUnknownFormat(NiPixelFormat::FORMAT_ONE_CHANNEL, 0,
    NiPixelFormat::TILE_NONE, true, NiPixelFormat::INVALID_RENDERER_HINT,
    NiPixelFormat::COMP_PADDING, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true,
    NiPixelFormat::COMP_EMPTY, NiPixelFormat::REP_UNKNOWN, 0, true);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076C3B0 XB1.2.1 ? PC1.2 0x008A53C0 PC1.1 0x006D1060 PC1.0 0x006D1030 XB1.0 ?.
void NiDX9PixelFormat::InitFromD3DFormat(SInt32 format,
    NiPixelFormat& result)
{
    const NiPixelFormat* pkSource;
    switch (format)
    {
    case 20: pkSource = &NiPixelFormat::BGR888; break;
    case 21: pkSource = &NiPixelFormat::BGRA8888; break;
    case 22: pkSource = &NiPixelFormat::BGRX8888; break;
    case 23: pkSource = &NiPixelFormat::BGR565; break;
    case 24: pkSource = &kD3DFMT_X1R5G5B5; break;
    case 25: pkSource = &NiPixelFormat::BGRA5551; break;
    case 26: pkSource = &NiPixelFormat::BGRA4444; break;
    case 27: pkSource = &kD3DFMT_R3G3B2; break;
    case 28: pkSource = &NiPixelFormat::A8; break;
    case 29: pkSource = &kD3DFMT_A8R3G3B2; break;
    case 30: pkSource = &kD3DFMT_X4R4G4B4; break;
    case 31: pkSource = &kD3DFMT_A2B10G10R10; break;
    case 32: pkSource = &NiPixelFormat::RGBA32; break;
    case 33: pkSource = &kD3DFMT_X8B8G8R8; break;
    case 34: pkSource = &kD3DFMT_G16R16; break;
    case 35: pkSource = &kD3DFMT_A2R10G10B10; break;
    case 36: pkSource = &NiPixelFormat::RGBA64; break;
    case 40: pkSource = &kD3DFMT_A8P8; break;
    case 41: pkSource = &NiPixelFormat::PAL8; break;
    case 50: pkSource = &kD3DFMT_L8; break;
    case 81: pkSource = &kD3DFMT_L16; break;
    case 51: pkSource = &kD3DFMT_A8L8; break;
    case 52: pkSource = &kD3DFMT_A4L4; break;
    case 60: pkSource = &NiPixelFormat::BUMP16; break;
    case 63: pkSource = &kD3DFMT_Q8W8V8U8; break;
    case 64: pkSource = &kD3DFMT_V16U16; break;
    case 110: pkSource = &kD3DFMT_Q16W16V16U16; break;
    case 117: pkSource = &kD3DFMT_CxV8U8; break;
    case 61: pkSource = &NiPixelFormat::BUMPLUMA556; break;
    case 62: pkSource = &kD3DFMT_X8L8V8U8; break;
    case 67: pkSource = &kD3DFMT_A2W10V10U10; break;
    case 70: pkSource = &kD3DFMT_D16_LOCKABLE; break;
    case 71: pkSource = &kD3DFMT_D32; break;
    case 73: pkSource = &kD3DFMT_D15S1; break;
    case 75: pkSource = &kD3DFMT_D24S8; break;
    case 77: pkSource = &kD3DFMT_D24X8; break;
    case 79: pkSource = &kD3DFMT_D24X4S4; break;
    case 80: pkSource = &kD3DFMT_D16_LOCKABLE; break;
    case 82:
    case 83: pkSource = &kD3DFMT_D32F_LOCKABLE; break;
    case 111: pkSource = &NiPixelFormat::R16; break;
    case 112: pkSource = &NiPixelFormat::RG32; break;
    case 113: pkSource = &NiPixelFormat::RGBA64; break;
    case 114: pkSource = &NiPixelFormat::R32; break;
    case 115: pkSource = &NiPixelFormat::RG64; break;
    case 116: pkSource = &NiPixelFormat::RGBA128; break;
    case 0x31545844: pkSource = &NiPixelFormat::DXT1; break;
    case 0x33545844: pkSource = &NiPixelFormat::DXT3; break;
    case 0x35545844: pkSource = &NiPixelFormat::DXT5; break;
    default: pkSource = &kUnknownFormat; break;
    }

    result = *pkSource;
    result.SetRendererHint(format);
    result.SetExtraData(0);
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
// FUNCTION PC1.2.1 0x0076C6D0 XB1.2.1 0x825C1660 PC1.2 0x008A56E0 PC1.1 0x006D1380 PC1.0 0x006D1350 XB1.0 ?.
NiPixelFormat* NiDX9PixelFormat::CreateFromD3DFormat(SInt32 eD3DFmt)
{
    NiPixelFormat* pkFormat = new NiPixelFormat();
    InitFromD3DFormat(eD3DFmt, *pkFormat);
    return pkFormat;
}
