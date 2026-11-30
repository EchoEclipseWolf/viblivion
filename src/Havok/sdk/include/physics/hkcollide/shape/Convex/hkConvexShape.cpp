// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/convex/hkconvexshape.h).

#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkmath/linear/hkTransform.h>

// GLOBAL PC1.2.1 0x00B2FFE4 XB1.2.1 0x82A51984 PC1.2 0x00B25DF4 PC1.1 0x00AE6F0C PC1.0 0x00AD18FC XB1.0 ?. Name src: OR PDB
hkReal hkConvexShapeDefaultRadius = 0.05f;


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914790 XB1.2.1 0x82838B30 PC1.2 0x0076CAA0 PC1.1 0x00806570 PC1.0 0x00806450 XB1.0 ?.
float hkConvexShape::getMaximumProjection(const hkVector4& direction) const
{
    hkCdVertex supportingVertex;
    getSupportingVertex(direction, supportingVertex);
    const hkReal projection = supportingVertex.dot3(direction);
    return projection + m_radius;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7030 XB1.2.1 ? PC1.2 F0x007F14D0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
int hkConvexShape::getNumVertices() const
{
    return -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009147F0 XB1.2.1 ? PC1.2 F0x0076CB00 PC1.1 F0x008065D0 PC1.0 F0x008064B0 XB1.0 ?.
void hkConvexShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& cdBody, hkRayHitCollector& collector) const
{
    hkShapeRayCastOutput output;
    output.m_hitFraction = collector.m_earlyOutHitFraction;
    if (castRay(input, output))
    {
        output.m_shapeKey = cdBody.getShapeKey();
        output.m_normal._setRotatedDir(cdBody.getTransform().getRotation(), output.m_normal);
        collector.addRayHit(cdBody, output);
    }
}
