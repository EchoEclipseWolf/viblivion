// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkGskBaseAgent.obj).
// Size 0x30.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_GJK_HKGSKBASEAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_GJK_HKGSKBASEAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h>
#include <hkinternal/collide/gjk/hkGskCache.h>
class hkContactMgr;
class hkCdBody;
class hkGsk;
struct hkCollisionInput;
// Type location src: TDU PDB.
class hkGskBaseAgent : public hkIterativeLinearCastAgent
{
	public:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0093F0E0 XB1.2.1 0x82868D38 PC1.2 0x00797410 PC1.1 0x00832010 PC1.0 0x00831F90 XB1.0 ?.
		hkGskBaseAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* mgr);
		// Name src: EXE.
		// FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
		virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
		virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
		static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
		virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
		static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 F0x008DB500 XB1.2.1 ? PC1.2 F0x007973A0 PC1.1 F0x007C5100 PC1.0 F0x007C5070 XB1.0 ?.
		virtual void cleanup();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0093F080 XB1.2.1 ? PC1.2 0x007973B0 PC1.1 0x00831FB0 PC1.0 0x00831F30 XB1.0 ?.
		virtual void invalidateTim(hkCollisionInput& input);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0093F0A0 XB1.2.1 ? PC1.2 0x007973D0 PC1.1 0x00831FD0 PC1.0 0x00831F50 XB1.0 ?.
		virtual void warpTime(float oldTime, float newTime, hkCollisionInput& input);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		virtual HK_FORCE_INLINE ~hkGskBaseAgent() {}
	protected:
		static void HK_CALL calcSeparatingNormal(const hkCdBody& bodyA, const hkCdBody& bodyB, hkReal earlyOutTolerance, hkGsk& gsk, hkVector4& separatingNormalOut);
	public:
	protected:
		hkGskCache m_cache;  // Name src: inferred
		float m_timeOfSeparatingNormal;  // Name src: inferred
		float m_allowedPenetration;  // Name src: inferred
		hkVector4 m_separatingNormal;  // Name src: inferred
};
#endif
