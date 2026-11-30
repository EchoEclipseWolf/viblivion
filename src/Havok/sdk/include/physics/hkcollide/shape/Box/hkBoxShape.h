// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/Box/hkBoxShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_BOX_HKBOXSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_BOX_HKBOXSHAPE_H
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
// CLASS hkBoxShape. Name src: TDU PDB
class hkBoxShape : public hkConvexShape
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkBoxBoxAgent;
	friend class hkSphereBoxAgent;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBoxShape(hkFinishLoadedObjectFlag);
    hkBoxShape(const hkVector4&, float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getHalfExtents() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setHalfExtents(const hkVector4& v) { m_halfExtents = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE090 XB1.2.1 ? PC1.2 0x00726360 PC1.1 0x0079F1F0 PC1.0 0x0079F470 XB1.0 ?.
    virtual void getSupportingVertex(const hkVector4&, hkCdVertex&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE0D0 XB1.2.1 ? PC1.2 0x007263A0 PC1.1 0x0079F230 PC1.0 0x0079F4B0 XB1.0 ?.
    virtual void convertVertexIdsToVertices(const hkUint16*, int, hkCdVertex*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE050 XB1.2.1 ? PC1.2 0x00726320 PC1.1 F0x00806700 PC1.0 0x0079F430 XB1.0 ?.
    virtual void getFirstVertex(hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CDF10 XB1.2.1 ? PC1.2 0x007261E0 PC1.1 0x0079F080 PC1.0 0x0079F2F0 XB1.0 ?.
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE130 XB1.2.1 ? PC1.2 0x00726400 PC1.1 0x0079F290 PC1.0 0x0079F510 XB1.0 ?.
    virtual const hkSphere* getCollisionSpheres(hkSphere*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE060 XB1.2.1 ? PC1.2 0x00726330 PC1.1 0x0079F1C0 PC1.0 0x0079F440 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE1B0 XB1.2.1 0x827E3C28 PC1.2 0x00726480 PC1.1 0x0079F310 PC1.0 0x0079F590 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CDF00 XB1.2.1 ? PC1.2 0x007261D0 PC1.1 F0x00412350 PC1.0 0x0079F2E0 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CDEE0 XB1.2.1 0x827E38D8 PC1.2 0x007261B0 PC1.1 0x0079F060 PC1.0 0x0079F2C0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
    virtual ~hkBoxShape() {}
protected:
    hkVector4 m_halfExtents;  // +0x10. Name src: OR PDB
};


#include <hkcollide/shape/box/hkBoxShape.inl>

#endif
