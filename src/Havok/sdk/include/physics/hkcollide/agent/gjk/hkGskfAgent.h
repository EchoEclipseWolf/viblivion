// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkGskfAgent.obj).
// The GSK agent with a persistent hkGskManifold at +0x30.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_GJK_HKGSKFAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_GJK_HKGSKFAGENT_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/gjk/hkGskBaseAgent.h>
#include <hkinternal/collide/gjk/gskmanifold/hkGskManifold.h>
#include <hkmath/hkMath.h>
class hkCollisionDispatcher;
// Type location src: TDU PDB.
class hkGskfAgent : public hkGskBaseAgent
{
	public:
		static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x009397F0 XB1.2.1 0x828633B8 PC1.2 0x00791B10 PC1.1 0x0082C720 PC1.0 0x0082C6A0 XB1.0 ?.
		virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
		virtual void cleanup();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00939300 XB1.2.1 ? PC1.2 0x00791620 PC1.1 0x0082C230 PC1.0 0x0082C1B0 XB1.0 ?.
		virtual void removePoint(hkContactPointId idToRemove);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00939340 XB1.2.1 ? PC1.2 0x00791660 PC1.1 0x0082C270 PC1.0 0x0082C1F0 XB1.0 ?.
		virtual void commitPotential(hkContactPointId newId);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00939380 XB1.2.1 ? PC1.2 0x007916A0 PC1.1 0x0082C2B0 PC1.0 0x0082C230 XB1.0 ?.
		virtual void createZombie(hkContactPointId idTobecomeZombie);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x009393E0 XB1.2.1 0x82862F60 PC1.2 0x00791700 PC1.1 0x0082C310 PC1.0 0x0082C290 XB1.0 ?.
		static hkCollisionAgent* HK_CALL createGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x009393B0 XB1.2.1 0x82862F18 PC1.2 0x007916D0 PC1.1 0x0082C2E0 PC1.0 0x0082C260 XB1.0 ?.
		hkGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* mgr);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		virtual HK_FORCE_INLINE ~hkGskfAgent() {}
	protected:
		void processCollisionNoTim(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output);
	public:
		hkGskManifold m_manifold;  // Name src: inferred
};
#endif
