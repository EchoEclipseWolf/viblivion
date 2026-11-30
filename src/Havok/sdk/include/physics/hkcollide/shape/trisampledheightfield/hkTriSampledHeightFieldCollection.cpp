// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTriSampledHeightFieldCollection.obj).

#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkcollide/shape/trisampledheightfield/hkTriSampledHeightFieldCollection.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0B20 XB1.2.1 ? PC1.2 0x00748D50 PC1.1 0x007D7570 PC1.0 0x007D7530 XB1.0 ?.
void hkTriSampledHeightFieldCollection::getAabb(const hkTransform& transform, float tolerance, hkAabb& out) const
{
	m_heightfield->getAabb(transform, tolerance + m_radius, out);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0C10 XB1.2.1 ? PC1.2 0x00748E40 PC1.1 0x007D7660 PC1.0 0x007D7620 XB1.0 ?.
hkTriSampledHeightFieldCollection::hkTriSampledHeightFieldCollection(const hkSampledHeightFieldShape* heightField, float radius)
	: m_heightfield(heightField), m_radius(radius)
{
	const_cast<hkSampledHeightFieldShape*>(heightField)->addReference();
}

// FUNCTION PC1.2.1 0x008F0C40 XB1.2.1 ? PC1.2 0x00748E70 PC1.1 0x007D7690 PC1.0 0x007D7650 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0B50 XB1.2.1 ? PC1.2 0x00748D80 PC1.1 0x007D75A0 PC1.0 0x007D7560 XB1.0 ?.
unsigned int hkTriSampledHeightFieldCollection::getNextKey(unsigned int oldKey) const
{
	if ((oldKey & 1) == 0)
	{
		return oldKey | 1;
	}
	int x = (oldKey >> 1) & 0x00007fff;
	int z = oldKey >> 16;
	++x;
	if (x == m_heightfield->m_xRes - 1)
	{
		x = 0;
		++z;
		if (z == m_heightfield->m_zRes - 1)
		{
			return 0xffffffff;
		}
	}
	return ((z << 15) + x) << 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0C90 XB1.2.1 ? PC1.2 0x00748EC0 PC1.1 0x007D76E0 PC1.0 0x007D76A0 XB1.0 ?.
const hkShape* hkTriSampledHeightFieldCollection::getChildShape(unsigned int key, char (&buffer)[512]) const
{
	const int x = (key & 0x0000ffff) >> 1;
	const int z = key >> 16;
	hkTriangleShape* triangle = new (buffer) hkTriangleShape(m_radius);
	hkVector4 p00, p01, p10, p11;
	const hkVector4& scale = m_heightfield->m_intToFloatScale;
	p00.set(hkReal(x), m_heightfield->getHeightAt(x, z), hkReal(z));
	p00.mul4(scale);
	p01.set(hkReal(x), m_heightfield->getHeightAt(x, z + 1), hkReal(z) + 1.0f);
	p01.mul4(scale);
	p10.set(hkReal(x) + 1.0f, m_heightfield->getHeightAt(x + 1, z), hkReal(z));
	p10.mul4(scale);
	p11.set(hkReal(x) + 1.0f, m_heightfield->getHeightAt(x + 1, z + 1), hkReal(z) + 1.0f);
	p11.mul4(scale);

	if (m_heightfield->getTriangleFlip())
	{
		if ((key & 1) == 0)
		{
			triangle->setVertex(0, p00);
			triangle->setVertex(1, p01);
			triangle->setVertex(2, p11);
		}
		else
		{
			triangle->setVertex(0, p00);
			triangle->setVertex(1, p11);
			triangle->setVertex(2, p10);
		}
	}
	else
	{
		if ((key & 1) == 0)
		{
			triangle->setVertex(0, p00);
			triangle->setVertex(1, p01);
			triangle->setVertex(2, p10);
		}
		else
		{
			triangle->setVertex(0, p11);
			triangle->setVertex(1, p10);
			triangle->setVertex(2, p01);
		}
	}
	return triangle;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
unsigned int hkTriSampledHeightFieldCollection::getFirstKey(void) const
{
    return 0;
}
