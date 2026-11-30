// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkVersionReporter.obj).

#include <hkbase/htl/hkArray.h>
#include <hkbase/string/hkString.h>
#include <hkvisualize/hkVersionReporter.h>
#include <hkvisualize/serialize/hkDisplaySerializeOStream.h>

// GLOBAL PC1.2.1 0x00A9D238 XB1.2.1 ? PC1.2 0x00A81128 PC1.1 0x00A5FF14 PC1.0 0x00A4F300 XB1.0 ? hkVersionReporter_platformInfo. Name src: inferred
extern const char hkVersionReporter_platformInfo[] = "PC";

// GLOBAL PC1.2.1 0x00B30058 XB1.2.1 ? PC1.2 0x00B25E68 PC1.1 0x00AE6F4C PC1.0 0x00AD193C XB1.0 ?. Name src: OR PDB
int hkVersionReporter::m_protocalMinimumCompatible = 2300;

// GLOBAL PC1.2.1 0x00B3005C XB1.2.1 ? PC1.2 0x00B25E6C PC1.1 0x00AE6F50 PC1.0 0x00AD1940 XB1.0 ?. Name src: OR PDB
int hkVersionReporter::m_protocalVersion = 3200;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918BC0 XB1.2.1 0x8283DB38 PC1.2 0x00770EE0 PC1.1 0x0080A8F0 PC1.0 0x0080A7F0 XB1.0 ?.
hkResult hkVersionReporter::sendVersionInformation(hkStreamWriter* connection)
{
    hkArray<char> rawData;
    hkDisplaySerializeOStream commandStream(rawData);

    commandStream.write8u(HK_VERSION_INFORMATION);
    commandStream.write32(m_protocalVersion);
    commandStream.write32(m_protocalMinimumCompatible);

    const char* platformInfo = hkVersionReporter_platformInfo;
    int length = hkString::strLen(platformInfo);
    if (length > 65535)
    {
        length = 65535;
    }
    commandStream.write16((hkUint16)length);
    commandStream.writeRaw(platformInfo, length);

    hkDisplaySerializeOStream connectionStream(connection);
    connectionStream.write32(rawData.getSize());
    connectionStream.writeRaw(rawData.begin(), rawData.getSize());

    return HK_SUCCESS;
}
