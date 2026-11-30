// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Settings/Setting.cpp).
#include "BSShared/BSAssert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "Types.h"
#include <windows.h>

// GLOBAL PC1.2.1 0x00B35464 XB1.2.1 ? PC1.2 0x00B35464 PC1.1 0x00AF16C4 PC1.0 0x00AD9C9C XB1.0 ?. Name src: OR PDB
SETTING_VALUE Setting::stdef;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A7980 XB1.2.1 0x821D6ED8 PC1.2 0x004A77C0 PC1.1 0x004A0270 PC1.0 0x004A03D0 XB1.0 ?.
Setting& Setting::operator=(const char* apString)
{
    if (this)
    {
        UInt32 iKeySize = pKey ? strlen(pKey) + 1 : 0;
        BS_ASSERT_LINE(pKey && (pKey[0] == 's' || pKey[0] == 'S'), "C:\\Projects\\tes4\\TES Shared\\Settings\\Setting.cpp", 131);
        if (apString)
        {
            char* pKeyStrBuf = (char*)operator new(iKeySize + strlen(apString) + 1);
            if (pKeyStrBuf)
            {
                char* cp = pKeyStrBuf + iKeySize;
                strcpy(cp, apString);
                uValue.str = cp;
                if (iKeySize)
                {
                    strcpy(pKeyStrBuf, pKey);
                    *pKeyStrBuf = 'S';
                    if (*pKey == 'S')
                        operator delete((void*)pKey);
                    pKey = pKeyStrBuf;
                }
            }
        }
        else
            uValue.str = 0;
    }
    return *this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A7A80 XB1.2.1 ? PC1.2 0x004A78A0 PC1.1 0x004A0130 PC1.0 0x004A0290 XB1.0 ?.
UInt32 Setting::DataSize()
{
    UInt32 size = 0;
    if (pKey)
    {
        switch (pKey[0])
        {
        case 'b':
        case 'c':
        case 'h':
            size = 1;
            break;
        case 'a':
        case 'f':
        case 'i':
        case 'r':
        case 'u':
            size = 4;
            break;
        case 'S':
        case 's':
            if (uValue.str)
                size = strlen(uValue.str) + 1;
            break;
        }
    }
    return size;
}

// Type of a setting from the first letter of its name.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A78D0 XB1.2.1 0x821D6DA8 PC1.2 0x004A7710 PC1.1 0x004A01C0 PC1.0 0x004A0320 XB1.0 ?.
Setting::SETTING_TYPE Setting::DataType(const char* apKey)
{
    Setting::SETTING_TYPE etype = Setting::ST_NONE;
    if (apKey)
    {
        switch (*apKey)
        {
        case 'b':
            etype = Setting::ST_BINARY;
            break;
        case 'c':
            etype = Setting::ST_CHAR;
            break;
        case 'f':
            etype = Setting::ST_FLOAT;
            break;
        case 'h':
            etype = Setting::ST_UCHAR;
            break;
        case 'i':
            etype = Setting::ST_INT;
            break;
        case 'u':
            etype = Setting::ST_UINT;
            break;
        case 'S':
        case 's':
            etype = Setting::ST_STRING;
            break;
        case 'r':
            etype = Setting::ST_RGB;
            break;
        case 'a':
            etype = Setting::ST_RGBA;
            break;
        }
    }
    return etype;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A7B10 XB1.2.1 0x821D7018 PC1.2 0x004A7930 PC1.1 0x004A0360 PC1.0 0x004A04C0 XB1.0 ?.
void Setting::GetViewerStrings(NiViewerStringsArray* apStringsA)
{
    char pname[0x100];
    strcpy(pname, "  ");
    const char* pcName = pKey;
    strcat(pname, pcName);
    char* pcString;
    switch (Setting::DataType(pcName))
    {
    case Setting::ST_BINARY:
        pcString = NiGetViewerString(pname, uValue.b);
        apStringsA->Add(pcString);
        break;
    case Setting::ST_CHAR:
    case Setting::ST_UCHAR:
        pcString = NiGetViewerString(pname, (char)uValue.b);
        apStringsA->Add(pcString);
    case Setting::ST_INT:
        pcString = NiGetViewerString(pname, uValue.i);
        apStringsA->Add(pcString);
        break;
    case Setting::ST_FLOAT:
        pcString = NiGetViewerString(pname, uValue.f);
        apStringsA->Add(pcString);
        break;
    case Setting::ST_STRING:
    {
        const char* value = uValue.str;
        pcString = NiGetViewerString(pname, (const char*)value);
        apStringsA->Add(pcString);
        break;
    }
    case Setting::ST_UINT:
    default:
        pcString = NiGetViewerString(pname, uValue.u);
        apStringsA->Add(pcString);
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A7A60 XB1.2.1 ? PC1.2 F0x00404EF0 PC1.1 0x004A0340 PC1.0 F0x004046E0 XB1.0 ?.
SInt32 SettingWarning(const char* apMessage, ...)
{
    va_list args;
    va_start(args, apMessage);
    SInt32 ires = MessageHandler::VSend(M_WARNING, apMessage, args);
    va_end(args);
    return ires;
}

