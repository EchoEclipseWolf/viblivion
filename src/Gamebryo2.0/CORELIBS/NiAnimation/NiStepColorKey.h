// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStepColorKey.h).
#ifndef NISTEPCOLORKEY_H
#define NISTEPCOLORKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.h"

// Type location src: OR PDB.
class NiStepColorKey : public NiColorKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C1F90 XB1.2.1 ? PC1.2 0x0095A010 PC1.1 0x006EC2E0 PC1.0 0x006EF560 XB1.0 ?.
    NiStepColorKey ();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStepColorKey (float fTime, const NiColorA& color);
};

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1F90 XB1.2.1 ? PC1.2 0x0095A010 PC1.1 0x006EC2E0 PC1.0 0x006EF560 XB1.0 ?.
inline NiStepColorKey::NiStepColorKey ()
{
}
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiStepColorKey::NiStepColorKey (float fTime, const NiColorA& color)
    :
    NiColorKey(fTime,color)
{
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1FB0 XB1.2.1 ? PC1.2 0x0095DDB0 PC1.1 0x006EC2F0 PC1.0 0x006F0180 XB1.0 ?.
inline bool NiStepColorKey::Equal (const NiAnimationKey& key0,
    const NiAnimationKey& key1)
{
    return NiColorKey::Equal(key0,key1);
}

#endif
