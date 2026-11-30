// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFilename.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3FD24 XB1.2.1 0x82A8554C PC1.2 0x00BA4C24 PC1.1 0x00B62F94 PC1.0 0x00B49314 XB1.0 ?. Name src: Gamebryo 2.3.0.1
char* NiImageConverter::ms_pcPlatformSubDir;

// Name & locals src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (+,uiNumFaces).
// FUNCTION PC1.2.1 0x0071AEC0 XB1.2.1 0x8260F590 PC1.2 0x008E68B0 PC1.1 0x00738BC0 PC1.0 0x00738D70 XB1.0 ?.
bool NiImageConverter::ReadImageFileInfo(const char* pcFilename, NiPixelFormat& kFmt, bool& bMipmap, UInt32& uiWidth, UInt32& uiHeight, UInt32& uiNumFaces)
{
    NiFilename kFileName(pcFilename);
    const char* pcExt = kFileName.GetExt();

    if (m_kReader.CanReadFile(pcExt))
    {
        NiFile* kIst = NiFile::GetFile(pcFilename, NiFile::READ_ONLY);
        if ((!kIst) || (!(*kIst)))
        {
            delete kIst;
            return false;
        }
        
        if (m_kReader.ReadHeader(*kIst, uiWidth, uiHeight, kFmt, bMipmap, 
            uiNumFaces))
        {
            delete kIst;
            return true;
        }

        delete kIst;
    }

    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071AFB0 XB1.2.1 0x8260F6A8 PC1.2 0x008E69A0 PC1.1 0x00738C90 PC1.0 0x00738E40 XB1.0 ?.
NiPixelData* NiImageConverter::ReadImageFile(const char* pcFilename, NiPixelData* pkOptDest)
{
    NiFilename kFileName(pcFilename);
    const char* pcExt = kFileName.GetExt();

    if (m_kReader.CanReadFile(pcExt))
    {
        NiFile* kIst = NiFile::GetFile(pcFilename, NiFile::READ_ONLY);
        if ((!kIst) || (!(*kIst)))
        {
            delete kIst;
            return false;
        }
        NiPixelData* pkDest = m_kReader.ReadFile(*kIst, pkOptDest);

        if (pkDest)
        {
            delete kIst;
            return pkDest;
        }

        delete kIst;
    }

    return NULL;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071B070 XB1.2.1 0x8260F7A0 PC1.2 0x008E6A60 PC1.1 0x00738D40 PC1.0 0x00738EF0 XB1.0 ?.
bool NiImageConverter::CanConvertPixelData(const NiPixelFormat& kSrcFmt, const NiPixelFormat& kDestFmt) const
{
    return kSrcFmt == kDestFmt;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (memcpy -> NiMemcpy).
// FUNCTION PC1.2.1 0x0071B300 XB1.2.1 0x8260F910 PC1.2 0x008E6CF0 PC1.1 - PC1.0 - XB1.0 ?.
NiPixelData* NiImageConverter::ConvertPixelData(const NiPixelData& kSrc, const NiPixelFormat& kDestFmt, NiPixelData* pkOptDest, bool bMipmap)
{
    if (kSrc.GetPixelFormat() != kDestFmt)
        return NULL;

    if (pkOptDest)
    {
        if (pkOptDest == &kSrc)
        {
            // Source equals optional destination - return without any copies
            return pkOptDest;
        }
        else if ((pkOptDest->GetPixelFormat() == kDestFmt) &&
            (pkOptDest->GetWidth() == kSrc.GetWidth()) &&
            (pkOptDest->GetHeight() == kSrc.GetHeight()) &&
            (pkOptDest->GetNumMipmapLevels() <= kSrc.GetNumMipmapLevels()))
        {
            // Destination size, format and miplevels match - copy into 
            // supplied destination data objects
            unsigned uiMaxLevel = pkOptDest->GetNumMipmapLevels();
            for (unsigned int uiMip = 0; uiMip < uiMaxLevel; uiMip++)
            {
                NiMemcpy(pkOptDest->GetPixels(uiMip), kSrc.GetPixels(uiMip),
                    kSrc.GetSizeInBytes(uiMip));
            }

            if (kSrc.GetPalette())
            {
                // Copy the palette.
                if (!pkOptDest->GetPalette())
                    pkOptDest->SetPalette(new NiPalette(*kSrc.GetPalette()));
                else
                    *pkOptDest->GetPalette() = *kSrc.GetPalette();
            }

            return pkOptDest;
        }
    }
    
    // allocate the required destination data and copy into it
    NiPixelData* pkDest = new NiPixelData(kSrc);

    return pkDest;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0071B090 XB1.2.1 0x8260F7B0 PC1.2 0x008E6A80 PC1.1 0x00738D60 PC1.0 0x00738F10 XB1.0 ?.
char* NiImageConverter::ConvertFilenameToPlatformSpecific(const char* pcPath)
{
    char* pcPlatformPath = NiAlloc(char, 260);
    if (ms_pcPlatformSubDir)
    {
        NiFilename kPlatform(pcPath);
        kPlatform.SetPlatformSubDir(ms_pcPlatformSubDir);
        kPlatform.GetFullPath(pcPlatformPath, 260);
    }
    else
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        NiStrncpy(pcPlatformPath, 260, pcPath, strlen(pcPath) + 1);
#else
        strncpy_s(pcPlatformPath, 260, pcPath, strlen(pcPath) + 1);
#endif
    }
    return pcPlatformPath;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071ADD0 XB1.2.1 0x8260F488 PC1.2 0x008E67C0 PC1.1 0x00738AE0 PC1.0 0x00738C90 XB1.0 ?.
NiImageConverter::NiImageConverter()
{
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0071AE40 XB1.2.1 0x8260F500 PC1.2 0x008E6830 PC1.1 0x00738B40 PC1.0 0x00738CF0 XB1.0 ?.
NiImageConverter::~NiImageConverter()
{
    if (ms_pcPlatformSubDir)
    {
        NiFree(ms_pcPlatformSubDir);
    }
    ms_pcPlatformSubDir = NULL;
}

// FUNCTION PC1.2.1 0x0071B2E0 XB1.2.1 0x8260F8C0 PC1.2 0x008E6CD0 PC1.1 0x00738FC0 PC1.0 0x00739170 XB1.0 ?.

// FUNCTION PC1.2.1 0x0071FA90 XB1.2.1 0x82614C58 PC1.2 0x008EB410 PC1.1 0x0073D4D0 PC1.0 0x0073D680 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071B290 XB1.2.1 ? PC1.2 0x008E6C80 PC1.1 0x00738F70 PC1.0 0x00739120 XB1.0 ?.
void NiImageConverter::SetImageConverter(NiImageConverter* pkConverter)
{
    ms_spConverter = pkConverter;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071B190 XB1.2.1 0x8260F858 PC1.2 0x008E6B80 PC1.1 0x00738E80 PC1.0 0x00739030 XB1.0 ?.
void NiImageConverter::_SDMInit()
{
    ms_spConverter = new NiImageConverter;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071B240 XB1.2.1 ? PC1.2 0x008E6C30 PC1.1 0x00738F20 PC1.0 0x007390D0 XB1.0 ?.
void NiImageConverter::_SDMShutdown()
{
    ms_spConverter = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071B280 XB1.2.1 0x8260F478 PC1.2 0x008E6C70 PC1.1 0x00738F60 PC1.0 0x00739110 XB1.0 ?.
NiImageConverter* NiImageConverter::GetImageConverter()
{
    return ms_spConverter;
}

// INIT PC1.2.1 0x00A09F50 XB1.2.1 ? PC1.2 0x00A05F60 PC1.1 0x009DD490 PC1.0 0x009CBE40 XB1.0 ?.
// DEST PC1.2.1 0x00A26B10 XB1.2.1 ? PC1.2 0x00A27390 PC1.1 0x009FA8B0 PC1.0 0x009E9240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD28 XB1.2.1 0x82A85550 PC1.2 0x00BA4C28 PC1.1 0x00B62F98 PC1.0 0x00B49318 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiImageConverter> NiImageConverter::ms_spConverter;
