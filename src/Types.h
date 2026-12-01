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

#endif
