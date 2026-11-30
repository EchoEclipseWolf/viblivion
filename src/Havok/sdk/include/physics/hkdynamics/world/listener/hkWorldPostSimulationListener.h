// File src: inferred.
// Interface: vptr only.
#ifndef HK_DYNAMICS2_WORLDPOSTSIMULATIONLISTENER_H
#define HK_DYNAMICS2_WORLDPOSTSIMULATIONLISTENER_H

#include <hkbase/hkBase.h>

class hkWorld;
class hkEntity;
class hkStepInfo;

// Type location src: TDU PDB.
class hkWorldPostSimulationListener
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkWorldPostSimulationListener() {}
	virtual void postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo) = 0;
	// Name src: EXE.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void inactiveEntityMovedCallback(hkEntity* entity) {}
};

#endif
