// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/SkyTextureManager.h).
#ifndef TESSHARED_SKYTEXTUREMANAGER_H
#define TESSHARED_SKYTEXTUREMANAGER_H

#include "TESShared/ModelLoader.h"
#include "Types.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESWeather.h"

class NiAVObject;
class NiTexturingProperty;

// Called with the loaded texturing property once the task is post-processed.
typedef void (*SkyTaskCallback)(NiTexturingProperty* apProperty);

// Queues sky texture loads. Only the queueing call is known.
// Type location src: OR PDB.
// CLASS SkyTextureManager. Name src: OR PDB
class SkyTextureManager
{
public:
    // Queues a texture load for a node. 1.2 does not use this.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00544160 XB1.2.1 ? PC1.2 0x005441D0 PC1.1 0x005386E0 PC1.0 0x00538D60 XB1.0 ?.
    void LoadTextureInBackground(NiAVObject* apNode, const char* apFileName, SkyTaskCallback apCallback, bool abHide);

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: deletes the queued tasks. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005384F0 PC1.0 0x0062FC50 XB1.0 ?.
    ~SkyTextureManager();
    // 1.0/1.1: deletes the finished tasks at the head of the queue. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0062FA20 PC1.0 0x00538B80 XB1.0 ?.
    void Update();

    BSSimpleList<class BackgroundTask*> kTaskList; // 00 queued texture tasks. Name src: inferred
#else
    UInt32 pad00;                   // 00. Name src: inferred
#endif
};

// Loads a sky texture in the background and attaches it to a node.
// Type location src: OR PDB.
// CLASS SkyTask. Name src: EXE
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.2 change: sky tasks are queued file entries instead of background tasks.
// Type location src: OR PDB.
class SkyTask : public BackgroundTask
{
public:
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x005385D0 PC1.0 F0x00538C50 XB1.0 ?.
    SkyTask(NiAVObject* apNode, const char* apFileName, SkyTaskCallback apCallback, bool abHide);
    // Name src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005383B0 PC1.0 0x00538A40 XB1.0 ?.
    virtual void Run();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00538550 PC1.0 F0x00538BD0 XB1.0 ?.
    virtual void Finish();
    // Implicit destructor.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00538780 PC1.0 F0x00538E00 XB1.0 ?.

private:
    BSStringT<char> kFileName;                          // 14. Name src: inferred
    NiPointer<NiAVObject> spTexturedObject;             // 1C. Name src: OR PDB
    NiPointer<NiTexturingProperty> spTexturingProperty; // 20. Name src: OR PDB
    SkyTaskCallback CallbackFunction;                   // 24. Name src: OR PDB
    bool bCullUntilLoaded;                              // 28. Name src: OR PDB
};
#else
// Type location src: OR PDB.
class SkyTask : public QueuedFileEntry
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual UInt8 GetFileIndex() { return 0; }
    // FUNCTION PC1.2.1 0x00543E40 XB1.2.1 0x82298D20 PC1.2 0x00543EB0 PC1.1 0x005385D0 PC1.0 0x00538C50 XB1.0 ?.
    SkyTask(NiAVObject* apNode, const char* apFileName, SkyTaskCallback apCallback, bool abHide);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00543F90 XB1.2.1 0x82298ED0 PC1.2 0x00544000 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Run();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00544260 XB1.2.1 ? PC1.2 0x005442D0 PC1.1 0x00538550 PC1.0 0x00538BD0 XB1.0 ?.
    virtual void Finish();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00543E20 XB1.2.1 0x822990E8 PC1.2 0x00543E90 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetDescription(char* apDescription);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005440E0 XB1.2.1 0x82299048 PC1.2 0x00544150 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void PostProcess();

private:
    NiPointer<NiAVObject> spTexturedObject;               // 28. Name src: OR PDB
    NiPointer<NiTexturingProperty> spTexturingProperty;   // 2C. Name src: OR PDB
    SkyTaskCallback CallbackFunction;                  // 30. Name src: OR PDB
    bool bCullUntilLoaded;                                // 34 Name src: OR PDB
public:
    UInt8 pad35[3];                             // 35. Name src: inferred
};
#endif

#endif
