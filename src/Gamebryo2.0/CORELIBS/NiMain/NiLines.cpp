// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiLines.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLinesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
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

// INIT PC1.2.1 0x00A09E30 XB1.2.1 ? PC1.2 0x00A05E40 PC1.1 0x009DCEF0 PC1.0 0x009CB8A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FCDC XB1.2.1 0x82A85504 PC1.2 0x00BA4BDC PC1.1 0x00B62A34 PC1.0 0x00B48DB4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiLines, NiGeometry);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007177E0 XB1.2.1 0x8260B818 PC1.2 0x008E3130 PC1.1 0x0072BF40 PC1.0 0x0072C250 XB1.0 ?.
NiLines::NiLines(UInt16 usVertices, NiPoint3* pkVertex, NiColorA* pkColor, NiPoint2* pkTexture, UInt16 usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, UInt8* pkFlags) :
    NiGeometry(new NiLinesData(usVertices, pkVertex, pkColor, pkTexture, 
        usNumTextureSets, eNBTMethod, pkFlags))
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiLines::NiLines()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00717930 XB1.2.1 0x8260BAB8 PC1.2 0x008E3260 PC1.1 0x0072C040 PC1.0 0x0072C3C0 XB1.0 ?.
void NiLines::RenderImmediate(NiRenderer* pkRenderer)
{
    NiGeometry::RenderImmediate(pkRenderer);
    pkRenderer->RenderLines(this);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLines::CopyMembers(NiLines* pkDest, NiCloningProcess& kCloning)
{
    NiGeometry::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00742060 XB1.2.1 ? PC1.2 0x008E32A0 PC1.1 0x0072C080 PC1.0 F0x007719A0 XB1.0 ?.
void NiLines::UpdateEffectsDownward(NiDynamicEffectState* pkParentState)
{
    if (pkParentState)
    {
        if (!pkParentState->GetProjLightHeadPos() && !pkParentState->m_pProjShadowList
            && !pkParentState->GetEnvironmentMap() && !pkParentState->GetFogMap())
        {
            m_spEffectState = pkParentState;
            return;
        }

        m_spEffectState = new NiDynamicEffectState;
        NiDynEffectStateIter pkIter = pkParentState->GetLightHeadPos();
        while (pkIter)
        {
            NiLight* pkLight = pkParentState->GetNextLight(pkIter);
            m_spEffectState->AddEffect(pkLight);
        }
    }
    else
    {
        m_spEffectState = 0;
    }
}

// FUNCTION PC1.2.1 F0x00722850 XB1.2.1 ? PC1.2 F0x008EE170 PC1.1 F0x007414F0 PC1.0 F0x00741680 XB1.0 ?.
NiLines::~NiLines()
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00717970 XB1.2.1 0x8260BA58 PC1.2 0x008E3350 PC1.1 0x0072C130 PC1.0 0x0072C400 XB1.0 ?.
NiObject* NiLines::CreateClone(NiCloningProcess& kCloning)
{
    NiLines* pkLines = new NiLines;
    CopyMembers(pkLines, kCloning);
    return pkLines;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00717890 XB1.2.1 ? PC1.2 0x008E31E0 PC1.1 0x0072BFE0 PC1.0 0x0072C2F0 XB1.0 ?.
NiObject* NiLines::CreateObject()
{
    return new NiLines;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007179F0 XB1.2.1 0x8260BB48 PC1.2 0x008E33D0 PC1.1 0x0072C1B0 PC1.0 0x0072C480 XB1.0 ?.
void NiLines::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiGeometry::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiLines::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007178F0 XB1.2.1 0x82617B68 PC1.2 0x008E3240 PC1.1 0x00771700 PC1.0 0x0072C350 XB1.0 ?.
void NiLines::LoadBinary(NiStream& kStream)
{
    NiGeometry::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00717900 XB1.2.1 0x8260B908 PC1.2 0x008E3250 PC1.1 0x00771710 PC1.0 0x0072C360 XB1.0 ?.
void NiLines::LinkObject(NiStream& kStream)
{
    NiGeometry::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00717910 XB1.2.1 0x8260B910 PC1.2 0x008FB410 PC1.1 0x00771720 PC1.0 0x0072C370 XB1.0 ?.
bool NiLines::RegisterStreamables(NiStream& kStream)
{
    return NiGeometry::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00717920 XB1.2.1 0x8260B918 PC1.2 0x008EE030 PC1.1 0x00771730 PC1.0 0x0072C380 XB1.0 ?.
void NiLines::SaveBinary(NiStream& kStream)
{
    NiGeometry::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722710 XB1.2.1 0x8260B920 PC1.2 0x008FB420 PC1.1 0x00771740 PC1.0 0x0072C390 XB1.0 ?.
bool NiLines::IsEqual(NiObject* pkObject)
{
    return NiGeometry::IsEqual(pkObject);
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x00740700 XB1.2.1 ? PC1.2 F0x008EEDD0 PC1.1 F0x00771750 PC1.0 0x0072C3A0 XB1.0 ?.
