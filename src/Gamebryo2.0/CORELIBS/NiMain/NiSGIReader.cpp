// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSGIReader.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSGIReader.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00735990 XB1.2.1 0x8262F640 PC1.2 0x00905350 PC1.1 0x007B91A0 PC1.0 0x007B90E0 XB1.0 ?.
NiSGIReader::NiSGIReader()
{
    m_usWidth = 0;
    m_usHeight = 0;
    m_usDepth = 0;
    m_ucBytesPerComponent = 0;
    m_bRLE = false;
    m_kFormat = NiPixelFormat::RGB24;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiSGIReader::~NiSGIReader() {}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00735920 XB1.2.1 0x8262F598 PC1.2 0x009052E0 PC1.1 0x007B9130 PC1.0 0x007B9070 XB1.0 ?.
bool NiSGIReader::CanReadFile(const char* pcFileExtension) const
{
    if(!NiStricmp(pcFileExtension, ".sgi") 
        || !NiStricmp(pcFileExtension, ".rgb")
        || !NiStricmp(pcFileExtension, ".rgba")
        || !NiStricmp(pcFileExtension, ".int")
        || !NiStricmp(pcFileExtension, ".inta"))
    {
        return true;
    }
    else
    {
        return false;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00735A40 XB1.2.1 ? PC1.2 0x00905430 PC1.1 0x007B9240 PC1.0 0x007B9180 XB1.0 ?.
void __cdecl NiSGILoadU32(NiFile* file, UInt32* values, UInt32 count)
{
    NiBinaryStreamLoad(file, values, count);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00735A70 XB1.2.1 0x8262F6C0 PC1.2 0x00905460 PC1.1 0x007B9270 PC1.0 0x007B91B0 XB1.0 ?.
bool NiSGIReader::ReadHeader(NiFile& kIst, UInt32& width, UInt32& height,
    NiPixelFormat& kFormat, bool& bMipmap, UInt32& faces)
{
#ifdef XENON
    kIst.SetEndianSwap(false);
#else
    kIst.SetEndianSwap(true);
#endif
    faces = 1;
    UInt16 tempWord;
    UInt32 tempDWord;
    NiBinaryStreamLoad(&kIst, &tempWord, 1);
    if (tempWord != 474)
        return false;

    UInt8 storage;
    NiBinaryStreamLoad(&kIst, &storage, 1);
    m_kReadCriticalSection.Lock();
    NiBinaryStreamLoad(&kIst, &m_ucBytesPerComponent, 1);
    NiBinaryStreamLoad(&kIst, &tempWord, 1);
    NiBinaryStreamLoad(&kIst, &m_usWidth, 1);
    NiBinaryStreamLoad(&kIst, &m_usHeight, 1);
    NiBinaryStreamLoad(&kIst, &m_usDepth, 1);
    NiBinaryStreamLoad(&kIst, &tempDWord, 1);
    NiBinaryStreamLoad(&kIst, &tempDWord, 1);
    kIst.Seek(84, NiFile::ms_iSeekCur);
    NiBinaryStreamLoad(&kIst, &tempDWord, 1);
    kIst.Seek(404, NiFile::ms_iSeekCur);

    if (storage == 1)
        m_bRLE = true;
    else if (storage == 0)
        m_bRLE = false;
    else
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    if (m_usDepth > 4)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    if (m_ucBytesPerComponent > 2 || !m_ucBytesPerComponent)
    {
        m_kReadCriticalSection.Unlock();
        return false;
    }

    m_kFormat = (m_usDepth == 4 || m_usDepth == 2) ?
        NiPixelFormat::RGBA32 : NiPixelFormat::RGB24;
    width = m_usWidth;
    height = m_usHeight;
    kFormat = m_kFormat;
    bMipmap = false;

    m_kReadCriticalSection.Unlock();
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00735800 XB1.2.1 ? PC1.2 0x009051C0 PC1.1 0x007B9030 PC1.0 0x007B8F70 XB1.0 ?.
void NiSGIReader::ProcessRLERowByte(UInt8* pucOutputImageData, UInt8* pucInputImageData, SInt32 iImageStep)
{
    unsigned short usCol = 0;

    while(1)
    {
        unsigned char ucKey = *pucInputImageData;
        if ((ucKey == 0) || (usCol == m_usWidth))
            break;

        pucInputImageData++;
        
        unsigned char ucCount = ucKey & 0x7f;
        
        if (ucKey & 0x80) // normal case - block of different pixels
        {
            while (ucCount--) 
            {
                *pucOutputImageData = *(pucInputImageData++);
                pucOutputImageData += iImageStep;
            }

            usCol += ucCount;
        } 
        else // "run" - block of equal pixels
        {
            unsigned char ucPixel = *(pucInputImageData++);

            while (ucCount--) 
            {
                *pucOutputImageData = ucPixel;
                pucOutputImageData += iImageStep;
            }

            usCol += ucCount;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00735890 XB1.2.1 ? PC1.2 0x00905250 PC1.1 0x007B90B0 PC1.0 0x007B8FF0 XB1.0 ?.
void NiSGIReader::ProcessRLERowWord(UInt8* pucOutputImageData, UInt8* pucInputImageData, SInt32 iImageStep)
{
    unsigned short usCol = 0;

    while(1)
    {
        unsigned char ucKey = *pucInputImageData;
        if ((ucKey == 0) || (usCol == m_usWidth))
            break;

        pucInputImageData++;
        
        unsigned char ucCount = ucKey & 0x7f;
        
        if (ucKey & 0x80) // normal case - block of different pixels
        {
            while (ucCount--) 
            {
                *pucOutputImageData = *pucInputImageData;
                pucInputImageData += 2;
                pucOutputImageData += iImageStep;
            }

            usCol += ucCount;
        } 
        else // "run" - block of equal pixels
        {
            unsigned char ucPixel = *pucInputImageData;
            pucInputImageData += 2;

            while (ucCount--) 
            {
                *pucOutputImageData = ucPixel;
                pucOutputImageData += iImageStep;
            }

            usCol += ucCount;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x00735CD0 XB1.2.1 0x8262FA08 PC1.2 0x009056C0 PC1.1 0x007B94C0 PC1.0 0x007B9400 XB1.0 ?.
NiPixelData* NiSGIReader::ReadFile(NiFile& kIst, NiPixelData* pkOptDest)
{
    bool bMipmap;
    unsigned int uiW, uiH;
    NiPixelFormat kFmt;
    unsigned int uiNumFaces;

    // Since the reader is usually owned by a static image converter class,
    // we lock for safety.  We wait as long as possible since locals will
    // be in thread context.
    m_kReadCriticalSection.Lock();
    if(!ReadHeader(kIst, uiW, uiH, kFmt, bMipmap, uiNumFaces))
    {
        m_kReadCriticalSection.Unlock();
        return NULL;
    }

    NiPixelData* pkDest;

    if(pkOptDest && (pkOptDest->GetWidth() == m_usWidth) && 
        (pkOptDest->GetHeight() == m_usHeight) &&
        (pkOptDest->GetPixelFormat() == m_kFormat))
    {
        pkDest = pkOptDest;
    }
    else
    {
        pkDest = new NiPixelData(m_usWidth, m_usHeight, m_kFormat);
    }

    unsigned int uiDataSize;
    UInt32* pulSGIStartTable = NULL;   // 32-bit file offsets

    if (m_bRLE) 
    {
        unsigned int i;
        
        unsigned int uiTableSize = m_usHeight * m_usDepth;

        pulSGIStartTable = new UInt32[uiTableSize];
        
        if (pulSGIStartTable == NULL)
        {
            m_kReadCriticalSection.Unlock();
            return false;
        }

        NiStreamLoadBinary(kIst, pulSGIStartTable, uiTableSize);

        // compute the remaining file length using the table
        uiDataSize = 0;
        for (i = 0; i < uiTableSize; i++) 
        {
            unsigned int uiTemp;
            NiStreamLoadBinary(kIst, uiTemp);
            uiDataSize += uiTemp;
        }
    }
    else 
    {
        uiDataSize = m_usWidth * m_usHeight 
            * m_usDepth * m_ucBytesPerComponent;
    }
    
    unsigned char* pucSGIImageData = NiAlloc(unsigned char, uiDataSize);
    if (pucSGIImageData == NULL)
    {
        m_kReadCriticalSection.Unlock();
        return NULL;
    }

    // read the entire pixel data into a block
    NiStreamLoadBinary(kIst, pucSGIImageData, uiDataSize);

    unsigned int uiDestPixelStride = pkDest->GetPixelStride();

    unsigned int uiDestRowStride = pkDest->GetWidth() * uiDestPixelStride;
    
    unsigned char* pucDestImageData = pkDest->GetPixels(0);

    if (m_bRLE)
    {
        int iDataOffest 
            = 512 + m_usHeight * m_usDepth * sizeof(unsigned int) * 2;

        if (m_ucBytesPerComponent == 1)
        {
            for (unsigned int i = 0; i < m_usDepth; i++) 
            {
                unsigned char *pucOut = pucDestImageData 
                    + uiDestRowStride*(m_usHeight - 1) + i;

                for (unsigned int j = 0; j < m_usHeight; j++) 
                {
                    int iIndex = pulSGIStartTable[j + i * m_usHeight] 
                        - iDataOffest;

                    ProcessRLERowByte(pucOut, pucSGIImageData + iIndex, 
                        uiDestPixelStride);

                    pucOut -= uiDestRowStride;
                }
            }
        }
        else
        {
            for (unsigned int i = 0; i < m_usDepth; i++) 
            {
                unsigned char *pucOut = pucDestImageData 
                    + uiDestRowStride*(m_usHeight - 1) + i;

                for (unsigned int j = 0; j < m_usHeight; j++) 
                {
                    int iIndex = pulSGIStartTable[j + i * m_usHeight] 
                        - iDataOffest;

                    ProcessRLERowWord(pucOut, pucSGIImageData + iIndex, 
                        uiDestPixelStride);

                    pucOut -= uiDestRowStride;
                }
            }
        }
    }
    else
    {
        unsigned char* pucSGIImagePtr = pucSGIImageData;

        if(m_ucBytesPerComponent == 1)
        {
            for (unsigned int i = 0; i < m_usDepth; i++) 
            {
                unsigned char *pucOut = pucDestImageData 
                    + uiDestRowStride*(m_usHeight - 1) + i;

                for (unsigned int j = 0; j < m_usHeight; j++) 
                {
                    for (unsigned short k = 0; k < m_usWidth; k++) 
                    {
                        *pucOut = *(pucSGIImagePtr++);
                        pucOut += uiDestPixelStride;
                    }

                    // skip back over scanline just written and the one before
                    pucOut -= 2*uiDestRowStride;
                }
            }
        }
        else
        {
            for (unsigned int i = 0; i < m_usDepth; i++) 
            {
                unsigned char *pucOut = pucDestImageData 
                    + uiDestRowStride*(m_usHeight - 1) + i;

                for (unsigned int j = 0; j < m_usHeight; j++) 
                {
                    for (unsigned short k = 0; k < m_usWidth; k++) 
                    {
                        *pucOut = *pucSGIImagePtr;
                        pucSGIImagePtr += 2;
                        pucOut += uiDestPixelStride;
                    }

                    // skip back over scanline just written and the one before
                    pucOut -= 2*uiDestRowStride;
                }
            }
        }
    }

    NiFree(pucSGIImageData);
    NiFree(pulSGIStartTable);

    // If the image is gray or gray+alpha, we must reformat the initially-
    // read pixels into the correct format
    if (m_usDepth == 1)
    {
        unsigned int uiPixels = m_usWidth*m_usHeight;
        unsigned char* pucData = pkDest->GetPixels(0);

        for(unsigned int i = 0; i < uiPixels; i++)
        {
            // replicate gray
            *(pucData+1) = *(pucData+2) = *pucData;
            pucData += 3;
        }
    }
    else if (m_usDepth == 2)
    {
        unsigned int uiPixels = m_usWidth*m_usHeight;
        unsigned char* pucData = pkDest->GetPixels(0);

        for(unsigned int i = 0; i < uiPixels; i++)
        {
            // move alpha
            *(pucData+3) = *(pucData+1);

            // replicate gray
            *(pucData+1) = *(pucData+2) = *pucData;
            pucData += 4;
        }
    }

    m_kReadCriticalSection.Unlock();
    return pkDest;
}
