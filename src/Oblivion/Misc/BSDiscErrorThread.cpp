// File src: FNV PDB (d:/_fallout3/platforms/common/code/fallout shared/bsdiscerrorthread.cpp).
// thread that owns the D3D device keeps presenting frames.
#include "TESShared/MessageHandler.h"
#include "TESShared/BSThread.h"
#include "TESShared/Renderer.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "BSShader/BSRenderedTexture.h"

#ifdef XENON
#include "Gamebryo2.0/CORELIBS/NiXenonRenderer/NiXenonRenderer.h"
extern bool g_bDeviceShared;

// Name src: FNV PDB
// Type location src: FNV PDB.
class BSDiscErrorThread : public BSThread
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    BSDiscErrorThread(bool abDeviceShared) : bDeviceShared(abDeviceShared) {}
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821A8450 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual UInt32 __stdcall BSThreadProc(void* argument);

    bool bDeviceShared;  // 1C. Name src: inferred
};

// Presents frames while the error UI is up, for a device shared with the loading screen thread.
// Name src: inferred.
// Type location src: inferred.
class BSDiscErrorPresentThread : public BSThread
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    BSDiscErrorPresentThread() { bPresented = false; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821A8520 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual UInt32 __stdcall BSThreadProc(void* argument);

    bool bPresented;  // 1C set once a frame went out. Name src: inferred
};

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821A8450 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 __stdcall BSDiscErrorThread::BSThreadProc(void* argument)
{
    if (bDeviceShared)
    {
        static BSDiscErrorPresentThread* spPresentThread = new BSDiscErrorPresentThread;
        spPresentThread->BSInitializeThread();
        while (!spPresentThread->bPresented)
            Sleep(10);
    }
    Sleep(100);
    XShowDirtyDiscErrorUI(0);
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821A8520 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 __stdcall BSDiscErrorPresentThread::BSThreadProc(void* argument)
{
    NiXenonRenderer* pRenderer = NiXenonRenderer::GetRenderer();
    if (!pRenderer->QOwningThread())
        pRenderer->AcquireThreadOwnership();
    for (;;)
    {
        SetDeviceThreadMode(3);
        BSRenderedTexture::Start(7, 0);
        EndAndDisplayFrame();
        bPresented = true;
        Sleep(10);
    }
}

// NiFile's read error callback: stops the intro movies, then shows the error and never returns.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821A85F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void BSDiscReadErrorFunction()
{
    DWORD uiThread = GetCurrentThreadId();
    NiXenonRenderer* pRenderer = (NiXenonRenderer*)(NiRenderer*)Renderer::GetNIRenderer();
    bool bOwner = false;
    bool bDeviceShared = false;
    DWORD uiOwner = 0;
    if (MoviePlayer::GetPlaying())
    {
        if (MoviePlayer::GetPlayingSequence())
        {
            MoviePlayer::StopSequence();
            while (MoviePlayer::GetPlayingSequence())
                Sleep(1);
            NiXenonRenderer* pXenon = NiXenonRenderer::GetRenderer();
            if (!pXenon->QOwningThread())
                pXenon->AcquireThreadOwnership();
        }
        else
            MoviePlayer::Pause();
    }
    if (pRenderer)
        uiOwner = pRenderer->QOwningThread();
    if (uiThread == uiOwner)
        bOwner = true;
    if (g_bDeviceShared)
        bDeviceShared = true;
    static BSDiscErrorThread* spErrorThread = new BSDiscErrorThread(bDeviceShared);
    spErrorThread->BSInitializeThread();
    if (bOwner)
    {
        for (;;)
        {
            SetDeviceThreadMode(3);
            BSRenderedTexture::Start(7, 0);
            EndAndDisplayFrame();
            Sleep(10);
        }
    }
    for (;;)
        Sleep(10);
}
#endif
