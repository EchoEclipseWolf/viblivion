// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiFile.h).
#ifndef GAMEBRYO_NIFILE_H
#define GAMEBRYO_NIFILE_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <stdio.h>

class BSFile;
class TESBoundObject;
class DISTANT_3D_DATA;
#if defined(_XENON)
struct _XCONTENT_DATA;
#endif

// Type location src: OR PDB.
// CLASS NiFile. Name src: EXE
class NiFile : public NiBinaryStream
{
    friend class TESObjectCELL;
    friend LRESULT CALLBACK MMIOReadBSFileProc(LPSTR lpmmioinfo, UINT uMsg, LPARAM lParam1, LPARAM lParam2);
    friend class PlayerCharacter;
    friend class ArchiveFile;
    friend class BSShader;
    friend class BookMenu;
    friend class CompressedArchiveFile;
    friend class Font;
    friend class HavokFileStreambufReader;
    friend class HavokFileStreambufWriter;
    friend class L3Stream;
    friend class Menu;
    friend class ShaderIncludes;
    friend class TESFile;
    friend class TESSaveLoadGame;
    friend class TESWorldSpace;

public:
    // GLOBAL PC1.2.1 0x00A853D0 XB1.2.1 0x82049A98 PC1.2 0x00A95440 PC1.1 0x00A4C2CC PC1.0 0x00A3B72C XB1.0 ?. Name src: OR PDB
    static const SInt32 ms_iSeekSet;
    // GLOBAL PC1.2.1 0x00A853D8 XB1.2.1 0x82049AA0 PC1.2 0x00A95448 PC1.1 0x00A4C2D4 PC1.0 0x00A3B734 XB1.0 ?. Name src: OR PDB
    static const SInt32 ms_iSeekEnd;
    // GLOBAL PC1.2.1 0x00A853D4 XB1.2.1 0x82049A9C PC1.2 0x00A95444 PC1.1 0x00A4C2D0 PC1.0 0x00A3B730 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const SInt32 ms_iSeekCur;
    // Type location src: OR PDB.
    enum OpenMode { READ_ONLY, WRITE_ONLY, APPEND_ONLY };

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFile() {}
public:
    NiFile(const char* pcName, OpenMode eMode, UInt32 uiBufferSize = 0x8000) throw();

    typedef NiFile* (*CreateFunc)(const char* fileName, OpenMode mode,
        UInt32 bufferSize);
    typedef bool (*AccessFunc)(const char* fileName, OpenMode mode);
protected:
    // GLOBAL PC1.2.1 0x00B27E4C XB1.2.1 0x82A4FF68 PC1.2 0x00B2C184 PC1.1 0x00AE5FF8 PC1.0 0x00AD09E8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static CreateFunc ms_pfnFileCreateFunc;
    // GLOBAL PC1.2.1 0x00B27E50 XB1.2.1 0x82A4FF6C PC1.2 0x00B2C188 PC1.1 0x00AE5FFC PC1.0 0x00AD09EC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static AccessFunc ms_pfnFileAccessFunc;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00748110 XB1.2.1 0x8263EF20 PC1.2 0x008C4F00 PC1.1 0x0070BDE0 PC1.0 0x0070BFC0 XB1.0 ?.
    static NiFile* DefaultFileCreateFunc(const char* pcName, OpenMode eMode,
        UInt32 uiBufferSize);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00748140 XB1.2.1 ? PC1.2 0x008C4F30 PC1.1 0x0070BE10 PC1.0 0x0070BFF0 XB1.0 ?.
    static void SetFileCreateFunc(CreateFunc func);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00748160 XB1.2.1 0x8263EF98 PC1.2 0x008C4F50 PC1.1 0x0070BE30 PC1.0 0x0070C010 XB1.0 ?.
    static bool Access(const char* pcName, OpenMode eMode);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00748170 XB1.2.1 0x8263EFA8 PC1.2 0x008C4F60 PC1.1 0x0070BE40 PC1.0 0x0070C020 XB1.0 ?.
    static bool DefaultFileAccessFunc(const char* pcName, OpenMode eMode);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007481A0 XB1.2.1 ? PC1.2 0x008C4F90 PC1.1 0x0070BE70 PC1.0 0x0070C050 XB1.0 ?.
    static void SetFileAccessFunc(AccessFunc func);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00748100 XB1.2.1 0x8263EF10 PC1.2 0x008C4EF0 PC1.1 0x0070BDD0 PC1.0 0x0070BFB0 XB1.0 ?.
    static NiFile* GetFile(const char* pcName, OpenMode eMode,
        UInt32 uiBufferSize = 32768);

    virtual ~NiFile();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007481C0 XB1.2.1 ? PC1.2 0x008C4FB0 PC1.1 0x0070BE90 PC1.0 0x0070C070 XB1.0 ?.
    virtual operator bool() const;
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x007480D0 XB1.2.1 ? PC1.2 0x008C4EC0 PC1.1 0x0070BDA0 PC1.0 0x0070BF80 XB1.0 ?.
    virtual void SetEndianSwap(bool bDoSwap) throw();
    virtual void Seek(SInt32 iOffset, SInt32 iWhence);
#if defined(_XENON)
    // Xbox content package the file lives in; plain files have none.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual _XCONTENT_DATA* GetDevice() { return 0; }
#endif
    virtual UInt32 GetFileSize() const;
#if defined(_XENON)
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8263DAC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetIsDDX();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8263DAD0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void SetIsDDX(bool bIsDDX);

