// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkIArchive.obj).

#include <hkbase/stream/hkStreamReader.h>
#include <hkbase/stream/hkIArchive.h>

#include <hkbase/htl/hkAlgorithm.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00918390 XB1.2.1 ? PC1.2 F0x00770690 PC1.1 0x0083A9B0 PC1.0 F0x00809FC0 XB1.0 ?.
int hkIArchive::readRaw(void* buf, int nbytes)
{
    return m_streamReader->read(buf, nbytes);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009479F0 XB1.2.1 ? PC1.2 0x0079FDA0 PC1.1 0x0083A9C0 PC1.0 0x0083A8B0 XB1.0 ?.
hkIArchive::hkIArchive(hkStreamReader* sb, hkBool bs)
    : m_streamReader(sb), m_byteSwap(bs)
{
    m_streamReader->addReference();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947910 XB1.2.1 0x82873660 PC1.2 0x0079FCC0 PC1.1 0x0083A8D0 PC1.0 0x0083A7D0 XB1.0 ?.
void hkIArchive::readArrayGeneric(
    void* array, int elemsize, int arraySize)
{
    m_streamReader->read(array, elemsize * arraySize);
    if (m_byteSwap)
    {
        char* destination = static_cast<char*>(array);
        switch (elemsize)
        {
        case 1:
            break;
        case 2:
            for (int i = 0; i < arraySize; ++i)
            {
                hkAlgorithm::swap(destination[0], destination[1]);
                destination += 2;
            }
            break;
        case 4:
            for (int i = 0; i < arraySize; ++i)
            {
                hkAlgorithm::swap(destination[0], destination[3]);
                hkAlgorithm::swap(destination[1], destination[2]);
                destination += 4;
            }
            break;
        case 8:
            for (int i = 0; i < arraySize; ++i)
            {
                hkAlgorithm::swap(destination[0], destination[7]);
                hkAlgorithm::swap(destination[1], destination[6]);
                hkAlgorithm::swap(destination[2], destination[5]);
                hkAlgorithm::swap(destination[3], destination[4]);
                destination += 8;
            }
            break;
        }
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00918060 XB1.2.1 ? PC1.2 F0x007703E0 PC1.1 F0x007FF780 PC1.0 F0x00809D10 XB1.0 ?.
hkBool hkIArchive::isOk() const
{
    return m_streamReader->isOk();
}
