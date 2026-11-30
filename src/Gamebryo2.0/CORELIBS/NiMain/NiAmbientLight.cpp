// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A830 XB1.2.1 ? PC1.2 0x00A063F0 PC1.1 0x009EA970 PC1.0 0x009D9320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40224 XB1.2.1 0x82A857D4 PC1.2 0x00BA4EB8 PC1.1 0x00B671F4 PC1.0 0x00B4D56C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiAmbientLight, NiLight);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiAmbientLight::CopyMembers(NiAmbientLight* pkDest, NiCloningProcess& kCloning)
{
    NiLight::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007422A0 XB1.2.1 0x82628B68 PC1.2 0x008FFB10 PC1.1 0x007E7790 PC1.0 0x007E7640 XB1.0 ?.
NiObject* NiAmbientLight::CreateClone(NiCloningProcess& kCloning)
{
    NiAmbientLight* pLight = new NiAmbientLight;
    assert( pLight );
    CopyMembers(pLight, kCloning);
    return pLight;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00742320 XB1.2.1 0x82628BC8 PC1.2 0x008FFB90 PC1.1 0x007E7810 PC1.0 0x007E76C0 XB1.0 ?.
void NiAmbientLight::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiLight::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiAmbientLight::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x0073D350 XB1.2.1 0x82628B18 PC1.2 0x00900D80 PC1.1 0x007E40C0 PC1.0 0x007E3F70 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00742210 XB1.2.1 0x82628A90 PC1.2 0x008FFAB0 PC1.1 0x007E76E0 PC1.0 0x007E7580 XB1.0 ?.
NiObject* NiAmbientLight::CreateObject()
{
    return new NiAmbientLight;
}
