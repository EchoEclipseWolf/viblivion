// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/plane/hkPlaneShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_PLANE_HKPLANESHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_PLANE_HKPLANESHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/heightfield/hkHeightFieldShape.h>
class hkCdBody;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkRayHitCollector;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
#include <hkcollide/shape/hkShapeType.h>
class hkStatisticsCollector;

// Type location src: TDU PDB.
// CLASS hkPlaneShape. Name src: TDU PDB
class hkPlaneShape : public hkHeightFieldShape
{
	friend class bhkPlaneShape;
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkPlaneShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914FD0 XB1.2.1 ? PC1.2 0x0076D2F0 PC1.1 0x00806DF0 PC1.0 0x00806CB0 XB1.0 ?.
    hkPlaneShape(const hkVector4&, const hkVector4&, const hkVector4&);
    hkPlaneShape(const hkVector4&, const hkAabb&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009154B0 XB1.2.1 ? PC1.2 0x0076D7D0 PC1.1 0x008072D0 PC1.0 0x00807190 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914F80 XB1.2.1 ? PC1.2 0x0076D2A0 PC1.1 F0x00806DA0 PC1.0 F0x008A1FA0 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914F90 XB1.2.1 0x828392F0 PC1.2 0x0076D2B0 PC1.1 0x00806DB0 PC1.0 0x00806C70 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00915050 XB1.2.1 0x828393D8 PC1.2 0x0076D370 PC1.1 0x00806E70 PC1.0 0x00806D30 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00915230 XB1.2.1 0x82839688 PC1.2 0x0076D550 PC1.1 0x00807050 PC1.0 0x00806F10 XB1.0 ?.
    virtual void castRayWithCollector(const hkShapeRayCastInput&, const hkCdBody&, hkRayHitCollector&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00915290 XB1.2.1 0x82839730 PC1.2 0x0076D5B0 PC1.1 0x008070B0 PC1.0 0x00806F70 XB1.0 ?.
    virtual void castSphere(const hkHeightFieldShape::hkSphereCastInput&, const hkCdBody&, hkRayHitCollector&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009153F0 XB1.2.1 ? PC1.2 0x0076D710 PC1.1 0x00807210 PC1.0 0x008070D0 XB1.0 ?.
    virtual void collideSpheres(const hkHeightFieldShape::CollideSpheresInput&, hkVector4*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getPlane() const { return m_plane; }
    // FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
    virtual ~hkPlaneShape() {}
protected:
    hkVector4 m_plane;  // +0x10. Name src: OR PDB
    hkVector4 m_aabbCenter;  // +0x20. Name src: OR PDB
    hkVector4 m_aabbHalfExtents;  // +0x30. Name src: OR PDB
};


#endif
