// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"

// GLOBAL PC1.2.1 0x00B3F944 XB1.2.1 0x82A84F48 PC1.2 0x00BA4844 PC1.1 0x00B01C9C PC1.0 0x00AE801C XB1.0 ?. Name src: OR PDB
bool NiParallelUpdateTaskManager::bEnd;


// INIT PC1.2.1 0x00A09A70 XB1.2.1 ? PC1.2 0x00A05A60 PC1.1 F0x009DB840 PC1.0 F0x009CA1F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F948 XB1.2.1 ? PC1.2 0x00BA4850 PC1.1 0x00B01CA8 PC1.0 0x00AE8028 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiParallelUpdateTaskManager::SignalTask, NiTask);

// INIT PC1.2.1 0x00A09A50 XB1.2.1 ? PC1.2 0x00A05A60 PC1.1 0x009DB840 PC1.0 0x009CA1F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F950 XB1.2.1 ? PC1.2 0x00BA4850 PC1.1 0x00B01CA8 PC1.0 0x00AE8028 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiParallelUpdateTaskManager, NiTaskManager);

// GLOBAL PC1.2.1 0x00B3F940 XB1.2.1 0x82A84F44 PC1.2 0x00BA4840 PC1.1 0x00B01C98 PC1.0 0x00AE8018 XB1.0 ?. Name src: OR PDB
NiParallelUpdateTaskManager* NiParallelUpdateTaskManager::ms_pkManager;

#ifdef XENON
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x825F13A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiParallelUpdateTaskManager::NiParallelUpdateTaskManager(UInt32 uiMaxQueueSize)
    : m_uiMaxQueueSize(uiMaxQueueSize), m_kUpdateSema(0, uiMaxQueueSize), m_kRenderSema(1, 1),
      m_pkThread(0), m_pkThreadProc(0), m_bActive(false)
{
    m_kSignalTask.SetStatus(NiTask::COMPLETED);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825F1548 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiParallelUpdateTaskManager::Initialize(UInt32 uiMaxQueueSize)
{
    if (!ms_pkManager)
    {
        ms_pkManager = new NiParallelUpdateTaskManager(uiMaxQueueSize);
        if (ms_pkManager)
            ms_pkManager->DoTasks();
        else
            return false;
    }
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825F0A10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiParallelUpdateTaskManager::SetAffinity(const NiProcessorAffinity& kAffinity)
{
    if (m_pkThread)
        return m_pkThread->SetThreadAffinity(kAffinity);
    return false;
}
#endif

// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
// FUNCTION PC1.2.1 0x00701A80 XB1.2.1 0x825F0808 PC1.2 0x008CD280 PC1.1 0x006F3370 PC1.0 0x006F3550 XB1.0 ?.
void NiParallelUpdateTaskManager::Shutdown()
{
    if (ms_pkManager)
    {
        ms_pkManager->Stop();
        delete ms_pkManager;
        ms_pkManager = NULL;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00701AB0 XB1.2.1 ? PC1.2 0x008CD2B0 PC1.1 0x006F33A0 PC1.0 0x006F3580 XB1.0 ?.
void NiParallelUpdateTaskManager::BeginUpdate_WaitRenderSema()
{
    if (!ms_pkManager)
        return;
    NiParallelUpdateTaskManager::ms_pkManager->m_bActive = true;
    NiParallelUpdateTaskManager::WaitRenderSema(0xFFFFFFFF);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00701AD0 XB1.2.1 0x825F0878 PC1.2 0x008CD2D0 PC1.1 0x006F33C0 PC1.0 0x006F35A0 XB1.0 ?.
void NiParallelUpdateTaskManager::EndUpdate_AddSignalRenderSemaTask()
{
    if (!NiParallelUpdateTaskManager::ms_pkManager)
        return;

    NiParallelUpdateTaskManager::ms_pkManager->AddTask_Internal(
        true, &(NiParallelUpdateTaskManager::ms_pkManager->m_kSignalTask), LOW, false);

    NiParallelUpdateTaskManager::ms_pkManager->m_bActive = false;
}
