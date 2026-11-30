// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkLinearParametricCurve.obj).

#include <hkdynamics/constraint/bilateral/pointtopath/hkLinearParametricCurve.h>
#include <hkmath/linear/hkVector4Util.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928A80 XB1.2.1 ? PC1.2 0x00780DF0 PC1.1 0x008155F0 PC1.0 0x008155B0 XB1.0 ?.
hkBool hkLinearParametricCurve::isClosedLoop() const
{
    return m_closedLoop;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929280 XB1.2.1 ? PC1.2 0x007815F0 PC1.1 0x00815DE0 PC1.0 0x00815DB0 XB1.0 ?.
float hkLinearParametricCurve::getEnd() const
{
    int lastPoint = m_points.m_size;
    return float(--lastPoint);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928A90 XB1.2.1 ? PC1.2 0x00780E00 PC1.1 F0x006EFB20 PC1.0 0x008155C0 XB1.0 ?.
float hkLinearParametricCurve::getStart() const
{
    return 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928AA0 XB1.2.1 ? PC1.2 0x00780E10 PC1.1 0x00815600 PC1.0 0x008155D0 XB1.0 ?.
void hkLinearParametricCurve::getPoint(float t, hkVector4& out) const
{
    int i = (t < 0.0f) ? 0 : hkMath::hkFloatToInt(t);
    int j = i + 1;
    if (j < m_points.getSize())
    {
        const float frac = t - (float)i;
        out.setInterpolate4(m_points[i], m_points[j], frac);
    }
    else
    {
        out.getQuad() = m_points[i].getQuad();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928F30 XB1.2.1 ? PC1.2 0x007812A0 PC1.1 0x00815A90 PC1.0 0x00815A60 XB1.0 ?.
void hkLinearParametricCurve::getTangent(float parameter, hkVector4& tangent) const
{
    const float tolerance = m_smoothingFactor;
    const float inverseTolerance = 1.0f / tolerance;
    int first = hkMath::hkFloatToInt(parameter);
    int second = first + 1;
    if (second >= m_points.m_size)
    {
        second = m_points.m_size - 1;
        first = second - 1;
    }
    else if (first < 0)
    {
        first = 0;
        second = 1;
    }

    tangent.setSub4(m_points.m_data[second], m_points.m_data[first]);
    tangent.normalize3();
    float remainder = parameter - static_cast<float>(first);
    if (remainder < tolerance && first > 0)
    {
        --first; --second;
        hkVector4 other;
        other.setSub4(m_points.m_data[second], m_points.m_data[first]);
        other.normalize3();
        const float fraction = 0.5f * (tolerance - remainder) * inverseTolerance;
        tangent.setInterpolate4(tangent, other, fraction);
        tangent.normalize3();
    }

    remainder = static_cast<float>(second) - parameter;
    if (remainder < tolerance && second < m_points.m_size - 1)
    {
        ++first; ++second;
        hkVector4 other;
        other.setSub4(m_points.m_data[second], m_points.m_data[first]);
        other.normalize3();
        const float fraction = 0.5f * (tolerance - remainder) * inverseTolerance;
        tangent.setInterpolate4(tangent, other, fraction);
        tangent.normalize3();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929310 XB1.2.1 ? PC1.2 0x00781680 PC1.1 0x00815E70 PC1.0 0x00815E40 XB1.0 ?.
void hkLinearParametricCurve::getBinormal(hkReal t, hkVector4& up) const
{
	hkVector4 tangent;
	getTangent(t, tangent);
	hkReal alignment;
	_mm_store_ss(&alignment, tangent.dot3(hkTransform::getIdentity().getColumn(1)).getQuad());
	if (alignment < 0.98f)
	{
		up.setCross(tangent, m_dirNotParallelToTangentAlongWholePath);
	}
	else
	{
		hkVector4Util::calculatePerpendicularVector(tangent, up);
	}
	up.normalize3();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929290 XB1.2.1 ? PC1.2 0x00781600 PC1.1 0x00815DF0 PC1.0 0x00815DC0 XB1.0 ?.
float hkLinearParametricCurve::getLengthFromStart(float parameter) const
{
    int pointIndex = hkMath::hkFloatToInt(parameter);
    float segmentScale = 0.0f;

    if (pointIndex >= m_points.m_size - 1)
    {
        pointIndex = m_points.m_size - 1;
        segmentScale = m_distance.m_data[pointIndex] -
                       m_distance.m_data[pointIndex - 1];
    }
    else
    {
        if (pointIndex < 0)
            pointIndex = 0;

        segmentScale = m_distance.m_data[pointIndex + 1] -
                       m_distance.m_data[pointIndex];
    }

    return m_distance.m_data[pointIndex] +
           (parameter - static_cast<float>(pointIndex)) * segmentScale;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928B40 XB1.2.1 ? PC1.2 0x00780EB0 PC1.1 0x008156A0 PC1.0 0x00815670 XB1.0 ?.
float hkLinearParametricCurve::getNearestPoint(
    float parameter, const hkVector4& nearPoint, hkVector4& pointOnCurve) const
{
    if (parameter < 0.0f) parameter = 0.0f;
    int first = hkMath::hkFloatToInt(parameter);
    int second = first + 1;
    if (second >= m_points.m_size)
    {
        second = m_points.m_size - 1;
        first = second - 1;
    }

    float projection = 0.0f;
    hkVector4 tangent;
    for (;;)
    {
        tangent.setSub4(m_points.m_data[second], m_points.m_data[first]);
        hkVector4 fromFirst; fromFirst.setSub4(nearPoint, m_points.m_data[first]);
        projection = tangent.dot3(fromFirst) / tangent.dot3(tangent);
        if (projection < 0.0f)
        {
            if (first == 0) break;
            --first; --second;
            continue;
        }

        hkVector4 fromSecond; fromSecond.setSub4(nearPoint, m_points.m_data[second]);
        if (tangent.dot3(fromSecond) <= 0.0f) break;

        const int third = second + 1;
        if (third >= m_points.m_size) break;
        hkVector4 tangentNext; tangentNext.setSub4(m_points.m_data[third], m_points.m_data[second]);
        const float nextProjection = tangentNext.dot3(fromSecond);
        if (nextProjection > 0.0f)
        {
            ++first; ++second;
            continue;
        }

        tangent.normalize3();
        tangentNext.normalize3();
        const float angleFirst = fromSecond.dot3(tangent);
        const float angleNext = fromSecond.dot3(tangentNext);
        if (-angleNext > angleFirst)
            projection = 0.99f;
        else
        {
            ++first; ++second;
            tangent = tangentNext;
            projection = 0.01f;
        }
        break;
    }

    float result = static_cast<float>(first) + projection;
    pointOnCurve.setInterpolate4(m_points.m_data[first], m_points.m_data[second], projection);
    if (m_closedLoop)
    {
        const float endPoint = static_cast<float>(m_points.m_size - 1);
        if (result < 0.25f)
        {
            result = endPoint - (1.0f - result);
            result = getNearestPoint(result, nearPoint, pointOnCurve);
        }
        else if (result > endPoint - 0.25f)
        {
            result = 1.0f - (endPoint - result);
            result = getNearestPoint(result, nearPoint, pointOnCurve);
        }
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929560 XB1.2.1 ? PC1.2 0x007818D0 PC1.1 0x008160C0 PC1.0 0x00816090 XB1.0 ?.
void hkLinearParametricCurve::getPointsToDraw(hkArray<hkVector4>& pathPoints) const
{
	pathPoints = m_points;
}

// FUNCTION PC1.2.1 0x009294B0 XB1.2.1 ? PC1.2 0x00781820 PC1.1 0x00816010 PC1.0 0x00815FE0 XB1.0 ?.
