// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/NegotiateMenu.h).
#ifndef OBLIVION_NEGOTIATEMENU_H
#define OBLIVION_NEGOTIATEMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// CLASS NegotiateMenu. Name src: EXE
class Actor;
// Type location src: OR PDB.
class NegotiateMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eNameText = 2,
        eScrollBar = 3,
        eScrollMarker = 4,
        eOkButton = 6,
        eCancelButton = 7,
        eBuyPercent = 9,
        eSellPercent = 10,
        eMerchantileSkill = 11,
        eDisposition = 12,
    };
    // FUNCTION PC1.2.1 0x005BD050 XB1.2.1 0x82334E90 PC1.2 0x005BCE60 PC1.1 0x005AE5D0 PC1.0 0x005AE8E0 XB1.0 ?.
    NegotiateMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD040 XB1.2.1 0x82335AB0 PC1.2 0x005BCE50 PC1.1 0x005AE210 PC1.0 0x005AE520 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005AE220 PC1.0 0x005AE530 XB1.0 ?.
    virtual ~NegotiateMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BCE80 XB1.2.1 0x82335660 PC1.2 0x005BCC90 PC1.1 0x005AE270 PC1.0 0x005AE580 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005C0A00 XB1.2.1 ? PC1.2 F0x005BD390 PC1.1 F0x005AE520 PC1.0 F0x005AE830 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD440 XB1.2.1 0x823355D0 PC1.2 0x005BD250 PC1.1 0x005AE230 PC1.0 0x005AE540 XB1.0 ?.
    static void Close();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD550 XB1.2.1 0x82335810 PC1.2 0x005BD360 PC1.1 0x005AE9C0 PC1.0 0x005AECD0 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD490 XB1.2.1 0x82335700 PC1.2 0x005BD2A0 PC1.1 0x005AE310 PC1.0 0x005AE620 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005BCF20 XB1.2.1 0x82335898 PC1.2 0x005BCD30 PC1.1 0x005AE400 PC1.0 0x005AE710 XB1.0 ?.
    void UpdatePercentages();

private:
    Tile* pBackground; // 28. Name src: OR PDB
    Tile* pNameText; // 2C. Name src: OR PDB
    Tile* pScrollBar; // 30. Name src: OR PDB
    Tile* pScrollMarker; // 34. Name src: OR PDB
    Tile* pOkButton; // 38. Name src: OR PDB
    Tile* pCancelButton; // 3C. Name src: OR PDB
    Tile* pBuyPercent; // 40. Name src: OR PDB
    Tile* pSellPercent; // 44. Name src: OR PDB
    Tile* pMercantileSkill; // 48. Name src: OR PDB
    Tile* pDispositionText; // 4C. Name src: OR PDB
    Actor* pActor;  // 50. Name src: OR PDB
    SInt32 inumber;  // 54. Name src: OR PDB
    SInt32 iId;  // 58. Name src: OR PDB
    bool bbuy;   // 5C. Name src: OR PDB
public:
    UInt8 pad5D[3]; // 5D. Name src: inferred
private:
    float fTimer;  // 60. Name src: OR PDB
    float fTimerInc;  // 64. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD080 XB1.2.1 0x82334EF8 PC1.2 0x005BCE90 PC1.1 0x005AE5F0 PC1.0 0x005AE900 XB1.0 ?.
    static bool Create(SInt32& aiAmount, Actor* apActor, bool abbuy);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BD040 XB1.2.1 0x82335AB0 PC1.2 0x005BCE50 PC1.1 0x005AE210 PC1.0 0x005AE520 XB1.0 ?.
inline SInt32 NegotiateMenu::GetClass()
{
    return 0x401;
}

extern SInt32 ipercentage;

#endif
