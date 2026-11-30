// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/hkOstream.h).
#ifndef HK_SDK_COMMON_HKBASE_STREAM_HKOSTREAM_H
#define HK_SDK_COMMON_HKBASE_STREAM_HKOSTREAM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkStreamWriter;
class hkString;

// Type location src: FNV PDB.
// CLASS hkOstream. Name src: TDU PDB
class hkOstream : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BC270 XB1.2.1 0x827CCC28 PC1.2 0x00714610 PC1.1 0x0078D8A0 PC1.0 0x0078DAF0 XB1.0 ?.
    hkOstream(hkArray<char>&);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BBFB0 XB1.2.1 0x827CC978 PC1.2 0x00714350 PC1.1 0x0078D5E0 PC1.0 0x0078D840 XB1.0 ?.
    hkOstream(void*, int, hkBool);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BBF80 XB1.2.1 0x827CC918 PC1.2 0x00714320 PC1.1 0x0078D5B0 PC1.0 0x0078D810 XB1.0 ?.
    hkOstream(const char*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BBF50 XB1.2.1 ? PC1.2 0x007142F0 PC1.1 0x0078D580 PC1.0 0x0078D7E0 XB1.0 ?.
    hkOstream(hkStreamWriter*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC000 XB1.2.1 0x828737E0 PC1.2 0x007143A0 PC1.1 0x0078D630 PC1.0 0x0078D890 XB1.0 ?.
    virtual ~hkOstream();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00918060 XB1.2.1 ? PC1.2 F0x007703E0 PC1.1 F0x007FF780 PC1.0 F0x00809D10 XB1.0 ?.
    hkBool isOk() const;
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BBEE0 XB1.2.1 0x827CC7F8 PC1.2 0x00714280 PC1.1 0x0078D510 PC1.0 0x0078D770 XB1.0 ?.
    void HK_CALL printf(const char* fmt, ...);
    hkOstream& operator<<(hkOstream& (HK_CALL *func)(hkOstream&));
    hkOstream& operator<<(const hkString&);
    hkOstream& operator<<(unsigned __int64);
    hkOstream& operator<<(__int64);
    hkOstream& operator<<(double);
    hkOstream& operator<<(float);
    // Name & args src: OR PDB. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BBE70 XB1.2.1 0x827CC7A8 PC1.2 0x00714210 PC1.1 0x0078D4A0 PC1.0 0x0078D700 XB1.0 ?.
    hkOstream& operator<<(unsigned int);
    // Name & args src: OR PDB. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BBE00 XB1.2.1 0x827CC758 PC1.2 0x007141A0 PC1.1 0x0078D430 PC1.0 0x0078D690 XB1.0 ?.
    hkOstream& operator<<(int);
    hkOstream& operator<<(unsigned short);
    hkOstream& operator<<(short);
    hkOstream& operator<<(const unsigned char*);
    hkOstream& operator<<(const signed char*);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BBDB0 XB1.2.1 0x827CC658 PC1.2 0x00714150 PC1.1 0x0078D3E0 PC1.0 0x0078D640 XB1.0 ?.
    hkOstream& operator<<(const char*);
    hkOstream& operator<<(unsigned char);
    hkOstream& operator<<(signed char);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BBD90 XB1.2.1 0x827CC6D0 PC1.2 0x00714130 PC1.1 0x0078D3C0 PC1.0 0x0078D620 XB1.0 ?.
    hkOstream& operator<<(char);
    hkOstream& operator<<(hkBool);
    hkOstream& operator<<(const void*);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00918390 XB1.2.1 ? PC1.2 F0x00770690 PC1.1 F0x0083A9B0 PC1.0 F0x00809FC0 XB1.0 ?.
    int write(const char*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkStreamWriter* getStreamWriter();
protected:
    hkStreamWriter* m_writer;  // +0x8. Name src: OR PDB
};


#include <hkbase/stream/hkOstream.inl>

#endif
