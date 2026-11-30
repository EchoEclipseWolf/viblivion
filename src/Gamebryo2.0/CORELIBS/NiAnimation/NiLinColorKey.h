// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLinColorKey.h).
#ifndef NILINCOLORKEY_H
#define NILINCOLORKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.h"

// Type location src: OR PDB.
class NiLinColorKey : public NiColorKey
{
    NiDeclareAnimationStream;
public:
    // construction
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLinColorKey ();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLinColorKey (float fTime, const NiColorA& color);
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinColorKey.inl"

#endif
