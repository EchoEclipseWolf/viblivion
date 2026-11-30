// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/symmetric/hkSymmetricAgent.h).
// Derives from an agent T for shape pair (A,B) and serves the swapped pair (B,A): every query swaps the bodies and
// wraps the collector (or flips the result of processCollision). Name src: TDU PDB hkSymmetricAgentLinearCast.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_SYMMETRIC_HKSYMMETRICAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_SYMMETRIC_HKSYMMETRICAGENT_H
#include <hkcollide/agent/symmetric/hkSymmetricAgentLinearCast.h>

// Type location src: TDU PDB.
// CLASS hkSymmetricAgent. Name src: TDU PDB
template <typename T>
class hkSymmetricAgent : public hkSymmetricAgentLinearCast<T>
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	template <typename Mgr> hkSymmetricAgent(Mgr* mgr) : hkSymmetricAgentLinearCast<T>(mgr) {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSymmetricAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr) : hkSymmetricAgentLinearCast<T>(bodyA, bodyB, input, mgr) {}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual void linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);
};

#include <hkcollide/agent/symmetric/hkSymmetricAgent.inl>

#endif
