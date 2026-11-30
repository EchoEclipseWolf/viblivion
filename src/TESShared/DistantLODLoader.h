// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/DistantLODLoader.h).
#ifndef TESSHARED_DISTANTLODLOADER_H
#define TESSHARED_DISTANTLODLOADER_H

#include "OblivionVersion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "TESShared/GridDistant.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/ThreadSafeStructures.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/IOInterface.h"
#endif
#include "Types.h"

class TESBoundObject;

// Distant 3D of one object type: three float tables.
// Type location src: inferred.
// CLASS DISTANT_3D_DATA. Name src: OR PDB
struct DISTANT_3D_DATA
{
    // FUNCTION PC1.2.1 0x004CC7C0 XB1.2.1 0x8220FEE0 PC1.2 0x004CC7E0 PC1.1 0x004C5070 PC1.0 0x004C5110 XB1.0 ?.
    DISTANT_3D_DATA();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~DISTANT_3D_DATA();

    NiTArray<float> Rotations;        // 00. Name src: OR PDB
    NiTArray<float> Locations;        // 10. Name src: OR PDB
    NiTArray<float> Colors;        // 20. Name src: OR PDB
    UInt32 iCount;                 // 30 entries per table. Name src: OR PDB
};

template <>
NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>::~NiTPointerMap();

// Cell LOD data being loaded.
// Type location src: OR PDB.
// CLASS DISTANT_LOD_DATA. Name src: OR PDB
struct DISTANT_LOD_DATA
{
    // FUNCTION PC1.2.1 0x004BCE00 XB1.2.1 ? PC1.2 0x004BCB20 PC1.1 0x004B4260 PC1.0 0x004B43A0 XB1.0 ?.
    DISTANT_LOD_DATA();
    // FUNCTION PC1.2.1 0x004BD230 XB1.2.1 0x821F0FF8 PC1.2 0x004BCED0 PC1.1 0x004B4340 PC1.0 0x004B4480 XB1.0 ?.
    ~DISTANT_LOD_DATA();

    SInt32 iX;                      // 00. Name src: OR PDB
    SInt32 iY;                      // 04. Name src: OR PDB
    class TESWorldSpace* pWorld;    // 08. Name src: OR PDB
    NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*> DataMap; // 0C. Name src: OR PDB
    NiPointer<NiNode> spInstanceNode; // 1C. Name src: OR PDB
    NiPointer<NiNode> spFullNode;   // 20. Name src: OR PDB
    GridDistant::LoadType iWhatToLoad; // 24. Name src: OR PDB
    bool bDone;                     // 28. Name src: OR PDB
};

class DistantLODLoader;

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// ---- 1.0/1.1: single-task IOInterface loader (pre-1.2 IO system) ----

// 1.0 RTTI DistantLODLoaderTask: loads the current cell's distant LOD.
// Type location src: OR PDB.
// CLASS DistantLODLoaderTask. Name src: EXE
class DistantLODLoaderTask : public IOInterface<DISTANT_LOD_DATA*>::Task
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B3A30 PC1.0 0x004B3B70 XB1.0 ?.
    DistantLODLoaderTask(IOInterface<DISTANT_LOD_DATA*>* apOwner);
    virtual void Run();
};

