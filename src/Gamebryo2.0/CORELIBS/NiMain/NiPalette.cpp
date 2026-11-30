// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPalette.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <string.h>

// INIT PC1.2.1 0x00A0A3C0 XB1.2.1 ? PC1.2 0x00A06540 PC1.1 0x009E49D0 PC1.0 0x009D33A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40008 XB1.2.1 0x82A85888 PC1.2 0x00BA4F88 PC1.1 0x00B65888 PC1.0 0x00B4BC08 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPalette, NiObject);

// GLOBAL PC1.2.1 0x00B40000 XB1.2.1 ? PC1.2 0x00BA4F80 PC1.1 0x00B65880 PC1.0 0x00B4BC00 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiPalette* NiPalette::ms_pkHead = 0;
// GLOBAL PC1.2.1 0x00B40004 XB1.2.1 ? PC1.2 0x00BA4F84 PC1.1 0x00B65884 PC1.0 0x00B4BC04 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiPalette* NiPalette::ms_pkTail = 0;
// INIT PC1.2.1 0x00A0A3E0 XB1.2.1 ? PC1.2 0x00A06560 PC1.1 0x009E49F0 PC1.0 0x009D33C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40080 XB1.2.1 ? PC1.2 0x00BA5000 PC1.1 0x00B65900 PC1.0 0x00B4BC80 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiCriticalSection NiPalette::ms_kPaletteListCriticalSection;

