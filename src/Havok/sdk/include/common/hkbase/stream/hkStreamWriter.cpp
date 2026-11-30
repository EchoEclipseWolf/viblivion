// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/stream/hkstreamwriter.h).

#include <hkbase/stream/hkStreamWriter.h>
#include <hkbase/types/hkBaseTypes.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1670 XB1.2.1 ? PC1.2 0x00709AC0 PC1.1 F0x00528B80 PC1.0 0x00758ED0 XB1.0 ?.
hkResult hkStreamWriter::seek(int, SeekWhence)
{
    return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1680 XB1.2.1 0x82802BA8 PC1.2 F0x00709AD0 PC1.1 0x00757DD0 PC1.0 0x00757E00 XB1.0 ?.
hkBool hkStreamWriter::seekTellSupported() const
{
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0550 XB1.2.1 ? PC1.2 0x00709AD0 PC1.1 F0x00757DD0 PC1.0 F0x00757E00 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void hkStreamWriter::flush(void)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008B1690 XB1.2.1 ? PC1.2 F0x00709AB0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
int hkStreamWriter::tell() const
{
    return -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkStreamWriter::isOk() const
{
    return true;
}
