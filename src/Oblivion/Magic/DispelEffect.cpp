// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DispelEffect.cpp).
#include "Oblivion/AI/Character.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DispelEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Settings/Setting.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006939A0 XB1.2.1 0x8244D098 PC1.2 0x00693540 PC1.1 0x0067CAB0 PC1.0 0x0067CDA0 XB1.0 ?.
ActiveEffect* DispelEffect::Copy()
{
    DispelEffect* presult = new DispelEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A8A90 XB1.2.1 ? PC1.2 F0x006A4820 PC1.1 F0x0068E620 PC1.0 F0x0068E880 XB1.0 ?.
void DispelEffect::CopyData(ActiveEffect* apDestination)
{
    ActiveEffect::CopyData(apDestination);
}

// GLOBAL PC1.2.1 0x00B380D8 XB1.2.1 0x82A730A4 PC1.2 0x00B380D8 PC1.1 0x00AF7470 PC1.0 0x00ADE400 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicDispelMagnitudeMult;

// Dispels the target's spell effects that cost no more than the scaled magnitude.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00693AA0 XB1.2.1 0x8244D128 PC1.2 0x00693670 PC1.1 0x0067CB90 PC1.0 0x0067CE80 XB1.0 ?.
void DispelEffect::Start()
{
    BSSimpleList<ActiveEffect*>* plist = pTarget->GetActiveEffectList();
    bool self = pEffect->data.iRange == MagicSystem::SELF;
    Actor* pcasterActor = GetCaster() ? pCaster->GetCasterAsActor() : 0;
    if (!plist)
        return;
    do
    {
        BSSimpleList<ActiveEffect*>* pnext = plist->m_pkNext;
        if (!pnext && !plist->m_item)
            break;
        ActiveEffect* peffect = plist->m_item;
        if (peffect && peffect != this)
        {
            MagicItem* pspell = peffect->GetSpell();
            if (!pspell->GetSpellType())
            {
                float power = fMagnitude;
                if (pspell->GetCost(self ? pcasterActor : 0) <= fMagicDispelMagnitudeMult.uValue.f * power)
                    peffect->Dispel(false);
            }
        }
        plist = pnext;
    } while (plist);
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00693A30 XB1.2.1 0x8244D250 PC1.2 0x00693600 PC1.1 0x0067CB30 PC1.0 0x0067CE20 XB1.0 ?.
ActiveEffect* DispelEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new DispelEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the Dispel effect factory.
// INIT PC1.2.1 0x009FEBD0 XB1.2.1 0x82A0A840 PC1.2 0x009FE8F0 PC1.1 0x009D49C0 PC1.0 0x009C4110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0AF XB1.2.1 ? PC1.2 0x00B3C0AF PC1.1 0x00AFF348 PC1.0 0x00AE5A18 XB1.0 ?. Name src: inferred
bool g_bDispelEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::DISPEL, DispelEffect::Instantiate);

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
DispelEffect::~DispelEffect()
{
}
