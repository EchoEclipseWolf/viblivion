// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkTraceStream.obj).

#include <hkbase/singleton/hkSingleton.h>
#include <hkbase/debugutil/hkTraceStream.h>

// Disabled retail diagnostics can still reference this function in unoptimized builds.
void hkTraceStream::dontPrintf(const char*, const char*, ...)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0091F6B0 XB1.2.1 0x82846B18 PC1.2 0x007779B0 PC1.1 0x00817FA0 PC1.0 0x00817F40 XB1.0 ?.
hkReferencedObject* HK_CALL hkTraceStreamcreate()
{
    return new hkTraceStream();
}

// FUNCTION PC1.2.1 0x0091F6F0 XB1.2.1 0x82846B90 PC1.2 0x007779F0 PC1.1 0x00817FE0 PC1.0 0x00817F80 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA84F4 XB1.2.1 ? PC1.2 0x00B9CEF4 PC1.1 0x00B68688 PC1.0 0x00B4EA08 XB1.0 ? hkSingleton<hkTraceStream>::s_instance. Name src: OR PDB
template<> hkTraceStream* hkSingleton<hkTraceStream>::s_instance = HK_NULL;

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A13D40 XB1.2.1 ? PC1.2 0x00A03B20 PC1.1 F0x009ED8E0 PC1.0 F0x009DC290 XB1.0 ?.
static hkSingletonInitNode hkSingletonRegisterhkTraceStream(&hkTraceStreamcreate, (void**)&hkSingleton<hkTraceStream>::s_instance);
