// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/EffectsSettingsMenu.h).
#ifndef GAME_EFFECTSETTINGMENU_H
#define GAME_EFFECTSETTINGMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "TESShared/ActorValue.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicSystem.h"

class EnchantmentMenu;
class SpellMakingMenu;
class EffectItem;

// Charge of an enchantment from cost factors and the soul level.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004843B0 XB1.2.1 ? PC1.2 0x004841E0 PC1.1 0x0047D1B0 PC1.0 0x0047D320 XB1.0 ?.
float RoundToMultiple(float value, float divisor);

// Menu for choosing a magic effect, used by spellmaking and enchanting.
// Type location src: OR PDB.
// CLASS EffectSettingMenu. Name src: EXE
class EffectSettingMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eFocus = 1,
        eEffectIcon = 2,
        eEffectName = 3,
        eAttributeButton = 31,
        eSkillButton = 32,
        eRangeButton = 33,
        eMagnitudeSlider = 14,
        eMagnitudeSliderMarker = 15,
        eAreaSlider = 16,
        eAreaSliderMarker = 17,
        eDurationSlider = 18,
        eDurationSliderMarker = 19,
        eOkButton = 21,
        eDeleteButton = 22,
        eExitButton = 23,
        eAttributeLayout = 31,
        eSkillLayout = 32,
        eRangeLayout = 33,
        eMagnitudeLayout = 34,
        eAreaLayout = 36,
        eDurationLayout = 38,
        eRangeLeft = 39,
    };
    // FUNCTION PC1.2.1 0x0059F9B0 XB1.2.1 ? PC1.2 0x0059F860 PC1.1 0x005922A0 PC1.0 0x005924A0 XB1.0 ?.
    EffectSettingMenu();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005923A0 PC1.0 0x005925A0 XB1.0 ? EffectSettingMenu::~EffectSettingMenu.
    virtual ~EffectSettingMenu() {}

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FAB0 XB1.2.1 0x8230A110 PC1.2 0x0059F960 PC1.1 0x005923B0 PC1.0 0x005925B0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FCD0 XB1.2.1 0x8230A250 PC1.2 0x0059FB80 PC1.1 0x005924F0 PC1.0 0x005926F0 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FF60 XB1.2.1 0x8230A310 PC1.2 0x0059FE10 PC1.1 0x00592E50 PC1.0 0x00593050 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FD50 XB1.2.1 0x8230B308 PC1.2 0x0059FC00 PC1.1 0x00592560 PC1.0 0x00592760 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Applies the slider values to the effect and updates the costs.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A0260 XB1.2.1 0x8230A800 PC1.2 0x005A0110 PC1.1 0x005927E0 PC1.0 0x005929E0 XB1.0 ?.
    virtual void DoIdle();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FC30 XB1.2.1 0x82309050 PC1.2 0x0059FAE0 PC1.1 0x00592750 PC1.0 0x00592950 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FF10 XB1.2.1 0x8230B4F0 PC1.2 0x0059FDC0 PC1.1 0x00592700 PC1.0 0x00592900 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);

    // Child tile with the given id, for the scrolled lists.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FA20 XB1.2.1 0x823090B8 PC1.2 0x0059F8D0 PC1.1 0x00592310 PC1.0 0x00592510 XB1.0 ?.
    Tile* GetTileByID(SInt32 id);
    // Removes the effect from the item being made.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FE30 XB1.2.1 0x8230B480 PC1.2 0x0059FCE0 PC1.1 0x00592E10 PC1.0 0x00593010 XB1.0 ?.
    void RemoveEffect(EffectItem* effect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FEC0 XB1.2.1 ? PC1.2 0x0059FD70 PC1.1 0x005926B0 PC1.0 0x005928B0 XB1.0 ?.
    void RestoreEffects(EffectItem* effect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FC60 XB1.2.1 0x8230A050 PC1.2 0x0059FB10 PC1.1 0x00592770 PC1.0 0x00592970 XB1.0 ?.
    static void Close();
    // Fills the menu from the effect.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FBF0 XB1.2.1 ? PC1.2 0x0059FAA0 PC1.1 0x00592630 PC1.0 0x00592830 XB1.0 ?.
    void AddEffect(EffectItem* effect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059FE70 XB1.2.1 ? PC1.2 0x0059FD20 PC1.1 0x00592660 PC1.0 0x00592860 XB1.0 ?.
    void SetParentMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateParentMenu();
    // Opens the menu for an effect, a copy of it when adding a new one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A08E0 XB1.2.1 0x82309180 PC1.2 0x005A0790 PC1.1 0x00593140 PC1.0 0x00593340 XB1.0 ?.
    static Tile* Create(EffectItem* apEffect, bool abNew);

private:
    Tile* pFocus;                   // 28 id 1. Name src: OR PDB
    Tile* pEffectIcon;                   // 2C id 2. Name src: OR PDB
    Tile* pEffectName;                   // 30 id 3. Name src: OR PDB
    Tile* pAttributeButton;                   // 34 id 31. Name src: OR PDB
    Tile* pSkillButton;                   // 38 id 32. Name src: OR PDB
    Tile* pRangeButton;                   // 3C id 33. Name src: OR PDB
    Tile* pMagnitudeLayout;                   // 40 id 34. Name src: OR PDB
    Tile* pMagnitudeSlider;                   // 44 id 14. Name src: OR PDB
    Tile* pMagnitudeSliderMarker;                   // 48 id 15. Name src: OR PDB
    Tile* pAreaLayout;                   // 4C id 36. Name src: OR PDB
    Tile* pAreaSlider;                   // 50 id 16. Name src: OR PDB
    Tile* pAreaSliderMarker;                   // 54 id 17. Name src: OR PDB
    Tile* pDurationSlider;                   // 58 id 18. Name src: OR PDB
    Tile* pDurationSliderMarker;                   // 5C id 19. Name src: OR PDB
    Tile* pOkButton;                   // 60 id 21. Name src: OR PDB
    Tile* pDeleteButton;                   // 64 id 22. Name src: OR PDB
    Tile* pExitButton;                   // 68 id 23. Name src: OR PDB
    Tile* pLastFocus;                   // 6C. Name src: OR PDB
    char cDelayFocusHide;                    // 70. Name src: OR PDB
    bool bNew;                     // 71. Name src: OR PDB
public:
    UInt8 pad72[2];                 // 72. Name src: inferred
private:
    float fMouseDownX;                    // 74 scroll offset. Name src: OR PDB
    SpellMakingMenu* pSpellMakingMenu;                    // 78. Name src: OR PDB
    EnchantmentMenu* pEnchantmentMenu;                    // 7C. Name src: OR PDB
    SInt32 nSaveArea;                   // 80 area. Name src: OR PDB
    SInt32 nSaveMagnitude;                   // 84 magnitude. Name src: OR PDB
    SInt32 nSaveDuration;                   // 88 duration. Name src: OR PDB
    MagicSystem::Range nSaveRange;                   // 8C range. Name src: OR PDB
    ActorValue::Index nSaveActorValueIndex;                   // 90 actor value. Name src: OR PDB
public:
    EffectItem* pEffect;              // 94 effect being edited. Name src: OR PDB
    LOCK_LEVEL eCurLockLevel;                   // 98 lock level index. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059FC30 XB1.2.1 0x82309050 PC1.2 0x0059FAE0 PC1.1 0x00592750 PC1.0 0x00592950 XB1.0 ?.
// FUNCTION PC1.2.1 0x0059FC20 XB1.2.1 0x8230B560 PC1.2 0x0059FAD0 PC1.1 0x00592300 PC1.0 0x00592500 XB1.0 ?.
inline SInt32 EffectSettingMenu::GetClass()
{
    return 0x413;
}

#endif
