// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCylinderShape.obj).

#include <string.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/Cylinder/hkCylinderShape.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>
#include <math.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F2260 XB1.2.1 ? PC1.2 0x0074A490 PC1.1 0x007D8CB0 PC1.0 0x007D8C60 XB1.0 ?.
float hkCylinderShape::getCylinderRadius() const
{
    return m_cylRadius;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F2290 XB1.2.1 0x8280F300 PC1.2 0x0074A4D0 PC1.1 0x007D8CE0 PC1.0 0x007D8C90 XB1.0 ?.
void hkCylinderShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject(
        "Cylinder", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F2860 XB1.2.1 ? PC1.2 0x0074AAA0 PC1.1 0x007D92B0 PC1.0 0x007D9260 XB1.0 ?.
void hkCylinderShape::getFirstVertex(hkVector4& vertexOut) const
{
    vertexOut.getQuad() = m_vertexB.getQuad();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1690 XB1.2.1 ? PC1.2 0x00709AB0 PC1.1 0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
int hkCylinderShape::getNumVertices() const
{
	return -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EA740 XB1.2.1 ? PC1.2 0x0074A4C0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
hkShapeType hkCylinderShape::getType() const
{
	return HK_SHAPE_CYLINDER;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F2270 XB1.2.1 0x8280F2E8 PC1.2 0x0074A4A0 PC1.1 0x007D8CC0 PC1.0 0x007D8C70 XB1.0 ?.
void hkCylinderShape::getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const
{
	info.m_numSpheres = 16;
	info.m_useBuffer = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F2720 XB1.2.1 0x8280F7A8 PC1.2 0x0074A960 PC1.1 0x007D9170 PC1.0 0x007D9120 XB1.0 ?.
void hkCylinderShape::convertVertexIdsToVertices(const hkUint16* ids, int n, hkCdVertex* out) const
{
	for (int i = n - 1; i >= 0; i--)
	{
			hkUint16 id = *ids;
		int value = id & 15;
		hkBool isBaseA = ((id >> 7) & 1) != 0;
		bool sinSign = ((id >> 6) & 1) != 0;
		bool isSinLesser = ((id >> 4) & 1) != 0;
		hkBool cosSign = ((id >> 5) & 1) != 0;
		float a = (value + 0.5f) * s_virtualTesselationParameterInv;
		float u, v;
		if (isSinLesser) { u = a; v = (float)sqrt(1.0f - a * a); }
		else { v = a; u = (float)sqrt(1.0f - a * a); }
		if (!sinSign) u = -u;
		if (!cosSign) v = -v;
		hkVector4 dir; dir.setMul4(v, m_perpendicular1);
		dir.addMul4(u, m_perpendicular2);
		const hkVector4& base = (&m_vertexA)[1 - isBaseA];
		out->setAddMul4(base, dir, m_cylRadius);
		out->setInt24W(*ids);
		out++;
		ids++;
	}
}

// Name src: TDU map.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkCylinderShape::decodeVertexId(hkUint16 code, hkVector4& result) const
{
	hkBool isBaseA = ((code >> 7) & 1) != 0;
	hkBool sinSign = ((code >> 6) & 1) != 0;
	hkBool isSinLesser = ((code >> 4) & 1) != 0;
	hkBool cosSign = ((code >> 5) & 1) != 0;
	int value = code & 15;
	float a = (value + 0.5f) * s_virtualTesselationParameterInv;
	float u, v;
	if (isSinLesser) { u = a; v = (float)sqrt(1.0f - a * a); }
	else { v = a; u = (float)sqrt(1.0f - a * a); }
	if (!sinSign) u = -u;
	if (!cosSign) v = -v;
	hkVector4 dir; dir.setMul4(v, m_perpendicular1);
	dir.addMul4(u, m_perpendicular2);
	const hkVector4& base = (&m_vertexA)[1 - isBaseA];
	result.setAddMul4(base, dir, m_cylRadius);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F24A0 XB1.2.1 ? PC1.2 0x0074A6E0 PC1.1 0x007D8EF0 PC1.0 0x007D8EA0 XB1.0 ?.
void hkCylinderShape::getSupportingVertex(const hkVector4& direction, hkCdVertex& vertexOut) const
{
	hkVector4 axis;
	axis.setSub4(m_vertexB, m_vertexA);
	hkReal p2 = m_perpendicular1.dot3(direction);
	hkReal p1 = m_perpendicular2.dot3(direction);
	hkReal lengthSquared = p2 * p2 + p1 * p1;
	hkReal s1, s2;
	int s1Positive;
	int s2Positive;
	if (lengthSquared >= 1.4210855e-14f)
	{
		hkReal inverseLength = 1.0f / static_cast<hkReal>(sqrt(lengthSquared));
		s1 = p1 * inverseLength;
		s2 = p2 * inverseLength;
	}
	else
	{
		s1 = 0.0f;
		s2 = 1.0f;
	}
	s1Positive = s1 >= 0.0f;
	s2Positive = s2 >= 0.0f;
	hkReal absS1 = hkMath::fabs(s1);
	hkReal absS2 = hkMath::fabs(s2);
	int firstIsLesser = absS1 <= absS2 ? 1 : 0;
	hkReal lesser = firstIsLesser ? absS1 : absS2;
	int baseIsA = axis.dot3(direction) <= 0.0f ? 1 : 0;
	int value = hkMath::hkToIntFast(s_virtualTesselationParameter * lesser - s_intRoundUpThreshold + 0.05f);
	unsigned int id = ((firstIsLesser + 2 * (s2Positive + 2 * (s1Positive + 2 * baseIsA))) << 4) + value;
	decodeVertexId((hkUint16)id, vertexOut);
	vertexOut.setInt24W(id);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F2870 XB1.2.1 0x8280F920 PC1.2 0x0074AAB0 PC1.1 0x007D92C0 PC1.0 0x007D9270 XB1.0 ?.
const hkSphere* hkCylinderShape::getCollisionSpheres(hkSphere* sphereBuffer) const
{
	hkReal diagonal = 0.70710677f * m_cylRadius;
	const hkSimdReal diagonalRadius(diagonal);
	const hkSimdReal diagonalRadius2(diagonal);
	const hkSimdReal radius1(m_cylRadius);
	hkVector4 perpendicular1;
	perpendicular1.setMul4(radius1, m_perpendicular1);
	const hkSimdReal radius2(m_cylRadius);
	hkVector4 perpendicular2;
	perpendicular2.setMul4(radius2, m_perpendicular2);
	hkVector4 basisPlus;
	basisPlus.setAdd4(m_perpendicular1, m_perpendicular2);
	hkVector4 basisMinus;
	basisMinus.setSub4(m_perpendicular1, m_perpendicular2);
	hkVector4 diagonalPlus;
	diagonalPlus.setMul4(diagonalRadius, basisPlus);
	hkVector4 diagonalMinus;
	diagonalMinus.setMul4(diagonalRadius2, basisMinus);
	perpendicular1.zeroElement(3);
	perpendicular2.zeroElement(3);
	diagonalPlus.zeroElement(3);
	diagonalMinus.zeroElement(3);

	hkSphere* spheres = sphereBuffer + 2;
	const hkVector4* vertex = &m_vertexA;
	int remaining = 2;
	do
	{
		hkVector4 center;
		memcpy(&center, vertex, sizeof(center));
		center(3) = m_radius;
		spheres[-2].getPositionAndRadius().setAdd4(center, perpendicular1);
		spheres[-1].getPositionAndRadius().setAdd4(center, diagonalPlus);
		spheres[0].getPositionAndRadius().setAdd4(center, perpendicular2);
		spheres[1].getPositionAndRadius().setSub4(center, diagonalMinus);
		spheres[2].getPositionAndRadius().setSub4(center, perpendicular1);
		spheres[3].getPositionAndRadius().setSub4(center, diagonalPlus);
		spheres[4].getPositionAndRadius().setSub4(center, perpendicular2);
		spheres[5].getPositionAndRadius().setAdd4(center, diagonalMinus);
		++vertex;
		spheres += 8;
	}
	while (--remaining);
	return sphereBuffer;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F32C0 XB1.2.1 ? PC1.2 0x0074B500 PC1.1 0x007D9D10 PC1.0 0x007D9CC0 XB1.0 ?.
void hkCylinderShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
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
	hkVector4 axis;
	axis.setSub4(obj[1], obj[0]);
	axis.fastNormalize3();
	hkSimdReal cylRadius(m_cylRadius);
	axis(0) = static_cast<hkReal>(sqrt(1.01f - axis(0) * axis(0)));
	axis(1) = static_cast<hkReal>(sqrt(1.01f - axis(1) * axis(1)));
	axis(2) = static_cast<hkReal>(sqrt(1.01f - axis(2) * axis(2)));
	axis.mul4(cylRadius);
	hkVector4 tol4;
	tol4.setAll(tolerance + m_radius);
	tol4.add4(axis);
	out.m_min.setMin4(obj[0], obj[1]);
	out.m_min.sub4(tol4);
	out.m_max.setMax4(obj[0], obj[1]);
	out.m_max.add4(tol4);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F29A0 XB1.2.1 0x8280FAA8 PC1.2 0x0074ABE0 PC1.1 0x007D93F0 PC1.0 0x007D93A0 XB1.0 ?.
hkBool hkCylinderShape::castRay(
    const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const
{
    HK_TIMER_BEGIN("rcCylinder", HK_NULL);

    {
        const float effectiveRadius = m_cylRadius + m_radius;
        hkVector4 capOffset; capOffset.setCross(m_perpendicular2, m_perpendicular1);
        capOffset.mul4(m_radius);
        hkVector4 vertex0;
        hkVector4 vertex1;
        vertex0.setAdd4(m_vertexA, capOffset);
        vertex1.setSub4(m_vertexB, capOffset);

        hkVector4 res;
        hkCapsuleShape::closestPointLineSeg(
            input.m_from, vertex0, vertex1, res);
        hkVector4 startDelta;
        startDelta.setSub4(input.m_from, res);
        if (startDelta.length3() < effectiveRadius)
        {
            hkVector4 axis;
            axis.setSub4(vertex1, vertex0);
            hkVector4 fromA;
            hkVector4 fromB;
            fromA.setSub4(input.m_from, vertex0);
            fromB.setSub4(input.m_from, vertex1);
            if (hkReal(axis.dot3(fromA)) > 0.0f &&
                hkReal(axis.dot3(fromB)) < 0.0f)
            {
                goto returnFalse;
            }
        }

        float infInfDistSquared = HK_REAL_MAX;
        hkVector4 dA;
        dA.setSub4(input.m_to, input.m_from);
        hkVector4 dB;
        dB.setSub4(vertex1, vertex0);
        float t;
        float u;
        hkVector4 p;
        hkVector4 q;
        hkCapsuleShape::closestInfLineSegInfLineSeg(
            input.m_from, dA, vertex0, dB,
            infInfDistSquared, t, u,
            p, q);

        const float radiusSquared = effectiveRadius * effectiveRadius;
        if (infInfDistSquared > radiusSquared ||
            !(hkReal(dB.lengthSquared3()) > HK_REAL_EPSILON))
        {
            goto returnFalse;
        }
        hkVector4 axis = dB;
        const float axisLength = axis.normalizeWithLength3();
        const float rayAxisProjection = -hkReal(dA.dot3(axis));
        hkVector4 perpendicularRay;
        perpendicularRay.setAddMul4(dA, axis, rayAxisProjection);
        hkReal ipT = (t - (hkMath::sqrt(radiusSquared - infInfDistSquared)
            * hkReal(perpendicularRay.lengthInverse3())));
        if (ipT >= results.m_hitFraction)
        {
            goto returnFalse;
        }
        const float endpointAProjection = vertex0.dot3(axis);
        hkVector4 hitPoint; hitPoint.setInterpolate4(input.m_from, input.m_to, ipT);
        const float hitAxisParameter = hkReal(hitPoint.dot3(axis)) - endpointAProjection;
        if (ipT >= 0.0f &&
            hitAxisParameter > 0.0f && hitAxisParameter < axisLength)
        {
            const hkSimdReal axisT(hitAxisParameter / axisLength);
            hkVector4 pointOnAxis; pointOnAxis.setInterpolate4(vertex0, vertex1, axisT);
            hkVector4 normal;
            normal.setSub4(hitPoint, pointOnAxis);
            normal.normalize3();
            results.m_hitFraction = ipT;
            results.m_normal = normal;
            results.m_shapeKey = 0xffffffffu;
            HK_TIMER_END();
            return true;
        }

        const float fromProjection = input.m_from.dot3(axis);
        float axisSign;
        hkVector4 capCenter;
        if (fromProjection < endpointAProjection)
        {
            axisSign = -1.0f;
            capCenter = vertex0;
        }
        else if (fromProjection > endpointAProjection + axisLength)
        {
            axisSign = 1.0f;
            capCenter = vertex1;
        }
        else
        {
            goto returnFalse;
        }

        hkVector4 capDelta;
        capDelta.setSub4(capCenter, input.m_from);
        hkReal hitFract = hkReal(capDelta.dot3(axis)) * axisSign * -1.0f;
        if (hitFract < 0.0f)
        {
            goto returnFalse;
        }
        const float denominator = hkReal(dA.dot3(axis)) * axisSign * -1.0f;
        if (!(hitFract >= denominator * results.m_hitFraction))
        {
            hitFract = hitFract / denominator;
            hkVector4 capHit; capHit.setInterpolate4(input.m_from, input.m_to, hitFract);
            hkVector4 radial;
            radial.setSub4(capHit, capCenter);
            if (!(hkReal(radial.lengthSquared3()) > radiusSquared))
            {
                results.m_normal.setMul4(axisSign, axis);
                results.m_hitFraction = hitFract;
                results.m_shapeKey = 0xffffffffu;
                HK_TIMER_END();
                return true;
            }
        }
    }

returnFalse:
    HK_TIMER_END();
    return false;
}

// GLOBAL PC1.2.1 0x00B2FDBC XB1.2.1 ? PC1.2 0x00B25BCC PC1.1 0x00AE6CEC PC1.0 0x00AD16DC XB1.0 ?. Name src: TDU PDB
float hkCylinderShape::s_virtualTesselationParameter = 2.6874115f;
// GLOBAL PC1.2.1 0x00B2FDC0 XB1.2.1 0x82A51748 PC1.2 0x00B25BD0 PC1.1 0x00AE6CF0 PC1.0 0x00AD16E0 XB1.0 ?. Name src: TDU PDB
float hkCylinderShape::s_virtualTesselationParameterInv = 0.37210527f;
// GLOBAL PC1.2.1 0x00B2FDC4 XB1.2.1 ? PC1.2 0x00B25BD4 PC1.1 0x00AE6CF4 PC1.0 0x00AD16E4 XB1.0 ?. Name src: TDU PDB
float hkCylinderShape::s_intRoundUpThreshold = -1.0f;
