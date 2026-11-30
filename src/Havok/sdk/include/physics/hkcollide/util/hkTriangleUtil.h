// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTriangleUtil.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_UTIL_HKTRIANGLEUTIL_H
#define HK_SDK_PHYSICS_HKCOLLIDE_UTIL_HKTRIANGLEUTIL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: TDU PDB.
class hkTriangleUtil
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00950B10 XB1.2.1 0x8287EAE8 PC1.2 0x007A8EB0 PC1.1 0x008426D0 PC1.0 0x008425B0 XB1.0 ?.
    static hkBool HK_CALL isNonDegenerate(const hkVector4& a, const hkVector4& b, const hkVector4& c, hkReal tolerance);
};

#endif
