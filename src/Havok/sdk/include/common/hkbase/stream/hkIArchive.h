// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkIArchive.obj).
#ifndef HK_SDK_COMMON_HKBASE_STREAM_IARCHIVE_HKIARCHIVE_H
#define HK_SDK_COMMON_HKBASE_STREAM_IARCHIVE_HKIARCHIVE_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkStreamReader.h>

// Type location src: FNV PDB.
class hkIArchive : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009479F0 XB1.2.1 ? PC1.2 0x0079FDA0 PC1.1 0x0083A9C0 PC1.0 0x0083A8B0 XB1.0 ?.
    hkIArchive(hkStreamReader* sb, hkBool byteswap = HK_ENDIAN_BIG);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0083A9F0 PC1.0 0x0083A8E0 XB1.0 ?.
    virtual ~hkIArchive()
    {
        if (m_streamReader)
        {
            m_streamReader->removeReference();
        }
    }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void readArrayFloat32(hkReal* buf, int nelem) { readArrayGeneric(buf, sizeof(hkReal), nelem); }
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947910 XB1.2.1 0x82873660 PC1.2 0x0079FCC0 PC1.1 0x0083A8D0 PC1.0 0x0083A7D0 XB1.0 ?.
    void readArrayGeneric(void* buf, int sizeelem, int nelem);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkUint8 read8u() { hkUint8 u; readArrayGeneric(&u, 1, 1); return u; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkUint16 read16u() { hkUint16 u; readArrayGeneric(&u, 2, 1); return u; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkUint32 read32u() { hkUint32 u; readArrayGeneric(&u, 4, 1); return u; }
    // Name src: TDU PDB; body: 5.1 hkIArchive.inl READ_SINGLE(hkInt32).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkInt32 read32() { hkInt32 u; readArrayGeneric(&u, 4, 1); return u; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkUint64 read64u() { hkUint64 u; readArrayGeneric(&u, 8, 1); return u; }
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00918390 XB1.2.1 ? PC1.2 F0x00770690 PC1.1 0x0083A9B0 PC1.0 F0x00809FC0 XB1.0 ?.
    int readRaw(void* buf, int nbytes);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00918060 XB1.2.1 ? PC1.2 F0x007703E0 PC1.1 F0x007FF780 PC1.0 F0x00809D10 XB1.0 ?.
    hkBool isOk() const;
    hkStreamReader* getStreamReader();
    void setStreamReader(hkStreamReader* newReader);
protected:
    hkStreamReader* m_streamReader;  // Name src: FNV PDB
    hkBool m_byteSwap;  // Name src: FNV PDB
};


// FUNCTION PC1.2.1 0x008BC220 XB1.2.1 ? PC1.2 0x007145C0 PC1.1 0x0083AA20 PC1.0 0x0083A910 XB1.0 ?.

#endif
