// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSphereSphereAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_SPHERESPHERE_HKSPHERESPHEREAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_SPHERESPHERE_HKSPHERESPHEREAGENT_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkmath/hkMath.h>
class hkContactPoint;
class hkCollisionDispatcher;
// Type location src: TDU PDB.
class hkSphereSphereAgent : public hkIterativeLinearCastAgent
{
    public:
#if !defined(HK_PLATFORM_SPU)
		static void HK_CALL initAgentFunc(hkCollisionDispatcher::AgentFuncs& f);
#else
		static void HK_CALL initAgentFunc(hkSpuCollisionQueryDispatcher::AgentFuncs& f);
#endif
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x008FD680 XB1.2.1 0x8281B4C0 PC1.2 0x00755850 PC1.1 0x007EF550 PC1.0 0x007EF460 XB1.0 ?.
        static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
        static void HK_CALL registerAgent2(hkCollisionDispatcher* dispatcher);
        virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FD160 XB1.2.1 0x8281ADD8 PC1.2 0x00755330 PC1.1 0x007EF030 PC1.0 0x007EEF40 XB1.0 ?.
		virtual void getClosestPoints( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& pointDetails); 
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FD300 XB1.2.1 0x8281AFF8 PC1.2 0x007554D0 PC1.1 0x007EF1D0 PC1.0 0x007EF0E0 XB1.0 ?.
		static void HK_CALL staticGetClosestPoints( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, class hkCdPointCollector& collector  );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FD4A0 XB1.2.1 0x8281B220 PC1.2 0x00755670 PC1.1 0x007EF370 PC1.0 0x007EF280 XB1.0 ?.
		virtual void getPenetrations( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FD590 XB1.2.1 0x8281B368 PC1.2 0x00755760 PC1.1 0x007EF460 PC1.0 0x007EF370 XB1.0 ?.
		static void  HK_CALL staticGetPenetrations( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector );
		virtual void cleanup();
	private:
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		inline hkSphereSphereAgent(hkContactMgr* mgr);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		static HK_FORCE_INLINE hkBool getClosestPoint( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactPoint& contact );
	protected:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FCF50 XB1.2.1 0x8281AB10 PC1.2 0x00755120 PC1.1 0x007EEE20 PC1.0 0x007EED30 XB1.0 ?.
		static hkCollisionAgent* HK_CALL createSphereSphereAgent(	const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
	protected:
		hkContactPointId m_contactPointId;  // Name src: inferred
};
#endif
