// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkCollide/shape/trisampledheightfield/hkTriSampledHeightFieldBvTreeShape.h).
#ifndef HK_SDK_HKCOLLIDE_SHAPE_TRISAMPLEDHEIGHTFIELD_HKTRISAMPLEDHEIGHTFIELDBVTREESHAPE_H
#define HK_SDK_HKCOLLIDE_SHAPE_TRISAMPLEDHEIGHTFIELD_HKTRISAMPLEDHEIGHTFIELDBVTREESHAPE_H
#include <hkbase/hkBase.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkmath/hkMath.h>
class hkCdBody;
class hkFinishLoadedObjectFlag;
class hkRayHitCollector;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
class hkTriSampledHeightFieldCollection;
class hkStatisticsCollector;

// Type location src: TDU PDB.
class hkTriSampledHeightFieldBvTreeShape : public hkBvTreeShape
{
public:
	HK_DECLARE_REFLECTION();
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    hkTriSampledHeightFieldBvTreeShape(hkTriSampledHeightFieldBvTreeShape*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkTriSampledHeightFieldBvTreeShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F06C0 XB1.2.1 ? PC1.2 0x007488F0 PC1.1 0x007D7110 PC1.0 0x007D70D0 XB1.0 ?.
    hkTriSampledHeightFieldBvTreeShape(const hkTriSampledHeightFieldCollection*,hkBool);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F05D0 XB1.2.1 ? PC1.2 0x00748800 PC1.1 0x007D7020 PC1.0 0x007D6FE0 XB1.0 ?.
    virtual void querySphere(const hkSphere&,hkArray<unsigned int>&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F0630 XB1.2.1 ? PC1.2 0x00748860 PC1.1 0x007D7080 PC1.0 0x007D7040 XB1.0 ?.
    virtual void queryObb(const hkTransform&,const hkVector4&,float,hkArray<unsigned int>&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F06F0 XB1.2.1 0x82809418 PC1.2 0x00748920 PC1.1 0x007D7140 PC1.0 0x007D7100 XB1.0 ?.
    virtual void queryAabb(const hkAabb&,hkArray<unsigned int>&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092B1F0 XB1.2.1 ? PC1.2 F0x00783520 PC1.1 F0x00817D20 PC1.0 F0x00817CD0 XB1.0 ?.
    virtual void getAabb(const hkTransform&,float,hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F0500 XB1.2.1 ? PC1.2 0x00748730 PC1.1 0x007D6F50 PC1.0 0x007D6F10 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&,hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F0530 XB1.2.1 ? PC1.2 0x00748760 PC1.1 0x007D6F80 PC1.0 0x007D6F40 XB1.0 ?.
    virtual void castRayWithCollector(const hkShapeRayCastInput&,const hkCdBody&,hkRayHitCollector&) const;
    hkBool m_wantAabbRejectionTest;  // x64 +0x20. Name src: OR PDB
};


#endif
