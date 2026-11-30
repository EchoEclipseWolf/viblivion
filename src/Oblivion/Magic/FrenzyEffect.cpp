// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/FrenzyEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/Magic/CommandHumanoidEffect.h"
#include "Oblivion/Magic/FrenzyEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/TESSaveLoadGame.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00693BB0 XB1.2.1 0x8244D2C0 PC1.2 0x00693780 PC1.1 0x0067CD70 PC1.0 0x0067D070 XB1.0 ?.
ActiveEffect* FrenzyEffect::Copy()
{
    FrenzyEffect* presult = new FrenzyEffect(pCaster, pSpell, pEffect);
    presult->bStartedInCombat = bStartedInCombat;
    CopyData(presult);
    return presult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00693C40 XB1.2.1 0x8244D360 PC1.2 0x00693810 PC1.1 0x0067CC40 PC1.0 0x0067CF30 XB1.0 ?.
bool FrenzyEffect::CheckTarget(MagicTarget* apTarget)
{
    Character* pactor = dynamic_cast<Character*>(apTarget);
    if (pactor && !pactor->IsDead(false) && !pactor->IsDying())
    {
        float fMagnitude = this->fMagnitude;
        if (MagicFormulas::CheckTargetLevelMagnitude(pactor->GetLevel(), fMagnitude))
            return true;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00693CC0 XB1.2.1 0x8244D440 PC1.2 0x00693890 PC1.1 0x0067CCC0 PC1.0 0x0067CFB0 XB1.0 ?.
void FrenzyEffect::Start()
{
    ValueModifierEffect::Start();
    Actor* ptargetActor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    Actor* pcasterActor = GetCaster() ? pCaster->GetCasterAsActor() : 0;
    if (ptargetActor && pcasterActor && ptargetActor->IsInCombat(true))
        bStartedInCombat = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00693D10 XB1.2.1 0x8244D4E8 PC1.2 0x006938E0 PC1.1 0x0067CDF0 PC1.0 0x0067D0F0 XB1.0 ?.
void FrenzyEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (bStartedInCombat || !GetTarget())
        return;
    Actor* targetActor = this->pTarget->GetTargetAsActor();
    if (!targetActor || !targetActor->IsInCombat(true))
        return;
    targetActor->StopCombat(0);
    ReferenceProcessList* pRefItem = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
    for (BSSimpleList<MobileObject*>* pmobList = pRefItem->GetHead(); pmobList; )
    {
        MobileObject* pmob = pmobList->m_item;
        Actor* ptargetActor = (Actor*)pmob;
        Actor* other = ptargetActor;
        pmobList = pmobList->m_pkNext;
        if (other == targetActor || !other || !other->IsActor())
            continue;
        other->RemoveFleeTarget(targetActor);
        if (other->IsInCombat(true))
            other->StopCombat(targetActor);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00693B50 XB1.2.1 0x8244D670 PC1.2 0x00693720 PC1.1 0x0067CD10 PC1.0 0x0067D010 XB1.0 ?.
void FrenzyEffect::SaveGame(Actor* apActor)
{
    ActiveEffect::SaveGame(apActor);
    pSaveLoadGame->SaveGameData(&bStartedInCombat, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00693B80 XB1.2.1 0x8244D6B0 PC1.2 0x00693750 PC1.1 0x0067CD40 PC1.0 0x0067D040 XB1.0 ?.
void FrenzyEffect::LoadGame(Actor* apActor)
{
    ActiveEffect::LoadGame(apActor);
    pSaveLoadGame->LoadGameData(&bStartedInCombat, 1);
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00693DD0 XB1.2.1 0x8244D5F8 PC1.2 0x006939A0 PC1.1 0x0067CEA0 PC1.0 0x0067D1A0 XB1.0 ?.
ActiveEffect* FrenzyEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new FrenzyEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the Frenzy effect factory.
// INIT PC1.2.1 0x009FEBF0 XB1.2.1 0x82A0A888 PC1.2 0x009FE910 PC1.1 0x009D4B40 PC1.0 0x009C4290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0B0 XB1.2.1 ? PC1.2 0x00B3C0B0 PC1.1 0x00AFF36C PC1.0 0x00AE5A3C XB1.0 ?. Name src: inferred
bool g_bFrenzyEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::FRENZY, FrenzyEffect::Instantiate);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A7FC0 XB1.2.1 ? PC1.2 F0x006A7B70 PC1.1 F0x0067C2C0 PC1.0 0x0067D000 XB1.0 ?.
UInt16 FrenzyEffect::GetSaveSize(Actor* apActor)
{
    UInt16 size = ActiveEffect::GetSaveSize(apActor);
    size += 1;
    return size;
}
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
bool FrenzyEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool bresult = ActiveEffect::CheckDeletedCaster(apCaster);
    if (bresult)
        Dispel(true);
    return bresult;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
FrenzyEffect::~FrenzyEffect()
{
}
