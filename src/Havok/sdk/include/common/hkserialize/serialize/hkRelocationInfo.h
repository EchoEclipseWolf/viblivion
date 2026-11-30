// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkRelocationInfo.obj).
// Local/global pointer fix-up lists recorded while writing an object.
#ifndef HK_SDK_COMMON_HKSERIALIZE_SERIALIZE_HKRELOCATIONINFO_H
#define HK_SDK_COMMON_HKSERIALIZE_SERIALIZE_HKRELOCATIONINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

class hkClass;

// Type location src: FNV PDB.
class hkRelocationInfo
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE, hkRelocationInfo)
    // Type location src: FNV PDB.
    struct Local
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE Local(int f, int t) : m_fromOffset(f), m_toOffset(t) {}
        int m_fromOffset;  // Name src: FNV PDB
        int m_toOffset;  // Name src: FNV PDB
    };
    // Type location src: FNV PDB.
    struct Global
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE Global(int f, void* ta, const hkClass* k) : m_fromOffset(f), m_toAddress(ta), m_toClass(k) {}
        int m_fromOffset;  // Name src: FNV PDB
        void* m_toAddress;  // Name src: FNV PDB
        const hkClass* m_toClass;  // Name src: FNV PDB
    };
    // Type location src: FNV PDB.
    struct Finish
    {
        // FUNCTION PC1.2.1 0x0070E220 XB1.2.1 ? PC1.2 0x008D9930 PC1.1 0x006EC2C0 PC1.0 0x006EC490 XB1.0 ?.
        HK_FORCE_INLINE Finish(int f, const char* k) : m_fromOffset(f), m_className(k) {}
        int m_fromOffset;  // Name src: FNV PDB
        const char* m_className;  // Name src: FNV PDB
    };
    // Type location src: FNV PDB.
    struct Import
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE Import(int f, const char* id) : m_fromOffset(f), m_identifier(id) {}
        int m_fromOffset;  // Name src: FNV PDB
        const char* m_identifier;  // Name src: FNV PDB
    };
    struct StringPool;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkRelocationInfo() : m_pool(HK_NULL) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00941400 XB1.2.1 0x8286B678 PC1.2 0x00799770 PC1.1 0x00834360 PC1.0 0x008342A0 XB1.0 ?.
    ~hkRelocationInfo();
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0090D920 XB1.2.1 0x8282FEC8 PC1.2 0x00765BA0 PC1.1 0x007FF850 PC1.0 0x007FF6C0 XB1.0 ?.
    void addLocal(int fromOffset, int toOffset);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00953680 XB1.2.1 0x82881050 PC1.2 0x007AB9D0 PC1.1 0x00846640 PC1.0 0x00846540 XB1.0 ?.
    void addGlobal(int fromOffset, void* toAddr, const hkClass* klass);
    // Name src: TDU PDB; body: 5.1 hkRelocationInfo.h.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void addFinish(int fromOffset, const char* klassName) { m_finish.pushBack(Finish(fromOffset, klassName)); }

    hkArray<Local> m_local;  // Name src: FNV PDB
    hkArray<Global> m_global;  // Name src: FNV PDB
    hkArray<Finish> m_finish;  // Name src: FNV PDB
    hkArray<Import> m_imports;  // Name src: FNV PDB
    StringPool* m_pool;  // Name src: FNV PDB
};


// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00953680 XB1.2.1 0x82881050 PC1.2 0x007AB9D0 PC1.1 0x00846640 PC1.0 0x00846540 XB1.0 ?.
inline void hkRelocationInfo::addGlobal(
    int fromOffset,
    void* toAddress,
    const hkClass* toClass)
{
    m_global.pushBack(Global(fromOffset, toAddress, toClass));
}

#endif
