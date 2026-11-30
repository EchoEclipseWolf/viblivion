// File src: inferred.
#ifndef TESSHARED_IOINTERFACE_H
#define TESSHARED_IOINTERFACE_H

#include "OblivionVersion.h"

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/TESTerrainLODQuad.h" // BackgroundTask (the 1.0 IOTask)

// 1.0/1.1 lock wrapping a critical section. Declared so the pre-1.2 users compile; not linked.
// Name src: inferred.
// Type location src: inferred.
class IOLock : public BSCriticalSection
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0049F450 XB1.2.1 ? PC1.2 F0x0049F2D0 PC1.1 0x00497A00 PC1.0 0x00497B00 XB1.0 ?.
    IOLock();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0049F460 XB1.2.1 ? PC1.2 F0x0049F2E0 PC1.1 0x00497A10 PC1.0 0x00497B10 XB1.0 ?.
    ~IOLock();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0049F470 XB1.2.1 ? PC1.2 F0x0049F2F0 PC1.1 0x00497A20 PC1.0 0x00497B20 XB1.0 ?.
    void Lock();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00497A30 PC1.0 0x00497B30 XB1.0 ?.
    void Unlock();
};

// 1.0/1.1 single-task background loader for one data type (1.0 RTTI IOInterface<T>, 8 bytes): owns one
// reusable task that loads the current data item. Name src: EXE
// Type location src: inferred.
template <class T>
class IOInterface
{
public:
    // 1.0 RTTI IOInterface<T>::Task (0x1C bytes): the reusable load task.
    // Type location src: inferred.
    // CLASS IOInterface::Task. Name src: EXE
    class Task : public BackgroundTask
    {
    public:
        // Name src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Task(IOInterface* apOwner) : pData(0), pOwner(apOwner) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Task() : pData() {}
        T pData;                    // 14. Name src: inferred
        IOInterface* pOwner;        // 18. Name src: inferred
    };

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    IOInterface() : pTask(0) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~IOInterface()
    {
        if (pTask)
            delete pTask;
    }
    Task* pTask;                    // 04. Name src: inferred
};

#endif

#endif
