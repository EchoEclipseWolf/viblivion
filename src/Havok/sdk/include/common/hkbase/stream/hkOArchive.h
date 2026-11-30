// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkOArchive.obj).
// Layout: vptr +0, referenced-object header +4, m_writer +8, m_byteSwap +0xC, size 0x10.
#ifndef HK_SDK_COMMON_HKBASE_STREAM_OARCHIVE_HKOARCHIVE_H
#define HK_SDK_COMMON_HKBASE_STREAM_OARCHIVE_HKOARCHIVE_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkStreamWriter.h>

// Type location src: FNV PDB.
class hkOArchive : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009183A0 XB1.2.1 ? PC1.2 0x007706A0 PC1.1 0x0080A0D0 PC1.0 0x00809FD0 XB1.0 ?.
    hkOArchive(hkStreamWriter* sb, hkBool byteswap = HK_ENDIAN_BIG);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009184A0 XB1.2.1 0x8283D048 PC1.2 0x007707A0 PC1.1 0x0080A1D0 PC1.0 0x0080A0D0 XB1.0 ?.
    hkOArchive(hkArray<char>& arr, hkBool byteswap = HK_ENDIAN_BIG);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918180 XB1.2.1 0x8283CF00 PC1.2 0x00770480 PC1.1 0x00809EC0 PC1.0 0x00809DB0 XB1.0 ?.
    virtual ~hkOArchive();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009181B0 XB1.2.1 0x8283CCA8 PC1.2 0x007704B0 PC1.1 0x00809EF0 PC1.0 0x00809DE0 XB1.0 ?.
    void write8(hkInt8 c);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x009181B0 XB1.2.1 ? PC1.2 F0x007704B0 PC1.1 F0x00809EF0 PC1.0 F0x00809DE0 XB1.0 ?.
    void write8u(hkUchar u);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00918440 XB1.2.1 ? PC1.2 F0x00770740 PC1.1 F0x0080A190 PC1.0 F0x0080A090 XB1.0 ?.
    void write32u(hkUint32 u);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00918420 XB1.2.1 ? PC1.2 F0x00770720 PC1.1 F0x0080A150 PC1.0 F0x0080A050 XB1.0 ?.
    void write16u(hkUint16 u);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00918460 XB1.2.1 ? PC1.2 F0x00770760 PC1.1 F0x0080A170 PC1.0 F0x0080A070 XB1.0 ?.
    void write64u(hkUint64 u);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00918440 XB1.2.1 ? PC1.2 F0x00770740 PC1.1 F0x0080A190 PC1.0 F0x0080A090 XB1.0 ?.
    void writeFloat32(hkReal f);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918390 XB1.2.1 ? PC1.2 0x00770690 PC1.1 F0x0083A9B0 PC1.0 0x00809FC0 XB1.0 ?.
    int writeRaw(const void* buf, int nbytes);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00918060 XB1.2.1 0x8283CB40 PC1.2 F0x007703E0 PC1.1 0x007FF780 PC1.0 F0x00809D10 XB1.0 ?.
    hkBool isOk() const;
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918420 XB1.2.1 0x8283CF78 PC1.2 0x00770720 PC1.1 0x0080A150 PC1.0 0x0080A050 XB1.0 ?.
    void write16(hkInt16 i);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918440 XB1.2.1 0x8283CFA8 PC1.2 0x00770740 PC1.1 0x0080A190 PC1.0 0x0080A090 XB1.0 ?.
    void write32(hkInt32 i);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00953130 XB1.2.1 ? PC1.2 F0x00798EB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    hkStreamWriter* getStreamWriter();
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918460 XB1.2.1 0x8283CFD8 PC1.2 0x00770760 PC1.1 0x0080A170 PC1.0 0x0080A070 XB1.0 ?.
    void write64(hkInt64 i);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918480 XB1.2.1 0x8283D038 PC1.2 0x00770780 PC1.1 0x0080A1B0 PC1.0 0x0080A0B0 XB1.0 ?.
    void writeArray32(const hkInt32* array, int nelem);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00918480 XB1.2.1 ? PC1.2 F0x00770780 PC1.1 F0x0080A1B0 PC1.0 F0x0080A0B0 XB1.0 ?.
    void writeArray32u(const hkUint32* array, int nelem);
    void writeArrayFloat32(const hkReal* buf, int nelem);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009181D0 XB1.2.1 0x8283CCE8 PC1.2 0x007704D0 PC1.1 0x00809F10 PC1.0 0x00809E00 XB1.0 ?.
    void writeArrayGeneric(const void* buf, int sizeelem, int nelem);
protected:
    hkStreamWriter* m_writer;  // Name src: FNV PDB
    hkBool m_byteSwap;  // Name src: FNV PDB
};


#endif
