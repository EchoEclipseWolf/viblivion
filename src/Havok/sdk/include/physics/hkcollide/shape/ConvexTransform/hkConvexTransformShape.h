// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/ConvexTransform/hkConvexTransformShape.h).
#ifndef HK_SDK_HKCOLLIDE_SHAPE_CONVEXTRANSFORM_HKCONVEXTRANSFORMSHAPE_H
#define HK_SDK_HKCOLLIDE_SHAPE_CONVEXTRANSFORM_HKCONVEXTRANSFORMSHAPE_H
#include <hkbase/hkBase.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/sphererep/hkSphereRepShape.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkTransform.h>
class hkCdVertex;
struct hkCollisionSpheresInfo;
class hkFinishLoadedObjectFlag;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
class hkStatisticsCollector;

// Type location src: OR PDB.
class hkConvexTransformShape : public hkConvexShape
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkConvexTransformShape;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexTransformShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009179B0 XB1.2.1 ? PC1.2 0x0076FCF0 PC1.1 0x00809750 PC1.0 0x00809620 XB1.0 ?.
    hkConvexTransformShape(const hkConvexShape*,const hkTransform&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkConvexShape* getChildShape() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkTransform& getTransform() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkConvexTransformShape() { const_cast<hkConvexShape*>(m_childShape)->removeReference(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917D30 XB1.2.1 0x8283C760 PC1.2 0x00770070 PC1.1 0x00809AD0 PC1.0 0x008099A0 XB1.0 ?.
    virtual void getSupportingVertex(const hkVector4&,hkCdVertex&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917E10 XB1.2.1 0x8283C848 PC1.2 0x00770150 PC1.1 0x00809BB0 PC1.0 0x00809A80 XB1.0 ?.
    virtual void convertVertexIdsToVertices(const hkUint16*,int,hkCdVertex*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917EA0 XB1.2.1 0x8283C8D8 PC1.2 0x007701E0 PC1.1 0x00809C40 PC1.0 0x00809B10 XB1.0 ?.
    virtual void getFirstVertex(hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092A6B0 XB1.2.1 ? PC1.2 0x0076FC20 PC1.1 F0x008171F0 PC1.0 F0x008171A0 XB1.0 ?.
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917F10 XB1.2.1 0x8283C970 PC1.2 0x00770250 PC1.1 0x00809CB0 PC1.0 0x00809B80 XB1.0 ?.
    virtual const hkSphere* getCollisionSpheres(hkSphere*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917A10 XB1.2.1 0x8283C3F0 PC1.2 0x0076FD50 PC1.1 0x008097B0 PC1.0 0x00809680 XB1.0 ?.
    virtual void getAabb(const hkTransform&,float,hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917A50 XB1.2.1 0x8283C460 PC1.2 0x0076FD90 PC1.1 0x008097F0 PC1.0 0x008096C0 XB1.0 ?.
    virtual float getMaximumProjection(const hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009178F0 XB1.2.1 ? PC1.2 0x0076FC10 PC1.1 F0x00809690 PC1.0 F0x00809560 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917B50 XB1.2.1 0x8283C558 PC1.2 0x0076FE90 PC1.1 0x008098F0 PC1.0 0x008097C0 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&,hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917900 XB1.2.1 0x8283C1D8 PC1.2 0x0076FC40 PC1.1 0x008096A0 PC1.0 0x00809570 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
protected:
    const hkConvexShape* m_childShape;  // x64 +0x20. Name src: OR PDB
    hkTransform m_transform;  // x64 +0x30. Name src: OR PDB
};

#include <hkcollide/shape/ConvexTransform/hkConvexTransformShape.inl>

#endif
