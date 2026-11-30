// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESIcon.h).
#ifndef TESSHARED_TESICON_H
#define TESSHARED_TESICON_H

#include "TESShared/TESTexture.h"

// Inventory/menu icon texture.
// Type location src: OR PDB.
// CLASS TESIcon. Name src: EXE
class TESIcon : public TESTexture
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESIcon() {}

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CAA0 XB1.2.1 0x82195000 PC1.2 0x0046C9A0 PC1.1 0x00466560 PC1.0 0x004665B0 XB1.0 ?.
    virtual char* GetDefaultPath() const;                         // 05
};

#endif
