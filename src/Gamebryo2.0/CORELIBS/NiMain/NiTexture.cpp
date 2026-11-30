// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTexture.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
// The rendered texture classes are novtable so their destructor bodies match, but the
// scalar deleting destructors below are only emitted with a vtable: strip it in this unit.
#define novtable

// INIT PC1.2.1 0x00A099B0 XB1.2.1 ? PC1.2 0x00A059C0 PC1.1 0x009DB7A0 PC1.0 0x009CA150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F70C XB1.2.1 0x82A84E0C PC1.2 0x00BA460C PC1.1 0x00B01A34 PC1.0 0x00AE7DB4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTexture, NiObjectNET);

// GLOBAL PC1.2.1 0x00B3F708 XB1.2.1 ? PC1.2 0x00BA4608 PC1.1 0x00B01A08 PC1.0 0x00AE7D88 XB1.0 ?. Name src: OR PDB
bool NiTexture::ms_bMipmapByDefault;

// GLOBAL PC1.2.1 0x00B3F709 XB1.2.1 ? PC1.2 0x00BA4609 PC1.1 0x00B01A09 PC1.0 0x00AE7D89 XB1.0 ?. Name src: OR PDB
bool NiTexture::bLoadDirectToRenderer;

namespace
{
// Type location src: inferred.
struct RendererDataEmit : public NiTexture::RendererData
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RendererDataEmit() : NiTexture::RendererData(0) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 GetWidth() const { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 GetHeight() const { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual const NiPixelFormat* GetPixelFormat() const { return 0; }
};
}

// FUNCTION PC1.2.1 0x00774350 XB1.2.1 ? PC1.2 F0x004121D0 PC1.1 0x006D9140 PC1.0 0x006D9190 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B3F704 XB1.2.1 ? PC1.2 0x00BA4604 PC1.1 0x00B01A04 PC1.0 0x00AE7D84 XB1.0 ?. Name src: OR PDB
NiTexture* NiTexture::ms_pkTail;

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00701430 XB1.2.1 0x825F0790 PC1.2 0x008CCC80 PC1.1 0x006F2CE0 PC1.0 0x006F2EC0 XB1.0 ?.
void NiTexture::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObjectNET::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTexture::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D7DF0 XB1.2.1 ? PC1.2 F0x008CC360 PC1.1 F0x00777E50 PC1.0 F0x007780E0 XB1.0 ?.
void NiTexture::LinkObject(NiStream& kStream)
{
    NiObjectNET::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00700A70 XB1.2.1 ? PC1.2 F0x00974480 PC1.1 F0x00777E60 PC1.0 F0x007780F0 XB1.0 ?.
bool NiTexture::RegisterStreamables(NiStream& kStream)
{
    return NiObjectNET::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00700A80 XB1.2.1 ? PC1.2 F0x008CC370 PC1.1 F0x00777E70 PC1.0 F0x00778100 XB1.0 ?.
void NiTexture::SaveBinary(NiStream& kStream)
{
    NiObjectNET::SaveBinary(kStream);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0072AAE0 XB1.2.1 0x82621238 PC1.2 0x008F64B0 PC1.1 0x0074BE80 PC1.0 0x0074BF20 XB1.0 ?.

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00780DE0 XB1.2.1 ? PC1.2 F0x008F64A0 PC1.1 F0x0061B940 PC1.0 F0x0061BBC0 XB1.0 ?.
Ni2DBuffer* NiRenderedTexture::GetBuffer() const
{
    return m_spBuffer;
}

// FUNCTION PC1.2.1 0x007023A0 XB1.2.1 0x825D62F8 PC1.2 0x008BA360 PC1.1 0x006DE4D0 PC1.0 0x006DE510 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700FC0 XB1.2.1 ? PC1.2 F0x00974470 PC1.1 F0x00777E40 PC1.0 F0x007780D0 XB1.0 ?.
void NiTexture::LoadBinary(NiStream& kStream)
{
    NiObjectNET::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D7E00 XB1.2.1 ? PC1.2 F0x008CC380 PC1.1 F0x00777E80 PC1.0 F0x00778110 XB1.0 ?.
bool NiTexture::IsEqual(NiObject* pkObject)
{
    return NiObjectNET::IsEqual(pkObject);
}

// GLOBAL PC1.2.1 0x00B256A0 XB1.2.1 ? PC1.2 0x00B2C310 PC1.1 0x00AE4D70 PC1.0 0x00ACF760 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiTexture::RendererData::TEXTUREFAILUREFUNC NiTexture::RendererData::ms_pfnTextureFailureCallback = DefaultTextureFailureCallback;

// INIT PC1.2.1 0x00A099F0 XB1.2.1 ? PC1.2 0x00A05A00 PC1.1 0x009DB7E0 PC1.0 0x009CA190 XB1.0 ?.
// DEST PC1.2.1 0x00A26960 XB1.2.1 ? PC1.2 0x00A271E0 PC1.1 0x009FA510 PC1.0 0x009E8EA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F800 XB1.2.1 ? PC1.2 0x00BA4700 PC1.1 0x00B01A0C PC1.0 0x00AE7D8C XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiPointer<NiPixelData> NiTexture::RendererData::ms_aspReplacementData[10];

// INIT PC1.2.1 0x00A09A20 XB1.2.1 ? PC1.2 0x00A05A30 PC1.1 0x009DB810 PC1.0 0x009CA1C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F718 XB1.2.1 ? PC1.2 0x00BA4618 PC1.1 0x00B01A40 PC1.0 0x00AE7DC0 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiPixelFormat NiTexture::RendererData::ms_kReplacementFormat;

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00700FD0 XB1.2.1 0x825EFDC0 PC1.2 0x008CC820 PC1.1 0x006F2830 PC1.0 0x006F2A10 XB1.0 ?.
void NiTexture::RendererData::ShutdownReplacementData()
{
    for (unsigned int ui = 0; ui < 10; ui++)
        ms_aspReplacementData[ui] = 0;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007013A0 XB1.2.1 ? PC1.2 0x008CCBF0 PC1.1 0x006F2C50 PC1.0 0x006F2E30 XB1.0 ?.
void NiTexture::RendererData::SetTextureReplacementFormat(const NiPixelFormat& kFormat)
{
    ms_kReplacementFormat = kFormat;

    // Clear any existing data objects
    for (unsigned int ui = 0; 
        ui < NiTexture::RendererData::CREATEFAIL_COUNT; ui++)
    {
        ms_aspReplacementData[ui] = 0;
    }
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00701400 XB1.2.1 ? PC1.2 0x008CCC50 PC1.1 0x006F2CB0 PC1.0 0x006F2E90 XB1.0 ?.
NiPixelData* NiTexture::RendererData::GetReplacementData(NiTexture* pkTexture, CreationFailure eFailure, bool bReport)
{
#if defined(_DEBUG)
    if (bReport)
        ReportDataCreationError(eFailure);
#endif

    if ((eFailure & 0x80000000) == 0)
        return 0;
    if (ms_pfnTextureFailureCallback == 0)
        ms_pfnTextureFailureCallback = DefaultTextureFailureCallback;
    return (*ms_pfnTextureFailureCallback)(pkTexture, eFailure);
}

// Name src: OR PDB. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00700C50 XB1.2.1 ? PC1.2 0x008CC4B0 PC1.1 0x006F2550 PC1.0 0x006F2730 XB1.0 ?.
void NiTexture::RendererData::_SDMInit()
{
    ms_kReplacementFormat = NiPixelFormat::RGBA32;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00701020 XB1.2.1 0x825F01F8 PC1.2 0x008CC870 PC1.1 0x006F2880 PC1.0 0x006F2A60 XB1.0 ?.
NiPixelData* NiTexture::RendererData::DefaultTextureFailureCallback(NiTexture* pkTexture, CreationFailure eFailure)
{
    unsigned int uiIndex = (eFailure & 0x7fffffff);
    if (uiIndex >= CREATEFAIL_COUNT)
        return 0;

    unsigned int uiNumFaces = 1;
    if (ms_aspReplacementData[uiIndex] == 0)
    {
        NiColorA kTopLeft, kBottomLeft;

        switch (eFailure)
        {
        case NO2DMATCH:
            // COMP_BLUE & yellow
            kTopLeft = NiColorA(0.0f, 0.0f, 1.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
            break;
        case NOCUBEMAPMATCH:
            // COMP_GREEN & COMP_RED
            kTopLeft = NiColorA(0.0f, 1.0f, 0.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 0.0f, 0.0f, 1.0f);
            uiNumFaces = 6;
            break;
        case NOCONVERTER:
            // Cyan & yellow
            kTopLeft = NiColorA(0.0f, 1.0f, 1.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
            break;
        case FAILEDCONVERT:
            // COMP_RED & yellow
            kTopLeft = NiColorA(1.0f, 0.0f, 0.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
            break;
        case BADDIMENSIONS:
            // Cyan
            kTopLeft = NiColorA(0.0f, 1.0f, 1.0f, 1.0f);
            kBottomLeft = NiColorA(0.0f, 1.0f, 1.0f, 1.0f);
            break;
        case CUBEMAPFAILEDCONVERT:
            // COMP_GREEN & yellow
            kTopLeft = NiColorA(0.0f, 1.0f, 0.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
            uiNumFaces = 6;
            break;
        case CUBEMAPFILENOTFOUND:
            // COMP_GREEN & Magenta
            kTopLeft = NiColorA(0.0f, 1.0f, 0.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 0.0f, 1.0f, 1.0f);
            uiNumFaces = 6;
            break;
        case CUBEMAPBADDIMENSIONS:
            // COMP_GREEN & Cyan
            kTopLeft = NiColorA(0.0f, 1.0f, 0.0f, 1.0f);
            kBottomLeft = NiColorA(0.0f, 1.0f, 1.0f, 1.0f);
            uiNumFaces = 6;
            break;
        case FILENOTFOUND:
        case GENERIC:
        default:
            // Magenta
            kTopLeft = NiColorA(1.0f, 0.0f, 1.0f, 1.0f);
            kBottomLeft = NiColorA(1.0f, 0.0f, 1.0f, 1.0f);
            break;
        }
            
        ms_aspReplacementData[uiIndex] = MakeDataFromColors(kTopLeft, 
            kBottomLeft, ms_kReplacementFormat, uiNumFaces);
    }

    return ms_aspReplacementData[uiIndex];
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiNew -> new; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00700C70 XB1.2.1 0x825EFEE8 PC1.2 0x008CC4D0 PC1.1 0x006F2570 PC1.0 0x006F2750 XB1.0 ?.
NiPixelData* NiTexture::RendererData::MakeDataFromColors(const NiColorA& kTopLeftColor, const NiColorA& kBottomLeftColor, const NiPixelFormat& kDesc, unsigned int uiNumFaces)
{
    assert(kDesc.GetFormat() == NiPixelFormat::FORMAT_RGBA || 
        kDesc.GetFormat() == NiPixelFormat::FORMAT_RGB);

    enum
    {
        ERR_WIDTH = 32,
        ERR_HEIGHT = 32
    };

    NiPixelData* pkData = new NiPixelData(ERR_WIDTH, ERR_HEIGHT,
        kDesc, 1, uiNumFaces);
    assert(pkData);

    unsigned int auiColors[2];
    auiColors[0] = (((int)(255.0f * kTopLeftColor.r) << 
        kDesc.GetShift(NiPixelFormat::COMP_RED)) & 
        kDesc.GetMask(NiPixelFormat::COMP_RED));
    auiColors[0] |= (((int)(255.0f * kTopLeftColor.g) << 
        kDesc.GetShift(NiPixelFormat::COMP_GREEN)) & 
        kDesc.GetMask(NiPixelFormat::COMP_GREEN));
    auiColors[0] |= (((int)(255.0f * kTopLeftColor.b) << 
        kDesc.GetShift(NiPixelFormat::COMP_BLUE)) & 
        kDesc.GetMask(NiPixelFormat::COMP_BLUE));
    auiColors[0] |= (((int)(255.0f * kTopLeftColor.a) << 
        kDesc.GetShift(NiPixelFormat::COMP_ALPHA)) & 
        kDesc.GetMask(NiPixelFormat::COMP_ALPHA));

    auiColors[1] = (((int)(255.0f * kBottomLeftColor.r) << 
        kDesc.GetShift(NiPixelFormat::COMP_RED)) & 
        kDesc.GetMask(NiPixelFormat::COMP_RED));
    auiColors[1] |= (((int)(255.0f * kBottomLeftColor.g) << 
        kDesc.GetShift(NiPixelFormat::COMP_GREEN)) & 
        kDesc.GetMask(NiPixelFormat::COMP_GREEN));
    auiColors[1] |= (((int)(255.0f * kBottomLeftColor.b) << 
        kDesc.GetShift(NiPixelFormat::COMP_BLUE)) & 
        kDesc.GetMask(NiPixelFormat::COMP_BLUE));
    auiColors[1] |= (((int)(255.0f * kBottomLeftColor.a) << 
        kDesc.GetShift(NiPixelFormat::COMP_ALPHA)) & 
        kDesc.GetMask(NiPixelFormat::COMP_ALPHA));

    for (unsigned int uiFace = 0; uiFace < uiNumFaces; uiFace++)
    {
        unsigned char* pucPixels = pkData->GetPixels(0, uiFace);

        unsigned char ucBytesPP = kDesc.GetBitsPerPixel() / 8;

        for (unsigned int i = 0; i < ERR_HEIGHT; i++)
        {
            unsigned int uiQuadrantI = i / (ERR_HEIGHT / 2);

            for (unsigned int j = 0; j < ERR_WIDTH; j++)
            {
                unsigned int uiQuadrantJ = j / (ERR_WIDTH / 2);

                unsigned int uiColor = (uiQuadrantI == uiQuadrantJ ? 0 : 1);

                NiMemcpy(pucPixels, auiColors + uiColor, ucBytesPP);
                
                pucPixels += ucBytesPP;
            }
        }
    }

    return pkData;
}

// Intrusive list of every live texture, guarded by a global lock.
// INIT PC1.2.1 0x00A099D0 XB1.2.1 ? PC1.2 0x00A059E0 PC1.1 0x009DB7C0 PC1.0 0x009CA170 XB1.0 ?.
// DEST PC1.2.1 0x00A26950 XB1.2.1 ? PC1.2 0x00A271D0 PC1.1 0x009FA500 PC1.0 0x009E8E90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F780 XB1.2.1 ? PC1.2 0x00BA4680 PC1.1 0x00B01B00 PC1.0 0x00AE7E80 XB1.0 ?. Name src: OR PDB
NiCriticalSection NiTexture::ms_kTextureListCriticalSection;

// GLOBAL PC1.2.1 0x00B3F700 XB1.2.1 0x82A84E00 PC1.2 0x00BA4600 PC1.1 0x00B01A00 PC1.0 0x00AE7D80 XB1.0 ?. Name src: OR PDB
NiTexture* NiTexture::ms_pkHead;

// Links a texture at the tail of the global list.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00701B00 XB1.2.1 0x825D6158 PC1.2 0x008BA220 PC1.1 0x006DE360 PC1.0 0x006DE3A0 XB1.0 ?.
void NiTexture::AddTextureToList()
{
    ms_kTextureListCriticalSection.Lock();
    if (!NiTexture::ms_pkHead)
        NiTexture::ms_pkHead = this;
    if (NiTexture::ms_pkTail)
    {
        NiTexture::ms_pkTail->m_pkNext = this;
        m_pkPrev = NiTexture::ms_pkTail;
    }
    else
    {
        m_pkPrev = 0;
    }
    NiTexture::ms_pkTail = this;
    m_pkNext = 0;
    ms_kTextureListCriticalSection.Unlock();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00701B80 XB1.2.1 ? PC1.2 0x008BA2A0 PC1.1 0x006DE3F0 PC1.0 0x006DE430 XB1.0 ?.
void NiTexture::RemoveTextureFromList()
{
    NiTexture* texture = this;
    ms_kTextureListCriticalSection.Lock();
    if (NiTexture::ms_pkHead == texture)
        NiTexture::ms_pkHead = texture->m_pkNext;
    if (NiTexture::ms_pkTail == texture)
        NiTexture::ms_pkTail = texture->m_pkPrev;
    if (texture->m_pkPrev)
        texture->m_pkPrev->m_pkNext = texture->m_pkNext;
    if (texture->m_pkNext)
        texture->m_pkNext->m_pkPrev = texture->m_pkPrev;
    ms_kTextureListCriticalSection.Unlock();
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline Ni2DBuffer* NiRenderedCubeMap::GetFaceBuffer(FaceID eFace)
{
    assert(eFace < FACE_NUM);
    return m_aspFaceBuffers[eFace];
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiRenderedCubeMap::SetCurrentCubeFace(FaceID eFace)
{
    assert(eFace < FACE_NUM);
    m_eFace = eFace;
    m_spBuffer = m_aspFaceBuffers[eFace];
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexture* NiTexture::GetListTail()
{
    return ms_pkTail;
}
