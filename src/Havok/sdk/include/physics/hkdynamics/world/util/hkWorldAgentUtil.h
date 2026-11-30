// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/world/util/hkworldagentutil.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_HKWORLDAGENTUTIL_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_HKWORLDAGENTUTIL_H
#include <hkbase/hkBase.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnTrack.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
#include <hkmath/hkMath.h>
struct hkCollisionInput;
struct hkProcessCollisionInput;

// Type location src: TDU PDB.
class hkWorldAgentUtil
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E7850 XB1.2.1 0x82801510 PC1.2 0x0073FA20 PC1.1 0x007CFC00 PC1.0 0x007CFBF0 XB1.0 ?.
	static hkAgentNnEntry* HK_CALL addAgent(hkLinkedCollidable* collA, hkLinkedCollidable* collB, const hkProcessCollisionInput& input);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E7920 XB1.2.1 0x82801850 PC1.2 0x0073FAF0 PC1.1 0x007CFCD0 PC1.0 0x007CFCC0 XB1.0 ?.
	static void HK_CALL removeAgent(hkAgentNnEntry* agent);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E7740 XB1.2.1 0x82801688 PC1.2 0x0073F910 PC1.1 0x007CFAF0 PC1.0 0x007CFAE0 XB1.0 ?.
	static hkSimulationIsland* HK_CALL getIslandFromAgentEntry(hkAgentNnEntry* entry, hkSimulationIsland* candidateA, hkSimulationIsland* candidateB);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E77C0 XB1.2.1 0x82801748 PC1.2 0x0073F990 PC1.1 0x007CFB70 PC1.0 0x007CFB60 XB1.0 ?.
	static void HK_CALL invalidateTim(hkEntity* entity, hkCollisionInput& collisionInput);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E77F0 XB1.2.1 0x828017A0 PC1.2 0x0073F9C0 PC1.1 0x007CFBA0 PC1.0 0x007CFB90 XB1.0 ?.
	static void HK_CALL warpTime(hkSimulationIsland* island, float oldTime, float newTime, hkCollisionInput& collisionInput);
};

#endif
