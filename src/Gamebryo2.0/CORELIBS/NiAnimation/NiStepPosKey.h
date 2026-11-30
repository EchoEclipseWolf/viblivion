// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStepPosKey.h).
#ifndef NISTEPPOSKEY_H
#define NISTEPPOSKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"

// Type location src: OR PDB.
class NiStepPosKey : public NiPosKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStepPosKey ();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStepPosKey (float fTime, const NiPoint3& pos);
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiStepPosKey::NiStepPosKey ()
{
}
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiStepPosKey::NiStepPosKey (float fTime, const NiPoint3& pos)
    :
    NiPosKey(fTime,pos)
{
}
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiStepPosKey::Equal(const NiAnimationKey& key0, 
    const NiAnimationKey& key1)
{
    return NiPosKey::Equal(key0,key1);
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiStepPosKey::FillDerivedVals (NiAnimationKey*, UInt32,
    UInt8)
{
    // no derived values to fill in
}

#endif
