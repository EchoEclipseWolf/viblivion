// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPhantomBroadPhaseListener.obj).

#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseDispatcher.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkdynamics/Phantom/hkPhantomBroadPhaseListener.h>

// ?addCollisionPair@hkPhantomBroadPhaseListener@@UAEXAAVhkTypedBroadPhaseHandlePair@@@Z
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D94E0 XB1.2.1 0x827F0430 PC1.2 0x00731720 PC1.1 0x007C29B0 PC1.0 0x007C2930 XB1.0 ?.
void hkPhantomBroadPhaseListener::addCollisionPair(hkTypedBroadPhaseHandlePair& pair)
{
	hkTypedBroadPhaseHandle* handleA = static_cast<hkTypedBroadPhaseHandle*>(pair.m_a);
	if (handleA->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
	{
		hkCollidable* collidableA = static_cast<hkCollidable*>(handleA->getOwner());
		hkCollidable* other = static_cast<hkCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pair.m_b)->getOwner());
		hkPhantom* phantom = static_cast<hkPhantom*>(collidableA->getOwner());
		phantom->addOverlappingCollidable(other);
	}
	hkTypedBroadPhaseHandle* handleB = static_cast<hkTypedBroadPhaseHandle*>(pair.m_b);
	if (handleB->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
	{
		hkCollidable* collidableB = static_cast<hkCollidable*>(handleB->getOwner());
		hkCollidable* other = static_cast<hkCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pair.m_a)->getOwner());
		hkPhantom* phantom = static_cast<hkPhantom*>(collidableB->getOwner());
		phantom->addOverlappingCollidable(other);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D9540 XB1.2.1 0x827F04E0 PC1.2 0x00731780 PC1.1 0x007C2A10 PC1.0 0x007C2990 XB1.0 ?.
void hkPhantomBroadPhaseListener::removeCollisionPair(hkTypedBroadPhaseHandlePair& pair)
{
	hkTypedBroadPhaseHandle* handleA = static_cast<hkTypedBroadPhaseHandle*>(pair.m_a);
	if (handleA->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
	{
		hkCollidable* collidableA = static_cast<hkCollidable*>(handleA->getOwner());
		hkCollidable* other = static_cast<hkCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pair.m_b)->getOwner());
		hkPhantom* phantom = static_cast<hkPhantom*>(collidableA->getOwner());
		phantom->removeOverlappingCollidable(other);
	}
	hkTypedBroadPhaseHandle* handleB = static_cast<hkTypedBroadPhaseHandle*>(pair.m_b);
	if (handleB->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
	{
		hkCollidable* collidableB = static_cast<hkCollidable*>(handleB->getOwner());
		hkCollidable* other = static_cast<hkCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pair.m_a)->getOwner());
		hkPhantom* phantom = static_cast<hkPhantom*>(collidableB->getOwner());
		phantom->removeOverlappingCollidable(other);
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPhantomBroadPhaseListener::hkPhantomBroadPhaseListener()
{
}

// FUNCTION PC1.2.1 0x008D8420 XB1.2.1 ? PC1.2 0x00738C10 PC1.1 0x0074C660 PC1.0 0x007C8D60 XB1.0 ?.
