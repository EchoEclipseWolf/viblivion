// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkUnionFind.obj).
#ifndef HK_SDK_COMMON_HKBASE_ALGORITHM_UNIONFIND_HKUNIONFIND_H
#define HK_SDK_COMMON_HKBASE_ALGORITHM_UNIONFIND_HKUNIONFIND_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
class hkUnionFind
{
public:
	typedef hkArray<int> IntArray;
	HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE, hkUnionFind)
	hkUnionFind(IntArray& parents, int numnode);
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x0091F220 XB1.2.1 0x82846570 PC1.2 0x00777520 PC1.1 0x00810F30 PC1.0 0x00810E60 XB1.0 ?.
	void addEdge(int i1, int i2);
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x0091F3A0 XB1.2.1 0x828467B8 PC1.2 0x007776A0 PC1.1 0x008110B0 PC1.0 0x00810FE0 XB1.0 ?.
	void assignGroups(hkArray<int>& elementsPerGroup);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x0091F300 XB1.2.1 ? PC1.2 0x00777600 PC1.1 0x00811010 PC1.0 0x00810F40 XB1.0 ?.
	void collapseTree();
	// Name src: TDU PDB; 3.1 has no m_numNodes, the exe compares against -m_parents size.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool isOneGroup() { return m_parents[0] == -m_parents.getSize(); }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE int findRootOfNode(int i)
	{
		int root = i;
		while (m_parents[root] >= 0)
		{
			root = m_parents[root];
		}
		while (m_parents[i] >= 0)
		{
			int next = m_parents[i];
			m_parents[i] = root;
			i = next;
		}
		return i;
	}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void unionRoots(int r1, int r2)
	{
		int s1 = m_parents[r1];
		int s2 = m_parents[r2];
		if (r1 < r2)
		{
			m_parents[r1] += s2;
			m_parents[r2] = r1;
		}
		else
		{
			m_parents[r2] += s1;
			m_parents[r1] = r2;
		}
	}
	IntArray& m_parents;  // Name src: FNV PDB
};

#endif
