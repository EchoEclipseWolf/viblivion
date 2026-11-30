// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkStreamReader.obj).

#include <hkbase/stream/hkStreamReader.h>
#include <new>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1600 XB1.2.1 0x827BEAF8 PC1.2 0x00709A30 PC1.1 0x00758E20 PC1.0 0x00758E50 XB1.0 ?.
int hkStreamReader::skip(int nbytes)
{
    char buf[512];
    int bytesLeft = nbytes;
    while (bytesLeft)
    {
        const int bufferSize = static_cast<int>(sizeof(buf));
        int n = read(buf, bytesLeft > bufferSize ? bufferSize : bytesLeft);
        if (n == 0)
        {
            break;
        }

        bytesLeft -= n;
    }
    return nbytes - bytesLeft;
}

// FUNCTION PC1.2.1 0x009180D0 XB1.2.1 ? PC1.2 0x00713420 PC1.1 0x008340C0 PC1.0 F0x00809D10 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
hkResult hkStreamReader::rewindToMark()
{
    return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008B1670 XB1.2.1 ? PC1.2 F0x00709AC0 PC1.1 F0x00528B80 PC1.0 F0x00758ED0 XB1.0 ?.
hkResult hkStreamReader::seek(int,hkStreamReader::SeekWhence)
{
    return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC710 XB1.2.1 ? PC1.2 F0x00709AA0 PC1.1 F0x004039F0 PC1.0 F0x00758EC0 XB1.0 ?.
hkResult hkStreamReader::setMark(int)
{
    return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008B1690 XB1.2.1 ? PC1.2 F0x00709AB0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
int hkStreamReader::tell() const
{
    return -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008B1680 XB1.2.1 ? PC1.2 F0x00709AD0 PC1.1 F0x00757DD0 PC1.0 F0x00757E00 XB1.0 ?.
hkBool hkStreamReader::markSupported() const
{
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008B1680 XB1.2.1 ? PC1.2 F0x00709AD0 PC1.1 F0x00757DD0 PC1.0 F0x00757E00 XB1.0 ?.
hkBool hkStreamReader::seekTellSupported() const
{
    return false;
}
