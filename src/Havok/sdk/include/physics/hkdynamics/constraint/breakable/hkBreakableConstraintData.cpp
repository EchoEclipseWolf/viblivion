// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/breakable/hkbreakableconstraintdata.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>
#include <hkdynamics/constraint/breakable/hkBreakableConstraintData.h>
#include <hkdynamics/constraint/breakable/hkBreakableListener.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/constraint/hkConstraintOwner.h>
#include <hkdynamics/world/hkWorld.h>
#include <math.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E87A0 XB1.2.1 ? PC1.2 0x00740980 PC1.1 0x008024D0 PC1.0 0x00802360 XB1.0 ?.
int hkBreakableConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_BREAKABLE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910560 XB1.2.1 0x82834780 PC1.2 0x007687F0 PC1.1 0x008024B0 PC1.0 0x00802340 XB1.0 ?.
void hkBreakableConstraintData::getRuntimeInfo(
    hkBool,
    hkConstraintData::RuntimeInfo& infoOut) const
{
    m_constraintData->getRuntimeInfo(true, infoOut);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009105C0 XB1.2.1 ? PC1.2 0x00768850 PC1.1 0x00802500 PC1.0 0x00802390 XB1.0 ?.
hkBreakableConstraintData::~hkBreakableConstraintData()
{
    m_constraintData->removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009105F0 XB1.2.1 0x82834858 PC1.2 0x00768880 PC1.1 0x00802530 PC1.0 0x008023C0 XB1.0 ?.
// Breaks the constraint once
// the summed squared solver impulses exceed the limit, then either forwards to the wrapped data or emits an empty constraint.
void hkBreakableConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	hkSolverResults* results = static_cast<hkSolverResults*>(in.m_constraintRuntime);
	int numSolverResults;
	{
		hkConstraintData::RuntimeInfo info;
		m_constraintData->getRuntimeInfo(true, info);
		numSolverResults = info.m_numSolverResults;
	}
	if (!m_isBroken)
	{
		hkReal sumImpulseSquared = 0.0f;
		for (int i = 0; i < numSolverResults; i++)
		{
			const hkReal impulse = results[i].m_impulseApplied;
			sumImpulseSquared += impulse * impulse;
		}
		const hkReal limit = m_solverResultLimit;
		if (sumImpulseSquared > limit * limit)
		{
			m_isBroken = true;
			if (m_listener)
			{
				hkBreakableConstraintEvent event;
				event.m_constraintInstance = static_cast<hkConstraintInstance*>(in.m_constraintInstance);
				event.m_forceMagnitude = (hkReal)sqrt(sumImpulseSquared);
				event.m_removed = m_removeWhenBroken;
				m_listener->constraintBrokenCallback(event);
			}
		}
	}
	if (!m_isBroken)
	{
		m_constraintData->buildJacobian(in, out);
	}
	else
	{
		hkBeginConstraints(in, out, HK_NULL, 8);
		if (m_removeWhenBroken)
		{
			hkConstraintInstance* instance = static_cast<hkConstraintInstance*>(in.m_constraintInstance);
			instance->getOwner()->removeConstraint(instance);
			m_isBroken = m_breakNonRemovedInstances;
		}
	}
	for (int j = 0; j < numSolverResults; j++)
	{
		results[j].m_impulseApplied = 0.0f;
	}
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00910580 XB1.2.1 ? PC1.2 F0x00768810 PC1.1 0x00802430 PC1.0 0x008022B0 XB1.0 ?.
hkBool hkBreakableConstraintData::isValid() const
{
    return m_constraintData->isValid();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00910550 XB1.2.1 ? PC1.2 F0x007687E0 PC1.1 F0x008024A0 PC1.0 F0x00802330 XB1.0 ?.
void hkBreakableConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    m_constraintData->getConstraintInfo(info);
}
