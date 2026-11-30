// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLinFloatKey.h).
#ifndef NILINFLOATKEY_H
#define NILINFLOATKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"

// Type location src: OR PDB.
class NiLinFloatKey : public NiFloatKey
{
    NiDeclareAnimationStream;
public:
    // constuction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLinFloatKey();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLinFloatKey(float fTime, float fValue);
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiLinFloatKey::NiLinFloatKey()
{
}
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiLinFloatKey::NiLinFloatKey(float fTime, float fValue)
    :
    NiFloatKey(fTime,fValue)
{
}

#endif
