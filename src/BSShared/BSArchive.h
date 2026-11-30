// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSArchive.h).
#ifndef GAMEBRYO_BSARCHIVE_H
#define GAMEBRYO_BSARCHIVE_H

#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/zlib/zlib121/zlib.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/Settings/Setting.h"

// CLASS BSHash. Name src: OR PDB
#include "Types.h"
// Type location src: OR PDB.
class BSHash
{
    friend class TESTextureList;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    friend class TESModel; // 1.0/1.1 TESModel::LoadModelTextureChunk fills the texture hashes itself
#endif
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum HASHFILEEXTENSION
    {
        EXTENSION_UNKNOWN = 0,
        EXTENSION_NIF = 1,
        EXTENSION_KF = 2,
        EXTENSION_DDS = 3,
        EXTENSION_WAV = 4,
        EXTENSION_COUNT = 5,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum HASHPROCESS
    {
        HASH_FILENAME = 0,
        HASH_DIRECTORY = 1,
        HASH_NORMAL = 2,
    };
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSHash() {}
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA2D0 XB1.2.1 0x825A5F00 PC1.2 0x007B2F60 PC1.1 0x0070A550 PC1.0 0x0070A730 XB1.0 ?.
    BSHash(const char* apString, BSHash::HASHPROCESS aeProcess);

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const unsigned __int64& Hash()
    {
        return *reinterpret_cast<const unsigned __int64*>(this);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 Length() { return cLength; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 First() { return cFirst & 0x7F; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 Last() { return cLast & 0x7F; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 Last2() { return cLast2 & 0x7F; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 CRC() { return iCRC; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Endian();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 ExtensionIndex() { return (cLast2 >> 7) + ((cLast >> 6) & 2) + ((cFirst >> 5) & 4); }

protected:
    UInt8 cLast;  // Name src: OR PDB
    UInt8 cLast2;  // Name src: OR PDB
    UInt8 cLength;  // Name src: OR PDB
    UInt8 cFirst;  // Name src: OR PDB
    UInt32 iCRC;  // Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BC10 XB1.2.1 ? PC1.2 0x0042B9B0 PC1.1 0x0042A290 PC1.0 0x0042A3E0 XB1.0 ?.
    SInt32 Compare(BSHash* apHash);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BC50 XB1.2.1 ? PC1.2 0x0042B9F0 PC1.1 0x0042A2D0 PC1.0 0x0042A420 XB1.0 ?.
    SInt32 WildCardCompare(BSHash& apHash);
    // Name src: OR PDB
    SInt32 WildCardCompare(BSHash*);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA080 XB1.2.1 0x825A5C48 PC1.2 0x007B2D10 PC1.1 0x0070A320 PC1.0 0x0070A500 XB1.0 ?.
    static void Create(const char* apString, const char* apExtension, BSHash& arHash);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA1B0 XB1.2.1 0x825A5DF0 PC1.2 0x007B2E40 PC1.1 0x0070A460 PC1.0 0x0070A640 XB1.0 ?.
    static void MakeDirAndFile(const char* apPath, BSHash& arDirectoryHash, BSHash& arFileHash);
};

// Reverses the checksum's byte order.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSHash::Endian()
{
    UInt8* pBytes = (UInt8*)&iCRC;
    UInt8 uiTemp = pBytes[0];
    pBytes[0] = pBytes[3];
    pBytes[3] = uiTemp;
    uiTemp = pBytes[1];
    pBytes[1] = pBytes[2];
    pBytes[2] = uiTemp;
}
// Type location src: inferred.
enum ARCHIVE_TYPE_INDEX
{
    ARCHIVE_TYPE_INDEX_MESHES = 0,
    ARCHIVE_TYPE_INDEX_TEXTURES = 1,
    ARCHIVE_TYPE_INDEX_MENUS = 2,
    ARCHIVE_TYPE_INDEX_SOUNDS = 3,
    ARCHIVE_TYPE_INDEX_VOICES = 4,
    ARCHIVE_TYPE_INDEX_SHADERS = 5,
    ARCHIVE_TYPE_INDEX_TREES = 6,
    ARCHIVE_TYPE_INDEX_FONTS = 7,
    ARCHIVE_TYPE_INDEX_MISC = 8,
    ARCHIVE_TYPE_INDEX_COUNT = 9,
};

// Enum src: OR PDB
// Type location src: inferred.
enum ARCHIVE_TYPE
{
    ARCHIVE_TYPE_ALL = 65535,
    ARCHIVE_TYPE_MESHES = 1,
    ARCHIVE_TYPE_TEXTURES = 2,
    ARCHIVE_TYPE_MENUS = 4,
    ARCHIVE_TYPE_SOUNDS = 8,
    ARCHIVE_TYPE_VOICES = 16,
    ARCHIVE_TYPE_SHADERS = 32,
    ARCHIVE_TYPE_TREES = 64,
    ARCHIVE_TYPE_FONTS = 128,
    ARCHIVE_TYPE_MISC = 256,
    ARCHIVE_TYPE_COUNT = 9,
};

// Type location src: OR PDB.
// CLASS BSFileEntry. Name src: OR PDB
class BSFileEntry
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Endian();
    // FUNCTION PC1.2.1 0x0042BD20 XB1.2.1 ? PC1.2 0x0042BAC0 PC1.1 0x0042A390 PC1.0 0x0042A4E0 XB1.0 ?.
    BSFileEntry();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 Size() { return iSize & 0x3FFFFFFF; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 Offset() { return iOffset & 0x7FFFFFFF; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOffset(UInt32 auiOffset) { iOffset = (iOffset & 0x80000000) | auiOffset; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSecondaryArchiveFlag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCheckedFileFlag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCompressionFlag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCheckedFileFlag(bool abSet)
    {
        if (abSet)
            iSize |= 0x80000000;
        else
            iSize &= ~0x80000000;
    }

    BSHash hash;  // Name src: inferred
protected:
    friend class Archive;
    friend class ArchiveManager;
    UInt32 iSize;  // Name src: OR PDB
    UInt32 iOffset;  // Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS BSDirectoryEntry. Name src: OR PDB
class BSDirectoryEntry
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Endian();
    // FUNCTION PC1.2.1 F0x0042BD20 XB1.2.1 ? PC1.2 F0x0042BAC0 PC1.1 F0x0042A3D0 PC1.0 F0x0042A520 XB1.0 ?.
    BSDirectoryEntry();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 Files() { return iFiles; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFileArrayPointer(BSFileEntry* files);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSFileEntry* GetAt(UInt32 auiIndex) { return &pFiles[auiIndex]; }

    BSHash hash;  // Name src: inferred
protected:
    friend class Archive;
    friend class ArchiveManager;
    UInt32 iFiles;  // Name src: OR PDB
    BSFileEntry* pFiles;  // Name src: OR PDB
};

// Type location src: inferred.
// CLASS ArchiveTypeExtension. Name src: OR PDB
struct ArchiveTypeExtension
{
    char Extension[4];  // Name src: OR PDB
    ARCHIVE_TYPE eArchiveType;  // Name src: OR PDB
};

class Archive;
class ArchiveFile;
template <class T> class NiTArray;

// The archive code reaches the file finder through this name.
typedef class FileFinder BSArchiveFileFinder;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D8F0 XB1.2.1 0x821ACDF8 PC1.2 0x0047D720 PC1.1 0x00478280 PC1.0 0x00478380 XB1.0 ?.
bool StandardizeTexturePath(const char* path, char* normalizedPath);
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FA040 XB1.2.1 0x825A5BE8 PC1.2 0x007B2CD0 PC1.1 0x0070A2E0 PC1.0 0x0070A4C0 XB1.0 ?.
UInt32 HashString(const char* apString, UInt8 aiLength);

// Type location src: OR PDB.
// CLASS ArchiveFlag. Name src: OR PDB
class ArchiveFlag
{
    friend class Archive;
    friend class BSArchive;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Endian();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ArchiveFlag() : iFlag(0) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 CheckFlag(UInt32 auiFlag) { return iFlag & auiFlag; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlag(UInt32 auiFlag, bool abSet)
    {
        if (abSet)
            iFlag |= auiFlag;
        else
            iFlag &= ~auiFlag;
    }

protected:
    UInt32 iFlag;                        // 00. Name src: OR PDB
};

// The 0x24-byte header at the start of a .bsa file.
// Type location src: OR PDB.
// CLASS BSArchiveHeader. Name src: OR PDB
class BSArchiveHeader
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Endian();
    // FUNCTION PC1.2.1 0x006FA180 XB1.2.1 ? PC1.2 0x007B2E10 PC1.1 0x0070A430 PC1.0 0x0070A610 XB1.0 ?.
    BSArchiveHeader();

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 DirectoryNamesLength();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 FileNamesLength();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 Files() { return iFiles; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 Directories();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CheckTag(UInt32 auiTag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CheckVersion() { return iVersion == 0x67; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 CheckFlag(UInt32 auiFlag) { return oFlags.CheckFlag(auiFlag); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 CheckArchiveType(ARCHIVE_TYPE aeType);

    UInt32 iTag;                      // 00. Name src: OR PDB
    UInt32 iVersion;                  // 04. Name src: OR PDB
    UInt32 iHeaderSize;               // 08. Name src: OR PDB
    ArchiveFlag oFlags;                  // 0C. Name src: OR PDB
    UInt32 iDirectories;              // 10. Name src: OR PDB
    UInt32 iFiles;                    // 14. Name src: OR PDB
    UInt32 iDirectoryNamesLength;     // 18. Name src: OR PDB
    UInt32 iFileNamesLength;          // 1C. Name src: OR PDB
    UInt16 iArchiveType;              // 20. Name src: OR PDB
    UInt16 m_usPad22;                    // 22. Name src: inferred
};

// Type location src: FNV PDB.
// CLASS BSArchive. Name src: OR PDB
class BSArchive : public BSArchiveHeader
{
public:
    // Enum src: OR PDB
    // Type location src: inferred.
    enum ARCHIVE_FLAGS
    {
        ARCHIVE_DIRSTRINGS = 1,
        ARCHIVE_FILESTRINGS = 2,
        ARCHIVE_COMPRESSED = 4,
        ARCHIVE_RETAIN_DIRECTORY_NAMES = 8,
        ARCHIVE_RETAIN_FILE_NAMES = 16,
        ARCHIVE_RETAIN_FILE_NAME_OFFSETS = 32,
        ARCHIVE_XBOX_ARCHIVE = 64,
        ARCHIVE_RETAIN_STRINGS_DURING_STARTUP = 128,
        ARCHIVE_NEXT_FLAG = 256,
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSArchive() : pDirectories(0) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QDirStrings();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QFileStrings();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QCompressed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QRetainDirectoryNames();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QRetainFileNames();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QRetainFileNameOffsets();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QRetainStringsDuringStartup();

protected:
    BSDirectoryEntry* pDirectories;   // 24. Name src: OR PDB
};

#include "TESShared/FileIO/Archive.h"

class NiControllerSequence;
class NiTexture;
namespace BSUtilities
{
const char* GetTextureName(NiTexture* apTexture);
// Name src: OR PDB
const char* GetSequenceFileName(NiControllerSequence* apSequence);
// GLOBAL PC1.2.1 0x00B3F178 XB1.2.1 ? PC1.2 0x00B9E468 PC1.1 0x00B017A0 PC1.0 0x00AE7B20 XB1.0 ?. Name src: OR PDB
extern char pLocalAppDataPath[260];
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00431180 XB1.2.1 0x82149468 PC1.2 0x00430EC0 PC1.1 0x004315F0 PC1.0 0x004316A0 XB1.0 ?.
void ResolveRelativePath(const char* apBase, const char* apRelative, char* apOut);

#include "TESShared/FileIO/Archive.h"

// Byte-order fix-up; nothing to swap on PC.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ArchiveFlag::Endian()
{}

// Byte-order fix-up; nothing to swap on PC.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSArchiveHeader::Endian()
{}

// Byte-order fix-up; nothing to swap on PC.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSDirectoryEntry::Endian()
{}

// Byte-order fix-up; nothing to swap on PC.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSFileEntry::Endian()
{}

// Enum src: OR PDB

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042BC50 XB1.2.1 ? PC1.2 0x0042B9F0 PC1.1 0x0042A2D0 PC1.0 0x0042A420 XB1.0 ?.
inline SInt32 BSHash::WildCardCompare(BSHash& arHash)
{
    if ((cFirst & 0x7F) == '*')
    {
        UInt8 otherExtension = (arHash.cLast2 >> 7) +
            ((arHash.cLast >> 6) & 2) + ((arHash.cFirst >> 5) & 4);
        UInt8 extension = (cLast2 >> 7) + ((cLast >> 6) & 2) +
            ((cFirst >> 5) & 4);
        return extension != otherExtension;
    }

    UInt32 otherChecksum = arHash.iCRC;
    UInt32 thisChecksum = iCRC;
    if (thisChecksum < otherChecksum)
        return -1;
    if (thisChecksum > otherChecksum)
        return 1;
    if (cLength != arHash.cLength)
        return 1;
    UInt8 otherExtension = (arHash.cLast2 >> 7) +
        ((arHash.cLast >> 6) & 2) + ((arHash.cFirst >> 5) & 4);
    UInt8 extension = (cLast2 >> 7) + ((cLast >> 6) & 2) +
        ((cFirst >> 5) & 4);
    return extension != otherExtension;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0042BA60 XB1.2.1 ? PC1.2 0x0042B870 PC1.1 0x0042A200 PC1.0 0x0042A350 XB1.0 ?.
void* BSArchiveZlibAllocate(void* opaque, UInt32 items, UInt32 size);
// Name src: inferred.
// FUNCTION PC1.2.1 0x0042BA80 XB1.2.1 ? PC1.2 0x0042B890 PC1.1 0x0042A220 PC1.0 0x0042A370 XB1.0 ?.
void BSArchiveZlibFree(void* opaque, void* address);

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool CheckFileOverride(const char* apFile);

#endif
