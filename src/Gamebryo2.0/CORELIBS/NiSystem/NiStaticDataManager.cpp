// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystemSDM.h"

unsigned int NiStaticDataManager::ms_uiNumLibraries = 0;
NiStaticDataManager::InitFunction
    NiStaticDataManager::ms_pfnRootInitFunction = 0;
NiStaticDataManager::ShutdownFunction
    NiStaticDataManager::ms_pfnRootShutdownFunction = 0;
NiStaticDataManager::InitFunction
    NiStaticDataManager::ms_apfnInitFunctions[NI_NUM_LIBRARIES];
NiStaticDataManager::ShutdownFunction
    NiStaticDataManager::ms_apfnShutdownFunctions[NI_NUM_LIBRARIES];

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00747BA0 XB1.2.1 0x8263D910 PC1.2 0x008C4990 PC1.1 0x00705CB0 PC1.0 0x00705F40 XB1.0 ?.
void NiStaticDataManager::Init()
{
    NiSystemSDM::Init();
    if (ms_pfnRootInitFunction)
        ms_pfnRootInitFunction();

    for (unsigned int ui = 0; ui < ms_uiNumLibraries; ui++)
    {
        (*ms_apfnInitFunctions[ui])();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00747BE0 XB1.2.1 ? PC1.2 0x008C49D0 PC1.1 0x00705CF0 PC1.0 0x00705F80 XB1.0 ?.
void NiStaticDataManager::Shutdown()
{
    for (unsigned int ui = 0; ui < ms_uiNumLibraries; ui++)
    {
        (*ms_apfnShutdownFunctions[ui])();
    }

    if (ms_pfnRootShutdownFunction)
        ms_pfnRootShutdownFunction();
    NiSystemSDM::Shutdown();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00747C20 XB1.2.1 ? PC1.2 0x008C4A10 PC1.1 0x00705D30 PC1.0 0x00705FC0 XB1.0 ?.
void NiStaticDataManager::SetRootLibrary(InitFunction pfnInit,
    ShutdownFunction pfnShutdown)
{
    ms_pfnRootInitFunction = pfnInit;
    ms_pfnRootShutdownFunction = pfnShutdown;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00747C40 XB1.2.1 ? PC1.2 0x008C4A30 PC1.1 0x00705D50 PC1.0 0x00705FE0 XB1.0 ?.
void NiStaticDataManager::AddLibrary(InitFunction pfnInit, ShutdownFunction pfnShutdown)
{
    assert(ms_uiNumLibraries < NI_NUM_LIBRARIES); 
    ms_apfnInitFunctions[ms_uiNumLibraries] = pfnInit; 
    ms_apfnShutdownFunctions[ms_uiNumLibraries] = pfnShutdown; 
    ms_uiNumLibraries++; 
}
