// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/MessageHandler.h).
#ifndef TESSHARED_MESSAGEHANDLER_H
#define TESSHARED_MESSAGEHANDLER_H

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "TESShared/Settings/Setting.h"
#include "Types.h"

// ENUM TES_MESSAGE_TYPES. Name src: OR PDB
// Type location src: inferred.
enum TES_MESSAGE_TYPES
{
    M_ERROR = 0,
    M_WARNING = 1,
    M_PROGRAMFLOW = 2,
    M_INITFLOW = 3,
    M_DEBUGSTRING = 4,
    M_MESSAGEBOX = 5,
    M_MESSAGEBOX_YNA = 6,
    M_ASSERT = 7,
    M_MEMWARNING = 8,
    M_CRASHTRACE = 9,
};

// CLASS MessageHandler. Name src: EXE
class BSStream;
class BSCriticalSection;

// Type location src: OR PDB.
class MessageHandler
{
    friend UInt32 HandleOutOfMemory(void* apType, void* apSize, UInt32 auiPass, void* apReserved);
    friend class Main;
    friend class TESObjectREFR;
    friend class HavokStreambufWriter;
protected:
    // GLOBAL PC1.2.1 0x00B34D84 XB1.2.1 ? PC1.2 0x00B34D84 PC1.1 0x00AEFD04 PC1.0 0x00AD8F04 XB1.0 ?. Name src: OR PDB
    static bool bYesToAll;
    // GLOBAL PC1.2.1 0x00B34DCC XB1.2.1 ? PC1.2 0x00B34DCC PC1.1 0x00AEFE1C PC1.0 0x00AD8FA8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> pOKText;
    // GLOBAL PC1.2.1 0x00B34DA4 XB1.2.1 ? PC1.2 0x00B34DA4 PC1.1 0x00AEFE70 PC1.0 0x00AD8F7C XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> pNoText;
    // GLOBAL PC1.2.1 0x00B34D9C XB1.2.1 ? PC1.2 0x00B34D9C PC1.1 0x00AEFE98 PC1.0 0x00AD8FB0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> pYesText;
    // GLOBAL PC1.2.1 0x00B34D94 XB1.2.1 ? PC1.2 0x00B34D94 PC1.1 0x00AEFE60 PC1.0 0x00AD8F18 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> pRestoreName;
    // GLOBAL PC1.2.1 0x00B34D88 XB1.2.1 ? PC1.2 0x00B34D88 PC1.1 0x00AEFD08 PC1.0 0x00AD8F08 XB1.0 ?. Name src: OR PDB
    static SInt32 iWarningCount;
    // GLOBAL PC1.2.1 0x00B06B18 XB1.2.1 ? PC1.2 0x00B06B18 PC1.1 0x00AEFE88 PC1.0 0x00AD8FA0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDisableWarningMessageBox;
    // GLOBAL PC1.2.1 0x00B34DAC XB1.2.1 ? PC1.2 0x00B34DAC PC1.1 0x00AEFE00 PC1.0 0x00AD8F88 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> pYesToAllText;
    // GLOBAL PC1.2.1 0x00B34DBC XB1.2.1 ? PC1.2 0x00B34DBC PC1.1 0x00AEFE80 PC1.0 0x00AD8F98 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> pRetryText;
    // GLOBAL PC1.2.1 0x00B34DC4 XB1.2.1 ? PC1.2 0x00B34DC4 PC1.1 0x00AEFE90 PC1.0 0x00AD8F54 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> pIgnoreText;
    // GLOBAL PC1.2.1 0x00B34DD4 XB1.2.1 ? PC1.2 0x00B34DD4 PC1.1 0x00AEFE48 PC1.0 0x00AD8F4C XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> pContinueText;
    // GLOBAL PC1.2.1 0x00B34DB4 XB1.2.1 ? PC1.2 0x00B34DB4 PC1.1 0x00AEFEB4 PC1.0 0x00AD8FCC XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> pAbortText;
    // GLOBAL PC1.2.1 0x00B06B28 XB1.2.1 ? PC1.2 0x00B06B28 PC1.1 0x00AEFE50 PC1.0 0x00AD8F68 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bSkipProgramFlows;
    // GLOBAL PC1.2.1 0x00B06B30 XB1.2.1 ? PC1.2 0x00B06B30 PC1.1 0x00AEFE08 PC1.0 0x00AD8F20 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bSkipInitializationFlows;
    // GLOBAL PC1.2.1 0x00B06B20 XB1.2.1 ? PC1.2 0x00B06B20 PC1.1 0x00AEFE58 PC1.0 0x00AD8F70 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bAllowYesToAll;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetWarningCount(SInt32 a) { iWarningCount = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetYesToAll(bool a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QYesToAll();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 QWarningCount() { return iWarningCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetDisableWarningMessageBox(bool abVal) { bDisableWarningMessageBox.uValue.b = abVal; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QDisableWarningMessageBox() { return bDisableWarningMessageBox.uValue.b; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetSkipProgramFlows(bool abVal) { bSkipProgramFlows.uValue.b = abVal; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QSkipProgramFlows() { return bSkipProgramFlows.uValue.b; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QSkipInitializationFlows();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum MESSAGE_OP
    {
        START = 0,
        ENDL = 1,
    };

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00494410 XB1.2.1 ? PC1.2 0x00494230 PC1.1 0x0048D680 PC1.0 0x0048D9A0 XB1.0 ?.
    MessageHandler& operator<<(const MESSAGE_OP& aeOp);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MessageHandler& operator<<(const char* apText)
    {
        strcat(pMessage + iMessageLen, apText);
        iMessageLen += strlen(apText);
        return *this;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MessageHandler& operator<<(char acChar)
    {
        iMessageLen += sprintf(pMessage + iMessageLen, "%c", acChar);
        return *this;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MessageHandler& operator<<(int aiValue)
    {
        iMessageLen += sprintf(pMessage + iMessageLen, "%d", aiValue);
        return *this;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Flush(UInt32 auiLevel);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void Open();
    // TES_MESSAGE_TYPES switch confirms (type N calls slot N);
    // The Xbox vtable keeps only slots 06-0A (Assert, the two "Confirm" boxes, DoMessageBox, WriteFile).
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0.228 vtable: one more message slot and a different order. Slot 02 has no 1.1/1.2 counterpart; it is
    // declared only so the slots line up.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00494390 XB1.2.1 - PC1.2 0x004941C0 PC1.1 0x0048D040 PC1.0 0x0048D180 XB1.0 -.
    virtual void Error(const char* apMessage);                              // 00
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004943A0 XB1.2.1 - PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 -.
    virtual SInt32 Warning(const char* apMessage);                          // 01
    virtual SInt32 Message(const char* apMessage);                         // 02 1.0 only, unwritten
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004943B0 XB1.2.1 0x821C4F80 PC1.2 0x004941D0 PC1.1 0x0048D620 PC1.0 0x0048D940 XB1.0 ?.
    virtual SInt32 MenuMessageBoxYesNo(const char* apMessageText);          // 03
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004943E0 XB1.2.1 0x821C4FD8 PC1.2 0x00494200 PC1.1 0x0048D650 PC1.0 0x0048D970 XB1.0 ?.
    virtual SInt32 MenuMessageBoxYesNoAll(const char* apMessageText);       // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 - PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 -.
    virtual void ProgramFlow(const char* apMessage);                        // 05
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00494890 XB1.2.1 - PC1.2 0x004946B0 PC1.1 0x0048D050 PC1.0 0x0048D370 XB1.0 -.
    virtual void InitializationFlow(const char* apMessage);                 // 06
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 - PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 -.
    virtual void DebugString(const char* apMessage);                        // 07
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual SInt32 Assert(const char* apMessage);                              // 08
    virtual SInt32 DoMessageBox(const char* apText, const char* apCaption, UInt32 auiType); // 09
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00494950 XB1.2.1 - PC1.2 0x00494770 PC1.1 0x0048D110 PC1.0 0x0048D430 XB1.0 -.
    virtual void CrashTrace(const char* apMessage);                         // 0A
protected:
    // Appends a line to a log file.
    virtual bool WriteFile(const char* apFileName, const char* apBuffer, bool abFlush); // 0B
public:
#else
#ifndef XENON
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00494390 XB1.2.1 - PC1.2 0x004941C0 PC1.1 0x0048D040 PC1.0 0x0048D180 XB1.0 -.
    virtual void Error(const char* apMessage);                              // 00
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004943A0 XB1.2.1 - PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 -.
    virtual SInt32 Warning(const char* apMessage);                          // 01
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 - PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 -.
    virtual void ProgramFlow(const char* apMessage);                        // 02
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00494890 XB1.2.1 - PC1.2 0x004946B0 PC1.1 0x0048D050 PC1.0 0x0048D370 XB1.0 -.
    virtual void InitializationFlow(const char* apMessage);                 // 03
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 - PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 -.
    virtual void DebugString(const char* apMessage);                        // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00494950 XB1.2.1 - PC1.2 0x00494770 PC1.1 0x0048D110 PC1.0 0x0048D430 XB1.0 -.
    virtual void CrashTrace(const char* apMessage);                         // 05
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual SInt32 Assert(const char* apText);                              // 06
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004943E0 XB1.2.1 0x821C4FD8 PC1.2 0x00494200 PC1.1 0x0048D650 PC1.0 0x0048D970 XB1.0 ?.
    virtual SInt32 MenuMessageBoxYesNoAll(const char* apMessageText);       // 07
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004943B0 XB1.2.1 0x821C4F80 PC1.2 0x004941D0 PC1.1 0x0048D620 PC1.0 0x0048D940 XB1.0 ?.
    virtual SInt32 MenuMessageBoxYesNo(const char* apMessageText);          // 08
    virtual SInt32 DoMessageBox(const char* apText, const char* apCaption, UInt32 auiType); // 09
protected:
    // Appends a line to a log file.
    virtual bool WriteFile(const char* apFileName, const char* apBuffer, bool abFlush); // 0A
#endif

public:
    // Deletes the log files of the previous run and installs the handler. Name src: EXE
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00494650 XB1.2.1 ? PC1.2 0x00494470 PC1.1 0x0048CBE0 PC1.0 0x0048CD10 XB1.0 ?.
    MessageHandler(bool abStatic);
    // Deletes the warning file if only its header was written. Name src: EXE
    // .
    // FUNCTION PC1.2.1 0x004946B0 XB1.2.1 0x821C4EA8 PC1.2 0x004944D0 PC1.1 0x0048CC40 PC1.0 0x0048CD70 XB1.0 ?.
    ~MessageHandler();

protected:
    bool bStatic;                    // 04. Name src: OR PDB
    UInt32 iMessageLen;                   // 08. Name src: OR PDB
    SInt32 iMessageResult;                   // 0C. Name src: OR PDB
    char pMessage[512];             // 10 message text buffer. Name src: OR PDB

    // GLOBAL PC1.2.1 0x00B34D85 XB1.2.1 ? PC1.2 0x00B34D85 PC1.1 0x00A0A4BC PC1.0 0x009F97C8 XB1.0 ?. Name src: OR PDB
    static bool bWaitingForMessageBox;
public:
    // GLOBAL PC1.2.1 0x00B34D8C XB1.2.1 ? PC1.2 0x00B34D8C PC1.1 0x00AEFD0C PC1.0 0x00AD8F0C XB1.0 ?. Name src: FNV PDB
    static BSStream* pLoadingStream;
    // GLOBAL PC1.2.1 0x00B34D90 XB1.2.1 0x82AF12C0 PC1.2 0x00B34D90 PC1.1 0x00AEFD14 PC1.0 0x00AD8F14 XB1.0 ?. Name src: OR PDB
    static MessageHandler* pHandler;
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 addition
    static BSCriticalSection LoadingStreamCritical;
#endif

    // Formats a message and sends it to the handler slot of its type.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004941A0 XB1.2.1 - PC1.2 0x00493FD0 PC1.1 0x0048CCC0 PC1.0 0x0048CDF0 XB1.0 -.
    static SInt32 VSend(TES_MESSAGE_TYPES aeType, const char* apMessage, va_list aList);
};

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A7A60 XB1.2.1 0x821D71C8 PC1.2 0x00404EF0 PC1.1 0x004A0340 PC1.0 0x004046E0 XB1.0 ?.
inline SInt32 Warning(const char* apMessage, ...)
{
    va_list args;
    va_start(args, apMessage);
    SInt32 result = MessageHandler::VSend(M_WARNING, apMessage, args);
    va_end(args);
    return result;
}

#if OBLIVION_VERSION < OBLIVION_1_1_425
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x00404700 XB1.0 ?.
inline SInt32 MemoryWarning(const char* apMessage, ...)
{
    va_list args;
    va_start(args, apMessage);
    SInt32 result = MessageHandler::VSend(M_MEMWARNING, apMessage, args);
    va_end(args);
    return result;
}
#endif

#ifdef XENON
// Declarations spell the name SInt32 (Warning)(...) so the macro leaves them alone; the
// MessageHandler::Warning slot is absent on Xbox.
#define Warning(...) ((SInt32)0)
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004944F0 XB1.2.1 ? PC1.2 0x00494310 PC1.1 0x0048CAC0 PC1.0 0x0048CBF0 XB1.0 ?.
const char* GetProgramFlowFileName();
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00494560 XB1.2.1 ? PC1.2 0x00494380 PC1.1 0x0048CB10 PC1.0 0x0048CC40 XB1.0 ?.
const char* GetProgrammerOutputFileName();
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00494480 XB1.2.1 ? PC1.2 0x004942A0 PC1.1 0x0048CA70 PC1.0 0x0048CBA0 XB1.0 ?.
const char* GetWarningFileName();
// Name src: inferred.
// FUNCTION PC1.2.1 0x0040FEC0 XB1.2.1 ? PC1.2 0x0040FE90 PC1.1 0x00404710 PC1.0 0x00404720 XB1.0 ?.
void (SendProgramFlowMessage)(const char* fmt, ...);
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00404EC0 XB1.2.1 ? PC1.2 0x00404ED0 PC1.1 0x004046F0 PC1.0 0x004046C0 XB1.0 ?.
void (Error)(const char* format, ...); // parenthesized: not expanded by the XENON Error macro
// Prints a line to the log.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00404EE0 XB1.2.1 ? PC1.2 0x00404F10 PC1.1 0x00404730 PC1.0 0x00404740 XB1.0 ?.
void (SendInitFlowMessage)(const char* format, ...);
#ifdef XENON
// The Xbox build compiles error and flow log messages out; their arguments are not evaluated.
#define Error(...) ((void)0)
#define SendProgramFlowMessage(...) ((void)0)
#define SendInitFlowMessage(...) ((void)0)
#endif

#endif
