// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/impl/hkBufferedStreamWriter.h).
#ifndef HK_SDK_COMMON_HKBASE_STREAM_IMPL_HKBUFFEREDSTREAMWRITER_H
#define HK_SDK_COMMON_HKBASE_STREAM_IMPL_HKBUFFEREDSTREAMWRITER_H
#include <hkbase/stream/hkStreamWriter.h>

// Type location src: FNV PDB.
class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008F5E50 XB1.2.1 0x82812248 PC1.2 0x0074E050 PC1.1 0x007E7E20 PC1.0 0x007E7CF0 XB1.0 ?.
    hkBufferedStreamWriter(void* mem, int memSize, hkBool memoryIsString);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008F5F10 XB1.2.1 0x82812398 PC1.2 0x0074E110 PC1.1 0x007E7EE0 PC1.0 0x007E7DB0 XB1.0 ?.
    hkBufferedStreamWriter(hkStreamWriter* stream, int bufferSize);
    // FUNCTION PC1.2.1 0x008F5EB0 XB1.2.1 0x828122D8 PC1.2 0x0074E0B0 PC1.1 0x007E7E80 PC1.0 0x007E7D50 XB1.0 ?.
    virtual ~hkBufferedStreamWriter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F5DB0 XB1.2.1 0x828120F8 PC1.2 0x0074DFB0 PC1.1 0x007E7DA0 PC1.0 0x007E7C50 XB1.0 ?.
    virtual hkBool isOk() const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008F5CD0 XB1.2.1 0x82811FF0 PC1.2 0x0074DED0 PC1.1 0x007E7CC0 PC1.0 0x007E7B70 XB1.0 ?.
    virtual int write(const void* mem, int memSize);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F5D90 XB1.2.1 0x828120A8 PC1.2 0x0074DF90 PC1.1 0x007E7D80 PC1.0 0x007E7C30 XB1.0 ?.
    virtual void flush();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F5DF0 XB1.2.1 0x82812170 PC1.2 0x0074DFF0 PC1.1 F0x007FF7B0 PC1.0 0x007E7C90 XB1.0 ?.
    virtual hkBool seekTellSupported() const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008F5E10 XB1.2.1 0x828121B0 PC1.2 0x0074E010 PC1.1 0x007E7DE0 PC1.0 0x007E7CB0 XB1.0 ?.
    virtual hkResult seek(int relOffset, SeekWhence whence);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F5E30 XB1.2.1 0x828121F0 PC1.2 0x0074E030 PC1.1 0x007E7E00 PC1.0 0x007E7CD0 XB1.0 ?.
    virtual int tell() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F5C80 XB1.2.1 0x82811F68 PC1.2 0x0074DE80 PC1.1 0x007E7C70 PC1.0 0x007E7B20 XB1.0 ?.
    int flushBuffer();
    hkStreamWriter* m_stream;  // +0x8. Name src: FNV PDB
    char* m_buf;               // +0xC. Name src: FNV PDB
    int m_bufSize;             // +0x10. Name src: FNV PDB
    int m_bufCapacity;         // +0x14. Name src: FNV PDB
    hkBool m_ownBuffer;         // +0x18. Name src: FNV PDB
};


#endif
