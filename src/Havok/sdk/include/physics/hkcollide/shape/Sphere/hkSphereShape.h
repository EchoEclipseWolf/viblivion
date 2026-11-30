// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/Sphere/hkSphereShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_SPHERE_HKSPHERESHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_SPHERE_HKSPHERESHAPE_H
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
// CLASS hkSphereShape. Name src: TDU PDB
class hkSphereShape : public hkConvexShape
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSphereShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED410 XB1.2.1 ? PC1.2 0x00745620 PC1.1 0x007D3CB0 PC1.0 0x007D3C70 XB1.0 ?.
    hkSphereShape(float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED430 XB1.2.1 ? PC1.2 0x00745640 PC1.1 0x007D3CD0 PC1.0 0x007D3C90 XB1.0 ?.
    virtual void getSupportingVertex(const hkVector4&, hkCdVertex&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED450 XB1.2.1 ? PC1.2 0x00745660 PC1.1 0x007D3CF0 PC1.0 0x007D3CB0 XB1.0 ?.
    virtual void convertVertexIdsToVertices(const hkUint16*, int, hkCdVertex*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
    virtual void getFirstVertex(hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ECC50 XB1.2.1 ? PC1.2 0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual int getNumVertices() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED3B0 XB1.2.1 ? PC1.2 0x007455C0 PC1.1 0x007D3C50 PC1.0 0x007D3C10 XB1.0 ?.
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED7B0 XB1.2.1 ? PC1.2 0x007459C0 PC1.1 0x007D4050 PC1.0 0x007D4010 XB1.0 ?.
    virtual const hkSphere* getCollisionSpheres(hkSphere*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED4A0 XB1.2.1 ? PC1.2 0x007456B0 PC1.1 0x007D3D40 PC1.0 0x007D3D00 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAAC0 XB1.2.1 ? PC1.2 F0x0077CCC0 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED3D0 XB1.2.1 0x82804688 PC1.2 0x007455E0 PC1.1 0x007D3C70 PC1.0 0x007D3C30 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED4E0 XB1.2.1 0x828047E8 PC1.2 0x007456F0 PC1.1 0x007D3D80 PC1.0 0x007D3D40 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkSphereShape() {}
};


#endif
