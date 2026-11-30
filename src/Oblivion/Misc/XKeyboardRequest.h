// File src: inferred.
// Class name src: inferred
// the name-entry menus: SpellMaking, Alchemy, Class, Enchantment, RaceSex, SigilStone)
#ifndef OBLIVION_XKEYBOARDREQUEST_H
#define OBLIVION_XKEYBOARDREQUEST_H

#include "Types.h"

#ifdef XENON
#include <xtl.h>
#include "TESShared/BackgroundLoader.h"
#include <string.h>

// Type location src: inferred.
class XKeyboardRequest
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    XKeyboardRequest() { Clear(); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~XKeyboardRequest() { Release(); }

    // Converts the texts to wide strings (the title is sOblivionCaps), hands the request to the
    // XVirtualKeyboard loader thread and waits until XShowKeyboardUI was issued; returns bIsActive.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821243F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool Activate(UInt32 auiMaxLength, const char* apDefaultText, const char* apDescription);

    // Frees the request's buffers and clears it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82124620 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Release();

    // Converts the entered text to a narrow string (owned by the request); 0 when there is none.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821246B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    const char* GetResultText();

    // Drops the active flag once the overlapped request completed; true while it is still pending.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool IsActive()
    {
        if (bIsActive && xOverlapped.InternalLow != ERROR_IO_PENDING)
            bIsActive = false;
        return bIsActive;
    }

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool WasCancelled() { return xOverlapped.dwExtendedError == ERROR_CANCELLED; }

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Clear()
    {
        bIsActive = false;
        for (SInt32 i = 0; i < 4; i++)
            pwcStrings[i] = 0;
        memset(&xOverlapped, 0, sizeof(xOverlapped));
        pcResult = 0;
    }

    bool bIsActive;               // 00 a keyboard request is pending. Name src: FNV PDB
    // Default text, title, description and the entered-text buffer (wide strings). Name src: FNV PDB
    wchar_t* pwcStrings[4];         // 04
    XOVERLAPPED xOverlapped;    // 14. Name src: FNV PDB
    char* pcResult;              // 30 narrow copy of the entered text. Name src: FNV PDB
};

// Background loader whose thread ("XVirtualKeyboard") issues the XShowKeyboardUI call of one request.
// Type location src: inferred.
// CLASS XVirtualKeyboard. Name src: EXE
class XVirtualKeyboard : public BackgroundLoader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    XVirtualKeyboard() : BackgroundLoader(true, 0, 1, 0, 1)
    {
        pKeyboard = 0;
        pDefault = 0;
        pDescription = 0;
        uiMaxSize = 0;
        pXVirtualKeyboard = this;
    }

    // Shows the keyboard UI for pKeyboard.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82124360 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void BackgroundLoad();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821243D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void DoBackgroundLoadCleanup();

    // Starts the request on the loader thread and waits for the call to be issued.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Begin(XKeyboardRequest* apRequest, const char* apDefaultText, const char* apDescription, UInt32 auiLength)
    {
        BackgroundLoadWait(false);
        BackgroundLoadActivate("XVirtualKeyboard", 1);
        pKeyboard = apRequest;
        pDefault = apDefaultText;
        pDescription = apDescription;
        uiMaxSize = auiLength;
        BackgroundLoadBegin();
        while (BackgroundLoadPoll(false))
            ;
    }

    XKeyboardRequest* pKeyboard;     // 10. Name src: FNV PDB
    const char* pDefault;       // 14. Name src: FNV PDB
    const char* pDescription;       // 18. Name src: FNV PDB
    UInt32 uiMaxSize;                // 1C result buffer length in characters. Name src: FNV PDB

    // GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1920 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static XVirtualKeyboard* pXVirtualKeyboard;
};
#endif

#endif
