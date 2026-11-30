// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/capsule/hkcapsuleshape.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>
#include <math.h>
extern const float hkLineParallelTolerance;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F35A0 XB1.2.1 ? PC1.2 0x0074B7D0 PC1.1 0x007D9FA0 PC1.0 0x007D9F50 XB1.0 ?.
void hkCapsuleShape::getFirstVertex(hkVector4& vertexOut) const
{
    vertexOut = m_vertexB;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F3450 XB1.2.1 0x8280B418 PC1.2 0x0074B680 PC1.1 0x007D9E90 PC1.0 0x007D9E40 XB1.0 ?.
void hkCapsuleShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject(
        "CapsuleShape", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F3490 XB1.2.1 ? PC1.2 0x0074B6C0 PC1.1 0x007D9ED0 PC1.0 0x007D9E80 XB1.0 ?.
hkCapsuleShape::hkCapsuleShape(const hkVector4& vertexA, const hkVector4& vertexB, float radius)
    : hkConvexShape(radius)
{
    setVertex(0, vertexA);
    setVertex(1, vertexB);
    m_vertexA(3) = radius;
    m_vertexB(3) = radius;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F3420 XB1.2.1 ? PC1.2 0x0074B660 PC1.1 0x007D9E70 PC1.0 0x007D9E20 XB1.0 ?.
void hkCapsuleShape::getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const
{
    info.m_numSpheres = 2;
    info.m_useBuffer = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F35B0 XB1.2.1 ? PC1.2 0x0074B7E0 PC1.1 0x007D9FB0 PC1.0 0x007D9F60 XB1.0 ?.
const hkSphere* hkCapsuleShape::getCollisionSpheres(
    hkSphere* sphereBuffer) const
{
    sphereBuffer[0].getPositionAndRadius().getQuad() = m_vertexA.getQuad();
    sphereBuffer[1].getPositionAndRadius().getQuad() = m_vertexB.getQuad();
    return sphereBuffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F34E0 XB1.2.1 ? PC1.2 0x0074B710 PC1.1 0x007D9F20 PC1.0 0x007D9ED0 XB1.0 ?.
void hkCapsuleShape::getSupportingVertex(const hkVector4& direction, hkCdVertex& supportingVertex) const
{
    hkVector4 axis;
    axis.setSub4(m_vertexB, m_vertexA);
    int vertexId;
    if (hkReal(axis.dot3(direction)) < 0.0f)
    {
        supportingVertex.getQuad() = m_vertexA.getQuad();
        vertexId = 0;
    }
    else
    {
        supportingVertex.getQuad() = m_vertexB.getQuad();
        vertexId = sizeof(hkVector4);
    }
    supportingVertex.setInt24W(vertexId);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F35D0 XB1.2.1 ? PC1.2 0x0074B800 PC1.1 0x007D9FD0 PC1.0 0x007D9F80 XB1.0 ?.
void HK_CALL hkCapsuleShape::closestInfLineSegInfLineSeg(const hkVector4& A, const hkVector4& dA, const hkVector4& B, const hkVector4& dB,
    hkReal& distSquared, hkReal& t, hkReal& u, hkVector4& pointA, hkVector4& pointB)
{
    hkVector4 d12;
    d12.setSub4(B, A);
    const hkReal R = dA.dot3(dB);
    const hkReal S1 = dA.dot3(d12);
    const hkReal S2 = dB.dot3(d12);
    const hkReal D1 = dA.dot3(dA);
    const hkReal D2 = dB.dot3(dB);
    const hkReal D1D2 = D2 * D1;
    const hkReal RR = R * R;
    const hkReal denom = D1D2 - RR;
    if (hkMath::fabs(denom) > (hkMath::fabs(D1D2) + RR) * 9.5367431640625e-07f)
    {
        t = (D2 * S1 - S2 * R) / denom;
    }
    else
    {
        t = 0.0f;
    }
    const hkReal uu = (R * t - S2) / D2;
    u = uu;
    hkVector4 a;
    a.setAddMul4(A, dA, t);
    hkVector4 b;
    b.setAddMul4(B, dB, uu);
    hkVector4 diff;
    diff.setSub4(a, b);
    pointA = a;
    pointB = b;
    distSquared = diff.dot3(diff);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F37A0 XB1.2.1 ? PC1.2 0x0074B9D0 PC1.1 0x007DA1A0 PC1.0 0x007DA150 XB1.0 ?.
void HK_CALL hkCapsuleShape::closestPointLineSeg(const hkVector4& point, const hkVector4& A, const hkVector4& B, hkVector4& pointOut)
{
    hkVector4 d12;
    d12.setSub4(B, A);
    hkVector4 dA;
    dA.setSub4(A, point);
    hkReal S = d12.dot3(dA);
    const hkReal D = d12.dot3(d12);
    if ((S = -S) <= 0.0f)
    {
        pointOut = A;
        return;
    }
    if (S >= D)
    {
        pointOut = B;
        return;
    }
    pointOut.setAddMul4(A, d12, S / D);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F3EE0 XB1.2.1 ? PC1.2 0x0074C140 PC1.1 0x007DA8E0 PC1.0 0x007DA890 XB1.0 ?.
void hkCapsuleShape::getAabb(const hkTransform& localToWorld, hkReal tolerance, hkAabb& out) const
{
    hkVector4 tol4;
    tol4.setAll(tolerance + m_radius);
    hkVector4 obj[2];
    const hkVector4* v = &m_vertexA;
    const hkTransform t = localToWorld;
    int i = 2;
    hkVector4* o = obj;
    do
    {
        o->_setTransformedPos(t, *v);
        ++v;
        ++o;
    } while (--i > 0);
    out.m_min.setMin4(obj[0], obj[1]);
    out.m_min.sub4(tol4);
    out.m_max.setMax4(obj[0], obj[1]);
    out.m_max.add4(tol4);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F3880 XB1.2.1 0x8280B7B0 PC1.2 0x0074BAB0 PC1.1 0x007DA280 PC1.0 0x007DA230 XB1.0 ?.
hkBool hkCapsuleShape::castRay(
    const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
    HK_TIMER_BEGIN("rcCapsule", HK_NULL);

    {
        {
            hkVector4 closestStart;
            closestPointLineSeg(input.m_from, m_vertexA, m_vertexB, closestStart);
            hkVector4 startDelta;
            startDelta.setSub4(input.m_from, closestStart);
            if (hkReal(startDelta.length3()) < m_radius)
            {
                goto returnFalse;
            }
        }

        hkReal distSquared = HK_REAL_MAX;
        hkVector4 dir;
        dir.setSub4(input.m_to, input.m_from);
        hkVector4 dA;
        dA.setSub4(m_vertexB, m_vertexA);
        hkReal t;
        hkReal u;
        hkVector4 p;
        hkVector4 q;
        closestInfLineSegInfLineSeg(input.m_from, dir, m_vertexA, dA, distSquared, t, u, p, q);

        if (distSquared > m_radius * m_radius)
        {
            goto returnFalse;
        }

        hkVector4 axis = dA;
        hkReal axisLength;
        if (hkReal(dA.lengthSquared3()) > HK_REAL_EPSILON)
        {
            axisLength = axis.normalizeWithLength3();
        }
        else
        {
            axisLength = 0.0f;
            axis.setZero4();
        }

        hkReal proj = -hkReal(dir.dot3(axis));
        hkVector4 perp;
        perp.setAddMul4(dir, axis, proj);
        t = t - hkMath::sqrt(m_radius * m_radius - distSquared) * hkReal(perp.lengthInverse3());

        if (t >= output.m_hitFraction)
        {
            goto returnFalse;
        }

        hkReal axisStart = m_vertexA.dot3(axis);
        hkVector4 hitPoint;
        hitPoint.setInterpolate4(input.m_from, input.m_to, t);
        hkReal hitHeight = hkReal(hitPoint.dot3(axis)) - axisStart;

        if (t >= 0.0f && hitHeight > 0.0f && hitHeight < axisLength)
        {
            hkVector4 pointOnAxis;
            hkSimdReal fraction(hitHeight / axisLength);
            pointOnAxis.setInterpolate4(m_vertexA, m_vertexB, fraction);
            output.m_normal.setSub4(hitPoint, pointOnAxis);
            output.m_normal.normalize3();
            output.m_hitFraction = t;
            output.m_shapeKey = HK_INVALID_SHAPE_KEY;
            HK_TIMER_END();
            return true;
        }

        {
            hkReal fromHeight = (hkReal(input.m_from.dot3(axis)) - axisStart) / axisLength;
            hkVector4 fromAxisPoint;
            fromAxisPoint.setInterpolate4(m_vertexA, m_vertexB, fromHeight);
            hkVector4 fromDelta;
            fromDelta.setSub4(input.m_from, fromAxisPoint);
            if (hkReal(fromDelta.length3()) > m_radius && t < 0.0f)
            {
                goto returnFalse;
            }
        }

        {
            hkShapeRayCastInput capInput;
            if (hitHeight <= 0.0f)
            {
                capInput.m_from.setSub4(input.m_from, m_vertexA);
                capInput.m_to.setSub4(input.m_to, m_vertexA);
            }
            else
            {
                capInput.m_from.setSub4(input.m_from, m_vertexB);
                capInput.m_to.setSub4(input.m_to, m_vertexB);
            }
            hkSphereShape sphere(m_radius);
            HK_TIMER_END();
            return sphere.castRay(capInput, output);
        }
    }

returnFalse:
    HK_TIMER_END();
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
int hkCapsuleShape::getNumVertices() const
{
    return 2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F3440 XB1.2.1 ? PC1.2 F0x00769040 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
hkShapeType hkCapsuleShape::getType() const
{
    return HK_SHAPE_CAPSULE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F3560 XB1.2.1 ? PC1.2 0x0074B790 PC1.1 F0x008066C0 PC1.0 F0x008065A0 XB1.0 ?.
void hkCapsuleShape::convertVertexIdsToVertices(const hkUint16* ids, int count, hkCdVertex* verticesOut) const
{
    for (int i = count - 1; i >= 0; i--)
    {
        verticesOut->getQuad() =
            *(const __m128*)((const char*)&m_vertexA + *ids);
        verticesOut->setInt24W(*ids);
        ++verticesOut;
        ++ids;
    }
}
