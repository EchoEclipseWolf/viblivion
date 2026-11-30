// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/class/hkFinishLoadedObjectFlag.h).
// hkBaseTypes.h includes this so every base class constructor sees it. Name and path src: OR PDB.
#ifndef HK_BASE_HKFINISHLOADEDOBJECTFLAG_H
#define HK_BASE_HKFINISHLOADEDOBJECTFLAG_H
#include <hkbase/types/hkBaseTypes.h>

// Type location src: TDU PDB.
class hkFinishLoadedObjectFlag
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkFinishLoadedObjectFlag() : m_finishing(0) {}
	int m_finishing;  // Name src: OR PDB
};

#endif
