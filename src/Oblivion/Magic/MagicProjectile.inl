// File src: inferred.
#ifndef OBLIVION_MAGIC_MAGICPROJECTILE_INL
#define OBLIVION_MAGIC_MAGICPROJECTILE_INL

#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void MagicProjectile::AddTrackedProjectile(const float& afMult)
{
    MagicCaster* caster = pCaster;
    if ((caster ? (TESObjectREFR*)caster->GetCasterStatsObject() : 0) != pPlayer)
        fProjectileTracker += afMult;
}

#endif
