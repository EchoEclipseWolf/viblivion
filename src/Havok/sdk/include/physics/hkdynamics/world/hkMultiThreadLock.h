// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/world/hkMultiThreadLock.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKMULTITHREADLOCK_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKMULTITHREADLOCK_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;
class hkWorld;

// Type location src: inferred.
enum hkMultiThreadLockTypes 
{
    HK_ACCESS_IGNORE = 0, HK_ACCESS_RO = 1, HK_ACCESS_RW = 2
};

// Type location src: TDU PDB.
// CLASS hkMultiThreadLock. Name src: TDU PDB
class hkMultiThreadLock
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    enum 
    {
        DISABLED = 253, LOCKED_RO = 254, UNLOCKED = 255
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_WORLD, hkMultiThreadLock)  /* memory class from directory: verify */
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMultiThreadLock();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void markForWrite();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void unmarkForWrite();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DEBE0 XB1.2.1 ? PC1.2 0x00736E20 PC1.1 0x007C70D0 PC1.0 0x007C7030 XB1.0 ?.
    void disableChecks();
protected:
    unsigned char m_threadId;  // +0x0. Name src: OR PDB
    signed char m_lockCount;  // +0x1. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkMultiThreadLock::hkMultiThreadLock() { m_threadId = DISABLED; m_lockCount = 0; }

#endif
