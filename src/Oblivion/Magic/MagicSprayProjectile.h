// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicSprayProjectile.h).
#ifndef OBLIVION_MAGICSPRAYPROJECTILE_H
#define OBLIVION_MAGICSPRAYPROJECTILE_H

#include "Oblivion/Magic/MagicProjectile.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS MagicSprayProjectile. Name src: EXE
class MagicSprayProjectile : public MagicProjectile
{
public:
    // FUNCTION PC1.2.1 F0x0069FA60 XB1.2.1 ? PC1.2 F0x0069F630 PC1.1 0x0068A160 PC1.0 0x0068A490 XB1.0 ?.
    virtual ~MagicSprayProjectile();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1CA0 XB1.2.1 ? PC1.2 0x006A1880 PC1.1 0x0068A0A0 PC1.0 0x0068A3D0 XB1.0 ?.
    MagicSprayProjectile(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apDominantEffect,
        EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation);
};

#endif
