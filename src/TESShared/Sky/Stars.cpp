// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Stars.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/SkyShaderProperty.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include <math.h>
#include "Oblivion/Misc/calendar.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"

// FUNCTION PC1.2.1 0x00544400 XB1.2.1 0x822990F8 PC1.2 0x005444C0 PC1.1 0x00538D50 PC1.0 0x005393D0 XB1.0 ?.

// FUNCTION PC1.2.1 0x005442A0 XB1.2.1 ? PC1.2 0x00544310 PC1.1 0x005388B0 PC1.0 0x00538F30 XB1.0 ?.
Stars::Stars() : spStars(0)
{
    spStars = 0;
    fAlpha = 0.0f;
}

// FUNCTION PC1.2.1 0x00544330 XB1.2.1 0x82299158 PC1.2 0x005443A0 PC1.1 0x00538930 PC1.0 0x00538FB0 XB1.0 ?.
Stars::~Stars()
{
    spStars = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005443E0 XB1.2.1 0x822991C0 PC1.2 0x00544450 PC1.1 0x005389D0 PC1.0 0x00539050 XB1.0 ?.
void Stars::Initialize(NiNode* apSkyRoot)
{
    SkyObject::Initialize(apSkyRoot);
    spRoot->SetName("Stars Root");
}

// Game settings defined in this file.
// INIT PC1.2.1 0x009E6070 XB1.2.1 0x829E7558 PC1.2 0x009E5D90 PC1.1 0x009B4620 PC1.0 0x009A66E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D3E0 XB1.2.1 0x82A1A070 PC1.2 0x00A1D100 PC1.1 0x009F2A70 PC1.0 0x009E13F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36690 XB1.2.1 ? PC1.2 0x00B36690 PC1.1 0x00AF58A0 PC1.0 0x00ADCA80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fStarsRotateDays("fStarsRotateDays", 4.0f);
// INIT PC1.2.1 0x009E60A0 XB1.2.1 0x829E7598 PC1.2 0x009E5DC0 PC1.1 0x009B4640 PC1.0 0x009A6700 XB1.0 ?.
// DEST PC1.2.1 0x00A1D3F0 XB1.2.1 0x82A1A080 PC1.2 0x00A1D110 PC1.1 0x009F2A80 PC1.0 0x009E1400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36698 XB1.2.1 ? PC1.2 0x00B36698 PC1.1 0x00AF5888 PC1.0 0x00ADCA68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fStarsRotateXAxis("fStarsRotateXAxis", 0.0f);
// INIT PC1.2.1 0x009E60D0 XB1.2.1 0x829E75D8 PC1.2 0x009E5DF0 PC1.1 0x009B4660 PC1.0 0x009A6720 XB1.0 ?.
// DEST PC1.2.1 0x00A1D400 XB1.2.1 0x82A1A090 PC1.2 0x00A1D120 PC1.1 0x009F2A90 PC1.0 0x009E1410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366A0 XB1.2.1 ? PC1.2 0x00B366A0 PC1.1 0x00AF58C4 PC1.0 0x00ADCAA4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fStarsRotateYAxis("fStarsRotateYAxis", 0.0f);
// INIT PC1.2.1 0x009E6100 XB1.2.1 0x829E7618 PC1.2 0x009E5E20 PC1.1 0x009B4680 PC1.0 0x009A6740 XB1.0 ?.
// DEST PC1.2.1 0x00A1D410 XB1.2.1 0x82A1A0A0 PC1.2 0x00A1D130 PC1.1 0x009F2AA0 PC1.0 0x009E1420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366A8 XB1.2.1 ? PC1.2 0x00B366A8 PC1.1 0x00AF58A8 PC1.0 0x00ADCA88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fStarsRotateZAxis("fStarsRotateZAxis", 1.0f);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00540F50 XB1.2.1 ? PC1.2 0x00540FC0 PC1.1 0x00534DE0 PC1.0 0x00535470 XB1.0 ?.
void Stars::UnloadGeometry()
{
    if (spRoot)
        spRoot->DetachChild((NiAVObject*)(NiRefObject*)spStars);
    spStars = 0;
}

// GLOBAL PC1.2.1 0x00B36680 XB1.2.1 ? PC1.2 0x00B36680 PC1.1 0x00AF5850 PC1.0 0x00ADCA30 XB1.0 ? `Stars::Update'::`4'::kLastColor. Name src: inferred
// GLOBAL PC1.2.1 0x00B3668C XB1.2.1 ? PC1.2 0x00B3668C PC1.1 0x00AF585C PC1.0 0x00ADCA3C XB1.0 ? `Stars::Update'::`4'::$S1. Name src: EXE
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00544420 XB1.2.1 0x822995A0 PC1.2 0x005444E0 PC1.1 0x005389F0 PC1.0 0x00539070 XB1.0 ?.
void Stars::Update(Sky* apSky, float afSecondsPassed)
{
    if (!apSky->GetCurrentWeather())
        return;
    float fangle = apSky->GetCurrentGameHour();
    fAlpha = 0.0f;
    static NiColor kLastColor(0.0f, 0.0f, 0.0f);
    SkyObject::Update(apSky, afSecondsPassed);
    if (apSky->GetMode() == 3 || apSky->GetMode() == 2)
    {
        if (!spRoot->GetDisplayObject())
        {
            spRoot->SetAppCulled(true);
            return;
        }
        float fSunsetBegin = apSky->GetSunsetBegin();
        float fSunsetEnd = apSky->GetEndSunsetColors();
        float fSunriseEnd = apSky->GetSunriseEnd();
        float fSunriseBegin = apSky->GetBeginSunriseColors();
        float fBeginFadeIn = fSunsetEnd - (fSunsetEnd - fSunsetBegin) * 0.5f;
        float fEndFadeOut = fSunriseEnd - (fSunriseEnd - fSunriseBegin) * 0.5f;
        if (fSunriseBegin < fangle && fangle < fEndFadeOut)
            fAlpha = (fEndFadeOut - fangle) / (fEndFadeOut - fSunriseBegin);
        else if (fEndFadeOut <= fangle && fangle <= fBeginFadeIn)
            fAlpha = 0.0f;
        else if (fBeginFadeIn < fangle && fangle < fSunsetEnd)
            fAlpha = (fangle - fBeginFadeIn) / (fSunsetEnd - fBeginFadeIn);
        else
            fAlpha = 1.0f;
        if (fAlpha > 0.0f)
        {
            spRoot->SetAppCulled(false);
            {
            NiColor colorLastFrame = apSky->SkyColor[6];
            NiGeometry* pkGeom = 0;
            NiAVObject* pkChild = 0;
            UInt32 uiCount = (NiNode*)(NiRefObject*)spStars ? ((NiNode*)(NiRefObject*)spStars)->GetChildCount() : 0;
            for (UInt32 i = 0; i < uiCount; i++)
            {
                pkChild = ((NiNode*)(NiRefObject*)spStars)->GetAt(i);
                if (pkChild)
                {
                    pkGeom = (NiGeometry*)pkChild->IsGeometry();
                    if (pkGeom)
                    {
                        SkyShaderProperty* pfData = (pkGeom->GetProperty(NiProperty::SHADE) == 0
                                 ? 0
                                 : ((BSShaderProperty*)pkGeom->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() == 11)
                                ? (SkyShaderProperty*)pkGeom->GetProperty(NiProperty::SHADE)
                                : 0;
                        if (pfData)
                        {
                            if (kLastColor != colorLastFrame)
                            {
                                pfData->VertexColor.r = colorLastFrame.r;
                                pfData->VertexColor.g = colorLastFrame.g;
                                pfData->VertexColor.b = colorLastFrame.b;
                            }
                            pfData->VertexColor.a = fAlpha;
                        }
                    }
                }
            }
            kLastColor = colorLastFrame;
            }
            float fhour = apSky->GetCurrentGameHour();
            float felapsed = (float)appCalendar.GetDaysPassed() + fhour / 24.0f;
            {
            NiPoint3 axis;
            axis.x = fStarsRotateXAxis.uValue.f;
            axis.y = fStarsRotateYAxis.uValue.f;
            axis.z = fStarsRotateZAxis.uValue.f;
            axis.Unitize();
            if (spStars)
                ((NiAVObject*)(NiRefObject*)spStars)->m_kLocal.m_Rotate.MakeRotation(
#if (OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)) // Xbox: pre-1.2 float path
                    (float)(fmod(felapsed, fStarsRotateDays.uValue.f) / fStarsRotateDays.uValue.f * 6.2831853f), // 1.0/1.1 divide by the period before scaling to radians
#else
                    (float)(fmod(felapsed, fStarsRotateDays.uValue.f) * 6.2831853071795862f / fStarsRotateDays.uValue.f),
#endif
                    axis.x, axis.y, axis.z);
            }
        }
        else
        {
            spRoot->SetAppCulled(true);
        }
    }
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00544780 XB1.2.1 0x82299200 PC1.2 0x00544840 PC1.1 0x00538D70 PC1.0 0x005393F0 XB1.0 ?.
void Stars::LoadGeometry(const char* apFilename)
{
    if (!apFilename || !*apFilename)
    {
        spRoot->SetDisplayObject(false);
        return;
    }
    BSStringT<char> strTemp;
    strTemp.SPrintF("%s%s%s", "Meshes", "\\", apFilename);
    BSStream stream;
    if (!stream.Load(strTemp.m_data, 0) || stream.GetObjectCount() != 1
        || !NiRTTI::IsObjectOfRTTIType(&NiNode::ms_RTTI, stream.GetObjectAt(0)))
    {
        Warning("Cannot load the stars.");
        spRoot->SetDisplayObject(false);
        return;
    }
    spRoot->SetDisplayObject(true);
    spRoot->DetachChild((NiAVObject*)(NiRefObject*)spStars);
    spStars = (NiNode*)stream.GetObjectAt(0);
    NiNode* pStars = (NiNode*)(NiRefObject*)spStars;
    pStars->SetName("Stars Meshes");
    ((NiNode*)(NiRefObject*)spStars)->m_uFlags |= 2;
    spRoot->AttachChild((NiNode*)(NiRefObject*)spStars, true);
    if (((NiNode*)(NiRefObject*)spStars)->GetProperty(NiProperty::ZBUFFER))
        ((NiNode*)(NiRefObject*)spStars)->RemoveProperty(9);
    if (((NiNode*)(NiRefObject*)spStars)->GetProperty(NiProperty::VERTEX_COLOR))
        ((NiNode*)(NiRefObject*)spStars)->RemoveProperty(7);
    NiAVObject* pFirst = ((NiNode*)(NiRefObject*)spStars)->GetAt(0);
    if (pFirst)
    {
        pFirst->RemoveProperty((UInt32)0);
        NiMaterialProperty* pMaterial = (NiMaterialProperty*)pFirst->GetProperty(NiProperty::MATERIAL);
        if (pMaterial)
        {
            pMaterial->SetSpecularColor(NiColor::BLACK);
            pMaterial->SetEmittance(NiColor::BLACK);
        }
    }
    BSShaderManager::PrepareObject(spRoot, 0xA, 0, 1);
    NiNode* pNode = (NiNode*)(NiRefObject*)spStars;
    if (pNode)
    {
        for (UInt32 i = 0; i < pNode->m_kChildren.GetEffectiveSize(); i++)
        {
            NiAVObject* pChild = pNode->GetAt(i);
            NiGeometry* pGeometry;
            if (!pChild || !(pGeometry = pChild->IsGeometry()))
                continue;
            SkyShaderProperty* pShader = (SkyShaderProperty*)NiObject::DynamicCast(&SkyShaderProperty::ms_RTTI, pGeometry->GetProperty(NiProperty::SHADE));
            if (pShader)
                pShader->soType = 5;
        }
        Sky::ChangeObjectColor(pNode, NiColor(1.0f, 0.0f, 0.0f), false);
    }
}
