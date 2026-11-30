// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/sphere/hksphereshape.h).

#include <string.h>
#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>
#include <math.h>

// GLOBAL PC1.2.1 0x00A2FE7C XB1.2.1 0x820BD558 PC1.2 0x00A2FEA4 PC1.1 0x009FD630 PC1.0 0x009EC940 XB1.0 ? hkSphereRayParallelTolerance. Name src: Havok 3.1
extern const hkReal hkSphereRayParallelTolerance = 100.0f;

/* scalar dot through one store (the ray cast keeps every dot product as an x87 float) */
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008ED480 XB1.2.1 ? PC1.2 0x00745690 PC1.1 0x007D3D20 PC1.0 0x007D3CE0 XB1.0 ?.
void hkSphereShape::getFirstVertex(hkVector4& vertexOut) const
{
    vertexOut.setZero4();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED4A0 XB1.2.1 ? PC1.2 0x007456B0 PC1.1 0x007D3D40 PC1.0 0x007D3D00 XB1.0 ?.
void hkSphereShape::getAabb(
    const hkTransform& localToWorld,
    float tolerance,
    hkAabb& out) const
{
    float extraRadiusValue = tolerance;
    extraRadiusValue += m_radius;
    hkVector4 extraRadius; extraRadius.setAll(extraRadiusValue);
    out.m_min.setSub4(localToWorld.getTranslation(), extraRadius);
    out.m_max.setAdd4(localToWorld.getTranslation(), extraRadius);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAAC0 XB1.2.1 ? PC1.2 F0x0077CCC0 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
hkShapeType hkSphereShape::getType() const { return HK_SHAPE_SPHERE; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ECC50 XB1.2.1 ? PC1.2 0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
int hkSphereShape::getNumVertices() const { return 1; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED4E0 XB1.2.1 0x828047E8 PC1.2 0x007456F0 PC1.1 0x007D3D80 PC1.0 0x007D3D40 XB1.0 ?.
hkBool hkSphereShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
	HK_TIMER_BEGIN("rcSphere", HK_NULL);

	const hkReal radiusSquared = m_radius * m_radius;
	hkVector4 dir; dir.setSub4(input.m_to, input.m_from);
	hkVector4 from; from.getQuad() = input.m_from.getQuad();
	hkReal rayOffset = dir.dot3(from);
	hkReal residualProjection = rayOffset;
	if (!(rayOffset >= 0.0f))
	do
	{
		const hkReal dirSquared = dir.dot3(dir);
		hkVector4 c;
		const hkReal scaledRadiusSquared = dirSquared * radiusSquared;
		if (rayOffset * rayOffset > scaledRadiusSquared * hkSphereRayParallelTolerance)
		{
			if (dirSquared < radiusSquared)
			{
				break;
			}
			rayOffset = -rayOffset;
			const hkReal fraction = rayOffset / dirSquared;
			c.setInterpolate4(input.m_from, input.m_to, fraction);
			residualProjection = 0.0f;
		}
		else
		{
			rayOffset = 0.0f;
			c = input.m_from;
		}
		{
			const hkReal discriminant = residualProjection * residualProjection - (c.dot3(c) - radiusSquared) * dirSquared;
			if (!(discriminant <= 0.0f))
			{
				const hkReal nearDistance = -residualProjection - sqrtf(discriminant);
				const hkReal hitDistance = nearDistance + rayOffset;
				if (!(dirSquared * output.m_hitFraction <= hitDistance) && !(hitDistance < 0.0f))
				{
					const hkReal hitFraction = hitDistance / dirSquared;
					output.m_hitFraction = hitFraction;
					output.m_normal.setInterpolate4(input.m_from, input.m_to, hitFraction);
					output.m_normal.mul4(1.0f / m_radius);
					output.m_shapeKey = 0xffffffff;
					HK_TIMER_END();
					return true;
				}
			}
		}
	} while (false);
	HK_TIMER_END();
	return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED3D0 XB1.2.1 0x82804688 PC1.2 0x007455E0 PC1.1 0x007D3C70 PC1.0 0x007D3C30 XB1.0 ?.
void hkSphereShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject(
        "SphereShape", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED410 XB1.2.1 ? PC1.2 0x00745620 PC1.1 0x007D3CB0 PC1.0 0x007D3C70 XB1.0 ?.
hkSphereShape::hkSphereShape(float radius) throw()
    : hkConvexShape(radius)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED3B0 XB1.2.1 ? PC1.2 0x007455C0 PC1.1 0x007D3C50 PC1.0 0x007D3C10 XB1.0 ?.
void hkSphereShape::getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const
{
    info.m_numSpheres = 1;
    info.m_useBuffer = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED430 XB1.2.1 ? PC1.2 0x00745640 PC1.1 0x007D3CD0 PC1.0 0x007D3C90 XB1.0 ?.
void hkSphereShape::getSupportingVertex(
    const hkVector4&, hkCdVertex& vertexOut) const
{
    vertexOut.setZero4();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED7B0 XB1.2.1 ? PC1.2 0x007459C0 PC1.1 0x007D4050 PC1.0 0x007D4010 XB1.0 ?.
const hkSphere* hkSphereShape::getCollisionSpheres(hkSphere* sphereBuffer) const
{
    hkVector4 v;
    v.set(0.0f, 0.0f, 0.0f, m_radius);
    sphereBuffer->setPositionAndRadius(v);
    return sphereBuffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED450 XB1.2.1 ? PC1.2 0x00745660 PC1.1 0x007D3CF0 PC1.0 0x007D3CB0 XB1.0 ?.
void hkSphereShape::convertVertexIdsToVertices(const hkUint16* ids, int numIds, hkCdVertex* verticesOut) const
{
	for (int i = numIds - 1; i >= 0; i--)
	{
		verticesOut->setZero4();
		verticesOut++;
	}
}
