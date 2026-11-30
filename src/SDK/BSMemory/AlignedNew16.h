// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/BSMemory/AlignedNew16.h).
#ifndef SDK_BSMEMORY_ALIGNEDNEW16_H
#define SDK_BSMEMORY_ALIGNEDNEW16_H

#include "SDK/BSMemory/MemoryHeap.h"

// Class-scope operator new/delete for 16-byte aligned objects: the block is over-allocated by 16 bytes and the
// pad from the block start is stored in the byte just in front of the object.
#define NEW_DELETE_ALIGNED16 \
    static void* operator new(size_t uiSize) { return ourMemalign(0x10, uiSize); } \
    static void operator delete(void* ptr) { ourMemalignFree(ptr); }

#endif
