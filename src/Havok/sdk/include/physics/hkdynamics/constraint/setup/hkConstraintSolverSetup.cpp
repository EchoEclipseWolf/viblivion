// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkConstraintSolverSetup.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryOut.h>
#include <hkconstraintsolver/solve/hkSolve.h>
#include <hkconstraintsolver/solve/hkSolverInfo.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/constraint/setup/hkConstraintSolverSetup.h>
#include <hkdynamics/constraint/hkSimpleConstraintOwner.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkconstraintsolver/jacobian/hkJacobianSchema.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00923C80 XB1.2.1 0x8284AC98 PC1.2 0x0077BF70 PC1.1 0x0081C570 PC1.0 0x0081C510 XB1.0 ?.
void HK_CALL hkConstraintSolverSetup::oneStepIntegrate(const hkStepInfo& stepInfo, hkEntity** entities, int numEntities, hkVelocityAccumulator* accumulatorsBegin)
{
    hkEntity** const end = entities + numEntities;
    while (entities < end)
    {
        hkMotion* motion = (*entities)->m_motion;
        hkRigidAccumulator* accumulator = static_cast<hkRigidAccumulator*>(hkAddByteOffset(accumulatorsBegin, motion->m_solverData));

        accumulator->m_scratch0.getQuad() = accumulator->m_linearVel.getQuad();
        accumulator->m_scratch1.getQuad() = accumulator->m_angularVel.getQuad();
        motion->applyAccumulator(stepInfo, 1.0f, accumulator);
        ++entities;
    }
}

// The 3.1 solver entry ( ).

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00923C00 XB1.2.1 0x8284ABD8 PC1.2 0x0077BEF0 PC1.1 0x0081C4F0 PC1.0 0x0081C490 XB1.0 ?.
void HK_CALL hkConstraintSolverSetup::subSolve(hkConstraintSolverResources& resources, SolverMode mode)
{
    for (hkSolverElemTemp* t = resources.m_elemTemp; t < resources.m_elemTempCurrent; t++)
    {
        t->m_impulseApplied = 0.0f;
    }
    if (mode == SOLVER_MODE_PROCESS_ALL)
    {
        resources.m_schemas[0].m_lastProcessed = resources.m_schemas[0].m_begin;
        resources.m_schemas[1].m_lastProcessed = resources.m_schemas[1].m_begin;
    }
    if (resources.m_schemas[0].m_lastProcessed != resources.m_schemas[0].m_current)
    {
        hkSolveStepJacobians(*resources.m_solverInfo, resources.m_schemas[0].m_lastProcessed, resources.m_accumulators, resources.m_elemTemp);
    }
    if (resources.m_schemas[1].m_lastProcessed != resources.m_schemas[1].m_current)
    {
        hkSolveStepJacobians(*resources.m_solverInfo, resources.m_schemas[1].m_lastProcessed, resources.m_accumulators, resources.m_elemTemp);
    }
    resources.m_schemas[0].m_lastProcessed = resources.m_schemas[0].m_current;
    resources.m_schemas[1].m_lastProcessed = resources.m_schemas[1].m_current;
}

