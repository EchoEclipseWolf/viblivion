// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/Capsule/hkCapsuleShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_CAPSULE_HKCAPSULESHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_CAPSULE_HKCAPSULESHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
class hkCdVertex;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
#include <hkcollide/shape/hkShapeType.h>
class hkSphere;
#include <hkcollide/shape/sphererep/hkSphereRepShape.h>
class hkStatisticsCollector;

// Type location src: TDU PDB.
// CLASS hkCapsuleShape. Name src: TDU PDB
class hkCapsuleShape : public hkConvexShape
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkCapsuleShape;
public:
    hkCapsuleShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F3490 XB1.2.1 ? PC1.2 0x0074B6C0 PC1.1 0x007D9ED0 PC1.0 0x007D9E80 XB1.0 ?.
    hkCapsuleShape(const hkVector4&, const hkVector4&, float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkVector4* getVertices() const { return &m_vertexA; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getVertex(int i) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setVertex(int i, const hkVector4& vertex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F34E0 XB1.2.1 ? PC1.2 0x0074B710 PC1.1 0x007D9F20 PC1.0 0x007D9ED0 XB1.0 ?.
    virtual void getSupportingVertex(const hkVector4&, hkCdVertex&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F3560 XB1.2.1 ? PC1.2 0x0074B790 PC1.1 F0x008066C0 PC1.0 F0x008065A0 XB1.0 ?.
    virtual void convertVertexIdsToVertices(const hkUint16*, int, hkCdVertex*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F35A0 XB1.2.1 ? PC1.2 0x0074B7D0 PC1.1 0x007D9FA0 PC1.0 0x007D9F50 XB1.0 ?.
    virtual void getFirstVertex(hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual int getNumVertices() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F3420 XB1.2.1 ? PC1.2 0x0074B660 PC1.1 0x007D9E70 PC1.0 0x007D9E20 XB1.0 ?.
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F35B0 XB1.2.1 ? PC1.2 0x0074B7E0 PC1.1 0x007D9FB0 PC1.0 0x007D9F60 XB1.0 ?.
    virtual const hkSphere* getCollisionSpheres(hkSphere*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F3880 XB1.2.1 0x8280B7B0 PC1.2 0x0074BAB0 PC1.1 0x007DA280 PC1.0 0x007DA230 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F3440 XB1.2.1 ? PC1.2 F0x00769040 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F3450 XB1.2.1 0x8280B418 PC1.2 0x0074B680 PC1.1 0x007D9E90 PC1.0 0x007D9E40 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F37A0 XB1.2.1 ? PC1.2 0x0074B9D0 PC1.1 0x007DA1A0 PC1.0 0x007DA150 XB1.0 ?.
    static void HK_CALL closestPointLineSeg(const hkVector4&, const hkVector4&, const hkVector4&, hkVector4&);
    static void HK_CALL closestInfLineSegInfLineSeg(const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&, float&, float&, float&, hkVector4&, hkVector4&);
protected:
    hkVector4 m_vertexA;  // +0x10. Name src: OR PDB
    hkVector4 m_vertexB;  // +0x20. Name src: OR PDB
};


#include <hkcollide/shape/Capsule/hkCapsuleShape.inl>

#endif
