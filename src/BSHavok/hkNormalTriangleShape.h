// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/hkNormalTriangleShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_TRIANGLE_HKNORMALTRIANGLESHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_TRIANGLE_HKNORMALTRIANGLESHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>

// Type location src: OR PDB.
class hkNormalTriangleShape : public hkTriangleShape
{
	friend class bhkBackfaceCollisionListener;
	friend class hkNiTriStripsShape;
	friend class hkPackedNiTriStripsShape;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkNormalTriangleShape(float radius) : hkTriangleShape(radius) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009155C0 XB1.2.1 ? PC1.2 0x0076D8E0 PC1.1 0x008073F0 PC1.0 0x008072B0 XB1.0 ?.
    void CalcNormal();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x009154E0 XB1.2.1 0x82839A48 PC1.2 0x0076D800 PC1.1 0x00807300 PC1.0 0x008071C0 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput& arInput, hkShapeRayCastOutput& arResults) const;

protected:
    hkVector4 Normal;  // +0x40. Name src: OR PDB
public:
public:
};


#endif
