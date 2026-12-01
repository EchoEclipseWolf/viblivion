// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h).
#ifndef GAMEBRYO_NISYSTEM_H
#define GAMEBRYO_NISYSTEM_H

#include "SDK/BSMemory/MemoryHeap.h"
#include <stddef.h>
#include <string.h>
#include "Port/Win32.h"

// Oblivion's.
// NiMalloc/NiFree resolve to the form heap.
#define NI_MAX_PATH 260
#define NiAlloc(T, count) ((T*)FormHeap_Allocate(sizeof(T) * (count)))
#define NiFree(p) operator delete(p)
#define NiMalloc(size) FormHeap_Allocate(size)
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0042A230 PC1.0 0x0042A380 XB1.0 ?.
inline int NiMemcpy(void* pvDest, size_t stDestSize, const void* pvSrc, size_t stCount)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: memcpy_s semantics.
    if (stDestSize < stCount)
        return -1;
    memcpy(pvDest, pvSrc, stCount);
#else
    memcpy(pvDest, pvSrc, stCount < stDestSize ? stCount : stDestSize);
#endif
    return 0;
}
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0042A260 PC1.0 0x0042A3B0 XB1.0 ?.
inline int NiMemcpy(void* pvDest, const void* pvSrc, size_t stCount)
{
    memcpy(pvDest, pvSrc, stCount);
    return 0;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x006C5D40 XB1.2.1 0x825E0810 PC1.2 0x006BED00 PC1.1 0x006A59C0 PC1.0 0x006A5830 XB1.0 ?.
int NiSprintf(char* destination, size_t capacity, const char* format, ...);
// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x00434900 XB1.2.1 ? PC1.2 0x004347E0 PC1.1 0x00432540 PC1.0 0x004325F0 XB1.0 ?.
char* NiStrcpy(char* pcDest, size_t stDestSize, const char* pcSrc);
// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x00434900 XB1.2.1 ? PC1.2 0x004347E0 PC1.1 0x00432540 PC1.0 0x004325F0 XB1.0 ?.
inline char* NiStrcpy(char* pcDest, size_t stDestSize, const char* pcSrc)
{
#if _MSC_VER >= 1400
    strcpy_s(pcDest, stDestSize, pcSrc);
    return pcDest;
#else
    // Pre-VC8 Gamebryo: bounded strncpy, always terminated.
    size_t stSrcLen = strlen(pcSrc);
    size_t stWrite;
    if (stDestSize <= stSrcLen)
        stWrite = stDestSize;
    else
        stWrite = stSrcLen + 1;
    char* pcResult = strncpy(pcDest, pcSrc, stWrite);
    pcResult[stDestSize - 1] = 0;
    return pcResult;
#endif
}
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006C6580 PC1.0 0x006C6460 XB1.0 ?.
inline char* NiStrcat(char* pcDest, size_t stDestSize, const char* pcSrc)
{
#if _MSC_VER >= 1400
    strcat_s(pcDest, stDestSize, pcSrc);
    return pcDest;
#else
    // VS2003 Gamebryo: bounded strncat plus terminator through the returned pointer.
    char* pcResult = strncat(pcDest, pcSrc, stDestSize - strlen(pcDest) - 1);
    pcResult[stDestSize - 1] = 0;
    return pcResult;
#endif
}
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x006C6550 PC1.0 F0x006C6430 XB1.0 ?.
inline char* NiStrncpy(char* destination, size_t capacity, const char* source, size_t count)
{
    if (count > capacity)
        count = capacity;
    char* pcResult = strncpy(destination, source, count);
    pcResult[capacity - 1] = 0;
    return pcResult;
}
#else
char* NiStrncpy(char* destination, size_t capacity, const char* source, size_t count);
#endif
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007485F0 XB1.2.1 0x8263F3D8 PC1.2 0x008C53E0 PC1.1 0x007715E0 PC1.0 0x00771840 XB1.0 ?.
float NiGetCurrentTimeInSec();
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (strcasecmp -> _stricmp).
// FUNCTION PC1.2.1 0x00748660 XB1.2.1 0x8263F4B8 PC1.2 0x008C5450 PC1.1 0x00771650 PC1.0 0x007718B0 XB1.0 ?.
int NiStricmp(const char* left, const char* right);

#ifdef XENON
// The Xbox release build keeps NiOutputDebugString as a real call to an empty function; the PC build
// compiles it away.
void NiOutputDebugString(const char* pcOut);
#endif

#include "Gamebryo2.0/CORELIBS/NiSystem/Win32/NiSystem.inl"

#endif
