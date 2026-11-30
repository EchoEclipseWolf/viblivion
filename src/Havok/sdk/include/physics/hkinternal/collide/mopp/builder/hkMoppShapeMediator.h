// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppShapeMediator.obj).
// Feeds a hkShapeCollection to the MOPP compiler (primitive = child shape key plus its projected extent). ). Name
// src: TDU map getPrimitives, splitPrimitive.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPSHAPEMEDIATOR_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPSHAPEMEDIATOR_H
#include <hkinternal/collide/mopp/builder/hkMoppDefaultSplitter.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>

// Type location src: OR PDB.
class hkMoppShapeMediator : public hkMoppMediator
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MOPP)
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00943420 XB1.2.1 0x8286E090 PC1.2 0x0079B7A0 PC1.1 0x008363B0 PC1.0 0x008362B0 XB1.0 ?.
	hkMoppShapeMediator(const hkShapeCollection* collection);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00943450 XB1.2.1 ? PC1.2 0x0079B7D0 PC1.1 0x008363E0 PC1.0 0x008362E0 XB1.0 ?.
	virtual ~hkMoppShapeMediator();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00943410 XB1.2.1 0x82629540 PC1.2 0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
	virtual int getNumPrimitives();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x009433A0 XB1.2.1 ? PC1.2 0x0079B730 PC1.1 0x00836340 PC1.0 0x00836240 XB1.0 ?.
	virtual void getPrimitives(hkMoppCompilerPrimitive* primitives);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00943380 XB1.2.1 ? PC1.2 0x0079B710 PC1.1 0x00836320 PC1.0 0x00836220 XB1.0 ?.
	virtual int getPrimitiveProperties(const hkMoppCompilerPrimitive& primitive, unsigned int* const properties);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00943460 XB1.2.1 0x8286E108 PC1.2 0x0079B7E0 PC1.1 0x008363F0 PC1.0 0x008362F0 XB1.0 ?.
	virtual void projectPrimitives(const hkVector4& direction, hkMoppCompilerPrimitive* primitives, int count, float* minimum, float* maximum);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00943540 XB1.2.1 0x8286E228 PC1.2 0x0079B8C0 PC1.1 0x008364D0 PC1.0 0x008363D0 XB1.0 ?.
	virtual void findExtents(const hkVector4& direction, const hkMoppCompilerPrimitive* primitives, int count, float* minimum, float* maximum);
	virtual void splitPrimitive(hkMoppCompilerPrimitive* primitive, const hkVector4* direction, float minimum, int depth, hkMoppCompilerPrimitive* output) const;

	const hkShapeCollection* m_shapeCollection;	// +0x08. Name src: inferred
	int m_numChildShapes;				// +0x0C. Name src: inferred
};

#endif
