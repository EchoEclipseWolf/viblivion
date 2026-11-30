// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/symmetric/hkSymmetricAgentLinearCast.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_SYMMETRIC_HKSYMMETRICAGENTLINEARCAST_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_SYMMETRIC_HKSYMMETRICAGENTLINEARCAST_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>


// Type location src: inferred.
class hkSymmetricAgentFlipBodyCollector : public hkCdBodyPairCollector
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSymmetricAgentFlipBodyCollector(hkCdBodyPairCollector& collector) : m_collector(collector) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008F6630 XB1.2.1 ? PC1.2 F0x0074E830 PC1.1 F0x007F3E00 PC1.0 F0x0052BA70 XB1.0 ?.
    virtual void addCdBodyPair(const hkCdBody& bodyA, const hkCdBody& bodyB);
    hkCdBodyPairCollector& m_collector;  // Name src: OR PDB
};

// Type location src: inferred.
class hkSymmetricAgentFlipCollector : public hkCdPointCollector
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSymmetricAgentFlipCollector(hkCdPointCollector& collector) : m_collector(collector) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008F6600 XB1.2.1 ? PC1.2 F0x0074E800 PC1.1 F0x007F3E30 PC1.0 F0x00526D50 XB1.0 ?.
    virtual void addCdPoint(const hkCdPoint& point);
    hkCdPointCollector& m_collector;  // Name src: OR PDB
};

// Type location src: inferred.
class hkSymmetricAgentFlipCastCollector : public hkCdPointCollector
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSymmetricAgentFlipCastCollector(const hkVector4& path, hkCdPointCollector& collector)
        : m_path(path), m_collector(collector)
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008F6600 XB1.2.1 ? PC1.2 F0x0074E800 PC1.1 F0x007F3E30 PC1.0 F0x00526D50 XB1.0 ?.
    virtual void addCdPoint(const hkCdPoint& point);
    hkVector4 m_path;  // Name src: OR PDB
    hkCdPointCollector& m_collector;  // Name and type src: OR PDB.
};

// hkSymmetricAgentLinearCast<T> holds every swapped query except the virtual linearCast; hkSymmetricAgent<T> adds the
// virtual linearCast. Name src: TDU PDB.
// Type location src: OR PDB.
template <typename T>
class hkSymmetricAgentLinearCast : public T
{
public:
	/* member template: only agents whose constructor takes just the contact manager (BvTree, Mopp) instantiate it */
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	template <typename Mgr> hkSymmetricAgentLinearCast(Mgr* mgr) : T(mgr) {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSymmetricAgentLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr) : T(bodyB, bodyA, input, mgr) {}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x00948CA0 XB1.2.1 ? PC1.2 F0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
	virtual void updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static void HK_CALL staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector);
};

#include <hkcollide/agent/symmetric/hkSymmetricAgentLinearCast.inl>

#endif
