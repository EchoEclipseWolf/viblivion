// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWorldCallbackUtil.obj).
// Static fire* helpers: call every live listener back to front, then compact out the null slots.
#ifndef HK_DYNAMICS2_WORLD_CALLBACK_UTIL_H
#define HK_DYNAMICS2_WORLD_CALLBACK_UTIL_H

#include <hkbase/hkBase.h>

class hkWorld;
class hkAction;
class hkEntity;
class hkPhantom;
class hkConstraintInstance;
class hkSimulationIsland;
class hkStepInfo;
struct hkContactPointAddedEvent;
struct hkContactPointConfirmedEvent;
struct hkContactPointRemovedEvent;
struct hkContactProcessEvent;

// Type location src: TDU PDB.
class hkWorldCallbackUtil
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC260 XB1.2.1 ? PC1.2 0x007344A0 PC1.1 0x007C51F0 PC1.0 0x007C5160 XB1.0 ?.
	static void HK_CALL fireActionAdded(hkWorld* world, hkAction* action);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC2F0 XB1.2.1 ? PC1.2 0x00734530 PC1.1 0x007C5280 PC1.0 0x007C51F0 XB1.0 ?.
	static void HK_CALL fireActionRemoved(hkWorld* world, hkAction* action);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC380 XB1.2.1 0x827F3C98 PC1.2 0x007345C0 PC1.1 0x007C5310 PC1.0 0x007C5280 XB1.0 ?.
	static void HK_CALL fireEntityAdded(hkWorld* world, hkEntity* entity);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC410 XB1.2.1 0x827F3D00 PC1.2 0x00734650 PC1.1 0x007C53A0 PC1.0 0x007C5310 XB1.0 ?.
	static void HK_CALL fireEntityRemoved(hkWorld* world, hkEntity* entity);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC4A0 XB1.2.1 ? PC1.2 0x007346E0 PC1.1 0x007C5430 PC1.0 0x007C53A0 XB1.0 ?.
	static void HK_CALL fireEntityShapeSet(hkWorld* world, hkEntity* entity);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC530 XB1.2.1 0x827F3DD0 PC1.2 0x00734770 PC1.1 0x007C54C0 PC1.0 0x007C5430 XB1.0 ?.
	static void HK_CALL firePhantomAdded(hkWorld* world, hkPhantom* phantom);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC5C0 XB1.2.1 0x827F3E38 PC1.2 0x00734800 PC1.1 0x007C5550 PC1.0 0x007C54C0 XB1.0 ?.
	static void HK_CALL firePhantomRemoved(hkWorld* world, hkPhantom* phantom);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC650 XB1.2.1 ? PC1.2 0x00734890 PC1.1 0x007C55E0 PC1.0 0x007C5550 XB1.0 ?.
	static void HK_CALL firePhantomShapeSet(hkWorld* world, hkPhantom* phantom);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC6E0 XB1.2.1 0x827F3F08 PC1.2 0x00734920 PC1.1 0x007C5670 PC1.0 0x007C55E0 XB1.0 ?.
	static void HK_CALL fireConstraintAdded(hkWorld* world, hkConstraintInstance* constraint);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC770 XB1.2.1 0x827F3F70 PC1.2 0x007349B0 PC1.1 0x007C5700 PC1.0 0x007C5670 XB1.0 ?.
	static void HK_CALL fireConstraintRemoved(hkWorld* world, hkConstraintInstance* constraint);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC800 XB1.2.1 0x827F3FD8 PC1.2 0x00734A40 PC1.1 0x007C5790 PC1.0 0x007C5700 XB1.0 ?.
	static void HK_CALL fireContactPointAdded(hkWorld* world, hkContactPointAddedEvent& event);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC890 XB1.2.1 ? PC1.2 0x00734AD0 PC1.1 0x007C5820 PC1.0 0x007C5790 XB1.0 ?.
	static void HK_CALL fireContactPointConfirmed(hkWorld* world, hkContactPointConfirmedEvent& event);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC920 XB1.2.1 ? PC1.2 0x00734B60 PC1.1 0x007C58B0 PC1.0 0x007C5820 XB1.0 ?.
	static void HK_CALL fireContactPointRemoved(hkWorld* world, hkContactPointRemovedEvent& event);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DC9B0 XB1.2.1 ? PC1.2 0x00734BF0 PC1.1 0x007C5940 PC1.0 0x007C58B0 XB1.0 ?.
	static void HK_CALL fireContactProcess(hkWorld* world, hkContactProcessEvent& event);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DCA40 XB1.2.1 ? PC1.2 0x00734C80 PC1.1 0x007C59D0 PC1.0 0x007C5940 XB1.0 ?.
	static void HK_CALL fireWorldDeleted(hkWorld* world);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DCAC0 XB1.2.1 0x827F4200 PC1.2 0x00734D00 PC1.1 0x007C5A50 PC1.0 0x007C59C0 XB1.0 ?.
	static void HK_CALL fireIslandActivated(hkWorld* world, hkSimulationIsland* island);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DCC10 XB1.2.1 0x827F4340 PC1.2 0x00734E50 PC1.1 0x007C5BA0 PC1.0 0x007C5B10 XB1.0 ?.
	static void HK_CALL fireIslandDeactivated(hkWorld* world, hkSimulationIsland* island);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DCD60 XB1.2.1 0x827F4480 PC1.2 0x00734FA0 PC1.1 0x007C5CF0 PC1.0 0x007C5C60 XB1.0 ?.
	static void HK_CALL firePostSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DCDF0 XB1.2.1 0x827F44F0 PC1.2 0x00735030 PC1.1 0x007C5D80 PC1.0 0x007C5CF0 XB1.0 ?.
	static void HK_CALL firePostIntegrateCallback(hkWorld* world, const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DCE80 XB1.2.1 0x827F4560 PC1.2 0x007350C0 PC1.1 0x007C5E10 PC1.0 0x007C5D80 XB1.0 ?.
	static void HK_CALL firePostCollideCallback(hkWorld* world, const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DCF10 XB1.2.1 0x827F45D0 PC1.2 0x00735150 PC1.1 0x007C5EA0 PC1.0 0x007C5E10 XB1.0 ?.
	static void HK_CALL fireIslandPostIntegrateCallback(hkWorld* world, hkSimulationIsland* island, const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DCFA0 XB1.2.1 0x827F4640 PC1.2 0x007351E0 PC1.1 0x007C5F30 PC1.0 0x007C5EA0 XB1.0 ?.
	static void HK_CALL fireIslandPostCollideCallback(hkWorld* world, hkSimulationIsland* island, const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DD030 XB1.2.1 0x827F46B0 PC1.2 0x00735270 PC1.1 0x007C5FC0 PC1.0 0x007C5F30 XB1.0 ?.
	static void HK_CALL fireInactiveEntityMoved(hkWorld* world, hkEntity* entity);
};

#endif
