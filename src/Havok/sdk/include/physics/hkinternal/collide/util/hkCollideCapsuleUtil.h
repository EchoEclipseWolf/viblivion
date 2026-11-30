// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkinternal/collide/util/hkCollideCapsuleUtil.h).
// ClostestPointCapsVsCaps / ...ManifoldCapsVsCaps). Name src: TDU PDB hkCollideCapsuleUtilCapsVsTri / .
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_UTIL_HKCOLLIDECAPSULEUTIL_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_UTIL_HKCOLLIDECAPSULEUTIL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
class hkContactPoint;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D0CA0 XB1.2.1 0x827E6E60 PC1.2 0x00728F60 PC1.1 0x007A4B00 PC1.0 0x007A4C50 XB1.0 ?.
extern "C" void HK_CALL hkCollideCapsuleUtilCapsVsTri(const hkVector4* capsulePoints, hkReal capsuleRadius, const hkVector4* triangleVertices, hkReal triangleRadius,
	const hkCollideTriangleUtil::PointTriangleDistanceCache& cache, hkReal collisionTolerance, int searchManifold, hkContactPoint* pointsOut);

// Name src: TDU PDB.
extern "C" void HK_CALL hkCollideCapsuleUtilManifoldCapsVsCaps(const hkVector4* capsAPointsIn, hkReal capsARadius, const hkVector4* capsBPointsIn, hkReal capsBRadius, hkContactPoint* pointsOut);

// Name src: TDU PDB.
extern "C" hkResult HK_CALL hkCollideCapsuleUtilClostestPointCapsVsCaps(const hkVector4* capsAPoints, hkReal capsARadius, const hkVector4* capsBPoints, hkReal capsBRadius, hkReal collisionTolerance, hkContactPoint& cpointOut);

#endif
