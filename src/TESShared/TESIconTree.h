// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESIconTree.h).
#ifndef TESSHARED_TESICONTREE_H
#define TESSHARED_TESICONTREE_H

#include "TESShared/TESTexture.h"

// Leaf texture of a tree form.
// Type location src: OR PDB.
// CLASS TESIconTree. Name src: EXE
class TESIconTree : public TESTexture
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CAB0 XB1.2.1 ? PC1.2 F0x0046C9A0 PC1.1 0x00466570 PC1.0 0x004665C0 XB1.0 ?.
    virtual char* GetDefaultPath() const;                         // 05
};

#endif
