// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStepFloatKey.h).
#ifndef NISTEPFLOATKEY_H
#define NISTEPFLOATKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"

// Type location src: OR PDB.
class NiStepFloatKey : public NiFloatKey
{
    NiDeclareAnimationStream;
public:
    // constuction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStepFloatKey();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStepFloatKey(float fTime, float fValue);
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiStepFloatKey::NiStepFloatKey()
{
}
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiStepFloatKey::NiStepFloatKey(float fTime, float fValue)
    :
    NiFloatKey(fTime,fValue)
{
}

#endif
