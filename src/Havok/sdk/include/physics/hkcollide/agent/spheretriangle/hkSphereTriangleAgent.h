// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/spheretriangle/hkSphereTriangleAgent.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_SPHERETRIANGLE_HKSPHERETRIANGLEAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_SPHERETRIANGLE_HKSPHERETRIANGLEAGENT_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
#include <hkmath/hkMath.h>
class hkContactPoint;
class hkCollisionDispatcher;
// Type location src: TDU PDB.
class hkSphereTriangleAgent : public hkIterativeLinearCastAgent
{
    public:
#if !defined(HK_PLATFORM_SPU)
		static void HK_CALL initAgentFunc       (hkCollisionDispatcher::AgentFuncs& f);
		static void HK_CALL initAgentFuncInverse(hkCollisionDispatcher::AgentFuncs& f);
#else
		static void HK_CALL initAgentFunc       (hkSpuCollisionQueryDispatcher::AgentFuncs& f);
		static void HK_CALL initAgentFuncInverse(hkSpuCollisionQueryDispatcher::AgentFuncs& f);
#endif
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FC130 XB1.2.1 0x828199C0 PC1.2 0x00754300 PC1.1 0x007EE000 PC1.0 0x007EDF10 XB1.0 ?.
		static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
		static void HK_CALL registerAgent2(hkCollisionDispatcher* dispatcher);
        virtual inline void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FB980 XB1.2.1 0x82819088 PC1.2 0x00753B50 PC1.1 0x007ED820 PC1.0 0x007ED730 XB1.0 ?.
		virtual void getClosestPoints( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& pointDetails); 
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FBB20 XB1.2.1 0x82819278 PC1.2 0x00753CF0 PC1.1 0x007ED9C0 PC1.0 0x007ED8D0 XB1.0 ?.
		static void HK_CALL staticGetClosestPoints( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, class hkCdPointCollector& collector  );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FBCE0 XB1.2.1 0x82819480 PC1.2 0x00753EB0 PC1.1 0x007EDB80 PC1.0 0x007EDA90 XB1.0 ?.
		virtual void getPenetrations(const  hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FBE30 XB1.2.1 0x82819618 PC1.2 0x00754000 PC1.1 0x007EDCD0 PC1.0 0x007EDBE0 XB1.0 ?.
		static void HK_CALL staticGetPenetrations(const  hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector );
		virtual void cleanup();
	protected:
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkSphereTriangleAgent( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FB6E0 XB1.2.1 0x82818C38 PC1.2 0x007538B0 PC1.1 0x007ED580 PC1.0 0x007ED490 XB1.0 ?.
		static hkCollisionAgent* HK_CALL createSphereTriangleAgent(const 	hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008FB730 XB1.2.1 0x82818DA0 PC1.2 0x00753900 PC1.1 0x007ED5D0 PC1.0 0x007ED4E0 XB1.0 ?.
		static hkCollisionAgent* HK_CALL createTriangleSphereAgent(	const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
	public:
		// Type location src: inferred.
		enum ClosestPointResult
		{
			ST_CP_MISS,
			ST_CP_FACE,
			ST_CP_EDGE
		};
		static ClosestPointResult HK_CALL getClosestPoint( const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCollideTriangleUtil::ClosestPointTriangleCache& m_cache, hkContactPoint& cpoint);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		static HK_FORCE_INLINE ClosestPointResult getClosestPointInl( const  hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCollideTriangleUtil::ClosestPointTriangleCache& m_cache, hkContactPoint& cpoint);
		hkContactPointId m_contactPointId;  // Name src: inferred
		hkCollideTriangleUtil::ClosestPointTriangleCache m_closestPointTriangleCache;  // Name src: inferred
};
#endif
