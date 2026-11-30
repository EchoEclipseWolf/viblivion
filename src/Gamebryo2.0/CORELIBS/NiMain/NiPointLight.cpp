// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPointLight.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A0A0 XB1.2.1 ? PC1.2 0x00A060B0 PC1.1 0x009DD900 PC1.0 0x009CC2B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD80 XB1.2.1 0x82A855A8 PC1.2 0x00BA4C80 PC1.1 0x00B630D8 PC1.0 0x00B49458 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPointLight, NiLight);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725410 XB1.2.1 0x8261AF50 PC1.2 0x008F0D60 PC1.1 0x007443A0 PC1.0 0x00744490 XB1.0 ?.
void NiPointLight::UpdateWorldData()
{
    NiLight::UpdateWorldData();
    IncRevisionID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725560 XB1.2.1 0x8261AF88 PC1.2 0x008F0EA0 PC1.1 0x007444E0 PC1.0 0x007445D0 XB1.0 ?.
NiObject* NiPointLight::CreateClone(NiCloningProcess& kCloning)
{
    NiPointLight* pLight = new NiPointLight;
    assert( pLight );
    CopyMembers(pLight, kCloning);
    return pLight;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725430 XB1.2.1 ? PC1.2 0x008F0D80 PC1.1 0x007443B0 PC1.0 0x007444A0 XB1.0 ?.
void NiPointLight::CopyMembers(NiPointLight* pDest, NiCloningProcess& kCloning)
{
    NiLight::CopyMembers(pDest, kCloning);

    pDest->m_fAtten0 = m_fAtten0;
    pDest->m_fAtten1 = m_fAtten1;
    pDest->m_fAtten2 = m_fAtten2;

    // The list m_illuminatedNodeList is not processed.  The application
    // has the responsibility for cloning the relationships between the
    // lights and nodes.
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725470 XB1.2.1 0x8261B018 PC1.2 0x008F0DC0 PC1.1 0x007443F0 PC1.0 0x007444E0 XB1.0 ?.
NiObject* NiPointLight::CreateObject()
{
    return new NiPointLight;
}

// FUNCTION PC1.2.1 F0x0071A540 XB1.2.1 ? PC1.2 F0x008E5F10 PC1.1 F0x00738200 PC1.0 F0x007383B0 XB1.0 ?.
NiPointLight::~NiPointLight()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725620 XB1.2.1 0x8261B098 PC1.2 0x008F0F60 PC1.1 0x007445A0 PC1.0 0x00744690 XB1.0 ?.
void NiPointLight::LoadBinary(NiStream& stream)
{
    NiLight::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fAtten0);
    NiStreamLoadBinary(stream, m_fAtten1);
    NiStreamLoadBinary(stream, m_fAtten2);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007256B0 XB1.2.1 0x8261B128 PC1.2 0x008F0FF0 PC1.1 0x00744620 PC1.0 0x00744710 XB1.0 ?.
void NiPointLight::SaveBinary(NiStream& stream)
{
    NiLight::SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fAtten0);
    NiStreamSaveBinary(stream, m_fAtten1);
    NiStreamSaveBinary(stream, m_fAtten2);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void NiPointLight::ApplyTransform(const NiMatrix3&, const NiPoint3&, bool)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725500 XB1.2.1 0x8261AED0 PC1.2 0x008F0E40 PC1.1 0x00744480 PC1.0 0x00744570 XB1.0 ?.
bool NiPointLight::IsEqual(NiObject* pObject)
{
    if ( !NiLight::IsEqual(pObject) )
        return false;

    NiPointLight* pLight = (NiPointLight*) pObject;

    // attributes
    if ( m_fAtten0 != pLight->m_fAtten0
    ||   m_fAtten1 != pLight->m_fAtten1
    ||   m_fAtten2 != pLight->m_fAtten2 )
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00725740 XB1.2.1 0x8261B1B8 PC1.2 0x008F1080 PC1.1 0x007446A0 PC1.0 0x00744790 XB1.0 ?.
void NiPointLight::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiLight::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiPointLight::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_fAtten0",m_fAtten0));
    pStrings->Add(NiGetViewerString("m_fAtten1",m_fAtten1));
    pStrings->Add(NiGetViewerString("m_fAtten2",m_fAtten2));
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00742280 XB1.2.1 ? PC1.2 F0x008E5250 PC1.1 F0x007E7750 PC1.0 F0x007E75F0 XB1.0 ?.
void NiPointLight::LinkObject(NiStream& stream)
{
    NiLight::LinkObject(stream);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007254F0 XB1.2.1 ? PC1.2 F0x008E5260 PC1.1 F0x007E7760 PC1.0 F0x007E7600 XB1.0 ?.
bool NiPointLight::RegisterStreamables(NiStream& stream)
{
    return NiLight::RegisterStreamables(stream);
}
