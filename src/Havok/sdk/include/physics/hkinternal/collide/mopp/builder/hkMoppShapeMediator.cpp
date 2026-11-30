// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppShapeMediator.obj).

#include <hkinternal/collide/mopp/builder/hkMoppShapeMediator.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00943460 XB1.2.1 0x8286E108 PC1.2 0x0079B7E0 PC1.1 0x008363F0 PC1.0 0x008362F0 XB1.0 ?.
void hkMoppShapeMediator::projectPrimitives(const hkVector4& direction, hkMoppCompilerPrimitive* primitives, int numPrimitives, float* minimumOut, float* maximumOut)
{
	*minimumOut = 3.402823466e+38f;
	*maximumOut = -3.402823466e+38f;
	if (numPrimitives > 0)
	{
		float* primitiveMaximum = &primitives->m_extent.m_max;
		hkMoppCompilerPrimitive* primitive = primitives;
		int remaining = numPrimitives;
		do
		{
			const hkShapeKey primitiveId = primitive->m_primitiveID;
			const hkShapeCollection* shapeCollection = m_shapeCollection;
			hkShapeCollection::ShapeBuffer buffer;
			const hkShape* shape = shapeCollection->getChildShape(primitiveId, buffer);
			float minimum;
			float maximum;
			if (shape)
			{
				maximum = shape->getMaximumProjection(direction);
				hkVector4 opposite;
				opposite.setNeg4(direction);
				minimum = -shape->getMaximumProjection(opposite);
			}
			else
			{
				minimum = 0.0f;
				maximum = 0.0f;
			}
			primitiveMaximum[-1] = minimum;
			primitiveMaximum[0] = maximum;
			if (minimum < *minimumOut)
			{
				*minimumOut = minimum;
			}
			if (maximum > *maximumOut)
			{
				*maximumOut = maximum;
			}
			primitiveMaximum += 4;
			++primitive;
		}
		while (--remaining != 0);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00943540 XB1.2.1 0x8286E228 PC1.2 0x0079B8C0 PC1.1 0x008364D0 PC1.0 0x008363D0 XB1.0 ?.
void hkMoppShapeMediator::findExtents(const hkVector4& direction, const hkMoppCompilerPrimitive* primitives, int numPrimitives, float* minimumOut, float* maximumOut)
{
	*minimumOut = 3.402823466e+38f;
	*maximumOut = -3.402823466e+38f;
	while (numPrimitives-- > 0)
	{
		const hkShapeKey primitiveId = primitives->m_primitiveID;
		const hkShapeCollection* shapeCollection = m_shapeCollection;
		hkShapeCollection::ShapeBuffer buffer;
		const hkShape* shape = shapeCollection->getChildShape(primitiveId, buffer);
		float minimum;
		float maximum;
		if (shape)
		{
			maximum = shape->getMaximumProjection(direction);
			hkVector4 opposite;
			opposite.setNeg4(direction);
			minimum = -shape->getMaximumProjection(opposite);
		}
		else
		{
			minimum = 0.0f;
			maximum = 0.0f;
		}
		if (minimum < *minimumOut)
		{
			*minimumOut = minimum;
		}
		if (maximum > *maximumOut)
		{
			*maximumOut = maximum;
		}
		++primitives;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00943450 XB1.2.1 ? PC1.2 0x0079B7D0 PC1.1 0x008363E0 PC1.0 0x008362E0 XB1.0 ?.
hkMoppShapeMediator::~hkMoppShapeMediator()
{
	m_shapeCollection = HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00943410 XB1.2.1 0x82629540 PC1.2 0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
int hkMoppShapeMediator::getNumPrimitives()
{
	return m_numChildShapes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009433A0 XB1.2.1 ? PC1.2 0x0079B730 PC1.1 0x00836340 PC1.0 0x00836240 XB1.0 ?.
void hkMoppShapeMediator::getPrimitives(hkMoppCompilerPrimitive* primitives)
{
	int count = m_numChildShapes;
	hkShapeKey key = m_shapeCollection->getFirstKey();
	for (; count > 0; count--)
	{
		primitives->m_primitiveID = key;
		primitives->m_primitiveID2 = 0;
		primitives++;
		key = m_shapeCollection->getNextKey(key);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00943380 XB1.2.1 ? PC1.2 0x0079B710 PC1.1 0x00836320 PC1.0 0x00836220 XB1.0 ?.
int hkMoppShapeMediator::getPrimitiveProperties(const hkMoppCompilerPrimitive& primitive, unsigned int* const properties)
{
	*properties = primitive.m_primitiveID2;
	return 1;
}

// Name src: OR PDB. Shapes are never split: the output is a copy.
// FUNCTION PC1.2.1 0x009433E0 XB1.2.1 ? PC1.2 0x0079B770 PC1.1 0x00836380 PC1.0 0x00836280 XB1.0 ?.
// Shapes are never split: the output is a copy.
void hkMoppShapeMediator::splitPrimitive(hkMoppCompilerPrimitive* primitive, const hkVector4* direction, float minimum, int depth, hkMoppCompilerPrimitive* output) const
{
	*output = *primitive;
}

// FUNCTION PC1.2.1 0x00943620 XB1.2.1 0x8286E340 PC1.2 0x0079B9A0 PC1.1 0x008365B0 PC1.0 0x008364B0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00943420 XB1.2.1 0x8286E090 PC1.2 0x0079B7A0 PC1.1 0x008363B0 PC1.0 0x008362B0 XB1.0 ?.
hkMoppShapeMediator::hkMoppShapeMediator(const hkShapeCollection* collection) : m_shapeCollection(collection)
{
	m_numChildShapes = collection->getNumChildShapes();
}
