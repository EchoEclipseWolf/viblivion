// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherUpdateTask.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherUpdateTask.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

// INIT PC1.2.1 0x00A089D0 XB1.2.1 ? PC1.2 0x00A152D0 PC1.1 0x009E8C20 PC1.0 0x009D75F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EC30 XB1.2.1 ? PC1.2 0x00BA9830 PC1.1 0x00B66A50 PC1.0 0x00B4CDD0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiGeomMorpherUpdateTask, NiTask);

// Shared with the particle update-task path.

// INIT PC1.2.1 0x00A089F0 XB1.2.1 ? PC1.2 0x00A152F0 PC1.1 0x009E8C40 PC1.0 0x009D7610 XB1.0 ?.
// DEST PC1.2.1 0x00A268A0 XB1.2.1 ? PC1.2 0x00A278F0 PC1.1 0x009FA9A0 PC1.0 0x009E9330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EC80 XB1.2.1 ? PC1.2 0x00BA9880 PC1.1 0x00B66A80 PC1.0 0x00B4CE00 XB1.0 ?. Name src: OR PDB
NiCriticalSection NiGeomMorpherUpdateTask::ms_kPoolCriticalSection;
// INIT PC1.2.1 0x00A08A10 XB1.2.1 ? PC1.2 0x00A15310 PC1.1 0x009E8C60 PC1.0 0x009D7630 XB1.0 ?.
// DEST PC1.2.1 0x00A268B0 XB1.2.1 ? PC1.2 0x00A27900 PC1.1 0x009FA9B0 PC1.0 0x009E9340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B24FE8 XB1.2.1 ? PC1.2 0x00B30FA0 PC1.1 0x00B66A20 PC1.0 0x00B4CDA0 XB1.0 ?. Name src: OR PDB
NiTObjectPool<NiGeomMorpherUpdateTask> NiGeomMorpherUpdateTask::ms_kPool;

// FUNCTION PC1.2.1 0x006EBD50 XB1.2.1 ? PC1.2 0x009865A0 PC1.1 0x007B3FC0 PC1.0 0x007B40E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006EBCB0 XB1.2.1 ? PC1.2 0x008FC6F0 PC1.1 0x007B3F30 PC1.0 0x007B4050 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006EBE50 XB1.2.1 ? PC1.2 0x009866A0 PC1.1 0x007B40A0 PC1.0 0x007B41C0 XB1.0 ?.
template class NiTPool<NiGeomMorpherUpdateTask, NiTNewInterface<NiGeomMorpherUpdateTask> >;

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006EBB10 XB1.2.1 ? PC1.2 0x00986400 PC1.1 0x007B3DB0 PC1.0 0x007B3ED0 XB1.0 ?.
NiGeomMorpherUpdateTask::NiGeomMorpherUpdateTask()
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x006EBFB0 XB1.2.1 ? PC1.2 0x00986800 PC1.1 0x007B4200 PC1.0 0x007B4320 XB1.0 ?.
void __cdecl ReleaseGeomMorpherUpdateTask(NiGeomMorpherUpdateTask* task)
{
    NiGeomMorpherUpdateTask::ms_kPoolCriticalSection.Lock();
    NiGeomMorpherUpdateTask::ms_kPool.ReleaseObject(task);
    NiGeomMorpherUpdateTask::ms_kPoolCriticalSection.Unlock();
}

// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006EBF20 XB1.2.1 ? PC1.2 0x00986770 PC1.1 0x007B4170 PC1.0 0x007B4290 XB1.0 ?.
NiGeomMorpherUpdateTask* NiGeomMorpherUpdateTask::GetFreeObject()
{
    ms_kPoolCriticalSection.Lock();
    NiGeomMorpherUpdateTask* pkTask = ms_kPool.GetFreeObject();
    ms_kPoolCriticalSection.Unlock();
    return pkTask;
}

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (+!NiParallelUpdateTaskManager::bEnd&&).
// FUNCTION PC1.2.1 0x006EBBF0 XB1.2.1 ? PC1.2 0x009864E0 PC1.1 0x007B3E80 PC1.0 0x007B3FA0 XB1.0 ?.
void NiGeomMorpherUpdateTask::DoTask()
{
    //Only morph if something other than this task is referencing the object.
    if (!NiParallelUpdateTaskManager::bEnd && m_spTarget->GetRefCount() > 1)
    {
        m_spMorphController->OnPreDisplay();
    }

    Clear();
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006EBC20 XB1.2.1 ? PC1.2 0x00986510 PC1.1 0x007B3EB0 PC1.0 0x007B3FD0 XB1.0 ?.
void NiGeomMorpherUpdateTask::SetController(NiGeomMorpherController* pkController,
    NiGeometry* pkTarget)
{
    m_spMorphController = pkController;
    m_spTarget = pkTarget;
}

// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (ReleaseObject -> ReleaseGeomMorpherUpdateTask).
// FUNCTION PC1.2.1 0x006EC010 XB1.2.1 ? PC1.2 0x00986860 PC1.1 0x007B4260 PC1.0 0x007B4380 XB1.0 ?.
bool NiGeomMorpherUpdateTask::Clear()
{
    m_spMorphController = 0;
    m_spTarget = 0;
    ReleaseGeomMorpherUpdateTask(this);
    return true;
}

// FUNCTION PC1.2.1 0x006EBDF0 XB1.2.1 ? PC1.2 0x00986640 PC1.1 0x007B4040 PC1.0 0x007B4160 XB1.0 ?.

// FUNCTION PC1.2.1 0x006EBB40 XB1.2.1 ? PC1.2 0x00986430 PC1.1 0x007B3DE0 PC1.0 0x007B3F00 XB1.0 ?.

// FUNCTION PC1.2.1 0x0056B6A0 XB1.2.1 ? PC1.2 0x008FB960 PC1.1 0x007B3D10 PC1.0 0x007B3E90 XB1.0 ?.
