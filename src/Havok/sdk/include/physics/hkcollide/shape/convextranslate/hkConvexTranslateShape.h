// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexTranslateShape.obj).
// A convex shape that offsets m_childShape by m_translation; modelled on hkConvexTransformShape.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_CONVEX_CONVEXTRANSLATE_HKCONVEXTRANSLATESHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_CONVEX_CONVEXTRANSLATE_HKCONVEXTRANSLATESHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/sphererep/hkSphereRepShape.h>
#include <hkmath/linear/hkVector4.h>
class hkCdVertex;
class hkAabb;
class hkTransform;
class hkStatisticsCollector;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;

// Type location src: TDU PDB.
class hkConvexTranslateShape : public hkConvexShape
{
public:
    // Name src: OR PDB
    HK_DECLARE_REFLECTION();
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    hkConvexTranslateShape(const hkConvexShape* childShape, const hkVector4& translation);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConvexTranslateShape(hkFinishLoadedObjectFlag f) : hkConvexShape(f) {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkConvexTranslateShape() { const_cast<hkConvexShape*>(m_childShape)->removeReference(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A880 XB1.2.1 0x8285BAC0 PC1.2 0x00782BC0 PC1.1 0x008173C0 PC1.0 0x00817370 XB1.0 ?.
    virtual void getSupportingVertex(const hkVector4&, hkCdVertex&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A8C0 XB1.2.1 0x8285BB20 PC1.2 0x00782C00 PC1.1 0x00817400 PC1.0 0x008173B0 XB1.0 ?.
    virtual void convertVertexIdsToVertices(const hkUint16*, int, hkCdVertex*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A910 XB1.2.1 0x8285BB80 PC1.2 0x00782C50 PC1.1 0x00817450 PC1.0 0x00817400 XB1.0 ?.
    virtual void getFirstVertex(hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A6B0 XB1.2.1 0x8283C190 PC1.2 F0x0076FC20 PC1.1 0x008171F0 PC1.0 0x008171A0 XB1.0 ?.
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A940 XB1.2.1 0x8285BBE0 PC1.2 0x00782C80 PC1.1 0x00817480 PC1.0 0x00817430 XB1.0 ?.
    virtual const hkSphere* getCollisionSpheres(hkSphere*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A9F0 XB1.2.1 0x8285BCD0 PC1.2 0x00782D30 PC1.1 0x00817530 PC1.0 0x008174E0 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A730 XB1.2.1 0x8285B908 PC1.2 0x00782A70 PC1.1 0x00817270 PC1.0 0x00817220 XB1.0 ?.
    virtual float getMaximumProjection(const hkVector4&) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00928450 XB1.2.1 ? PC1.2 F0x00780790 PC1.1 F0x008171E0 PC1.0 F0x00814F30 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A780 XB1.2.1 0x8285B970 PC1.2 0x00782AC0 PC1.1 0x008172C0 PC1.0 0x00817270 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A6D0 XB1.2.1 0x8285B7E0 PC1.2 0x00782A10 PC1.1 0x00817210 PC1.0 0x008171C0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    const hkConvexShape* m_childShape;  // +0x10. Name src: inferred
    unsigned char m_childPad[12];       // +0x14 (child-container remainder). Name src: inferred
    hkVector4 m_translation;            // +0x20. Name src: inferred
};

#endif
