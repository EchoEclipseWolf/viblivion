// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexListAgent.obj).
// ). The 3.1 agent is a predictive GSK agent on the convex hull of the list that falls back to the per-child
// shape-collection path. Name src: TDU PDB createConvexListAgent / createListConvexAgent,
// hkSymmetricAgentLinearCast<hkConvexListAgent>.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_DEPRECATED_CONVEXLIST_HKCONVEXLISTAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_DEPRECATED_CONVEXLIST_HKCONVEXLISTAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/gjk/hkPredGskfAgent.h>
#include <hkinternal/collide/agent3/machine/1n/hkAgent1nTrack.h>
class hkCollisionDispatcher;
class hkCdBodyPairCollector;
class hkCdPointCollector;
struct hkCollisionInput;
struct hkLinearCastCollisionInput;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;

// Type location src: TDU PDB.
// CLASS hkConvexListAgent. Name src: TDU PDB
class hkConvexListAgent : public hkPredGskfAgent
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x009029A0 XB1.2.1 0x828218C8 PC1.2 0x0075AB80 PC1.1 0x007F48D0 PC1.0 0x007F4790 XB1.0 ?.
	static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00902100 XB1.2.1 0x82820D68 PC1.2 0x0075A2E0 PC1.1 0x007F4030 PC1.0 0x007F3EF0 XB1.0 ?.
	static hkCollisionAgent* HK_CALL createConvexListAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00902930 XB1.2.1 0x82821820 PC1.2 0x0075AB10 PC1.1 0x007F4860 PC1.0 0x007F4720 XB1.0 ?.
	static hkCollisionAgent* HK_CALL createListConvexAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00902570 XB1.2.1 0x82821398 PC1.2 0x0075A750 PC1.1 0x007F44A0 PC1.0 0x007F4360 XB1.0 ?.
	virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x009023D0 XB1.2.1 0x82821148 PC1.2 0x0075A5B0 PC1.1 0x007F4300 PC1.0 0x007F41C0 XB1.0 ?.
	virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00902710 XB1.2.1 0x828215F0 PC1.2 0x0075A8F0 PC1.1 0x007F4640 PC1.0 0x007F4500 XB1.0 ?.
	virtual void linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00902A30 XB1.2.1 0x82821A20 PC1.2 0x0075AC10 PC1.1 0x007F4960 PC1.0 0x007F4820 XB1.0 ?.
	virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901C40 XB1.2.1 0x82820730 PC1.2 0x00759DF0 PC1.1 0x007F3B10 PC1.0 0x007F3A20 XB1.0 ?.
	virtual void cleanup();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901BE0 XB1.2.1 ? PC1.2 0x00759D90 PC1.1 0x007F3AB0 PC1.0 0x007F39C0 XB1.0 ?.
	virtual void removePoint(hkContactPointId idToRemove);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901C00 XB1.2.1 ? PC1.2 0x00759DB0 PC1.1 0x007F3AD0 PC1.0 0x007F39E0 XB1.0 ?.
	virtual void commitPotential(hkContactPointId newId);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901C20 XB1.2.1 ? PC1.2 0x00759DD0 PC1.1 0x007F3AF0 PC1.0 0x007F3A00 XB1.0 ?.
	virtual void createZombie(hkContactPointId idTobecomeZombie);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x00948CA0 XB1.2.1 ? PC1.2 F0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
	virtual void updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901B80 XB1.2.1 ? PC1.2 0x00759D30 PC1.1 0x007F3A50 PC1.0 0x007F3960 XB1.0 ?.
	virtual void invalidateTim(hkCollisionInput& input);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901BB0 XB1.2.1 ? PC1.2 0x00759D60 PC1.1 0x007F3A80 PC1.0 0x007F3990 XB1.0 ?.
	virtual void warpTime(float oldTime, float newTime, hkCollisionInput& input);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x009023F0 XB1.2.1 0x82821160 PC1.2 0x0075A5D0 PC1.1 0x007F4320 PC1.0 0x007F41E0 XB1.0 ?.
	static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00902160 XB1.2.1 0x82820DF8 PC1.2 0x0075A340 PC1.1 0x007F4090 PC1.0 0x007F3F50 XB1.0 ?.
	static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00902590 XB1.2.1 0x828213B0 PC1.2 0x0075A770 PC1.1 0x007F44C0 PC1.0 0x007F4380 XB1.0 ?.
	static void HK_CALL staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00901FF0 XB1.2.1 0x82820C48 PC1.2 0x0075A1A0 PC1.1 0x007F3F20 PC1.0 0x007F3DE0 XB1.0 ?.
	hkConvexListAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);

protected:
	// Stream mode reuses the manifold storage: an inplace agent track (+0x30) followed by the stream-mode time distance
	// (+0x40). Name src: TDU PDB.
	// Type location src: inferred.
	struct StreamData
	{
		hkInplaceArray<hkAgent1nSector*, 1> m_agentTrack;  // Name src: FNV PDB
		hkReal m_inStreamModeTimDist;  // Name src: FNV PDB
	};
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE StreamData& getStream() { return *reinterpret_cast<StreamData*>(&m_manifold); }
public:

	hkCollisionDispatcher* m_dispatcher;  // +0x80. Name src: inferred
	hkBool m_inGskMode;  // +0x84. Name src: inferred
	hkBool m_processFunctionCalled;  // +0x85. Name src: inferred
	hkInt16 m_inStreamModeCounter;  // +0x86. Name src: inferred
};


#endif
