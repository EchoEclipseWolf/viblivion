// Port diagnostics, keeping platform calls out of game code.
#ifndef PORT_PORTLOG_H
#define PORT_PORTLOG_H

#include <stdarg.h>
#include <stdio.h>

#ifdef _WIN32
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
#endif

// printf to the debugger (Windows) or stderr.
inline void PortLog(const char* apFormat, ...)
{
    char acBuffer[1024];
    va_list args;
    va_start(args, apFormat);
    vsnprintf(acBuffer, sizeof(acBuffer), apFormat, args);
    va_end(args);
#ifdef _WIN32
    OutputDebugStringA(acBuffer);
#else
    fputs(acBuffer, stderr);
#endif
}

#endif
