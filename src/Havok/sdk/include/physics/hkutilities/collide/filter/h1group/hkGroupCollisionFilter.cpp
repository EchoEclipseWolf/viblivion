// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkGroupCollisionFilter.obj).

#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkutilities/collide/filter/h1group/hkGroupCollisionFilter.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927680 XB1.2.1 ? PC1.2 0x0077F9C0 PC1.1 0x00814230 PC1.0 0x00814190 XB1.0 ?.
hkBool hkGroupCollisionFilter::isCollisionEnabled(unsigned int groupA, unsigned int groupB) const
{
	if ((groupA == 0) || (groupB == 0))
	{
		return m_noGroupCollisionEnabled;
	}

	unsigned int supersetA = 0;
	if (groupA & 0x000000ff)
	{
		supersetA |= (groupA & 0x00000001) ? m_collisionGroups[0] : 0;
		supersetA |= (groupA & 0x00000002) ? m_collisionGroups[1] : 0;
		supersetA |= (groupA & 0x00000004) ? m_collisionGroups[2] : 0;
		supersetA |= (groupA & 0x00000008) ? m_collisionGroups[3] : 0;
		supersetA |= (groupA & 0x00000010) ? m_collisionGroups[4] : 0;
		supersetA |= (groupA & 0x00000020) ? m_collisionGroups[5] : 0;
		supersetA |= (groupA & 0x00000040) ? m_collisionGroups[6] : 0;
		supersetA |= (groupA & 0x00000080) ? m_collisionGroups[7] : 0;
	}
	if (groupA & 0x0000ff00)
	{
		supersetA |= (groupA & 0x00000100) ? m_collisionGroups[8] : 0;
		supersetA |= (groupA & 0x00000200) ? m_collisionGroups[9] : 0;
		supersetA |= (groupA & 0x00000400) ? m_collisionGroups[10] : 0;
		supersetA |= (groupA & 0x00000800) ? m_collisionGroups[11] : 0;
		supersetA |= (groupA & 0x00001000) ? m_collisionGroups[12] : 0;
		supersetA |= (groupA & 0x00002000) ? m_collisionGroups[13] : 0;
		supersetA |= (groupA & 0x00004000) ? m_collisionGroups[14] : 0;
		supersetA |= (groupA & 0x00008000) ? m_collisionGroups[15] : 0;
	}
	if (groupA & 0x00ff0000)
	{
		supersetA |= (groupA & 0x00010000) ? m_collisionGroups[16] : 0;
		supersetA |= (groupA & 0x00020000) ? m_collisionGroups[17] : 0;
		supersetA |= (groupA & 0x00040000) ? m_collisionGroups[18] : 0;
		supersetA |= (groupA & 0x00080000) ? m_collisionGroups[19] : 0;
		supersetA |= (groupA & 0x00100000) ? m_collisionGroups[20] : 0;
		supersetA |= (groupA & 0x00200000) ? m_collisionGroups[21] : 0;
		supersetA |= (groupA & 0x00400000) ? m_collisionGroups[22] : 0;
		supersetA |= (groupA & 0x00800000) ? m_collisionGroups[23] : 0;
	}
	if (groupA & 0xff000000)
	{
		supersetA |= (groupA & 0x01000000) ? m_collisionGroups[24] : 0;
		supersetA |= (groupA & 0x02000000) ? m_collisionGroups[25] : 0;
		supersetA |= (groupA & 0x04000000) ? m_collisionGroups[26] : 0;
		supersetA |= (groupA & 0x08000000) ? m_collisionGroups[27] : 0;
		supersetA |= (groupA & 0x10000000) ? m_collisionGroups[28] : 0;
		supersetA |= (groupA & 0x20000000) ? m_collisionGroups[29] : 0;
		supersetA |= (groupA & 0x40000000) ? m_collisionGroups[30] : 0;
		supersetA |= (groupA & 0x80000000) ? m_collisionGroups[31] : 0;
	}
	return (supersetA & groupB) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009278F0 XB1.2.1 ? PC1.2 0x0077FC30 PC1.1 0x008144A0 PC1.0 0x00814400 XB1.0 ?.
hkBool hkGroupCollisionFilter::isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const
{
	return isCollisionEnabled(a.getCollisionFilterInfo(), b.getCollisionFilterInfo());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927920 XB1.2.1 ? PC1.2 0x0077FC60 PC1.1 0x008144D0 PC1.0 0x00814430 XB1.0 ?.
hkBool hkGroupCollisionFilter::isCollisionEnabled(const hkCollisionInput&, const hkCdBody& bodyA, const hkCdBody&, const hkShapeCollection& collectionB, unsigned int keyB) const
{
	unsigned int infoB = collectionB.getCollisionFilterInfo(keyB);
	return isCollisionEnabled(bodyA.getRootCollidable()->getCollisionFilterInfo(), infoB);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927970 XB1.2.1 ? PC1.2 0x0077FCB0 PC1.1 0x00814520 PC1.0 0x00814480 XB1.0 ?.
hkBool hkGroupCollisionFilter::isCollisionEnabled(const hkShapeRayCastInput& input, const hkShapeCollection& collection, unsigned int key) const
{
	unsigned int infoB = collection.getCollisionFilterInfo(key);
	return isCollisionEnabled(input.m_filterInfo, infoB);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009279A0 XB1.2.1 ? PC1.2 0x0077FCE0 PC1.1 0x00814550 PC1.0 0x008144B0 XB1.0 ?.
hkBool hkGroupCollisionFilter::isCollisionEnabled(const hkWorldRayCastInput& input, const hkCollidable& collidable) const
{
	return isCollisionEnabled(input.m_filterInfo, collidable.getCollisionFilterInfo());
}
