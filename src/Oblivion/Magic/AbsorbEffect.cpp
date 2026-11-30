// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/AbsorbEffect.cpp).
#include "BSShader/BoltShader.h"
#include "BSShader/BoltShaderProperty.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/Magic/AbsorbEffect.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "TESShared/Animation.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESObjectCELL.h"
extern SettingT<GameSettingCollection> fAbsorbBoltsRadiusStrength;
extern SettingT<GameSettingCollection> fAbsorbSegmentLength;
extern SettingT<GameSettingCollection> fAbsorbSegmentVariance;
extern SettingT<GameSettingCollection> fAbsorbTortuosityVariance;
extern SettingT<GameSettingCollection> fAbsorbBoltSmallWidth;
extern SettingT<GameSettingCollection> fAbsorbBoltGrowWidth;
extern SettingT<GameSettingCollection> iAbsorbNumBolts;
extern SettingT<GameSettingCollection> fAbsorbCoreColorR;
extern SettingT<GameSettingCollection> fAbsorbCoreColorG;
extern SettingT<GameSettingCollection> fAbsorbCoreColorB;
extern SettingT<GameSettingCollection> fAbsorbGlowColorR;
extern SettingT<GameSettingCollection> fAbsorbGlowColorG;
extern SettingT<GameSettingCollection> fAbsorbGlowColorB;

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0068CD90 XB1.2.1 0x824445B0 PC1.2 0x0068C780 PC1.1 0x00676180 PC1.0 0x006764A0 XB1.0 ?.
AbsorbEffect::AbsorbEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : ValueModifierEffect(apCaster, apSpell, apEffect)
{
    spBoltProperty = 0;
    spBoltNode = 0;
    spTarget = 0;
    spSource = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068D030 XB1.2.1 0x824447B0 PC1.2 0x0068CA20 PC1.1 0x00676400 PC1.0 0x00676720 XB1.0 ?.
ActiveEffect* AbsorbEffect::Copy()
{
    AbsorbEffect* presult = new AbsorbEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068D740 XB1.2.1 0x82444840 PC1.2 0x0068D130 PC1.1 0x006769C0 PC1.0 0x00676CE0 XB1.0 ?.
void AbsorbEffect::Start()
{
    ValueModifierEffect::Start();
    if ((pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER)) || fDuration == 0.0f)
    {
        Actor* pActor = GetCaster() ? GetCaster()->GetCasterAsActor() : 0;
        ModifyActorValue(pActor, -fMagnitude);
    }
    ShowAttributeReductionMessage();
    Start3D();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068D2A0 XB1.2.1 0x82444B90 PC1.2 0x0068CC90 PC1.1 0x00676470 PC1.0 0x00676790 XB1.0 ?.
void AbsorbEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER))
    {
        Actor* pActor = GetCaster() ? pCaster->GetCasterAsActor() : 0;
        float fmagnitude = fMagnitude;
        fmagnitude = CheckAdjustNoNegativeMagnitude(fmagnitude);
        ModifyActorValue(pActor, fmagnitude);
    }
    BoltShader::Stop(spBoltNode, spBoltProperty);
    if (spBoltNode)
    {
        NiNode* pparent = spBoltNode->GetParent();
        if (pparent)
            pparent->DetachChild(spBoltNode);
        spBoltNode = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068D700 XB1.2.1 0x824451A0 PC1.2 0x0068D0F0 PC1.1 0x00676980 PC1.0 0x00676CA0 XB1.0 ?.
void AbsorbEffect::FinishInitLoadGame(Actor* apActor)
{
    ValueModifierEffect::FinishInitLoadGame(apActor);
    Start3D();
}

// GLOBAL PC1.2.1 0x00B37E70 XB1.2.1 ? PC1.2 0x00B37E70 PC1.1 0x00AF74F0 PC1.0 0x00ADE5D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicAbsorbDistanceReachMult;

// FUNCTION PC1.2.1 0x0068CEA0 XB1.2.1 0x824446B8 PC1.2 0x0068C890 PC1.1 0x00676280 PC1.0 0x006765A0 XB1.0 ?.
AbsorbEffect::~AbsorbEffect()
{
    BoltShader::Stop(spBoltNode, spBoltProperty);
    spBoltProperty = 0;
    if (spBoltNode)
    {
        NiNode* pparent = spBoltNode->GetParent();
        if (pparent)
            pparent->DetachChild(spBoltNode);
        spBoltNode = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068D0B0 XB1.2.1 0x824448D8 PC1.2 0x0068CAA0 PC1.1 0x00676A20 PC1.0 0x00676D40 XB1.0 ?.
void AbsorbEffect::Update(float afSecondsElapsed)
{
    ValueModifierEffect::Update(afSecondsElapsed);
    Actor* pcaster = GetCaster() ? pCaster->GetCasterAsActor() : 0;
    Actor* ptarget = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    if (!(pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER)) && fDuration > 0.0f)
    {
        if (GetActorValue() == ActorValue::FATIGUE)
        {
            if (ptarget && (float)ptarget->GetActorValue(GetActorValue()) < 0.0f && ptarget->IsKnockedOut())
                Dispel(false);
        }
        else if (ptarget && (float)ptarget->GetActorValue(GetActorValue()) <= 0.0f)
            Dispel(false);
        if (!bFinished)
        {
            ModifyActorValue(pcaster, (-fMagnitude * afSecondsElapsed));
        }
    }
    if (this->bFinished || !ptarget || !ptarget->Get3D() || ptarget->IsDead(false) || !pcaster
        || !pcaster->Get3D() || pcaster->IsDead(false))
        Dispel(false);
    else
    {
        float fdistance = pcaster->GetDistanceFromReference(ptarget, false);
        if (fdistance > CombatFormulas::CalcWeaponReach(*fMagicAbsorbDistanceReachMult.GetFloatPtr()))
            Dispel(false);
        else
        {
            DetectionState* pstate;
            if (pcaster->GetCurrentAIProcess() && (pstate = pcaster->GetCurrentAIProcess()->GetDetectionState(ptarget)) != 0 && !pstate->bLineofSight)
                Dispel(false);
        }
    }
    if (!bFinished)
        Update3D(afSecondsElapsed);
}

// GLOBAL PC1.2.1 0x00B3C0A4 XB1.2.1 ? PC1.2 0x00B3C0A4 PC1.1 0x00AFECFC PC1.0 0x00AE5424 XB1.0 ?. Name src: inferred
bool g_bAbsorbBoltDisabled;
extern SettingT<GameSettingCollection> fAbsorbMoveSpeed;

// Aims the absorb bolt from the caster to the target.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0068CC50 XB1.2.1 0x82445050 PC1.2 0x0068C640 PC1.1 0x00676890 PC1.0 0x00676BB0 XB1.0 ?.
void AbsorbEffect::Update3D(float afDelta)
{
    if (!spSource || !spTarget || !spBoltNode || !spBoltProperty || g_bAbsorbBoltDisabled)
        return;
    NiPoint3 sourceLoc = ((NiAVObject*)(NiObject*)spSource)->GetWorldTransform().m_Translate;
    spBoltNode->SetTranslate(sourceLoc);
    const NiPoint3& kTo = ((NiAVObject*)(NiObject*)spTarget)->GetWorldTransform().m_Translate;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fDx = kTo.x - sourceLoc.x;
    float fDy = kTo.y - sourceLoc.y;
    float fDx2 = fDx * fDx;
    float fLength = sqrtf(fDx2 + fDy * fDy);
    float fHeight = kTo.z - sourceLoc.z;
    float fPitch = atan2(fHeight, fLength);
    float fYaw = atan2(fDx, fDy);
#else
    NiPoint3 kFlat;
    kFlat.x = kTo.x - sourceLoc.x;
    kFlat.y = kTo.y - sourceLoc.y;
    kFlat.z = 0.0f;
    float fLength = kFlat.Length();
    float fHeight = kTo.z - sourceLoc.z;
    float fPitch = atan2(fHeight, fLength);
    float fYaw = atan2(kFlat.x, kFlat.y);
#endif
    NiMatrix3 rot;
    rot.FromEulerAnglesZYX(fYaw, 0.0f, -fPitch);
    spBoltNode->SetRotate(rot);
    spBoltProperty->UpdateAndMoveBolt(afDelta, fLength, *fAbsorbMoveSpeed.GetFloatPtr(), 0);
}

extern SettingT<GameSettingCollection> fAbsorbBoltsRadius;

// Absorb bolt node attached to the caster's cell group: a lightning effect from the target's spine to the caster's spine.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068D380 XB1.2.1 0x82444C70 PC1.2 0x0068CD70 PC1.1 0x00676540 PC1.0 0x00676860 XB1.0 ?.
void AbsorbEffect::Start3D()
{
    spBoltNode = new NiNode(0);
    BSXFlags* pextra = (BSXFlags*)spBoltNode->GetExtraData(BSXFlags::pTag);
    if (!pextra)
    {
        pextra = new BSXFlags;
        spBoltNode->AddExtraData(BSXFlags::pTag, pextra);
    }
    pextra->SetValue(pextra->GetValue() | 1);
    MagicTarget* ptarget = this->pTarget;
    TESObjectREFR* pTargetRef = GetTarget() ? ptarget->GetTargetStatsObject() : 0;
    MagicCaster* pcaster = this->pCaster;
    TESObjectREFR* pCasterRef = GetCaster() ? (TESObjectREFR*)pcaster->GetCasterStatsObject() : 0;
    if (!pTargetRef || !pCasterRef)
        return;
    NiNode* pparentNode = (NiNode*)pTargetRef->GetParentCell()->QuadNodeChild(
        pTargetRef->GetParentCell()->GetQuadForRef(pTargetRef), TESObjectCELL::QNC_ACTIVE);
    pparentNode->AttachChild((NiNode*)(NiAVObject*)spBoltNode, true);
    spBoltProperty = 0;
    spBoltProperty = BoltShader::Start((NiNode*)(NiAVObject*)spBoltNode, true);
    Animation* panim = pCasterRef->GetAnimation();
    if (panim)
    {
        spSource = panim->GetControllerManager()->GetObjectPalette()->GetAVObject("Bip01 Spine1");
        if (spSource == 0)
            spSource = pTargetRef->Get3D();
    }
    panim = pTargetRef->GetAnimation();
    if (panim)
    {
        spTarget = panim->GetControllerManager()->GetObjectPalette()->GetAVObject("Bip01 Spine1");
        if (spTarget == 0)
            spTarget = pCasterRef->Get3D();
    }
    BoltShaderProperty* pBolt = spBoltProperty;
    if (!spBoltProperty)
        return;
    pBolt->fBoltsRadius = fAbsorbBoltsRadius.uValue.f;
    spBoltProperty->fBoltsRadiusStrength = fAbsorbBoltsRadiusStrength.uValue.f;
    spBoltProperty->fSegmentLength = fAbsorbSegmentLength.uValue.f;
    spBoltProperty->fSegmentVariance = fAbsorbSegmentVariance.uValue.f;
    spBoltProperty->fSubSegmentVariance = fAbsorbTortuosityVariance.uValue.f;
    spBoltProperty->fBoltSmallWidth = fAbsorbBoltSmallWidth.uValue.f;
    spBoltProperty->fBoltGrowWidth = fAbsorbBoltGrowWidth.uValue.f;
    spBoltProperty->iNumBolts = iAbsorbNumBolts.uValue.u;
    spBoltProperty->CoreColor = NiColorA(fAbsorbCoreColorR.uValue.f, fAbsorbCoreColorG.uValue.f, fAbsorbCoreColorB.uValue.f, 1.0f);
    spBoltProperty->GlowColor = NiColorA(fAbsorbGlowColorR.uValue.f, fAbsorbGlowColorG.uValue.f, fAbsorbGlowColorB.uValue.f, 1.0f);
    spBoltProperty->bMoving = 0;
    spBoltProperty->bStartFromPoint = 1;
    spBoltProperty->InitSegmentData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
bool AbsorbEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool bresult = ActiveEffect::CheckDeletedCaster(apCaster);
    if (bresult)
        Dispel(true);
    return bresult;
}

