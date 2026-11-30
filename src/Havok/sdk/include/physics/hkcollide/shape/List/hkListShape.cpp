// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/list/hklistshape.h).

#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/List/hkListShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8840 XB1.2.1 ? PC1.2 0x00740A20 PC1.1 0x007B5FB0 PC1.0 0x007B5F00 XB1.0 ?.
unsigned int hkListShape::getNextKey(unsigned int oldKey) const
{
    unsigned int key = oldKey + 1;
    return (int)key < m_childInfo.m_size ? key : (unsigned int)-1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E89D0 XB1.2.1 0x828388B0 PC1.2 0x00740BB0 PC1.1 0x007B6140 PC1.0 0x007B6090 XB1.0 ?.
hkListShape::hkListShape(const hkShape* const* shapes, int numShapes)
{
    setShapes(shapes, numShapes, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E87B0 XB1.2.1 ? PC1.2 0x00740990 PC1.1 0x007B5F20 PC1.0 0x007B5E80 XB1.0 ?.
void hkListShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
	m_childInfo[0].m_shape->getAabb(localToWorld, tolerance, out);
	for (int i = 1; i < m_childInfo.getSize(); i++)
	{
		hkAabb t;
		m_childInfo[i].m_shape->getAabb(localToWorld, tolerance, t);
		out.m_min.setMin4(out.m_min, t.m_min);
		out.m_max.setMax4(out.m_max, t.m_max);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8860 XB1.2.1 ? PC1.2 0x00740A40 PC1.1 0x007B5FD0 PC1.0 0x007B5F20 XB1.0 ?.
const hkShape* hkListShape::getChildShape(unsigned int key, char (&buffer)[512]) const
{
	return m_childInfo[key].m_shape;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8870 XB1.2.1 ? PC1.2 0x00740A50 PC1.1 0x007B5FE0 PC1.0 0x007B5F30 XB1.0 ?.
unsigned int hkListShape::getCollisionFilterInfo(unsigned int key) const
{
	return m_childInfo[key].m_collisionFilterInfo;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8880 XB1.2.1 ? PC1.2 0x00740A60 PC1.1 0x007B5FF0 PC1.0 0x007B5F40 XB1.0 ?.
void hkListShape::setCollisionFilterInfo(unsigned int key, unsigned int filterInfo)
{
	m_childInfo[key].m_collisionFilterInfo = filterInfo;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E88A0 XB1.2.1 ? PC1.2 0x00740A80 PC1.1 0x007B6010 PC1.0 0x007B5F60 XB1.0 ?.
void hkListShape::setShapes(const hkShape* const* shapes, int numShapes, const hkUint32* filterInfo)
{
	m_childInfo.setSize(numShapes);
	for (int i = 0; i < numShapes; i++)
	{
		if (shapes[i])
		{
			m_childInfo[i].m_shape = shapes[i];
			m_childInfo[i].m_collisionFilterInfo = filterInfo ? filterInfo[i] : 0;
			const_cast<hkShape*>(shapes[i])->addReference();
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8930 XB1.2.1 0x828387A8 PC1.2 0x00740B10 PC1.1 0x007B60A0 PC1.0 0x007B5FF0 XB1.0 ?.
void hkListShape::calcStatistics(hkStatisticsCollector* collector) const
{
	collector->beginObject("ListShape", hkStatisticsCollector::MEMORY_SHARED, this);
	if ((m_childInfo.m_capacityAndFlags & hkArray<ChildInfo>::DONT_DEALLOCATE_FLAG) == 0)
	{
		collector->addChunk("ChildPtrs", hkStatisticsCollector::MEMORY_SHARED, m_childInfo.m_data, m_childInfo.getSize() * int(sizeof(ChildInfo)), m_childInfo.getCapacity() * int(sizeof(ChildInfo)));
	}
	for (int i = 0; i < m_childInfo.getSize(); i++)
	{
		collector->addChildObject("Child", hkStatisticsCollector::MEMORY_SHARED, m_childInfo[i].m_shape);
	}
	collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8830 XB1.2.1 ? PC1.2 0x00740A10 PC1.1 0x007B5FA0 PC1.0 F0x005300C0 XB1.0 ?.
int hkListShape::getNumChildShapes() const
{
	return m_childInfo.getSize();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8A10 XB1.2.1 ? PC1.2 0x00740BF0 PC1.1 0x007B6180 PC1.0 0x007B60D0 XB1.0 ?.
hkListShape::~hkListShape()
{
    for (int i = 0; i < m_childInfo.getSize(); ++i)
        const_cast<hkShape*>(m_childInfo[i].m_shape)->removeReference();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008E8750 XB1.2.1 ? PC1.2 0x00740930 PC1.1 0x007B5ED0 PC1.0 0x007B5E30 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
unsigned int hkListShape::getFirstKey(void) const
{
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008E87A0 XB1.2.1 ? PC1.2 F0x00740980 PC1.1 F0x008024D0 PC1.0 F0x00802360 XB1.0 ?.
hkShapeType hkListShape::getType() const
{
    return HK_SHAPE_LIST;
}
