// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkAgentMachineUtil.obj).
// Machine statistics helper.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_MACHINE_NN_HKAGENTMACHINEUTIL_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_MACHINE_NN_HKAGENTMACHINEUTIL_H
#include <hkbase/hkBase.h>
#include <hkinternal/collide/agent3/machine/1n/hkAgent1nTrack.h>
#include <hkmath/hkMath.h>
struct hkAgentNnTrack;
class hkStatisticsCollector;

// Type location src: TDU PDB.
class hkAgentMachineUtil
{
public:
	static void HK_CALL calc1nStatistics(const hkAgent1nTrack& track, hkStatisticsCollector* collector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00925ED0 XB1.2.1 0x8284D658 PC1.2 0x0077E1D0 PC1.1 0x0081DBD0 PC1.0 0x0081DB60 XB1.0 ?.
	static void HK_CALL calcNnStatistics(const hkAgentNnTrack& track, hkStatisticsCollector* collector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00925FB0 XB1.2.1 0x8284D7E0 PC1.2 0x0077E2B0 PC1.1 0x0081DCB0 PC1.0 0x0081DC40 XB1.0 ?.
	static void HK_CALL calcNnStatisticsContactMgrsOnly(const hkAgentNnTrack& track, hkStatisticsCollector* collector);
};

#endif
