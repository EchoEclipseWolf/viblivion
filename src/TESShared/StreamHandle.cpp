// File src: inferred.
// 1.0/1.1 stack stream handle and its background stream task.
#include "OblivionVersion.h"

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/ModelLoader.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/IOTaskObjectFromPath.h"
#include "TESShared/BSTexturePalette.h"
#include "BSShared/BSStream.h"
#include <string.h>
#include <windows.h>

// 1.0/1.1 stream the stack handle loads into. Name src: EXE
// Type location src: inferred.
// CLASS StreamHelper. Name src: EXE
class StreamHelper : public BSStream
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    StreamHelper() { bLoaded = false; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~StreamHelper() {}
    // Creates a stream and loads the file into it. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043A0B0 PC1.0 0x0043A100 XB1.0 ?.
    static StreamHelper* Create(const char* apPath);

    bool bLoaded; // 490. Name src: inferred
};

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043A0B0 PC1.0 0x0043A100 XB1.0 ?.
StreamHelper* StreamHelper::Create(const char* apPath)
{
    StreamHelper* pStream = new StreamHelper;
    if (pStream)
    {
        pStream->SetTexturePalette(spTexturePalette);
        pStream->bLoaded = pStream->Load(apPath);
    }
    return pStream;
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043A040 PC1.0 0x0043A090 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439FB0 PC1.0 0x0043A000 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043A180 PC1.0 0x0043A1D0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043A1A0 PC1.0 0x0043A1F0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x0043A020 PC1.0 F0x0043A070 XB1.0 ?.
template class IOTaskObjectFromPath<StreamHelper>;
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043A170 PC1.0 0x0043A1C0 XB1.0 ? StreamHelper::~StreamHelper.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043A150 PC1.0 0x0043A1A0 XB1.0 ? StreamHelper::`scalar deleting destructor'.

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439F70 PC1.0 0x00439FC0 XB1.0 ?.
StreamHandle::StreamHandle()
{
    bLoaded = false;
    UInt32 uiThreadID = BackgroundTaskManager::Get()->GetThreadID();
    bMainThread = GetCurrentThreadId() == uiThreadID;
    pStream = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439FA0 PC1.0 0x00439FF0 XB1.0 ?.
StreamHandle::~StreamHandle()
{
    delete pStream;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043A290 PC1.0 0x0043A2E0 XB1.0 ?.
bool StreamHandle::Load(const char* apFileName, UInt32 auiFlags)
{
    bool bResult = false;
    if (!bLoaded)
    {
        bLoaded = true;
        StreamHelper* pHelper = IOTaskObjectFromPath<StreamHelper>::Execute(apFileName);
        if (pHelper)
        {
            bResult = pHelper->bLoaded;
            pStream = pHelper;
        }
    }
    return bResult;
}
#endif
