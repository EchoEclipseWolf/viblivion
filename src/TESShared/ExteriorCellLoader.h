// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ExteriorCellLoader.h).
#ifndef TESSHARED_EXTERIORCELLLOADER_H
#define TESSHARED_EXTERIORCELLLOADER_H

#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/IOInterface.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#endif

class TESWorldSpace;
class TESObjectCELL;

// Exterior cell queued for loading.
// Type location src: inferred.
// CLASS EXTERIOR_CELL_DATA. Name src: OR PDB
struct EXTERIOR_CELL_DATA
{
    SInt32 iX;                                  // 00. Name src: OR PDB
    SInt32 iY;                                  // 04. Name src: OR PDB
    TESWorldSpace* pWorld;                      // 08. Name src: OR PDB
    TESObjectCELL* pCell;                       // 0C. Name src: OR PDB
    bool bDone;                                 // 10. Name src: OR PDB
};

class ExteriorCellLoader;

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1: one reusable task loads the current queued cell (IOInterface, pre-1.2 only).
// Type location src: FNV PDB.
// CLASS ExteriorCellLoaderTask. Name src: EXE
class ExteriorCellLoaderTask : public IOInterface<EXTERIOR_CELL_DATA*>::Task
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ExteriorCellLoaderTask(IOInterface<EXTERIOR_CELL_DATA*>* apOwner) : IOInterface<EXTERIOR_CELL_DATA*>::Task(apOwner), uiReserved1C(0) {}
    virtual void Run();
    EXTERIOR_CELL_DATA* GetCellData();

    UInt32 uiReserved1C;                 // 1C. Name src: inferred
};

// Type location src: OR PDB.
// CLASS ExteriorCellLoader. Name src: EXE
class ExteriorCellLoader : public IOInterface<EXTERIOR_CELL_DATA*>
{
    friend class TESSaveLoadGame;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BE8A0 XB1.2.1 ? PC1.2 0x004BE810 PC1.1 0x004B55C0 PC1.0 0x004B5700 XB1.0 ?.
    static void Initialize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BE910 XB1.2.1 ? PC1.2 0x004BE880 PC1.1 0x004B4BA0 PC1.0 0x004B4CE0 XB1.0 ?.
    static void Release();
    ExteriorCellLoader();
    // FUNCTION PC1.2.1 0x004BE820 XB1.2.1 ? PC1.2 0x004BE790 PC1.1 0x004B5550 PC1.0 0x004B5690 XB1.0 ?.
    virtual ~ExteriorCellLoader();
    // Loads the cell. Name src: OR PDB
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004BDF20 XB1.2.1 0x821F2528 PC1.2 0x004BDC20 PC1.1 0x004B4BC0 PC1.0 0x004B4D00 XB1.0 ?.
    void LoadCellData(EXTERIOR_CELL_DATA* apCellData);
    // Starts the background task on the next queued cell when it is idle. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B5310 PC1.0 0x004B5450 XB1.0 ?.
    void StartNextTask();
    // Adds the finished cell to the TES buffer. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4CD0 PC1.0 0x004B4E10 XB1.0 ?.
    void AddCellToBuffer(TESObjectCELL* apCell);
    // Waits for the current cell load, then drops it. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4E00 PC1.0 0x004B4F40 XB1.0 ?.
    void CancelCurrentTask();
    void PostProcessFinishedTasks();
protected:
    void ClearData();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BE5A0 XB1.2.1 ? PC1.2 0x004BE4D0 PC1.1 0x004B5300 PC1.0 0x004B5440 XB1.0 ?.
    void CancelAllCellLoads();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BE330 XB1.2.1 0x821F21E0 PC1.2 0x004BE140 PC1.1 - PC1.0 - XB1.0 -.
    void CancelGrid(SInt32 aiCenterX, SInt32 aiCenterY);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    bool CellIsQueued(SInt32 aiCellX, SInt32 aiCellY);
    void QueueCellLoad(TESWorldSpace* apWorld, SInt32 aiCellX, SInt32 aiCellY);
    void DisplayBackgroundExteriorLoadDebugText(SInt32 aiLineHeight, SInt32* apY, SInt32* apX);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BDDA0 XB1.2.1 ? PC1.2 F0x00437A00 PC1.1 - PC1.0 - XB1.0 -.
    UInt32 QueuedCellCount();

protected:
    friend class ExteriorCellLoaderTask;
    NiTPointerMap<UInt32, EXTERIOR_CELL_DATA*> QueuedCellMap; // 08. Name src: inferred
    EXTERIOR_CELL_DATA* pCurrentCellData;                     // 18. Name src: inferred
};
#else
// Type location src: FNV PDB.
// CLASS ExteriorCellLoaderTask. Name src: EXE
class ExteriorCellLoaderTask : public IOTask
{
public:
    // FUNCTION PC1.2.1 0x004BE040 XB1.2.1 ? PC1.2 0x004BDDF0 PC1.1 - PC1.0 - XB1.0 -.
    ExteriorCellLoaderTask(ExteriorCellLoader* apLoader, EXTERIOR_CELL_DATA* apCellData);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    virtual ~ExteriorCellLoaderTask() { operator delete(pCellData); }

