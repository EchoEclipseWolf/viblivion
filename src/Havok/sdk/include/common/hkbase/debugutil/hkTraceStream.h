// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkTraceStream.obj).
// The destructor is compiler-generated.
#ifndef HK_BASE_TRACESTREAM_H
#define HK_BASE_TRACESTREAM_H
#include <hkbase/hkBase.h>
#include <hkbase/singleton/hkSingleton.h>

class hkOstream;


// FUNCTION PC1.2.1 0x0091F720 XB1.2.1 ? PC1.2 0x00777A20 PC1.1 0x00818010 PC1.0 0x00817FB0 XB1.0 ?.
// Type location src: FNV PDB.
class hkTraceStream : public hkSingleton<hkTraceStream>
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
    // Type location src: inferred.
    struct Title
    {
        char m_value[32];  // Name src: FNV PDB
    };
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkTraceStream()
    {
        m_stream = HK_NULL;
        m_counter = 0;
    }
    void dontPrintf(const char* title, const char* fmt, ...);
    hkOstream* m_stream;  // +0x8. Name src: FNV PDB
    int m_counter;  // +0xC. Name src: FNV PDB
    hkArray<Title> m_titles;  // +0x10. Name src: FNV PDB
};


// Retail TOI diagnostics (Havok SDK hkTraceStream.h).
#define hkToiPrintf if (0) hkTraceStream::getInstance().dontPrintf

#endif
