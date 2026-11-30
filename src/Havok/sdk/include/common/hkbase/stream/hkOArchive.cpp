// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkOArchive.obj).

#include <hkbase/htl/hkArray.h>
#include <hkbase/stream/impl/hkArrayStreamWriter.h>
#include <hkbase/stream/hkOArchive.h>
#include <hkbase/string/hkString.h>

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static __forceinline void byteswap(char& a, char& b)
{
    char t = a;
    a = b;
    b = t;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918180 XB1.2.1 0x8283CF00 PC1.2 0x00770480 PC1.1 0x00809EC0 PC1.0 0x00809DB0 XB1.0 ?.
hkOArchive::~hkOArchive()
{
    m_writer->removeReference();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009181B0 XB1.2.1 0x8283CCA8 PC1.2 0x007704B0 PC1.1 0x00809EF0 PC1.0 0x00809DE0 XB1.0 ?.
void hkOArchive::write8(hkInt8 c)
{
    m_writer->write(&c, 1);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918420 XB1.2.1 0x8283CF78 PC1.2 0x00770720 PC1.1 0x0080A150 PC1.0 0x0080A050 XB1.0 ?.
void hkOArchive::write16(hkInt16 i)
{
    writeArrayGeneric(&i, 2, 1);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918440 XB1.2.1 0x8283CFA8 PC1.2 0x00770740 PC1.1 0x0080A190 PC1.0 0x0080A090 XB1.0 ?.
void hkOArchive::write32(hkInt32 i)
{
    writeArrayGeneric(&i, 4, 1);
}

// FOLDED: writeArrayFloat32 is byte-identical to writeArray32 and shares its address 0x00918480 (ICF).
void hkOArchive::writeArrayFloat32(const hkReal* values, int count)
{
    writeArrayGeneric(values, 4, count);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918480 XB1.2.1 0x8283D038 PC1.2 0x00770780 PC1.1 0x0080A1B0 PC1.0 0x0080A0B0 XB1.0 ?.
void hkOArchive::writeArray32(const hkInt32* array, int nelem)
{
    writeArrayGeneric(array, 4, nelem);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00918480 XB1.2.1 ? PC1.2 F0x00770780 PC1.1 F0x0080A1B0 PC1.0 F0x0080A0B0 XB1.0 ?.
void hkOArchive::writeArray32u(const hkUint32* array, int nelem)
{
    writeArrayGeneric(array, 4, nelem);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009183A0 XB1.2.1 ? PC1.2 0x007706A0 PC1.1 0x0080A0D0 PC1.0 0x00809FD0 XB1.0 ?.
hkOArchive::hkOArchive(hkStreamWriter* writer, hkBool byteSwap)
    : m_writer(writer), m_byteSwap(byteSwap)
{
    m_writer->addReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009184A0 XB1.2.1 0x8283D048 PC1.2 0x007707A0 PC1.1 0x0080A1D0 PC1.0 0x0080A0D0 XB1.0 ?.
hkOArchive::hkOArchive(hkArray<char>& array, hkBool byteSwap)
    : m_byteSwap(byteSwap)
{
    m_writer = new hkArrayStreamWriter(
        &array, hkArrayStreamWriter::ARRAY_BORROW);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009181D0 XB1.2.1 0x8283CCE8 PC1.2 0x007704D0 PC1.1 0x00809F10 PC1.0 0x00809E00 XB1.0 ?.
void hkOArchive::writeArrayGeneric(const void* ptr, int elemSize, int arraySize)
{
    if (m_byteSwap == false)
    {
        m_writer->write(ptr, arraySize * elemSize);
    }
    else
    {
        const int BUFSIZE = 512;
        char buf[BUFSIZE];
        const char* src = static_cast<const char*>(ptr);
        int bytesLeft = elemSize * arraySize;

        int chunkBytes = BUFSIZE;
        int chunkElems = BUFSIZE / elemSize;

        int leftoverBytes = bytesLeft % BUFSIZE;
        int leftoverElems = leftoverBytes / elemSize;

        while (bytesLeft > 0)
        {
            if (bytesLeft < BUFSIZE)
            {
                chunkBytes = leftoverBytes;
                chunkElems = leftoverElems;
            }
            hkString::memCpy(buf, src, chunkBytes);

            switch (elemSize)
            {
                case 1:
                    break;
                case 2:
                {
                    char* bufp = buf;
                    for (int i = 0; i < chunkElems; ++i)
                    {
                        byteswap(bufp[0], bufp[1]);
                        bufp += 2;
                    }
                    break;
                }
                case 4:
                {
                    char* bufp = buf;
                    for (int i = 0; i < chunkElems; ++i)
                    {
                        byteswap(bufp[0], bufp[3]);
                        byteswap(bufp[1], bufp[2]);
                        bufp += 4;
                    }
                    break;
                }
                case 8:
                {
                    char* bufp = buf;
                    for (int i = 0; i < chunkElems; ++i)
                    {
                        byteswap(bufp[0], bufp[7]);
                        byteswap(bufp[1], bufp[6]);
                        byteswap(bufp[2], bufp[5]);
                        byteswap(bufp[3], bufp[4]);
                        bufp += 8;
                    }
                    break;
                }
            }

            m_writer->write(buf, chunkBytes);
            bytesLeft -= chunkBytes;
            src += chunkBytes;
        }
    }
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918460 XB1.2.1 0x8283CFD8 PC1.2 0x00770760 PC1.1 0x0080A170 PC1.0 0x0080A070 XB1.0 ?.
void hkOArchive::write64(hkInt64 i)
{
    writeArrayGeneric(&i, 8, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00918060 XB1.2.1 0x8283CB40 PC1.2 F0x007703E0 PC1.1 0x007FF780 PC1.0 F0x00809D10 XB1.0 ?.
hkBool hkOArchive::isOk() const
{
	return m_writer->isOk();
}

// FUNCTION PC1.2.1 0x009183D0 XB1.2.1 ? PC1.2 0x007706D0 PC1.1 0x0080A100 PC1.0 0x0080A000 XB1.0 ?.

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00953130 XB1.2.1 ? PC1.2 F0x00798EB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
hkStreamWriter* hkOArchive::getStreamWriter()
{
    return m_writer;
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x009181B0 XB1.2.1 ? PC1.2 F0x007704B0 PC1.1 F0x00809EF0 PC1.0 F0x00809DE0 XB1.0 ?.
void hkOArchive::write8u(hkUchar u)
{
    m_writer->write(&u, 1);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00918420 XB1.2.1 ? PC1.2 F0x00770720 PC1.1 F0x0080A150 PC1.0 F0x0080A050 XB1.0 ?.
void hkOArchive::write16u(hkUint16 u)
{
    writeArrayGeneric(&u, 2, 1);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00918440 XB1.2.1 ? PC1.2 F0x00770740 PC1.1 F0x0080A190 PC1.0 F0x0080A090 XB1.0 ?.
void hkOArchive::write32u(hkUint32 u)
{
    writeArrayGeneric(&u, 4, 1);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00918460 XB1.2.1 ? PC1.2 F0x00770760 PC1.1 F0x0080A170 PC1.0 F0x0080A070 XB1.0 ?.
void hkOArchive::write64u(hkUint64 u)
{
    writeArrayGeneric(&u, 8, 1);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00918440 XB1.2.1 ? PC1.2 F0x00770740 PC1.1 F0x0080A190 PC1.0 F0x0080A090 XB1.0 ?.
void hkOArchive::writeFloat32(hkReal f)
{
    writeArrayGeneric(&f, 4, 1);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918390 XB1.2.1 ? PC1.2 0x00770690 PC1.1 F0x0083A9B0 PC1.0 0x00809FC0 XB1.0 ?.
int hkOArchive::writeRaw(const void* buf, int nbytes)
{
    return m_writer->write(buf, nbytes);
}