    virtual void Run();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BD750 XB1.2.1 0x821F1ED0 PC1.2 0x004BD540 PC1.1 - PC1.0 - XB1.0 -.
    virtual void Finish();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BDDF0 XB1.2.1 0x821F1ED8 PC1.2 0x004BDAF0 PC1.1 - PC1.0 - XB1.0 -.
    virtual void PostProcess();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BDE50 XB1.2.1 0x821F1FA0 PC1.2 0x004BDB50 PC1.1 - PC1.0 - XB1.0 -.
    virtual void Cancel(bool abWait);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004BDD70 XB1.2.1 0x821F1FD0 PC1.2 0x004BDA70 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool GetDescription(char* apDescription);

private:
    ExteriorCellLoader* pLoader;          // 18. Name src: OR PDB
    // Description of the cell to load, owned by the task.
    EXTERIOR_CELL_DATA* pCellData;                          // 1C. Name src: OR PDB
public:
    EXTERIOR_CELL_DATA* GetCellData();
};

// Map of the queued exterior cell loads.
// Type location src: OR PDB.
// CLASS ExteriorCellLoader. Name src: OR PDB
class ExteriorCellLoader
{
    friend class TESSaveLoadGame;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BE8A0 XB1.2.1 ? PC1.2 0x004BE810 PC1.1 0x004B55C0 PC1.0 0x004B5700 XB1.0 ?.
    static void Initialize();
    // Loads the cell. Name src: OR PDB
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004BDF20 XB1.2.1 0x821F2528 PC1.2 0x004BDC20 PC1.1 0x004B4BC0 PC1.0 0x004B4D00 XB1.0 ?.
    void LoadCellData(EXTERIOR_CELL_DATA* apCellData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    ExteriorCellLoader() : QueuedCellMap(2, 0x25, 0xC) {}
    // Deletes the exterior cell loader.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BE910 XB1.2.1 ? PC1.2 0x004BE880 PC1.1 0x004B4BA0 PC1.0 0x004B4CE0 XB1.0 ?.
    static void Release();
    // FUNCTION PC1.2.1 0x004BE820 XB1.2.1 ? PC1.2 0x004BE790 PC1.1 0x004B5550 PC1.0 0x004B5690 XB1.0 ?.
    ~ExteriorCellLoader();
    void PostProcessFinishedTasks();
protected:
    void ClearData();
public:
    // Calls ClearData.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BE5A0 XB1.2.1 ? PC1.2 0x004BE4D0 PC1.1 0x004B5300 PC1.0 0x004B5440 XB1.0 ?.
    void CancelAllCellLoads();
    // Cancels the queued loads of the cells of a grid around a cell.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BE330 XB1.2.1 0x821F21E0 PC1.2 0x004BE140 PC1.1 - PC1.0 - XB1.0 -.
    void CancelGrid(SInt32 aiCenterX, SInt32 aiCenterY);
    // Whether a load task is queued for the cell coordinates (shared with DistantLODLoader).
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    bool CellIsQueued(SInt32 aiCellX, SInt32 aiCellY);
    // Queues the load of an exterior cell unless it is already loaded or queued.
    void QueueCellLoad(TESWorldSpace* apWorld, SInt32 aiCellX, SInt32 aiCellY);
    // Draws the debug text lines of the queued loads.
    void DisplayBackgroundExteriorLoadDebugText(SInt32 aiLineHeight, SInt32* apY, SInt32* apX);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BDDA0 XB1.2.1 ? PC1.2 F0x00437A00 PC1.1 - PC1.0 - XB1.0 -.
    UInt32 QueuedCellCount();

protected:
    friend class ExteriorCellLoaderTask;
    LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask> > QueuedCellMap; // 00. Name src: OR PDB
};
#endif

// GLOBAL PC1.2.1 0x00B35B90 XB1.2.1 0x82AF1400 PC1.2 0x00B35B90 PC1.1 0x00AF3000 PC1.0 0x00ADAF00 XB1.0 ?. Name src: OR PDB
extern ExteriorCellLoader* pExteriorCellLoader;


#endif