// 1.0/1.1 distant LOD loader: one queued cell map per priority.
// Type location src: OR PDB.
// CLASS DistantLODLoader. Name src: OR PDB
class DistantLODLoader : public IOInterface<DISTANT_LOD_DATA*>
{
    friend class TESSaveLoadGame;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BDCD0 XB1.2.1 0x821F1160 PC1.2 0x004BD9D0 PC1.1 0x004B49C0 PC1.0 0x004B4B00 XB1.0 ?.
    static void Initialize();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum DISTANT_LOD_PRIORITY
    {
        PRIORITY_HIGH = 0,
        PRIORITY_MID = 1,
        PRIORITY_LOW = 2,
        PRIORITY_COUNT = 3,
    };
    DistantLODLoader();
    // Deletes the distant LOD loader.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BDD40 XB1.2.1 0x821F11E0 PC1.2 0x004BDA40 PC1.1 0x004B3970 PC1.0 0x004B3AB0 XB1.0 ?.
    static void Release();
    // FUNCTION PC1.2.1 0x004BDC50 XB1.2.1 0x821F1B98 PC1.2 0x004BD950 PC1.1 0x004B4B00 PC1.0 0x004B4C40 XB1.0 ?.
    virtual ~DistantLODLoader();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BCEF0 XB1.2.1 0x821F1770 PC1.2 0x004BCC10 PC1.1 0x004B3F30 PC1.0 0x004B4070 XB1.0 ?.
    void AttachLoadedCell(DISTANT_LOD_DATA* apCellData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LoadCellLODData(DISTANT_LOD_DATA* apData);
    // Drops the cell from every queued map.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B3BE0 PC1.0 0x004B3D20 XB1.0 ?.
    void RemoveCell(DISTANT_LOD_DATA* apCellData);
    // Starts the task on the first valid queued cell when none is loading.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4080 PC1.0 0x004B41C0 XB1.0 ?.
    void StartNextTask();
    // Finishes the current cell once its task is done, then starts the next one.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B46D0 PC1.0 0x004B4810 XB1.0 ?.
    void PostProcessFinishedTasks();
    // Waits for the current cell's task and finishes the cell.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4770 PC1.0 0x004B48B0 XB1.0 ?.
    void CancelCurrentTask();
    // Loads and attaches every queued cell on the calling thread.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B47F0 PC1.0 0x004B4930 XB1.0 ?.
    void LoadAllQueuedCells();
protected:
    void ClearData();
public:
    // Calls ClearData.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BD980 XB1.2.1 ? PC1.2 0x004BD6C0 PC1.1 0x004B4AF0 PC1.0 0x004B4C30 XB1.0 ?.
    void CancelAllCellLoads();
    void CancelCellLoad(SInt32 aiCellX, SInt32 aiCellY);
    // Whether a load is queued for the cell.
    bool CellIsQueued(SInt32 aiX, SInt32 aiY);
    // Draws the debug text lines of the queued loads.
    void DisplayBackgroundDistantLODLoadDebugText(SInt32 aiLineHeight, SInt32* apX, SInt32* apY);
    // Queues the distant LOD load of a cell unless one is already queued.
    void QueueCellLoad(class TESWorldSpace* apWorld, SInt32 aiCellX, SInt32 aiCellY, NiNode* apInstanceNode, NiNode* apFullNode,
        DistantLODLoader::DISTANT_LOD_PRIORITY aePriority, GridDistant::LoadType aiWhatToLoad);

protected:
    NiTPointerMap<UInt32, DISTANT_LOD_DATA*> QueuedCellMap[3]; // 08 per priority. Name src: OR PDB
    DISTANT_LOD_DATA* pCurrentCellData;                         // 38. Name src: inferred
};
#else
// Type location src: OR PDB.
// CLASS DistantLODLoaderTask. Name src: EXE
class DistantLODLoaderTask : public QueuedFileEntry
{
public:
    // FUNCTION PC1.2.1 0x004BCA90 XB1.2.1 ? PC1.2 0x004BC7D0 PC1.1 - PC1.0 - XB1.0 -.
    DistantLODLoaderTask(IO_TASK_PRIORITY aePriority, DistantLODLoader* apLoader, DISTANT_LOD_DATA* apData);
    // FUNCTION PC1.2.1 0x004BCAC0 XB1.2.1 ? PC1.2 0x004BC800 PC1.1 - PC1.0 - XB1.0 -.
    DistantLODLoaderTask(char* apFileName, IO_TASK_PRIORITY aePriority, DistantLODLoader* apLoader, DISTANT_LOD_DATA* apData);
    // FUNCTION PC1.2.1 0x004BD6E0 XB1.2.1 ? PC1.2 0x004BD4D0 PC1.1 0x004B3AA0 PC1.0 0x004B3BE0 XB1.0 -.
    virtual ~DistantLODLoaderTask();
    virtual void Run();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BCCB0 XB1.2.1 0x821F0F08 PC1.2 0x004BC9D0 PC1.1 - PC1.0 - XB1.0 -.
    virtual void Cancel(bool abFinished);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BD1F0 XB1.2.1 0x821F0E88 PC1.2 0x004BCE90 PC1.1 - PC1.0 - XB1.0 -.
    virtual void PostProcess();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BCB40 XB1.2.1 0x821F0F98 PC1.2 0x004BC880 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool GetDescription(char* apDescription);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BCD50 XB1.2.1 0x821F0FD8 PC1.2 F0x004BCA70 PC1.1 - PC1.0 - XB1.0 -.
    virtual UInt8 GetFileIndex();

private:
    DistantLODLoader* pLoader;          // 28. Name src: OR PDB
    DISTANT_LOD_DATA* pDistantLODData;  // 2C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BD750 XB1.2.1 ? PC1.2 F0x004BD540 PC1.1 - PC1.0 - XB1.0 -.
    virtual void Finish();
};

// Map of the queued distant LOD loads.
// Type location src: OR PDB.
// CLASS DistantLODLoader. Name src: OR PDB
class DistantLODLoader
{
    friend class TESSaveLoadGame;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BDCD0 XB1.2.1 0x821F1160 PC1.2 0x004BD9D0 PC1.1 0x004B49C0 PC1.0 0x004B4B00 XB1.0 ?.
    static void Initialize();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum DISTANT_LOD_PRIORITY
    {
        PRIORITY_HIGH = 0,
        PRIORITY_MID = 1,
        PRIORITY_LOW = 2,
        PRIORITY_COUNT = 3,
    };
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    DistantLODLoader() : QueuedCellMap(2, 0x25, 0xC) {}
    // Deletes the distant LOD loader.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BDD40 XB1.2.1 0x821F11E0 PC1.2 0x004BDA40 PC1.1 0x004B3970 PC1.0 0x004B3AB0 XB1.0 ?.
    static void Release();
    // FUNCTION PC1.2.1 0x004BDC50 XB1.2.1 0x821F1B98 PC1.2 0x004BD950 PC1.1 0x004B4B00 PC1.0 0x004B4C40 XB1.0 ?.
    ~DistantLODLoader();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BCEF0 XB1.2.1 0x821F1770 PC1.2 0x004BCC10 PC1.1 0x004B3F30 PC1.0 0x004B4070 XB1.0 ?.
    void AttachLoadedCell(DISTANT_LOD_DATA* apCellData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    void RemoveCell(SInt32 aiX, SInt32 aiY);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    void LoadCellLODData(DISTANT_LOD_DATA* apData, BSFile* apFile);
protected:
    void ClearData();
public:
    // Calls ClearData.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BD980 XB1.2.1 ? PC1.2 0x004BD6C0 PC1.1 0x004B4AF0 PC1.0 0x004B4C30 XB1.0 ?.
    void CancelAllCellLoads();
    void CancelCellLoad(SInt32 aiCellX, SInt32 aiCellY);
    // Whether a load task is queued for the cell.
    bool CellIsQueued(SInt32 aiX, SInt32 aiY);
    // Draws the debug text lines of the queued loads.
    void DisplayBackgroundDistantLODLoadDebugText(SInt32 aiLineHeight, SInt32* apX, SInt32* apY);
    // Queues the distant LOD load of a cell unless one is already queued.
    void QueueCellLoad(class TESWorldSpace* apWorld, SInt32 aiCellX, SInt32 aiCellY, NiNode* apInstanceNode, NiNode* apFullNode,
        DistantLODLoader::DISTANT_LOD_PRIORITY aePriority, GridDistant::LoadType aiWhatToLoad);

protected:
    LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask> > QueuedCellMap; // 00. Name src: OR PDB
};
#endif

// GLOBAL PC1.2.1 0x00B35B8C XB1.2.1 0x82AF13FC PC1.2 0x00B35B8C PC1.1 0x00AF2E80 PC1.0 0x00ADAD80 XB1.0 ?. Name src: OR PDB
extern DistantLODLoader* pDistantLODLoader;

#endif
