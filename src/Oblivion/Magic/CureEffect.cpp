// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/CureEffect.cpp).
#include "Oblivion/Magic/CureEffect.h"
#include "Oblivion/Magic/MagicTarget.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006929C0 XB1.2.1 0x8244BC58 PC1.2 0x00692530 PC1.1 0x0067BC40 PC1.0 0x0067BEE0 XB1.0 ?.
ActiveEffect* CureEffect::Copy()
{
    CureEffect* presult;
    if (eEffectID == MagicSystem::NO_EFFECT)
        presult = new CureEffect(pCaster, pSpell, pEffect, eSpellType);
    else
        presult = new CureEffect(this->pCaster, this->pSpell, this->pEffect, eEffectID);
    CopyData(presult);
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00692AA0 XB1.2.1 0x8244BD30 PC1.2 0x00692610 PC1.1 0x0067BD10 PC1.0 0x0067BFB0 XB1.0 ?.
void CureEffect::Start()
{
    if (eEffectID == MagicSystem::NO_EFFECT)
        pTarget->Dispel(eSpellType);
    else
        this->pTarget->Dispel(eEffectID, (MagicCaster*)0);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A3680 XB1.2.1 ? PC1.2 F0x00693A30 PC1.1 F0x0068B120 PC1.0 F0x0068CBF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00692940 XB1.2.1 ? PC1.2 0x006924B0 PC1.1 0x0067BBC0 PC1.0 0x0067BE60 XB1.0 ?.
CureEffect::CureEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect, MagicSystem::SpellType aeSpellType)
    : ActiveEffect(apCaster, apSpell, apEffect)
{
    eEffectID = MagicSystem::NO_EFFECT;
    eSpellType = (MagicSystem::SpellType)aeSpellType;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00692980 XB1.2.1 ? PC1.2 0x006924F0 PC1.1 0x0067BC00 PC1.0 0x0067BEA0 XB1.0 ?.
CureEffect::CureEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect, MagicSystem::EffectID aeEffectID)
    : ActiveEffect(apCaster, apSpell, apEffect)
{
    eEffectID = (MagicSystem::EffectID)aeEffectID;
    eSpellType = MagicSystem::SPELL;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
bool CureEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    return pActor != 0;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
CureEffect::~CureEffect()
{
}
