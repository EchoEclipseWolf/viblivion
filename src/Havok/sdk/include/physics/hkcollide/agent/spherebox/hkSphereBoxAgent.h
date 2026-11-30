// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSphereBoxAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_SPHEREBOX_HKSPHEREBOXAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_SPHEREBOX_HKSPHEREBOXAGENT_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h>
#include <hkmath/hkMath.h>
class hkContactPoint;
class hkCollisionDispatcher;
// Type location src: TDU PDB.
class hkSphereBoxAgent : public hkIterativeLinearCastAgent
{
    public:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FB650 XB1.2.1 0x82818B08 PC1.2 0x00753820 PC1.1 0x007ED4F0 PC1.0 0x007ED400 XB1.0 ?.
		static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x008FAA30 XB1.2.1 0x82817B20 PC1.2 0x00752C00 PC1.1 0x007EC8D0 PC1.0 0x007EC7E0 XB1.0 ?.
        virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FAD60 XB1.2.1 0x82817F50 PC1.2 0x00752F30 PC1.1 0x007ECC00 PC1.0 0x007ECB10 XB1.0 ?.
		virtual void getClosestPoints( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector); 
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FB040 XB1.2.1 0x82818338 PC1.2 0x00753210 PC1.1 0x007ECEE0 PC1.0 0x007ECDF0 XB1.0 ?.
		static void HK_CALL staticGetClosestPoints( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, class hkCdPointCollector& collector  );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		virtual void getPenetrations(const  hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector ) { staticGetPenetrations(bodyA, bodyB, input, collector); }
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FB320 XB1.2.1 0x82818720 PC1.2 0x007534F0 PC1.1 0x007ED1C0 PC1.0 0x007ED0D0 XB1.0 ?.
		static void HK_CALL staticGetPenetrations(const  hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector );
		// Name src: EXE.
		// FUNCTION PC1.2.1 F0x008FA9A0 XB1.2.1 ? PC1.2 F0x00752B70 PC1.1 F0x007EC840 PC1.0 F0x007EC750 XB1.0 ?.
		virtual void cleanup();
	protected:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
		static hkCollisionAgent* HK_CALL createSphereBoxAgent(const 	hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FAA00 XB1.2.1 0x82817AB0 PC1.2 0x00752BD0 PC1.1 0x007EC8A0 PC1.0 0x007EC7B0 XB1.0 ?.
		static hkCollisionAgent* HK_CALL createBoxSphereAgent(	const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
     protected:
		 // Name src: TDU PDB.
		 // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		 HK_FORCE_INLINE hkSphereBoxAgent( hkContactMgr* mgr  ) : hkIterativeLinearCastAgent( mgr ) { m_contactPointId = HK_INVALID_CONTACT_POINT; }
	private:
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		static HK_FORCE_INLINE hkBool  getClosestPoint( const hkCdBody& bodyA, const hkCdBody& bodyB,  const hkCollisionInput& input, hkContactPoint& contactOut);
	protected:
		hkContactPointId m_contactPointId;  // Name src: inferred
};
#endif
