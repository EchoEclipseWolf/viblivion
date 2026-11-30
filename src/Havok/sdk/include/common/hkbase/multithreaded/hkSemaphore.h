// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/multithreaded/hkSemaphore.h).
#ifndef HK_SDK_HKBASE_MULTITHREADED_HKSEMAPHORE_H
#define HK_SDK_HKBASE_MULTITHREADED_HKSEMAPHORE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
class hkSemaphore
{
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008F5870 XB1.2.1 ? PC1.2 0x0074DA70 PC1.1 0x007E7860 PC1.0 0x007E7710 XB1.0 ?.
    hkSemaphore(int,int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F5890 XB1.2.1 ? PC1.2 0x0074DA90 PC1.1 0x007E7880 PC1.0 0x007E7730 XB1.0 ?.
    ~hkSemaphore();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F58A0 XB1.2.1 ? PC1.2 0x0074DAA0 PC1.1 0x007E7890 PC1.0 0x007E7740 XB1.0 ?.
    void acquire();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008F58B0 XB1.2.1 0x828118E8 PC1.2 0x0074DAB0 PC1.1 0x007E78A0 PC1.0 0x007E7750 XB1.0 ?.
    void release(int);
protected:
    void* m_semaphore;  // x64 +0x0. Name src: OR PDB
};

#endif
