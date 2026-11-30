// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkPredGskfAgent.obj).
// The predictive variant of hkGskfAgent for the convex/convex pair.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_GJK_HKPREDGSKFAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_GJK_HKPREDGSKFAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/gjk/hkGskfAgent.h>
class hkCollisionDispatcher;
// Type location src: TDU PDB.
class hkPredGskfAgent : public hkGskfAgent
{
	public:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FFC20 XB1.2.1 0x8281E0D0 PC1.2 0x00757DF0 PC1.1 0x007F1AF0 PC1.0 0x007F1A00 XB1.0 ?.
		static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
		static hkCollisionAgent* HK_CALL createPredGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkPredGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* mgr) : hkGskfAgent(bodyA, bodyB, mgr) {}
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FFC70 XB1.2.1 0x8281E140 PC1.2 0x00757E40 PC1.1 0x007F1B40 PC1.0 0x007F1A50 XB1.0 ?.
		virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
};
#endif
