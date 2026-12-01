// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/memory/hkstacktracer.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/memory/hkStackTracer.h>
#ifdef _WIN32
/* Win32 imagehlp entry points, loaded once and shared by all tracers (hkStackTracer.cpp file statics) */
typedef void* HMODULE_;
typedef int (__stdcall *SymInitializeFunc)(void*, const char*, int);
typedef unsigned long (__stdcall *SymGetOptionsFunc)();
typedef unsigned long (__stdcall *SymSetOptionsFunc)(unsigned long);
typedef void* (__stdcall *AnyFunc)();
extern "C" __declspec(dllimport) HMODULE_ __stdcall LoadLibraryA(const char*);
extern "C" __declspec(dllimport) AnyFunc __stdcall GetProcAddress(HMODULE_, const char*);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HMODULE_);

static HMODULE_ s_dll;
static int s_dllReferences;
static SymInitializeFunc pSymInitialize;
static SymGetOptionsFunc pSymGetOptions;
static SymSetOptionsFunc pSymSetOptions;
static AnyFunc pSymGetSymFromAddr;
static AnyFunc pStackWalk;
static AnyFunc pSymFunctionTableAccess;
static AnyFunc pSymGetModuleBase;
static AnyFunc pSymGetLineFromAddr;

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008F6190 XB1.2.1 ? PC1.2 0x0074E390 PC1.1 F0x007DEE20 PC1.0 F0x00772FD0 XB1.0 ?.
int hkStackTracer::getStackTrace(hkUlong*, int)
{
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F61A0 XB1.2.1 ? PC1.2 0x0074E3A0 PC1.1 0x007E8160 PC1.0 0x007E8030 XB1.0 ?.
hkStackTracer::hkStackTracer()
{
	if (s_dll == HK_NULL)
	{
		s_dll = LoadLibraryA("imagehlp.dll");
		s_dllReferences = 1;
		pSymInitialize = reinterpret_cast<SymInitializeFunc>(GetProcAddress(s_dll, "SymInitialize"));
		pSymGetOptions = reinterpret_cast<SymGetOptionsFunc>(GetProcAddress(s_dll, "SymGetOptions"));
		pSymSetOptions = reinterpret_cast<SymSetOptionsFunc>(GetProcAddress(s_dll, "SymSetOptions"));
		pSymGetSymFromAddr = GetProcAddress(s_dll, "SymGetSymFromAddr");
		pStackWalk = GetProcAddress(s_dll, "StackWalk");
		pSymFunctionTableAccess = GetProcAddress(s_dll, "SymFunctionTableAccess");
		pSymGetModuleBase = GetProcAddress(s_dll, "SymGetModuleBase");
		pSymGetLineFromAddr = GetProcAddress(s_dll, "SymGetLineFromAddr");
		pSymInitialize(GetCurrentProcess(), HK_NULL, 1);
		pSymSetOptions(pSymGetOptions() | 0x10);
	}
	else
	{
		++s_dllReferences;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5FA0 XB1.2.1 ? PC1.2 0x0074E1A0 PC1.1 0x007E7F70 PC1.0 0x007E7E40 XB1.0 ?.
hkStackTracer::~hkStackTracer()
{
	--s_dllReferences;
	if (s_dllReferences == 0)
	{
		pSymInitialize = HK_NULL;
		pSymGetOptions = HK_NULL;
		pSymSetOptions = HK_NULL;
		pSymGetSymFromAddr = HK_NULL;
		pStackWalk = HK_NULL;
		pSymFunctionTableAccess = HK_NULL;
		pSymGetModuleBase = HK_NULL;
		pSymGetLineFromAddr = HK_NULL;
		FreeLibrary(s_dll);
		s_dll = HK_NULL;
	}
}

// Type location src: inferred.
struct HistoricalImagehlpSymbol
{
    unsigned long sizeOfStruct;  // Name src: inferred
    unsigned long address;  // Name src: inferred
    unsigned long size;  // Name src: inferred
    unsigned long flags;  // Name src: inferred
    unsigned long maximumNameLength;  // Name src: inferred
    char name[1];  // Name src: inferred. IMAGEHLP_SYMBOL layout, 0x18 with padding; the name runs on into the caller's buffer
};

// Symbol record plus the name storage that follows it: 0x800 bytes in all.
// Type location src: inferred.
struct HistoricalImagehlpSymbolBuffer
{
    HistoricalImagehlpSymbol symbol;  // Name src: inferred
    char nameBuffer[2024];  // Name src: inferred
};

// Type location src: inferred.
struct HistoricalImagehlpLine
{
    unsigned long sizeOfStruct;  // Name src: inferred
    void* key;  // Name src: inferred
    unsigned long lineNumber;  // Name src: inferred
    const char* fileName;  // Name src: inferred
    unsigned long address;  // Name src: inferred
};

typedef int (__stdcall *SymGetSymFromAddrFunction)(void*, unsigned long, unsigned long*, HistoricalImagehlpSymbol*);
typedef int (__stdcall *SymGetLineFromAddrFunction)(void*, unsigned long, unsigned long*, HistoricalImagehlpLine*);
#include <string.h>
extern "C" int HK_CALL _snprintf(char*, unsigned int, const char*, ...);

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F6010 XB1.2.1 ? PC1.2 0x0074E210 PC1.1 0x007E7FE0 PC1.0 0x007E7EB0 XB1.0 ?.
void hkStackTracer::dumpStackTrace(const hkUlong* trace, int numtrace, PrintFunction pfunc, void* context)
{
    void* process = GetCurrentProcess();
    for (int index = 0; index < numtrace; ++index)
    {
        unsigned long traceAddress = trace[index];
        HistoricalImagehlpSymbolBuffer buffer;
        HistoricalImagehlpSymbol& symbol = buffer.symbol;
        memset(&symbol, 0, sizeof(HistoricalImagehlpSymbol));
        symbol.sizeOfStruct = sizeof(HistoricalImagehlpSymbol);
        symbol.maximumNameLength = sizeof(buffer.nameBuffer);
        unsigned long displacement = 0;

        if (!reinterpret_cast<SymGetSymFromAddrFunction>(pSymGetSymFromAddr)(process, traceAddress, &displacement, &symbol))
        {
            memcpy(symbol.name, "(unknown)", sizeof("(unknown)"));
        }
        else if (strcmp(symbol.name, "WinMain") == 0)
        {
            break;
        }

        HistoricalImagehlpLine line;
        memset(&line, 0, sizeof(line));
        line.sizeOfStruct = 0x14;
        reinterpret_cast<SymGetLineFromAddrFunction>(pSymGetLineFromAddr)(process, traceAddress, &displacement, &line);

        char text[2048];
        _snprintf(text, sizeof(text), "%s(%i):'%s'\n", line.fileName, line.lineNumber, symbol.name);
        pfunc(text, context);
    }
    pfunc("-------------------------------------------------------------------\n\n", context);
}
#else // no imagehlp: traces are empty
hkStackTracer::hkStackTracer() {}
hkStackTracer::~hkStackTracer() {}
int hkStackTracer::getStackTrace(hkUlong*, int) { return 0; }
void hkStackTracer::dumpStackTrace(const hkUlong*, int, PrintFunction, void*) {}
#endif
