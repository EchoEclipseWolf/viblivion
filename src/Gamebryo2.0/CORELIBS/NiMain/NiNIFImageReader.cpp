// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiNIFImageReader.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNIFImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00733940 XB1.2.1 0x8262D158 PC1.2 0x00903330 PC1.1 0x007B7200 PC1.0 0x007B7140 XB1.0 ?.
NiNIFImageReader::NiNIFImageReader()
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007338B0 XB1.2.1 0x8262D010 PC1.2 0x009032A0 PC1.1 0x007B7180 PC1.0 0x007B70C0 XB1.0 ?.
NiNIFImageReader::~NiNIFImageReader()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00733920 XB1.2.1 ? PC1.2 0x00903310 PC1.1 0x007B71E0 PC1.0 0x007B7120 XB1.0 ?.
bool NiNIFImageReader::CanReadFile(const char* pcFileExtension) const
{
    if(!NiStricmp(pcFileExtension, ".nif"))
        return true;
    else
        return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPixelData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x007339E0 XB1.2.1 0x8262D228 PC1.2 0x009033D0 PC1.1 0x007B7290 PC1.0 0x007B71D0 XB1.0 ?.
NiPixelData* NiNIFImageReader::ReadFile(NiFile& kIst, NiPixelData* pkOptDest)
{
    // cannot use the read header function - we can only read the entire
    // data file in this case

    // Since the reader is usually owned by a static image converter class,
    // we lock for safety.
    m_kReadCriticalSection.Lock();

    // special load - NIF file must contain a single NiPixelData object
    m_kStream.RemoveAllObjects();
    m_kStream.Load(&kIst);

    if (m_kStream.GetObjectCount() != 1)
    {
        m_kReadCriticalSection.Unlock();
        return NULL;
    }

    NiObject* pkPixelData = m_kStream.GetObjectAt(0);
    if (!NiPixelData::IsKindOf(&NiPixelData::ms_RTTI, pkPixelData))
    {
        m_kReadCriticalSection.Unlock();
        return NULL;
    }

    m_kReadCriticalSection.Unlock();
    return (NiPixelData*)pkPixelData;
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NiPixelDataPtr -> NiPointer<NiPixelData>).
// FUNCTION PC1.2.1 0x00733AA0 XB1.2.1 0x8262D058 PC1.2 0x00903490 PC1.1 0x007B7340 PC1.0 0x007B7280 XB1.0 ?.
bool NiNIFImageReader::ReadHeader(NiFile& kIst, UInt32& uiWidth, UInt32& uiHeight, NiPixelFormat& kFormat, bool& bMipmap, UInt32& uiFaces)
{
    // Read header is not cheaper than ReadFile in this case
    NiPointer<NiPixelData> spData = ReadFile(kIst, NULL);

    if (spData)
    {
        uiWidth = spData->GetWidth();
        uiHeight = spData->GetHeight();
        kFormat = spData->GetPixelFormat();
        bMipmap = (spData->GetNumMipmapLevels() > 1) ? true : false;
        uiFaces = spData->GetNumFaces();

        return true;
    }
    else
    {
        return false;
    }
}

// FUNCTION PC1.2.1 0x007339C0 XB1.2.1 0x8262D1B8 PC1.2 0x009033B0 PC1.1 0x007B7270 PC1.0 0x007B71B0 XB1.0 ?.


// FUNCTION PC1.2.1 0x00733880 XB1.2.1 ? PC1.2 0x00905400 PC1.1 0x007BB040 PC1.0 0x007BAFA0 XB1.0 ?.

