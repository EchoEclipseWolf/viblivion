// File src: inferred.
// Abstract hkReferencedObject owned by the world. Added by fleet agent G. Name src: TDU PDB.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKWORLDMEMORYWATCHDOG_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKWORLDMEMORYWATCHDOG_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/memory/hkMemory.h>

// Type location src: TDU PDB.
// CLASS hkWorldMemoryWatchDog. Name src: TDU PDB
class hkWorldMemoryWatchDog : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_WORLD)
    // Frees memory until the heap is back under m_memoryLimit; vtable slot 2, called by hkWorld::stepDeltaTime. Name src: FNV PDB
    virtual void freeHeapMemoryTillRequestedAmountIsAvailable(class hkWorld* world) = 0;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE int HK_CALL getMemoryUsed() { return hkMemory::getInstance().getMemoryStatistics().getMemoryUsed(); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void watchMemory(class hkWorld* world);
    int m_memoryLimit;  // +0x8
};

#endif
