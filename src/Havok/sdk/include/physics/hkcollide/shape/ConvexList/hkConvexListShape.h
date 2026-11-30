// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/ConvexList/hkConvexListShape.h).
#ifndef HK_SDK_HKCOLLIDE_SHAPE_CONVEXLIST_HKCONVEXLISTSHAPE_H
#define HK_SDK_HKCOLLIDE_SHAPE_CONVEXLIST_HKCONVEXLISTSHAPE_H
#include <hkbase/hkBase.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/List/hkListShape.h>
#include <hkmath/hkMath.h>
class hkConvexShape;
class hkFinishLoadedObjectFlag;

// Type location src: TDU PDB.
class hkConvexListShape : public hkListShape
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)  // ??_G deallocates with class 0x24.
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    hkConvexListShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E86E0 XB1.2.1 0x82838A50 PC1.2 0x007408D0 PC1.1 0x007B5E70 PC1.0 0x007B5DC0 XB1.0 ?.
    hkConvexListShape(const hkConvexShape* const*,int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkConvexListShape() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8710 XB1.2.1 ? PC1.2 0x00768780 PC1.1 F0x00848840 PC1.0 F0x008022D0 XB1.0 ?.
    virtual hkShapeType getType() const;
    float m_minDistanceToUseConvexHullForGetClosestPoints;  // x64 +0x30. Name src: OR PDB
};

#endif
