// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLinPosKey.h).
#ifndef NILINPOSKEY_H
#define NILINPOSKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"

// Type location src: OR PDB.
class NiLinPosKey : public NiPosKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLinPosKey ();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLinPosKey (float fTime, const NiPoint3& pos);
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinPosKey.inl"

#endif
