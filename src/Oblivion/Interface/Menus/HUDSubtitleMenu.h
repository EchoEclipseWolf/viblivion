// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/HUDSubtitleMenu.h).
#ifndef OBLIVION_HUDSUBTITLEMENU_H
#define OBLIVION_HUDSUBTITLEMENU_H

#include "Oblivion/Interface/Menu.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "Types.h"

class Tile;

// Type location src: OR PDB.
// CLASS HUDSubtitleMenu. Name src: EXE
class HUDSubtitleMenu : public Menu
{
public:
    // A queued subtitle.
    // Type location src: inferred.
    // CLASS HUDSubtitleMenu::NoticeData. Name src: OR PDB
    class NoticeData
    {
    public:
        // FUNCTION PC1.2.1 0x005A9060 XB1.2.1 0x82316108 PC1.2 0x005A8F20 PC1.1 0x0059B280 PC1.0 0x0059B420 XB1.0 ?.
        ~NoticeData();

        BSStringT<char> String;                 // 00. Name src: OR PDB
        float fNoticeTimer;                    // 08. Name src: OR PDB
        bool bDisplaying;                   // 0C. Name src: OR PDB
        UInt8 pad0D[3];                 // 0D. Name src: inferred
        BSStringT<char> IconFilename;              // 10. Name src: OR PDB
        BSStringT<char> SoundName;                // 18. Name src: OR PDB
    };

    // Whether every required tile was found.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu()
    {
        if (!pText)
            return false;
        return true;
    }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A9280 XB1.2.1 0x82317120 PC1.2 0x005A9140 PC1.1 0x0059B800 PC1.0 0x0059B9A0 XB1.0 ?.
    void ClearAllTextAndNotices();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eText = 1,
        eNotice = 2,
    };
    // FUNCTION PC1.2.1 0x005A9960 XB1.2.1 0x82316060 PC1.2 0x005A9820 PC1.1 0x0059BC30 PC1.0 0x0059BDD0 XB1.0 ?.
    HUDSubtitleMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8E20 XB1.2.1 0x82317248 PC1.2 0x005A8CE0 PC1.1 0x0059B170 PC1.0 0x0059B310 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005A9320 XB1.2.1 ? PC1.2 0x005A91E0 PC1.1 0x0059B890 PC1.0 0x0059BA30 XB1.0 ?.
    virtual ~HUDSubtitleMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8DC0 XB1.2.1 0x82316338 PC1.2 0x005A8C60 PC1.1 0x0059AFF0 PC1.0 0x0059B190 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A93B0 XB1.2.1 0x82316358 PC1.2 0x005A9270 PC1.1 0x0059B910 PC1.0 0x0059BAB0 XB1.0 ?.
    virtual void DoIdle();

private:
    Tile* pText;          // 28. Name src: OR PDB
    BSSimpleList<NoticeData*> xNotices; // 2C. Name src: OR PDB
    Tile* pNotice;          // 34. Name src: OR PDB
    char cTimerRunning;            // 38 state. Name src: OR PDB
public:
    UInt8 pad39[0x3];       // 39. Name src: inferred
private:
    float fShowTimer;            // 3C. Name src: OR PDB
    TESGameSoundHandle* pSound;   // 40. Name src: OR PDB

public:
    // Creates the menu and returns its tile.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8E30 XB1.2.1 0x82316180 PC1.2 0x005A8CF0 PC1.1 0x0059B180 PC1.0 0x0059B320 XB1.0 ?.
    static Tile* Create();
    // Sets value 0xFA1 of the open menu to 1.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8FD0 XB1.2.1 ? PC1.2 0x005A8E90 PC1.1 0x0059B0C0 PC1.0 0x0059B260 XB1.0 ?.
    static void HideInstant();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8FA0 XB1.2.1 ? PC1.2 0x005A8E60 PC1.1 0x0059B090 PC1.0 0x0059B230 XB1.0 ?.
    static void Hide();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8F80 XB1.2.1 ? PC1.2 0x005A8E40 PC1.1 0x0059B070 PC1.0 0x0059B210 XB1.0 ?.
    bool SoundHandleMatch(TESGameSoundHandle* apHandle);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060E0D0 XB1.2.1 ? PC1.2 F0x0060DD70 PC1.1 F0x005FDAC0 PC1.0 F0x005116D0 XB1.0 ?.
    void SetSoundHandle(TESGameSoundHandle* apHandle);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A9010 XB1.2.1 ? PC1.2 0x005A8ED0 PC1.1 0x0059B100 PC1.0 0x0059B2A0 XB1.0 ?.
    static void Show();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8F30 XB1.2.1 0x82316D98 PC1.2 0x005A8DF0 PC1.1 0x0059B020 PC1.0 0x0059B1C0 XB1.0 ?.
    void HideText();
    // Removes the expired subtitle.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A90E0 XB1.2.1 0x82316E38 PC1.2 0x005A8FA0 PC1.1 0x0059B670 PC1.0 0x0059B810 XB1.0 ?.
    void HideNotice();
    // Queues a subtitle line.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A95C0 XB1.2.1 0x823168F0 PC1.2 0x005A9480 PC1.1 0x0059B2F0 PC1.0 0x0059B490 XB1.0 ?.
    bool ShowNotify(const char* apString, float afShowSeconds, const char* apIconFilename, const char* apSoundName);
    // Adds a message to the queue.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A9980 XB1.2.1 0x823166C8 PC1.2 0x005A9840 PC1.1 0x0059BAD0 PC1.0 0x0059BC70 XB1.0 ?.
    bool ShowText(const char* apString, TESGameSoundHandle* aphandle, SInt32 aiMessageType, float afShowSeconds);
    typedef BSSimpleList<HUDSubtitleMenu::NoticeData*> Notices;
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8E20 XB1.2.1 0x82317248 PC1.2 0x005A8CE0 PC1.1 0x0059B170 PC1.0 0x0059B310 XB1.0 ?.
inline SInt32 HUDSubtitleMenu::GetClass()
{
    return 0x3F2;
}

#endif
