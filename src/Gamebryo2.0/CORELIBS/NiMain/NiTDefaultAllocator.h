// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTDefaultAllocator.h).
#ifndef GAMEBRYO_NITDEFAULTALLOCATOR_H
#define GAMEBRYO_NITDEFAULTALLOCATOR_H

#include <new>

// Heap allocator for list and map items. The executable names it DFALL; Gamebryo calls it NiTDefaultAllocator.
// Type location src: inferred.
// CLASS DFALL. Name src: EXE
template <class T>
class DFALL
{
public:
    // Name src: inferred
    // Type location src: inferred.
    struct AllocNode
    {
        AllocNode* m_pkNext;        // 00. Name src: Gamebryo 1.2.2.6
        void* m_pkData;             // 04. Name src: Gamebryo 1.2.2.6
        T m_element;                // 08. Name src: Gamebryo 1.2.2.6
    };

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* Allocate() { return operator new(sizeof(AllocNode)); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Deallocate(void* p) { operator delete(p); }
};

#endif
