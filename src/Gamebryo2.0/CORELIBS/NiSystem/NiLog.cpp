// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiLog.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiLogBehavior.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiLog.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

// GLOBAL PC1.2.1 0x00B403C8 XB1.2.1 ? PC1.2 0x00BA4080 PC1.1 0x00B62B58 PC1.0 0x00B48ED8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiLogger::NiLogFile* NiLogger::ms_apkLogFile[MAX_NUM_LOGFILES];

// GLOBAL PC1.2.1 0x00B40408 XB1.2.1 ? PC1.2 0x00BA40C0 PC1.1 0x00B62B98 PC1.0 0x00B48F18 XB1.0 ?. Name src: Gamebryo 1.2.2.6
char NiLogger::ms_acBuffer[MAX_OUTPUT_LENGTH];

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-ms_bInitialize=true;).
// FUNCTION PC1.2.1 0x00748490 XB1.2.1 0x8263FB28 PC1.2 0x008C5280 PC1.1 0x00731DE0 PC1.0 0x00731FD0 XB1.0 ?.
void NiLogger::_SDMInit()
{
    for (unsigned int uiLogFile = 0; uiLogFile < MAX_NUM_LOGFILES;
        uiLogFile++)
    {
        ms_apkLogFile[uiLogFile] = 0;
    }

    NiLogBehavior::Get()->Initialize();

}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006F7030 XB1.2.1 ? PC1.2 F0x007F14D0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
int NiLogger::OpenLog(const char*, OpenMode, bool, bool)
{
    return -1;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007484F0 XB1.2.1 0x8263FB78 PC1.2 0x008C52E0 PC1.1 0x00731E40 PC1.0 0x00732030 XB1.0 ?.
void NiLogger::CloseAllLogs()
{
#if !defined(NGC)
    for (unsigned int uiLogID = 0; uiLogID < NiLogger::MAX_NUM_LOGFILES; 
        uiLogID++)
    {
        delete NiLogger::ms_apkLogFile[uiLogID];
        NiLogger::ms_apkLogFile[uiLogID] = 0;
    }
    NiLogger::ms_uiLogFileCount = 0;
#endif
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007485C0 XB1.2.1 ? PC1.2 0x008C53B0 PC1.1 0x00731F10 PC1.0 0x00732100 XB1.0 ?.
void NiLogger::_SDMShutdown()
{
    CloseAllLogs();
}

// GLOBAL PC1.2.1 0x00B40608 XB1.2.1 ? PC1.2 0x00BA42C0 PC1.1 0x00B62D98 PC1.0 0x00B49118 XB1.0 ?. Name src: OR PDB
NiLogger::LogCallback NiLogger::pNiLogFunc;

// GLOBAL PC1.2.1 0x00B4060C XB1.2.1 ? PC1.2 0x00BA42C4 PC1.1 0x00B62D9C PC1.0 0x00B4911C XB1.0 ?. Name src: Gamebryo 1.2.2.6
unsigned int NiLogger::ms_uiLogFileCount;

// Sends a formatted message to the log callback.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiLogger::LogBuffer(const char* pcBuffer)
{
    if (ms_akMessageOptions[m_iMessageType].m_bOutputToDebugWindow && pNiLogFunc)
        pNiLogFunc(m_iMessageType, pcBuffer);
}

// Args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00748530 XB1.2.1 0x8263FCA0 PC1.2 0x008C5320 PC1.1 0x00731E80 PC1.0 0x00732070 XB1.0 ?.
NiLogger::NiLogger(int iMessageType, const char* pcFormat, ...) : m_iMessageType(iMessageType)
{
    if (OkayToOutput() && pcFormat)
    {
        ms_kCriticalSection.Lock();

        va_list kArgList;
        va_start(kArgList, pcFormat);

        FormatOutput(pcFormat, kArgList);
        LogBuffer(ms_acBuffer);
        ms_kCriticalSection.Unlock();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00748410 XB1.2.1 0x8263FBD8 PC1.2 0x008C5200 PC1.1 0x00731D60 PC1.0 0x00731F50 XB1.0 ?.
void NiLogger::FormatOutput(const char* pcFormat, va_list kArgList)
{
    char* pcBuffer = ms_acBuffer;
    unsigned int uiMaxOutputLength = MAX_OUTPUT_LENGTH;

    if (ms_akMessageOptions[m_iMessageType].m_bPrependTimestamp)
    {
        // prepend optional timestamp
        NiSprintf(pcBuffer, MAX_OUTPUT_LENGTH, "%f: ", 
            NiGetCurrentTimeInSec());
        unsigned int uiTimestampStrlen = strlen(pcBuffer);
        uiMaxOutputLength -= uiTimestampStrlen;
        pcBuffer += uiTimestampStrlen;

    }

#ifdef XENON
    // The Xbox build calls the 4-argument CRT _vsnprintf here, not _vsnprintf_s.
    _vsnprintf(pcBuffer, uiMaxOutputLength, pcFormat, kArgList);
#else
    _vsnprintf_s(pcBuffer, uiMaxOutputLength, uiMaxOutputLength, pcFormat,
        kArgList);
#endif
    pcBuffer[uiMaxOutputLength - 1] = '\0';
}

// INIT PC1.2.1 0x00A0A850 XB1.2.1 ? PC1.2 0x00A058E0 PC1.1 0x009DD340 PC1.0 0x009CBCF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40610 XB1.2.1 ? PC1.2 0x00BA42C8 PC1.1 0x00B62DA0 PC1.0 0x00B49120 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiLogMessageOptions NiLogger::ms_akMessageOptions[32];

// INIT PC1.2.1 0x00A0A880 XB1.2.1 ? PC1.2 0x00A05910 PC1.1 0x009DD370 PC1.0 0x009CBD20 XB1.0 ?.
// DEST PC1.2.1 0x00A26CB0 XB1.2.1 ? PC1.2 0x00A271B0 PC1.1 0x009FA8A0 PC1.0 0x009E9230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40790 XB1.2.1 ? PC1.2 0x00BA4448 PC1.1 0x00B62F20 PC1.0 0x00B492A0 XB1.0 ?. Name src: OR PDB
NiFastCriticalSection NiLogger::ms_kCriticalSection;
