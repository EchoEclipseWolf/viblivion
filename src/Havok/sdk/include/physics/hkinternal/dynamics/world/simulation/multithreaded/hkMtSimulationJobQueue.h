// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMtSimulationJobQueue.obj).
/* Havok 3.1 hkMtSimulationJobQueue (hkbase/multithreaded/jobqueue/hkMtSimulationJobQueue.h). The target predates the 5.1 DynamicData split: critical section, two queues
   of 12-byte entries, counters and the CPU wait semaphore live directly in the object. Offsets verified below. */
#ifndef HK_SDK_COMMON_HKBASE_MULTITHREADED_JOBQUEUE_HKMTSIMULATIONJOBQUEUE_H
#define HK_SDK_COMMON_HKBASE_MULTITHREADED_JOBQUEUE_HKMTSIMULATIONJOBQUEUE_H
#include <hkbase/hkBase.h>
#include <hkbase/multithreaded/hkCriticalSection.h>
#include <hkbase/multithreaded/hkSemaphore.h>
#include <hkbase/htl/hkQueue.h>

// Member names inferred: byte 0 is the job type; type 0 jobs carry a (start, count) range at +4/+8 handed out four at
// a time, type 6 jobs a count at +4 handed out one at a time with the sub-index at +2. Name src: TDU PDB.
// Type location src: inferred.
struct hkJobQueueEntry
{
    hkUint8 m_type;  // Name src: inferred
    hkUint8 m_pad;  // Name src: inferred
    hkUint16 m_subIndex;  // Name src: inferred
    int m_a;  // Name src: inferred
    int m_b;  // Name src: inferred
};

// Type location src: OR PDB.
class hkMtSimulationJobQueue
{
public:
    // FUNCTION PC1.2.1 0x00926390 XB1.2.1 0x8284DD58 PC1.2 0x0077E690 PC1.1 0x0081E090 PC1.0 0x0081E020 XB1.0 ?.
    hkMtSimulationJobQueue();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x009264D0 XB1.2.1 0x8284DF10 PC1.2 0x0077E7D0 PC1.1 0x0081E1D0 PC1.0 0x0081E160 XB1.0 ?.
    void addJob(const hkJobQueueEntry& job, int priority);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00926030 XB1.2.1 0x8284D8A8 PC1.2 0x0077E330 PC1.1 0x0081DD30 PC1.0 0x0081DCC0 XB1.0 ?.
    void finishJob();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00926050 XB1.2.1 0x8284D8E8 PC1.2 0x0077E350 PC1.1 0x0081DD50 PC1.0 0x0081DCE0 XB1.0 ?.
    void releaseWaitingThreads();
    void unlockQueue();
    int getNextJob(int job, hkJobQueueEntry& waitStatus);
    void addJobAndGetNextJob(int jobType, int threadIndex, hkJobQueueEntry& job);

    hkCriticalSection m_criticalSection;  // Name src: inferred
    hkUint8 m_pad[0x40 - sizeof(hkCriticalSection)];
    hkQueue<hkJobQueueEntry> m_jobQueue[2];  // Name src: inferred
    int m_numActiveJobs;  // Name src: inferred
    int m_numCpuThreadsWaitingForJobs;  // Name src: inferred
    hkSemaphore m_cpuWaitSemaphore;  // Name src: inferred
};


#endif