    // Name src: Gamebryo 2.3.0.1
    // Type location src: OR PDB.
    enum FileMethod
    {
        FILE_USE_POINTER = 0x00,
        FILE_USE_HANDLE = 0x01,
        FILE_USE_MASK   = 0x0f,
        FILE_USE_DOUBLEBUFFER = 0x80
    };

    typedef void (*READERRORFUNC)();
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82A85B3C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static READERRORFUNC ms_pfnFileReadErrorFunc;
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8263DA48 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void InvokeReadErrorFunc(NiFile* apFile);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8263DA38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void SetFileReadErrorFunc(READERRORFUNC apfnFunc);
#endif

protected:
    bool Flush() throw();
    UInt32 FileRead(void* buffer, UInt32 bytes);
    UInt32 FileWrite(const void* buffer, UInt32 bytes);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00747FF0 XB1.2.1 ? PC1.2 0x008C4DE0 PC1.1 0x0070BCC0 PC1.0 0x0070BEA0 XB1.0 ?.
    static UInt32 ReadNoSwap(NiBinaryStream* stream, void* buffer, UInt32 bytes,
                             UInt32* componentSizes, UInt32 numComponents);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00748010 XB1.2.1 ? PC1.2 0x008C4E00 PC1.1 0x0070BCE0 PC1.0 0x0070BEC0 XB1.0 ?.
    static UInt32 WriteNoSwap(NiBinaryStream* stream, const void* buffer, UInt32 bytes,
                              UInt32* componentSizes, UInt32 numComponents);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00748030 XB1.2.1 0x8263EEB0 PC1.2 0x008C4E20 PC1.1 0x0070BD00 PC1.0 0x0070BEE0 XB1.0 ?.
    static UInt32 ReadAndSwap(NiBinaryStream* pkThis, void* pvBuffer, UInt32 uiBytes,
                           UInt32* puiComponentSizes, UInt32 uiNumComponents);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00748070 XB1.2.1 0x8263F020 PC1.2 0x008C4E60 PC1.1 0x0070BD40 PC1.0 0x0070BF20 XB1.0 ?.
    static UInt32 WriteAndSwap(NiBinaryStream* pkThis, const void* pvBuffer, UInt32 uiBytes,
                            UInt32* puiComponentSizes, UInt32 uiNumComponents);

    UInt32 m_uiBufferAllocSize;     // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiBufferReadSize;     // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiPos; // 14. Name src: Gamebryo 1.2.2.6
#if defined(_XENON)
    char* m_pBuffer;           // 18 char* as in the 2.0 Win32 branch: Bethesda BSFile/Archive assign char* on both platforms. Name src: Gamebryo 1.2.2.6
public:
    UInt32 m_uiFileSize;       // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiAbsolutePos;    // 20. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiReadingSector;  // 24. Name src: Gamebryo 1.2.2.6
    LARGE_INTEGER m_liFileSize; // 28. Name src: Gamebryo 1.2.2.6
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82A4FF64 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static UInt32 ms_uiFileMethodFlags;
    FileMethod m_eFileMethod;  // 30. Name src: Gamebryo 1.2.2.6
    bool m_bUseDoubleBuffer;   // 34. Name src: Gamebryo 1.2.2.6
protected:
    FILE* m_pFile;             // 38. Name src: Gamebryo 1.2.2.6
public:
    HANDLE m_hFile;            // 3C. Name src: Gamebryo 1.2.2.6
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82A4FF4C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static DWORD ms_dwMoveMethods[3][2];

    enum
    {
        NIFILE_BUFFER_COUNT     = 2
    };
    UInt32 m_uiStreamBuffer;   // 40. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiReadBuffer;     // 44. Name src: Gamebryo 1.2.2.6
    UInt8* m_apBuffers[NIFILE_BUFFER_COUNT]; // 48. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiDiskReads;      // 50. Name src: Gamebryo 1.2.2.6

    // Type location src: inferred.
    class OverlappedContext
    {
    public:
        // Overlapped IO doesn't move the file pointer!
        UInt32 m_uiFilePointer;  // Name src: Gamebryo 1.2.2.6
        UInt32 m_uiBytesExpected;  // Name src: Gamebryo 1.2.2.6
        bool m_bIOPending;  // Name src: Gamebryo 1.2.2.6
        OVERLAPPED m_kOverlapped;  // Name src: Gamebryo 1.2.2.6
    };
    OverlappedContext m_kOLContext; // 54. Name src: Gamebryo 1.2.2.6
    bool bIsDDX;               // 74. Name src: FNV PDB
protected:
#else
    char* m_pBuffer;          // 18. Name src: Gamebryo 1.2.2.6
    FILE* m_pFile;             // 1C. Name src: Gamebryo 1.2.2.6
#endif
    OpenMode m_eMode;          // 20. Name src: Gamebryo 1.2.2.6
    bool m_bGood;             // 24. Name src: Gamebryo 1.2.2.6

    UInt32 DiskRead(void* pBuffer, UInt32 uiBytes);
#if defined(_XENON)
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8263DCB0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void StartDiskRead();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8263DD50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool CompleteDiskRead();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8263DAD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 DiskWrite(const void* pBuffer, UInt32 uiBytes);
#endif

#if !defined(_XENON)
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
    UInt32 DiskWrite(const void* buffer, UInt32 bytes)
    {
        return fwrite(buffer, 1, bytes, m_pFile);
    }
#endif
public:
    typedef NiFile* (*FILECREATEFUNC)(const char *pcName, OpenMode eMode, unsigned int uiBufferSize);
    typedef bool (*FILEACCESSFUNC)(const char* pcName, OpenMode eMode);
};

#endif
