// File src: inferred.
// And its default implementation hkDefaultWorldMaintenanceMgr. Name src: TDU PDB.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_MAINTENANCE_HKWORLDMAINTENANCEMGR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_MAINTENANCE_HKWORLDMAINTENANCEMGR_H
#include <hkbase/hkBase.h>

class hkWorld;
class hkStepInfo;

// Type location src: TDU PDB.
// CLASS hkWorldMaintenanceMgr. Name src: TDU PDB
class hkWorldMaintenanceMgr : public hkReferencedObject
{
public:
	virtual void init(hkWorld* world) = 0;
	virtual void performMaintenance(hkWorld* world, hkStepInfo& stepInfo) = 0;
};

// Type location src: inferred.
class hkDefaultWorldMaintenanceMgr : public hkWorldMaintenanceMgr
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DEC10 XB1.2.1 ? PC1.2 0x00736E50 PC1.1 0x007C7100 PC1.0 0x007C7060 XB1.0 ?.
	hkDefaultWorldMaintenanceMgr();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DEBF0 XB1.2.1 ? PC1.2 0x00736E30 PC1.1 0x007C70E0 PC1.0 0x007C7040 XB1.0 ?.
	virtual void init(hkWorld* world);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DED90 XB1.2.1 0x827F6CF0 PC1.2 0x00737000 PC1.1 0x007C7280 PC1.0 0x007C71E0 XB1.0 ?.
	virtual void performMaintenance(hkWorld* world, hkStepInfo& stepInfo);

private:
	void resetWorldTime(hkWorld* world, hkStepInfo& stepInfo);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x008DED40 XB1.2.1 0x827F6C58 PC1.2 0x00736FB0 PC1.1 0x007C7230 PC1.0 0x007C7190 XB1.0 ?.
	void markIslandsForDeactivation(hkWorld* world, hkStepInfo& stepInfo);

	hkReal m_minAllowedTimeValue;  // +0x8. Name src: inferred
	hkReal m_maxAllowedTimeValue;  // +0xC. Name src: inferred
};


#endif
