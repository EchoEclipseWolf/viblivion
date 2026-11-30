// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/TallGrassShaderProperty.h).
#ifndef TESSHARED_TALLGRASSSHADERPROPERTY_H
#define TESSHARED_TALLGRASSSHADERPROPERTY_H

#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/ModelLoader.h"
#include "Types.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/TESTerrainLODQuad.h" // BackgroundTask (the 1.0 IOTask)
#endif

// CLASS GrassLoadTask. Name src: EXE
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// WaitAndComplete and closes the semaphore).
class GrassLoadTask : public BackgroundTask
#else
class GrassLoadTask : public QueuedFileEntry
#endif
{
public:
    GrassLoadTask(const char* apFileName);
    // Loads the grass model into the stream.
    virtual void Run();                                 // 01
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    virtual ~GrassLoadTask();
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    virtual bool GetDescription(char* apDescription);        // 04
#endif

    // Returns the first loaded top object.
    NiPointer<NiObject> GetLoadedObject();

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Name src: inferred
    char acPre12Path[0x208];      // 14. Name src: inferred
#endif
    BSStream kStream;               // 28 (1.0/1.1: 21C). Name src: inferred
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
public:
    virtual void Finish();
    virtual UInt8 GetFileIndex();                       // 0B
#endif
};

extern UInt32 g_uiGrassGeometryCount;
extern SInt32 g_iShaderVertexUsed;

#endif
