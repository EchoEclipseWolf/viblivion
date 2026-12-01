// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWorldConstraintUtil.obj).

#include <string.h>
#include <hkbase/string/hkString.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/constraint/hkConstraintOwner.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/util/hkWorldConstraintUtil.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091ED30 XB1.2.1 0x82845EA8 PC1.2 0x00777030 PC1.1 0x00810A40 PC1.0 0x00810970 XB1.0 ?.
void HK_CALL hkWorldConstraintUtil::removeConstraint(hkConstraintInstance* constraint)
{
	hkConstraintInternal* internal = constraint->getInternal();
	static_cast<hkSimulationIsland*>(constraint->getOwner())->m_splitCheckRequested = true;

	hkConstraintInfo info;
	internal->m_data->getConstraintInfo(info); HK_CONSTRAINT_INFO_ADD_PTR64_SLACK(info);
	constraint->getOwner()->subConstraintInfo(constraint, info);
	constraint->setOwner(0);

	unsigned short slaveIndex = internal->m_slaveIndex;
	hkEntity* slaveEntity = internal->m_entities[1 - internal->m_whoIsMaster];
	hkArray<hkConstraintInstance*>& slaves = slaveEntity->m_constraintsSlave;
	hkConstraintInstance* lastConstraint = slaves.m_data[slaves.m_size - 1];
	slaves.m_data[slaveIndex] = lastConstraint;
	--slaves.m_size;
	lastConstraint->getInternal()->m_slaveIndex = slaveIndex;

	hkEntity* masterEntity = internal->m_entities[internal->m_whoIsMaster];
	int runtimeOffset = 0;
	if (internal->m_runtime)
	{
		runtimeOffset = -internal->m_runtimeSize;
		hkArray<unsigned char>& runtimeArray = masterEntity->m_constraintRuntime;
		unsigned char* begin = static_cast<unsigned char*>(internal->m_runtime);
		unsigned char* end = begin + internal->m_runtimeSize;
		int restLength = runtimeArray.m_size - (end - runtimeArray.m_data);
		memmove(begin, end, restLength);
		runtimeArray.m_size -= internal->m_runtimeSize;
		internal->m_runtime = 0;
	}

	constraint->m_internal = 0;
	hkConstraintInternal* back = masterEntity->m_constraintsMaster.m_data + masterEntity->m_constraintsMaster.m_size - 1;
	for (hkConstraintInternal* it = internal; it < back; ++it)
	{
		*it = it[1];
		it->m_constraint->m_internal = it;
		it->m_runtime = it->m_runtime ? static_cast<char*>(it->m_runtime) + runtimeOffset : 0;
	}
	--masterEntity->m_constraintsMaster.m_size;
	constraint->removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkConstraintInternal::hkConstraintInternal() {}

// Name src: TDU PDB; body from Havok 5.1 donor hkpWorldConstraintUtil::addConstraint (3.x: no atoms/modifiers).
// FUNCTION PC1.2.1 0x0091EF50 XB1.2.1 0x82846180 PC1.2 0x00777250 PC1.1 0x00810C60 PC1.0 0x00810B90 XB1.0 ?.
void HK_CALL hkWorldConstraintUtil::addConstraint(hkWorld* world, hkConstraintInstance* constraint)
{
	constraint->addReference();

	hkConstraintInternal internalBuffer;
	internalBuffer.m_constraint = constraint;
	internalBuffer.m_entities[0] = constraint->m_entities[0];
	internalBuffer.m_entities[1] = constraint->m_entities[1];
	internalBuffer.m_data = constraint->m_data;
	internalBuffer.m_priority = constraint->m_priority;

	hkConstraintInternal* intern = &internalBuffer;
	if (!intern->m_entities[0]->isFixed() && !intern->m_entities[1]->isFixed() &&
		intern->m_entities[0]->m_simulationIsland != intern->m_entities[1]->m_simulationIsland)
	{
		hkWorldOperationUtil::mergeIslands(intern->m_entities[0]->m_world, intern->m_entities[0], intern->m_entities[1]);
	}

	if (intern->m_entities[0]->m_fixed.m_bool == (bool)intern->m_entities[1]->isFixed())
	{
		int numMasters0 = intern->m_entities[0]->m_constraintsMaster.getSize();
		int numMasters1 = intern->m_entities[1]->m_constraintsMaster.getSize();
		if (numMasters0 + numMasters1 < 8)
		{
			intern->m_whoIsMaster = numMasters0 >= numMasters1;
		}
		else
		{
			intern->m_whoIsMaster = numMasters0 <= numMasters1;
		}
	}
	else
	{
		intern->m_whoIsMaster = intern->m_entities[0]->isFixed();
	}
	hkEntity* masterEntity = intern->m_entities[intern->m_whoIsMaster];

	constraint->m_owner = masterEntity->m_simulationIsland;
	{
		hkConstraintInfo info;
		intern->m_data->getConstraintInfo(info); HK_CONSTRAINT_INFO_ADD_PTR64_SLACK(info);
		constraint->m_owner->addConstraintInfo(constraint, info);
	}

	int insertPos;
	{
		hkArray<hkConstraintInternal>& masters = masterEntity->m_constraintsMaster;
		int lim = masters.getSize();
		for (insertPos = 0; insertPos < lim; insertPos++)
		{
			if (masters[insertPos].m_priority > intern->m_priority)
			{
				break;
			}
		}

		int firstIndexToRelink = (masters.getSize() < masters.getCapacity()) ? insertPos : 0;

		masters.insertAt(insertPos, hkArray<hkConstraintInternal>(intern, 1, 1));

		for (int m = firstIndexToRelink; m < masters.getSize(); m++)
		{
			hkConstraintInternal* ci = &masters[m];
			ci->m_constraint->m_internal = ci;
		}

		intern = constraint->m_internal;
	}

	{
		hkArray<hkConstraintInternal>& masters = masterEntity->m_constraintsMaster;
		hkConstraintData::RuntimeInfo rInfo;
		intern->m_data->getRuntimeInfo(constraint->m_wantRuntime, rInfo);
		intern->m_runtimeSize = (unsigned short)rInfo.m_sizeOfExternalRuntime;

		if (rInfo.m_sizeOfExternalRuntime)
		{
			hkArray<unsigned char>& rt = masterEntity->m_constraintRuntime;
			unsigned char* oldStart = rt.begin();
			int oldSize = rt.getSize();
			rt.reserveExactly(oldSize + rInfo.m_sizeOfExternalRuntime);
			rt.m_size = oldSize + rInfo.m_sizeOfExternalRuntime;
			unsigned char* newStart = rt.begin();
			unsigned char* insertPoint = newStart;
			hkLong offset = hkLong(newStart - oldStart);   // port: was int; buffers can be >2 GB apart on x64

			int p;
			for (p = 0; p < insertPos; p++)
			{
				hkConstraintInternal* ci = &masters[p];
				if (ci->m_runtime)
				{
					ci->m_runtime = static_cast<char*>(ci->m_runtime) + offset;
					insertPoint = static_cast<unsigned char*>(ci->m_runtime) + ci->m_runtimeSize;
				}
			}
			{
				unsigned char* restEnd = rt.end() - intern->m_runtimeSize;
				int restSize = int(restEnd - insertPoint);
				hkString::memMove(insertPoint + intern->m_runtimeSize, insertPoint, restSize);
				intern->m_runtime = insertPoint;
				p++;
			}

			offset += intern->m_runtimeSize;
			for (; p < masters.getSize(); p++)
			{
				hkConstraintInternal* ci = &masters[p];
				ci->m_runtime = (ci->m_runtime) ? static_cast<char*>(ci->m_runtime) + offset : HK_NULL;
			}
		}
		else
		{
			intern->m_runtime = HK_NULL;
		}
		intern->m_data->addInstance(constraint, intern->m_runtime, intern->m_runtimeSize);
	}

	hkEntity* slaveEntity = intern->m_entities[1 - intern->m_whoIsMaster];
	intern->m_slaveIndex = (unsigned short)slaveEntity->m_constraintsSlave.getSize();
	slaveEntity->m_constraintsSlave.pushBack(constraint);
}
