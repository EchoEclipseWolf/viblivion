// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplaySerializeIStream.obj).

#include <hkbase/stream/hkStreamReader.h>
#include <hkbase/stream/hkIArchive.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/serialize/hkDisplaySerializeIStream.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948C30 XB1.2.1 0x82875260 PC1.2 0x007A0FE0 PC1.1 0x0083BC80 PC1.0 0x0083BB70 XB1.0 ?.
hkDisplaySerializeIStream::hkDisplaySerializeIStream(hkStreamReader* reader)
    : hkIArchive(reader)
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948C80 XB1.2.1 0x828752B0 PC1.2 0x007A1030 PC1.1 0x0083BCD0 PC1.0 0x0083BBC0 XB1.0 ?.
void hkDisplaySerializeIStream::readQuadVector4(hkVector4& v)
{
    readArrayFloat32(&v(0), 3);
    v(3) = 0.0f;
}

/* compiler-generated scalar deleting destructor (the base archive destructor stays a call) */
// FUNCTION PC1.2.1 0x00948C50 XB1.2.1 ? PC1.2 0x007A1000 PC1.1 0x0083BCA0 PC1.0 0x0083BB90 XB1.0 ?.
