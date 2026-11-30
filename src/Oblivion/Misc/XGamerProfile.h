// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/XGamerProfile.h).
// Oblivion's Xbox copy is 0x88 bytes
#ifndef OBLIVION_XGAMERPROFILE_H
#define OBLIVION_XGAMERPROFILE_H

#include "Types.h"

#ifdef XENON
#include <xtl.h>
#include <string.h>
#include "TESShared/BSTimer.h"
#include "TESShared/BSSimpleList.h"

// Xbox-only: signed-in players, presence and the profile settings block. Only the members the ported
// callers touch are named; the rest of the layout is padding until its users are reconstructed.

// A downloaded content file.
// Type location src: FNV PDB.
struct FileData
{
    char* pFilename;                 // 00. Name src: FNV PDB
    FILETIME FileTime;               // 04. Name src: FNV PDB
    UInt32 iFlags;                   // 0C. Name src: FNV PDB
    XCONTENT_DATA* pContentData;     // 10. Name src: FNV PDB
};

// Type location src: FNV PDB.
class XGamerProfile
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    XGamerProfile()
    {
        for (SInt32 i = 0; i < 4; i++)
            m_bSignedIn[i] = false;
        uiActivePlayer = 0;
        bLiveConnected = false;
        memset(&kOverlapped, 0, sizeof(kOverlapped));
        bWritePending = false;
        uiAchievementCount = 0;
        pad58 = appTimer.GetTime();
        pSettingsBuffer = 0;
        bSettingsChanged = false;
        m_iNumCorruptContent = 0;
        m_pContentArray = 0;
    }

    // Lazily allocates and constructs the singleton.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82122580 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static XGamerProfile* Instance();
    // Reads the game options stored in the signed-in profile.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82122640 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ReadProfileSettings();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82123CB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ReadSettingsFromBuffer(const char* apBuffer, UInt32 auiSize);
    // Creates the singleton and reads who is signed in.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82122498 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void Init();

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SetPlayerSignedIn(SInt32 aiPlayer, bool abSignedIn) { m_bSignedIn[aiPlayer] = abSignedIn; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void UpdateSignedInPlayers()
    {
        for (SInt32 i = 0; i < 4; i++)
            SetPlayerSignedIn(i, XUserGetSigninState(i) != eXUserSigninState_NotSignedIn);
    }

    // Writes the profile settings when the active player is signed in and a setting changed.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821229F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SaveSettings();
    // Per-frame step of the pending profile read or write.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82123060 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Update();
    // Refreshes the rich presence context (level, health) at most once per interval.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82122F20 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void UpdateRichPresence();

    // Appends a value to the profile settings buffer.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    template <class T> void WriteSettingToBuffer(char*& apBuffer, SInt32& aiSize, T aValue)
    {
        SInt32 iSize = sizeof(T);
        memcpy(apBuffer, &aValue, iSize);
        aiSize += iSize;
        apBuffer += iSize;
    }
    // Reads a value back out of the profile settings buffer.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    template <class T> void ReadSettingFromBuffer(const char*& apBuffer, T& aValue)
    {
        memcpy(&aValue, apBuffer, sizeof(T));
        apBuffer += sizeof(T);
    }
    // Appends raw data to the profile settings buffer.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void WriteSettingToBuffer(char*& apBuffer, SInt32& aiSize, const void* apData, SInt32 aiDataSize)
    {
        memcpy(apBuffer, apData, aiDataSize);
        aiSize += aiDataSize;
        apBuffer += aiDataSize;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool IsActivePlayerSignedIn() { return m_bSignedIn[uiActivePlayer]; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 GetPlayerIndex() { return uiActivePlayer; }
    // Queues an achievement for the active player.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void QueueAchievement(UInt32 auiAchievement)
    {
        aAchievements[uiAchievementCount].dwAchievementId = auiAchievement;
        aAchievements[uiAchievementCount].dwUserIndex = uiActivePlayer;
        uiAchievementCount++;
    }
    // Enumerates the downloaded content of the active player. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82123150 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Unk_82123150(bool abArg);
    // Unloads the downloaded content: closes its archives and plugins and frees the file list. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82123A58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Unk_82123A58(bool abArg);

    bool m_bSignedIn[4];             // 00. Name src: FNV PDB
    bool bLiveConnected;        // 04 set from XN_LIVE_CONNECTIONCHANGED. Name src: inferred
    XOVERLAPPED kOverlapped;          // 08 the pending achievement write. Name src: inferred
    bool bWritePending;                 // 24. Name src: inferred
    XUSER_ACHIEVEMENT aAchievements[5]; // 28 achievements queued for the next write. Name src: inferred
    UInt32 uiAchievementCount;              // 50. Name src: inferred
    UInt32 pad54;              // 54. Name src: inferred
    UInt32 pad58;              // 58. Name src: inferred
    XOFFERING_CONTENTAVAILABLE_RESULT kContentCounts; // 5C read by the downloads menu. Name src: inferred
    UInt32 pad64;              // 64. Name src: inferred
    SInt32 m_iNumDownloadedContent;  // 68. Name src: FNV PDB
    BSSimpleList<FileData*> m_DownloadedContent; // 6C. Name src: FNV PDB
    XCONTENT_DATA** m_pContentArray; // 74. Name src: FNV PDB
    UInt32 uiActivePlayer;           // 78 index into m_bSignedIn. Name src: inferred
    char* pSettingsBuffer;           // 7C buffer of the profile settings being written. Name src: inferred
    bool bSettingsChanged;           // 80 set by the option menus when a profile-stored setting changes. Name src: inferred
    UInt32 m_iNumCorruptContent;     // 84. Name src: FNV PDB

    // GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1168 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: FNV PDB
    static XGamerProfile* ms_pInstance;
};
#endif

#endif
