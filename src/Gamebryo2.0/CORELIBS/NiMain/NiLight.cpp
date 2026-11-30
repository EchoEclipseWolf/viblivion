// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiLight.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A5A0 XB1.2.1 0x8261B328 PC1.2 0x008E5F70 PC1.1 0x00738260 PC1.0 0x00738410 XB1.0 ?.
void NiLight::CopyMembers(NiLight* pDest, NiCloningProcess& kCloning)
{
    NiDynamicEffect::CopyMembers(pDest, kCloning);

    pDest->m_fDimmer = m_fDimmer;
    pDest->m_kAmb = m_kAmb;
    pDest->m_kDiff = m_kDiff;
    pDest->m_kSpec = m_kSpec;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0071A790 XB1.2.1 0x8261B6D8 PC1.2 0x008E6160 PC1.1 0x00738450 PC1.0 0x00738600 XB1.0 ?.
void NiLight::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiDynamicEffect::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiLight::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_fDimmer",m_fDimmer));

    pStrings->Add(m_kAmb.GetViewerString("m_kAmb"));
    pStrings->Add(m_kDiff.GetViewerString("m_kDiff"));
    pStrings->Add(m_kSpec.GetViewerString("m_kSpec"));
}

// INIT PC1.2.1 0x00A09F10 XB1.2.1 ? PC1.2 0x00A05F20 PC1.1 0x009DD450 PC1.0 0x009CBE00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD14 XB1.2.1 0x82A855B0 PC1.2 0x00BA4C14 PC1.1 0x00B62F84 PC1.0 0x00B49304 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiLight, NiDynamicEffect);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A6D0 XB1.2.1 0x8261B4F0 PC1.2 0x008E60A0 PC1.1 0x00738390 PC1.0 0x00738540 XB1.0 ?.
void NiLight::LoadBinary(NiStream& stream)
{
    NiDynamicEffect::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fDimmer);
    m_kAmb.LoadBinary(stream);
    m_kDiff.LoadBinary(stream);
    m_kSpec.LoadBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A730 XB1.2.1 0x8261B578 PC1.2 0x008E6100 PC1.1 0x007383F0 PC1.0 0x007385A0 XB1.0 ?.
void NiLight::SaveBinary(NiStream& stream)
{
    NiDynamicEffect::SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fDimmer);
    m_kAmb.SaveBinary(stream);
    m_kDiff.SaveBinary(stream);
    m_kSpec.SaveBinary(stream);
}

// FUNCTION PC1.2.1 0x00709140 XB1.2.1 0x825F38F8 PC1.2 0x008D4860 PC1.1 0x006FEC90 PC1.0 0x006FEE40 XB1.0 ?.

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0071A490 XB1.2.1 0x8261B3E8 PC1.2 0x008E5E60 PC1.1 0x00738150 PC1.0 0x00738300 XB1.0 ?.
NiLight::NiLight()
{
    m_fDimmer = 1.0f;

    m_kAmb.r = 1.0f;
    m_kAmb.g = 1.0f;
    m_kAmb.b = 1.0f;
    
    m_kDiff.r = 1.0f;
    m_kDiff.g = 1.0f;
    m_kDiff.b = 1.0f;
    
    m_kSpec.r = 1.0f;
    m_kSpec.g = 1.0f;
    m_kSpec.b = 1.0f;

#if defined(WIN32) || defined(_XENON)
    m_pvRendererData = 0;
#endif // defined(WIN32) || defined(_XENON)

}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0073D350 XB1.2.1 ? PC1.2 F0x00900D80 PC1.1 F0x007382F0 PC1.0 0x007384A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0071A540 XB1.2.1 0x8261B2E8 PC1.2 0x008E5F10 PC1.1 0x00738200 PC1.0 0x007383B0 XB1.0 ?.
NiLight::~NiLight()
{
    NiRenderer::RemoveEffect(this);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A630 XB1.2.1 0x8261B3C8 PC1.2 0x008E6000 PC1.1 0x007382E0 PC1.0 0x00738490 XB1.0 ?.
void NiLight::LinkObject(NiStream& stream)
{
    NiDynamicEffect::LinkObject(stream);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A640 XB1.2.1 ? PC1.2 0x008E6010 PC1.1 F0x007DF600 PC1.0 F0x007DF530 XB1.0 ?.
bool NiLight::RegisterStreamables(NiStream& stream)
{
    return NiDynamicEffect::RegisterStreamables(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A650 XB1.2.1 0x8261B600 PC1.2 0x008E6020 PC1.1 0x00738310 PC1.0 0x007384C0 XB1.0 ?.
bool NiLight::IsEqual(NiObject* pObject)
{
    if ( !NiDynamicEffect::IsEqual(pObject) )
        return false;

    NiLight* pLight = (NiLight*) pObject;

    // attributes
    if (m_fDimmer != pLight->m_fDimmer
    ||  m_kAmb != pLight->m_kAmb
    ||  m_kDiff != pLight->m_kDiff
    ||  m_kSpec != pLight->m_kSpec)
    {
        return false;
    }

    return true;
}
