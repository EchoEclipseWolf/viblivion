// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBoxBoxAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_BOXBOX_HKBOXBOXAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_BOXBOX_HKBOXBOXAGENT_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/boxbox/hkBoxBoxManifold.h>
#include <hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkmath/hkMath.h>
/* missing include Physics/Collide/Agent/ConvexAgent/BoxBox/hkpBoxBoxManifold.h */
class hkCollisionDispatcher;
// Type location src: TDU PDB.
class hkBoxBoxAgent : public hkIterativeLinearCastAgent
{
	public:
#if !defined(HK_PLATFORM_SPU)
		static void HK_CALL initAgentFunc(hkCollisionDispatcher::AgentFuncs& f);
#else
		static void HK_CALL initAgentFunc(hkSpuCollisionQueryDispatcher::AgentFuncs& f);
#endif
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FE230 XB1.2.1 0x8281C330 PC1.2 0x00756400 PC1.1 0x007F0100 PC1.0 0x007F0010 XB1.0 ?.
		static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FDB70 XB1.2.1 0x8281BB68 PC1.2 0x00755D40 PC1.1 0x007EFA40 PC1.0 0x007EF950 XB1.0 ?.
		virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		virtual void getClosestPoints( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, class hkCdPointCollector& collector ) { staticGetClosestPoints(bodyA, bodyB, input, collector); }
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FDD90 XB1.2.1 0x8281BDC8 PC1.2 0x00755F60 PC1.1 0x007EFC60 PC1.0 0x007EFB70 XB1.0 ?.
		static void HK_CALL staticGetClosestPoints( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, class hkCdPointCollector& collector ) ;
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		virtual void getPenetrations( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector ) { staticGetPenetrations(bodyA, bodyB, input, collector); }
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FDFF0 XB1.2.1 0x8281C080 PC1.2 0x007561C0 PC1.1 0x007EFEC0 PC1.0 0x007EFDD0 XB1.0 ?.
		static void HK_CALL staticGetPenetrations( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
		virtual void cleanup();
		// Name src: TH1 PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		inline static void HK_CALL setAttemptToFindAllEdges( hkBool findEm )
		{
			m_attemptToFindAllEdges = findEm;
		}
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		inline static hkBool HK_CALL getAttemptToFindAllEdges()
		{
			return m_attemptToFindAllEdges;
		}
	protected:
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkBoxBoxAgent( hkContactMgr* contactMgr ):  hkIterativeLinearCastAgent(contactMgr){}
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FDA70 XB1.2.1 0x8281B9F8 PC1.2 0x00755C40 PC1.1 0x007EF940 PC1.0 0x007EF850 XB1.0 ?.
		static hkCollisionAgent* HK_CALL createBoxBoxAgent(	const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* contactMgr);
	protected:
		hkBoxBoxManifold m_manifold;  // Name src: inferred
		static hkBool m_attemptToFindAllEdges;
};
#endif
