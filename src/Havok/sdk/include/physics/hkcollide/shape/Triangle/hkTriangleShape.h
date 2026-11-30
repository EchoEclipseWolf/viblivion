// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/Triangle/hkTriangleShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_TRIANGLE_HKTRIANGLESHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_TRIANGLE_HKTRIANGLESHAPE_H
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
// CLASS hkTriangleShape. Name src: TDU PDB
class hkTriangleShape : public hkConvexShape
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkMultiSphereTriangleAgent;
	friend class hkPackedNiTriStripsShape;
public:
    hkTriangleShape(hkFinishLoadedObjectFlag);
    hkTriangleShape(const hkVector4&, const hkVector4&, const hkVector4&, float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkTriangleShape(float radius);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkVector4* getVertices() const { return &m_vertexA; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getVertex(int i) const { return (&m_vertexA)[i]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkVector4& getVertex(int i) { return (&m_vertexA)[i]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setVertex(int i, const hkVector4& vertex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914E00 XB1.2.1 0x82839190 PC1.2 0x0076D120 PC1.1 0x00806C30 PC1.0 0x00806B00 XB1.0 ?.
    virtual void getSupportingVertex(const hkVector4&, hkCdVertex&) const;
    virtual void convertVertexIdsToVertices(const hkUint16*, int, hkCdVertex*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008CE050 XB1.2.1 ? PC1.2 F0x00726320 PC1.1 0x00806700 PC1.0 F0x0079F430 XB1.0 ?.
    virtual void getFirstVertex(hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092B530 XB1.2.1 ? PC1.2 F0x00780880 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
    virtual int getNumVertices() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914880 XB1.2.1 0x82838C80 PC1.2 0x0076CBA0 PC1.1 0x00806660 PC1.0 0x00806540 XB1.0 ?.
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914980 XB1.2.1 0x82838DE8 PC1.2 0x0076CCA0 PC1.1 0x008067B0 PC1.0 0x00806680 XB1.0 ?.
    virtual const hkSphere* getCollisionSpheres(hkSphere*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009148E0 XB1.2.1 0x82838D28 PC1.2 0x0076CC00 PC1.1 0x00806710 PC1.0 0x008065E0 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009149C0 XB1.2.1 0x82838E38 PC1.2 0x0076CCE0 PC1.1 0x008067F0 PC1.0 0x008066C0 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00911780 XB1.2.1 ? PC1.2 F0x0076CB90 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009148A0 XB1.2.1 0x82838C98 PC1.2 0x0076CBC0 PC1.1 0x00806680 PC1.0 0x00806560 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Destructor is compiler-generated.
protected:
    hkVector4 m_vertexA;  // +0x10. Name src: OR PDB
    hkVector4 m_vertexB;  // +0x20. Name src: OR PDB
    hkVector4 m_vertexC;  // +0x30. Name src: OR PDB
};


// FUNCTION PC1.2.1 0x008C3F10 XB1.2.1 0x827D70E0 PC1.2 0x0071CAF0 PC1.1 0x00795090 PC1.0 0x00795AE0 XB1.0 ?.

#include <hkcollide/shape/Triangle/hkTriangleShape.inl>

#endif
