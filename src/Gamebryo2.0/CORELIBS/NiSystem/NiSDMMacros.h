// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiSDMMacros.h).
#ifndef GAMEBRYO_NISDMMACROS_H
#define GAMEBRYO_NISDMMACROS_H

#define NiDeclareSDM(libname) \
    class libname##SDM \
    { \
    public: \
        libname##SDM(); \
        static void Init(); \
        static void Shutdown(); \
    protected: \
        static bool ms_bInitialized; \
    };

#define NiImplementSDMInitCheck() \
    if (!ms_bInitialized) \
    { \
        ms_bInitialized = true; \
    } \
    else \
    { \
        return; \
    }

#define NiImplementSDMShutdownCheck() \
    if (ms_bInitialized) \
    { \
        ms_bInitialized = false; \
    } \
    else \
    { \
        return; \
    }

#endif
