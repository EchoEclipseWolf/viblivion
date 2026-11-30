// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkUnionFind.obj).

#include <hkbase/sort/hkUnionFind.h>
#include <hkbase/htl/hkArray.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0091F220 XB1.2.1 0x82846570 PC1.2 0x00777520 PC1.1 0x00810F30 PC1.0 0x00810E60 XB1.0 ?.
void hkUnionFind::addEdge(int i1, int i2)
{
    if (i1 > i2)
    {
        int temporary = i1;
        i1 = i2;
        i2 = temporary;
    }

    const int root1 = findRootOfNode(i1);
    const int root2 = findRootOfNode(i2);
    if (root1 != root2)
        unionRoots(root1, root2);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0091F3A0 XB1.2.1 0x828467B8 PC1.2 0x007776A0 PC1.1 0x008110B0 PC1.0 0x00810FE0 XB1.0 ?.
void hkUnionFind::assignGroups(hkArray<int>& elementsPerGroup)
{
    collapseTree();
    int numGroups=0;
    for(int i=0;i<m_parents.getSize();++i)
    {
        const int parent=m_parents[i];
        if(parent<0)
        {
            elementsPerGroup.pushBack(-parent);
            m_parents[i]=numGroups++;
        }
        else
        {
            const int group=m_parents[parent];
            m_parents[i]=group;
        }
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0091F300 XB1.2.1 ? PC1.2 0x00777600 PC1.1 0x00811010 PC1.0 0x00810F40 XB1.0 ?.
void hkUnionFind::collapseTree()
{
	int* c = m_parents.begin();
	int* end = m_parents.end();
	for (; c != end; ++c)
	{
		if (*c >= 0)
		{
			while (m_parents[*c] >= 0)
			{
				*c = m_parents[*c];
			}
		}
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0091F340 XB1.2.1 0x82846730 PC1.2 0x00777640 PC1.1 0x00811050 PC1.0 0x00810F80 XB1.0 ?.
// Caller: hkWorldOperationUtil::splitSimulationIslands.
hkUnionFind::hkUnionFind(IntArray& parents, int numnode)
	: m_parents(parents)
{
	m_parents.setSize(numnode);
	for (int i = 0; i < numnode; i++)
	{
		m_parents[i] = -1;
	}
}
