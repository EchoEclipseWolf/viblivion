// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkStorageSampledHeightFieldShape.obj).

#include <hkmath/linear/hkVector4Util.h>
#include <hkcollide/shape/storagesampledheightfield/hkStorageSampledHeightFieldShape.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.inl>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090C410 XB1.2.1 ? PC1.2 0x007646C0 PC1.1 0x007FE3B0 PC1.0 0x007FE230 XB1.0 ?.
hkBool hkStorageSampledHeightFieldShape::getTriangleFlip() const
{
	return m_triangleFlip;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090C420 XB1.2.1 ? PC1.2 0x007646D0 PC1.1 0x007FE3C0 PC1.0 0x007FE240 XB1.0 ?.
float hkStorageSampledHeightFieldShape::getHeightAt(int x, int z) const
{
	return m_storage[z * m_xRes + x];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090C550 XB1.2.1 0x8282E210 PC1.2 0x00764800 PC1.1 0x007FE4F0 PC1.0 0x007FE370 XB1.0 ?.
void hkStorageSampledHeightFieldShape::collideSpheres(const hkHeightFieldShape::CollideSpheresInput& input, hkVector4* outputArray) const
{
	hkSampledHeightFieldShape_collideSpheres(*this, input, outputArray);
}

