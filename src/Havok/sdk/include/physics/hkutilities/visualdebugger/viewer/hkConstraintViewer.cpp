// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConstraintViewer.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkdynamics/constraint/breakable/hkBreakableConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/constraint/malleable/hkMalleableConstraintData.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkBallSocketDrawer.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkHingeDrawer.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkLimitedHingeDrawer.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkPointToPathDrawer.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkPointToPlaneDrawer.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkPrismaticDrawer.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkRagdollDrawer.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkStiffSpringDrawer.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkWheelDrawer.h>
#include <hkutilities/visualdebugger/viewer/hkConstraintViewer.h>
#include <hkvisualize/hkProcessFactory.h>

// GLOBAL PC1.2.1 0x00BA845C XB1.2.1 0x82AEC904 PC1.2 0x00B9CE5C PC1.1 0x00B674DC PC1.0 0x00B4D85C XB1.0 ?. Name src: OR PDB
int hkConstraintViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E470 XB1.2.1 0x82845350 PC1.2 0x007767A0 PC1.1 0x008101B0 PC1.0 0x00810080 XB1.0 ?.
int hkConstraintViewer::getProcessTag()
{
	return m_tag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E540 XB1.2.1 0x82845460 PC1.2 0x00776870 PC1.1 0x00810280 PC1.0 0x00810150 XB1.0 ?.
void hkConstraintViewer::postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
	HK_TIMER_BEGIN("TtConstraintViewer", HK_NULL);

	const hkArray<hkSimulationIsland*>& activeIslands = world->getActiveSimulationIslands();
	for (int i = 0; i < activeIslands.getSize(); i++)
	{
		for (int j = 0; j < activeIslands[i]->m_entities.getSize(); j++)
		{
			hkEntity* entity = activeIslands[i]->m_entities[j];
			for (int k = 0; k < entity->m_constraintsMaster.getSize(); k++)
			{
				draw(entity->m_constraintsMaster[k].m_constraint, m_displayHandler);
			}
		}
	}
	const hkArray<hkSimulationIsland*>& inactiveIslands = world->getInactiveSimulationIslands();
	for (int i = 0; i < inactiveIslands.getSize(); i++)
	{
		for (int j = 0; j < inactiveIslands[i]->m_entities.getSize(); j++)
		{
			hkEntity* entity = inactiveIslands[i]->m_entities[j];
			for (int k = 0; k < entity->m_constraintsMaster.getSize(); k++)
			{
				draw(entity->m_constraintsMaster[k].m_constraint, m_displayHandler);
			}
		}
	}

	HK_TIMER_END();
}

// FUNCTION PC1.2.1 0x0091E3F0 XB1.2.1 0x82845290 PC1.2 0x00776720 PC1.1 0x00810130 PC1.0 0x00810000 XB1.0 ?.
hkConstraintViewer::hkConstraintViewer(const hkArray<hkProcessContext*>& contexts)
	: hkWorldViewerBase(contexts)
{
	if (m_context)
	{
		for (int i = 0; i < m_context->m_worlds.getSize(); i++)
		{
			m_context->m_worlds[i]->addWorldPostSimulationListener(this);
		}
	}
}

