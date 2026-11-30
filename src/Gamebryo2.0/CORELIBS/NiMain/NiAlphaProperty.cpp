// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "TESShared/GlobalFunc.h"
#include <string.h>

// INIT PC1.2.1 0x00A09E50 XB1.2.1 ? PC1.2 0x00A05E60 PC1.1 0x009DCF10 PC1.0 0x009CB8C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FCE8 XB1.2.1 0x82A85514 PC1.2 0x00BA4BE8 PC1.1 0x00B62A40 PC1.0 0x00B48DC0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiAlphaProperty, NiProperty);

// INIT PC1.2.1 0x00A09E70 XB1.2.1 ? PC1.2 0x00A05E80 PC1.1 0x009DCF30 PC1.0 0x009CB8E0 XB1.0 ?.
// DEST PC1.2.1 0x00A26AB0 XB1.2.1 ? PC1.2 0x00A27330 PC1.1 0x009FA840 PC1.0 0x009E91D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FCE4 XB1.2.1 ? PC1.2 0x00BA4BE4 PC1.1 0x00B62A3C PC1.0 0x00B48DBC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiAlphaProperty> NiAlphaProperty::ms_spDefault;

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00718510 XB1.2.1 0x8260CD90 PC1.2 0x008E3EF0 PC1.1 0x0072CBB0 PC1.0 0x0072CE80 XB1.0 ?.
NiObject* NiAlphaProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiAlphaProperty* pkDest = new NiAlphaProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007185B0 XB1.2.1 0x8260CE10 PC1.2 0x008E3F90 PC1.1 0x0072CC50 PC1.0 0x0072CF20 XB1.0 ?.
NiObject* NiAlphaProperty::CreateObject()
{
    return new NiAlphaProperty;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00718730 XB1.2.1 0x8260CF08 PC1.2 0x008E4110 PC1.1 0x0072CDC0 PC1.0 0x0072D090 XB1.0 ?.
void NiAlphaProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = kStream.GetLastNiPropertyFlags() & 0x3FFF;
    else
        NiStreamLoadBinary(kStream, m_uFlags);
    NiStreamLoadBinary(kStream, m_ucAlphaTestRef);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007187B0 XB1.2.1 0x8260CFB8 PC1.2 0x008E4190 PC1.1 0x0072CE40 PC1.0 0x0072D110 XB1.0 ?.
void NiAlphaProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);

    NiStreamSaveBinary(kStream, m_ucAlphaTestRef);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00718220 XB1.2.1 0x8260CA68 PC1.2 0x008E3C00 PC1.1 0x0072C8A0 PC1.0 0x0072CB70 XB1.0 ?.
