// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiLog.h).
#ifndef GAMEBRYO_NILOG_H
#define GAMEBRYO_NILOG_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <stdarg.h>
#include <stdio.h>
#include "Port/Win32.h"

// Gamebryo 1.2.2.6 NiLog.h message options.
// Type location src: FNV PDB.
// CLASS NiLogMessageOptions. Name src: Gamebryo 1.2.2.6
class NiLogMessageOptions
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLogMessageOptions()
    {
        m_bOutputToDebugWindow = false;
        m_iLogID = -1;
        m_bPrependTimestamp = false;
    }

    bool m_bOutputToDebugWindow;    // 00. Name src: Gamebryo 1.2.2.6
    int m_iLogID;                   // 04. Name src: Gamebryo 1.2.2.6
    bool m_bPrependTimestamp;       // 08. Name src: Gamebryo 1.2.2.6
};

// Gamebryo 1.2.2.6 NiLog.h message types.
enum
{
    NIMESSAGE_GENERAL_0 = 0,
    NIMESSAGE_GENERAL_1,
    NIMESSAGE_GENERAL_2,
    NIMESSAGE_PROFILE_0,
    NIMESSAGE_PROFILE_1,
    NIMESSAGE_PROFILE_2,
    NIMESSAGE_MEMORY_0,
    NIMESSAGE_MEMORY_1,
    NIMESSAGE_MEMORY_2,
    NIMESSAGE_MEMORY_TIMESTAMP
};

// Type location src: OR PDB.
// CLASS NiLogger. Name src: Gamebryo 1.2.2.6
class NiLogger
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetOutputToLogFile(int iMessageType, int iLogID) { ms_akMessageOptions[iMessageType].m_iLogID = iLogID; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetPrependTimestamp(int iMessageType, bool bPrepend) { ms_akMessageOptions[iMessageType].m_bPrependTimestamp = bPrepend; }
    // Args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00748530 XB1.2.1 0x8263FCA0 PC1.2 0x008C5320 PC1.1 0x00731E80 PC1.0 0x00732070 XB1.0 ?.
    NiLogger(int iMessageType, const char* pcFormat, ...);

    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-ms_bInitialize=true;).
    // FUNCTION PC1.2.1 0x00748490 XB1.2.1 0x8263FB28 PC1.2 0x008C5280 PC1.1 0x00731DE0 PC1.0 0x00731FD0 XB1.0 ?.
    static void _SDMInit();
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007485C0 XB1.2.1 ? PC1.2 0x008C53B0 PC1.1 0x00731F10 PC1.0 0x00732100 XB1.0 ?.
    static void _SDMShutdown();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007484F0 XB1.2.1 0x8263FB78 PC1.2 0x008C52E0 PC1.1 0x00731E40 PC1.0 0x00732030 XB1.0 ?.
    static void CloseAllLogs();

    // Name src: Gamebryo 1.2.2.6
    // Type location src: Gamebryo 1.2.2.6.
    enum OpenMode
    {
        OPEN_APPEND,
        OPEN_OVERWRITE,
        OPEN_UNIQUENAME
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006F7030 XB1.2.1 ? PC1.2 F0x007F14D0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
    static int OpenLog(const char* pcFilename, OpenMode eOpenMode = OPEN_OVERWRITE,
        bool bFlushOnWrite = false, bool bCommitToDisk = false);

    // Type location src: inferred.
    // CLASS NiLogFile. Name src: Gamebryo 1.2.2.6
    class NiLogFile
    {
    public:
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x00748C00 XB1.2.1 ? PC1.2 0x008C5820 PC1.1 0x007B5150 PC1.0 0x007B5080 XB1.0 ?.
        ~NiLogFile();
        // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x00748AB0 XB1.2.1 0x8263FFB0 PC1.2 0x008C56D0 PC1.1 0x007B5010 PC1.0 0x007B4F40 XB1.0 ?.
        void Log(const char* message);

        char m_acName[256];     // 000. Name src: Gamebryo 1.2.2.6
        FILE* m_pkFile;         // 100. Name src: Gamebryo 1.2.2.6
    protected:
        bool m_bFlushOnWrite;   // 104. Name src: Gamebryo 1.2.2.6
    public:

    protected:
        // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x00748B00 XB1.2.1 0x82640028 PC1.2 0x008C5720 PC1.1 0x007B5060 PC1.0 0x007B4F90 XB1.0 ?.
        void CloseFile();
    };

    enum
    {
        MAX_NUM_LOGFILES = 16
    };
    enum
    {
        MAX_OUTPUT_LENGTH = 512
    };

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool OkayToOutput()
    {
        return (m_iMessageType >= 0 && m_iMessageType < 32 &&
            (ms_akMessageOptions[m_iMessageType].m_bOutputToDebugWindow ||
            ms_akMessageOptions[m_iMessageType].m_iLogID != -1));
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LogBuffer(const char* pcBuffer);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00748410 XB1.2.1 0x8263FBD8 PC1.2 0x008C5200 PC1.1 0x00731D60 PC1.0 0x00731F50 XB1.0 ?.
    void FormatOutput(const char* pcFormat, va_list kArgList);

    int m_iMessageType;  // Name src: Gamebryo 1.2.2.6

    // GLOBAL PC1.2.1 0x00B4060C XB1.2.1 ? PC1.2 0x00BA42C4 PC1.1 0x00B62D9C PC1.0 0x00B4911C XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static unsigned int ms_uiLogFileCount;
    // GLOBAL PC1.2.1 0x00B403C8 XB1.2.1 ? PC1.2 0x00BA4080 PC1.1 0x00B62B58 PC1.0 0x00B48ED8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiLogFile* ms_apkLogFile[MAX_NUM_LOGFILES];
    // GLOBAL PC1.2.1 0x00B40408 XB1.2.1 ? PC1.2 0x00BA40C0 PC1.1 0x00B62B98 PC1.0 0x00B48F18 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static char ms_acBuffer[MAX_OUTPUT_LENGTH];
    static NiLogMessageOptions ms_akMessageOptions[32];
public:
    // The 2.0 build routes debug-window output through a callback.
    typedef void (*LogCallback)(int, const char*);
    // GLOBAL PC1.2.1 0x00B40608 XB1.2.1 ? PC1.2 0x00BA42C0 PC1.1 0x00B62D98 PC1.0 0x00B49118 XB1.0 ?. Name src: OR PDB
    static LogCallback pNiLogFunc;
protected:
    static NiFastCriticalSection ms_kCriticalSection;
};

#endif
