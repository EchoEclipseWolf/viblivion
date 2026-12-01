// File src: inferred.
#ifndef TYPES_H
#define TYPES_H

#include "OblivionVersion.h"
#include "TESShared/Defines.h"
#include <stddef.h>

// TES4_PTR64: 64-bit pointers. Guards fixes for code that assumed 32-bit ones; never set in the x86 build.
#if !defined(TES4_PTR64) && (defined(_WIN64) || defined(__LP64__) || defined(__x86_64__) || defined(__aarch64__))
#define TES4_PTR64 1
#endif

typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
#if defined(_WIN64) && defined(TES4_X64_AUDIT)
template <class T> struct __declspec(deprecated("x64 audit type")) X64AuditType {};
#endif
typedef signed char SInt8;
typedef signed short SInt16;
typedef signed int SInt32;
typedef unsigned char NiBool;

// A va_list passed by address: char** in the retail signatures (MSVC's va_list is char*).
#ifdef _WIN32
typedef char** VaListPtr;
#else
#include <stdarg.h>
typedef va_list* VaListPtr;
#endif

// inline body that units without it call: MSVC emits it in every unit (/Zc:inline-), clang only when used.
#ifdef __clang__
#define CPP_INLINE inline __attribute__((used))
#else
#define CPP_INLINE inline
#endif

#endif
