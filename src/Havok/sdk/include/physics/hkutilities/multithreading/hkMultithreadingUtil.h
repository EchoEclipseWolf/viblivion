// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/multithreading/hkMultithreadingUtil.h).
#ifndef HK_SDK_HKUTILITIES_MULTITHREADING_HKMULTITHREADINGUTIL_H
#define HK_SDK_HKUTILITIES_MULTITHREADING_HKMULTITHREADINGUTIL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/multithreaded/hkSemaphore.h>
class hkMonitorStreamAnalyzer;
class hkWorld;

// Type location src: OR PDB.
class hkMultithreadingUtil
{
public:
    enum { MAX_NUM_PHYSICS_THREADS = 6 };
    struct State;
    // Type location src: inferred.
    struct WorkerThreadData
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        WorkerThreadData();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~WorkerThreadData() {}
        hkMultithreadingUtil::State* m_state;  // +0x00. Name src: OR PDB
        void* m_handle;  // +0x04. Name src: OR PDB
        int m_threadId;  // +0x08. Name src: OR PDB
        bool m_killThread;  // +0x0C. Name src: OR PDB
        hkSemaphore m_semaphore;  // +0x10. Name src: OR PDB
        char* m_monitorStreamBegin;  // +0x14. Name src: OR PDB
        char* m_monitorStreamEnd;  // +0x18. Name src: OR PDB
        const char* m_localMonitorStreamBegin;  // +0x1C. Name src: OR PDB
        const char* m_localMonitorStreamEnd;  // +0x20. Name src: OR PDB
        hkMonitorStreamAnalyzer* m_streamAnalyzer;  // +0x24. Name src: OR PDB
    };
    // Type location src: inferred.
    struct State
    {
    public:
        // FUNCTION PC1.2.1 0x008BAC50 XB1.2.1 ? PC1.2 0x00712FE0 PC1.1 0x0078C2F0 PC1.0 0x0078C550 XB1.0 ?.
        State();
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~State() {}
        hkWorld* m_world;  // +0x00. Name src: OR PDB
        float m_deltaTime;  // +0x04. Name src: OR PDB
        float m_frameDeltaTime;  // +0x08. Name src: OR PDB
        hkSemaphore m_workerThreadFinished;  // +0x0C. Name src: OR PDB
        hkBool m_physicsRunning;  // +0x10. Name src: OR PDB
        WorkerThreadData m_workerThreads[MAX_NUM_PHYSICS_THREADS];  // +0x14. Name src: OR PDB
        int m_numThreads;  // +0x104. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BAFD0 XB1.2.1 0x827CB0B8 PC1.2 0x00713360 PC1.1 0x0078C630 PC1.0 0x0078C890 XB1.0 ?.
    hkMultithreadingUtil(hkWorld* world, int numThreads);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BACC0 XB1.2.1 ? PC1.2 0x00713050 PC1.1 0x0078C360 PC1.0 0x0078C5C0 XB1.0 ?.
    ~hkMultithreadingUtil();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BAB10 XB1.2.1 ? PC1.2 0x00712EA0 PC1.1 0x0078C1B0 PC1.0 0x0078C410 XB1.0 ?.
    void startStepWorld(float frameDeltaTime, float physicsDeltaTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BAB60 XB1.2.1 ? PC1.2 0x00712EF0 PC1.1 0x0078C200 PC1.0 0x0078C460 XB1.0 ?.
    void waitForStepWorldFinished();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BAF70 XB1.2.1 0x827CB030 PC1.2 0x00713300 PC1.1 0x0078C5D0 PC1.0 0x0078C830 XB1.0 ?.
    void initMultithreading(hkWorld* world, int numThreads);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BABF0 XB1.2.1 ? PC1.2 0x00712F80 PC1.1 0x0078C290 PC1.0 0x0078C4F0 XB1.0 ?.
    void quitMultithreading();
public:
    hkMultithreadingUtil::State m_state;  // +0x00. Name src: OR PDB
};

#endif