// FUNCTION PC1.2.1 0x0091E4A0 XB1.2.1 0x82845370 PC1.2 0x007767D0 PC1.1 0x008101E0 PC1.0 0x008100B0 XB1.0 ?.
hkConstraintViewer::~hkConstraintViewer()
{
	if (m_context)
	{
		for (int i = 0; i < m_context->m_worlds.getSize(); i++)
		{
			m_context->m_worlds[i]->removeWorldPostSimulationListener(this);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E780 XB1.2.1 ? PC1.2 0x007714E0 PC1.1 0x0080FD90 PC1.0 0x00810390 XB1.0 ?.
void hkConstraintViewer::worldAddedCallback(hkWorld* world)
{
	world->addWorldPostSimulationListener(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009191A0 XB1.2.1 ? PC1.2 0x00771510 PC1.1 0x0080FDC0 PC1.0 0x008103C0 XB1.0 ?.
void hkConstraintViewer::worldRemovedCallback(hkWorld* world)
{
	world->removeWorldPostSimulationListener(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E730 XB1.2.1 0x82845710 PC1.2 0x00776A60 PC1.1 0x00810470 PC1.0 0x00810340 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091E700 XB1.2.1 0x828456A8 PC1.2 0x00776A30 PC1.1 0x00810440 PC1.0 0x00810310 XB1.0 ?.
hkProcess* HK_CALL hkConstraintViewer::create(const hkArray<hkProcessContext*>& contexts)
{
	return new hkConstraintViewer(contexts);
}

// FUNCTION PC1.2.1 0x0091E480 XB1.2.1 0x82845360 PC1.2 0x007767B0 PC1.1 0x008101C0 PC1.0 0x00810090 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091E490 XB1.2.1 0x82845368 PC1.2 0x007767C0 PC1.1 0x008101D0 PC1.0 0x008100A0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E760 XB1.2.1 0x82845778 PC1.2 0x00776A90 PC1.1 0x008104A0 PC1.0 0x00810370 XB1.0 ?.
void HK_CALL hkConstraintViewer::registerViewer()
{
	m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E120 XB1.2.1 0x82844FA8 PC1.2 0x00776450 PC1.1 0x0080FE60 PC1.0 0x0080FD30 XB1.0 ?.
void hkConstraintViewer::draw(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler)
{
	HK_TIMER_BEGIN("draw", this);

	int type = constraint->getData()->getType();

	switch (type)
	{
		case 0:
		{
			hkBallSocketDrawer ballSocketDrawer;
			ballSocketDrawer.drawConstraint(constraint, displayHandler, m_tag);
		}
		break;
		case 1:
		{
			hkHingeDrawer hingeDrawer;
			hingeDrawer.drawConstraint(constraint, displayHandler, m_tag);
		}
		break;
		case 2:
		case 4:
		{
			hkLimitedHingeDrawer limitedHingeDrawer;
			limitedHingeDrawer.drawConstraint(constraint, displayHandler, m_tag);
		}
		break;
		case 6:
		{
			hkPrismaticDrawer prismaticDrawer;
			prismaticDrawer.drawConstraint(constraint, displayHandler, m_tag);
		}
		break;
		case 8:
		{
			hkStiffSpringDrawer stiffSpringDrawer;
			stiffSpringDrawer.drawConstraint(constraint, displayHandler, m_tag);
		}
		break;
		case 9:
		{
			hkWheelDrawer wheelDrawer;
			wheelDrawer.drawConstraint(constraint, displayHandler, m_tag);
		}
		break;
		case 3:
		{
			hkPointToPathDrawer pToPDrawer;
			pToPDrawer.drawConstraint(constraint, displayHandler, m_tag);
		}
		break;
		case 14:
		{
			hkPointToPlaneDrawer pToPlaneDrawer;
			pToPlaneDrawer.drawConstraint(constraint, displayHandler, m_tag);
		}
		break;
		case 5:
		case 7:
		{
			hkRagdollDrawer ragdollDrawer;
			ragdollDrawer.drawConstraint(constraint, displayHandler, m_tag);
		}
		break;
		case 12:
		{
			hkBreakableConstraintData* breakableConstraint = static_cast<hkBreakableConstraintData*>(constraint->getData());
			hkConstraintInstance fakeConstraint(constraint->m_entities[0], constraint->m_entities[1], breakableConstraint->m_constraintData, hkConstraintInstance::PRIORITY_PSI, hkConstraintInstance::DO_ADD_REFERENCES);
			draw(&fakeConstraint, displayHandler);
		}
		break;
		case 13:
		{
			hkMalleableConstraintData* malleableConstraint = static_cast<hkMalleableConstraintData*>(constraint->getData());
			hkEntity* entityB = constraint->m_entities[1];
			hkEntity* entityA = constraint->m_entities[0];
			hkConstraintInstance fakeConstraint(entityA, entityB, malleableConstraint->getWrappedConstraintData(), hkConstraintInstance::PRIORITY_PSI, hkConstraintInstance::DO_ADD_REFERENCES);
			draw(&fakeConstraint, displayHandler);
		}
		break;
	}

	HK_TIMER_END();
}
