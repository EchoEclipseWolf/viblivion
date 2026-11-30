// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/sampledheightfield/hksampledheightfieldshape.h).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldBaseCinfo.h>
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED7F0 XB1.2.1 ? PC1.2 0x00745A00 PC1.1 F0x008ACB30 PC1.0 F0x008ABFC0 XB1.0 ?.
hkShapeType hkSampledHeightFieldShape::getType() const { return HK_SHAPE_SAMPLED_HEIGHT_FIELD; }

// Collector behind castRay: keeps the closest hit directly in the caller's output. Name src: TDU PDB.
// Type location src: inferred.
class hkForwardingRayCollector : public hkRayHitCollector
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkForwardingRayCollector(hkShapeRayCastOutput* output)
        : m_hasHit(false), m_output(output)
    {
        m_earlyOutHitFraction = output->m_hitFraction;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00900400 XB1.2.1 ? PC1.2 F0x00745A50 PC1.1 F0x007F22D0 PC1.0 F0x007F21E0 XB1.0 ?.
    virtual void addRayHit(const hkCdBody& cdBody, const hkShapeRayCastOutput& hitInfo);

    hkBool m_hasHit;                  // +0x8. Name src: inferred
    hkShapeRayCastOutput* m_output;   // +0xC. Name src: inferred
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00900400 XB1.2.1 ? PC1.2 F0x00745A50 PC1.1 F0x007F22D0 PC1.0 F0x007F21E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F03F0 XB1.2.1 ? PC1.2 0x00748620 PC1.1 0x007D6E40 PC1.0 0x007D6E00 XB1.0 ?.
void hkForwardingRayCollector::addRayHit(const hkCdBody& cdBody, const hkShapeRayCastOutput& hitInfo)
{
    if (hitInfo.m_hitFraction < m_earlyOutHitFraction)
    {
        m_earlyOutHitFraction = hitInfo.m_hitFraction;
        *m_output = hitInfo;
        m_hasHit = true;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED800 XB1.2.1 0x828069B8 PC1.2 0x00745A10 PC1.1 0x007D4250 PC1.0 0x007D4210 XB1.0 ?.
hkBool hkSampledHeightFieldShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
    hkForwardingRayCollector collector(&output);
    castRayWithCollector(input, *static_cast<const hkCdBody*>(HK_NULL), collector);
    return collector.m_hasHit;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F01A0 XB1.2.1 0x82806A30 PC1.2 0x007483D0 PC1.1 0x007D6BF0 PC1.0 0x007D6BB0 XB1.0 ?.
hkSampledHeightFieldShape::hkSampledHeightFieldShape(const hkSampledHeightFieldBaseCinfo& ci)
{
	m_xRes = ci.m_xRes;
	m_zRes = ci.m_zRes;
	m_extents.set(hkReal(ci.m_xRes) - 1.0f, ci.m_maxHeight - ci.m_minHeight, hkReal(ci.m_zRes) - 1.0f, 0.0f);
	m_extents.mul4(ci.m_scale);
	if (ci.m_minHeight > ci.m_maxHeight)
	{
		m_heightCenter = -1.0f;
		m_extents(1) = -1.0f;
	}
	else
	{
		m_heightCenter = (ci.m_minHeight + ci.m_maxHeight) * ci.m_scale(1) * 0.5f;
	}
	m_intToFloatScale = ci.m_scale;
	m_floatToIntScale.set(1.0f / ci.m_scale(0), 1.0f / ci.m_scale(1), 1.0f / ci.m_scale(2), 0.0f);
	const hkReal correction = hkVector4Util::getFloatToInt16FloorCorrection();
	hkVector4 offset;
	offset.setMul4(correction, m_intToFloatScale);
	offset(1) = 0.0f;
	m_floatToIntOffsetFloorCorrected = offset;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F02A0 XB1.2.1 0x82808EB0 PC1.2 0x007484D0 PC1.1 0x007D6CF0 PC1.0 0x007D6CB0 XB1.0 ?.
void hkSampledHeightFieldShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
	hkReal minH = getHeightAt(0, 0);
	hkReal maxH = minH;
	if (m_extents(1) < 0.0f)
	{
		for (int x = 0; x < m_xRes; ++x)
		{
			for (int z = 0; z < m_zRes; ++z)
			{
				const hkReal h = getHeightAt(x, z);
				minH = minH < h ? minH : h;
				maxH = maxH > h ? maxH : h;
			}
		}
		minH *= m_intToFloatScale(1);
		maxH *= m_intToFloatScale(1);
		const hkReal scaledMin = minH;
		minH = minH < maxH ? minH : maxH;
		maxH = scaledMin > maxH ? scaledMin : maxH;
		m_heightCenter = (minH + maxH) * 0.5f;
		m_extents(1) = maxH - minH;
	}
	hkVector4 center;
	hkVector4 halfExtents;
	center.setMul4(0.5f, m_extents);
	/* the target copies the vector with four dword moves */
	// Type location src: inferred.
	struct Words { hkUint32 w[4]; };  // Name src: inferred
	*reinterpret_cast<Words*>(&halfExtents) = *reinterpret_cast<const Words*>(&center);
	center(1) = m_heightCenter;
	hkAabbUtil::calcAabb(localToWorld, halfExtents, center, tolerance, out);
}

// The ray is moved to grid space and marched as a 3d DDA over the x and z cell edges and the triangle diagonal (x+z, or x-z
// for flipped triangles). The height under every crossed edge is interpolated from the two adjacent samples; when the ray goes
// below it the crossing is refined linearly and reported with the triangle normal. A ray parallel to all three edge families
// stays in one cell and is tested against its triangle directly.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkSampledHeightFieldShape::castRay(const hkShapeRayCastInput& input, const hkCdBody& cdBody, hkBool reportPenetratingStartPosition, hkReal maxExtraPenetration, hkRayHitCollector& collector) const
{
	HK_TIMER_BEGIN("rcHeightFild", HK_NULL);
	hkIntUnion64 fromInt;
	hkVector4Util::convertToUint16(input.m_from, m_floatToIntOffsetFloorCorrected, m_floatToIntScale, fromInt);
	int cell[3];
	int step[3];
	hkReal tMax[3];
	hkReal tDelta[3];
	cell[0] = fromInt.i16[0];
	cell[2] = fromInt.i16[2];
	hkVector4 from; from.setMul4(input.m_from, m_floatToIntScale);
	hkVector4 to; to.setMul4(input.m_to, m_floatToIntScale);
	const hkBool flip = getTriangleFlip();
	from(3) = from(1);
	to(3) = to(1);
	if (!flip)
	{
		from(1) = from(2) + from(0);
		to(1) = to(2) + to(0);
	}
	else
	{
		from(1) = from(0) - from(2);
		to(1) = to(0) - to(2);
	}

	hkReal invX, invZ;
	hkReal absDx, absDz;
	{
		const hkReal d = to(0) - from(0);
		absDx = hkMath::fabs(d);
		if (absDx < 1.0f / 32768.0f)
		{
			step[0] = -1;
			tDelta[0] = 0.0f;
			tMax[0] = HK_REAL_MAX;
		}
		else
		{
			invX = 1.0f / d;
			if (d < 0.0f)
			{
				step[0] = -1;
				tDelta[0] = -invX;
			}
			else
			{
				cell[0]++;
				tDelta[0] = invX;
				step[0] = 1;
			}
			tMax[0] = (hkReal(cell[0]) - from(0)) * invX;
		}
	}
	{
		const hkReal d = to(1) - from(1);
		if (hkMath::fabs(d) < 1.0f / 32768.0f)
		{
			tDelta[1] = 0.0f;
			step[1] = -1;
			tMax[1] = HK_REAL_MAX;
		}
		else
		{
			const hkReal inv = 1.0f / d;
			if (d < 0.0f)
			{
				step[1] = -1;
				tDelta[1] = -inv;
			}
			else
			{
				cell[1]++;
				tDelta[1] = inv;
				step[1] = 1;
			}
			tMax[1] = (hkReal(cell[1]) - from(1)) * inv;
		}
	}
	{
		const hkReal d = to(2) - from(2);
		absDz = hkMath::fabs(d);
		if (absDz < 1.0f / 32768.0f)
		{
			tDelta[2] = 0.0f;
			step[2] = -1;
			tMax[2] = HK_REAL_MAX;
		}
		else
		{
			invZ = 1.0f / d;
			if (d < 0.0f)
			{
				step[2] = -1;
				tDelta[2] = -invZ;
			}
			else
			{
				cell[2]++;
				tDelta[2] = invZ;
				step[2] = 1;
			}
			tMax[2] = (hkReal(cell[2]) - from(2)) * invZ;
		}
	}

	if (tDelta[2] + tDelta[0] != 0.0f && tDelta[1] + tDelta[0] != 0.0f && tDelta[1] + tDelta[2] != 0.0f)
	{
		hkVector4 p = from;
		const int startX = cell[0];

		/* clip the start to the field in x, then in z */
		hkReal t;
		if (step[0] > 0)
		{
			if (cell[0] > 0)
			{
				goto clipZ;
			}
			if (to(0) < 0.0f)
			{
				HK_TIMER_END();
				return;
			}
			cell[0] = 1;
			t = -(tDelta[0] * from(0));
		}
		else
		{
			if (cell[0] <= m_xRes - 2)
			{
				goto clipZ;
			}
			const hkReal edge = hkReal(m_xRes - 1);
			if (to(0) > edge)
			{
				HK_TIMER_END();
				return;
			}
			t = (from(0) - edge) * tDelta[0];
			cell[0] = m_xRes - 2;
		}
		tMax[0] = tDelta[0] + t;
		p.setInterpolate4(from, to, t);
		cell[2] = cell[2] + hkMath::hkToIntFast(t * absDz) * step[2] - 2;
		while (hkReal(cell[2]) <= p(2))
		{
			cell[2]++;
		}
		cell[2] += step[2] >> 1;
		tMax[2] = (hkReal(cell[2]) - from(2)) * invZ;
clipZ:
		if (step[2] > 0)
		{
			if (cell[2] > 0)
			{
				goto clipped;
			}
			if (to(2) < 0.0f)
			{
				HK_TIMER_END();
				return;
			}
			cell[2] = 1;
			t = -(tDelta[2] * from(2));
		}
		else
		{
			if (cell[2] <= m_zRes - 2)
			{
				goto clipped;
			}
			const hkReal edge = hkReal(m_zRes - 1);
			if (to(2) > edge)
			{
				HK_TIMER_END();
				return;
			}
			t = (from(2) - edge) * tDelta[2];
			cell[2] = m_zRes - 2;
		}
		tMax[2] = tDelta[2] + t;
		p.setInterpolate4(from, to, t);
		cell[0] = startX + hkMath::hkToIntFast(t * absDx) * step[0] - 2;
		while (hkReal(cell[0]) <= p(0))
		{
			cell[0]++;
		}
		cell[0] += step[0] >> 1;
		tMax[0] = (hkReal(cell[0]) - from(0)) * invX;
clipped:
		if (unsigned(cell[0]) >= unsigned(m_xRes))
		{
			HK_TIMER_END();
			return;
		}
		if (unsigned(cell[0] - step[0]) >= unsigned(m_xRes))
		{
			HK_TIMER_END();
			return;
		}

		/* the diagonal is crossed in step with x and z when the ray runs along the triangle split */
		bool alongDiagonal = ((step[0] ^ step[2]) >= 0) ^ int(bool(flip));
		if (tDelta[1] == 0.0f)
		{
			alongDiagonal = false;
		}
		int side = 2;
		cell[1] = flip ? cell[0] - cell[2] : cell[0] + cell[2];
		const hkReal r = p(1) - hkReal(cell[1]);
		if (alongDiagonal)
		{
			if (hkMath::fabs(r) > 1.0f)
			{
				cell[1] -= step[1];
			}
			else
			{
				side = 0;
			}
		}
		else if (step[1] * r > 0.0f)
		{
			side = 0;
			cell[1] += step[1];
		}
		if (tDelta[1] != 0.0f)
		{
			tMax[1] = (hkReal(cell[1]) - from(1)) * step[1] * tDelta[1];
		}
		else
		{
			tMax[1] = HK_REAL_MAX;
		}

		/* start on the edge crossed last */
		const hkReal lastX = (tDelta[0] == 0.0f) ? -HK_REAL_MAX : tMax[0] - tDelta[0];
		const hkReal lastD = (tDelta[1] == 0.0f) ? -HK_REAL_MAX : tMax[1] - tDelta[1];
		const hkReal lastZ = (tDelta[2] == 0.0f) ? -HK_REAL_MAX : tMax[2] - tDelta[2];
		int axis;
		if (alongDiagonal)
		{
			if (side == 0)
			{
				axis = 1;
			}
			else
			{
				axis = (lastX > lastZ) ? 0 : 2;
			}
		}
		else if (absDx < absDz)
		{
			if (side != 0)
			{
				axis = 2;
			}
			else
			{
				axis = (lastX > lastD) ? 0 : 1;
			}
		}
		else
		{
			if (side != 0)
			{
				axis = 0;
			}
			else
			{
				axis = (lastD > lastZ) ? 1 : 2;
			}
		}
		tMax[axis] -= tDelta[axis];
		cell[axis] -= step[axis];

		hkReal prevHeight = HK_REAL_MAX;
		hkReal prevY = 0.0f;
		hkReal prevT = -1.0f;
		for (;;)
		{
			if (unsigned(cell[0]) >= unsigned(m_xRes))
			{
				HK_TIMER_END();
				return;
			}
			if (unsigned(cell[2]) >= unsigned(m_zRes))
			{
				HK_TIMER_END();
				return;
			}
			if (prevT > collector.m_earlyOutHitFraction)
			{
				HK_TIMER_END();
				return;
			}
			hkReal& tEdge = tMax[axis];
			const hkReal tCur = tEdge;
			hkVector4 pos;
			pos.setInterpolate4(from, to, hkSimdReal(tCur));
			const int prevCellX = cell[0] - step[0];

			hkReal height;
			if (axis == 0)
			{
				const hkReal h0 = getHeightAt(cell[0], cell[2] - step[2]);
				const hkReal h1 = getHeightAt(cell[0], cell[2]);
				height = (h0 - h1) * hkMath::fabs(pos(2) - hkReal(cell[2])) + h1;
			}
			else if (axis == 2)
			{
				const hkReal h0 = getHeightAt(prevCellX, cell[2]);
				const hkReal h1 = getHeightAt(cell[0], cell[2]);
				height = (h0 - h1) * hkMath::fabs(pos(0) - hkReal(cell[0])) + h1;
			}
			else
			{
				const hkReal f = hkMath::fabs(pos(0) - hkReal(cell[0]));
				int z0 = cell[2];
				int z1 = cell[2];
				if (alongDiagonal)
				{
					z1 = cell[2] - step[2];
				}
				else
				{
					z0 = cell[2] - step[2];
				}
				const hkReal h0 = getHeightAt(prevCellX, z0);
				const hkReal h1 = getHeightAt(cell[0], z1);
				height = (h0 - h1) * f + h1;
			}

			const hkReal y = pos(3);
			hkReal hitT;
			if (reportPenetratingStartPosition)
			{
				if (y >= height)
				{
					goto noHit;
				}
				const hkReal d0 = prevY - prevHeight;
				const hkReal d1 = y - height;
				if (d1 >= d0 - (tCur - prevT) * maxExtraPenetration)
				{
					goto noHit;
				}
				if (d0 <= 0.0f)
				{
					hitT = hkMath::max2<hkReal>(0.0f, prevT);
					goto hit;
				}
			}
			else if (y >= height || prevY < prevHeight)
			{
				goto noHit;
			}
			{
				const hkReal d1 = y - height;
				if (prevT >= 0.0f)
				{
					const hkReal d0 = prevY - prevHeight;
					const hkReal fraction = d0 / (d0 - d1);
					hitT = fraction * (tCur - prevT) + prevT;
				}
				else
				{
					const hkReal ratio = tCur / (tCur - prevT);
					hkReal d0 = from(3) - ((1.0f - ratio) * height + ratio * prevHeight);
					if (d0 < 0.0f)
					{
						if (!reportPenetratingStartPosition)
						{
							goto noHit;
						}
						d0 = 0.0f;
					}
					hitT = d0 / (d0 - d1) * tCur;
				}
			}
hit:
			prevT = tCur;
			prevHeight = height;
			prevY = y;
			if (hitT > collector.m_earlyOutHitFraction)
			{
				HK_TIMER_END();
				return;
			}
			{
				hkShapeRayCastOutput output;
				output.m_hitFraction = 1.0f;
				output.m_normal(3) = 0.0f;
				output.m_normal(1) = 1.0f;
				const int prevCellZ = cell[2] - step[2];
				hkReal slopeX, slopeZ;
				int triangle;
				if (alongDiagonal)
				{
					const hkReal a = getHeightAt(cell[0], prevCellZ);
					const hkReal b = getHeightAt(prevCellX, cell[2]);
					if (axis == 1)
					{
						const hkReal c = getHeightAt(prevCellX, prevCellZ);
						slopeX = c - a;
						slopeZ = c - b;
						triangle = prevCellZ > cell[2];
					}
					else
					{
						const hkReal c = getHeightAt(cell[0], cell[2]);
						slopeX = b - c;
						slopeZ = a - c;
						triangle = cell[2] > prevCellZ;
					}
				}
				else
				{
					const hkReal a = getHeightAt(prevCellX, prevCellZ);
					const hkReal b = getHeightAt(cell[0], cell[2]);
					if (axis == 0 || (axis == 1 && absDx < absDz))
					{
						const hkReal c = getHeightAt(cell[0], prevCellZ);
						slopeX = a - c;
						slopeZ = c - b;
						triangle = prevCellZ > cell[2];
					}
					else
					{
						const hkReal c = getHeightAt(prevCellX, cell[2]);
						slopeX = c - b;
						slopeZ = a - c;
						triangle = cell[2] > prevCellZ;
					}
				}
				triangle ^= int(bool(flip));
				output.m_normal(0) = step[0] * slopeX;
				output.m_normal(2) = step[2] * slopeZ;
				output.m_hitFraction = hitT;
				output.m_normal.mul4(m_floatToIntScale);
				output.m_normal.normalize3();
				const int x = cell[0] - (step[0] >> 1) - 1;
				const int z = cell[2] - (step[2] >> 1) - 1;
				output.m_shapeKey = ((hkShapeKey(z) << 15) + x) * 2 + triangle;
				collector.addRayHit(cdBody, output);
				if (reportPenetratingStartPosition)
				{
					reportPenetratingStartPosition = false;
				}
			}
			goto next;
noHit:
			prevHeight = height;
			prevY = y;
			prevT = tCur;
next:
			cell[axis] += step[axis];
			tEdge += tDelta[axis];
			side ^= 2;
			if (alongDiagonal)
			{
				if (side == 0)
				{
					axis = 1;
				}
				else
				{
					axis = (tMax[0] < tMax[2]) ? 0 : 2;
				}
			}
			else if (absDx < absDz)
			{
				if (side != 0)
				{
					axis = 2;
				}
				else
				{
					axis = (tMax[0] < tMax[1]) ? 0 : 1;
				}
			}
			else
			{
				if (side != 0)
				{
					axis = 0;
				}
				else
				{
					axis = (tMax[1] < tMax[2]) ? 1 : 2;
				}
			}
		}
		HK_TIMER_END();
		return;
	}

	/* Two inactive edge families select the single-cell test. */
	if (unsigned(cell[0]) >= unsigned(m_xRes - 1))
	{
		HK_TIMER_END();
		return;
	}
	if (unsigned(cell[2]) >= unsigned(m_zRes - 1))
	{
		HK_TIMER_END();
		return;
	}
	{
		const hkReal fz = from(2) - hkReal(cell[2]);
		const hkReal fx = from(0) - hkReal(cell[0]);
		hkShapeRayCastOutput output;
		output.m_hitFraction = 1.0f;
		output.m_normal.setAll(1.0f);
		hkReal surface;
		hkReal slopeX, slopeZ;
		int triangle;
		if (getTriangleFlip())
		{
			const hkReal h00 = getHeightAt(cell[0], cell[2]);
			const hkReal h11 = getHeightAt(cell[0] + 1, cell[2] + 1);
			if (fx > fz)
			{
				const hkReal h10 = getHeightAt(cell[0] + 1, cell[2]);
				slopeX = h10 - h00;
				slopeZ = h11 - h10;
				surface = slopeX * fx + slopeZ * fz + h00;
				triangle = 1;
			}
			else
			{
				const hkReal h01 = getHeightAt(cell[0], cell[2] + 1);
				slopeX = h11 - h01;
				slopeZ = h01 - h00;
				surface = slopeX * fx + slopeZ * fz + h00;
				triangle = 0;
			}
		}
		else
		{
			const hkReal h10 = getHeightAt(cell[0] + 1, cell[2]);
			const hkReal h01 = getHeightAt(cell[0], cell[2] + 1);
			if (fx + fz > 1.0f)
			{
				const hkReal h11 = getHeightAt(cell[0] + 1, cell[2] + 1);
				slopeX = h11 - h01;
				slopeZ = h11 - h10;
				surface = (fx - 1.0f) * slopeX + slopeZ * fz + h10;
				triangle = 1;
			}
			else
			{
				const hkReal h00 = getHeightAt(cell[0], cell[2]);
				slopeX = h10 - h00;
				slopeZ = h01 - h00;
				surface = slopeX * fx + slopeZ * fz + h00;
				triangle = 0;
			}
		}
		output.m_normal(0) = -slopeX;
		output.m_normal(2) = -slopeZ;
		const hkReal d0 = from(3) - surface;
		const hkReal d1 = to(3) - surface;
		if (d1 > d0)
		{
			HK_TIMER_END();
			return;
		}
		hkReal hitT;
		if (reportPenetratingStartPosition && d0 < 0.0f)
		{
			if (d0 - maxExtraPenetration < d1)
			{
				HK_TIMER_END();
				return;
			}
			hitT = 0.0f;
		}
		else if (d0 >= 0.0f && d1 < 0.0f)
		{
			hitT = d0 / (d0 - d1);
		}
		else
		{
			HK_TIMER_END();
			return;
		}
		if (hitT < collector.m_earlyOutHitFraction)
		{
			output.m_hitFraction = hitT;
			output.m_normal.mul4(m_floatToIntScale);
			output.m_normal.normalize3();
			output.m_shapeKey = ((hkShapeKey(cell[2]) << 15) + cell[0]) * 2 + triangle;
			collector.addRayHit(cdBody, output);
		}
	}
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED840 XB1.2.1 0x82806C18 PC1.2 0x00745A70 PC1.1 0x007D4290 PC1.0 0x007D4250 XB1.0 ?.
// stack arguments). The grid ray march with no penetration tolerance.
void hkSampledHeightFieldShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& cdBody, hkRayHitCollector& collector) const
{
	castRay(input, cdBody, false, 0.0f, collector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EEBC0 XB1.2.1 0x82807C88 PC1.2 0x00746DF0 PC1.1 0x007D5610 PC1.0 0x007D55D0 XB1.0 ?.
// Vtable slot 8. The sphere cast is the ray march with both ends moved
// by the radius against the height axis, reporting penetrating starts up to the allowed extra penetration.
void hkSampledHeightFieldShape::castSphere(const hkHeightFieldShape::hkSphereCastInput& input, const hkCdBody& cdBody, hkRayHitCollector& collector) const
{
	hkReal offset = input.m_radius;
	if (m_intToFloatScale(1) > 0.0f)
	{
		offset = -offset;
	}
	{
		hkShapeRayCastInput in2 = input;
		in2.m_from(1) += offset;
		in2.m_to(1) += offset;
		castRay(in2, cdBody, true, input.m_maxExtraPenetration, collector);
	}
}
