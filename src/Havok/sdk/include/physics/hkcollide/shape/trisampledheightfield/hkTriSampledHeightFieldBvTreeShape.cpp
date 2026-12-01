// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTriSampledHeightFieldBvTreeShape.obj).

#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.h>
#include <hkcollide/shape/trisampledheightfield/hkTriSampledHeightFieldBvTreeShape.h>
#include <hkcollide/shape/trisampledheightfield/hkTriSampledHeightFieldCollection.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092B1F0 XB1.2.1 ? PC1.2 F0x00783520 PC1.1 F0x00817D20 PC1.0 F0x00817CD0 XB1.0 ?.
void hkTriSampledHeightFieldBvTreeShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
	m_shapeCollection->getAabb(localToWorld, tolerance, out);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0500 XB1.2.1 ? PC1.2 0x00748730 PC1.1 0x007D6F50 PC1.0 0x007D6F10 XB1.0 ?.
hkBool hkTriSampledHeightFieldBvTreeShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
	const hkShape* heightField = static_cast<const hkTriSampledHeightFieldCollection*>(m_shapeCollection)->m_heightfield;
	return heightField->castRay(input, output);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0530 XB1.2.1 ? PC1.2 0x00748760 PC1.1 0x007D6F80 PC1.0 0x007D6F40 XB1.0 ?.
void hkTriSampledHeightFieldBvTreeShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& body, hkRayHitCollector& collector) const
{
	static_cast<const hkTriSampledHeightFieldCollection*>(m_shapeCollection)->m_heightfield->castRayWithCollector(input, body, collector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F05D0 XB1.2.1 ? PC1.2 0x00748800 PC1.1 0x007D7020 PC1.0 0x007D6FE0 XB1.0 ?.
void hkTriSampledHeightFieldBvTreeShape::querySphere(const hkSphere& sphere, hkArray<unsigned int>& hits) const
{
	hkAabb aabb;
	hkVector4 radius; radius.setAll(sphere.getRadius());
	hkVector4 negativeRadius; negativeRadius.setAll(-sphere.getRadius());
	aabb.m_max = radius;
	aabb.m_min = negativeRadius;
	aabb.m_max.add4(sphere.getPosition());
	aabb.m_min.add4(sphere.getPosition());
	queryAabb(aabb, hits);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0630 XB1.2.1 ? PC1.2 0x00748860 PC1.1 0x007D7080 PC1.0 0x007D7040 XB1.0 ?.
void hkTriSampledHeightFieldBvTreeShape::queryObb(const hkTransform& transform, const hkVector4& extent, float tolerance, hkArray<unsigned int>& hits) const
{
	hkAabb aabb;
	hkAabbUtil::calcAabb(transform, extent, tolerance, aabb);
	queryAabb(aabb, hits);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F06C0 XB1.2.1 ? PC1.2 0x007488F0 PC1.1 0x007D7110 PC1.0 0x007D70D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F0590 XB1.2.1 ? PC1.2 0x007487C0 PC1.1 0x007D6FE0 PC1.0 0x007D6FA0 XB1.0 ?.
hkTriSampledHeightFieldBvTreeShape::hkTriSampledHeightFieldBvTreeShape(const hkTriSampledHeightFieldCollection* collection, hkBool wantAabbRejectionTest)
	: hkBvTreeShape(collection)
{
	m_wantAabbRejectionTest = wantAabbRejectionTest;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F06F0 XB1.2.1 0x82809418 PC1.2 0x00748920 PC1.1 0x007D7140 PC1.0 0x007D7100 XB1.0 ?.
void hkTriSampledHeightFieldBvTreeShape::queryAabb(const hkAabb& input, hkArray<unsigned int>& hits) const
{
    const hkTriSampledHeightFieldCollection* collection = static_cast<const hkTriSampledHeightFieldCollection*>(m_shapeCollection);
    const hkSampledHeightFieldShape* hf = collection->m_heightfield;

    hkAabb aabb;
    aabb = input;
    aabb.m_max.setAll(collection->m_radius);
    aabb.m_min.setAll(-collection->m_radius);
    aabb.m_max.add4(input.m_max);
    aabb.m_min.add4(input.m_min);

    hkIntUnion64 out;

    hkVector4Util::convertToUint16(aabb.m_min, hf->m_floatToIntOffsetFloorCorrected, hf->m_floatToIntScale, out);
    unsigned int minX = out.u16[0];
    unsigned int minZ = out.u16[2];

    hkVector4Util::convertToUint16(aabb.m_max, hf->m_floatToIntOffsetFloorCorrected, hf->m_floatToIntScale, out);
    unsigned int maxX = out.u16[0];
    unsigned int maxZ = out.u16[2];

    if ((minX >= (unsigned int)(hf->m_xRes - 1)) && (maxX >= (unsigned int)(hf->m_xRes - 1)))
    {
        return;
    }

    if ((minZ >= (unsigned int)(hf->m_zRes - 1)) && (maxZ >= (unsigned int)(hf->m_zRes - 1)))
    {
        return;
    }

    if (minX >= (unsigned int)(hf->m_xRes - 1))
    {
        minX = 0;
    }

    if (minZ >= (unsigned int)(hf->m_zRes - 1))
    {
        minZ = 0;
    }

    if (maxX >= (unsigned int)(hf->m_xRes - 1))
    {
        maxX = (unsigned int)(hf->m_xRes - 2);
    }

    if (maxZ >= (unsigned int)(hf->m_zRes - 1))
    {
        maxZ = (unsigned int)(hf->m_zRes - 2);
    }

    int initialSize = hits.getSize();

    if (m_wantAabbRejectionTest)
    {
        hkBool aboveHeightField = true;
        hkBool belowHeightField = true;

        for (unsigned int x = minX; x <= maxX; x++)
        {
            for (unsigned int z = minZ; z <= maxZ; z++)
            {
                hits.pushBack((x << 1) + (z << 16));
                hits.pushBack(((x << 1) + (z << 16)) | 1);

                if (aboveHeightField || belowHeightField)
                {
                    hkReal height = hf->m_intToFloatScale(1) * hf->getHeightAt(x, z);
                    if (aabb.m_min(1) < height)
                    {
                        aboveHeightField = false;
                    }
                    if (aabb.m_max(1) > height)
                    {
                        belowHeightField = false;
                    }
                }
            }
        }

        if (aboveHeightField || belowHeightField)
        {
            for (unsigned int x = minX; x <= maxX + 1; x++)
            {
                hkReal height = hf->m_intToFloatScale(1) * hf->getHeightAt(x, maxZ + 1);
                if (aabb.m_min(1) < height)
                {
                    aboveHeightField = false;
                }
                if (aabb.m_max(1) > height)
                {
                    belowHeightField = false;
                }
            }
            for (unsigned int z = minZ; z <= maxZ + 1; z++)
            {
                hkReal height = hf->m_intToFloatScale(1) * hf->getHeightAt(maxX + 1, z);
                if (aabb.m_min(1) < height)
                {
                    aboveHeightField = false;
                }
                if (aabb.m_max(1) > height)
                {
                    belowHeightField = false;
                }
            }
        }

        if (aboveHeightField || belowHeightField)
        {
            hits.setSize(initialSize);
        }
    }
    else
    {
        for (unsigned int x = minX; x <= maxX; x++)
        {
            for (unsigned int z = minZ; z <= maxZ; z++)
            {
                hits.pushBack((x << 1) + (z << 16));
                hits.pushBack(((x << 1) + (z << 16)) | 1);
            }
        }
    }
}

