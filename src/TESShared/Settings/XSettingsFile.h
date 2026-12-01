// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Settings/XSettingsFile.h).
#ifndef TESSHARED_XSETTINGSFILE_H
#define TESSHARED_XSETTINGSFILE_H

#include "Port/Win32.h"

#ifdef XENON
// The XTL has no profile API; the Xbox build reads INI files through its own cache behind these Win32-style entry points.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D9618 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
DWORD GetPrivateProfileString(LPCSTR apAppName, LPCSTR apKeyName, LPCSTR apDefault, LPSTR apReturnedString, DWORD aiSize, LPCSTR apFileName);
// Name & args & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D9568 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UINT GetPrivateProfileInt(LPCSTR apAppName, LPCSTR apKeyName, INT aiDefault, LPCSTR apFileName);
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
BOOL WritePrivateProfileString(LPCSTR apAppName, LPCSTR apKeyName, LPCSTR apString, LPCSTR apFileName);

// One name=value line of an INI section. Name src: FNV PDB
// Type location src: FNV PDB.
class SubKey
{
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D9388 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SubKey(const char* sName, const char* sValue);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~SubKey();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    const char* GetName() const { return m_sSubKeyName; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    const char* GetValue() const { return m_sSubKeyValue; }

    char* m_sSubKeyName;   // 00. Name src: FNV PDB
    char* m_sSubKeyValue;  // 04. Name src: FNV PDB
};

// One [section] of an INI file. Name src: FNV PDB
// Type location src: FNV PDB.
class Key
{
public:
    // Name src: FNV PDB
    // Type location src: inferred.
    struct SubKeyList
    {
        SubKey* pThisSubKey;       // 00. Name src: FNV PDB
        SubKeyList* pNextSubKey;   // 04. Name src: FNV PDB
    };

    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    Key(const char* sName);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~Key();
    // Name & args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D9190 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void OutputSubKeys(HANDLE hFile);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    const char* GetName() const { return m_sKeyName; }
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D9268 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SubKey* GetSubKey(const char* sName);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D92D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void AddSubKey(const char* sName, const char* sValue);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void GetSubKeyValue(const char* sName, char* sValue, const char* sDefault);

    char* m_sKeyName;          // 00. Name src: FNV PDB
    SubKeyList* m_pChildren;   // 04. Name src: FNV PDB
};

// One cached INI file. Name src: FNV PDB
// Type location src: FNV PDB.
class IniFile
{
public:
    // Name src: FNV PDB
    // Type location src: inferred.
    struct KeyList
    {
        Key* pThisKey;         // 00. Name src: FNV PDB
        KeyList* pNextKey;     // 04. Name src: FNV PDB
    };

    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    IniFile(const char* sName);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D8730 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~IniFile();
    // Reads the file from the game disc, or from the save device when abSaves is set.
    // Name & locals src: FNV PDB. Args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D8848 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ParseFile(bool abSaves);
    // Writes the file back; with abSaves only the save-device sections go to the save device.
    // Name src: FNV PDB. Args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D8D40 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void OutputFile(bool abSaves);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    const char* GetName() const { return m_sFileName; }
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D8E88 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    Key* GetKey(const char* sName);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D8F00 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    Key* AddKey(const char* sName);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D9030 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void GetSubKeyValue(const char* sKeyName, const char* sSubKeyName, char* sValue, const char* sDefault);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D9110 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SetSubKeyValue(const char* sKeyName, const char* sSubKeyName, const char* sValue);

    char* m_sFileName;  // 00. Name src: FNV PDB
    KeyList* m_pKeys;   // 04. Name src: FNV PDB
};

// The cache of every INI file on the game disc. Name src: FNV PDB
// Type location src: FNV PDB.
class IniFileList
{
public:
    // Name src: FNV PDB
    // Type location src: inferred.
    struct FileList
    {
        IniFile* pThisFile;    // 00. Name src: FNV PDB
        FileList* pNextFile;   // 04. Name src: FNV PDB
    };

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    IniFileList() : m_pList(0), m_bFilesAreDirty(false) {}
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D8330 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void EmptyList();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D83C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void LoadIniFiles();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void OutputIniFiles();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D8480 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    IniFile* AddFile(const char* sName);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void GetSubKeyValue(const char* sFileName, const char* sKeyName, const char* sSubKeyName, char* sValue, const char* sDefault);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D8620 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SetSubKeyValue(const char* sFileName, const char* sKeyName, const char* sSubKeyName, const char* sValue);

protected:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821D85B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    IniFile* GetFile(const char* sName);

public:
    FileList* m_pList;        // 00. Name src: FNV PDB
    bool m_bFilesAreDirty;    // 04. Name src: FNV PDB
};

// GLOBAL PC1.2.1 - XB1.2.1 0x82AF1F1C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: FNV PDB
extern IniFileList AllIniFiles;
#endif

#endif
