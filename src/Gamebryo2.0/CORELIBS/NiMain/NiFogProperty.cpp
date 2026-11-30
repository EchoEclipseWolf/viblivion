// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiFogProperty.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiFogProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// INIT PC1.2.1 0x00A0A770 XB1.2.1 ? PC1.2 0x00A063A0 PC1.1 0x009EA8D0 PC1.0 0x009D9280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401F4 XB1.2.1 0x82A85A78 PC1.2 0x00BA4EA4 PC1.1 0x00B671CC PC1.0 0x00B4D544 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFogProperty, NiProperty);

// INIT PC1.2.1 0x00A0A790 XB1.2.1 ? PC1.2 0x00A063C0 PC1.1 0x009EA8F0 PC1.0 0x009D92A0 XB1.0 ?.
// DEST PC1.2.1 0x00A26C50 XB1.2.1 ? PC1.2 0x00A27460 PC1.1 0x009FAAF0 PC1.0 0x009E9480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401FC XB1.2.1 ? PC1.2 0x00BA4EAC PC1.1 0x00B671D4 PC1.0 0x00B4D54C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiFogProperty> NiFogProperty::ms_spDefault;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740CF0 XB1.2.1 0x8263BC10 PC1.2 0x008FEFA0 PC1.1 0x007E65A0 PC1.0 0x007E63D0 XB1.0 ?.
void NiFogProperty::CopyMembers(NiFogProperty* pkDest, NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;

    pkDest->m_fDepth = m_fDepth;
    pkDest->m_kColor = m_kColor;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740DC0 XB1.2.1 0x8263BDA8 PC1.2 0x008FF060 PC1.1 0x007E66E0 PC1.0 0x007E6510 XB1.0 ?.
NiObject* NiFogProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiFogProperty* pkDest = new NiFogProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740E90 XB1.2.1 ? PC1.2 0x008FF130 PC1.1 0x007E6780 PC1.0 0x007E65B0 XB1.0 ?.
NiObject* NiFogProperty::CreateObject()
{
    return new NiFogProperty;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007410C0 XB1.2.1 0x8263BF70 PC1.2 0x008FF360 PC1.1 0x007E6930 PC1.0 0x007E6760 XB1.0 ?.
void NiFogProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
    {
        m_uFlags = kStream.GetLastNiPropertyFlags();
        if (kStream.GetFileVersion() < 0x05000016)
        {
            bool enabled = ((m_uFlags >> 1) & 1) != 0;
            UInt32 function = (m_uFlags >> 3) & 3;
            m_uFlags = 0;
            SetFog(enabled);
            SetFogFunction((FogFunction)function);
        }
        else
            m_uFlags &= ENABLE_MASK | FUNCTION_MASK;
    }
    else
        NiStreamLoadBinary(kStream, m_uFlags);

    // read native type members
    NiStreamLoadBinary(kStream, m_fDepth);
    m_kColor.LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741180 XB1.2.1 0x8263C078 PC1.2 0x008FF420 PC1.1 0x007E6A10 PC1.0 0x007E6840 XB1.0 ?.
void NiFogProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveBinary(kStream, m_fDepth);
    m_kColor.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740F40 XB1.2.1 0x8263BE70 PC1.2 0x008FF1E0 PC1.1 0x007E67E0 PC1.0 0x007E6610 XB1.0 ?.
bool NiFogProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiFogProperty* pkFog = (NiFogProperty*) pkObject;

    if (GetFog() != pkFog->GetFog() ||
        m_fDepth != pkFog->m_fDepth ||
        GetFogFunction() != pkFog->GetFogFunction() ||
        m_kColor != pkFog->m_kColor)
    {
        return false;
    }

    return true;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00740D30 XB1.2.1 0x8263BC78 PC1.2 0x008FEFE0 PC1.1 0x007E65F0 PC1.0 0x007E6420 XB1.0 ?.
char* NiFogProperty::GetViewerString(const char* pcPrefix, NiFogProperty::FogFunction eFunc)
{
    unsigned int uiLen = strlen(pcPrefix) + 20;
    char* pcString = NiAlloc(char, uiLen);

    switch (eFunc)
    {
    case FOG_Z_LINEAR:
        NiSprintf(pcString, uiLen, "%s = FOG_Z_LINEAR", pcPrefix);
        break;
    case FOG_RANGE_SQ:
        NiSprintf(pcString, uiLen, "%s = FOG_RANGE_SQ", pcPrefix);
        break;
    case FOG_VERTEX_ALPHA:
        NiSprintf(pcString, uiLen, "%s = FOG_VERTEX_ALPHA", pcPrefix);
        break;
    }

    return pcString;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007411F0 XB1.2.1 0x8263C110 PC1.2 0x008FF490 PC1.1 0x007E6A80 PC1.0 0x007E68B0 XB1.0 ?.
void NiFogProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("Enable", GetFog()));
    pkStrings->Add(NiGetViewerString("Depth", m_fDepth));
    pkStrings->Add(GetViewerString("Function", GetFogFunction()));
    pkStrings->Add(m_kColor.GetViewerString("Color"));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740FA0 XB1.2.1 ? PC1.2 0x008FF240 PC1.1 0x007E6850 PC1.0 0x007E6680 XB1.0 ?.
void NiFogProperty::_SDMInit()
{
    ms_spDefault = new NiFogProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741080 XB1.2.1 ? PC1.2 0x008FF320 PC1.1 0x007E68F0 PC1.0 0x007E6720 XB1.0 ?.
void NiFogProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}

// FUNCTION PC1.2.1 F0x006FFD70 XB1.2.1 ? PC1.2 F0x008CB610 PC1.1 F0x006F1C40 PC1.0 F0x006F1E20 XB1.0 ?.
NiFogProperty::~NiFogProperty()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
void NiFogProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
bool NiFogProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
