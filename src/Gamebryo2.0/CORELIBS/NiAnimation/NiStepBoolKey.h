// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStepBoolKey.h).
#ifndef NISTEPBOOLKEY_H
#define NISTEPBOOLKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolKey.h"

// Type location src: OR PDB.
class NiStepBoolKey : public NiBoolKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStepBoolKey ();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStepBoolKey (float fTime, const bool bBool);
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepBoolKey.inl"

#endif
