// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/tempeffects/BSTECreateTask.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPool.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "TESShared/TempEffects/BSTECreateTask.h"

// Lock of the BSTECreateTask pool.
// INIT PC1.2.1 0x009FABB0 XB1.2.1 ? PC1.2 0x009FA8D0 PC1.1 0x009C7FC0 PC1.0 0x009B8A50 XB1.0 ?.
// DEST PC1.2.1 0x00A24260 XB1.2.1 ? PC1.2 0x00A23F80 PC1.1 0x009F9570 PC1.0 0x009E7EF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A600 XB1.2.1 ? PC1.2 0x00B3A600 PC1.1 0x00AFA500 PC1.0 0x00AE1180 XB1.0 ?. Name src: inferred
NiCriticalSection g_kBSTECreateTaskPoolLock;
// Pool of BSTECreateTask objects.
// INIT PC1.2.1 0x009FABD0 XB1.2.1 ? PC1.2 0x009FA8F0 PC1.1 0x009C7FE0 PC1.0 0x009B8A70 XB1.0 ?.
// DEST PC1.2.1 0x00A24270 XB1.2.1 ? PC1.2 0x00A23F90 PC1.1 0x009F9580 PC1.0 0x009E7F00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12B9C XB1.2.1 ? PC1.2 0x00B12B9C PC1.1 0x00AFA59C PC1.0 0x00AE1100 XB1.0 ?. Name src: inferred
NiTObjectPool<BSTECreateTask> g_kBSTECreateTaskPool;

// Executable-proved task-pool return boundary.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0056BAF0 XB1.2.1 INLINEE PC1.2 0x0056BA10 PC1.1 0x0055F220 PC1.0 0x0055F820 XB1.0 ?.
void ReleaseBSTECreateTask(BSTECreateTask* task)
{
    g_kBSTECreateTaskPoolLock.Lock();
    g_kBSTECreateTaskPool.ReleaseObject(task);
    g_kBSTECreateTaskPoolLock.Unlock();
}

// FUNCTION PC1.2.1 0x0056B6F0 XB1.2.1 ? PC1.2 0x0056B610 PC1.1 0x0055ED10 PC1.0 0x0055F360 XB1.0 ?.
// FUNCTION PC1.2.1 0x0056B820 XB1.2.1 0x822C5040 PC1.2 0x0056B740 PC1.1 0x0055EDF0 PC1.0 0x0055F440 XB1.0 ?.
BSTECreateTask::~BSTECreateTask()
{
    m_pEffect = 0;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0056B8D0 XB1.2.1 0x822C50B0 PC1.2 0x0056B7F0 PC1.1 0x0055EEE0 PC1.0 0x0055F4E0 XB1.0 ?.
void BSTECreateTask::DoTask()
{
    if (m_pEffect != 0 && !NiParallelUpdateTaskManager::bEnd)
    {
        this->m_pEffect->Initialize();
        m_pEffect = 0;
    }
    Clear();
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0056BB50 XB1.2.1 0x822C5140 PC1.2 0x0056BA70 PC1.1 0x0055F280 PC1.0 0x0055F880 XB1.0 ?.
bool BSTECreateTask::Clear()
{
    m_pEffect = 0;
    ReleaseBSTECreateTask(this);
    return true;
}

// INIT PC1.2.1 0x009FAB90 XB1.2.1 0x82A07508 PC1.2 0x009FA8B0 PC1.1 0x009C7FA0 PC1.0 0x009B8A30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A580 XB1.2.1 0x82AF2E88 PC1.2 0x00B3A580 PC1.1 0x00AFA5D0 PC1.0 0x00AE1200 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSTECreateTask, NiTask);

// GLOBAL PC1.2.1 0x00B3A690 XB1.2.1 ? PC1.2 0x00B3A690 PC1.1 0x00AFA710 PC1.0 0x00AE1270 XB1.0 ?. Name src: inferred
bool g_bUseParallelTempEffectTasks;

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00478300 XB1.2.1 ? PC1.2 F0x008CB730 PC1.1 0x0055EE90 PC1.0 F0x00470FB0 XB1.0 ?.
void BSTECreateTask::Init(BSTempEffect* pkEffect)
{
    m_pEffect = pkEffect;
}

// Takes a task object out of the BSTECreateTask pool.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0056BB90 XB1.2.1 INLINEE PC1.2 0x0056BAB0 PC1.1 0x0055F190 PC1.0 0x0055F790 XB1.0 ?.
BSTECreateTask* GetFreeBSTECreateTask()
{
    g_kBSTECreateTaskPoolLock.Lock();
    BSTECreateTask* pTask = g_kBSTECreateTaskPool.GetFreeObject();
    g_kBSTECreateTaskPoolLock.Unlock();
    return pTask;
}

// Runs a temp-effect task, deferring it to the parallel update manager through a pooled BSTECreateTask when allowed.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0056CD60 XB1.2.1 0x822C68B0 PC1.2 0x0056CC80 PC1.1 0x005601E0 PC1.0 0x005607D0 XB1.0 ?.
void __fastcall InitTempEffect(BSTempEffect* apEffect)
{
    if (g_bUseParallelTempEffectTasks)
    {
        BSTECreateTask* pTask = GetFreeBSTECreateTask();
        if (pTask)
        {
            pTask->Init(apEffect);
            if (NiParallelUpdateTaskManager::ms_pkManager->AddTask(pTask, NiTaskManager::MEDIUM))
                return;
            pTask->Clear();
        }
    }
    apEffect->Initialize();
}

// FUNCTION PC1.2.1 0x0056B9C0 XB1.2.1 0x822C55D0 PC1.2 0x0056B8E0 PC1.1 0x0055F060 PC1.0 0x0055F660 XB1.0 ?.

// FUNCTION PC1.2.1 0x0056B7F0 XB1.2.1 ? PC1.2 0x0056B710 PC1.1 0x0055EDC0 PC1.0 0x0055F410 XB1.0 ?.
// FUNCTION PC1.2.1 0x0056B920 XB1.2.1 ? PC1.2 0x0056B840 PC1.1 0x0055EFE0 PC1.0 0x0055F5E0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056BA20 XB1.2.1 0x822C53E8 PC1.2 0x0056B940 PC1.1 0x0055F0C0 PC1.0 0x0055F6C0 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 F0x0056B680 XB1.2.1 ? PC1.2 F0x008FB940 PC1.1 0x0055ED40 PC1.0 0x0055F390 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 F0x0056B6A0 XB1.2.1 ? PC1.2 F0x008FB960 PC1.1 0x0055ED60 PC1.0 0x0055F3B0 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 0x0056B720 XB1.2.1 0x822C5300 PC1.2 0x0056B640 PC1.1 0x0055EF50 PC1.0 0x0055F550 XB1.0 ? NiTPool<BSTECreateTask,NiTNewInterface<BSTECreateTask> >::~NiTPool<BSTECreateTask,NiTNewInterface<BSTECreateTask> >.
