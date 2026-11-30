// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/memory/hkStackTracer.h).
#ifndef HK_SDK_COMMON_HKBASE_MEMORY_HKSTACKTRACER_H
#define HK_SDK_COMMON_HKBASE_MEMORY_HKSTACKTRACER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
// CLASS hkStackTracer. Name src: TDU PDB
class hkStackTracer : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE_CLASS)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F61A0 XB1.2.1 ? PC1.2 0x0074E3A0 PC1.1 0x007E8160 PC1.0 0x007E8030 XB1.0 ?.
    hkStackTracer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F5FA0 XB1.2.1 ? PC1.2 0x0074E1A0 PC1.1 0x007E7F70 PC1.0 0x007E7E40 XB1.0 ?.
    virtual ~hkStackTracer();
    // unsupported signature (base(1,0) (base(2,1)*,base(1,0)*) cc=0): dumpStackTrace base(1,0) (base(14,4)*,base(6,4),base(1,0) (base(2,1)*,base(1,0)*) cc=0*,base(1,0)*) cc=0
    int getStackTrace(unsigned long*, int);
    typedef void (HK_CALL *PrintFunction)(const char*, void* context);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008F6010 XB1.2.1 ? PC1.2 0x0074E210 PC1.1 0x007E7FE0 PC1.0 0x007E7EB0 XB1.0 ?.
    void dumpStackTrace(const unsigned long* trace, int numtrace, PrintFunction pfunc, void* context);
};


#endif
