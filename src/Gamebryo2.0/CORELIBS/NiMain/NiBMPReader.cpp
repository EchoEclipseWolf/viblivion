// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBMPReader.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiBMPReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00737750 XB1.2.1 0x82631850 PC1.2 0x00907140 PC1.1 0x007BAFA0 PC1.0 0x007BAF00 XB1.0 ?.
NiBMPReader::NiBMPReader()
{
    m_uiWidth = 0;
    m_uiHeight = 0;
    m_kFormat = NiPixelFormat::RGB24;
    m_usBPP = 0;
    m_uiClrUsed = 0;
    m_uiOffBits = 0;
    m_bFlipVert = false;
    m_bRLE = false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00737730 XB1.2.1 0x82631818 PC1.2 0x00907120 PC1.1 0x007BAF80 PC1.0 0x007BAEE0 XB1.0 ?.
bool NiBMPReader::CanReadFile(const char* pcFileExtension) const
{
    if (!NiStricmp(pcFileExtension, ".bmp"))
        return true;
    else
        return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00737800 XB1.2.1 0x826318D8 PC1.2 0x009071F0 PC1.1 0x007BB060 PC1.0 0x007BAFC0 XB1.0 ?.
bool NiBMPReader::ReadHeader(NiFile& kIst, UInt32& width, UInt32& height,
    NiPixelFormat& kFormat, bool& bMipmap, UInt32& faces)
{
#ifdef XENON
    kIst.SetEndianSwap(true); // file data is little-endian; Xenon is big-endian
#else
    kIst.SetEndianSwap(false);
#endif
    faces = 1;
    SInt32 iTempInt;
    UInt32 tempUInt;
    UInt16 tempUShort;
    NiBinaryStreamLoad(&kIst, &tempUShort, 1);
    if (tempUShort != 0x4D42)
        return false;

    // Since the reader is usually owned by a static image converter class,
    // we lock for safety.
    m_kReadCriticalSection.Lock();
    NiBinaryStreamLoad(&kIst, &tempUInt, 1);
    NiBinaryStreamLoad(&kIst, &tempUShort, 1);
    NiBinaryStreamLoad(&kIst, &tempUShort, 1);
    NiBinaryStreamLoad(&kIst, &m_uiOffBits, 1);
    UInt32 headerSize;
    NiBinaryStreamLoad(&kIst, &headerSize, 1);
    SInt32 sourceWidth, sourceHeight;
    NiBinaryStreamLoad(&kIst, &sourceWidth, 1);
    NiBinaryStreamLoad(&kIst, &sourceHeight, 1);
    NiBinaryStreamLoad(&kIst, &tempUShort, 1);
    NiBinaryStreamLoad(&kIst, &m_usBPP, 1);
    UInt32 compression;
    NiBinaryStreamLoad(&kIst, &compression, 1);
    NiBinaryStreamLoad(&kIst, &tempUInt, 1);
    NiBinaryStreamLoad(&kIst, &iTempInt, 1);
    NiBinaryStreamLoad(&kIst, &iTempInt, 1);
    NiBinaryStreamLoad(&kIst, &m_uiClrUsed, 1);
    NiBinaryStreamLoad(&kIst, &tempUInt, 1);

    if (headerSize == 4)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    // Determine the destination pixel format of the imported image
    // This importer only supports 4, 8, 24, and 32-bit images.
    switch (m_usBPP)
    {
        case 4 :
        case 8 :
            m_kFormat = NiPixelFormat::PAL8;
            break;
        case 24 :
            m_kFormat = NiPixelFormat::RGB24;
            break;
        case 32 :
            m_kFormat = NiPixelFormat::RGBA32;
            break;
    default:
        m_kReadCriticalSection.Unlock();
        return false;
    }
    if (compression == 2 || compression == 1)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }
    m_uiWidth = static_cast<UInt32>(sourceWidth);
    m_bFlipVert = sourceHeight >= 0;
    m_uiHeight = sourceHeight > 0 ? sourceHeight : -sourceHeight;
    if (!m_uiClrUsed && m_usBPP != 24 && m_usBPP != 32)
        m_uiClrUsed = 1 << m_usBPP;
    width = m_uiWidth;
    height = m_uiHeight;
    kFormat = m_kFormat;
    bMipmap = true;

    m_kReadCriticalSection.Unlock();
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new; NIASSERT -> assert; NIASSERT -> assert; NiNew -> new).
// FUNCTION PC1.2.1 0x00737B60 XB1.2.1 0x82631D58 PC1.2 0x00907550 PC1.1 0x007BB3A0 PC1.0 0x007BB300 XB1.0 ?.
NiPixelData* NiBMPReader::ReadFile(NiFile& kIst, NiPixelData* pkOptDest)
{
    bool bMipmap;
    unsigned int uiW, uiH;
    NiPixelFormat kFmt;
    unsigned int uiNumFaces;

    // Since the reader is usually owned by a static image converter class,
    // we lock for safety.
    m_kReadCriticalSection.Lock();

    if (!ReadHeader(kIst, uiW, uiH, kFmt, bMipmap, uiNumFaces))
    {
        m_kReadCriticalSection.Unlock();
        return NULL;
    }

    NiPixelData* pkDest;

    if (pkOptDest && (pkOptDest->GetWidth() == m_uiWidth) && 
        (pkOptDest->GetHeight() == m_uiHeight) &&
        (pkOptDest->GetPixelFormat() == m_kFormat))
    {
        pkDest = pkOptDest;
    }
    else
    {
        pkDest = new NiPixelData(m_uiWidth, m_uiHeight, m_kFormat);
    }

    // read in color map (B G R Res) - ignore if not palettized image
    if (m_kFormat == NiPixelFormat::PAL8)
    {
        assert(m_uiClrUsed);
        assert(m_usBPP <= 8);

        // assumes that palette has at most 256 entries
        WINDOWS_RGBQUAD akSrcPal[256];
        NiPalette::PaletteEntry* pkPal = (NiPalette::PaletteEntry*)akSrcPal;

        NiStreamLoadBinary(kIst, (char *)akSrcPal, 
            m_uiClrUsed * sizeof(WINDOWS_RGBQUAD));

        // Flip the red and blue to match raw data format RGB
        for (unsigned int i = 0; i < m_uiClrUsed; i++)
        {
            unsigned char ucTmp = pkPal->m_ucRed;
            pkPal->m_ucRed = pkPal->m_ucBlue;
            pkPal->m_ucBlue = ucTmp;
            pkPal->m_ucAlpha = 255;
            
            pkPal++;
        }

        pkDest->SetPalette(new NiPalette(false, 256,
            (NiPalette::PaletteEntry*) akSrcPal));
    }
    else
    {
        // seek past colormap - we do not need it
        kIst.Seek(m_uiClrUsed * sizeof(WINDOWS_RGBQUAD), NiFile::ms_iSeekCur); 
    }

    // Skip over any extra data to the set of pixels
    int iSkipAmt = (m_uiOffBits - WINDOWS_BMPTOTALHEADER_SIZE
        - m_uiClrUsed * sizeof(WINDOWS_RGBQUAD));

    if (iSkipAmt > 0)
      kIst.Seek(iSkipAmt, NiFile::ms_iSeekCur); 

    unsigned int uiSizeImage 
        = ((((m_uiWidth * m_usBPP) + 31) & ~31) >> 3) * m_uiHeight;

    unsigned int uiDestRowStride 
        = pkDest->GetPixelStride() * pkDest->GetWidth();

    // must expand 4 bit per pixel images into 8 BPP
    if (m_usBPP == 4)
    {
        unsigned int uiInRowStride = (m_uiWidth >> 1) + (m_uiWidth & 0x1);
        
        // pad input stride
        unsigned int uiInRowPad = (uiInRowStride & 0x3) 
            ? 4 - (uiInRowStride & 0x3) : 0;

        unsigned char *pucInput = NiAlloc(unsigned char,
            uiInRowStride+uiInRowPad);

        unsigned char* pucScanLine; 
        int iRowStep;
        if (m_bFlipVert)
        {
            // flip scanlines while reading
        
            // points to start of final scanline in image
            pucScanLine = pkDest->GetPixels(0) 
                + uiDestRowStride * (pkDest->GetHeight() - 1);

            iRowStep = -(int)(uiDestRowStride);
        }
        else
        {
            // read pixel data directly into image 
        
            // points to start of first scanline in image
            pucScanLine = pkDest->GetPixels(0); 

            iRowStep = uiDestRowStride;
        }

        for (unsigned int i = 0; i < m_uiHeight; i++, pucScanLine += iRowStep)
        {
            NiStreamLoadBinary(kIst, pucInput, uiInRowStride+uiInRowPad);
            
            unsigned char *pucPixel = pucScanLine;
            unsigned char *pucInputPixel = pucInput;

            // decode pixels in pairs
            for (unsigned int j=0; j < uiInRowStride; j++)
            {
                *(pucPixel++) = (*pucInputPixel) >> 4;
                *(pucPixel++) = (*pucInputPixel) &  0x0f;
                pucInputPixel++;
            }
        }

        NiFree(pucInput);
    }
    else // 8, 24 or 32-bit data
    {
        if (m_bFlipVert)
        {
            // flip scanlines while reading
        
            // pad input stride
            // points to start of final scanline in image
            unsigned char* pucScanLine = pkDest->GetPixels(0) 
                + uiDestRowStride*(m_uiHeight - 1);
            unsigned int i;

            if (uiDestRowStride & 0x3) 
            {
                unsigned int uiInRowPad = 4 - (uiDestRowStride & 0x3);
                unsigned char aucDummy[4];

                for (i = 0; i < m_uiHeight; i++)
                {
                    NiStreamLoadBinary(kIst, pucScanLine, uiDestRowStride);
                    NiStreamLoadBinary(kIst, aucDummy, uiInRowPad);
                    pucScanLine -= uiDestRowStride;
                }
            }
            else
            {
                for (i = 0; i < m_uiHeight; i++)
                {
                    NiStreamLoadBinary(kIst, pucScanLine, uiDestRowStride);
                    pucScanLine -= uiDestRowStride;
                }
            }
        }
        else
        {
            // read pixel data directly into image 

            // flip scanlines while reading
        
            // pad input stride
            if (uiDestRowStride & 0x3)
            {
                unsigned int uiInRowPad = 4 - (uiDestRowStride & 0x3);

                // points to start of final scanline in image
                unsigned char* pucScanLine = pkDest->GetPixels(0);

                // Pad will always be fewer than four bytes
                unsigned char aucDummy[4];
                unsigned int i;

                for (i = 0; i < m_uiHeight; i++, 
                    pucScanLine += uiDestRowStride)
                {
                    NiStreamLoadBinary(kIst, pucScanLine, uiDestRowStride);
                    NiStreamLoadBinary(kIst, aucDummy, uiInRowPad);
                }
            }
            else
            {
                NiStreamLoadBinary(kIst, pkDest->GetPixels(0), uiSizeImage);
            }
        }
    }

    // If RGB(A), then flip R and B to match raw data format
    if ((m_kFormat == NiPixelFormat::RGB24) 
        || (m_kFormat == NiPixelFormat::RGBA32))
    {
        unsigned int uiStride = pkDest->GetPixelStride();
        unsigned int uiSize = m_uiWidth * m_uiHeight;
        unsigned char* pucTmp = pkDest->GetPixels(0);

        for (unsigned int i = 0; i < uiSize; i++, pucTmp += uiStride)
        {
            unsigned char ucSwap = pucTmp[0];
            pucTmp[0] = pucTmp[2];
            pucTmp[2] = ucSwap;
        }
    }
    
    m_kReadCriticalSection.Unlock();
    return pkDest;
}
//---------------------------------------------------------------------------

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiBMPReader::~NiBMPReader()
{
}
