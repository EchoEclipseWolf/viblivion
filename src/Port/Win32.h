// The Win32 API for engine headers, which include this instead of windows.h: the real one on Windows, the POSIX
// emulation (Win32Compat.h) elsewhere.
#ifndef PORT_WIN32_H
#define PORT_WIN32_H

#ifdef _WIN32
#include <windows.h>
#else
#include "Port/Win32Compat.h"
#endif

#endif
