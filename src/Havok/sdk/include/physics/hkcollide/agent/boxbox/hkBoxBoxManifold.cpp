// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBoxBoxManifold.obj).

#include <hkinternal/collide/boxbox/hkBoxBoxCollisionDetection.h>
#include <hkcollide/agent/boxbox/hkBoxBoxManifold.h>
#include <math.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00936420 XB1.2.1 0x8285F690 PC1.2 0x0078E740 PC1.1 0x00829350 PC1.0 0x008292D0 XB1.0 ?.
hkBoxBoxManifold::hkBoxBoxManifold()
{
	hkFeatureContactPoint* point = m_contactPoints;
	point++->m_contactPointId = 0;
	point++->m_contactPointId = 0;
	point++->m_contactPointId = 0;
	point++->m_contactPointId = 0;
	point++->m_contactPointId = 0;
	point++->m_contactPointId = 0;
	point++->m_contactPointId = 0;
	point++->m_contactPointId = 0;
	m_numPoints = 0;
	m_faceVertexFeatureCount = 0;
	m_isComplete = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009363C0 XB1.2.1 ? PC1.2 0x0078E6E0 PC1.1 0x008292F0 PC1.0 0x00829270 XB1.0 ?.
void hkBoxBoxManifold::removePoint(int index)
{
	m_isComplete = false;
	m_contactPoints[index] = m_contactPoints[m_numPoints - 1];
	m_numPoints--;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009363E0 XB1.2.1 ? PC1.2 0x0078E700 PC1.1 0x00829310 PC1.0 0x00829290 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00936460 XB1.2.1 ? PC1.2 0x0078E780 PC1.1 0x00829390 PC1.0 0x00829310 XB1.0 ?.
int hkBoxBoxManifold::addPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, hkFeatureContactPoint& fcp)
{
	const hkUchar numPoints = m_numPoints;
	if (numPoints > 8)
	{
		return -1;
	}
	if (!findInManifold(fcp))
	{
		const int i = numPoints;
		if (i < 8)
		{
			m_contactPoints[i] = fcp;
			m_numPoints++;
			return i;
		}
	}
	return -1;
}
