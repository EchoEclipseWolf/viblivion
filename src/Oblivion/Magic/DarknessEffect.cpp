// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DarknessEffect.cpp).
#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/DarknessEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "BSShader/BSShaderManager.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00692D80 XB1.2.1 0x8244C0B0 PC1.2 0x006928F0 PC1.1 0x0067BFC0 PC1.0 0x0067C260 XB1.0 ?.
void DarknessEffect::Revert(Actor* apActor)
{
    ActiveEffect::Revert(apActor);
    if (apActor->m_spData3D)
        BSShaderManager::RecursiveSetForcedDarkness((NiNode*)(NiAVObject*)apActor->m_spData3D, 1.0f);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00692AD0 XB1.2.1 0x8244BD58 PC1.2 0x00692640 PC1.1 0x0067BE70 PC1.0 0x0067C110 XB1.0 ?.
ActiveEffect* DarknessEffect::Copy()
{
    DarknessEffect* presult = new DarknessEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00692B60 XB1.2.1 0x8244BDE8 PC1.2 0x006926D0 PC1.1 0x0067BD40 PC1.0 0x0067BFE0 XB1.0 ?.
void DarknessEffect::Start()
{
    Actor* ptargetActor;
    if (GetTarget())
        ptargetActor = this->pTarget->GetTargetAsActor();
    else
        ptargetActor = 0;
    ValueModifierEffect::Start();
    if (ptargetActor && ptargetActor->Get3D())
    {
        float fnewDarkness = 1.0f - ptargetActor->GetActorFloatValue(ActorValue::DARKNESS) / 100.0f;
        if (fnewDarkness < 0.0f)
            fnewDarkness = 0.0f;
        else if (fnewDarkness > 1.0f)
            fnewDarkness = 1.0f;
        BSShaderManager::RecursiveSetForcedDarkness((NiNode*)ptargetActor->Get3D(), fnewDarkness);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00692C00 XB1.2.1 0x8244BED8 PC1.2 0x00692770 PC1.1 0x0067BDE0 PC1.0 0x0067C080 XB1.0 ?.
void DarknessEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (!GetTarget())
        return;
    Actor* ptargetActor = this->pTarget->GetTargetAsActor();
    if (ptargetActor && ptargetActor->Get3D())
    {
        float value = 1.0f - ptargetActor->GetActorFloatValue(ActorValue::DARKNESS) / 100.0f;
        if (value < 0.0f)
            value = 0.0f;
        else if (value > 1.0f)
            value = 1.0f;
        BSShaderManager::RecursiveSetForcedDarkness((NiNode*)ptargetActor->Get3D(), value);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00692D00 XB1.2.1 0x8244C020 PC1.2 0x00692870 PC1.1 0x0067BF50 PC1.0 0x0067C1F0 XB1.0 ?.
void DarknessEffect::FinishInitLoadGame(Actor* apActor)
{
    ValueModifierEffect::FinishInitLoadGame(apActor);
    float fnewDarkness = 1.0f - apActor->GetActorFloatValue(ActorValue::DARKNESS) / 100.0f;
    if (fnewDarkness < 0.0f)
        fnewDarkness = 0.0f;
    else if (fnewDarkness > 1.0f)
        fnewDarkness = 1.0f;
    if (apActor->m_spData3D)
        BSShaderManager::RecursiveSetForcedDarkness((NiNode*)(NiAVObject*)apActor->m_spData3D, fnewDarkness);
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00692C90 XB1.2.1 0x8244BFB0 PC1.2 0x00692800 PC1.1 0x0067BEF0 PC1.0 0x0067C190 XB1.0 ?.
ActiveEffect* DarknessEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new DarknessEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the Darkness effect factory.
// INIT PC1.2.1 0x009FEB30 XB1.2.1 0x82A0A6D8 PC1.2 0x009FE850 PC1.1 0x009D4240 PC1.0 0x009C3990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0A9 XB1.2.1 ? PC1.2 0x00B3C0A9 PC1.1 0x00AFF180 PC1.0 0x00AE5850 XB1.0 ?. Name src: inferred
bool g_bDarknessEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::DARKNESS, DarknessEffect::Instantiate);

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline int IsLightingShaderType(BSShaderProperty* apProperty)
{
    return (SInt32)apProperty->GetShaderPropertyType() >= 1 && (SInt32)apProperty->GetShaderPropertyType() <= 10;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 F0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
void DarknessEffect::CopyData(ActiveEffect* apDestination)
{
    ValueModifierEffect::CopyData(apDestination);
}
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
bool DarknessEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    return pActor != 0;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
DarknessEffect::~DarknessEffect()
{
}
