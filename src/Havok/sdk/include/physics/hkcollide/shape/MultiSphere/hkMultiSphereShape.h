// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/MultiSphere/hkMultiSphereShape.h).
#ifndef HK_SDK_HKCOLLIDE_SHAPE_MULTISPHERE_HKMULTISPHERESHAPE_H
#define HK_SDK_HKCOLLIDE_SHAPE_MULTISPHERE_HKMULTISPHERESHAPE_H
#include <hkbase/hkBase.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/sphererep/hkSphereRepShape.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
class hkCdBody;
struct hkCollisionSpheresInfo;
class hkFinishLoadedObjectFlag;
class hkRayHitCollector;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
class hkStatisticsCollector;

// Type location src: TDU PDB.
class hkMultiSphereShape : public hkSphereRepShape
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkMultiSphereTriangleAgent;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)  // Memory class: game new in bhkMultiSphereShape::Init pushes 0x24.
    // Type location src: inferred.
    enum test { MAX_SPHERES = 8 };
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    hkMultiSphereShape(hkMultiSphereShape*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMultiSphereShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F5300 XB1.2.1 ? PC1.2 0x0074D520 PC1.1 0x007DC150 PC1.0 0x007DC100 XB1.0 ?.
    hkMultiSphereShape(const hkVector4*,int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4* getSpheres() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getNumSpheres() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F52A0 XB1.2.1 ? PC1.2 0x0074D4C0 PC1.1 0x007DC0F0 PC1.0 0x007DC0A0 XB1.0 ?.
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F52B0 XB1.2.1 ? PC1.2 0x0074D4D0 PC1.1 ? PC1.0 ? XB1.0 ?.
    virtual const hkSphere* getCollisionSpheres(hkSphere*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F5290 XB1.2.1 ? PC1.2 F0x0077DA20 PC1.1 ? PC1.0 ? XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F52C0 XB1.2.1 0x828102B0 PC1.2 0x0074D4E0 PC1.1 0x007DC110 PC1.0 0x007DC0C0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F55E0 XB1.2.1 ? PC1.2 0x0074D800 PC1.1 0x007DC430 PC1.0 0x007DC3E0 XB1.0 ?.
    virtual void getAabb(const hkTransform&,float,hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F5350 XB1.2.1 0x82810380 PC1.2 0x0074D570 PC1.1 0x007DC1A0 PC1.0 0x007DC150 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&,hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F56D0 XB1.2.1 0x828106F8 PC1.2 0x0074D8F0 PC1.1 0x007DC520 PC1.0 0x007DC4D0 XB1.0 ?.
    virtual void castRayWithCollector(const hkShapeRayCastInput&,const hkCdBody&,hkRayHitCollector&) const;
    // FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
    virtual ~hkMultiSphereShape() {}
protected:
    int m_numSpheres;  // x64 +0x18. Name src: OR PDB
    hkVector4 m_spheres[8];  // x64 +0x20. Name src: OR PDB
};

#include <hkcollide/shape/MultiSphere/hkMultiSphereShape.inl>

#endif
