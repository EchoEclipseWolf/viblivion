// MSVC's _fsopen sharing modes on POSIX: files are not locked, so the mode is ignored.
#ifndef PORT_POSIX_SHARE_H
#define PORT_POSIX_SHARE_H

#include <stdio.h>

#define _SH_DENYRW 0x10
#define _SH_DENYWR 0x20
#define _SH_DENYRD 0x30
#define _SH_DENYNO 0x40

#ifdef __cplusplus
inline FILE* _fsopen(const char* apPath, const char* apMode, int) { return fopen(apPath, apMode); }
#endif

#endif
