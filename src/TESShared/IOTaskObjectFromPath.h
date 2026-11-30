// File src: inferred.
#ifndef TESSHARED_IOTASKOBJECTFROMPATH_H
#define TESSHARED_IOTASKOBJECTFROMPATH_H

#include "OblivionVersion.h"

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/TESTerrainLODQuad.h" // BackgroundTask (the 1.0 IOTask)
#include <string.h>

// Type location src: inferred.
// CLASS IOTaskObjectFromPath. Name src: EXE
template <class T>
class IOTaskObjectFromPath : public BackgroundTask
{
public:
    // Name & args src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043B830 PC1.0 0x0043B850 XB1.0 ?.
    IOTaskObjectFromPath() : pResult(0) {}
    // Name & args src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043B620 PC1.0 0x0043B640 XB1.0 ?.
    virtual ~IOTaskObjectFromPath() {}
    // Name & args src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043B690 PC1.0 0x0043B6B0 XB1.0 ?.
    virtual void Run() { pResult = T::Create(acPath); }
    static T* Execute(const char* apPath);

    UInt32 pad14;            // 14. Name src: inferred
    T* pResult;                // 18. Name src: inferred
    char acPath[0x100];        // 1C. Name src: inferred
    BSCriticalSection kLock;   // 180. Name src: inferred
};

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043E3B0 PC1.0 0x0043E3C0 XB1.0 ?.
template <class T>
T* IOTaskObjectFromPath<T>::Execute(const char* apPath)
{
    static IOTaskObjectFromPath<T> kTask;
    if (BackgroundTaskManager::Get()->IsQueueThread())
        return T::Create(apPath);
    kTask.kLock.Enter("na");
    strncpy(kTask.acPath, apPath, 0x100);
    BackgroundTaskManager::Get()->AddTask(&kTask);
    kTask.WaitFinished();
    T* pResult = kTask.pResult;
    kTask.kLock.Leave();
    return pResult;
}
#endif

#endif
