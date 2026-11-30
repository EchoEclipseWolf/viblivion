// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDDSReader.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiDDSReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

#define NI_UNPACK_DDS_PIXEL(source, bits, mask, shift, quantization) \
    ((UInt8)((((*(source)) & (bits).mask) >> (bits).shift) << \
    (bits).quantization))

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00736360 XB1.2.1 0x82630088 PC1.2 0x00905D50 PC1.1 0x007B9B50 PC1.0 0x007B9A90 XB1.0 ?.
NiDDSReader::NiDDSReader()
{
    m_uiHeight = 0;
    m_uiWidth = 0;
    m_kOriginalFormat = NiPixelFormat::DXT1;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiDDSReader::~NiDDSReader()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007362A0 XB1.2.1 0x8262FFC0 PC1.2 0x00905C90 PC1.1 0x007B9A90 PC1.0 0x007B99D0 XB1.0 ?.
bool NiDDSReader::CanReadFile(const char* pcFileExtension) const
{
    if (!NiStricmp(pcFileExtension, ".dds"))
        return true;
    else
        return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007362C0 XB1.2.1 ? PC1.2 0x00905CB0 PC1.1 0x007B9AB0 PC1.0 0x007B99F0 XB1.0 ?.
bool NiDDSReader::ValidateRGBABitmasks(UInt32 uiRedMask, UInt32 uiGreenMask, UInt32 uiBlueMask, UInt32 uiAlphaMask, UInt32 uiBitsPerPixel)
{
    switch (uiBitsPerPixel)
    {
        case 32:
        case 24:
        case 16:
            {
                return true;
            }
        
    };

    return false;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007362E0 XB1.2.1 0x8262FFF8 PC1.2 0x00905CD0 PC1.1 0x007B9AD0 PC1.0 0x007B9A10 XB1.0 ?.
NiPixelFormat NiDDSReader::ComputeFinalFormat(NiPixelFormat kSrcFormat)
{
    switch(kSrcFormat.GetBitsPerPixel())
    {
        case 32:
            return NiPixelFormat::RGBA32;
            break;
        case 16:
            if (kSrcFormat.GetMask(NiPixelFormat::COMP_ALPHA) != 0)
                return NiPixelFormat::RGBA32;
            else
                return NiPixelFormat::RGB24;
            break;
        case 24:
            return NiPixelFormat::RGB24;
            break;
    }
    return kSrcFormat;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x006ED6A0 XB1.2.1 ? PC1.2 0x008C3730 PC1.1 0x006E73C0 PC1.0 0x006E7520 XB1.0 ?.
void __cdecl NiDDSLoadU32(NiFile* file, UInt32* value)
{
    NiBinaryStreamLoad(file, value, 1);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007363F0 XB1.2.1 0x826300F8 PC1.2 0x00905DE0 PC1.1 0x007B9BD0 PC1.0 0x007B9B10 XB1.0 ?.
bool NiDDSReader::ReadHeader(NiFile& kIst, UInt32& uiWidth, UInt32& uiHeight,
    NiPixelFormat& kFormat, bool& bMipmap, UInt32& uiFaces)
{
    // Since the reader is usually owned by a static image converter class,
    // we lock for safety.
    m_kReadCriticalSection.Lock();

    UInt32 uiTemp;
    UInt32 magicNumber;
    NiBinaryStreamLoad(&kIst, &magicNumber, 1);
    if (magicNumber != 0x20534444)
    {
        UInt32 swapped = magicNumber;
        NiEndian::Swap32(reinterpret_cast<char*>(&swapped), 1);
        if (swapped == 0x20534444)
        {
            // swap and continue loading
            kIst.SetEndianSwap(true);
        }
        else
        {
            m_kReadCriticalSection.Unlock();
            return false;
        }
    }

    // surface description header
    unsigned int uiSize;
    NiStreamLoadBinary(kIst, uiSize); // size
    if (uiSize != 124)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    UInt32 flags;
    NiBinaryStreamLoad(&kIst, &flags, 1);
    const UInt32 uiRequiredFlags = 0x00000001 | 0x00000002 | 0x00001000 |
        0x00000004;
    if ((flags & uiRequiredFlags) != uiRequiredFlags)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    NiBinaryStreamLoad(&kIst, &m_uiHeight, 1);
    NiBinaryStreamLoad(&kIst, &m_uiWidth, 1);
    NiBinaryStreamLoad(&kIst, &uiTemp, 1);
    NiBinaryStreamLoad(&kIst, &uiTemp, 1);
    if ((flags & 0x00800000) && uiTemp)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    UInt32 mipmapCount;
    NiBinaryStreamLoad(&kIst, &mipmapCount, 1);
    kIst.Seek(4 * 11, NiFile::ms_iSeekCur);

    NiBinaryStreamLoad(&kIst, &uiTemp, 1);
    UInt32 formatFlags;
    NiBinaryStreamLoad(&kIst, &formatFlags, 1);
    UInt32 compressionCode;
    NiBinaryStreamLoad(&kIst, &compressionCode, 1);

    m_bIsEndianConverted = false;
    if (formatFlags & 0x00000004)
    {
        switch (compressionCode)
        {
        case 0x31545844:
            m_kOriginalFormat = NiPixelFormat::DXT1;
            break;
        case 0x33545844:
            m_kOriginalFormat = NiPixelFormat::DXT3;
            break;
        case 0x35545844:
            m_kOriginalFormat = NiPixelFormat::DXT5;
            break;
        case 0x0000006F:
            m_kOriginalFormat = NiPixelFormat::R16;
            break;
        case 0x00000070:
            m_kOriginalFormat = NiPixelFormat::RG32;
            break;
        case 0x00000071:
            m_kOriginalFormat = NiPixelFormat::RGBA64;
            break;
        case 0x00000072:
            m_kOriginalFormat = NiPixelFormat::R32;
            break;
        case 0x00000073:
            m_kOriginalFormat = NiPixelFormat::RG64;
            break;
        case 0x00000074:
            m_kOriginalFormat = NiPixelFormat::RGBA128;
            break;
        default:
            m_kReadCriticalSection.Unlock();
            return false;
                break;
        }

        kFormat = m_kOriginalFormat;
        // Ignore the following fields for compressed textures:
        //  dwRGBBitCount
        //  dwRBitMask
        //  dwGBitMask
        //  dwBBitMask
        //  dwRGBAlphaBitMask

        kIst.Seek(4*5,NiFile::ms_iSeekCur);
    }
    else if (formatFlags & 0x00000040)
    {
        UInt32 bitsPerPixel;
        NiDDSLoadU32(&kIst, &bitsPerPixel);
        UInt32 redMask;
        NiDDSLoadU32(&kIst, &redMask);
        UInt32 greenMask;
        NiDDSLoadU32(&kIst, &greenMask);
        UInt32 blueMask;
        NiDDSLoadU32(&kIst, &blueMask);
        UInt32 alphaMask;
        NiDDSLoadU32(&kIst, &alphaMask);
        if (!(formatFlags & 0x00000001))
            alphaMask = 0;
        if (!ValidateRGBABitmasks(redMask, greenMask, blueMask, alphaMask,
            bitsPerPixel))
        {
            m_kReadCriticalSection.Unlock();
            return false;
        }
        kFormat = NiPixelFormat::CreateFromRGBAMasks(
            static_cast<UInt8>(bitsPerPixel), redMask, greenMask, blueMask,
            alphaMask);
        m_kOriginalFormat = kFormat;
        kFormat = ComputeFinalFormat(kFormat);

    }
    else
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    UInt32 caps1;
    NiDDSLoadU32(&kIst, &caps1);
    if ((caps1 & 0x00000008) || (caps1 & 0x00001000) ||
        (caps1 & 0x00400000))
    {
        // we can support these flags
    }
    else
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    UInt32 caps2;
    NiDDSLoadU32(&kIst, &caps2);
    if ((caps2 & 0x00200000) != 0)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }
    if ((caps2 & 0x00000200) != 0 &&
        (((caps2 & 0x00000400) == 0) ||
         ((caps2 & 0x00000800) == 0) ||
         ((caps2 & 0x00001000) == 0) ||
         ((caps2 & 0x00002000) == 0) ||
         ((caps2 & 0x00004000) == 0) ||
         ((caps2 & 0x00008000) == 0)))
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    if ((caps2 & 0x00000200) != 0)
        uiFaces = 6;
    else
        uiFaces = 1;

    kIst.Seek(4 * 3, NiFile::ms_iSeekCur);

    uiWidth = m_uiWidth;
    uiHeight = m_uiHeight;
    if ((caps1 & 0x00000008) && (caps1 & 0x00400000) && (mipmapCount != 1))
    {
        bMipmap = true;
        m_uiMipmapLevels = mipmapCount;
    }
    else
    {
        bMipmap = false;
        m_uiMipmapLevels = 1;
    }

    m_kReadCriticalSection.Unlock();
    return true;
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00736950 XB1.2.1 0x826308C0 PC1.2 0x00906340 PC1.1 0x007BA100 PC1.0 0x007BA040 XB1.0 ?.
void NiDDSReader::Read24Bit(NiFile& kIst, NiPixelData* pkDest, NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt, UInt32 uiMipMapIdx, UInt32 uiFaceIdx, bool bIsEndianConverted)
{
    unsigned char* pucDest = pkDest->GetPixels(uiMipMapIdx, uiFaceIdx);
    unsigned int uiSize = pkDest->GetSizeInBytes(uiMipMapIdx, uiFaceIdx);

    NiStreamLoadBinary(kIst, pucDest, uiSize);

    NiDevImageConverter::PixelBits kSrcBits(kSrcFmt);

    unsigned int uiWidth = pkDest->GetWidth(uiMipMapIdx, uiFaceIdx);
    unsigned int uiHeight = pkDest->GetHeight(uiMipMapIdx, uiFaceIdx);
    if (kSrcFmt != kDestFmt)
    {
        if (kSrcBits.m_uiRM == 0x00ff0000)
        {
            const unsigned char* pucSrc = pucDest;
            // must expand data from BGR to RGB
            for (unsigned int y = 0; y < uiHeight; y++)
            {
                for (unsigned int x = 0; x < uiWidth; x++)
                {
                    unsigned char ucR = *(pucSrc+2);
                    unsigned char ucG = *(pucSrc+1);
                    unsigned char ucB = *pucSrc;
                    *(pucDest++) = ucR;
                    *(pucDest++) = ucG;
                    *(pucDest++) = ucB;

                    pucSrc+=3;
                }
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00736A20 XB1.2.1 0x826309D8 PC1.2 0x00906410 PC1.1 0x007BA1C0 PC1.0 0x007BA100 XB1.0 ?.
void NiDDSReader::Read32Bit(NiFile& file, NiPixelData* destination,
    NiPixelFormat sourceFormat, NiPixelFormat destinationFormat,
    UInt32 mipmapIndex, UInt32 faceIndex, bool bIsEndianConverted)
{
    UInt8* destinationPixels = destination->GetPixels(mipmapIndex, faceIndex);
    UInt32 size = destination->GetSizeInBytes(mipmapIndex, faceIndex);
    NiBinaryStreamLoad(&file, destinationPixels, size);

    NiDevImageConverter::PixelBits sourceBits(sourceFormat);
    UInt32 width = destination->GetWidth(mipmapIndex, faceIndex);
    UInt32 height = destination->GetHeight(mipmapIndex, faceIndex);
    if (sourceFormat != destinationFormat)
    {
        UInt32* source = reinterpret_cast<UInt32*>(destinationPixels);
        if (sourceFormat.GetBits(NiPixelFormat::COMP_ALPHA) != 0)
        {
            for (UInt32 y = 0; y < height; y++)
            {
                for (UInt32 x = 0; x < width; x++)
                {
                    UInt8 red = NiDevImageConverter::UnpackRedChannel(*source, sourceBits);
                    UInt8 green = NiDevImageConverter::UnpackGreenChannel(*source, sourceBits);
                    UInt8 blue = NiDevImageConverter::UnpackBlueChannel(*source, sourceBits);
                    UInt8 alpha = NiDevImageConverter::UnpackAlphaChannel(*source, sourceBits);
                    *(destinationPixels++) = red;
                    *(destinationPixels++) = green;
                    *(destinationPixels++) = blue;
                    *(destinationPixels++) = alpha;
                    source++;
                }
            }
        }
        else
        {
            for (UInt32 y = 0; y < height; y++)
            {
                for (UInt32 x = 0; x < width; x++)
                {
                    UInt8 red = NiDevImageConverter::UnpackRedChannel(*source, sourceBits);
                    UInt8 green = NiDevImageConverter::UnpackGreenChannel(*source, sourceBits);
                    UInt8 blue = NiDevImageConverter::UnpackBlueChannel(*source, sourceBits);
                    UInt8 alpha = 255;
                    *(destinationPixels++) = red;
                    *(destinationPixels++) = green;
                    *(destinationPixels++) = blue;
                    *(destinationPixels++) = alpha;
                    source++;
                }
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00736EB0 XB1.2.1 0x82630F00 PC1.2 0x009068A0 PC1.1 0x007BA6E0 PC1.0 0x007BA620 XB1.0 ?.
void NiDDSReader::Read16Bit(NiFile& kIst, NiPixelData* pkDest,
    NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt,
    UInt32 mipmapIndex, UInt32 faceIndex, bool bIsEndianConverted)
{
    UInt8 pucSrc[512];
    UInt8* destinationPixels = pkDest->GetPixels(mipmapIndex, faceIndex);
    UInt32 size = pkDest->GetWidth(mipmapIndex, faceIndex) *
        pkDest->GetHeight(mipmapIndex, faceIndex) * 2;

    NiDevImageConverter::PixelBits kSrcBits(kSrcFmt);

    for (UInt32 bytesWritten = 0; bytesWritten < size; )
    {
        UInt32 bufferSize = 512;
        if (bufferSize > size - bytesWritten)
            bufferSize = size - bytesWritten;

        NiBinaryStreamLoad(&kIst, pucSrc, bufferSize);

        if (kDestFmt == NiPixelFormat::RGBA32)
        {
            const UInt16* source = reinterpret_cast<const UInt16*>(pucSrc);
            for (UInt32 y = 0; y < bufferSize / 2; y++)
            {
                *(destinationPixels++) = NiDevImageConverter::UnpackRedChannel(*source, kSrcBits);
                *(destinationPixels++) = NiDevImageConverter::UnpackGreenChannel(*source, kSrcBits);
                *(destinationPixels++) = NiDevImageConverter::UnpackBlueChannel(*source, kSrcBits);
                *(destinationPixels++) = NiDevImageConverter::UnpackAlphaChannel(*source, kSrcBits);
                source++;
            }
        }
        else if (kDestFmt == NiPixelFormat::RGB24)
        {
            const UInt16* source = reinterpret_cast<const UInt16*>(pucSrc);
            for (UInt32 y = 0; y < bufferSize / 2; y++)
            {
                *(destinationPixels++) = NiDevImageConverter::UnpackRedChannel(*source, kSrcBits);
                *(destinationPixels++) = NiDevImageConverter::UnpackGreenChannel(*source, kSrcBits);
                *(destinationPixels++) = NiDevImageConverter::UnpackBlueChannel(*source, kSrcBits);
                source++;
            }
        }
        else
        {
            assert(0);
            return;
        }
        bytesWritten += bufferSize;
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00737330 XB1.2.1 0x82631410 PC1.2 0x00906D20 PC1.1 0x007BAB90 PC1.0 0x007BAAD0 XB1.0 ?.
NiPixelData* NiDDSReader::ReadFile(NiFile& kIst, NiPixelData* pkOptDest)
{
    bool bMipmap;
    UInt32 width, height, mipmapLevels;
    NiPixelFormat kFmt;
    UInt32 numFaces;

    m_kReadCriticalSection.Lock();

    m_bIsEndianConverted = false;
    if (!ReadHeader(kIst, width, height, kFmt, bMipmap, numFaces))
    {
        m_kReadCriticalSection.Unlock();
        return NULL;
    }

    NiPixelData* pkDest;

    if (pkOptDest && (pkOptDest->GetWidth() == m_uiWidth) &&
        (pkOptDest->GetHeight() == m_uiHeight) &&
        (pkOptDest->GetPixelFormat() == kFmt) &&
        (pkOptDest->GetNumMipmapLevels() == m_uiMipmapLevels) &&
        (pkOptDest->GetNumFaces() == numFaces))
    {
        pkDest = pkOptDest;
    }
    else
    {
        pkDest = new NiPixelData(m_uiWidth, m_uiHeight, kFmt,
            m_uiMipmapLevels, numFaces);
    }

    mipmapLevels = pkDest->GetNumMipmapLevels();

    if (kFmt == m_kOriginalFormat)
    {
        for (UInt32 faceIndex = 0; faceIndex < numFaces; faceIndex++)
        {
            UInt32 trueFaceIndex = RemapFace(faceIndex);
            for (UInt32 i = 0; i < mipmapLevels; i++)
            {
                UInt8* pixels = pkDest->GetPixels(i, trueFaceIndex);
                UInt32 size = pkDest->GetSizeInBytes(i, trueFaceIndex);
                NiBinaryStreamLoad(&kIst, pixels, size);
            }
        }
    }
    else
    {
        for (UInt32 faceIndex = 0; faceIndex < numFaces; faceIndex++)
        {
            UInt32 trueFaceIndex = RemapFace(faceIndex);
            for (UInt32 i = 0; i < mipmapLevels; i++)
            {
                switch(m_kOriginalFormat.GetBitsPerPixel())
                {
                case 32:
                    Read32Bit(kIst, pkDest, m_kOriginalFormat, kFmt, i,
                        trueFaceIndex, m_bIsEndianConverted);
                    break;
                case 16:
                    Read16Bit(kIst, pkDest, m_kOriginalFormat, kFmt, i,
                        trueFaceIndex, m_bIsEndianConverted);
                    break;
                case 24:
                    Read24Bit(kIst, pkDest, m_kOriginalFormat, kFmt, i,
                        trueFaceIndex, m_bIsEndianConverted);
                    break;
                }
            }
        }
    }

    m_kReadCriticalSection.Unlock();
    return pkDest;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 NiDDSReader::RemapFace(UInt32 ddsFace)
{
    switch (ddsFace)
    {
    default:
    case 0:
        return static_cast<UInt32>(NiSourceCubeMap::FACE_POS_X);
    case 1:
        return static_cast<UInt32>(NiSourceCubeMap::FACE_NEG_X);
    case 2:
        return static_cast<UInt32>(NiSourceCubeMap::FACE_POS_Y);
    case 3:
        return static_cast<UInt32>(NiSourceCubeMap::FACE_NEG_Y);
    case 4:
        return static_cast<UInt32>(NiSourceCubeMap::FACE_POS_Z);
    case 5:
        return static_cast<UInt32>(NiSourceCubeMap::FACE_NEG_Z);
    }
}
