// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// INIT PC1.2.1 0x00A09B00 XB1.2.1 ? PC1.2 0x00A05B10 PC1.1 0x009DB930 PC1.0 0x009CA2E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F978 XB1.2.1 0x82A85088 PC1.2 0x00BA4878 PC1.1 0x00B61F24 PC1.0 0x00B482A0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiVertexColorProperty, NiProperty);

// INIT PC1.2.1 0x00A09B20 XB1.2.1 ? PC1.2 0x00A05B30 PC1.1 0x009DB950 PC1.0 0x009CA300 XB1.0 ?.
// DEST PC1.2.1 0x00A269B0 XB1.2.1 ? PC1.2 0x00A27230 PC1.1 0x009FA570 PC1.0 0x009E8F00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F980 XB1.2.1 ? PC1.2 0x00BA4880 PC1.1 0x00B61F2C PC1.0 0x00B482A8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiVertexColorProperty> NiVertexColorProperty::ms_spDefault;

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007064A0 XB1.2.1 0x825F3F00 PC1.2 0x008D1B40 PC1.1 0x006FBFA0 PC1.0 0x006FC190 XB1.0 ?.
NiObject* NiVertexColorProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiVertexColorProperty* pkDest = new NiVertexColorProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void SetFlagsField(UInt16& uFlags, UInt16 uVal, UInt16 uMask, UInt16 uPos)
{
    uFlags = (uFlags & ~uMask) | (uVal << uPos);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706530 XB1.2.1 0x825F3F70 PC1.2 0x008D1BD0 PC1.1 0x006FC030 PC1.0 0x006FC220 XB1.0 ?.
NiObject* NiVertexColorProperty::CreateObject()
{
    return new NiVertexColorProperty;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00706690 XB1.2.1 0x825F4058 PC1.2 0x008D1D30 PC1.1 0x006FC180 PC1.0 0x006FC370 XB1.0 ?.
void NiVertexColorProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 2))
    {
        m_uFlags = kStream.GetLastNiPropertyFlags();
        m_uFlags >>= NiProperty::MAX_POS;
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(20, 1, 0, 2))
    {
        SourceVertexMode eSource;
        NiStreamLoadEnum(kStream, eSource);
        SetSourceMode(eSource);

        LightingMode eLighting;
        NiStreamLoadEnum(kStream, eLighting);
        SetLightingMode(eLighting);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00706770 XB1.2.1 0x825F4158 PC1.2 0x008D1E10 PC1.1 0x006FC260 PC1.0 0x006FC450 XB1.0 ?.
void NiVertexColorProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);
    if (kStream.GetFileVersion() < 0x14010002)
    {
        UInt32 eSource = GetSourceMode();
        UInt32 eLighting = GetLightingMode();
        NiStreamSaveBinary(kStream, eSource);
        NiStreamSaveBinary(kStream, eLighting);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706370 XB1.2.1 0x825F3D68 PC1.2 0x008D1A10 PC1.1 0x006FBE80 PC1.0 0x006FC070 XB1.0 ?.
bool NiVertexColorProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiVertexColorProperty* pkVC = (NiVertexColorProperty*) pkObject;

    if (GetSourceMode() != pkVC->GetSourceMode() ||
        GetLightingMode() != pkVC->GetLightingMode())
    {
        return false;
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007063B0 XB1.2.1 0x825F3DE8 PC1.2 0x008D1A50 PC1.1 0x006FBEC0 PC1.0 0x006FC0B0 XB1.0 ?.
char* NiVertexColorProperty::GetViewerString(const char* pcPrefix,
    NiVertexColorProperty::SourceVertexMode eMode)
{
    UInt32 length = static_cast<UInt32>(strlen(pcPrefix)) + 26;
    char* pcString = new char[length];
    switch (eMode)
    {
    case SOURCE_IGNORE: NiSprintf(pcString, length, "%s = SOURCE_IGNORE", pcPrefix); break;
    case SOURCE_EMISSIVE: NiSprintf(pcString, length, "%s = SOURCE_EMISSIVE", pcPrefix); break;
    case SOURCE_AMB_DIFF: NiSprintf(pcString, length, "%s = SOURCE_AMB_DIFF", pcPrefix); break;
    }

    return pcString;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00706430 XB1.2.1 0x825F3E80 PC1.2 0x008D1AD0 PC1.1 0x006FBF40 PC1.0 0x006FC130 XB1.0 ?.
char* NiVertexColorProperty::GetViewerString(const char* pcPrefix,
    NiVertexColorProperty::LightingMode eMode)
{
    UInt32 length = static_cast<UInt32>(strlen(pcPrefix)) + 26;
    char* pcString = new char[length];
    switch (eMode)
    {
    case LIGHTING_E: NiSprintf(pcString, length, "%s = LIGHTING_E", pcPrefix); break;
    case LIGHTING_E_A_D:
        NiSprintf(pcString, length, "%s = LIGHTING_E_A_D", pcPrefix); break;
    }

    return pcString;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00706820 XB1.2.1 0x825F4230 PC1.2 0x008D1EC0 PC1.1 0x006FC310 PC1.0 0x006FC500 XB1.0 ?.
void NiVertexColorProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiVertexColorProperty::ms_RTTI.GetName()));

    pkStrings->Add(GetViewerString("Source Mode", GetSourceMode()));
    pkStrings->Add(GetViewerString("Lighting Mode", GetLightingMode()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007065A0 XB1.2.1 0x825F3FE0 PC1.2 0x008D1C40 PC1.1 0x006FC090 PC1.0 0x006FC280 XB1.0 ?.
void NiVertexColorProperty::_SDMInit()
{
    ms_spDefault = new NiVertexColorProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706650 XB1.2.1 ? PC1.2 0x008D1CF0 PC1.1 0x006FC140 PC1.0 0x006FC330 XB1.0 ?.
void NiVertexColorProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
void NiVertexColorProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
bool NiVertexColorProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
