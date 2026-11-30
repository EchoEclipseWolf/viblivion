// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTGAReader.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTGAReader.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00734B00 XB1.2.1 0x8262E500 PC1.2 0x009044F0 PC1.1 0x007B82E0 PC1.0 0x007B8220 XB1.0 ?.
NiTGAReader::NiTGAReader()
{
    // Initialize all data, although most of this will be reinitialized in
    // the reading code (ReadHeader)
    m_ucIDLength = 0;
    m_ucCoMapType = 0;
    m_ucImgType = 0;
    m_usMinPalIndex = 0;
    m_usPalLength = 0;
    m_ucCoSize = 0;
    m_usXOrigin = 0;
    m_usYOrigin = 0;
    m_usWidth = 0;
    m_usHeight = 0;
    m_ucPixelSize = 0;
    m_ucAttBits = 0;

    m_uiBytesPerPixel = 0;

    m_bAlpha = false;
    m_bColormapped = false;
    m_bFlipVert = false;
    m_bRLE = false;
    m_kFormat = NiPixelFormat::RGB24;

    m_uiRawDataMax = 0;
    m_pucRawData = NULL;
    m_uiColorMapMax = 0;
    m_pkColorMap = NULL;

    m_pfnUnpacker = NULL;

    m_uiRLECount = 0;
    m_bRLEncodedRun = false;
    
    m_aucRLEBits[0] = 0;
    m_aucRLEBits[1] = 0;
    m_aucRLEBits[2] = 0;
    m_aucRLEBits[3] = 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007B7FD0 PC1.0 0x007B7F10 XB1.0 ?.
NiTGAReader::~NiTGAReader()
{
    delete[] m_pucRawData;
    delete[] m_pkColorMap;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00734AC0 XB1.2.1 0x8262E4A0 PC1.2 0x009044B0 PC1.1 0x007B82A0 PC1.0 0x007B81E0 XB1.0 ?.
bool NiTGAReader::CanReadFile(const char* pcFileExtension) const
{
    if (!NiStricmp(pcFileExtension, ".tga") 
        || !NiStricmp(pcFileExtension, ".targa"))
    {
        return true;
    }
    else
    {
        return false;
    }
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00734CB0 XB1.2.1 0x8262E650 PC1.2 0x00904670 PC1.1 0x007B8430 PC1.0 0x007B8370 XB1.0 ?.
void NiTGAReader::LoadRLERow(NiFile& kIst, UInt8* destination, UInt32 size)
{
    // DO NOT clear m_uiRLECount or m_bRLEncodedRun here - an RLE run can 
    // cross over multiple scanlines, so a run may cross more than one call
    // to this function

    unsigned int uiPixelCol = 0;
    while (uiPixelCol < m_usWidth)
    {
        if (m_uiRLECount == 0)
        { 
            // Have to restart run.
            unsigned char ucTag = 0;
            NiStreamLoadBinary(kIst, (char *)&ucTag, 1);
            
            m_bRLEncodedRun = (ucTag & 0x80) ? true : false;
        
            if (ucTag & 0x80) 
            {
                m_bRLEncodedRun = true;
                m_uiRLECount = ucTag - 127; // Single pixel replicated

                // get pixel to be replicated
                NiStreamLoadBinary(kIst, (char *)m_aucRLEBits, 
                    m_uiBytesPerPixel);
            }
            else
            {
                m_bRLEncodedRun = false;
                m_uiRLECount = ucTag + 1; // Stream of unencoded pixels
            }
        }

        // Have already read count and, if the run is encoded, the
        // pixel that defines the run as well.

        unsigned int uiRunToCopy = m_usWidth - uiPixelCol;
        if (m_uiRLECount < uiRunToCopy)
            uiRunToCopy = m_uiRLECount;

        assert(uiRunToCopy > 0);
        assert(uiRunToCopy <= m_uiRLECount);
        assert(uiRunToCopy <= (m_usWidth - uiPixelCol));

        if (m_bRLEncodedRun) // Encoded pixel - copy
        {
            for (unsigned int j = 0; j < uiRunToCopy; j++)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                NiMemcpy(destination, size, m_aucRLEBits, m_uiBytesPerPixel);
#else
                memcpy(destination, m_aucRLEBits, m_uiBytesPerPixel);
#endif

                destination += m_uiBytesPerPixel;
            }
        }
        else  // Unencoded pixel - read next set of pixels
        {
            NiStreamLoadBinary(kIst, (char *)destination, 
                m_uiBytesPerPixel*uiRunToCopy);

            destination += m_uiBytesPerPixel*uiRunToCopy;
        }

        // Decrease remaining run length and remaining collumn pixels
        m_uiRLECount -= uiRunToCopy;
        uiPixelCol += uiRunToCopy;
    }

    assert(uiPixelCol == m_usWidth);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00734C80 XB1.2.1 ? PC1.2 0x008C3760 PC1.1 - PC1.0 - XB1.0 ?.
void NiTGAReaderLoadBytes(NiFile* file, void* buffer, UInt32 size)
{
    NiBinaryStreamLoad(file, static_cast<UInt8*>(buffer), size);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x007347E0 XB1.2.1 ? PC1.2 0x009041D0 PC1.1 0x007B8010 PC1.0 0x007B7F50 XB1.0 ?.
void NiTGAReader::Unpack4BitSourceRowPal(UInt8* pucSrc, UInt8* pucDest)
{
    // If width is odd, then assert, since that format is not supported.
    assert(!(m_usWidth & 0x1));

    // Assume destination is 4-bit PAL
    // We divide the width in half to reflect the 2 pixels per byte.
    for (unsigned int i = 0; i < (unsigned int)(m_usWidth >> 1); i++)
    {
        unsigned char ucEntryValue = pucSrc[0] - m_usMinPalIndex;
        pucSrc++;

        *pucDest++ = ucEntryValue;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00734830 XB1.2.1 ? PC1.2 0x00904220 PC1.1 0x007B8050 PC1.0 0x007B7F90 XB1.0 ?.
void NiTGAReader::Unpack8BitSourceRowPal(UInt8* pucSrc, UInt8* pucDest)
{
    // Assume destination is 8-bit PAL
    for (unsigned int i = 0; i < m_usWidth; i++)
    {
        unsigned char ucEntryValue = pucSrc[0] - m_usMinPalIndex;
        pucSrc++;

        *pucDest++ = ucEntryValue;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00734870 XB1.2.1 ? PC1.2 0x00904260 PC1.1 0x007B8090 PC1.0 0x007B7FD0 XB1.0 ?.
void NiTGAReader::Unpack8BitSourceRowGray(UInt8* pucSrc, UInt8* pucDest)
{
    // Assume destination is 24-bit RGB
    for (unsigned int i = 0; i < m_usWidth; i++)
    {
        // decode the 8-bit grayscale data into the destination 
        // R, G, and B values
        pucDest[0] = pucDest[1] = pucDest[2] = *pucSrc; 

        pucDest += 3;
        pucSrc++;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007348B0 XB1.2.1 ? PC1.2 0x009042A0 PC1.1 0x007B80D0 PC1.0 0x007B8010 XB1.0 ?.
void NiTGAReader::Unpack16BitSourceRowRGB(UInt8* pucSrc, UInt8* pucDest)
{
    // Assume destination is 24-bit RGB

    for (unsigned int i = 0; i < m_usWidth; i++)
    {
        // decode the 16-bit data into the destination R, G and B values
        // We cannot just treat each pixel as a short, as this would not
        // work across platforms
        *(pucDest++) = ( pucSrc[1] & 0x7C ) << 1;
        *(pucDest++) = (( pucSrc[1] & 0x03 ) << 6 ) +
            (( pucSrc[0] & 0xE0 ) >> 2 );
        *(pucDest++) = ( pucSrc[0] & 0x1F ) << 3;

        pucSrc += 2;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00734920 XB1.2.1 ? PC1.2 0x00904310 PC1.1 0x007B8130 PC1.0 0x007B8070 XB1.0 ?.
void NiTGAReader::Unpack16BitSourceRowIndexed(UInt8* pucSrc, UInt8* pucDest)
{
    // Assume destination is 24-bit RGB

    for (unsigned int i = 0; i < m_usWidth; i++)
    {
        // decode the 16-bit data into the destination
        const NiPalette::PaletteEntry& kEntry 
            = m_pkColorMap[(pucSrc[1]<<8) + pucSrc[0] - m_usMinPalIndex];

        *(pucDest++) = kEntry.m_ucRed; 
        *(pucDest++) = kEntry.m_ucGreen; 
        *(pucDest++) = kEntry.m_ucBlue; 

        pucSrc += 2;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00734990 XB1.2.1 ? PC1.2 0x00904380 PC1.1 0x007B81A0 PC1.0 0x007B80E0 XB1.0 ?.
void NiTGAReader::Unpack16BitSourceRowIndexedAlpha(UInt8* pucSrc, UInt8* pucDest)
{
    // Assume destination is 24-bit RGBA

    for (unsigned int i = 0; i < m_usWidth; i++)
    {
        // decode the 16-bit data into the destination
        const NiPalette::PaletteEntry& kEntry 
            = m_pkColorMap[(pucSrc[1]<<8) + pucSrc[0] - m_usMinPalIndex];

        *(pucDest++) = kEntry.m_ucRed; 
        *(pucDest++) = kEntry.m_ucGreen; 
        *(pucDest++) = kEntry.m_ucBlue; 
        *(pucDest++) = kEntry.m_ucAlpha; 

        pucSrc += 2;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00734A10 XB1.2.1 ? PC1.2 0x00904400 PC1.1 0x007B8210 PC1.0 0x007B8150 XB1.0 ?.
void NiTGAReader::Unpack24BitSourceRow(UInt8* pucSrc, UInt8* pucDest)
{
    // Assume destination is 24-bit RGB

    for (unsigned int i = 0; i < m_usWidth; i++)
    {
        *(pucDest++) = *(pucSrc+2);
        *(pucDest++) = *(pucSrc+1);
        *(pucDest++) = *(pucSrc);

        pucSrc += 3;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00734A60 XB1.2.1 ? PC1.2 0x00904450 PC1.1 0x007B8250 PC1.0 0x007B8190 XB1.0 ?.
void NiTGAReader::Unpack32BitSourceRow(UInt8* pucSrc, UInt8* pucDest)
{
    // Assume destination is 32-bit RGBA

    for (unsigned int i = 0; i < m_usWidth; i++)
    {
        *(pucDest++) = *(pucSrc+2);
        *(pucDest++) = *(pucSrc+1);
        *(pucDest++) = *(pucSrc);
        *(pucDest++) = *(pucSrc+3);

        pucSrc += 4;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00734E10 XB1.2.1 0x8262E7C8 PC1.2 0x009047D0 PC1.1 0x007B85A0 PC1.0 0x007B84E0 XB1.0 ?.
void NiTGAReader::GetColormap(NiFile& file)
{
    if (m_uiColorMapMax < m_usPalLength)
    {
        m_uiColorMapMax = m_usPalLength;
        delete[] m_pkColorMap;
        m_pkColorMap = new NiPalette::PaletteEntry[m_uiColorMapMax];
    }
    if (m_uiRawDataMax < m_usPalLength * 4u)
    {
        m_uiRawDataMax = m_usPalLength * 4u;
        delete[] m_pucRawData;
        m_pucRawData = new UInt8[m_uiRawDataMax];
    }
    UInt8* entry = reinterpret_cast<UInt8*>(m_pkColorMap);
    switch (m_ucCoSize)
    {
    case 8:
    {
        UInt8* source = m_pucRawData;
        NiTGAReaderLoadBytes(&file, source, m_usPalLength);
        for (UInt32 i = 0; i < m_usPalLength; entry += 4, ++source, ++i)
        {
            entry[0] = entry[1] = entry[2] = *source;
            entry[3] = 0xFF;
        }
        return;
    }
    case 15:
    case 16:
    {
        UInt8* source = m_pucRawData;
        NiTGAReaderLoadBytes(&file, source, m_usPalLength * 2);
        for (UInt32 i = 0; i < m_usPalLength; entry += 4, source += 2, ++i)
        {
            entry[0] = static_cast<UInt8>((source[1] & 0xFC) << 1);
            entry[1] = static_cast<UInt8>(((source[0] >> 2) & 0x38) + (source[1] << 6));
            entry[2] = static_cast<UInt8>(source[0] << 3);
            entry[3] = 0xFF;
        }
        return;
    }
    case 24:
    {
        UInt8* source = m_pucRawData;
        NiTGAReaderLoadBytes(&file, source, m_usPalLength * 3);
        for (UInt32 i = 0; i < m_usPalLength; entry += 4, ++i)
        {
            entry[2] = *source++;
            entry[1] = *source++;
            entry[0] = *source;
            entry[3] = 0xFF;
            ++source;
        }
        return;
    }
    case 32:
    {
        UInt8* source = m_pucRawData;
        NiTGAReaderLoadBytes(&file, source, m_usPalLength * 4);
        for (UInt32 i = 0; i < m_usPalLength; entry += 4, ++i)
        {
            entry[2] = *source++;
            entry[1] = *source++;
            entry[0] = *source++;
            entry[3] = *source++;
        }
        return;
    }
    }
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00735090 XB1.2.1 0x8262EB00 PC1.2 0x00904A50 PC1.1 0x007B88A0 PC1.0 0x007B87E0 XB1.0 ?.
bool NiTGAReader::ReadHeader(NiFile& kIst, UInt32& width, UInt32& height,
    NiPixelFormat& kFormat, bool& bMipmap, UInt32& faces)
{
#ifdef XENON
    kIst.SetEndianSwap(true); // file data is little-endian; Xenon is big-endian
#else
    kIst.SetEndianSwap(false);
#endif
    m_kReadCriticalSection.Lock();
    faces = 1;
    NiBinaryStreamLoad(&kIst, &m_ucIDLength, 1);
    NiBinaryStreamLoad(&kIst, &m_ucCoMapType, 1);
    NiBinaryStreamLoad(&kIst, &m_ucImgType, 1);
    NiBinaryStreamLoad(&kIst, &m_usMinPalIndex, 1);
    NiBinaryStreamLoad(&kIst, &m_usPalLength, 1);
    NiBinaryStreamLoad(&kIst, &m_ucCoSize, 1);
    NiBinaryStreamLoad(&kIst, &m_usXOrigin, 1);
    NiBinaryStreamLoad(&kIst, &m_usYOrigin, 1);
    NiBinaryStreamLoad(&kIst, &m_usWidth, 1);
    NiBinaryStreamLoad(&kIst, &m_usHeight, 1);
    NiBinaryStreamLoad(&kIst, &m_ucPixelSize, 1);
    NiBinaryStreamLoad(&kIst, &m_ucAttBits, 1);
    if (m_ucIDLength) kIst.Seek(m_ucIDLength, NiFile::ms_iSeekCur);
    m_bFlipVert = (m_ucAttBits & 0x20) == 0;
    switch (m_ucImgType)
    {
    case 1:
        m_bColormapped = true;
        m_bRLE = false;
        break;
    case 3:
        m_bColormapped = false;
        m_bRLE = false;
        break;
    case 2:
        m_bColormapped = false;
        m_bRLE = false;
        break;
    case 9:
        m_bColormapped = true;
        m_bRLE = true;
        break;
    case 11:
        m_bColormapped = false;
        m_bRLE = true;
        break;
    case 10:
        m_bColormapped = false;
        m_bRLE = true;
        break;

    default:
        m_kReadCriticalSection.Unlock();
        return false;
    };

    m_bAlpha = ((m_bColormapped ? m_ucCoSize : m_ucPixelSize) == 32)
        ? true : false;

    if (m_bColormapped)
    {
        if (m_usPalLength == 16)
            m_kFormat = m_bAlpha ? NiPixelFormat::PALA4 : NiPixelFormat::PAL4;
        else
            m_kFormat = m_bAlpha ? NiPixelFormat::PALA8 : NiPixelFormat::PAL8;
    }
    else
    {
        m_kFormat = m_bAlpha ? NiPixelFormat::RGBA32 : NiPixelFormat::RGB24;
    }

    switch (m_ucPixelSize)
    {
    case 4:
        // In this case, we actually have multiple pixels per byte.
        // A value of 0 is an indication of this.
        m_uiBytesPerPixel = 0;

        assert(m_bColormapped);

        if (m_bColormapped == false)
        {
            m_kReadCriticalSection.Unlock();
            return false;
        }

        m_pfnUnpacker = &NiTGAReader::Unpack4BitSourceRowPal;

        break;

    case 8:
        m_uiBytesPerPixel = 1;

        if (m_bColormapped)
        {
            m_pfnUnpacker = &NiTGAReader::Unpack8BitSourceRowPal;
        }
        else
        {
            m_pfnUnpacker = &NiTGAReader::Unpack8BitSourceRowGray;
        }
        break;
    case 15:
    case 16:
        m_uiBytesPerPixel = 2;

        if (m_bColormapped)
        {
            if (m_bAlpha)
            {
                m_pfnUnpacker 
                    = &NiTGAReader::Unpack16BitSourceRowIndexedAlpha;
            }
            else
            {
                m_pfnUnpacker = &NiTGAReader::Unpack16BitSourceRowIndexed;
            }
        }
        else
        {
            m_pfnUnpacker = &NiTGAReader::Unpack16BitSourceRowRGB;
        }
        break;
    case 24:
        m_uiBytesPerPixel = 3;

        m_pfnUnpacker = &NiTGAReader::Unpack24BitSourceRow;
        break;
    case 32:
        m_uiBytesPerPixel = 4;

        m_pfnUnpacker = &NiTGAReader::Unpack32BitSourceRow;
        break;
    };

    m_bRLEncodedRun = false;
    m_uiRLECount = 0;
    width = m_usWidth;
    height = m_usHeight;
    kFormat = m_kFormat;
    bMipmap = false;

    m_kReadCriticalSection.Unlock();
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007354B0 XB1.2.1 0x8262F080 PC1.2 0x00904E70 PC1.1 0x007B8CD0 PC1.0 0x007B8C10 XB1.0 ?.
NiPixelData* NiTGAReader::ReadFile(NiFile& kIst, NiPixelData* optionalDest)
{
    bool bMipmap;
    UInt32 width, height, faces;
    NiPixelFormat format;
    m_kReadCriticalSection.Lock();
    if (!ReadHeader(kIst, width, height, format, bMipmap, faces))
    { m_kReadCriticalSection.Unlock(); return 0; }
    UInt32 rowSize = m_usWidth * m_uiBytesPerPixel;
    if (!m_uiBytesPerPixel)
    {
        if (m_ucPixelSize == 4)
            rowSize = m_usWidth >> 1;
        else
        { m_kReadCriticalSection.Unlock(); return 0; }
    }
    if (m_ucCoMapType)
    {
        UInt32 uiTotal = (UInt32)m_usMinPalIndex + m_usPalLength;
        if (uiTotal + 1 >= 16384)
        { m_kReadCriticalSection.Unlock(); return 0; }
        GetColormap(kIst);
    }
    else if (m_bColormapped)
    { m_kReadCriticalSection.Unlock(); return 0; }
    NiPixelData* pkDest;
    if (optionalDest && optionalDest->GetWidth() == m_usWidth &&
        optionalDest->GetHeight() == m_usHeight &&
        optionalDest->GetPixelFormat() == m_kFormat)
        pkDest = optionalDest;
    else
        pkDest = new NiPixelData(m_usWidth, m_usHeight, m_kFormat);
    if (m_bColormapped)
        pkDest->SetPalette(new NiPalette(m_bAlpha, m_usPalLength, m_pkColorMap));
    if (m_uiRawDataMax < rowSize)
    {
        m_uiRawDataMax = rowSize;
        delete[] m_pucRawData;
        m_pucRawData = new UInt8[m_uiRawDataMax];
    }
    UInt8* output = pkDest->GetPixels();
    SInt32 rowOffset = pkDest->GetWidth() * pkDest->GetPixelStride();
    if (!rowOffset) rowOffset = pkDest->GetWidth() >> 1;
    if (m_bFlipVert)
    {
        output += rowOffset * (m_usHeight - 1);
        rowOffset = -rowOffset;
    }

    if (m_bRLE)
    {
        for (UInt32 row = 0; row < m_usHeight; output += rowOffset, ++row)
        {
            LoadRLERow(kIst, m_pucRawData, m_uiRawDataMax);
            (this->*m_pfnUnpacker)(m_pucRawData, output);
        }
    }
    else
    {
        for (UInt32 row = 0; row < m_usHeight; output += rowOffset, ++row)
        {
            NiBinaryStreamLoad(&kIst, m_pucRawData, rowSize);
            (this->*m_pfnUnpacker)(m_pucRawData, output);
        }
    }

    m_kReadCriticalSection.Unlock();
    return pkDest;
}

// FUNCTION PC1.2.1 0x00734C30 XB1.2.1 0x8262E5D8 PC1.2 0x00904620 PC1.1 0x007B8410 PC1.0 0x007B8350 XB1.0 ?.
