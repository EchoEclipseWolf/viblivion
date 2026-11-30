// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/hkshape.h).

#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0430 XB1.2.1 0x82809058 PC1.2 0x00748660 PC1.1 0x007D6E80 PC1.0 0x007D6E40 XB1.0 ?.
float hkShape::getMaximumProjection(const hkVector4& direction) const
{
    hkTransform identity;
    identity.setIdentity();
    hkAabb aabb;
    getAabb(identity, 0.0f, aabb);
    hkSimdReal h1(0.5f), h2(0.5f);
    hkVector4 center; center.setAdd4(aabb.m_max, aabb.m_min); center.mul4(h1);
    hkVector4 extent; extent.setSub4(aabb.m_max, aabb.m_min); extent.mul4(h2);
    hkVector4Util::mulSigns4(extent, direction);
    extent.add4(center);
    return extent.dot3(direction);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009147F0 XB1.2.1 0x82838BA0 PC1.2 0x0076CB00 PC1.1 0x008065D0 PC1.0 0x008064B0 XB1.0 ?.
void hkShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& cdBody, hkRayHitCollector& collector) const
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
