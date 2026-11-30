// File src: inferred.
// Interface the MOPP compiler hands the finished tree to. Slots: 2 getNumSplittingPlaneDirections (returns 13), 3
// getSplittingPlaneDirections, 4 generateCode. Name src: TDU PDB.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPASSEMBLER_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPASSEMBLER_H
#include <hkinternal/collide/mopp/builder/hkMoppDefaultSplitter.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>


class hkMoppTreeNode;
class hkMoppNodeMgr;

// Type location src: inferred.
// CLASS hkMoppAssembler. Name src: TDU PDB
class hkMoppAssembler : public hkReferencedObject
{
public:
	// 0x30 bytes, 16-byte aligned; nested in hkMoppAssembler.
	HK_CLASSALIGN16(struct) hkMoppAssemblerParams
	{
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkMoppAssemblerParams()
		{
			m_relativeFitToleranceOfInternalNodes = 0.5f;
			m_absoluteFitToleranceOfTriangles = 0.2f;
			m_relativeFitToleranceOfTriangles = 1.0f;
			m_absoluteFitToleranceOfInternalNodes = 4;
			m_absoluteFitToleranceOfAxisAlignedTriangles.set(0.2f, 0.2f, 0.05f, 0.0f);
		}
		float m_relativeFitToleranceOfInternalNodes;		// +0x00
		float m_absoluteFitToleranceOfTriangles;		// +0x04
		float m_relativeFitToleranceOfTriangles;		// +0x08
		hkVector4 m_absoluteFitToleranceOfAxisAlignedTriangles;	// +0x10
		int m_absoluteFitToleranceOfInternalNodes;		// +0x20
	};
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MOPP)
	virtual int getNumSplittingPlaneDirections() const = 0;
	virtual const hkMoppSplittingPlaneDirection* getSplittingPlaneDirections() const = 0;
	virtual void assemble(hkMoppTreeNode* rootNode, hkMoppNodeMgr* mgr, int minimumNodesToFree) = 0;  // Slot 4. Name src: OR PDB.
	virtual void getScaleInfo(hkMoppTreeNode* rootNode, hkMoppCode::CodeInfo* scaleInfoOut) = 0;  /* slot 5 */
};

#endif
