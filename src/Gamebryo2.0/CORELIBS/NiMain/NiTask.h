// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTask.h).
#ifndef GAMEBRYO_NITASK_H
#define GAMEBRYO_NITASK_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

// Type location src: OR PDB.
// CLASS NiTask. Name src: EXE
class NiTask : public NiObject
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825C16C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiTask();
    // FUNCTION PC1.2.1 0x0056B7C0 XB1.2.1 0x825CC308 PC1.2 0x0056B6E0 PC1.1 0x0055EDA0 PC1.0 0x0055F3F0 XB1.0 ?.
    virtual ~NiTask() throw();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0056B6E0 XB1.2.1 0x821AD720 PC1.2 0x0056B600 PC1.1 0x0055ED00 PC1.0 0x0055F350 XB1.0 ?.
    NiDeclareRTTI;
    virtual void DoTask() = 0;
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool CanExecute() { return true; }
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0056B700 XB1.2.1 0x821AD730 PC1.2 0x0056B620 PC1.1 0x0055ED20 PC1.0 0x0055F370 XB1.0 ?.
    virtual bool Clear();

    // Type location src: OR PDB.
    enum TaskStatus
        {
            IDLE = 0,
            PENDING,
            RUNNING,
            COMPLETED,
            ABORTED
        };

protected:
    TaskStatus m_eStatus; // 08. Name src: Gamebryo 2.3.0.1

public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStatus(TaskStatus eStatus);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TaskStatus GetStatus();
};

// Type location src: inferred.
// CLASS NiTaskManager. Name src: Gamebryo 2.3.0.1
class NiTaskManager : public NiObject
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ManagerStatus
    {
        STOPPED = 0,
        STOPPING = 1,
        RUNNING = 2,
    };
    NiDeclareRTTI;
    // Type location src: OR PDB.
    enum TaskPriority
    {
        LOW = 0,
        MEDIUM = 1,
        HIGH = 2,
        IMMEDIATE = 3,
        NUM_PRIORITIES,
    };

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82629BB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiTaskManager();
    virtual bool AddTask(NiTask* pkTask, TaskPriority ePriority = MEDIUM);
    virtual NiTaskManager::ManagerStatus DoTasks();
    virtual bool DoSingleTask(TaskPriority ePriority);
    virtual bool Clear();
    virtual NiTaskManager::ManagerStatus Stop();

    // NiTPrimitiveQueue<NiTask*>: base, allocated, head, tail.
    // Type location src: inferred.
    struct TaskQueue
    {
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        TaskQueue() : m_pBase(new NiTask*[1]), m_uiAlloced(1), m_uiHead((UInt32)-1), m_uiTail(0) {}

        NiTask** m_pBase;  // Name src: inferred
        UInt32 m_uiAlloced;  // Name src: inferred
        UInt32 m_uiHead;  // Name src: inferred
        UInt32 m_uiTail;  // Name src: inferred
    };

protected:
    // The align(128) lock pushes the manager to 0x180; the derived
    // NiParallelUpdateTaskManager continues at 0x180 (render semaphore at 0x190).
    TaskQueue m_akTaskQueues[4];      // 08. Name src: Gamebryo 2.3.0.1
    NiCriticalSection m_kManagerLock; // 80. Name src: Gamebryo 2.3.0.1
    ManagerStatus m_eStatus;          // 100. Name src: Gamebryo 2.3.0.1

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ManagerStatus GetStatus();
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTask.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTask::TaskStatus NiTask::GetStatus()
{
    return m_eStatus;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTaskManager::ManagerStatus NiTaskManager::GetStatus()
{
    return m_eStatus;
}

#endif
