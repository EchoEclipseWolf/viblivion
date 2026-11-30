// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/LightEffect.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShadowSceneNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/LightEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESLight.h"

// GLOBAL PC1.2.1 0x00B3C0B4 XB1.2.1 0x82AF1694 PC1.2 0x00B3C0B4 PC1.1 0x00AFF424 PC1.0 0x00AE5AF4 XB1.0 ?. Name src: OR PDB
SInt32 LightEffect::iLightCount;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00694AF0 XB1.2.1 0x8244DFC0 PC1.2 0x006946D0 PC1.1 0x0067DA70 PC1.0 0x0067DD90 XB1.0 ?.
void LightEffect::Start()
{
    if (GetTarget())
    {
        Actor* ptargetActor = this->pTarget->GetTargetAsActor();
        if (ptargetActor)
            AttachBestLightEffect(ptargetActor);
    }
}

// Keeps the light registered with the shadow scene.
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006943E0 XB1.2.1 0x8244E000 PC1.2 0x00693FC0 PC1.1 0x0067D540 PC1.0 0x0067D870 XB1.0 ?.
void LightEffect::Update(float afSecondsElapsed)
{
    if (spPointLight)
    {
        ShadowSceneNode* scene = BSShaderManager::GetShadowSceneNode(0);
        if (scene && !scene->GetLight(this->spPointLight))
            scene->AddLight(spPointLight, true);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00694B10 XB1.2.1 0x8244E070 PC1.2 0x006946F0 PC1.1 0x0067DA90 PC1.0 0x0067DDB0 XB1.0 ?.
void LightEffect::Finish()
{
    DetachLight();
    if (GetTarget())
    {
        Actor* ptargetActor = this->pTarget->GetTargetAsActor();
        if (ptargetActor)
            AttachBestLightEffect(ptargetActor);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00694AD0 XB1.2.1 0x8244DDE0 PC1.2 0x006946B0 PC1.1 0x0067D9E0 PC1.0 0x0067DD00 XB1.0 ?.
// FUNCTION PC1.2.1 0x006943C0 XB1.2.1 0x8244E6C8 PC1.2 0x00693FA0 PC1.1 0x0067D3E0 PC1.0 0x0067D710 XB1.0 ?.
void LightEffect::FinishInitLoadGame(Actor* apActor)
{
    ActiveEffect::FinishInitLoadGame(apActor);
    Start();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00694AB0 XB1.2.1 0x8244E708 PC1.2 0x00694690 PC1.1 0x0067D9C0 PC1.0 0x0067DCE0 XB1.0 ?.
void LightEffect::Revert(Actor* apActor)
{
    ActiveEffect::Revert(apActor);
    DetachLight();
}

// GLOBAL PC1.2.1 0x00B38008 XB1.2.1 ? PC1.2 0x00B38008 PC1.1 0x00AF7228 PC1.0 0x00ADE6C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMagicLightMaxCount;
// GLOBAL PC1.2.1 0x00B38020 XB1.2.1 ? PC1.2 0x00B38020 PC1.1 0x00AF72C0 PC1.0 0x00ADE428 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicLightRadiusBase;
// GLOBAL PC1.2.1 0x00B38010 XB1.2.1 ? PC1.2 0x00B38010 PC1.1 0x00AF7418 PC1.0 0x00ADE4D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicLightForwardOffset;
// GLOBAL PC1.2.1 0x00B38018 XB1.2.1 ? PC1.2 0x00B38018 PC1.1 0x00AF71D0 PC1.0 0x00ADE2F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicLightHeightOffset;
// GLOBAL PC1.2.1 0x00B37DB8 XB1.2.1 0x82A72D84 PC1.2 0x00B37DB8 PC1.1 0x00AF7400 PC1.0 0x00ADE338 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00694540 XB1.2.1 0x8244DE58 PC1.2 0x00694120 PC1.1 0x0067D490 PC1.0 0x0067D7C0 XB1.0 ?.
ActiveEffect* LightEffect::Copy()
{
    LightEffect* presult = new LightEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006945C0 XB1.2.1 0x8244DEF0 PC1.2 0x006941A0 PC1.1 0x0067D500 PC1.0 0x0067D830 XB1.0 ?.
void LightEffect::CopyData(ActiveEffect* apDestination)
{
    ActiveEffect::CopyData(apDestination);
    LightEffect* pdestination = dynamic_cast<LightEffect*>(apDestination);
    if (pdestination)
        pdestination->spPointLight = spPointLight;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00694420 XB1.2.1 ? PC1.2 0x00694000 PC1.1 0x0067D400 PC1.0 0x0067D730 XB1.0 ?.
LightEffect::LightEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : ActiveEffect(apCaster, apSpell, apEffect)
{
    spPointLight = 0;
}

// Gives the target actor a point light coloured and sized from the effect's light form, lifted to its head.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0075FA90 XB1.2.1 ? PC1.2 F0x0089CD80 PC1.1 F0x00470EF0 PC1.0 F0x006FF250 XB1.0 ?.
// FUNCTION PC1.2.1 0x00694600 XB1.2.1 0x8244E0C0 PC1.2 0x006941E0 PC1.1 - PC1.0 - XB1.0 ?.
void LightEffect::AttachLight()
{
    Actor* ptargetActor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    if (spPointLight || !ptargetActor)
        return;
    if (ptargetActor->GetSpellEffectLight() || LightEffect::iLightCount > iMagicLightMaxCount.uValue.i)
        return;
    TESObjectLIGH* plight = pEffect->GetEffectSetting()->GetLight();
    if (!plight)
    {
        Warning("Light Effect has no Light object associated with it. Use the editor to select a light in the Magic Effects window for the Light effect.");
        return;
    }
    this->spPointLight = new NiPointLight;
    {
        UInt32 ucolor = plight->GetData()->color;
        NiColor color;
        color.r = GetRValue(ucolor);
        color.g = GetGValue(ucolor);
        color.b = GetBValue(ucolor);
        color.r /= 255.0f;
        color.g /= 255.0f;
        color.b /= 255.0f;
        spPointLight->SetDiffuseColor(color);
    }
    {
        NiColor kSpec;
        float fradius = fMagnitude;
        kSpec.r = (fradius + fMagicLightRadiusBase.GetFloatPtr()[0]) * fMagicUnitsPerFoot.GetFloatPtr()[0];
        kSpec.g = 0.0f;
        kSpec.b = 0.0f;
        spPointLight->SetSpecularColor(kSpec);
    }
    spPointLight->SetDimmer(plight->GetFade());
    ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(0);
    if (pScene)
        pScene->AddLight(spPointLight, true);
    float ffront = (fMagicLightForwardOffset.GetFloatPtr()[0] + (double)ptargetActor->GetBoundMax().y) * ptargetActor->GetScale();
    spPointLight->SetTranslate(0.0f, ffront, (fMagicLightHeightOffset.GetFloatPtr()[0] + (double)ptargetActor->GetHeight()) * ptargetActor->GetScale());
    NiPointer<NiAVObject> pparent = ptargetActor->Get3D();
    ((NiNode*)(NiAVObject*)pparent)->AttachChild(spPointLight, true);
    ptargetActor->SetSpellEffectLight(spPointLight);
    LightEffect::iLightCount++;
}

// FUNCTION PC1.2.1 F0x00405070 XB1.2.1 ? PC1.2 F0x004711D0 PC1.1 F0x00404F80 PC1.0 F0x004924E0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006948B0 XB1.2.1 0x8244E428 PC1.2 0x00694490 PC1.1 0x0067D7E0 PC1.0 0x0067DB00 XB1.0 ?.
void LightEffect::DetachLight()
{
    Actor* ptargetActor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    if (!spPointLight)
        return;
    ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(0);
    if (pScene)
        pScene->RemoveLight(this->spPointLight);
    if (ptargetActor)
    {
        NiNode* pparent = (NiNode*)ptargetActor->Get3D();
        if (pparent)
            pparent->DetachChild(spPointLight);
        ptargetActor->KillLight(true);
    }
    spPointLight = 0;
    if (--LightEffect::iLightCount < 0)
        LightEffect::iLightCount = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00694A30 XB1.2.1 0x8244E640 PC1.2 0x00694610 PC1.1 0x0067D950 PC1.0 0x0067DC70 XB1.0 ?.
ActiveEffect* LightEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new LightEffect(apCaster, apSpell, apEffect);
}

// The game's destructor is the compiler-generated one (no vtable store before
// the member release); this helper only forces it to be emitted.
// FUNCTION PC1.2.1 0x006944C0 XB1.2.1 ? PC1.2 0x006940A0 PC1.1 0x0067DA00 PC1.0 0x0067DD20 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00694980 XB1.2.1 0x8244E530 PC1.2 0x00694560 PC1.1 0x0067D8B0 PC1.0 0x0067DBD0 XB1.0 ?.
void LightEffect::AttachBestLightEffect(MagicTarget* apTarget)
{
    if (!apTarget)
        return;
    LightEffect* pbestLightEffect = 0;
    BSSimpleList<ActiveEffect*>* plist = apTarget->GetActiveEffectList();
    while (plist && !plist->IsEmpty())
    {
        ActiveEffect* peffect = plist->m_item;
        if (peffect && peffect->GetEffectItem()->GetEffectSetting()->GetEffectID() == 'THGL' && !peffect->IsFinished())
        {
            LightEffect* plightEffect = dynamic_cast<LightEffect*>(peffect);
            if (pbestLightEffect && !(pbestLightEffect->fMagnitude < plightEffect->fMagnitude))
                plightEffect->DetachLight();
            else
            {
                if (pbestLightEffect)
                    pbestLightEffect->DetachLight();
                pbestLightEffect = plightEffect;
            }
        }
        plist = plist->m_pkNext;
    }
    if (pbestLightEffect)
        pbestLightEffect->AttachLight();
}

typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Static initializer registering the LightEffect factory.
// INIT PC1.2.1 0x009FEC30 XB1.2.1 0x82A0A918 PC1.2 0x009FE950 PC1.1 0x009D4E40 PC1.0 0x009C4590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0B8 XB1.2.1 ? PC1.2 0x00B3C0B8 PC1.1 0x00AFF428 PC1.0 0x00AE5AF8 XB1.0 ?. Name src: inferred
bool g_bLightEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::LIGHT, LightEffect::Instantiate);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
bool LightEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    return pActor != 0;
}
