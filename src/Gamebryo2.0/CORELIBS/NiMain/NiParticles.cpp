// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParticles.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticles.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Types.h"

// INIT PC1.2.1 0x00A0A810 XB1.2.1 ? PC1.2 0x00A06230 PC1.1 0x009DF290 PC1.0 0x009CDC60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4021C XB1.2.1 0x82A857E0 PC1.2 0x00BA4E34 PC1.1 0x00B63AF0 PC1.0 0x00B49E78 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiParticles, NiGeometry);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741FA0 XB1.2.1 0x82628EC0 PC1.2 0x008FB390 PC1.1 0x00771670 PC1.0 0x007718D0 XB1.0 ?.
NiParticles::NiParticles()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00742020 XB1.2.1 0x82629048 PC1.2 0x008FB430 PC1.1 0x00771770 PC1.0 0x00771960 XB1.0 ?.
void NiParticles::RenderImmediate(NiRenderer* pkRenderer)
{
    NiGeometry::RenderImmediate(pkRenderer);
    pkRenderer->RenderPoints(this);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00742110 XB1.2.1 0x82628FD0 PC1.2 0x008FB470 PC1.1 0x007717B0 PC1.0 0x00771A50 XB1.0 ?.
void NiParticles::CalculateConsistency(bool bTool)
{
    m_spModelData->SetConsistency(NiGeometryData::VOLATILE);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00742130 XB1.2.1 0x82628FE8 PC1.2 0x008FB490 PC1.1 0x007717D0 PC1.0 0x00771A70 XB1.0 ?.
NiObject* NiParticles::CreateClone(NiCloningProcess& kCloning)
{
    NiParticles* pParticles = new NiParticles;
    CopyMembers(pParticles, kCloning);
    return pParticles;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741FC0 XB1.2.1 0x8260B8A0 PC1.2 0x008FB3B0 PC1.1 0x007716A0 PC1.0 0x00771900 XB1.0 ?.
NiObject* NiParticles::CreateObject()
{
    return new NiParticles;
}

// FUNCTION PC1.2.1 F0x00722850 XB1.2.1 ? PC1.2 F0x008EE170 PC1.1 F0x007414F0 PC1.0 F0x00741680 XB1.0 ?.
NiParticles::~NiParticles()
{
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007421B0 XB1.2.1 0x826290D8 PC1.2 0x008FB510 PC1.1 0x00771850 PC1.0 0x00771AF0 XB1.0 ?.
void NiParticles::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiGeometry::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiParticles::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00722700 XB1.2.1 ? PC1.2 F0x008EE020 PC1.1 0x00771690 PC1.0 0x007718F0 XB1.0 ?.
void NiParticles::CopyMembers(NiParticles* pDest, NiCloningProcess& kCloning)
{
    NiGeometry::CopyMembers(pDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007178F0 XB1.2.1 ? PC1.2 F0x008E3240 PC1.1 F0x00771700 PC1.0 F0x0072C350 XB1.0 ?.
void NiParticles::LoadBinary(NiStream& stream)
{
    NiGeometry::LoadBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00717900 XB1.2.1 ? PC1.2 F0x008E3250 PC1.1 F0x00771710 PC1.0 F0x0072C360 XB1.0 ?.
void NiParticles::LinkObject(NiStream& stream)
{
    NiGeometry::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00717910 XB1.2.1 ? PC1.2 F0x008FB410 PC1.1 F0x00771720 PC1.0 F0x0072C370 XB1.0 ?.
bool NiParticles::RegisterStreamables(NiStream& stream)
{
    return NiGeometry::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00717920 XB1.2.1 ? PC1.2 F0x008EE030 PC1.1 F0x00771730 PC1.0 F0x0072C380 XB1.0 ?.
void NiParticles::SaveBinary(NiStream& stream)
{
    NiGeometry::SaveBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00722710 XB1.2.1 ? PC1.2 F0x008FB420 PC1.1 F0x00771740 PC1.0 F0x0072C390 XB1.0 ?.
bool NiParticles::IsEqual(NiObject* pObject)
{
    return NiGeometry::IsEqual(pObject);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00742060 XB1.2.1 0x8260B938 PC1.2 F0x008E32A0 PC1.1 F0x0072C080 PC1.0 0x007719A0 XB1.0 ?.
void NiParticles::UpdateEffectsDownward(NiDynamicEffectState* pParentState)
{
    if(pParentState)
    {
        if (!pParentState->GetProjLightHeadPos() && !pParentState->GetProjShadowHeadPos()
            && !pParentState->GetEnvironmentMap() && !pParentState->GetFogMap())
        {
            m_spEffectState = pParentState;
            return;
        }

        m_spEffectState = new NiDynamicEffectState;
        NiDynEffectStateIter pIter = pParentState->GetLightHeadPos();
        while (pIter)
        {
            NiLight* pLight = pParentState->GetNextLight(pIter);
            m_spEffectState->AddEffect(pLight);
        }
    }
    else
    {
        m_spEffectState = 0;
    }
}
