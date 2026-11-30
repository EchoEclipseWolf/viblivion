// File src: inferred.
// Interface: vptr only.
#ifndef HK_DYNAMICS2_ISLANDPOSTINTEGRATELISTENER_H
#define HK_DYNAMICS2_ISLANDPOSTINTEGRATELISTENER_H

#include <hkbase/hkBase.h>

class hkSimulationIsland;
class hkStepInfo;

// Type location src: TDU PDB.
class hkIslandPostIntegrateListener
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkIslandPostIntegrateListener() {}
	virtual void postIntegrateCallback(hkSimulationIsland* island, const hkStepInfo& stepInfo) = 0;
};

#endif
