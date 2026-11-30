// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/ConvexVertices/hkConvexVerticesShape.h).
#ifndef HK_SDK_HKCOLLIDE_SHAPE_CONVEXVERTICES_HKCONVEXVERTICESSHAPE_H
#define HK_SDK_HKCOLLIDE_SHAPE_CONVEXVERTICES_HKCONVEXVERTICESSHAPE_H
#include <hkbase/hkBase.h>
#include <hkbase/htl/hkArray.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/sphererep/hkSphereRepShape.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
class hkCdVertex;
struct hkCollisionSpheresInfo;
class hkFinishLoadedObjectFlag;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
class hkStatisticsCollector;
struct hkStridedVertices;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D24E0 XB1.2.1 0x827E62B0 PC1.2 0x0072A750 PC1.1 0x007A6300 PC1.0 0x007A6450 XB1.0 ?.
// Type location src: TDU PDB.
class hkConvexVerticesShape : public hkConvexShape
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    // Type location src: inferred.
    struct FourVectors
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        // Type location src: inferred.
        struct DefaultStruct
        {
        public:
        };
        FourVectors(hkConvexVerticesShape::FourVectors*);
        FourVectors(const hkConvexVerticesShape::FourVectors&);
        FourVectors();
        hkVector4 m_x;  // x64 +0x0. Name src: OR PDB
        hkVector4 m_y;  // x64 +0x10. Name src: OR PDB
        hkVector4 m_z;  // x64 +0x20. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexVerticesShape(hkFinishLoadedObjectFlag);
    hkConvexVerticesShape(hkConvexVerticesShape::FourVectors*,int,hkVector4*,int,const hkAabb&,float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917720 XB1.2.1 0x8283BFA8 PC1.2 0x0076FA40 PC1.1 0x008094D0 PC1.0 0x008093A0 XB1.0 ?.
    hkConvexVerticesShape(hkStridedVertices,const hkArray<hkVector4>&,float);
    void getOriginalVertices(hkArray<hkVector4>&) const;
    const hkArray<hkVector4>& getPlaneEquations() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917290 XB1.2.1 0x8283BC80 PC1.2 0x0076F5B0 PC1.1 0x00809040 PC1.0 0x00808F10 XB1.0 ?.
    void copyVertexData(const float*,int,int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00916C00 XB1.2.1 0x8283B658 PC1.2 0x0076EF20 PC1.1 0x008089B0 PC1.0 0x00808880 XB1.0 ?.
    virtual void getSupportingVertex(const hkVector4&,hkCdVertex&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00916DD0 XB1.2.1 ? PC1.2 0x0076F0F0 PC1.1 0x00808B80 PC1.0 0x00808A50 XB1.0 ?.
    virtual void convertVertexIdsToVertices(const unsigned short*,int,hkCdVertex*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00916BD0 XB1.2.1 ? PC1.2 0x0076EEF0 PC1.1 0x00808980 PC1.0 0x00808850 XB1.0 ?.
    virtual void getFirstVertex(hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009176F0 XB1.2.1 ? PC1.2 F0x0076FA10 PC1.1 F0x008094A0 PC1.0 F0x00809370 XB1.0 ?.
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009174D0 XB1.2.1 ? PC1.2 0x0076F7F0 PC1.1 0x00809280 PC1.0 0x00809150 XB1.0 ?.
    virtual const hkSphere* getCollisionSpheres(hkSphere*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917640 XB1.2.1 ? PC1.2 0x0076F960 PC1.1 0x008093F0 PC1.0 0x008092C0 XB1.0 ?.
    virtual void getAabb(const hkTransform&,float,hkAabb&) const;
    virtual hkBool castRay(const hkShapeRayCastInput&,hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009107B0 XB1.2.1 ? PC1.2 F0x00768A40 PC1.1 F0x00405350 PC1.0 F0x00802580 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917670 XB1.2.1 0x8283BE70 PC1.2 0x0076F990 PC1.1 0x00809420 PC1.0 0x008092F0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
protected:
    hkVector4 m_aabbHalfExtents;  // x64 +0x20. Name src: OR PDB
    hkVector4 m_aabbCenter;  // x64 +0x30. Name src: OR PDB
    hkArray<hkConvexVerticesShape::FourVectors> m_rotatedVertices;  // x64 +0x40. Name src: OR PDB
    int m_numVertices;  // x64 +0x50. Name src: OR PDB
    hkArray<hkVector4> m_planeEquations;  // x64 +0x58. Name src: OR PDB
};

#endif
