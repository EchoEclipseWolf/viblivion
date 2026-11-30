// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkVersionReporter.obj).
// (hkvisualize): sends the visual-debugger protocol version packet. Name src: Havok 5.
#ifndef HK_SDK_COMMON_HKVISUALIZE_HKVERSIONREPORTER_H
#define HK_SDK_COMMON_HKVISUALIZE_HKVERSIONREPORTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

class hkStreamWriter;
// Type location src: FNV PDB.
class hkVersionReporter
{
public:
    // Type location src: inferred.
    enum Command
    {
        HK_VERSION_INFORMATION = 0x90
    };
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918BC0 XB1.2.1 0x8283DB38 PC1.2 0x00770EE0 PC1.1 0x0080A8F0 PC1.0 0x0080A7F0 XB1.0 ?.
    static hkResult sendVersionInformation(hkStreamWriter* connection);
public:
    static int m_protocalVersion;
    static int m_protocalMinimumCompatible;
};
#endif
