// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.h"
#include <string.h>

// INIT PC1.2.1 0x00A09F80 XB1.2.1 ? PC1.2 0x00A05F90 PC1.1 0x009DD640 PC1.0 0x009CBFF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD34 XB1.2.1 0x82A85554 PC1.2 0x00BA4C34 PC1.1 0x00B6300C PC1.0 0x00B4938C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSourceCubeMap, NiSourceTexture);

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00720A30 XB1.2.1 0x82615648 PC1.2 0x008EC330 PC1.1 0x0073ED00 PC1.0 0x0073EE70 XB1.0 ?.
NiSourceCubeMap* NiSourceCubeMap::Create(NiPixelData* pkPosXRaw, NiPixelData* pkNegXRaw, NiPixelData* pkPosYRaw, NiPixelData* pkNegYRaw, NiPixelData* pkPosZRaw, NiPixelData* pkNegZRaw, NiRenderer* pkRenderer, FormatPrefs& kPrefs)
{
    NiSourceCubeMap* texture = new NiSourceCubeMap;
    texture->m_kFormatPrefs = kPrefs;
    texture->LoadFromPixelData(pkPosXRaw, pkNegXRaw, pkPosYRaw, pkNegYRaw, pkPosZRaw, pkNegZRaw);
    if (texture->m_eFace != FACE_POS_X)
        texture->m_eFace = FACE_POS_X;
    if (pkRenderer && !pkRenderer->CreateSourceCubeMapRendererData(texture))
    {
        delete texture;
        return NULL;
    }
    return texture;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00720F80 XB1.2.1 0x82615510 PC1.2 0x008EC880 PC1.1 0x0073F230 PC1.0 0x0073F3A0 XB1.0 ?.
NiSourceCubeMap* NiSourceCubeMap::Create(const char* pcPosXFilename, const char* pcNegXFilename,
    const char* pcPosYFilename, const char* pcNegYFilename, const char* pcPosZFilename, const char* pcNegZFilename,
    NiRenderer* renderer, FormatPrefs& kPrefs)
{
    NiSourceCubeMap* texture = new NiSourceCubeMap;
    texture->m_kFormatPrefs = kPrefs;
    NiSearchPath searchPath;
    texture->LoadFromFiles(pcPosXFilename, pcNegXFilename, pcPosYFilename, pcNegYFilename, pcPosZFilename, pcNegZFilename,
        searchPath);
    if (texture->m_eFace != FACE_POS_X)
        texture->m_eFace = FACE_POS_X;
    if (renderer)
    {
        if (!texture->m_spSrcPixelData ||
            !renderer->CreateSourceCubeMapRendererData(texture))
        {
            delete texture;
            return 0;
        }
    }
    return texture;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x007204C0 XB1.2.1 0x82614D70 PC1.2 0x008EBDC0 PC1.1 0x0073E760 PC1.0 0x0073E910 XB1.0 ?.
void NiSourceCubeMap::LoadPixelDataFromFile()
{
    if (!m_spSrcPixelData && m_pcPlatformFilename)
    {
        NiImageConverter* pkConverter = NiImageConverter::GetImageConverter();
        assert(pkConverter);
        m_spSrcPixelData = pkConverter->ReadImageFile(m_pcPlatformFilename,
            NULL);
    }
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00720510 XB1.2.1 0x82615758 PC1.2 0x008EBE10 PC1.1 0x0073E7F0 PC1.0 0x0073E960 XB1.0 ?.
NiSourceCubeMap::~NiSourceCubeMap()
{
    m_spSrcPixelData = 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007203D0 XB1.2.1 0x82614DF8 PC1.2 0x008EBD30 PC1.1 0x0073E6B0 PC1.0 0x0073E860 XB1.0 ?.
bool NiSourceCubeMap::CreateRendererData()
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();

    if (pkRenderer && !pkRenderer->CreateSourceCubeMapRendererData(this))
        return false;

    return true;   
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00720B40 XB1.2.1 0x82615208 PC1.2 0x008EC440 PC1.1 0x0073EE10 PC1.0 0x0073EF80 XB1.0 ?.
void NiSourceCubeMap::LoadFromFiles(const char* pcPosXFilename, const char* pcNegXFilename,
    const char* pcPosYFilename, const char* pcNegYFilename, const char* pcPosZFilename, const char* pcNegZFilename,
    NiSearchPath& kPath)
{
    NiPointer<NiPixelData> aspFaceSrcPixelDatas[FACE_NUM];
    const char* apcNames[FACE_NUM] = { pcPosXFilename, pcNegXFilename, pcPosYFilename, pcNegYFilename, pcPosZFilename, pcNegZFilename };
    NiImageConverter* pkConverter = NiImageConverter::GetImageConverter();
    for (UInt32 i = 0; i < FACE_NUM; ++i)
    {
        UInt32 length = strlen(apcNames[i]) + 1;
        char* pcName = new char[length];
        NiStrcpy(pcName, length, apcNames[i]);
        NiStandardizeFilePath(pcName);
        char* pcPlaformName =
            NiImageConverter::ConvertFilenameToPlatformSpecific(pcName);
        kPath.SetFilePath(pcPlaformName);
        kPath.Reset();
        char acFile[260];
        while (kPath.GetNextSearchPath(acFile, sizeof(acFile)))
        {
            if (NiFile::Access(acFile, NiFile::READ_ONLY))
            {
                aspFaceSrcPixelDatas[i] = pkConverter->ReadImageFile(acFile, 0);
                delete[] pcPlaformName;
                delete[] pcName;
                break;
            }
        }
        if (aspFaceSrcPixelDatas[i] == NULL)
            return;
    }
    LoadFromPixelData(aspFaceSrcPixelDatas[FACE_POS_X], aspFaceSrcPixelDatas[FACE_NEG_X],
        aspFaceSrcPixelDatas[FACE_POS_Y], aspFaceSrcPixelDatas[FACE_NEG_Y], aspFaceSrcPixelDatas[FACE_POS_Z],
        aspFaceSrcPixelDatas[FACE_NEG_Z]);
}

// Legacy (pre 10.3.0.6) cube maps stored six separate faces; merge them into
// one six-face pixel data object.
// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007205A0 XB1.2.1 0x82614E50 PC1.2 0x008EBEA0 PC1.1 0x0073E870 PC1.0 0x0073E9E0 XB1.0 ?.
void NiSourceCubeMap::LoadFromPixelData(NiPixelData* pkPosXRaw, NiPixelData* pkNegXRaw, NiPixelData* pkPosYRaw, NiPixelData* pkNegYRaw, NiPixelData* pkPosZRaw, NiPixelData* pkNegZRaw)
{
    m_spSrcPixelData = new NiPixelData(pkPosXRaw->GetWidth(), pkPosXRaw->GetHeight(),
        pkPosXRaw->GetPixelFormat(), pkPosXRaw->GetNumMipmapLevels(), FACE_NUM);

    NiPointer<NiPixelData> aspFaceSrcPixelDatas[FACE_NUM];

    aspFaceSrcPixelDatas[FACE_POS_X] = pkPosXRaw;
    aspFaceSrcPixelDatas[FACE_NEG_X] = pkNegXRaw;
    aspFaceSrcPixelDatas[FACE_POS_Y] = pkPosYRaw;
    aspFaceSrcPixelDatas[FACE_NEG_Y] = pkNegYRaw;
    aspFaceSrcPixelDatas[FACE_POS_Z] = pkPosZRaw;
    aspFaceSrcPixelDatas[FACE_NEG_Z] = pkNegZRaw;
    for (UInt32 uiFace = 0; uiFace < FACE_NUM; ++uiFace)
    {
        for (UInt32 uiMip = 0; uiMip < aspFaceSrcPixelDatas[uiFace]->GetNumMipmapLevels();
            ++uiMip)
        {
            UInt8* pcDestData = m_spSrcPixelData->GetPixels(uiMip, uiFace);
            const UInt8* pcSrcData = aspFaceSrcPixelDatas[uiFace]->GetPixels(uiMip);
            UInt32 uiSize = aspFaceSrcPixelDatas[uiFace]->GetSizeInBytes(uiMip);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            NiMemcpy(pcDestData, m_spSrcPixelData->GetSizeInBytes(uiMip), pcSrcData, uiSize);
#else // 1.2 change: plain copy, no destination-size check.
            memcpy(pcDestData, pcSrcData, uiSize);
#endif
        }
    }

    // Note that this function intentionally does not copy the palette from
    // the source pixel data objects. This is because palettized cube maps
    // are not supported.
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00720880 XB1.2.1 0x826154A0 PC1.2 0x008EC180 PC1.1 0x0073EB50 PC1.0 0x0073ECC0 XB1.0 ?.
NiObject* NiSourceCubeMap::CreateObject()
{
    return new NiSourceCubeMap;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00720DB0 XB1.2.1 0x826157C8 PC1.2 0x008EC6B0 PC1.1 0x0073F060 PC1.0 0x0073F1D0 XB1.0 ?.
void NiSourceCubeMap::LoadBinary(NiStream& kStream)
{
    if (kStream.GetFileVersion() < kStream.GetVersion(10,3,0,6))
    {
        // We completely bypass NiSourceTexture here b/c we don't stream
        // its data members..

        NiTexture::LoadBinary(kStream);

        // IncRefCount() guarantees that "this" won't be deleted
        // by kStream.ChangeObject if this is a shared texture.
        IncRefCount();

        NiBool bExternalTexture = false;
            
        NiStreamLoadBinary(kStream, bExternalTexture);

        // Read in all the filenames and convert them to platform specific if 
        // possible
        unsigned int ui = 0;
        char* apcNames[FACE_NUM];
        memset(apcNames, 0, FACE_NUM*sizeof(char*)); 
        
        for (ui = 0; ui < FACE_NUM; ui++)
        {
            kStream.LoadCString(apcNames[ui]);
        }
        
        // Handle the array of pixel data pointers
        kStream.SetNumberOfLinkIDs(FACE_NUM);

        for (ui = 0; ui < FACE_NUM; ui++)
        {
            kStream.ReadLinkID();   // m_spSrcPixelData
        }

        // Don't look for shared textures until we know how to do it right.

        if (bExternalTexture)
        {  
            // Grab the search path object and prepare to search for the file
            NiSearchPath& kPath = *kStream.GetSearchPath();
            LoadFromFiles(apcNames[FACE_POS_X], apcNames[FACE_NEG_X],
                apcNames[FACE_POS_Y], apcNames[FACE_NEG_Y], 
                apcNames[FACE_POS_Z], apcNames[FACE_NEG_Z], kPath);
        }

        // Clean up the names because they aren't needed any longer
        for (ui = 0; ui < FACE_NUM; ui++)
        {
            NiFree(apcNames[ui]);
        }

        NiStreamLoadEnum(kStream, m_kFormatPrefs.m_ePixelLayout);
        NiStreamLoadEnum(kStream, m_kFormatPrefs.m_eMipMapped);
        NiStreamLoadEnum(kStream, m_kFormatPrefs.m_eAlphaFmt);

        NiBool bStatic = m_bStatic;
        NiStreamLoadBinary(kStream, bStatic);
        m_bStatic = (bStatic != 0);
        DecRefCount();
    }
    else
    {
        NiSourceTexture::LoadBinary(kStream);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiPixelDataPtr -> NiPointer<NiPixelData>).
// FUNCTION PC1.2.1 0x00720900 XB1.2.1 0x82615028 PC1.2 0x008EC200 PC1.1 0x0073EBD0 PC1.0 0x0073ED40 XB1.0 ?.
void NiSourceCubeMap::LinkObject(NiStream& kStream)
{
    if (kStream.GetFileVersion() < kStream.GetVersion(10,3,0,6))
    {
        NiTexture::LinkObject(kStream);

        NiPointer<NiPixelData> aspFaceSrcPixelDatas[FACE_NUM];
        if (kStream.GetNumberOfLinkIDs() == FACE_NUM)
        {
            for (unsigned int ui = 0; ui < FACE_NUM; ui++)
            {
                aspFaceSrcPixelDatas[ui] = 
                    (NiPixelData*)kStream.GetObjectFromLinkID();
            }
        }

        if (m_spSrcPixelData == NULL)
        {
            LoadFromPixelData(aspFaceSrcPixelDatas[FACE_POS_X], 
                aspFaceSrcPixelDatas[FACE_NEG_X], 
                aspFaceSrcPixelDatas[FACE_POS_Y], 
                aspFaceSrcPixelDatas[FACE_NEG_Y], 
                aspFaceSrcPixelDatas[FACE_POS_Z], 
                aspFaceSrcPixelDatas[FACE_NEG_Z]);
        }
    }
    else
    {
        NiSourceTexture::LinkObject(kStream);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00720450 XB1.2.1 0x82614CA8 PC1.2 0x008EBD50 PC1.1 0x0073E6D0 PC1.0 0x0073E880 XB1.0 ?.
bool NiSourceCubeMap::RegisterStreamables(NiStream& kStream)
{
   if (!NiSourceTexture::RegisterStreamables(kStream))
        return false;

   return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00720470 XB1.2.1 0x82614CD8 PC1.2 0x008EBD70 PC1.1 0x0073E6F0 PC1.0 0x0073E8A0 XB1.0 ?.
void NiSourceCubeMap::SaveBinary(NiStream& kStream)
{
    NiSourceTexture::SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00720480 XB1.2.1 0x82614CE0 PC1.2 0x008EBD80 PC1.1 0x0073E700 PC1.0 0x0073E8B0 XB1.0 ?.
bool NiSourceCubeMap::IsEqual(NiObject* pkObject)
{
    if (!NiSourceTexture::IsEqual(pkObject))
        return false;

    NiSourceCubeMap* pkTexture = (NiSourceCubeMap*)pkObject;

    if ((m_kFormatPrefs.m_ePixelLayout != 
        pkTexture->m_kFormatPrefs.m_ePixelLayout) ||
        (m_kFormatPrefs.m_eMipMapped != 
        pkTexture->m_kFormatPrefs.m_eMipMapped) ||
        (m_kFormatPrefs.m_eAlphaFmt != 
        pkTexture->m_kFormatPrefs.m_eAlphaFmt) ||
        (m_bStatic != pkTexture->m_bStatic))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00721120 XB1.2.1 0x82615A08 PC1.2 0x008ECA20 PC1.1 0x0073F3A0 PC1.0 0x0073F510 XB1.0 ?.
void NiSourceCubeMap::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiSourceTexture::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(NiSourceCubeMap::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x00720B20 XB1.2.1 ? PC1.2 0x008EC420 PC1.1 0x0073EDF0 PC1.0 0x0073EF60 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007203F0 XB1.2.1 ? PC1.2 F0x008CD350 PC1.1 F0x006F3440 PC1.0 F0x006F3620 XB1.0 ?.
void NiSourceCubeMap::PostLinkObject(NiStream& kStream)
{
    // Normally, PostLinkObject is called on the parent class at this point.
    // However, this causes problems streaming NiSourceCubeMap, so this call
    // is excluded.

    // This cannot be done in LinkObject, as we must assume that the 
    // NiPixelData object (if any) has been linked as well, in case the 
    // NiPixelData object contains a palette.
    if (!NiSourceTexture::ms_bPreload)
        return;
    //Creating the renderer data may delete the pixels on a shared
    //texture, so we must protect the cleanup code in streaming.
    NiStream::LockCleanupSection();
    CreateRendererData();
    NiStream::UnlockCleanupSection();
}
