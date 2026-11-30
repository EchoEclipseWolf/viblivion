// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Moon.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/SkyShaderProperty.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESSaveLoadGame.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0053D260 XB1.2.1 0x82290650 PC1.2 0x0053D2D0 PC1.1 0x005319F0 PC1.0 0x00531FA0 XB1.0 ?.
Moon::Moon(const char* apMoonName, float afAngleFadeStart, float afAngleFadeEnd, float afAngleShadowEarlyFade, float afSpeed, float afZOffset, UInt32 aiSize)
{
    strTextures[PH_1Q_WAN].SPrintF("\\Textures\\Sky\\%s_%s.dds", apMoonName, "one_wan");
    this->strTextures[PH_1Q_WAX].SPrintF("\\Textures\\Sky\\%s_%s.dds", apMoonName, "one_wax");
    strTextures[PH_HALF_WAN].SPrintF("\\Textures\\Sky\\%s_%s.dds", apMoonName, "half_wan");
    strTextures[PH_HALF_WAX].SPrintF("\\Textures\\Sky\\%s_%s.dds", apMoonName, "half_wax");
    strTextures[PH_3Q_WAN].SPrintF("\\Textures\\Sky\\%s_%s.dds", apMoonName, "three_wan");
    strTextures[PH_3Q_WAX].SPrintF("\\Textures\\Sky\\%s_%s.dds", apMoonName, "three_wax");
    strTextures[PH_FULL].SPrintF("\\Textures\\Sky\\%s_%s.dds", apMoonName, "full");
    fAngleFadeStart = afAngleFadeStart;
    fAngleFadeEnd = afAngleFadeEnd;
    fAngleShadowEarlyFade = afAngleShadowEarlyFade;
    fSpeed = afSpeed;
    fZOffset = afZOffset;
    iSize = aiSize;
    fPos = 0.0f;
    fLastPosUpdate = FLT_MAX;
    spMoonNode = 0;
    spShadowNode = 0;
    spMoonMesh = 0;
    spShadowMesh = 0;
    eUpdateMoonTexture = Moon::US_NOT_REQUIRED;
}

// FUNCTION PC1.2.1 0x0053C630 XB1.2.1 0x82290908 PC1.2 0x0053C6A0 PC1.1 0x00531BC0 PC1.0 0x00532170 XB1.0 ?.
Moon::~Moon()
{
    spShadowMesh = 0;
    spMoonMesh = 0;
    spShadowNode = 0;
    spMoonNode = 0;
    if (spRoot->GetParent())
        spRoot->GetParent()->DetachChild(spRoot);
    spRoot = 0;
}

