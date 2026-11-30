// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplaySerializeIStream.obj).
// hkIArchive with display-geometry readers; no members, size 0x10.
#ifndef HK_SDK_COMMON_HKVISUALIZE_SERIALIZE_HKDISPLAYSERIALIZEISTREAM_H
#define HK_SDK_COMMON_HKVISUALIZE_SERIALIZE_HKDISPLAYSERIALIZEISTREAM_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkIArchive.h>
#include <hkmath/linear/hkVector4.h>

// Type location src: FNV PDB.
class hkDisplaySerializeIStream : public hkIArchive
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948C30 XB1.2.1 0x82875260 PC1.2 0x007A0FE0 PC1.1 0x0083BC80 PC1.0 0x0083BB70 XB1.0 ?.
    hkDisplaySerializeIStream(hkStreamReader* reader);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948C80 XB1.2.1 0x828752B0 PC1.2 0x007A1030 PC1.1 0x0083BCD0 PC1.0 0x0083BBC0 XB1.0 ?.
    void readQuadVector4(hkVector4& v);
};


#endif
