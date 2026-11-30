// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.inl).
// Inline functions of NiParallelUpdateTaskManager.h; included at its end, like Gamebryo's NiParallelUpdateTaskManager.inl.

// Waits for the update thread to release the renderer; past the timeout, particle
// updates are suppressed and the wait blocks (NiParallelUpdateTaskManager.inl).
// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00404D60 XB1.2.1 0x8211B3D8 PC1.2 0x00404D70 PC1.1 0x00404530 PC1.0 0x004044A0 XB1.0 ?.
inline int NiParallelUpdateTaskManager::WaitRenderSema(UInt32 aiTime)
{
    if (ms_pkManager)
    {
        NiSemaphore* pSema = &ms_pkManager->m_kRenderSema;
        if (WaitForSingleObject(pSema->m_hSemaphore, aiTime) == WAIT_TIMEOUT
            || InterlockedDecrement(&pSema->m_iCount) == 1)
        {
            bEnd = true;
            pSema = &ms_pkManager->m_kRenderSema;
            pSema->Wait();
        }
        return 0;
    }
    return 0;
}
