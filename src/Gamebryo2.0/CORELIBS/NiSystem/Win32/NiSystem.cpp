// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/Win32/NiSystem.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x006ED670 XB1.2.1 ? PC1.2 0x0089A950 PC1.1 0x006C6550 PC1.0 0x006C6430 XB1.0 -.
char* NiStrncpy(char* destination, size_t capacity, const char* source, size_t count)
{
    strncpy_s(destination, capacity, source, count);
    return destination;
}
#endif

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (strcasecmp -> _stricmp).
// FUNCTION PC1.2.1 0x00748660 XB1.2.1 0x8263F4B8 PC1.2 0x008C5450 PC1.1 0x00771650 PC1.0 0x007718B0 XB1.0 ?.
int NiStricmp(const char* s1, const char* s2)
{
    return _stricmp(s1, s2);
}

// GLOBAL PC1.2.1 0x00B27EB2 XB1.2.1 ? PC1.2 0x00B2C1EA PC1.1 0x00AE6A62 PC1.0 0x00AD1452 XB1.0 ? `NiGetCurrentTimeInSec'::`2'::bFirst. Name src: Gamebryo 1.2.2.6
// GLOBAL PC1.2.1 0x00B407B0 XB1.2.1 ? PC1.2 0x00BA4468 PC1.1 0x00B63AE8 PC1.0 0x00B49E70 XB1.0 ? `NiGetCurrentTimeInSec'::`2'::freq. Name src: Gamebryo 1.2.2.6
// GLOBAL PC1.2.1 0x00B407A8 XB1.2.1 ? PC1.2 0x00BA4460 PC1.1 0x00B63AE0 PC1.0 0x00B49E68 XB1.0 ? `NiGetCurrentTimeInSec'::`2'::initial. Name src: Gamebryo 1.2.2.6
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007485F0 XB1.2.1 0x8263F3D8 PC1.2 0x008C53E0 PC1.1 0x007715E0 PC1.0 0x00771840 XB1.0 ?.
float NiGetCurrentTimeInSec()
{
    static bool bFirst = true;
    static LARGE_INTEGER freq;
    static LARGE_INTEGER initial;

    if (bFirst)
    {
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&initial);
        bFirst = false;
    }

    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (float)((long double)
        (counter.QuadPart - initial.QuadPart) /
        (long double) freq.QuadPart);
}
