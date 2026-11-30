// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h).
#ifndef GAMEBRYO_NITPOINTERALLOCATOR_H
#define GAMEBRYO_NITPOINTERALLOCATOR_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

#include "Gamebryo2.0/CORELIBS/NiMain/NiTAbstractPoolAllocator.h"

// Type location src: OR PDB.
// CLASS NiTPointerAllocator. Name src: Gamebryo 2.3.0.1
template <class T> class NiTPointerAllocator : public NiTAbstractPoolAllocator<T> {
};

// Type location src: OR PDB.
// CLASS NiTPointerAllocator. Name src: Gamebryo 1.2.2.6
template <>
class NiTPointerAllocator<unsigned int> : public NiTAbstractPoolAllocator<unsigned int>
{
public:
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0044D810 XB1.2.1 0x8216F7C8 PC1.2 0x0044D9F0 PC1.1 0x00430880 PC1.0 0x00430930 XB1.0 ?.
    void* Allocate();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0044D880 XB1.2.1 0x8216F858 PC1.2 0x0044DA60 PC1.1 0x00444C10 PC1.0 0x00444D40 XB1.0 ?.
    void Deallocate(void* pkDel);

    UInt32 m_uiCount;  // Name src: inferred
};

#endif
