// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsmain/xregsetting.cpp).
#pragma warning(disable : 4073)
#pragma init_seg(lib)
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>
#include "TESShared/Settings/XRegSetting.h"
#include <windows.h>

#ifndef XENON  // no registry on Xbox
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004A8BC0 XB1.2.1 - PC1.2 0x004A8930 PC1.1 0x004A1400 PC1.0 0x004A1550 XB1.0 -.
bool RegSettingCollection::WriteSetting(Setting& arSetting)
{
    char acName[64];
    const char* pName = arSetting.pKey;
    bool bResult = false;
    if (pName)
    {
        bool bOpened = pHandle == 0;
        if (bOpened)
            Open(true);
        if (pHandle)
        {
            UInt32 uiSize = arSetting.DataSize();
            UInt32 eType = Setting::DataType(pName);
            if (eType == 1)
            {
                strcpy(acName, pName);
                acName[0] = 's';
                pName = acName;
            }
            HKEY key = (HKEY)pHandle;
            bResult = RegSetValueExA((HKEY)key, pName, 0, eType, (const BYTE*)&arSetting, uiSize) == 0;
        }
        if (bOpened)
            Close();
    }
    return bResult;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004A8C90 XB1.2.1 - PC1.2 0x004A8A00 PC1.1 0x004A1610 PC1.0 0x004A1760 XB1.0 -.
bool RegSettingCollection::Open(bool bWrite)
{
    if (bWrite)
        return RegCreateKeyExA(HKEY_LOCAL_MACHINE, pSettingFile, 0, 0, 0, KEY_ALL_ACCESS, 0, (PHKEY)&pHandle, (LPDWORD)&bWrite) ? false : true;
    return RegOpenKeyExA(HKEY_LOCAL_MACHINE, pSettingFile, 0, KEY_ALL_ACCESS, (PHKEY)&pHandle) ? false : true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A8CF0 XB1.2.1 - PC1.2 0x004A8A60 PC1.1 0x004A14C0 PC1.0 0x004A1610 XB1.0 -.
bool RegSettingCollection::Close()
{
    bool bResult = true;
    if (pHandle)
    {
        bResult = RegCloseKey((HKEY)pHandle) == 0;
        pHandle = 0;
    }
    return bResult;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004A8D20 XB1.2.1 - PC1.2 0x004A8A90 PC1.1 0x004A14F0 PC1.0 0x004A1640 XB1.0 -.
bool RegSettingCollection::ReadSetting(Setting& arSetting)
{
    char acName[64];
    char acValue[0x108];
    const char* pName = arSetting.pKey;
    bool bResult = false;
    if (pName)
    {
        bool bOpened = pHandle == 0;
        if (bOpened)
            Open(false);
        if (pHandle)
        {
            DWORD uiSize = arSetting.DataSize();
            UInt32 eType = arSetting.DataType();
            DWORD regType = eType ? (eType != 6 ? REG_DWORD : REG_SZ) : REG_BINARY;
            DWORD eRegType = regType;
            BYTE* pData;
            if (regType == REG_SZ)
            {
                strcpy(acName, pName);
                acValue[0] = 0;
                acName[0] = 's';
                pName = acName;
                uiSize = 0x104;
                pData = (BYTE*)acValue;
            }
            else
            {
                pData = (BYTE*)&arSetting;
            }
            HKEY queryKey = (HKEY)pHandle;
            bResult = RegQueryValueExA(queryKey, pName, 0, &eRegType, pData, &uiSize) == 0;
            if (bResult && eRegType == REG_SZ)
                *&arSetting = acValue;
        }
        if (bOpened)
            Close();
    }
    return bResult;
}

#endif

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004A8E50 XB1.2.1 0x821D8260 PC1.2 0x004A8BC0 PC1.1 0x004A1690 PC1.0 0x004A17E0 XB1.0 ?.
UInt32 RegSettingCollection::GetViewerStrings(NiViewerStringsArray* apStringsA)
{
    UInt32 count;
    apStringsA->Add(NiGetViewerString("RegSettings"));
    count = SettingCollectionList<Setting>::GetViewerStrings(apStringsA);
    apStringsA->Add(NiGetViewerString("Total RegSettings", count));
    return count;
}

// INIT PC1.2.1 0x009E0700 XB1.2.1 ? PC1.2 0x009E0420 PC1.1 0x009A8990 PC1.0 0x0099F330 XB1.0 ?.
// DEST PC1.2.1 0x00A1AA30 XB1.2.1 ? PC1.2 0x00A1A750 PC1.1 0x009F1110 PC1.0 0x009DFA90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07D28 XB1.2.1 ? PC1.2 0x00B07D28 PC1.1 0x00AF1A08 PC1.0 0x00AD9ED8 XB1.0 ?. Name src: inferred
RegSettingCollection g_kRegSettingCollection;
