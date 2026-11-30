// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A09EB0 XB1.2.1 ? PC1.2 0x00A05EC0 PC1.1 0x009DD2E0 PC1.0 0x009CBC90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FCFC XB1.2.1 0x82A85530 PC1.2 0x00BA4BFC PC1.1 0x00B62B40 PC1.0 0x00B48EC0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiDirectionalLight, NiLight);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719760 XB1.2.1 0x8260E0C0 PC1.2 0x008E5140 PC1.1 0x007310F0 PC1.0 0x00731300 XB1.0 ?.
NiDirectionalLight::NiDirectionalLight()
{
    m_kWorldDir = NiPoint3(1.0f, 0.0f, 0.0f);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007197C0 XB1.2.1 0x8260E200 PC1.2 0x008E51A0 PC1.1 0x00731150 PC1.0 0x00731360 XB1.0 ?.
void NiDirectionalLight::UpdateWorldData()
{
    NiLight::UpdateWorldData();

    // update the light direction
    m_kWorld.m_Rotate.GetCol(0, m_kWorldDir);

    IncRevisionID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719870 XB1.2.1 0x8260E148 PC1.2 0x008E5290 PC1.1 0x007311F0 PC1.0 0x00731400 XB1.0 ?.
NiObject* NiDirectionalLight::CreateClone(NiCloningProcess& kCloning)
{
    NiDirectionalLight* pLight = new NiDirectionalLight;
    assert( pLight );
    CopyMembers(pLight, kCloning);
    return pLight;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiDirectionalLight::CopyMembers(NiDirectionalLight* dest,
    NiCloningProcess& cloning)
{
    NiLight::CopyMembers(dest, cloning);
    dest->m_kWorldDir = m_kWorldDir;
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007197F0 XB1.2.1 0x8260E1B8 PC1.2 0x008E51D0 PC1.1 0x00731190 PC1.0 0x007313A0 XB1.0 ?.
NiObject* NiDirectionalLight::CreateObject()
{
    return new NiDirectionalLight;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00742270 XB1.2.1 0x82628AF8 PC1.2 0x008E5240 PC1.1 0x007E7740 PC1.0 0x007E75E0 XB1.0 ?.
void NiAmbientLight::LoadBinary(NiStream& stream)
{
    NiLight::LoadBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00742270 XB1.2.1 ? PC1.2 F0x008E5240 PC1.1 F0x007E7740 PC1.0 F0x007E75E0 XB1.0 ?.
void NiDirectionalLight::LoadBinary(NiStream& stream)
{
    NiLight::LoadBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00742280 XB1.2.1 0x82628B00 PC1.2 0x008E5250 PC1.1 0x007E7750 PC1.0 0x007E75F0 XB1.0 ?.
void NiAmbientLight::LinkObject(NiStream& stream)
{
    NiLight::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00742280 XB1.2.1 ? PC1.2 F0x008E5250 PC1.1 F0x007E7750 PC1.0 F0x007E75F0 XB1.0 ?.
void NiDirectionalLight::LinkObject(NiStream& stream)
{
    NiLight::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007254F0 XB1.2.1 0x8260E0A8 PC1.2 0x008E5260 PC1.1 0x007E7760 PC1.0 0x007E7600 XB1.0 ?.
bool NiAmbientLight::RegisterStreamables(NiStream& stream)
{
    return NiLight::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007254F0 XB1.2.1 ? PC1.2 F0x008E5260 PC1.1 F0x007E7760 PC1.0 F0x007E7600 XB1.0 ?.
bool NiDirectionalLight::RegisterStreamables(NiStream& stream)
{
    return NiLight::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00742290 XB1.2.1 ? PC1.2 F0x008E5270 PC1.1 F0x007E40E0 PC1.0 F0x007E7630 XB1.0 ?.
void NiDirectionalLight::SaveBinary(NiStream& stream)
{
    NiLight::SaveBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00742290 XB1.2.1 ? PC1.2 0x008E5270 PC1.1 0x007E40E0 PC1.0 0x007E7630 XB1.0 ?.
void NiAmbientLight::SaveBinary(NiStream& stream)
{
    NiLight::SaveBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719860 XB1.2.1 ? PC1.2 0x008E5280 PC1.1 0x007E7780 PC1.0 0x007E7620 XB1.0 ?.
bool NiAmbientLight::IsEqual(NiObject* pObject)
{
    return NiLight::IsEqual(pObject);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00719860 XB1.2.1 ? PC1.2 F0x008E5280 PC1.1 F0x007E7780 PC1.0 F0x007E7620 XB1.0 ?.
bool NiDirectionalLight::IsEqual(NiObject* pObject)
{
    return NiLight::IsEqual(pObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00719910 XB1.2.1 0x8260E250 PC1.2 0x008E5330 PC1.1 0x00731280 PC1.0 0x00731490 XB1.0 ?.
void NiDirectionalLight::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiLight::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiDirectionalLight::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 F0x0071A540 XB1.2.1 ? PC1.2 F0x008E5F10 PC1.1 F0x00738200 PC1.0 F0x007383B0 XB1.0 ?.
NiDirectionalLight::~NiDirectionalLight()
{
}
