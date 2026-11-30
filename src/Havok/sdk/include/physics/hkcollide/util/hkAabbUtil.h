// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/util/hkAabbUtil.h).
#ifndef HK_SDK_HKCOLLIDE_UTIL_HKAABBUTIL_H
#define HK_SDK_HKCOLLIDE_UTIL_HKAABBUTIL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Class of static functions. Name src: OR PDB.
// Type location src: FNV PDB.
class hkAabbUtil
{
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008CDF30 XB1.2.1 ? PC1.2 0x00726200 PC1.1 0x0079F0A0 PC1.0 0x0079F310 XB1.0 ?.
    static void HK_CALL calcAabb(const hkTransform& localToWorld, const hkVector4& halfExtents, hkReal extraRadius, hkAabb& aabbOut);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008F00E0 XB1.2.1 ? PC1.2 0x00748310 PC1.1 0x007D6B30 PC1.0 0x007D6AF0 XB1.0 ?.
    static void HK_CALL calcAabb(const hkTransform& localToWorld, const hkVector4& halfExtents, const hkVector4& center, hkReal extraRadius, hkAabb& aabbOut);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B8800 XB1.2.1 ? PC1.2 0x00710BB0 PC1.1 0x0076C4F0 PC1.0 0x0076C7F0 XB1.0 ?.
    static void HK_CALL calcAabb(const hkReal* vertexArray, int numVertices, int striding, hkAabb& aabbOut);
};

#endif
