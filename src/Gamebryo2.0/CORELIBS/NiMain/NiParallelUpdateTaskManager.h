// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h).
#ifndef GAMEBRYO_NIPARALLELUPDATETASKMANAGER_H
#define GAMEBRYO_NIPARALLELUPDATETASKMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTask.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiThreadProcedure.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiThread.h"

// Type location src: OR PDB.
// CLASS NiParallelUpdateTaskManager. Name src: EXE
class NiParallelUpdateTaskManager : public NiTaskManager
{
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend UInt32 IsParallelUpdateActive();
    friend void __fastcall InitTempEffect(class BSTempEffect* apEffect);
    friend class Main;
    friend class InterfaceManager;
    friend class NiGeomMorpherController;
    friend class NiParticleSystem;
protected:
    // GLOBAL PC1.2.1 0x00B3F940 XB1.2.1 0x82A84F44 PC1.2 0x00BA4840 PC1.1 0x00B01C98 PC1.0 0x00AE8018 XB1.0 ?. Name src: OR PDB
    static NiParallelUpdateTaskManager* ms_pkManager;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiParallelUpdateTaskManager* Get() { return ms_pkManager; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int SignalRenderSema() { return m_kRenderSema.Signal(); }
    // Set once the render thread gave up waiting; update tasks then stop touching particles.
    // GLOBAL PC1.2.1 0x00B3F944 XB1.2.1 0x82A84F48 PC1.2 0x00BA4844 PC1.1 0x00B01C9C PC1.0 0x00AE801C XB1.0 ?. Name src: OR PDB
    static bool bEnd;
    NiDeclareRTTI;
protected:
    virtual bool AddTask_Internal(bool addingSignalTask, NiTask* task,
        TaskPriority priority, bool flag);
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006D0660 XB1.2.1 ? PC1.2 0x0096B390 PC1.1 - PC1.0 - XB1.0 ?.
    bool AddTaskGrouped(NiTask* task, TaskPriority priority);
    // Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
    // FUNCTION PC1.2.1 0x00701A80 XB1.2.1 0x825F0808 PC1.2 0x008CD280 PC1.1 0x006F3370 PC1.0 0x006F3550 XB1.0 ?.
    static void Shutdown();
#ifdef XENON
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825F13A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiParallelUpdateTaskManager(UInt32 uiMaxQueueSize);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825F1548 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool Initialize(UInt32 uiMaxQueueSize);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825F0A10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool SetAffinity(const NiProcessorAffinity& kAffinity);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00701AB0 XB1.2.1 ? PC1.2 0x008CD2B0 PC1.1 0x006F33A0 PC1.0 0x006F3580 XB1.0 ?.
    static void BeginUpdate_WaitRenderSema();
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00404D60 XB1.2.1 0x8211B3D8 PC1.2 0x00404D70 PC1.1 0x00404530 PC1.0 0x004044A0 XB1.0 ?.
    static int WaitRenderSema(UInt32 aiTime);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00701AD0 XB1.2.1 0x825F0878 PC1.2 0x008CD2D0 PC1.1 0x006F33C0 PC1.0 0x006F35A0 XB1.0 ?.
    static void EndUpdate_AddSignalRenderSemaTask();
    // Type location src: FNV PDB.
    class SignalTask : public NiTask
    {
    public:
        NiDeclareRTTI;
        virtual void DoTask();
    };
    // Type location src: FNV PDB.
    // CLASS NiParallelUpdateTaskManager::ManagerProc. Name src: OR PDB
    class ManagerProc : public NiThreadProcedure
    {
    public:
        ManagerProc(NiParallelUpdateTaskManager* pkManager);
        virtual UInt32 ThreadProcedure(void* pvArg);
        virtual ~ManagerProc();
    protected:
        NiThread* m_pkThread;                       // 04. Name src: Gamebryo 2.3.0.1
        NiParallelUpdateTaskManager* m_pkManager;   // 08. Name src: Gamebryo 2.3.0.1
    };

protected:
#ifdef XENON
    // Xbox-only fifth task queue; members below sit 0x10 later.
    TaskQueue m_kXenonQueue;             // 180
#endif
    UInt32 m_uiMaxQueueSize;             // 180. Name src: Gamebryo 2.3.0.1
    NiSemaphore m_kUpdateSema;           // 184. Name src: Gamebryo 2.3.0.1
    NiSemaphore m_kRenderSema;           // 190, handle at 198 (WaitForSingleObject in 0x404D60). Name src: Gamebryo 2.3.0.1
    SignalTask m_kSignalTask;            // 19C. Name src: Gamebryo 2.3.0.1
    NiThread* m_pkThread;                // 1A8. Name src: Gamebryo 2.3.0.1
    ManagerProc* m_pkThreadProc;         // 1AC. Name src: Gamebryo 2.3.0.1
    volatile bool m_bActive;             // 1B0. Name src: Gamebryo 2.3.0.1
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsActive() { return m_bActive; }
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiParallelUpdateTaskManager() {}

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiThread* GetThread();

protected:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int SignalUpdateSema();
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiThread* NiParallelUpdateTaskManager::GetThread()
{
    return m_pkThread;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiParallelUpdateTaskManager::SignalUpdateSema()
{
    return m_kUpdateSema.Signal();
}

#endif
