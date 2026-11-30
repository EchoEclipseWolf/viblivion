// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/Cylinder/hkCylinderShape.h).
#ifndef HK_SDK_HKCOLLIDE_SHAPE_CYLINDER_HKCYLINDERSHAPE_H
#define HK_SDK_HKCOLLIDE_SHAPE_CYLINDER_HKCYLINDERSHAPE_H
#include <hkbase/hkBase.h>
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

// Type location src: TDU PDB.
class hkCylinderShape : public hkConvexShape
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)  // Memory class: game new in bhkCylinderShape::Init pushes 0x24.
    // Type location src: inferred.
    enum VertexIdEncoding { VERTEX_ID_ENCODING_IS_BASE_A_SHIFT = 7, VERTEX_ID_ENCODING_SIN_SIGN_SHIFT = 6, VERTEX_ID_ENCODING_COS_SIGN_SHIFT = 5, VERTEX_ID_ENCODING_IS_SIN_LESSER_SHIFT = 4, VERTEX_ID_ENCODING_VALUE_MASK = 15 };
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    hkCylinderShape(hkCylinderShape*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCylinderShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F3230 XB1.2.1 0x82810070 PC1.2 0x0074B470 PC1.1 0x007D9C80 PC1.0 0x007D9C30 XB1.0 ?.
    hkCylinderShape(const hkVector4&,const hkVector4&,float,float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getVertex(int i) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F2260 XB1.2.1 ? PC1.2 0x0074A490 PC1.1 0x007D8CB0 PC1.0 0x007D8C60 XB1.0 ?.
    float getCylinderRadius() const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void setCylinderRadius(float radius)
    {
        m_cylRadius = radius;
        m_vertexA(3) = radius + m_radius;
        m_vertexB(3) = radius + m_radius;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F2300 XB1.2.1 ? PC1.2 0x0074A540 PC1.1 0x007D8D50 PC1.0 0x007D8D00 XB1.0 ?.
    void presetPerpendicularVector();
private:
    void decodeVertexId(unsigned short,hkVector4&) const;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F24A0 XB1.2.1 ? PC1.2 0x0074A6E0 PC1.1 0x007D8EF0 PC1.0 0x007D8EA0 XB1.0 ?.
    virtual void getSupportingVertex(const hkVector4&,hkCdVertex&) const;
    virtual void convertVertexIdsToVertices(const unsigned short*,int,hkCdVertex*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F2860 XB1.2.1 ? PC1.2 0x0074AAA0 PC1.1 0x007D92B0 PC1.0 0x007D9260 XB1.0 ?.
    virtual void getFirstVertex(hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B1690 XB1.2.1 ? PC1.2 0x00709AB0 PC1.1 0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
    virtual int getNumVertices() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F2270 XB1.2.1 0x8280F2E8 PC1.2 0x0074A4A0 PC1.1 0x007D8CC0 PC1.0 0x007D8C70 XB1.0 ?.
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F2870 XB1.2.1 0x8280F920 PC1.2 0x0074AAB0 PC1.1 0x007D92C0 PC1.0 0x007D9270 XB1.0 ?.
    virtual const hkSphere* getCollisionSpheres(hkSphere*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F29A0 XB1.2.1 0x8280FAA8 PC1.2 0x0074ABE0 PC1.1 0x007D93F0 PC1.0 0x007D93A0 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&,hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F32C0 XB1.2.1 ? PC1.2 0x0074B500 PC1.1 0x007D9D10 PC1.0 0x007D9CC0 XB1.0 ?.
    virtual void getAabb(const hkTransform&,float,hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EA740 XB1.2.1 ? PC1.2 0x0074A4C0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F2290 XB1.2.1 0x8280F300 PC1.2 0x0074A4D0 PC1.1 0x007D8CE0 PC1.0 0x007D8C90 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
    virtual ~hkCylinderShape() {}
protected:
    float m_cylRadius;  // x64 +0x20. Name src: OR PDB
    hkVector4 m_vertexA;  // x64 +0x30. Name src: OR PDB
    hkVector4 m_vertexB;  // x64 +0x40. Name src: OR PDB
    hkVector4 m_perpendicular1;  // x64 +0x50. Name src: OR PDB
    hkVector4 m_perpendicular2;  // x64 +0x60. Name src: OR PDB
private:
    // Name src: TDU PDB.
    // Name src: OR PDB.
    static float s_virtualTesselationParameter;
    static float s_virtualTesselationParameterInv;
    static float s_intRoundUpThreshold;
    // Name src: Havok 5.1.
    // FUNCTION PC1.2.1 0x008F22B0 XB1.2.1 ? PC1.2 0x0074A4F0 PC1.1 0x007D8D00 PC1.0 0x007D8CB0 XB1.0 ?.
    static float initRoundUpThreshold();
};

#include <hkcollide/shape/Cylinder/hkCylinderShape.inl>

#endif
