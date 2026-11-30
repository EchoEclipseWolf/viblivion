// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppSplitter.obj).

#include <hkinternal/collide/mopp/builder/hkMoppDefaultSplitter.h>
#include <hkinternal/collide/mopp/builder/hkMoppSplitter.h>

// FUNCTION PC1.2.1 0x00943890 XB1.2.1 ? PC1.2 0x0079BC10 PC1.1 0x00836820 PC1.0 0x00836720 XB1.0 ?.
hkMoppSplitter::hkMoppSplitParams::hkMoppSplitParams(int mode)
{
	m_checkAllEveryN = 5;
	m_minRangeMaxListCheck = 5;
	m_tolerance = 0.1f;
	m_maxPrimitiveSplits = 1000;
	m_maxPrimitiveSplitsPerNode = 10;
	switch (mode)
	{
	case 0:
		m_tolerance = 0.2f;
		break;
	case 1:
		m_tolerance = 0.05f;
		m_maxPrimitiveSplitsPerNode = 30;
		break;
	}
}
