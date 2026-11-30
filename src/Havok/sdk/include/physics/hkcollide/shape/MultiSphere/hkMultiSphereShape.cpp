// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiSphereShape.obj).

#include <string.h>
#include <hkmath/linear/hkVector4Util.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/MultiSphere/hkMultiSphereShape.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>
#include <math.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5290 XB1.2.1 ? PC1.2 F0x0077DA20 PC1.1 ? PC1.0 ? XB1.0 ?.
hkShapeType hkMultiSphereShape::getType() const { return HK_SHAPE_MULTI_SPHERE; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F52C0 XB1.2.1 0x828102B0 PC1.2 0x0074D4E0 PC1.1 0x007DC110 PC1.0 0x007DC0C0 XB1.0 ?.
void hkMultiSphereShape::calcStatistics(
    hkStatisticsCollector* collector) const
{
    collector->beginObject(
        "MultiSphere", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5300 XB1.2.1 ? PC1.2 0x0074D520 PC1.1 0x007DC150 PC1.0 0x007DC100 XB1.0 ?.
hkMultiSphereShape::hkMultiSphereShape(const hkVector4* spheres, int numSpheres)
{
    for (int i = 0; i < numSpheres; i++)
    {
        m_spheres[i].getQuad() = spheres[i].getQuad();
    }
    m_numSpheres = numSpheres;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F52A0 XB1.2.1 ? PC1.2 0x0074D4C0 PC1.1 0x007DC0F0 PC1.0 0x007DC0A0 XB1.0 ?.
void hkMultiSphereShape::getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const
{
    info.m_numSpheres = m_numSpheres;
    info.m_useBuffer = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F52B0 XB1.2.1 ? PC1.2 0x0074D4D0 PC1.1 ? PC1.0 ? XB1.0 ?.
const hkSphere* hkMultiSphereShape::getCollisionSpheres(hkSphere*) const
{
    return reinterpret_cast<const hkSphere*>(m_spheres);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5350 XB1.2.1 0x82810380 PC1.2 0x0074D570 PC1.1 0x007DC1A0 PC1.0 0x007DC150 XB1.0 ?.
hkBool hkMultiSphereShape::castRay(
    const hkShapeRayCastInput& input,
    hkShapeRayCastOutput& output) const
{
    HK_TIMER_BEGIN("rcMultiSpher", HK_NULL);

    hkBool hit(false);
    for (int sphereIndex = 0; sphereIndex < m_numSpheres; ++sphereIndex)
    {
        const float* radiusPtr = &m_spheres[sphereIndex](3);
        const hkVector4& sphere = *reinterpret_cast<const hkVector4*>(radiusPtr - 3);
        hkVector4 to;
        memcpy(&to, &input.m_to, sizeof(to));
        to.sub4(sphere);
        hkVector4 from;
        memcpy(&from, &input.m_from, sizeof(from));
        from.sub4(sphere);
        hkVector4 direction;
        direction.setSub4(to, from);

        float fromSquared;
        fromSquared = from.dot3(from);
        float projection;
        projection = direction.dot3(from);
        const float twiceProjection = projection + projection;
        if (!(twiceProjection >= 0.0f))
        {
            const float radius = *radiusPtr;
            float directionSquared;
            directionSquared = direction.dot3(direction);
            const float discriminant =
                twiceProjection * twiceProjection
                - (fromSquared - radius * radius) * directionSquared * 4.0f;
            if (!(discriminant <= 0.0f))
            {
                const float hitNumerator =
                    (-twiceProjection - sqrtf(discriminant)) * 0.5f;
                if (!(hitNumerator >= directionSquared))
                {
                    if (!(hitNumerator < 0.0f))
                    {
                        const float hitFraction = hitNumerator / directionSquared;
                        if (hitFraction < output.m_hitFraction)
                        {
                            output.m_hitFraction = hitFraction;
                            hit = true;
                            hkVector4 normal;
                            normal.setInterpolate4(from, to, hitFraction);
                            output.m_normal = normal;
                            const float inverseRadius = 1.0f / *radiusPtr;
                            output.m_shapeKey = static_cast<hkUint32>(sphereIndex);
                            output.m_normal.setMul4(inverseRadius, normal);
                        }
                    }
                }
            }
        }
    }

    HK_TIMER_END();
    return hit;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F56D0 XB1.2.1 0x828106F8 PC1.2 0x0074D8F0 PC1.1 0x007DC520 PC1.0 0x007DC4D0 XB1.0 ?.
void hkMultiSphereShape::castRayWithCollector(
    const hkShapeRayCastInput& input,
    const hkCdBody& body,
    hkRayHitCollector& collector) const
{
    hkShapeRayCastOutput output;
    output.m_hitFraction = collector.m_earlyOutHitFraction;
    if (castRay(input, output))
    {
        output.m_normal._setRotatedDir(body.getTransform().getRotation(), output.m_normal);
        collector.addRayHit(body, output);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F55E0 XB1.2.1 ? PC1.2 0x0074D800 PC1.1 0x007DC430 PC1.0 0x007DC3E0 XB1.0 ?.
void hkMultiSphereShape::getAabb(
    const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    hkVector4 transformed[8];
    int remaining = m_numSpheres;
    const hkVector4* in = m_spheres;
    hkVector4* o = transformed;
    const __m128 column0 = localToWorld.getRotation().getColumn(0).getQuad();
    const __m128 column1 = localToWorld.getRotation().getColumn(1).getQuad();
    const __m128 column2 = localToWorld.getRotation().getColumn(2).getQuad();
    const __m128 translation = localToWorld.getTranslation().getQuad();
    do
    {
        const __m128 p = in->getQuad();
        o->getQuad() = _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(column0, _mm_shuffle_ps(p, p, 0)),
                       _mm_mul_ps(column1, _mm_shuffle_ps(p, p, 0x55))),
            _mm_add_ps(_mm_mul_ps(column2, _mm_shuffle_ps(p, p, 0xaa)),
                       translation));
        ++in;
        ++o;
    }
    while (--remaining > 0);

    hkVector4 minimum; minimum.setAll(3.402823466e+38F);
    hkVector4 maximum; maximum.setAll(-3.402823466e+38F);
    for (int i = 0; i < m_numSpheres; ++i)
    {
        hkVector4 radius; radius.setBroadcast(m_spheres[i], 3);
        hkVector4 lo; lo.setSub4(transformed[i], radius);
        hkVector4 hi; hi.setAdd4(transformed[i], radius);
        minimum.setMin4(minimum, lo);
        maximum.setMax4(maximum, hi);
    }
    hkVector4 tolerance4; tolerance4.setAll(tolerance);
    out.m_min.setSub4(minimum, tolerance4);
    out.m_max.setAdd4(maximum, tolerance4);
}
