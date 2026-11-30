// File src: FNV PDB (d:/_fallout3/platforms/common/code/bssystem/xenon/xsettingsfile.cpp).
#include "TESShared/Settings/XSettingsFile.h"
#include "Types.h"
#include <string.h>
#include <stdio.h>

#ifdef XENON
// Reports that the game disc cannot be read.
void ReportDiscReadError();

// GLOBAL PC1.2.1 - XB1.2.1 0x82AF1F1C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: FNV PDB
IniFileList AllIniFiles;

// Sections that live in the save-device copy of an INI file; null-terminated.
// GLOBAL PC1.2.1 - XB1.2.1 0x82A6ECD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
static const char* pSaveSectionNames[] = { "GamePlay", 0 };

// Reads one byte; false at end of file or on a read error.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static bool GetNextChar(HANDLE hFile, char* pChar)
{
    DWORD dwRead;
    if (!ReadFile(hFile, pChar, 1, &dwRead, 0))
    {
        ReportDiscReadError();
        return false;
    }
    return dwRead != 0;
}

// Writes a string; false on a write error.
// Name src: FNV PDB. Args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D9478 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static bool SimpleWrite(HANDLE hFile, const char* sString)
{
    DWORD dwWritten;
    if (sString && hFile != INVALID_HANDLE_VALUE)
    {
        if (!WriteFile(hFile, sString, strlen(sString), &dwWritten, 0))
        {
            ReportDiscReadError();
            return false;
        }
    }
    return true;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static bool CharIsEndOfLine(char cChar)
{
    return cChar == '\r' || cChar == '\n' || cChar == (char)0xFF;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static bool IsComment(const char* sName)
{
    if (!sName)
        return false;
    return sName[0] == ';';
}

// Whether a section belongs in the save-device copy of its INI file.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D94F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static bool IsSaveSection(const char* sName)
{
    for (int i = 0; pSaveSectionNames[i]; i++)
    {
        if (!strcmp(sName, pSaveSectionNames[i]))
            return true;
    }
    return false;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D8330 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void IniFileList::EmptyList()
{
    while (m_pList)
    {
        FileList* pDelete = m_pList;
        m_pList = pDelete->pNextFile;
        delete pDelete->pThisFile;
        pDelete->pThisFile = 0;
        delete pDelete;
    }
    m_bFilesAreDirty = false;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D83C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void IniFileList::LoadIniFiles()
{
    char sSearchPath[MAX_PATH];
    WIN32_FIND_DATA FindFileData;
    strcpy(sSearchPath, "D:\\*.ini");
    HANDLE hFind = FindFirstFile(sSearchPath, &FindFileData);
    if (hFind == INVALID_HANDLE_VALUE)
    {
        ReportDiscReadError();
        return;
    }
    EmptyList();
    do
        AddFile(FindFileData.cFileName)->ParseFile(false);
    while (FindNextFile(hFind, &FindFileData));
    FindClose(hFind);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void IniFileList::OutputIniFiles()
{
    for (FileList* pList = m_pList; pList; pList = pList->pNextFile)
        pList->pThisFile->OutputFile(false);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D8480 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
IniFile* IniFileList::AddFile(const char* sName)
{
    FileList* pNew = new FileList;
    IniFile* pFile = new IniFile(sName);
    pNew->pThisFile = pFile;
    pNew->pNextFile = 0;
    if (!m_pList)
        m_pList = pNew;
    else
    {
        FileList* pList = m_pList;
        while (pList->pNextFile)
            pList = pList->pNextFile;
        pList->pNextFile = pNew;
    }
    return pFile;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D85B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
IniFile* IniFileList::GetFile(const char* sName)
{
    for (FileList* pList = m_pList; pList; pList = pList->pNextFile)
    {
        if (!_stricmp(sName, pList->pThisFile->GetName()))
            return pList->pThisFile;
    }
    return 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void IniFileList::GetSubKeyValue(const char* sFileName, const char* sKeyName, const char* sSubKeyName, char* sValue, const char* sDefault)
{
    IniFile* pFile = GetFile(sFileName);
    if (!pFile)
        pFile = AddFile(sFileName);
    pFile->GetSubKeyValue(sKeyName, sSubKeyName, sValue, sDefault);
}

// Sets a value; a changed save-device section marks the files dirty. The old-value buffer is never freed.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D8620 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void IniFileList::SetSubKeyValue(const char* sFileName, const char* sKeyName, const char* sSubKeyName, const char* sValue)
{
    IniFile* pFile = GetFile(sFileName);
    if (!pFile)
    {
        AddFile(sFileName)->SetSubKeyValue(sKeyName, sSubKeyName, sValue);
        return;
    }
    char* sOldValue = new char[0x400];
    GetSubKeyValue(sFileName, sKeyName, sSubKeyName, sOldValue, sValue);
    pFile->SetSubKeyValue(sKeyName, sSubKeyName, sValue);
    if (IsSaveSection(sKeyName) && strcmp(sValue, sOldValue))
        m_bFilesAreDirty = true;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
IniFile::IniFile(const char* sName)
{
    m_pKeys = 0;
    if (!sName || !sName[0])
    {
        m_sFileName = 0;
        return;
    }
    m_sFileName = new char[strlen(sName) + 1];
    strcpy(m_sFileName, sName);
    AddKey("");
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D8730 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
IniFile::~IniFile()
{
    while (m_pKeys)
    {
        KeyList* pDelete = m_pKeys;
        m_pKeys = pDelete->pNextKey;
        delete pDelete->pThisKey;
        pDelete->pThisKey = 0;
        delete pDelete;
    }
    delete[] m_sFileName;
}

// Name src: FNV PDB. Args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D8848 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void IniFile::ParseFile(bool abSaves)
{
    char sFileAndPath[MAX_PATH];
    if (abSaves)
        sprintf(sFileAndPath, "%s:\\%s", "Saves", m_sFileName);
    else
        sprintf(sFileAndPath, "D:\\%s", m_sFileName);
    HANDLE hFile = CreateFile(sFileAndPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        ReportDiscReadError();
        return;
    }
    char sCurKey[100];
    char sCurSubKey[100];
    char sCurValue[1024];
    char cCurChar;
    int iState = 0;
    int iPos = 0;
    bool bContinue;
    sCurKey[0] = 0;
    do
    {
        bContinue = GetNextChar(hFile, &cCurChar);
        switch (iState)
        {
        case 0:  // between lines
            if (cCurChar == '[')
            {
                iState = 1;
                iPos = 0;
            }
            else if (!CharIsEndOfLine(cCurChar))
            {
                iState = 2;
                sCurSubKey[0] = cCurChar;
                sCurSubKey[1] = 0;
                iPos = 1;
            }
            break;
        case 1:  // [section]
            if (iPos >= 99)
            {
                // Overlong name: skip the rest of the line. The read result lands in the character.
                while (!CharIsEndOfLine(cCurChar))
                    cCurChar = GetNextChar(hFile, &cCurChar);
            }
            else if (cCurChar == ']' || CharIsEndOfLine(cCurChar))
            {
                sCurSubKey[0] = 0;
                iPos = 0;
                iState = 2;
            }
            else
            {
                sCurKey[iPos++] = cCurChar;
                sCurKey[iPos] = 0;
            }
            break;
        case 2:  // subkey name
            if (iPos >= 99)
            {
                while (!CharIsEndOfLine(cCurChar))
                    cCurChar = GetNextChar(hFile, &cCurChar);
            }
            else if (cCurChar == '[')
            {
                iState = 1;
                iPos = 0;
            }
            else if (cCurChar == '=')
            {
                sCurValue[0] = 0;
                iPos = 0;
                iState = 3;
            }
            else if (!CharIsEndOfLine(cCurChar))
            {
                sCurSubKey[iPos++] = cCurChar;
                sCurSubKey[iPos] = 0;
            }
            else if (CharIsEndOfLine(cCurChar) && iPos > 0)
            {
                iState = 0;
                SetSubKeyValue(sCurKey, sCurSubKey, "");
            }
            break;
        case 3:  // value
            if (iPos >= 1023)
            {
                while (!CharIsEndOfLine(cCurChar))
                    cCurChar = GetNextChar(hFile, &cCurChar);
            }
            else if (CharIsEndOfLine(cCurChar))
            {
                iState = 0;
                SetSubKeyValue(sCurKey, sCurSubKey, sCurValue);
                sCurSubKey[0] = 0;
                sCurValue[0] = 0;
                iPos = 0;
            }
            else
            {
                sCurValue[iPos++] = cCurChar;
                sCurValue[iPos] = 0;
            }
            break;
        }
    } while (bContinue);
    CloseHandle(hFile);
}

// Name src: FNV PDB. Args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D8D40 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void IniFile::OutputFile(bool abSaves)
{
    if (!m_pKeys || !m_pKeys->pThisKey)
        return;
    char sFileAndPath[MAX_PATH];
    if (abSaves)
        sprintf(sFileAndPath, "%s:\\%s", "Saves", m_sFileName);
    else
        sprintf(sFileAndPath, "D:\\%s", m_sFileName);
    HANDLE hFile = CreateFile(sFileAndPath, GENERIC_WRITE, FILE_SHARE_WRITE, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        ReportDiscReadError();
        return;
    }
    // The unnamed first key holds the lines before any [section].
    m_pKeys->pThisKey->OutputSubKeys(hFile);
    for (KeyList* pList = m_pKeys->pNextKey; pList; pList = pList->pNextKey)
    {
        if (!abSaves || IsSaveSection(pList->pThisKey->GetName()))
        {
            char sLine[1024];
            sprintf(sLine, "[%s]%s", pList->pThisKey->GetName(), "\r\n");
            if (!SimpleWrite(hFile, sLine))
                return;
            pList->pThisKey->OutputSubKeys(hFile);
        }
    }
    CloseHandle(hFile);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D8E88 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
Key* IniFile::GetKey(const char* sName)
{
    KeyList* pList = m_pKeys;
    if (sName[0])
    {
        for (; pList; pList = pList->pNextKey)
        {
            if (!_stricmp(sName, pList->pThisKey->GetName()))
                return pList->pThisKey;
        }
        return 0;
    }
    return pList->pThisKey;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D8F00 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
Key* IniFile::AddKey(const char* sName)
{
    KeyList* pNew = new KeyList;
    Key* pKey = new Key(sName);
    pNew->pThisKey = pKey;
    pNew->pNextKey = 0;
    if (!m_pKeys)
        m_pKeys = pNew;
    else
    {
        KeyList* pList = m_pKeys;
        while (pList->pNextKey)
            pList = pList->pNextKey;
        pList->pNextKey = pNew;
    }
    return pKey;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D9030 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void IniFile::GetSubKeyValue(const char* sKeyName, const char* sSubKeyName, char* sValue, const char* sDefault)
{
    Key* pKey = GetKey(sKeyName);
    if (!pKey)
    {
        AddKey(sKeyName)->AddSubKey(sSubKeyName, sDefault);
        strcpy(sValue, sDefault);
        return;
    }
    pKey->GetSubKeyValue(sSubKeyName, sValue, sDefault);
}

// Adds the value unless the subkey already exists; comment lines are always added.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D9110 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void IniFile::SetSubKeyValue(const char* sKeyName, const char* sSubKeyName, const char* sValue)
{
    Key* pKey = GetKey(sKeyName);
    if (!pKey)
        pKey = AddKey(sKeyName);
    if (pKey && (sSubKeyName[0] == ';' || !pKey->GetSubKey(sSubKeyName)))
        pKey->AddSubKey(sSubKeyName, sValue);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
Key::Key(const char* sName)
{
    if (!sName)
    {
        m_sKeyName = new char[1];
        m_sKeyName[0] = 0;
    }
    else
    {
        m_sKeyName = new char[strlen(sName) + 1];
        strcpy(m_sKeyName, sName);
    }
    m_pChildren = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
Key::~Key()
{
    delete[] m_sKeyName;
    while (m_pChildren)
    {
        SubKeyList* pDelete = m_pChildren;
        m_pChildren = pDelete->pNextSubKey;
        delete pDelete->pThisSubKey;
        pDelete->pThisSubKey = 0;
        delete pDelete;
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D9190 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Key::OutputSubKeys(HANDLE hFile)
{
    char sLine[1024];
    for (SubKeyList* pList = m_pChildren; pList; pList = pList->pNextSubKey)
    {
        SubKey* pSubKey = pList->pThisSubKey;
        // A comment line keeps its text in the value.
        if (IsComment(pSubKey->GetName()))
            sprintf(sLine, ";%s%s", pSubKey->GetValue(), "\r\n");
        else
            sprintf(sLine, "%s=%s%s", pSubKey->GetName(), pSubKey->GetValue(), "\r\n");
        if (!SimpleWrite(hFile, sLine))
            return;
    }
    SimpleWrite(hFile, "\r\n");
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D9268 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SubKey* Key::GetSubKey(const char* sName)
{
    for (SubKeyList* pList = m_pChildren; pList; pList = pList->pNextSubKey)
    {
        if (!_stricmp(sName, pList->pThisSubKey->GetName()))
            return pList->pThisSubKey;
    }
    return 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D92D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Key::AddSubKey(const char* sName, const char* sValue)
{
    SubKeyList* pNew = new SubKeyList;
    pNew->pNextSubKey = 0;
    pNew->pThisSubKey = new SubKey(sName, sValue);
    if (!m_pChildren)
        m_pChildren = pNew;
    else
    {
        SubKeyList* pList = m_pChildren;
        while (pList->pNextSubKey)
            pList = pList->pNextSubKey;
        pList->pNextSubKey = pNew;
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Key::GetSubKeyValue(const char* sName, char* sValue, const char* sDefault)
{
    SubKey* pSubKey = GetSubKey(sName);
    if (!pSubKey)
    {
        AddSubKey(sName, sDefault);
        strcpy(sValue, sDefault);
        return;
    }
    strcpy(sValue, pSubKey->GetValue());
}

// A null name or value leaves its field unset.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D9388 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SubKey::SubKey(const char* sName, const char* sValue)
{
    if (sName)
    {
        m_sSubKeyName = new char[strlen(sName) + 1];
        strcpy(m_sSubKeyName, sName);
    }
    if (sValue)
    {
        m_sSubKeyValue = new char[strlen(sValue) + 1];
        strcpy(m_sSubKeyValue, sValue);
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SubKey::~SubKey()
{
    if (m_sSubKeyName)
    {
        delete[] m_sSubKeyName;
        m_sSubKeyName = 0;
    }
    if (m_sSubKeyValue)
    {
        delete[] m_sSubKeyValue;
        m_sSubKeyValue = 0;
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
BOOL WritePrivateProfileString(LPCSTR apAppName, LPCSTR apKeyName, LPCSTR apString, LPCSTR apFileName)
{
    AllIniFiles.SetSubKeyValue(apFileName, apAppName, apKeyName, apString);
    return TRUE;
}

// Name & args & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D9568 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UINT GetPrivateProfileInt(LPCSTR apAppName, LPCSTR apKeyName, INT aiDefault, LPCSTR apFileName)
{
    char sDefault[1024];
    char sValue[MAX_PATH];
    UINT uValue;
    sprintf(sDefault, "%d", aiDefault);
    memset(sValue, 0, sizeof(sValue));
    GetPrivateProfileString(apAppName, apKeyName, sDefault, sValue, sizeof(sValue), apFileName);
    if (!strlen(sValue))
        return 0;
    sscanf(sValue, "%d", &uValue);
    return uValue;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821D9618 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
DWORD GetPrivateProfileString(LPCSTR apAppName, LPCSTR apKeyName, LPCSTR apDefault, LPSTR apReturnedString, DWORD aiSize, LPCSTR apFileName)
{
    AllIniFiles.GetSubKeyValue(apFileName, apAppName, apKeyName, apReturnedString, apDefault);
    return strlen(apReturnedString);
}
#endif
