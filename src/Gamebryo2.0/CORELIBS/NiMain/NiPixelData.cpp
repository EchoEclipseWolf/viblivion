// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPixelData.cpp).
#include <assert.h>
#include <cstring>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A09CF0 XB1.2.1 ? PC1.2 0x00A05D00 PC1.1 0x009DBE40 PC1.0 0x009CA7F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FAD4 XB1.2.1 0x82A85368 PC1.2 0x00BA49D4 PC1.1 0x00B621C0 PC1.0 0x00B48540 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPixelData, NiObject);

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0070EAF0 XB1.2.1 0x82602008 PC1.2 0x008DA150 PC1.1 0x00709120 PC1.0 0x00709300 XB1.0 ?.
void NiPixelData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    m_kPixelFormat.LoadBinary(kStream);

    kStream.ReadLinkID();   // m_spPalette
    NiStreamLoadBinary(kStream, m_uiMipmapLevels);
    NiStreamLoadBinary(kStream, m_uiPixelStride);

    unsigned int auiWidth[16], auiHeight[16], auiOffsetInBytes[16];

    assert(m_uiMipmapLevels <= 16);
    for (unsigned int i = 0; i < m_uiMipmapLevels; i++)
    {
        NiStreamLoadBinary(kStream, auiWidth[i]);
        NiStreamLoadBinary(kStream, auiHeight[i]);
        NiStreamLoadBinary(kStream, auiOffsetInBytes[i]);
    }

    NiStreamLoadBinary(kStream, auiOffsetInBytes[m_uiMipmapLevels]);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 3, 0, 6))
    {
        m_uiFaces = 1;
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uiFaces);
    }

    AllocateData(m_uiMipmapLevels, m_uiFaces, 
        auiOffsetInBytes[m_uiMipmapLevels]);
    
    unsigned int uiDestSize =  m_uiMipmapLevels << 2;
    NiMemcpy(m_puiWidth, &auiWidth, uiDestSize);
    NiMemcpy(m_puiHeight, &auiHeight, uiDestSize);

    uiDestSize = (m_uiMipmapLevels + 1) << 2;
    NiMemcpy(m_puiOffsetInBytes, &auiOffsetInBytes, uiDestSize);

    NiStreamLoadBinary(kStream, m_pucPixels, 
        m_puiOffsetInBytes[m_uiMipmapLevels]*m_uiFaces);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070E8E0 XB1.2.1 0x826017B0 PC1.2 0x008D9F40 PC1.1 0x00708F90 PC1.0 0x00709170 XB1.0 ?.
void NiPixelData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    m_spPalette = (NiPalette*) kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070E940 XB1.2.1 0x82601800 PC1.2 0x008D9FA0 PC1.1 0x00708FF0 PC1.0 0x007091D0 XB1.0 ?.
bool NiPixelData::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    if (m_spPalette)
        m_spPalette->RegisterStreamables(kStream);

    return true;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070ECD0 XB1.2.1 0x82602238 PC1.2 0x008DA330 PC1.1 0x00709300 PC1.0 0x007094E0 XB1.0 ?.
void NiPixelData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    
    m_kPixelFormat.SaveBinary(kStream);

    kStream.SaveLinkID(m_spPalette);
    NiStreamSaveBinary(kStream, m_uiMipmapLevels);
    NiStreamSaveBinary(kStream, m_uiPixelStride);

    for (unsigned int i = 0; i < m_uiMipmapLevels; i++)
    {
        NiStreamSaveBinary(kStream, m_puiWidth[i]);
        NiStreamSaveBinary(kStream, m_puiHeight[i]);
        NiStreamSaveBinary(kStream, m_puiOffsetInBytes[i]);
    }

    NiStreamSaveBinary(kStream, m_puiOffsetInBytes[m_uiMipmapLevels]);
    NiStreamSaveBinary(kStream, m_uiFaces);

    NiStreamSaveBinary(kStream, m_pucPixels, 
        m_puiOffsetInBytes[m_uiMipmapLevels]*m_uiFaces);
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070E970 XB1.2.1 0x82601870 PC1.2 0x008D9FD0 PC1.1 0x00709020 PC1.0 0x00709200 XB1.0 ?.
bool NiPixelData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiPixelData* pkPixelData = (NiPixelData*)pkObject;

    if (m_kPixelFormat != pkPixelData->m_kPixelFormat)
        return false;

    if (m_spPalette && !m_spPalette->IsEqual(pkPixelData->m_spPalette))
        return false;

    if ((m_uiMipmapLevels != pkPixelData->m_uiMipmapLevels) ||
        (m_uiPixelStride != pkPixelData->m_uiPixelStride))
    {
        return false;
    }

    for (unsigned int i = 0; i < m_uiMipmapLevels; i++)
    {
        if ((m_puiWidth[i] != pkPixelData->m_puiWidth[i]) ||
            (m_puiHeight[i] != pkPixelData->m_puiHeight[i]) ||
            (m_puiOffsetInBytes[i] != pkPixelData->m_puiOffsetInBytes[i]))
        {
            return false;
        }

    }

    if (m_puiOffsetInBytes[m_uiMipmapLevels] != 
        pkPixelData->m_puiOffsetInBytes[m_uiMipmapLevels]) 
    {
        return false;
    }

    if (m_uiFaces != pkPixelData->m_uiFaces) 
    {
        return false;
    }

    if (memcmp(m_pucPixels, pkPixelData->m_pucPixels, 
        m_puiOffsetInBytes[m_uiMipmapLevels]) != 0)
    {
        return false;
    }

    return true;
}

// Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0070E560 XB1.2.1 0x82601C00 PC1.2 0x008D9BC0 PC1.1 0x00708C20 PC1.0 0x00708E00 XB1.0 ?.
NiPixelData::NiPixelData(unsigned int uiWidth, unsigned int uiHeight, const NiPixelFormat& kFormat, unsigned int uiMipmapLevels, unsigned int uiFaces)
{
    m_kPixelFormat = kFormat;

    assert(uiMipmapLevels <= ComputeMipmapLevels(uiWidth, uiHeight));

    if (uiMipmapLevels == 0)
        m_uiMipmapLevels = ComputeMipmapLevels(uiWidth, uiHeight);
    else
        m_uiMipmapLevels = uiMipmapLevels;
    m_uiFaces = uiFaces;

    unsigned int auiWidth[16], auiHeight[16], auiOffsetInBytes[16];
    
    auiOffsetInBytes[0] = 0;

    unsigned int i;
    if (!kFormat.GetCompressed())
    {
        m_uiPixelStride = kFormat.GetBitsPerPixel() >> 3;

        if (m_uiPixelStride)
        {
            for (i = 0; i < m_uiMipmapLevels; i++)
            {
                auiWidth[i] = uiWidth ? uiWidth : 1;
                auiHeight[i] = uiHeight ? uiHeight : 1;
                auiOffsetInBytes[i + 1] = auiOffsetInBytes[i] + 
                    m_uiPixelStride * auiWidth[i] * auiHeight[i];

                uiWidth >>= 1;
                uiHeight >>= 1;
            }
        }
        else
        {
            // Assume this is a 4 bit representation
            // since pixel stride came out to be zero.
            for (i = 0; i < m_uiMipmapLevels; i++)
            {
                auiWidth[i] = uiWidth ? uiWidth : 1;
                auiHeight[i] = uiHeight ? uiHeight : 1;
                auiOffsetInBytes[i + 1] = auiOffsetInBytes[i] + 
                    (auiWidth[i] * auiHeight[i] >> 1);

                uiWidth >>= 1;
                uiHeight >>= 1;
            }
        }

    }
    else
    {
        m_uiPixelStride = 0;

        // bytes per block
        unsigned int uiSizeInBytes;
        if (kFormat.GetFormat() == NiPixelFormat::FORMAT_DXT1)
            uiSizeInBytes = 8; // format uses 64 bits per 4x4 pixel block
        else
            uiSizeInBytes = 16; // format uses 128 bits per 4x4 pixel block

        for (i = 0; i < m_uiMipmapLevels; i++)
        {
            auiWidth[i] = uiWidth ? uiWidth : 1;
            auiHeight[i] = uiHeight ? uiHeight : 1;

            // Size of mipmap level is width rounded up to 4 times height
            // rounded up to 4 divided by 16 pixels per block times bits per 
            // block
            auiOffsetInBytes[i + 1] = auiOffsetInBytes[i] + 
                (((((auiWidth[i] + 3) & ~0x3) 
                * ((auiHeight[i] + 3) & ~0x3)) >> 4) * uiSizeInBytes);

            uiWidth >>= 1;
            uiHeight >>= 1;
        }
    }

    AllocateData(m_uiMipmapLevels, m_uiFaces,
        auiOffsetInBytes[m_uiMipmapLevels]);

    unsigned int uiDestSize = m_uiMipmapLevels << 2;
    NiMemcpy(m_puiWidth, &auiWidth, uiDestSize);
    NiMemcpy(m_puiHeight, &auiHeight, uiDestSize);

    uiDestSize = (m_uiMipmapLevels + 1) << 2;
    NiMemcpy(m_puiOffsetInBytes, &auiOffsetInBytes, uiDestSize);

    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070EE40 XB1.2.1 0x82602400 PC1.2 0x008DA4A0 PC1.1 0x00709460 PC1.0 0x00709640 XB1.0 ?.
void NiPixelData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPixelData::ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("Width", GetWidth()));
    pkStrings->Add(NiGetViewerString("Height", GetHeight()));
    pkStrings->Add(NiGetViewerString("m_uiMipmapLevels", m_uiMipmapLevels));
    pkStrings->Add(NiGetViewerString("m_uiFaces", m_uiFaces));
    pkStrings->Add(NiGetViewerString("TotalSizeInBytes", 
        GetTotalSizeInBytes()));
    pkStrings->Add(NiGetViewerString("FaceSizeInBytes", 
        GetFaceSizeInBytes()));
}