// FUNCTION PC1.2.1 0x0053D440 XB1.2.1 0x822908A8 PC1.2 0x0053D4B0 PC1.1 0x00531DA0 PC1.0 0x00532350 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B365BC XB1.2.1 ? PC1.2 0x00B365BC PC1.1 0x00AF55CC PC1.0 0x00ADC804 XB1.0 ?. Name src: OR PDB
Moon::Phase Moon::eCurrentPhase;

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0053C1F0 XB1.2.1 0x82291478 PC1.2 0x0053C260 PC1.1 0x00530C60 PC1.0 0x00531210 XB1.0 ?.
void Moon::Update(Sky* apSky, float afSecondsPassed)
{
    SkyObject::Update(apSky, afSecondsPassed);
    if (fLastPosUpdate == FLT_MAX)
    {
        this->fLastPosUpdate = 0.0f;
        fPos = 90.0f;
    }
    if (pSaveLoadGame->GetLoading())
    {
        this->fLastPosUpdate = -((float)(appCalendar.GetDaysPassed() - 1) * 24.0f);
        this->fPos = 90.0f;
    }
    float fTimePassed = apSky->GetCurrentGameHour() - this->fLastPosUpdate;
    if (fTimePassed < 0.0f)
        fTimePassed += 24.0f;
    this->fPos = fSpeed * 60.0f * fTimePassed + this->fPos;
    while (this->fPos < 0.0f)
        this->fPos += 360.0f;
    while (this->fPos >= 360.0f)
        this->fPos -= 360.0f;
    this->fLastPosUpdate = apSky->GetCurrentGameHour();
    float fMoonAlpha = GetMoonVisibility();
    float fShadowAlpha = GetMoonShadowVisibility();
    float fStars = apSky->GetStars()->GetVisibility();
    if (!(fShadowAlpha < fStars))
        fShadowAlpha = fStars;
    if (eUpdateMoonTexture == Moon::US_INITIALIZE || (eUpdateMoonTexture == Moon::US_WHEN_CULLED && fMoonAlpha <= 0.0f && fShadowAlpha <= 0.0f))
    {
        SkyTaskCallback pCallback = 0;
        if (this == Sky::GetInstance()->GetMasser())
            pCallback = (SkyTaskCallback)Sky::SetDisplayMasser;
        else if (this == Sky::GetInstance()->GetSecunda())
            pCallback = (SkyTaskCallback)Sky::SetDisplaySecunda;
        Sky::BuildTexProperty(spMoonMesh, strTextures[eCurrentPhase].m_data, pCallback, this->eUpdateMoonTexture == Moon::US_INITIALIZE);
        this->eUpdateMoonTexture = Moon::US_NOT_REQUIRED;
    }
    if (apSky->GetMode() != 3 && apSky->GetMode() != 2)
        return;
    if (!(bool)((spRoot->m_uFlags >> 5) & 1))
    {
        spRoot->m_uFlags |= 1;
        return;
    }
    NiMatrix3 kRotX;
    kRotX.MakeXRotation(-this->fPos * 0.01745329238474369f);
    NiMatrix3 kRotZ;
    kRotZ.MakeZRotation(fZOffset * 0.01745329238474369f);
    spRoot->SetRotate(kRotX * kRotZ);
    if (fMoonAlpha <= 0.0f && fShadowAlpha <= 0.0f)
    {
        spRoot->m_uFlags |= 1;
        return;
    }
    spRoot->m_uFlags &= 0xFFFE;
    if (!(fMoonAlpha <= 0.0f) && (bool)((this->spMoonMesh->m_uFlags >> 5) & 1))
    {
        spMoonNode->m_uFlags &= 0xFFFE;
        BSShaderProperty* pkProp = (spMoonMesh->GetProperty(NiProperty::SHADE) == 0 ? 0 : ((BSShaderProperty*)(spMoonMesh->GetProperty(NiProperty::SHADE)))->GetShaderPropertyType() == 11) ? (BSShaderProperty*)spMoonMesh->GetProperty(NiProperty::SHADE) : 0;
        if (pkProp)
            static_cast<SkyShaderProperty*>(pkProp)->VertexColor.a = fMoonAlpha;
    }
    else
    {
        this->spMoonNode->m_uFlags |= 1;
    }
    if (!(fShadowAlpha <= 0.0f) && (bool)((spShadowMesh->m_uFlags >> 5) & 1))
    {
        spShadowNode->m_uFlags &= 0xFFFE;
        BSShaderProperty* pkProp = (this->spShadowMesh->GetProperty(NiProperty::SHADE) == 0 ? 0 : ((BSShaderProperty*)(this->spShadowMesh->GetProperty(NiProperty::SHADE)))->GetShaderPropertyType() == 11) ? (BSShaderProperty*)this->spShadowMesh->GetProperty(NiProperty::SHADE) : 0;
        if (pkProp)
        {
            static_cast<SkyShaderProperty*>(pkProp)->VertexColor = NiColorA(apSky->SkyColor[0].r, apSky->SkyColor[0].g, apSky->SkyColor[0].b, fShadowAlpha);
        }
    }
    else
    {
        this->spShadowNode->m_uFlags |= 1;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0053C5E0 XB1.2.1 ? PC1.2 0x0053C650 PC1.1 0x00530C10 PC1.0 0x005311C0 XB1.0 ?.
bool Moon::UpdatePhase(const Sky* apSky)
{
    if (apSky->GetCurrentClimate() && apSky->GetCurrentClimate()->GetMoonPhaseDays())
    {
        UInt32 eNewPhase = appCalendar.GetDaysPassed() % (apSky->GetCurrentClimate()->GetMoonPhaseDays() * 8) / apSky->GetCurrentClimate()->GetMoonPhaseDays();
        if (eNewPhase != eCurrentPhase)
        {
            eCurrentPhase = (Phase)eNewPhase;
            return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053C030 XB1.2.1 ? PC1.2 0x0053C0A0 PC1.1 0x00530A70 PC1.0 0x00531020 XB1.0 ?.
float Moon::GetMoonVisibility() const
{
    float fFall = 180.0f - fAngleFadeStart;
    float fFallEnd = 180.0f - fAngleFadeEnd;
    if (fPos > 180.0f)
        return 0.0f;
    if (this->fPos <= this->fAngleFadeStart && this->fPos >= this->fAngleFadeEnd)
        return (this->fPos - this->fAngleFadeEnd) / (this->fAngleFadeStart - this->fAngleFadeEnd);
    if (this->fPos >= fFall && this->fPos <= fFallEnd)
        return (fFallEnd - this->fPos) / (fFallEnd - fFall);
    if (this->fPos > this->fAngleFadeStart && this->fPos < fFall)
        return 1.0f;
    return 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053C100 XB1.2.1 ? PC1.2 0x0053C170 PC1.1 0x00530B30 PC1.0 0x005310E0 XB1.0 ?.
float Moon::GetMoonShadowVisibility() const
{
    float fRise = fAngleFadeEnd;
    float fRiseStart = this->fAngleFadeEnd - fAngleShadowEarlyFade;
    float fFall = 180.0f - fRise;
    float fFallEnd = 180.0f - fRiseStart;
    if (fPos > 180.0f)
        return 0.0f;
    if (this->fPos <= fRise && this->fPos >= fRiseStart)
        return (this->fPos - fRiseStart) / (fRise - fRiseStart);
    if (this->fPos >= fFall && this->fPos <= fFallEnd)
        return (fFallEnd - this->fPos) / (fFallEnd - fFall);
    if (this->fPos > fRise && this->fPos < fFall)
        return 1.0f;
    return 0.0f;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0053C830 XB1.2.1 0x82290A38 PC1.2 0x0053C8A0 PC1.1 0x00531040 PC1.0 0x005315F0 XB1.0 ?.
void Moon::Initialize(NiNode* apSkyRoot, const char* apName)
{
    SkyObject::Initialize(apSkyRoot);
    spRoot->SetName(apName ? apName : "Moon Root");

    NiPoint3* pNormalsMoon = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    NiPoint3* pVerticesMoon = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    NiPoint3* pNormalsShadow = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    NiPoint3* pVerticesShadow = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    pVerticesMoon[0] = NiPoint3(-1.0f * (float)iSize, (float)iSize, 0.0f);
    pVerticesMoon[1] = NiPoint3(-1.0f * (float)iSize, -1.0f * (float)iSize, 0.0f);
    pVerticesMoon[2] = NiPoint3((float)iSize, (float)iSize, 0.0f);
    pVerticesMoon[3] = NiPoint3((float)iSize, -1.0f * (float)iSize, 0.0f);
    pVerticesShadow[0] = NiPoint3(-1.0f * (float)iSize, (float)iSize, 0.0f);
    pVerticesShadow[1] = NiPoint3(-1.0f * (float)iSize, -1.0f * (float)iSize, 0.0f);
    pVerticesShadow[2] = NiPoint3((float)iSize, (float)iSize, 0.0f);
    pVerticesShadow[3] = NiPoint3((float)iSize, -1.0f * (float)iSize, 0.0f);
    NiPoint2* pTexturesMoon = (NiPoint2*)FormHeap_Allocate(sizeof(NiPoint2) * 4);
    NiPoint2* pTexturesShadow = (NiPoint2*)FormHeap_Allocate(sizeof(NiPoint2) * 4);
    pTexturesMoon[0] = NiPoint2(0.0f, 0.0f);
    pTexturesMoon[1] = NiPoint2(0.0f, 1.0f);
    pTexturesMoon[2] = NiPoint2(1.0f, 0.0f);
    pTexturesMoon[3] = NiPoint2(1.0f, 1.0f);
    pTexturesShadow[0] = NiPoint2(0.0f, 0.0f);
    pTexturesShadow[1] = NiPoint2(0.0f, 1.0f);
    pTexturesShadow[2] = NiPoint2(1.0f, 0.0f);
    pTexturesShadow[3] = NiPoint2(1.0f, 1.0f);
    NiColorA* pColorsMoon = new NiColorA[4];
    NiColorA* pColorsShadow = new NiColorA[4];
    NiColorA defaultColor(1.0f, 0.0f, 0.0f, 1.0f);
    pColorsMoon[0] = defaultColor;
    pColorsMoon[1] = defaultColor;
    pColorsMoon[2] = defaultColor;
    pColorsMoon[3] = defaultColor;
    pColorsShadow[0] = defaultColor;
    pColorsShadow[1] = defaultColor;
    pColorsShadow[2] = defaultColor;
    pColorsShadow[3] = defaultColor;
    UInt16* sVertOrderMoon = (UInt16*)FormHeap_Allocate(sizeof(UInt16) * 6);
    UInt16* sVertOrderShadow = (UInt16*)FormHeap_Allocate(sizeof(UInt16) * 6);
    sVertOrderMoon[0] = 0; sVertOrderMoon[1] = 1; sVertOrderMoon[2] = 2;
    sVertOrderMoon[3] = 2; sVertOrderMoon[4] = 1; sVertOrderMoon[5] = 3;
    sVertOrderShadow[0] = 0; sVertOrderShadow[1] = 1; sVertOrderShadow[2] = 2;
    sVertOrderShadow[3] = 2; sVertOrderShadow[4] = 1; sVertOrderShadow[5] = 3;
    spMoonMesh = new NiTriShape(4, pVerticesMoon, pNormalsMoon, pColorsMoon, pTexturesMoon, 1, NiGeometryData::NBT_METHOD_NONE, 2, sVertOrderMoon);
    this->spMoonMesh->SetName("Moon Mesh");
    spMoonMesh->SetSelectiveUpdate(true);
    spShadowMesh = new NiTriShape(4, pVerticesShadow, pNormalsShadow, pColorsShadow, pTexturesShadow, 1, NiGeometryData::NBT_METHOD_NONE, 2, sVertOrderShadow);
    this->spShadowMesh->SetName("Shadow Mesh");
    spShadowMesh->SetSelectiveUpdate(true);

    {
        NiPointer<NiAlphaProperty> spAlpha = new NiAlphaProperty;
        spAlpha->SetAlphaBlending(true);
        spAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
        spAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_ONE);
        spAlpha->SetNoSorter(true);
        spMoonMesh->AttachProperty(spAlpha);
        spAlpha = 0;
    }

    if (Sky::GetInstance()->GetMode() == 3 || Sky::GetInstance()->GetMode() == 2)
    {
        SkyTaskCallback pf = 0;
        if (this == Sky::GetInstance()->GetMasser())
            pf = (SkyTaskCallback)Sky::SetDisplayMasserShadow;
        else if (this == Sky::GetInstance()->GetSecunda())
            pf = (SkyTaskCallback)Sky::SetDisplaySecundaShadow;
        Sky::BuildTexProperty(spShadowMesh, "Textures\\Sky\\MoonShadow.dds", pf, true);
        eUpdateMoonTexture = Moon::US_INITIALIZE;
    }

    spMoonNode = new NiNode(0);
    spShadowNode = new NiNode(0);
    this->spMoonNode->SetName("Moon Node");
    this->spShadowNode->SetName("Shadow Node");
    this->spMoonNode->SetSelectiveUpdate(true);
    this->spShadowNode->SetSelectiveUpdate(true);
    ((NiNode*)(NiAVObject*)this->spMoonNode)->AttachChild(spMoonMesh, true);
    ((NiNode*)(NiAVObject*)this->spShadowNode)->AttachChild(spShadowMesh, true);
    spRoot->AttachChild(this->spShadowNode, true);
    spRoot->AttachChild(this->spMoonNode, true);

    NiMatrix3 matrixMoon;
    matrixMoon.MakeXRotation(-1.5707964f);
    spMoonMesh->SetTranslate(0.0f, 512.0f, 0.0f);
    spMoonMesh->SetRotate(matrixMoon);
    spShadowMesh->SetTranslate(0.0f, 512.0f, 0.0f);
    spShadowMesh->SetRotate(matrixMoon);
    BSShaderManager::PrepareObject(spRoot, 0xA, 0, 1);

    BSShaderProperty* pkProp = (spMoonMesh->GetProperty(NiProperty::SHADE) == 0 ? 0 : ((BSShaderProperty*)(spMoonMesh->GetProperty(NiProperty::SHADE)))->GetShaderPropertyType() == 11) ? (BSShaderProperty*)spMoonMesh->GetProperty(NiProperty::SHADE) : 0;
    if (pkProp)
        static_cast<SkyShaderProperty*>(pkProp)->soType = SkyShaderProperty::SO_MOON;
    pkProp = (spShadowMesh->GetProperty(NiProperty::SHADE) == 0 ? 0 : ((BSShaderProperty*)(spShadowMesh->GetProperty(NiProperty::SHADE)))->GetShaderPropertyType() == 11) ? (BSShaderProperty*)spShadowMesh->GetProperty(NiProperty::SHADE) : 0;
    if (pkProp)
        static_cast<SkyShaderProperty*>(pkProp)->soType = SkyShaderProperty::SO_MOON_SHADOW;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
class Moon* Sky::GetMasser() const
{
    return pMasser;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
class Moon* Sky::GetSecunda() const
{
    return pSecunda;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
Stars* Sky::GetStars() const
{
    return pStars;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 TESClimate::GetMoonPhaseDays() const
{
    return ucData[5] & ~0xC0;
}
