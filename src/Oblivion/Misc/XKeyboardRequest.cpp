// File src: inferred.
#include "Oblivion/Misc/XKeyboardRequest.h"

#ifdef XENON
#include <stdlib.h>
#include "Oblivion/Misc/XGamerProfile.h"
#include "TESShared/Settings/Setting.h"

// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1920 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
XVirtualKeyboard* XVirtualKeyboard::pXVirtualKeyboard;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AEF808 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
static XVirtualKeyboard kXVirtualKeyboard;

extern SettingT<GameSettingCollection> sOblivionCaps;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82124360 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XVirtualKeyboard::BackgroundLoad()
{
    if (pKeyboard)
    {
        XGamerProfile* pProfile = XGamerProfile::Instance();
        DWORD uiResult = XShowKeyboardUI(pProfile->uiActivePlayer, 0, pKeyboard->pwcStrings[0], pKeyboard->pwcStrings[1],
            pKeyboard->pwcStrings[2], pKeyboard->pwcStrings[3], uiMaxSize, &pKeyboard->xOverlapped);
        pKeyboard->bIsActive = uiResult == ERROR_IO_PENDING;
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821243D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XVirtualKeyboard::DoBackgroundLoadCleanup()
{
    pKeyboard = 0;
    pDefault = 0;
    pDescription = 0;
    uiMaxSize = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821243F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool XKeyboardRequest::Activate(UInt32 auiMaxLength, const char* apDefaultText, const char* apDescription)
{
    if (bIsActive)
        return false;
    UInt32 uiLength = auiMaxLength + 1;
    Release();
    if (apDefaultText)
    {
        UInt32 uiCount = mbstowcs(0, apDefaultText, strlen(apDefaultText)) + 1;
        pwcStrings[0] = new wchar_t[uiCount];
        mbstowcs(pwcStrings[0], apDefaultText, uiCount);
        if (uiLength < uiCount)
            uiLength = uiCount;
    }
    UInt32 uiTitle = mbstowcs(0, sOblivionCaps.uValue.str, strlen(sOblivionCaps.uValue.str)) + 1;
    pwcStrings[1] = new wchar_t[uiTitle];
    mbstowcs(pwcStrings[1], sOblivionCaps.uValue.str, uiTitle);
    if (apDescription)
    {
        UInt32 uiCount = mbstowcs(0, apDescription, strlen(apDescription)) + 1;
        pwcStrings[2] = new wchar_t[uiCount];
        mbstowcs(pwcStrings[2], apDescription, uiCount);
    }
    pwcStrings[3] = new wchar_t[uiLength];
    XVirtualKeyboard::pXVirtualKeyboard->Begin(this, apDefaultText, apDescription, uiLength);
    return bIsActive;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82124620 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XKeyboardRequest::Release()
{
    for (SInt32 i = 0; i < 4; i++)
    {
        if (pwcStrings[i])
            delete[] pwcStrings[i];
    }
    if (pcResult)
        delete[] pcResult;
    Clear();
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821246B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
const char* XKeyboardRequest::GetResultText()
{
    if (pcResult)
        delete[] pcResult;
    pcResult = 0;
    if (pwcStrings[3])
    {
        size_t uiLength = wcstombs(0, pwcStrings[3], (wcslen(pwcStrings[3]) + 1) * 2) + 1;
        pcResult = new char[uiLength];
        if (wcstombs(pcResult, pwcStrings[3], uiLength) == (size_t)-1)
        {
            if (pcResult)
                delete[] pcResult;
            pcResult = 0;
        }
    }
    return pcResult;
}
#endif
