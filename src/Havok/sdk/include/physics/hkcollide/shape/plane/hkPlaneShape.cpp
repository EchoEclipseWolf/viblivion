// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/plane/hkplaneshape.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/plane/hkPlaneShape.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkmath/basetypes/hkSphere.h>
extern const __m128 hkAbsMask;
extern const __m128 g_absMask;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914F80 XB1.2.1 ? PC1.2 0x0076D2A0 PC1.1 F0x00806DA0 PC1.0 F0x008A1FA0 XB1.0 ?.
hkShapeType hkPlaneShape::getType() const { return HK_SHAPE_PLANE; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914F90 XB1.2.1 0x828392F0 PC1.2 0x0076D2B0 PC1.1 0x00806DB0 PC1.0 0x00806C70 XB1.0 ?.
void hkPlaneShape::calcStatistics(hkStatisticsCollector*c)const
{c->beginObject("PlaneShape",hkStatisticsCollector::MEMORY_SHARED,this);c->endObject();}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914FD0 XB1.2.1 ? PC1.2 0x0076D2F0 PC1.1 0x00806DF0 PC1.0 0x00806CB0 XB1.0 ?.
hkPlaneShape::hkPlaneShape(const hkVector4& plane, const hkVector4& aabbCenter, const hkVector4& aabbHalfExtents)
{
    m_plane.getQuad() = plane.getQuad();
    m_plane(3) = -(float)plane.dot3(aabbCenter);
    m_aabbCenter.getQuad() = aabbCenter.getQuad();
    m_aabbHalfExtents.getQuad() = aabbHalfExtents.getQuad();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00915230 XB1.2.1 0x82839688 PC1.2 0x0076D550 PC1.1 0x00807050 PC1.0 0x00806F10 XB1.0 ?.
void hkPlaneShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& cdBody, hkRayHitCollector& collector) const
{
    hkShapeRayCastOutput output;
    output.m_hitFraction = collector.m_earlyOutHitFraction;
    if (castRay(input, output))
    {
        output.m_normal.setRotatedDir(((const hkTransform*)cdBody.getMotionState())->getRotation(), output.m_normal);
        collector.addRayHit(cdBody, output);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00915050 XB1.2.1 0x828393D8 PC1.2 0x0076D370 PC1.1 0x00806E70 PC1.0 0x00806D30 XB1.0 ?.
hkBool hkPlaneShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const
{
    HK_TIMER_BEGIN("rcPlane", HK_NULL);
    do
    {
        const hkReal startDist = m_plane.dot4xyz1(input.m_from);
        if (startDist < 0.0f) break;
        const hkReal endDist = m_plane.dot4xyz1(input.m_to);
        if (endDist >= 0.0f) break;
        const hkReal fraction = startDist / (startDist - endDist);
        hkVector4 hit;
        hit.setInterpolate4(input.m_from, input.m_to, fraction);
        hit.sub4(m_aabbCenter);
        hit.setAbs4(hit);
        if ((hit.compareLessThanEqual4(m_aabbHalfExtents) & HK_VECTOR3_COMPARE_MASK_XYZ) != HK_VECTOR3_COMPARE_MASK_XYZ) break;
        results.m_hitFraction = fraction;
        results.m_normal = m_plane;
        results.m_shapeKey = 0xffffffff;
        HK_TIMER_END();
        return true;
    } while (false);
    HK_TIMER_END();
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00915290 XB1.2.1 0x82839730 PC1.2 0x0076D5B0 PC1.1 0x008070B0 PC1.0 0x00806F70 XB1.0 ?.
void hkPlaneShape::castSphere(const hkHeightFieldShape::hkSphereCastInput& input, const hkCdBody& cdBody, hkRayHitCollector& collector) const
{
    const hkReal radius = input.m_radius;
    const hkReal startDist = hkReal(m_plane.dot4xyz1(input.m_from)) - radius;
    const hkReal endDist = hkReal(m_plane.dot4xyz1(input.m_to)) - radius;
    if (!(endDist >= 0.0f))
    {
        const hkReal delta = startDist - endDist;
        if (!(delta < input.m_maxExtraPenetration))
        {
            const hkReal fraction = (startDist <= 0.0f) ? 0.0f : startDist / delta;
            hkVector4 hit;
            hit.setInterpolate4(input.m_from, input.m_to, fraction);
            hit.sub4(m_aabbCenter);
            hit.setAbs4(hit);
            if ((hit.compareLessThanEqual4(m_aabbHalfExtents) & HK_VECTOR3_COMPARE_MASK_XYZ) == HK_VECTOR3_COMPARE_MASK_XYZ)
            {
                hkShapeRayCastOutput results;
                results.m_normal = m_plane;
                results.m_shapeKey = 0xffffffff;
                results.m_hitFraction = fraction;
                collector.addRayHit(cdBody, results);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009153F0 XB1.2.1 ? PC1.2 0x0076D710 PC1.1 0x00807210 PC1.0 0x008070D0 XB1.0 ?.
void hkPlaneShape::collideSpheres(const hkHeightFieldShape::CollideSpheresInput& input, hkVector4* outputArray) const
{
    const hkSphere* sphere = input.m_spheres;
    int i = input.m_numSpheres - 1;
    if (i >= 0)
    {
        hkReal* w = &outputArray->operator()(3);
        int n = i + 1;
        do
        {
            hkVector4 rel;
            rel.setSub4(sphere->getPosition(), m_aabbCenter);
            rel.setAbs4(rel);
            if ((rel.compareLessThanEqual4(m_aabbHalfExtents) & HK_VECTOR3_COMPARE_MASK_XYZ) == HK_VECTOR3_COMPARE_MASK_XYZ)
            {
                *reinterpret_cast<hkVector4*>(w - 3) = m_plane;
                *w = m_plane.dot4xyz1(sphere->getPosition());
            }
            else
            {
                *w = HK_REAL_MAX;
            }
            w += 4;
            sphere++;
        } while (--n);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009154B0 XB1.2.1 ? PC1.2 0x0076D7D0 PC1.1 0x008072D0 PC1.0 0x00807190 XB1.0 ?.
void hkPlaneShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    hkAabbUtil::calcAabb(localToWorld, m_aabbHalfExtents, m_aabbCenter, tolerance, out);
}
