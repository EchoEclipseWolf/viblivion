// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ScriptEffect.cpp).
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ScriptEffect.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A4420 XB1.2.1 ? PC1.2 0x006A3FC0 PC1.1 0x0068C4D0 PC1.0 0x0068C700 XB1.0 ?.
ScriptEffect::ScriptEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : ActiveEffect(apCaster, apSpell, apEffect)
{
    pScript = apEffect->GetScript();
    pEffectLocals = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A44A0 XB1.2.1 0x82461B00 PC1.2 0x006A4040 PC1.1 0x0068C540 PC1.0 0x0068C770 XB1.0 ?.
ActiveEffect* ScriptEffect::Copy()
{
    ScriptEffect* presult = new ScriptEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4520 XB1.2.1 0x82461B90 PC1.2 0x006A40C0 PC1.1 0x0068C5B0 PC1.0 0x0068C7E0 XB1.0 ?.
void ScriptEffect::CopyData(ActiveEffect* apDestination)
{
    ActiveEffect::CopyData(apDestination);
    ScriptEffect* pse = dynamic_cast<ScriptEffect*>(apDestination);
    if (pse)
    {
        pse->pScript = pScript;
        pse->pEffectLocals = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A45F0 XB1.2.1 0x82461C60 PC1.2 0x006A4190 PC1.1 0x0068C5F0 PC1.0 0x0068C820 XB1.0 ?.
void ScriptEffect::Start()
{
    if (pScript)
    {
        pEffectLocals = this->pScript->CloneLocals();
        this->pScript->RunScriptEffectStart(pTarget->GetTargetStatsObject(), this->pEffectLocals);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A4620 XB1.2.1 0x82461CE8 PC1.2 0x006A41C0 PC1.1 0x0068C620 PC1.0 0x0068C850 XB1.0 ?.
void ScriptEffect::Finish()
{
    if (pScript)
    {
        if (!pSaveLoadGame->GetSaveGameLoading() || pSaveLoadGame->GetIniting())
            this->pScript->RunScriptEffectFinish(pTarget->GetTargetStatsObject(), pEffectLocals);
    }
    if (this->pEffectLocals)
    {
        delete pEffectLocals;
        pEffectLocals = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A4680 XB1.2.1 0x82461DA8 PC1.2 0x006A4220 PC1.1 0x0068C680 PC1.0 0x0068C8B0 XB1.0 ?.
void ScriptEffect::Update(float afSecondsElapsed)
{
    if (pScript)
        this->pScript->RunScriptEffectUpdate(pTarget->GetTargetStatsObject(), pEffectLocals, afSecondsElapsed);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A46B0 XB1.2.1 0x82461E20 PC1.2 0x006A4250 PC1.1 0x0068C6B0 PC1.0 0x0068C8E0 XB1.0 ?.
UInt16 ScriptEffect::GetSaveSize(Actor* apActor)
{
    UInt16 isize = ActiveEffect::GetSaveSize(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
        isize += 2;
    if (pEffectLocals)
        isize += this->pEffectLocals->GetSaveSize();
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4700 XB1.2.1 0x82461EA0 PC1.2 0x006A42A0 PC1.1 0x0068C6F0 PC1.0 0x0068C920 XB1.0 ?.
void ScriptEffect::SaveGame(Actor* apActor)
{
    ActiveEffect::SaveGame(apActor);
    UInt16 isize = 0;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
    {
        if (pEffectLocals)
            isize = pEffectLocals->GetSaveSize();
        pSaveLoadGame->SaveGameData(&isize, 2);
    }
    if (pSaveLoadGame->GetCurrentVersion() < 0x2A)
        isize = 1;
    if (isize)
        pEffectLocals->SaveGame();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4780 XB1.2.1 0x82461F48 PC1.2 0x006A4320 PC1.1 0x0068C770 PC1.0 0x0068C9A0 XB1.0 ?.
void ScriptEffect::LoadGame(Actor* apActor)
{
    ActiveEffect::LoadGame(apActor);
    UInt16 isize = 0;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
        pSaveLoadGame->LoadGameData(&isize, 2);
    if (pSaveLoadGame->GetCurrentVersion() < 0x2A)
        isize = 1;
    if (isize)
    {
        if (!pEffectLocals && pScript)
            pEffectLocals = pScript->CloneLocals();
        if (this->pEffectLocals)
            pEffectLocals->LoadGame();
        else if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
            pSaveLoadGame->AdvanceBuffer(isize);
        else
        {
            ScriptLocals discarded;
            discarded.LoadGame();
        }
    }
}

// FUNCTION PC1.2.1 0x006A4580 XB1.2.1 0x825EDC30 PC1.2 0x006A4120 PC1.1 0x0068C820 PC1.0 0x0068CA50 XB1.0 ?.
ScriptEffect::~ScriptEffect()
{
    delete pEffectLocals;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A4810 XB1.2.1 0x82461A80 PC1.2 0x006A43B0 PC1.1 0x0068C890 PC1.0 0x0068CAC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006A4560 XB1.2.1 0x82461FF8 PC1.2 0x006A4100 PC1.1 0x0068C800 PC1.0 0x0068CA30 XB1.0 ?.
void ScriptEffect::Revert(Actor* apActor)
{
    ActiveEffect::Revert(apActor);
    if (pEffectLocals)
        pEffectLocals->Revert();
}

