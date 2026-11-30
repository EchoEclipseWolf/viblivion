// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/linear/hkrotation.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkRotation.h>
#include <hkmath/linear/hkVector4.h>

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1EB0 XB1.2.1 0x827BEC48 PC1.2 0x0070A2F0 PC1.1 0x007596A0 PC1.0 0x007596A0 XB1.0 ?.
void hkRotation::setAxisAngle(const hkVector4& axis, float angle)
{
    hkQuaternion q;
    q.setAxisAngle(axis, angle);
    set(q);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1DD0 XB1.2.1 0x827BEB60 PC1.2 0x0070A210 PC1.1 0x007595C0 PC1.0 0x007595C0 XB1.0 ?.
void hkRotation::set(const hkQuaternion& qi)
{
    const hkVector4& q = qi.m_vec;
    const hkReal x2 = q(0) + q(0);
    const hkReal y2 = q(1) + q(1);
    const hkReal z2 = q(2) + q(2);
    const hkReal xx = q(0) * x2;
    const hkReal xy = q(0) * y2;
    const hkReal xz = q(0) * z2;
    const hkReal yy = q(1) * y2;
    const hkReal yz = q(1) * z2;
    const hkReal zz = q(2) * z2;
    const hkReal wx = q(3) * x2;
    const hkReal wy = q(3) * y2;
    const hkReal wz = q(3) * z2;
    getColumn(0).set(1.0f - (yy + zz), xy + wz, xz - wy);
    getColumn(1).set(xy - wz, 1.0f - (xx + zz), yz + wx);
    getColumn(2).set(xz + wy, yz - wx, 1.0f - (xx + yy));
}