#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.2 change: the empty out-of-line constructor was removed.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
NiPalette::PaletteEntry::PaletteEntry()
{
}
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8262B500 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPalette::NiPalette()
{
    m_bAlpha = false;
    m_uiEntries = 0;
    m_pkPalette = 0;
    m_uiRevID = 1;
    m_pkRendererData = 0;

    AddPaletteToList();
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00732690 XB1.2.1 0x8262B718 PC1.2 0x009022F0 PC1.1 0x007A0DB0 PC1.0 0x007A0F60 XB1.0 ?.
NiPalette::NiPalette(const NiPalette& kPal) : NiObject()
{
    m_bAlpha = kPal.m_bAlpha;
    m_uiEntries = kPal.m_uiEntries;

    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;

    m_pkPalette = new PaletteEntry[GetNumEntries()];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    NiMemcpy(m_pkPalette, GetNumEntries() * sizeof(PaletteEntry),
        kPal.m_pkPalette, kPal.m_uiEntries * sizeof(PaletteEntry));
#else
    memcpy(m_pkPalette, kPal.m_pkPalette, kPal.m_uiEntries *
        sizeof(PaletteEntry));
#endif

    m_pkRendererData = 0;
    CreateRendererData();

    AddPaletteToList();
}

// Args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00732750 XB1.2.1 0x8262B7E0 PC1.2 0x009023B0 PC1.1 0x007A0E70 PC1.0 0x007A1020 XB1.0 ?.
NiPalette::NiPalette(bool bHasAlpha, UInt32 uiEntries, const PaletteEntry* pkEntries)
{
    // RevID's of 0 are reserved for use in the renderers, so we must 
    // initialize the RevID to 1
    m_uiRevID = 1;

    m_bAlpha = bHasAlpha;
    m_uiEntries = uiEntries;

    m_pkPalette = new PaletteEntry[m_uiEntries];
    // Copy the given palette entries into the object.
    unsigned int uiDestSize = m_uiEntries * sizeof(PaletteEntry);
    NiMemcpy(m_pkPalette, pkEntries, uiDestSize);
    
    m_pkRendererData = 0;
    CreateRendererData();

    AddPaletteToList();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPalette::CreateRendererData()
{
    NiRenderer* renderer = NiRenderer::GetRenderer();
    if (renderer)
        renderer->CreatePaletteRendererData(this);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732810 XB1.2.1 0x8262B890 PC1.2 0x00902470 PC1.1 0x007A0F20 PC1.0 0x007A10D0 XB1.0 ?.
void NiPalette::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    NiBool bAlpha;
    NiStreamLoadBinary(kStream, bAlpha);
    m_bAlpha = (bAlpha != 0);

    // for future expansion - the number of palette entries
    unsigned int uiEntries;
    NiStreamLoadBinary(kStream, uiEntries);
    assert(uiEntries == 256 || uiEntries == 16);

    if (uiEntries != m_uiEntries)
    {
        delete [] m_pkPalette;
        m_uiEntries = uiEntries;
        m_pkPalette = new PaletteEntry[m_uiEntries];
    }

    NiStreamLoadBinary(kStream, (unsigned char*)m_pkPalette,
        m_uiEntries * sizeof(PaletteEntry));
 
    // Create renderer data only after palette data has been loaded
    CreateRendererData();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiPalette::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007328F0 XB1.2.1 0x8262B9A0 PC1.2 0x00902550 PC1.1 0x007A1050 PC1.0 0x007A1200 XB1.0 ?.
void NiPalette::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, (NiBool) m_bAlpha);

    NiStreamSaveBinary(kStream, m_uiEntries);
 
    NiStreamSaveBinary(kStream, (unsigned char*)m_pkPalette,
        m_uiEntries * sizeof(PaletteEntry));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007325A0 XB1.2.1 0x8262B2B0 PC1.2 0x00902200 PC1.1 0x007A0D40 PC1.0 0x007A0EF0 XB1.0 ?.
bool NiPalette::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiPalette* pkPalette = (NiPalette*)pkObject;

    if (m_bAlpha != pkPalette->m_bAlpha)
        return false;

    if (m_uiEntries != pkPalette->m_uiEntries)
        return false;

    if (memcmp(m_pkPalette, pkPalette->m_pkPalette, 
        m_uiEntries * sizeof(PaletteEntry) != 0))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00732980 XB1.2.1 0x8262BA48 PC1.2 0x009025E0 PC1.1 0x007A10E0 PC1.0 0x007A1290 XB1.0 ?.
void NiPalette::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPalette::ms_RTTI.GetName()));
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732370 XB1.2.1 0x8262B430 PC1.2 0x00901FD0 PC1.1 0x007A0AD0 PC1.0 0x007A0C80 XB1.0 ?.
void NiPalette::RemovePaletteFromList()
{
    ms_kPaletteListCriticalSection.Lock();

    if (ms_pkHead == this)
        ms_pkHead = m_pkNext;

    if (ms_pkTail == this)
        ms_pkTail = m_pkPrev;

    if (m_pkPrev)
        m_pkPrev->m_pkNext = m_pkNext;

    if (m_pkNext)
        m_pkNext->m_pkPrev = m_pkPrev;

    ms_kPaletteListCriticalSection.Unlock();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00732480 XB1.2.1 0x8262B570 PC1.2 0x009020E0 PC1.1 0x007A0BE0 PC1.0 0x007A0D90 XB1.0 ?.
NiPalette& NiPalette::operator=(const NiPalette& palette)
{
    if (this != &palette)
    {
        // DO NOT copy the renderer-specific data
        if (m_pkRendererData)
        {
            delete m_pkRendererData;
            m_pkRendererData = 0;
        }

        m_bAlpha = palette.m_bAlpha;
        m_uiRevID = 1;
        if (m_uiEntries != palette.m_uiEntries)
        {
            delete[] m_pkPalette;
            m_uiEntries = palette.m_uiEntries;
            m_pkPalette = new PaletteEntry[m_uiEntries];
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        NiMemcpy(m_pkPalette, m_uiEntries * sizeof(PaletteEntry), palette.m_pkPalette,
            palette.m_uiEntries * sizeof(PaletteEntry));
#else // 1.2 change: the destination-size check before the copy is gone.
        memcpy(m_pkPalette, palette.m_pkPalette,
            palette.m_uiEntries * sizeof(PaletteEntry));
#endif
    }
    return *this;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiPalette::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x00732670 XB1.2.1 0x8262B688 PC1.2 0x009022D0 PC1.1 0x007A0D90 PC1.0 0x007A0F40 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732510 XB1.2.1 0x8262B640 PC1.2 0x00902170 PC1.1 0x007A0CC0 PC1.0 0x007A0E70 XB1.0 ?.
NiObject* NiPalette::CreateObject()
{
    return new NiPalette;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00A26B50 XB1.2.1 ? PC1.2 0x00A27490 PC1.1 0x009FA990 PC1.0 0x009E9320 XB1.0 ?.

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732400 XB1.2.1 ? PC1.2 0x00902060 PC1.1 0x007A0B70 PC1.0 0x007A0D20 XB1.0 ?.
NiPalette::~NiPalette()
{
    delete[] m_pkPalette;

    delete m_pkRendererData;

    RemovePaletteFromList();
}
