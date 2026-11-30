// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiSphereTriangleAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_DEPRECATED_MULTISPHERETRIANGLE_HKMULTISPHERETRIANGLEAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_DEPRECATED_MULTISPHERETRIANGLE_HKMULTISPHERETRIANGLEAGENT_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h>
#include <hkcollide/shape/MultiSphere/hkMultiSphereShape.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
#include <hkmath/hkMath.h>
class hkCollisionDispatcher;
// Type location src: TDU PDB.
class hkMultiSphereTriangleAgent : public hkIterativeLinearCastAgent
{
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x008F8C90 XB1.2.1 0x82815730 PC1.2 0x00750F80 PC1.1 0x007EAC50 PC1.0 0x007EAA70 XB1.0 ?.
        static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F8810 XB1.2.1 0x82815248 PC1.2 0x00750B00 PC1.1 0x007EA7D0 PC1.0 0x007EA5F0 XB1.0 ?.
		virtual void getPenetrations( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F8980 XB1.2.1 0x828153B8 PC1.2 0x00750C70 PC1.1 0x007EA940 PC1.0 0x007EA760 XB1.0 ?.
		static void HK_CALL staticGetPenetrations( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F8380 XB1.2.1 0x82814D50 PC1.2 0x00750670 PC1.1 0x007EA340 PC1.0 0x007EA160 XB1.0 ?.
		virtual void getClosestPoints( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& pointDetails); 
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F85C0 XB1.2.1 0x82814FC8 PC1.2 0x007508B0 PC1.1 0x007EA580 PC1.0 0x007EA3A0 XB1.0 ?.
		static void HK_CALL staticGetClosestPoints( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, class hkCdPointCollector& collector  );
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x008F80F0 XB1.2.1 0x82814A50 PC1.2 0x007503E0 PC1.1 0x007EA0B0 PC1.0 0x007E9ED0 XB1.0 ?.
        virtual inline void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
		virtual void cleanup();
	protected:
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkMultiSphereTriangleAgent( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* contactMgr );
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x008F8030 XB1.2.1 0x82814838 PC1.2 0x00750230 PC1.1 0x007E9FF0 PC1.0 0x007E9E10 XB1.0 ?.
        static hkCollisionAgent* HK_CALL createMultiSphereTriangleAgent( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* contactMgr);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F8090 XB1.2.1 0x828149B0 PC1.2 0x00750380 PC1.1 0x007EA050 PC1.0 0x007E9E70 XB1.0 ?.
		static hkCollisionAgent* HK_CALL createTriangleMultiSphereAgent( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* contactMgr);
	protected:
		hkCollideTriangleUtil::ClosestPointTriangleCache m_closestPointTriangleCache;  // Name src: inferred
		hkContactPointId m_contactPointId[hkMultiSphereShape::MAX_SPHERES];  // Name src: inferred
};
#endif