// Name src: TDU PDB. The first call writes the fixed accumulator.
// FUNCTION PC1.2.1 0x00923CE0 XB1.2.1 0x8284AD30 PC1.2 0x0077BFD0 PC1.1 0x0081C5D0 PC1.0 0x0081C570 XB1.0 ?.
// The first call writes the fixed accumulator.
void HK_CALL hkConstraintSolverSetup::internalAddAccumulators(hkConstraintSolverResources& resources, hkEntity** entities, int numEntities)
{
    hkVelocityAccumulator* accumulator = resources.m_accumulatorsCurrent;
    hkEntity** const end = entities + numEntities;
    if (accumulator == resources.m_accumulators)
    {
        hkRigidAccumulator* fixed = static_cast<hkRigidAccumulator*>(accumulator);
        fixed->setFixed();
        accumulator = fixed + 1;
        resources.m_accumulatorsCurrent = accumulator;
    }
    while (entities < end)
    {
        hkMotion* motion = (*entities)->m_motion;
        hkVelocityAccumulator* accumulators = resources.m_accumulators;
        const int solverData = static_cast<int>(reinterpret_cast<char*>(accumulator) - reinterpret_cast<char*>(accumulators));
        const hkStepInfo* stepInfo = resources.m_stepInfo;
        if (motion->m_solverData != solverData)
        {
            motion->m_solverData = solverData;
        }
        accumulator = motion->applyForcesAndBuildAccumulator(*stepInfo, accumulator);
        resources.m_accumulatorsCurrent = accumulator;
        ++entities;
    }
    accumulator->m_type = hkVelocityAccumulator::HK_END;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00923D70 XB1.2.1 0x8284AE30 PC1.2 0x0077C060 PC1.1 0x0081C660 PC1.0 0x0081C600 XB1.0 ?.
hkBool HK_CALL hkConstraintSolverSetup::internalIsMemoryOkForNewAccumulators(hkConstraintSolverResources& resources, hkEntity** entities, int numEntities)
{
    hkEntity** it = entities;
    char* current = reinterpret_cast<char*>(resources.m_accumulatorsCurrent);
    hkEntity** end = entities + numEntities;
    if (current == reinterpret_cast<char*>(resources.m_accumulators))
    {
        current += sizeof(hkRigidAccumulator);
    }
    char* limit = reinterpret_cast<char*>(resources.m_accumulatorsEnd) - 0x10;
    for (; it < end; it++)
    {
        current += (*it)->m_motion->getAccumulatorSize();
        if (current > limit)
        {
            return false;
        }
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00923F40 XB1.2.1 0x8284B068 PC1.2 0x0077C230 PC1.1 0x0081C830 PC1.0 0x0081C7D0 XB1.0 ?.
hkBool HK_CALL hkConstraintSolverSetup::internalIsMemoryOkForNewJacobianElements(hkConstraintSolverResources& resources, hkConstraintInstance** constraints, int numConstraints)
{
    char* schemas[2];
    schemas[0] = reinterpret_cast<char*>(resources.m_schemas[0].m_current);
    schemas[1] = reinterpret_cast<char*>(resources.m_schemas[1].m_current);
    char* elemTemp = reinterpret_cast<char*>(resources.m_elemTempCurrent);
    hkConstraintInstance** end = constraints + numConstraints;
    char* jacobians = reinterpret_cast<char*>(resources.m_jacobiansCurrent);
    for (; constraints < end; constraints++)
    {
        hkConstraintInfo info;
        (*constraints)->getData()->getConstraintInfo(info); HK_CONSTRAINT_INFO_ADD_PTR64_SLACK(info);
        jacobians += info.m_sizeOfJacobians;
        elemTemp += info.m_numSolverResults * sizeof(hkSolverElemTemp);
        int list = (*constraints)->getPriority() >= hkConstraintInstance::PRIORITY_TOI_FORCED;
        schemas[list] += info.m_sizeOfSchemas;
    }
    if (jacobians > reinterpret_cast<char*>(resources.m_jacobiansEnd) || elemTemp > reinterpret_cast<char*>(resources.m_elemTempEnd) || schemas[0] + 4 > reinterpret_cast<char*>(resources.m_schemas[0].m_end) || schemas[1] + 4 > reinterpret_cast<char*>(resources.m_schemas[1].m_end))
    {
        return false;
    }
    return true;
}


// Name src: TDU PDB. Lays out accumulators, jacobians, solver temps and schemas in the free thread.
// FUNCTION PC1.2.1 0x00924000 XB1.2.1 0x8284B170 PC1.2 0x0077C2F0 PC1.1 0x0081C8F0 PC1.0 0x0081C890 XB1.0 ?.
// Lays out accumulators, jacobians, solver temps and schemas in the free thread
// stack (spilling into extra stack blocks when they do not fit), builds the accumulators and jacobians (priority >= 3 constraints
// last), solves, and integrates the entities when the solver asks for it.
void HK_CALL hkConstraintSolverSetup::solve(const hkStepInfo& stepInfo, const hkSolverInfo& solverInfo, hkConstraintQueryIn& constraintQueryIn, hkSimpleConstraintOwner& constraintOwner, hkEntity** entities, int numEntities)
{
    HK_TIMER_BEGIN_LIST("solver", "memory");
    hkThreadMemory& memory = hkThreadMemory::getInstance();
    const int elemTempSize = constraintOwner.m_sumNumSolverResults * sizeof(hkSolverElemTemp) + 8;
    char* extraBuffer = HK_NULL;
    char* jacobianOverflow = HK_NULL;

    const int bufferSize = int(memory.m_stack.m_end - memory.m_stack.m_current) - 16;
    char* buffer = static_cast<char*>(hkThreadMemory::getInstance().allocateStack(bufferSize));
    char* bufferEnd = buffer + bufferSize;

    char* accumulators = buffer;
    char* accumulatorsEnd;
    char* jacobiansLimit;
    char* elemTemp;
    char* schemas;
recalcAll:
    // Reserve the fixed accumulator and 16 bytes for the end marker.
    accumulatorsEnd = accumulators + constraintOwner.m_sumSizeOfMotions + sizeof(hkRigidAccumulator) + 0x10;
    elemTemp = accumulatorsEnd + constraintOwner.m_sumSizeOfJacobians;
    jacobiansLimit = elemTemp;
recalcTemp:
    for (;;)
    {
        schemas = elemTemp + elemTempSize;
        if (schemas + constraintOwner.m_sumSizeOfSchemas + 4 <= bufferEnd)
        {
            break;
        }
        if (accumulatorsEnd >= bufferEnd)
        {
            const int size = int(schemas + constraintOwner.m_sumSizeOfSchemas + 4 - buffer);
            extraBuffer = static_cast<char*>(hkThreadMemory::getInstance().allocateStack(size));
            bufferEnd = extraBuffer + size;
            accumulators = extraBuffer;
            goto recalcAll;
        }
        if (jacobiansLimit < bufferEnd)
        {
            const int size = constraintOwner.m_sumSizeOfSchemas + elemTempSize + 4;
            extraBuffer = static_cast<char*>(hkThreadMemory::getInstance().allocateStack(size));
            elemTemp = extraBuffer;
            bufferEnd = extraBuffer + size;
            goto recalcTemp;
        }
        {
            const int overflowSize = 2 * constraintOwner.m_maxSizeOfJacobians - int(bufferEnd - accumulatorsEnd) + constraintOwner.m_sumSizeOfJacobians;
            const int size = constraintOwner.m_sumSizeOfSchemas + overflowSize + elemTempSize + 4;
            char* block = static_cast<char*>(hkThreadMemory::getInstance().allocateStack(size));
            jacobiansLimit = bufferEnd - constraintOwner.m_maxSizeOfJacobians;
            bufferEnd = block + size;
            extraBuffer = block;
            jacobianOverflow = block;
            elemTemp = block + overflowSize;
        }
    }

    HK_TIMER_SPLIT_LIST("make accum");
    hkEntity** const entitiesEnd = entities + numEntities;
    {
        hkRigidAccumulator* fixed = reinterpret_cast<hkRigidAccumulator*>(accumulators);
        fixed->setFixed();
        hkVelocityAccumulator* accumulator = fixed + 1;
        for (hkEntity** e = entities; e < entitiesEnd; e++)
        {
            hkMotion* motion = (*e)->m_motion;
            const int solverData = int(reinterpret_cast<char*>(accumulator) - accumulators);
            if (motion->m_solverData != solverData)
            {
                motion->m_solverData = solverData;
            }
            accumulator = motion->applyForcesAndBuildAccumulator(stepInfo, accumulator);
        }
        accumulator->m_type = hkVelocityAccumulator::HK_END;
    }
    for (int i = 0; i < constraintOwner.m_sumNumSolverResults; i++)
    {
        reinterpret_cast<hkSolverElemTemp*>(elemTemp)[i].m_impulseApplied = 0.0f;
    }

    HK_TIMER_SPLIT_LIST("make jac");
    {
        hkConstraintQueryOut out;
        out.m_jacobians = reinterpret_cast<hkJacobianElement*>(accumulatorsEnd);
        out.m_jacobianSchemas = reinterpret_cast<hkJacobianSchema*>(schemas);
        hkInplaceArray<hkConstraintInternal*, 256> lateConstraints;
        for (hkEntity** e = entities; e < entitiesEnd; e++)
        {
            hkConstraintInternal* ci = (*e)->m_constraintsMaster.begin();
            hkConstraintInternal* const ciEnd = ci + (*e)->m_constraintsMaster.getSize();
            for (; ci < ciEnd; ci++)
            {
                if (ci->m_priority >= 3)
                {
                    lateConstraints.pushBack(ci);
                    continue;
                }
                _mm_prefetch(reinterpret_cast<const char*>(ci->m_constraint), _MM_HINT_NTA);
                _mm_prefetch(reinterpret_cast<const char*>(ci->m_constraint) + 0xa00, _MM_HINT_NTA);
                _mm_prefetch(reinterpret_cast<const char*>(ci->m_constraint) + 0x1400, _MM_HINT_NTA);
                hkMotion* motionB = ci->m_entities[1]->m_motion;
                hkMotion* motionA = ci->m_entities[0]->m_motion;
                constraintQueryIn.m_transformB = &static_cast<hkRigidMotion*>(motionB)->getMotionState()->getTransform();
                constraintQueryIn.m_transformA = &static_cast<hkRigidMotion*>(motionA)->getMotionState()->getTransform();
                constraintQueryIn.m_bodyA = reinterpret_cast<hkVelocityAccumulator*>(accumulators + motionA->m_solverData);
                constraintQueryIn.m_bodyB = reinterpret_cast<hkVelocityAccumulator*>(accumulators + motionB->m_solverData);
                constraintQueryIn.m_constraintInstance = ci->m_constraint;
                constraintQueryIn.m_constraintRuntime = ci->m_runtime;
                if (reinterpret_cast<char*>(out.m_jacobians) >= jacobiansLimit)
                {
                    out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jacobianOverflow);
                    jacobiansLimit = reinterpret_cast<char*>(-1);
                }
                ci->m_data->buildJacobian(constraintQueryIn, out);
            }
        }
        for (int i = 0; i < lateConstraints.getSize(); i++)
        {
            hkMotion* motionA = lateConstraints[i]->m_entities[0]->m_motion;
            hkMotion* motionB = lateConstraints[i]->m_entities[1]->m_motion;
            constraintQueryIn.m_bodyA = reinterpret_cast<hkVelocityAccumulator*>(accumulators + motionA->m_solverData);
            constraintQueryIn.m_transformA = &static_cast<hkRigidMotion*>(motionA)->getMotionState()->getTransform();
            constraintQueryIn.m_transformB = &static_cast<hkRigidMotion*>(motionB)->getMotionState()->getTransform();
            constraintQueryIn.m_bodyB = reinterpret_cast<hkVelocityAccumulator*>(accumulators + motionB->m_solverData);
            constraintQueryIn.m_constraintInstance = lateConstraints[i]->m_constraint;
            constraintQueryIn.m_constraintRuntime = lateConstraints[i]->m_runtime;
            if (reinterpret_cast<char*>(out.m_jacobians) >= jacobiansLimit)
            {
                out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jacobianOverflow);
                jacobiansLimit = reinterpret_cast<char*>(-1);
            }
            lateConstraints[i]->m_data->buildJacobian(constraintQueryIn, out);
        }
        /* end-of-schemas marker */
        out.m_jacobianSchemas->setType(0, 4, 0);
    }

    HK_TIMER_SPLIT_LIST("solve");
    const int needsIntegrate = hkSolveConstraints(solverInfo, reinterpret_cast<hkJacobianSchema*>(schemas), reinterpret_cast<hkVelocityAccumulator*>(accumulators), reinterpret_cast<hkSolverElemTemp*>(elemTemp));
    HK_MONITOR_ADD_VALUE("NumJacobians", float(constraintOwner.m_sumNumSolverResults), HK_MONITOR_TYPE_INT);

    HK_TIMER_SPLIT_LIST("integrate");
    if (needsIntegrate == 1)
    {
        const hkReal invNumSteps = solverInfo.m_invNumSteps;
        for (hkEntity** e = entities; e < entitiesEnd; e++)
        {
            hkMotion* motion = (*e)->m_motion;
            motion->applyAccumulator(stepInfo, invNumSteps, reinterpret_cast<hkVelocityAccumulator*>(accumulators + motion->m_solverData));
        }
    }
    HK_TIMER_END_LIST();

    if (extraBuffer)
    {
        hkThreadMemory::getInstance().deallocateStack(extraBuffer);
    }
    hkThreadMemory::getInstance().deallocateStack(buffer);
}

// Name src: TDU PDB; ported from the parked b3/f923B10.cpp. Splits the buffer into.
// FUNCTION PC1.2.1 0x00923B10 XB1.2.1 0x8284AAB8 PC1.2 0x0077BE00 PC1.1 0x0081C400 PC1.0 0x0081C3A0 XB1.0 ?.
// Splits the buffer into
// accumulators (1/6), jacobians (1/2), solver temps (1/6), a tenth for the first schema buffer and the rest for the second.
void HK_CALL hkConstraintSolverSetup::initializeSolverState(hkStepInfo& stepInfo, hkSolverInfo& solverInfo, hkConstraintQueryIn& queryIn, char* buffer, int bufferSize, hkConstraintSolverResources& resources)
{
	resources.m_stepInfo = &stepInfo;
	resources.m_solverInfo = &solverInfo;
	resources.m_constraintQueryInput = &queryIn;
	bufferSize = bufferSize - bufferSize % 16;
	char* p = reinterpret_cast<char*>((reinterpret_cast<hkUlong>(buffer) + 15) & ~15);
	resources.m_accumulators = reinterpret_cast<hkVelocityAccumulator*>(p);
	p = reinterpret_cast<char*>((reinterpret_cast<hkUlong>(p + bufferSize * 10 / 60) + 15) & ~15);
	resources.m_accumulatorsEnd = reinterpret_cast<hkVelocityAccumulator*>(p);
	resources.m_jacobians = reinterpret_cast<hkJacobianElement*>(p);
	p = reinterpret_cast<char*>((reinterpret_cast<hkUlong>(p + bufferSize * 30 / 60) + 15) & ~15);
	resources.m_jacobiansEnd = reinterpret_cast<hkJacobianElement*>(p);
	resources.m_elemTemp = reinterpret_cast<hkSolverElemTemp*>(p);
	p = reinterpret_cast<char*>((reinterpret_cast<hkUlong>(p + bufferSize * 10 / 60) + 15) & ~15);
	resources.m_elemTempEnd = reinterpret_cast<hkSolverElemTemp*>(p);
	resources.m_schemas[0].m_begin = reinterpret_cast<hkJacobianSchema*>(p);
	p = reinterpret_cast<char*>((reinterpret_cast<hkUlong>(p - (int)(bufferSize * 10 * -0.01f)) + 15) & ~15);
	resources.m_schemas[1].m_end = reinterpret_cast<hkJacobianSchema*>(buffer + bufferSize);
	resources.m_accumulatorsCurrent = resources.m_accumulators;
	resources.m_jacobiansCurrent = resources.m_jacobians;
	resources.m_schemas[0].m_end = reinterpret_cast<hkJacobianSchema*>(p);
	resources.m_schemas[1].m_begin = reinterpret_cast<hkJacobianSchema*>(p);
	resources.m_schemas[1].m_current = reinterpret_cast<hkJacobianSchema*>(p);
	resources.m_schemas[1].m_lastProcessed = reinterpret_cast<hkJacobianSchema*>(p);
	resources.m_elemTempCurrent = resources.m_elemTemp;
	resources.m_schemas[0].m_current = resources.m_schemas[0].m_begin;
	resources.m_schemas[0].m_lastProcessed = resources.m_schemas[0].m_begin;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00923DD0 XB1.2.1 0x8284AEC0 PC1.2 0x0077C0C0 PC1.1 0x0081C6C0 PC1.0 0x0081C660 XB1.0 ?.
// Builds the
// jacobians of each constraint into the TOI (priority 4) or normal schema buffer, records a schema info per constraint and terminates
// both buffers with an end schema.
void HK_CALL hkConstraintSolverSetup::internalAddJacobianElements(hkConstraintSolverResources& resources, hkConstraintInstance** constraints, int numConstraints, hkArray<hkConstraintSchemaInfo>& infosOut)
{
    hkConstraintQueryOut out;
    out.m_jacobians = resources.m_jacobiansCurrent;
    hkConstraintQueryIn& in = *resources.m_constraintQueryInput;
    hkConstraintInstance** const end = constraints + numConstraints;
    for (; constraints < end; constraints++)
    {
        hkConstraintInstance* c = *constraints;
        const int bufferIndex = c->getPriority() == 4;
        hkConstraintInternal* internal = c->getInternal();
        hkEntity** entities = internal->m_entities;
        hkMotion* motionA = entities[0]->m_motion;
        hkMotion* motionB = entities[1]->m_motion;
        in.m_bodyA = hkAddByteOffset(resources.m_accumulators, motionA->m_solverData);
        in.m_bodyB = hkAddByteOffset(resources.m_accumulators, motionB->m_solverData);
        in.m_transformA = &static_cast<hkRigidMotion*>(motionA)->getTransform();
        in.m_transformB = &static_cast<hkRigidMotion*>(motionB)->getTransform();
        in.m_constraintInstance = *constraints;
        in.m_constraintRuntime = (*constraints)->getInternal()->m_runtime;
        hkConstraintSchemaInfo& info = infosOut.expandOne();
        info.m_constraint = *constraints;
        hkJacobianSchema*& current = resources.m_schemas[bufferIndex].m_current;
        info.m_schema = current;
        const hkReal depthA = entities[0]->getCollidable()->m_allowedPenetrationDepth;
        const hkReal depthB = entities[1]->getCollidable()->m_allowedPenetrationDepth;
        info.m_allowedPenetrationDepth = depthA < depthB ? depthA : depthB;  // the smaller of the two allowed depths
        out.m_jacobianSchemas = current;
        (*constraints)->getData()->buildJacobian(in, out);
        resources.m_jacobiansCurrent = out.m_jacobians;
        current = out.m_jacobianSchemas;
        hkConstraintInfo cinfo;
        (*constraints)->getData()->getConstraintInfo(cinfo);
        resources.m_elemTempCurrent += cinfo.m_numSolverResults;
    }
    resources.m_schemas[0].m_current->setType(0, 4, 0);
    resources.m_schemas[1].m_current->setType(0, 4, 0);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void HK_CALL hkConstraintSolverSetup::shutdownSolver(hkConstraintSolverResources& resources)
{
}

// Empty hook hkContinuousSimulation calls after the TOI solve (a compiled-out debug hook).
// Name src: inferred.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void HK_CALL hkEmptyHook()
{
}
