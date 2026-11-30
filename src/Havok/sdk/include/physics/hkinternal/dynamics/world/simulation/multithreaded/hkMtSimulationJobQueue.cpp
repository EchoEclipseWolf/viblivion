// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMtSimulationJobQueue.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkinternal/dynamics/world/simulation/multithreaded/hkMtSimulationJobQueue.h>

// FUNCTION PC1.2.1 0x00926390 XB1.2.1 0x8284DD58 PC1.2 0x0077E690 PC1.1 0x0081E090 PC1.0 0x0081E020 XB1.0 ?.
hkMtSimulationJobQueue::hkMtSimulationJobQueue()
    : m_criticalSection(8000), m_cpuWaitSemaphore(0, 1000)
{
    m_numCpuThreadsWaitingForJobs = 0;
    m_numActiveJobs = 0;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00926030 XB1.2.1 0x8284D8A8 PC1.2 0x0077E330 PC1.1 0x0081DD30 PC1.0 0x0081DCC0 XB1.0 ?.
void hkMtSimulationJobQueue::finishJob()
{
    m_criticalSection.enter();
    --m_numActiveJobs;
    m_criticalSection.leave();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00926050 XB1.2.1 0x8284D8E8 PC1.2 0x0077E350 PC1.1 0x0081DD50 PC1.0 0x0081DCE0 XB1.0 ?.
void hkMtSimulationJobQueue::releaseWaitingThreads()
{
    m_criticalSection.enter();

    int numCpuJobs = m_numCpuThreadsWaitingForJobs;
    m_numCpuThreadsWaitingForJobs = 0;
    while (numCpuJobs > 0)
    {
        m_cpuWaitSemaphore.release(1);
        --numCpuJobs;
    }

    m_criticalSection.leave();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009264D0 XB1.2.1 0x8284DF10 PC1.2 0x0077E7D0 PC1.1 0x0081E1D0 PC1.0 0x0081E160 XB1.0 ?.
void hkMtSimulationJobQueue::addJob(const hkJobQueueEntry& job, int priority)
{
    m_criticalSection.enter();

    m_jobQueue[priority].enqueue(job);
    if (m_numCpuThreadsWaitingForJobs)
    {
        --m_numCpuThreadsWaitingForJobs;
        m_cpuWaitSemaphore.release(1);
    }

    m_criticalSection.leave();
}

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 0x00926320 XB1.2.1 0x8284DCC0 PC1.2 0x0077E620 PC1.1 0x0081E020 PC1.0 0x0081DFB0 XB1.0 ?.
template void hkQueue<hkJobQueueEntry>::setCapacity(int);

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 0x009263E0 XB1.2.1 0x8284DDD8 PC1.2 0x0077E6E0 PC1.1 0x0081E0E0 PC1.0 0x0081E070 XB1.0 ?.
template void hkQueue<hkJobQueueEntry>::enqueue(const hkJobQueueEntry&);

// Name src: TDU PDB. Takes a job from this thread's queue (or the other one), splitting range jobs;.
// FUNCTION PC1.2.1 0x00926090 XB1.2.1 0x8284D938 PC1.2 0x0077E390 PC1.1 0x0081DD90 PC1.0 0x0081DD20 XB1.0 ?.
// Takes a job from this thread's queue (or the other one), splitting range jobs;
// with no job and no active jobs returns 1, otherwise waits on the semaphore.
int hkMtSimulationJobQueue::getNextJob(int job, hkJobQueueEntry& waitStatus)
{
    HK_TIMER_BEGIN("GetNextJob", HK_NULL);
    hkQueue<hkJobQueueEntry>* const myQueue = &m_jobQueue[job];
    hkQueue<hkJobQueueEntry>* queue;
    for (;;)
    {
        m_criticalSection.enter();
        queue = myQueue;
        for (int i = 0; ; i++)
        {
            if (queue->m_elementsInUse)
            {
                goto foundJob;
            }
            if (i == 1)
            {
                break;
            }
            queue = &m_jobQueue[job ^ 1];
        }
        if (m_numActiveJobs == 0)
        {
            m_criticalSection.leave();
            HK_TIMER_END();
            return 1;
        }
        m_numCpuThreadsWaitingForJobs++;
        m_criticalSection.leave();
        HK_TIMER_BEGIN("WaitForSignal", HK_NULL);
        m_cpuWaitSemaphore.acquire();
        HK_TIMER_END();
    }
foundJob:
    bool split = false;
    {
        hkJobQueueEntry* e = &queue->m_data[queue->m_head];
        hkJobQueueEntry& out = waitStatus;
        int type = e->m_type;
        switch (type)
        {
        case 0:
        {
            hkUint32* d = reinterpret_cast<hkUint32*>(&out);
            const hkUint32* src = reinterpret_cast<const hkUint32*>(e);
            d[0] = src[0];
            d[1] = src[1];
            if (e->m_a > 1)
            {
                e->m_subIndex++;
                e->m_a--;
                out.m_a = 1;
                split = true;
            }
            break;
        }
        case 6:
        {
            waitStatus = *reinterpret_cast<const hkJobQueueEntry*>(e);
            if (e->m_b > 4)
            {
                e->m_b -= 4;
                e->m_a += 4;
                out.m_b = 4;
                split = true;
            }
            break;
        }
        default:
            waitStatus = queue->m_data[queue->m_head];
            break;
        }
        if (!split)
        {
            if (++queue->m_head == queue->m_capacity)
            {
                queue->m_head = 0;
            }
            queue->m_elementsInUse--;
        }
    }
    // the rest of a split job stays queued: wake a waiting thread for it
    if (split && m_numCpuThreadsWaitingForJobs)
    {
        --m_numCpuThreadsWaitingForJobs;
        m_cpuWaitSemaphore.release(1);
    }
    m_numActiveJobs++;
    m_criticalSection.leave();
    HK_TIMER_END();
    return 0;
}

// Name src: TDU PDB. Enqueues the job and, in the same lock, takes the next one back.
// FUNCTION PC1.2.1 0x00926510 XB1.2.1 0x8284DF70 PC1.2 0x0077E810 PC1.1 0x0081E210 PC1.0 0x0081E1A0 XB1.0 ?.
// Enqueues the job and, in the same lock, takes the next one back
// (from the thread's own queue when it has work), splitting range jobs like getNextJob.
void hkMtSimulationJobQueue::addJobAndGetNextJob(int jobType, int threadIndex, hkJobQueueEntry& job)
{
    HK_TIMER_BEGIN("GetNextJob", HK_NULL);
    m_criticalSection.enter();
    m_jobQueue[jobType].enqueue(job);
    hkQueue<hkJobQueueEntry>* queue;
    if (jobType != threadIndex && m_jobQueue[threadIndex].m_elementsInUse)
    {
        queue = &m_jobQueue[threadIndex];
    }
    else
    {
        queue = &m_jobQueue[jobType];
    }
    bool split = false;
    {
        hkJobQueueEntry* e = &queue->m_data[queue->m_head];
        hkJobQueueEntry& out = job;
        int type = e->m_type;
        switch (type)
        {
        case 0:
        {
            hkUint32* d = reinterpret_cast<hkUint32*>(&out);
            const hkUint32* src = reinterpret_cast<const hkUint32*>(e);
            d[0] = src[0];
            d[1] = src[1];
            if (e->m_a > 1)
            {
                e->m_subIndex++;
                e->m_a--;
                out.m_a = 1;
                split = true;
            }
            break;
        }
        case 6:
        {
            job = *reinterpret_cast<const hkJobQueueEntry*>(e);
            if (e->m_b > 4)
            {
                e->m_b -= 4;
                e->m_a += 4;
                out.m_b = 4;
                split = true;
            }
            break;
        }
        default:
            job = *reinterpret_cast<const hkJobQueueEntry*>(e);
            break;
        }
        if (!split)
        {
            if (++queue->m_head == queue->m_capacity)
            {
                queue->m_head = 0;
            }
            queue->m_elementsInUse--;
        }
    }
    if (split && m_numCpuThreadsWaitingForJobs)
    {
        --m_numCpuThreadsWaitingForJobs;
        m_cpuWaitSemaphore.release(1);
    }
    m_criticalSection.leave();
    HK_TIMER_END();
}
