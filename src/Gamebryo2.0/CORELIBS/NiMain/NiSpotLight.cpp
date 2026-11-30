// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSpotLight.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSpotLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A5E0 XB1.2.1 ? PC1.2 0x00A064E0 PC1.1 0x009EA7C0 PC1.0 0x009D9170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40190 XB1.2.1 0x82A85A34 PC1.2 0x00BA4F24 PC1.1 0x00B67188 PC1.0 0x00B4D500 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSpotLight, NiPointLight);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D160 XB1.2.1 0x82639068 PC1.2 0x00900B90 PC1.1 0x007E3F40 PC1.0 0x007E3DF0 XB1.0 ?.
NiSpotLight::NiSpotLight()
{
    m_kWorldDir = NiPoint3(1.0f, 0.0f, 0.0f);

    m_fSpotExponent = 1.0f;
    m_fSpotAngle = 0.0f;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D210 XB1.2.1 0x8261AE80 PC1.2 0x00900C40 PC1.1 - PC1.0 - XB1.0 ?.
void NiSpotLight::CopyMembers(NiSpotLight* pDest, NiCloningProcess& kCloning)
{
    NiPointLight::CopyMembers(pDest, kCloning);

    pDest->m_kWorldDir = m_kWorldDir;
    pDest->m_fSpotAngle = m_fSpotAngle;
    pDest->m_fSpotExponent = m_fSpotExponent;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D1E0 XB1.2.1 0x826391D0 PC1.2 0x00900C10 PC1.1 0x007E3FB0 PC1.0 0x007E3E60 XB1.0 ?.
void NiSpotLight::UpdateWorldData()
{
    NiPointLight::UpdateWorldData();

    // update the light direction
    m_kWorld.m_Rotate.GetCol(0, m_kWorldDir);

    IncRevisionID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D370 XB1.2.1 0x82639108 PC1.2 0x00900DA0 PC1.1 0x007E40F0 PC1.0 0x007E3F90 XB1.0 ?.
NiObject* NiSpotLight::CreateClone(NiCloningProcess& kCloning)
{
    NiSpotLight* pLight = new NiSpotLight;
    assert( pLight );
    CopyMembers(pLight, kCloning);
    return pLight;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D270 XB1.2.1 0x82639188 PC1.2 0x00900CA0 PC1.1 0x007E3FF0 PC1.0 0x007E3EA0 XB1.0 ?.
NiObject* NiSpotLight::CreateObject()
{
    return new NiSpotLight;
}

// FUNCTION PC1.2.1 F0x0071A540 XB1.2.1 ? PC1.2 F0x008E5F10 PC1.1 F0x00738200 PC1.0 F0x007383B0 XB1.0 ?.
NiSpotLight::~NiSpotLight()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D3F0 XB1.2.1 0x82639220 PC1.2 0x00900E20 PC1.1 0x007E4190 PC1.0 0x007E4030 XB1.0 ?.
void NiSpotLight::LoadBinary(NiStream& stream)
{
    NiPointLight::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fSpotAngle);
    NiStreamLoadBinary(stream, m_fSpotExponent);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D2E0 XB1.2.1 ? PC1.2 0x00900D10 PC1.1 0x007E4050 PC1.0 0x007E3F00 XB1.0 ?.
void NiSpotLight::LinkObject(NiStream& stream)
{
    NiPointLight::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D2F0 XB1.2.1 ? PC1.2 0x00900D20 PC1.1 0x007E4060 PC1.0 0x007E3F10 XB1.0 ?.
bool NiSpotLight::RegisterStreamables(NiStream& stream)
{
    return NiPointLight::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D450 XB1.2.1 0x82639290 PC1.2 0x00900E80 PC1.1 0x007E41F0 PC1.0 0x007E4090 XB1.0 ?.
void NiSpotLight::SaveBinary(NiStream& stream)
{
    NiPointLight::SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fSpotAngle);
    NiStreamSaveBinary(stream, m_fSpotExponent);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D300 XB1.2.1 0x82638FF8 PC1.2 0x00900D30 PC1.1 0x007E4070 PC1.0 0x007E3F20 XB1.0 ?.
bool NiSpotLight::IsEqual(NiObject* pObject)
{
    if ( !NiPointLight::IsEqual(pObject) )
        return false;

    NiSpotLight* pLight = (NiSpotLight*) pObject;

    // attributes
    if ( m_fSpotAngle != pLight->m_fSpotAngle
    || m_fSpotExponent != pLight->m_fSpotExponent )
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
// FUNCTION PC1.2.1 0x0073D4B0 XB1.2.1 0x82639300 PC1.2 0x00900EE0 PC1.1 0x007E4250 PC1.0 0x007E40F0 XB1.0 ?.
void NiSpotLight::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiPointLight::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiSpotLight::ms_RTTI.GetName()));

    pStrings->Add(m_kWorldDir.GetViewerString("m_kWorldDir"));
    pStrings->Add(NiGetViewerString("m_fSpotAngle", m_fSpotAngle));
    pStrings->Add(NiGetViewerString("m_fSpotExponent", m_fSpotExponent));
}
