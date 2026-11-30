// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/hkNormalTriangleShape.cpp).

#include <hkcollide/shape/hkShapeRayCastInput.h>
#include "BSHavok/hkNormalTriangleShape.h"
#include <hkmath/linear/hkVector4.h>

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x008C3F10 XB1.2.1 ? PC1.2 F0x0071CAF0 PC1.1 F0x00795090 PC1.0 F0x00795AE0 XB1.0 ?.
// Back-facing rays (direction not against the normal) miss; others go to the triangle test.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x009154E0 XB1.2.1 0x82839A48 PC1.2 0x0076D800 PC1.1 0x00807300 PC1.0 0x008071C0 XB1.0 ?.
hkBool hkNormalTriangleShape::castRay(const hkShapeRayCastInput& arInput, hkShapeRayCastOutput& arResults) const
{
    hkVector4 normal;
    normal.setSub4(arInput.m_to, arInput.m_from);
    normal.normalize3();
    bool bres = !(Normal.dot3(normal) < 0.0f) ? false : (bool)hkTriangleShape::castRay(arInput, arResults);
    return bres;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009155C0 XB1.2.1 ? PC1.2 0x0076D8E0 PC1.1 0x008073F0 PC1.0 0x008072B0 XB1.0 ?.
void hkNormalTriangleShape::CalcNormal()
{
    hkVector4 ab;
    hkVector4 cb;
    ab.setSub4(m_vertexB, m_vertexA);
    cb.setSub4(m_vertexC, m_vertexB);
    Normal.setCross(ab, cb);
    Normal.normalize3();
}
