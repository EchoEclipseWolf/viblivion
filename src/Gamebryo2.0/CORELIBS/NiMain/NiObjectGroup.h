// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h).
#ifndef GAMEBRYO_NIOBJECTGROUP_H
#define GAMEBRYO_NIOBJECTGROUP_H

#include <stddef.h>
#include "Types.h"

// Streaming allocation group used to place geometry arrays in shared storage.
// Type location src: OR PDB.
// CLASS NiObjectGroup. Name src: Gamebryo 1.2.2.6
class NiObjectGroup
{
public:
    // Args src: OR PDB. Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007329D0 XB1.2.1 ? PC1.2 0x00902630 PC1.1 0x007A2100 PC1.0 0x007A22B0 XB1.0 ?.
    NiObjectGroup(UInt32 uiBytes);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732A20 XB1.2.1 0x825EB2D8 PC1.2 0x00902680 PC1.1 0x007A2150 PC1.0 F0x0069C630 XB1.0 ?.
    ~NiObjectGroup();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void DecRefCount()
    {
        if (--m_uiRefCount == 0)
            delete this;
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void* Allocate(UInt32 size)
    {
        void* memory = m_pvFree;
        m_pvFree = (char*)m_pvFree + size;
        ++m_uiRefCount;
        return memory;
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSize() const { return m_uiSize; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSize(UInt32 size) { m_uiSize = size; }

private:
    UInt32 m_uiSize;                 // 00. Name src: Gamebryo 1.2.2.6
    void* m_pvBuffer;                // 04. Name src: Gamebryo 1.2.2.6
    void* m_pvFree;                // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRefCount;          // 0C. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
struct NiObjectGroupLayoutCheck
{
};

#endif
