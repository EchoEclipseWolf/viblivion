// File src: inferred.
// Interface: vptr only.
#ifndef HK_DYNAMICS2_ISLANDACTIVATIONLISTENER_H
#define HK_DYNAMICS2_ISLANDACTIVATIONLISTENER_H

#include <hkbase/hkBase.h>

class hkSimulationIsland;

// Type location src: TDU PDB.
class hkIslandActivationListener
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkIslandActivationListener() {}
	virtual void islandActivatedCallback(hkSimulationIsland* island) = 0;
	virtual void islandDeactivatedCallback(hkSimulationIsland* island) = 0;
};

#endif
