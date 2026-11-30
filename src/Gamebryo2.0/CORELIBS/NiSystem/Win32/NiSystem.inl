// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/Win32/NiSystem.inl).
// Win32 platform half of NiSystem.h; Xenon builds the same functions on the XDK's Interlocked API
// (the Xbox compares the NiRefObject decrement result unsigned, as the unsigned overload gives).

#include <stdio.h>  // vsprintf_s, _vsnprintf (NiSprintf)
#if _MSC_VER < 1400
#include <stdarg.h>
// CRT declaration (VS2003); some TUs reach this file before <stdio.h> takes effect.
extern "C" int __cdecl _vsnprintf(char*, size_t, const char*, va_list);
#endif

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiAtomicIncrement(int& iValue)
{
    return InterlockedIncrement((LONG*)&iValue);
}
//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiAtomicDecrement(int& iValue)
{
    return InterlockedDecrement((LONG*)&iValue);
}
//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiAtomicIncrement(unsigned int& uiValue)
{
    return InterlockedIncrement((LONG*)&uiValue);
}
//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiAtomicDecrement(unsigned int& uiValue)
{
    return InterlockedDecrement((LONG*)&uiValue);
}
//---------------------------------------------------------------------------
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSleep(unsigned int uiMilliseconds)
{
    Sleep(uiMilliseconds);
}
//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char* NiStrtok(char* pcString, const char* pcDelimit, char** ppcContext)
{
#if _MSC_VER >= 1400
    return strtok_s(pcString, pcDelimit, ppcContext);
#else
    return strtok(pcString, pcDelimit);
#endif
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x006C5D40 XB1.2.1 0x825E0810 PC1.2 0x006BED00 PC1.1 0x006A59C0 PC1.0 0x006A5830 XB1.0 ?.
inline int NiSprintf(char* destination, size_t capacity, const char* format, ...)
{
    if (capacity == 0)
        return 1;
    va_list args;
    va_start(args, format);
#if _MSC_VER >= 1400
    int result = vsprintf_s(destination, capacity, format, args);
#else
    int result = _vsnprintf(destination, capacity, format, args);
    // 1.0/1.1 (VS2003 Gamebryo): a full buffer without a terminator reports truncation.
    if (result >= 0 && result == (int)(capacity - 1) && destination[capacity - 1] != 0)
        result = -1;
#endif
    va_end(args);
    destination[capacity - 1] = 0;
    return result;
}
