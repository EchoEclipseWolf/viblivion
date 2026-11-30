// File src: inferred.
// hkProcessCollisionOutputBackup, the snapshot of a process output the convex-list agent rolls back to when it
// switches mode.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_DEPRECATED_CONVEXLIST_HKCONVEXLISTUTILS_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_DEPRECATED_CONVEXLIST_HKCONVEXLISTUTILS_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>

// Type location src: inferred.
struct hkProcessCollisionOutputBackup
{
	// FUNCTION PC1.2.1 0x00901C90 XB1.2.1 0x828208B8 PC1.2 0x00759E40 PC1.1 0x007F3B60 PC1.0 0x007F3A70 XB1.0 ?.
	hkProcessCollisionOutputBackup(const hkProcessCollisionOutput& output);

	// Name & args src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void rollbackOutput(hkProcessCollisionOutput& output)
	{
		output.m_firstFreeContactPoint = m_firstPoint;
		output.m_toi = m_toi;
		output.m_toiContactPoint = m_toiContactPoint;
		output.m_toiSeperatingVelocity = m_toiSeperatingVelocity;
		if (output.m_potentialContacts)
		{
			*output.m_potentialContacts = m_weldingInformation;
		}
	}

	hkProcessCdPoint* m_firstPoint;  // +0x0. Name src: inferred
	hkProcessCollisionOutput::PotentialInfo m_weldingInformation;  // +0x4. Name src: inferred
	hkContactPoint m_toiContactPoint;  // +0x1010. Name src: inferred
	hkReal m_toi;  // +0x1030. Name src: inferred
	hkReal m_toiSeperatingVelocity;  // +0x1034. Name src: inferred
};


#endif
