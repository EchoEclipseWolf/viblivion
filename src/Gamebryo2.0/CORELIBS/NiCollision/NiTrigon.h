// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiTrigon.h).
#ifndef GAMEBRYO_NITRIGON_H
#define GAMEBRYO_NITRIGON_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiTrigon. Name src: Gamebryo 1.2.2.6
class NiTrigon
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 GetPoint(float fS0, float fS1) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009741F0 XB1.2.1 ? PC1.2 0x006D5680 PC1.1 0x006BA3C0 PC1.0 0x006BA230 XB1.0 ?.
    NiPoint3 GetNormal() const;

    NiPoint3 m_kOrigin;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kEdge0;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kEdge1;  // Name src: Gamebryo 1.2.2.6
};

#endif
