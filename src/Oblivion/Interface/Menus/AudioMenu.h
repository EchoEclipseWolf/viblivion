// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/AudioMenu.h).
#ifndef OBLIVION_AUDIOMENU_H
#define OBLIVION_AUDIOMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS AudioMenu. Name src: EXE
class AudioMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eMasterScrollBar = 1,
        eMasterScrollMarker = 2,
        eVoiceScrollBar = 3,
        eVoiceScrollMarker = 4,
        eEffectsScrollBar = 5,
        eEffectsScrollMarker = 6,
        eFootStepsScrollBar = 7,
        eFootStepsScrollMarker = 8,
        eMusicScrollBar = 9,
        eMusicScrollMarker = 10,
        eDefaultsButton = 11,
        eReturnButton = 12,
    };
    // FUNCTION PC1.2.1 0x00595350 XB1.2.1 0x822F8EE8 PC1.2 0x005952B0 PC1.1 0x00588800 PC1.0 0x005889B0 XB1.0 ?.
    AudioMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00595380 XB1.2.1 0x822F8F50 PC1.2 0x005952E0 PC1.1 0x00588100 PC1.0 0x005882B0 XB1.0 ?.
    static bool Create();
#ifndef XENON
    static void SaveVolumes();
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00595190 XB1.2.1 0x822F9640 PC1.2 0x005950F0 PC1.1 0x00588460 PC1.0 0x00588610 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005952F0 XB1.2.1 0x822F9E80 PC1.2 0x00595250 PC1.1 0x005880E0 PC1.0 0x00588290 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00595940 XB1.2.1 0x822F9910 PC1.2 0x005958A0 PC1.1 0x005885A0 PC1.0 0x00588750 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00595A20 XB1.2.1 0x822F9B30 PC1.2 0x00595980 PC1.1 0x00588670 PC1.0 0x00588820 XB1.0 ?.
    virtual void DoIdle();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00595790 XB1.2.1 0x822F96F0 PC1.2 0x005956F0 PC1.1 0x00588820 PC1.0 0x005889D0 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00595740 XB1.2.1 0x822F95B0 PC1.2 0x005956A0 PC1.1 - PC1.0 - XB1.0 ?.
    static void Close();
    // Whether all eleven tiles were found.
    bool IsWellFormedMenu();
    Tile* GetTileByID(SInt32 id);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005880F0 PC1.0 0x005882A0 XB1.0 ?.
    virtual ~AudioMenu() {}

private:
    Tile* pMasterScrollBar; // 28. Name src: OR PDB
    Tile* pMasterScrollMarker; // 2C. Name src: OR PDB
    Tile* pVoiceScrollBar; // 30. Name src: OR PDB
    Tile* pVoiceScrollMarker; // 34. Name src: OR PDB
    Tile* pEffectsScrollBar; // 38. Name src: OR PDB
    Tile* pEffectsScrollMarker; // 3C. Name src: OR PDB
    Tile* pFootStepsScrollBar; // 40. Name src: OR PDB
    Tile* pFootStepsScrollMarker; // 44. Name src: OR PDB
    Tile* pMusicScrollBar; // 48. Name src: OR PDB
    Tile* pMusicScrollMarker; // 4C. Name src: OR PDB
    Tile* pReturnButton; // 50. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005952F0 XB1.2.1 0x822F9E80 PC1.2 0x00595250 PC1.1 0x005880E0 PC1.0 0x00588290 XB1.0 ?.
inline SInt32 AudioMenu::GetClass()
{
    return 0x3F9;
}

#ifdef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
__forceinline Tile* AudioMenu::GetTileByID(SInt32 id)
{
    if (id == 0xC)
        return pReturnButton;
    if (id == 1)
        return pMasterScrollBar;
    if (id == 2)
        return pMasterScrollMarker;
    if (id == 3)
        return pVoiceScrollBar;
    if (id == 4)
        return pVoiceScrollMarker;
    if (id == 5)
        return pEffectsScrollBar;
    if (id == 6)
        return pEffectsScrollMarker;
    if (id == 7)
        return pFootStepsScrollBar;
    if (id == 8)
        return pFootStepsScrollMarker;
    if (id == 9)
        return pMusicScrollBar;
    if (id == 10)
        return pMusicScrollMarker;
    return 0;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
__forceinline bool AudioMenu::IsWellFormedMenu()
{
    return pMasterScrollBar && pMasterScrollMarker && pVoiceScrollBar && pVoiceScrollMarker && pEffectsScrollBar && pEffectsScrollMarker && pFootStepsScrollBar && pFootStepsScrollMarker && pMusicScrollBar && pMusicScrollMarker && pReturnButton;
}
#endif

#endif
