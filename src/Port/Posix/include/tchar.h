// Win32 header name on POSIX: see Port/Win32Compat.h.
#include "Port/Win32Compat.h"
#define _T(x) x
#define TEXT(x) x
#define _tcscpy strcpy
#define _tcslen strlen
#define _tcscmp strcmp
#define _tcsicmp strcasecmp
#define _stprintf sprintf
#define _tfopen fopen
