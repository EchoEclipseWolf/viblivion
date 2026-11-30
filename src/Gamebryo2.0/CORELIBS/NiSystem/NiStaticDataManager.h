// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h).
#ifndef GAMEBRYO_NISTATICDATAMANAGER_H
#define GAMEBRYO_NISTATICDATAMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSDMMacros.h"

#define NI_NUM_LIBRARIES 16

// Type location src: OR PDB.
// CLASS NiStaticDataManager. Name src: Gamebryo 1.2.2.6
class NiStaticDataManager
{
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00747BA0 XB1.2.1 0x8263D910 PC1.2 0x008C4990 PC1.1 0x00705CB0 PC1.0 0x00705F40 XB1.0 ?.
    static void Init();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00747BE0 XB1.2.1 ? PC1.2 0x008C49D0 PC1.1 0x00705CF0 PC1.0 0x00705F80 XB1.0 ?.
    static void Shutdown();

    typedef void (*InitFunction)(void);
    typedef void (*ShutdownFunction)(void);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00747C20 XB1.2.1 ? PC1.2 0x008C4A10 PC1.1 0x00705D30 PC1.0 0x00705FC0 XB1.0 ?.
    static void SetRootLibrary(InitFunction pfnInit,
        ShutdownFunction pfnShutdown);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00747C40 XB1.2.1 ? PC1.2 0x008C4A30 PC1.1 0x00705D50 PC1.0 0x00705FE0 XB1.0 ?.
    static void AddLibrary(InitFunction pfnInit, ShutdownFunction pfnShutdown);

private:
    // GLOBAL PC1.2.1 0x00B403BC XB1.2.1 ? PC1.2 0x00BA4074 PC1.1 0x00B621AC PC1.0 0x00B4852C XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static InitFunction ms_pfnRootInitFunction;
    // GLOBAL PC1.2.1 0x00B403C0 XB1.2.1 ? PC1.2 0x00BA4078 PC1.1 0x00B621B0 PC1.0 0x00B48530 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static ShutdownFunction ms_pfnRootShutdownFunction;
    // GLOBAL PC1.2.1 0x00B40378 XB1.2.1 ? PC1.2 0x00BA4030 PC1.1 0x00B62168 PC1.0 0x00B484E8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static InitFunction ms_apfnInitFunctions[NI_NUM_LIBRARIES];
    // GLOBAL PC1.2.1 0x00B40338 XB1.2.1 ? PC1.2 0x00BA3FF0 PC1.1 0x00B62128 PC1.0 0x00B484A8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static ShutdownFunction ms_apfnShutdownFunctions[NI_NUM_LIBRARIES];
    // GLOBAL PC1.2.1 0x00B403B8 XB1.2.1 ? PC1.2 0x00BA4070 PC1.1 0x00B621A8 PC1.0 0x00B48528 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static unsigned int ms_uiNumLibraries;
public:
    typedef void (*InitFunction)(void);
    typedef void (*ShutdownFunction)(void);
};

#endif
