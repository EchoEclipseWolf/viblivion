// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkStorageSampledHeightFieldShape.obj).
// Layout: base 0x60 + hkArray<float> + hkBool = 0x70.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_SAMPLEDHEIGHTFIELD_HKSTORAGESAMPLEDHEIGHTFIELDSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_SAMPLEDHEIGHTFIELD_HKSTORAGESAMPLEDHEIGHTFIELDSHAPE_H
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.h>


// FUNCTION PC1.2.1 0x0090C830 XB1.2.1 0x8282E4D0 PC1.2 0x00764AE0 PC1.1 0x007FE7D0 PC1.0 0x007FE650 XB1.0 ?.
// Type location src: TDU PDB.
class hkStorageSampledHeightFieldShape : public hkSampledHeightFieldShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkStorageSampledHeightFieldShape(hkFinishLoadedObjectFlag);  // Reflection finish ctor.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090C460 XB1.2.1 0x8282E568 PC1.2 0x00764710 PC1.1 0x007FE400 PC1.0 0x007FE280 XB1.0 ?.
    hkStorageSampledHeightFieldShape(const hkSampledHeightFieldShape* shape);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090C420 XB1.2.1 ? PC1.2 0x007646D0 PC1.1 0x007FE3C0 PC1.0 0x007FE240 XB1.0 ?.
    virtual float getHeightAt(int x, int z) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090C410 XB1.2.1 ? PC1.2 0x007646C0 PC1.1 0x007FE3B0 PC1.0 0x007FE230 XB1.0 ?.
    virtual hkBool getTriangleFlip() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090C550 XB1.2.1 0x8282E210 PC1.2 0x00764800 PC1.1 0x007FE4F0 PC1.0 0x007FE370 XB1.0 ?.
    virtual void collideSpheres(const hkHeightFieldShape::CollideSpheresInput& input, hkVector4* outputArray) const;
    hkArray<float> m_storage;  // +0x60. Name src: inferred
    hkBool m_triangleFlip;  // +0x6C. Name src: inferred
};


#endif