// FUNCTION PC1.2.1 0x0070EAD0 XB1.2.1 0x82601FB8 PC1.2 0x008DA130 PC1.1 0x00709100 PC1.0 0x007092E0 XB1.0 ?.

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070E7B0 XB1.2.1 0x82601EC0 PC1.2 0x008D9E10 PC1.1 0x00708E80 PC1.0 0x00709060 XB1.0 ?.
NiPixelData::~NiPixelData()
{
    m_spPalette = 0;
    FreeData();
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070E340 XB1.2.1 0x82601A08 PC1.2 0x008D99A0 PC1.1 0x007089D0 PC1.0 0x00708BB0 XB1.0 ?.
NiPixelData::NiPixelData()
{
    m_pucPixels = 0;
    m_puiWidth = 0;
    m_puiHeight = 0;
    m_puiOffsetInBytes = 0;
    m_uiMipmapLevels = 0;
    m_uiFaces = 0;
    m_uiPixelStride = 0;
    m_uiRevID = 1;
}

// Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0070E3D0 XB1.2.1 0x82601A88 PC1.2 0x008D9A30 PC1.1 0x00708A50 PC1.0 0x00708C30 XB1.0 ?.
NiPixelData::NiPixelData(const NiPixelData& kSrc) : NiObject()
{
    m_kPixelFormat = kSrc.m_kPixelFormat;

    if (kSrc.m_spPalette)
        m_spPalette = new NiPalette(*kSrc.m_spPalette);

    m_uiMipmapLevels = kSrc.m_uiMipmapLevels;
    m_uiFaces = kSrc.m_uiFaces;
    m_uiPixelStride = kSrc.m_uiPixelStride;

    unsigned int auiWidth[16], auiHeight[16], auiOffsetInBytes[16];

    for (unsigned int i = 0; i < m_uiMipmapLevels; i++)
    {
        auiWidth[i] = kSrc.m_puiWidth[i];
        auiHeight[i] = kSrc.m_puiHeight[i];
        auiOffsetInBytes[i] = kSrc.m_puiOffsetInBytes[i];
    }

    unsigned int uiSizeInBytes = kSrc.m_puiOffsetInBytes[m_uiMipmapLevels];

    auiOffsetInBytes[m_uiMipmapLevels] = uiSizeInBytes;

    AllocateData(m_uiMipmapLevels, m_uiFaces, uiSizeInBytes);

    unsigned int uiDestSize = m_uiMipmapLevels << 2;
    NiMemcpy(m_puiWidth, &auiWidth, uiDestSize);
    NiMemcpy(m_puiHeight, &auiHeight, uiDestSize);
    
    uiDestSize = (m_uiMipmapLevels + 1) << 2;
    NiMemcpy(m_puiOffsetInBytes, &auiOffsetInBytes, uiDestSize);

    NiMemcpy(m_pucPixels, kSrc.m_pucPixels, uiSizeInBytes);

    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070E2F0 XB1.2.1 ? PC1.2 0x008D9950 PC1.1 0x00708980 PC1.0 0x00708B60 XB1.0 ?.
unsigned int NiPixelData::ComputeMipmapLevels(unsigned int uiWidth, unsigned int uiHeight)
{
    // Returns 0 if the size is not a valid image (zeros)

    if (!uiWidth || !uiHeight)
        return 0;

    // Can have a mipmap with non-power-of-two dimensions if it is supplied
    // with the texture.  (Mipmaps for non-power-of-two dimensions will not be
    // generated automatically.)
    unsigned int uiWidthMipmapLevels = 1;
    while (uiWidth >> 1)
    {
        uiWidth >>= 1;
        uiWidthMipmapLevels++;
    }
    unsigned int uiHeightMipmapLevels = 1;
    while (uiHeight >> 1)
    {
        uiHeight >>= 1;
        uiHeightMipmapLevels++;
    }

    return (uiHeightMipmapLevels < uiWidthMipmapLevels) ? 
        uiWidthMipmapLevels : uiHeightMipmapLevels;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070E870 XB1.2.1 0x82601F70 PC1.2 0x008D9ED0 PC1.1 0x00708F30 PC1.0 0x00709110 XB1.0 ?.
NiObject* NiPixelData::CreateObject()
{
    return new NiPixelData;
}