bool NiAlphaProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiAlphaProperty* pkAlpha = (NiAlphaProperty*) pkObject;

    if (GetAlphaBlending() != pkAlpha->GetAlphaBlending() ||
        GetSrcBlendMode() != pkAlpha->GetSrcBlendMode() ||
        GetDestBlendMode() != pkAlpha->GetDestBlendMode() || 
        GetAlphaTesting() != pkAlpha->GetAlphaTesting() ||
        GetTestMode() != pkAlpha->GetTestMode() ||
        GetTestRef() != pkAlpha->GetTestRef() ||
		GetNoSorter() != pkAlpha->GetNoSorter())
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00718810 XB1.2.1 0x8260D040 PC1.2 0x008E41F0 PC1.1 0x0072CEA0 PC1.0 0x0072D170 XB1.0 ?.
void NiAlphaProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiAlphaProperty::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bAlpha",  GetAlphaBlending()));
    pkStrings->Add(GetViewerString("m_eSrcBlend", GetSrcBlendMode()));
    pkStrings->Add(GetViewerString("m_eDestBlend", GetDestBlendMode()));
    pkStrings->Add(NiGetViewerString("m_bAlphaTest", GetAlphaTesting()));
    pkStrings->Add(GetViewerString("m_eTestMode", GetTestMode()));
    pkStrings->Add(NiGetViewerString("m_ucTestRef", GetTestRef()));
    pkStrings->Add(NiGetViewerString("m_bNoSorter", GetNoSorter()));
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007182A0 XB1.2.1 0x8260CB60 PC1.2 0x008E3C80 PC1.1 0x0072C940 PC1.0 0x0072CC10 XB1.0 ?.
char* NiAlphaProperty::GetViewerString(const char* pcPrefix, AlphaFunction eFunc)
{
    UInt32 uiLen = static_cast<UInt32>(strlen(pcPrefix)) + 22;
    char* pcString = new char[uiLen];
    switch (eFunc)
    {
    case ALPHA_ONE: NiSprintf(pcString, uiLen, "%s = ALPHA_ONE", pcPrefix); break;
    case ALPHA_ZERO: NiSprintf(pcString, uiLen, "%s = ALPHA_ZERO", pcPrefix); break;
    case ALPHA_SRCCOLOR: NiSprintf(pcString, uiLen, "%s = ALPHA_SRCCOLOR", pcPrefix); break;
    case ALPHA_INVSRCCOLOR: NiSprintf(pcString, uiLen, "%s = ALPHA_INVSRCCOLOR", pcPrefix); break;
    case ALPHA_DESTCOLOR: NiSprintf(pcString, uiLen, "%s = ALPHA_DESTCOLOR", pcPrefix); break;
    case ALPHA_INVDESTCOLOR: NiSprintf(pcString, uiLen, "%s = ALPHA_INVDESTCOLOR", pcPrefix); break;
    case ALPHA_SRCALPHA: NiSprintf(pcString, uiLen, "%s = ALPHA_SRCALPHA", pcPrefix); break;
    case ALPHA_INVSRCALPHA: NiSprintf(pcString, uiLen, "%s = ALPHA_INVSRCALPHA", pcPrefix); break;
    case ALPHA_DESTALPHA: NiSprintf(pcString, uiLen, "%s = ALPHA_DESTALPHA", pcPrefix); break;
    case ALPHA_INVDESTALPHA: NiSprintf(pcString, uiLen, "%s = ALPHA_INVDESTALPHA", pcPrefix); break;
    case ALPHA_SRCALPHASAT: NiSprintf(pcString, uiLen, "%s = ALPHA_SRCALPHASAT", pcPrefix); break;
    }

    return pcString;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00718400 XB1.2.1 0x8260CC90 PC1.2 0x008E3DE0 PC1.1 0x0072CAA0 PC1.0 0x0072CD70 XB1.0 ?.
char* NiAlphaProperty::GetViewerString(const char* pcPrefix, TestFunction eFunc)
{
    UInt32 uiLen = static_cast<UInt32>(strlen(pcPrefix)) + 22;
    char* pcString = new char[uiLen];
    switch (eFunc)
    {
    case TEST_ALWAYS: NiSprintf(pcString, uiLen, "%s = TEST_ALWAYS", pcPrefix); break;
    case TEST_LESS: NiSprintf(pcString, uiLen, "%s = TEST_LESS", pcPrefix); break;
    case TEST_EQUAL: NiSprintf(pcString, uiLen, "%s = TEST_EQUAL", pcPrefix); break;
    case TEST_LESSEQUAL: NiSprintf(pcString, uiLen, "%s = TEST_LESSEQUAL", pcPrefix); break;
    case TEST_GREATER: NiSprintf(pcString, uiLen, "%s = TEST_GREATER", pcPrefix); break;
    case TEST_NOTEQUAL: NiSprintf(pcString, uiLen, "%s = TEST_NOTEQUAL", pcPrefix); break;
    case TEST_GREATEREQUAL: NiSprintf(pcString, uiLen, "%s = TEST_GREATEREQUAL", pcPrefix); break;
    case TEST_NEVER: NiSprintf(pcString, uiLen, "%s = TEST_NEVER", pcPrefix); break;
    }

    return pcString;
}

// Gamebryo 2.0 SetAt: an existing item is cleared and set again.
template <>
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047DAD0 XB1.2.1 0x821ACFD0 PC1.2 0x0047D900 PC1.1 0x004782F0 PC1.0 0x004783F0 XB1.0 ?.
inline void NiTMapBase<DFALL<VertexDist>, unsigned int, VertexDist>::SetAt(unsigned int key, VertexDist value)
{
    const UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<unsigned int, VertexDist>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            ClearValue(pkItem);
            SetValue(pkItem, key, value);
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = NewItem();
    SetValue(pkItem, key, value);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_uiCount;
}

// FUNCTION PC1.2.1 0x0047F8D0 XB1.2.1 0x821ACF50 PC1.2 0x0047F6F0 PC1.1 0x0047A330 PC1.0 0x0047A480 XB1.0 ?.
template class NiTMapBase<DFALL<VertexDist>,unsigned int,VertexDist>;

// FUNCTION PC1.2.1 0x0047F8F0 XB1.2.1 0x821AD128 PC1.2 0x0047F710 PC1.1 0x0047A3D0 PC1.0 0x0047A520 XB1.0 ?.
template class NiTMapBase<DFALL<VertexDist >, unsigned int, VertexDist >;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
void NiAlphaProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
bool NiAlphaProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00718630 XB1.2.1 0x8260CE88 PC1.2 0x008E4010 PC1.1 0x0072CCD0 PC1.0 0x0072CFA0 XB1.0 ?.
void NiAlphaProperty::_SDMInit()
{
    ms_spDefault = new NiAlphaProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007186F0 XB1.2.1 ? PC1.2 0x008E40D0 PC1.1 0x0072CD80 PC1.0 0x0072D050 XB1.0 ?.
void NiAlphaProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0047DB90 XB1.2.1 ? PC1.2 0x0047D9C0 PC1.1 0x004783A0 PC1.0 0x004784A0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0047DBF0 XB1.2.1 ? PC1.2 0x0047DA20 PC1.1 0x00478400 PC1.0 0x00478500 XB1.0 ?.
