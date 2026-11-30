// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/AudioMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/AudioMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include "Types.h"
#ifdef XENON
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/XNotifyListener.h"
#endif

// Saved volumes, declared with OptionsMenu::Show in OptionsMenu.cpp.

// FUNCTION PC1.2.1 0x00595350 XB1.2.1 0x822F8EE8 PC1.2 0x005952B0 PC1.1 0x00588800 PC1.0 0x005889B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00595150 XB1.2.1 ? PC1.2 0x005950B0 PC1.1 0x005880A0 PC1.0 0x00588250 XB1.0 ?.
AudioMenu::AudioMenu()
{
    pMasterScrollBar = 0;
    pMasterScrollMarker = 0;
    pVoiceScrollBar = 0;
    pVoiceScrollMarker = 0;
    pEffectsScrollBar = 0;
    pEffectsScrollMarker = 0;
    pFootStepsScrollBar = 0;
    pFootStepsScrollMarker = 0;
    pMusicScrollBar = 0;
    pMusicScrollMarker = 0;
    pReturnButton = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00595190 XB1.2.1 0x822F9640 PC1.2 0x005950F0 PC1.1 0x00588460 PC1.0 0x00588610 XB1.0 ?.
void AudioMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 12)
        pReturnButton = apTile;
    else if (aiID == 1)
        pMasterScrollBar = apTile;
    else if (aiID == 2)
        pMasterScrollMarker = apTile;
    else if (aiID == 3)
        pVoiceScrollBar = apTile;
    else if (aiID == 4)
        pVoiceScrollMarker = apTile;
    else if (aiID == 5)
        pEffectsScrollBar = apTile;
    else if (aiID == 6)
        pEffectsScrollMarker = apTile;
    else if (aiID == 7)
        pFootStepsScrollBar = apTile;
    else if (aiID == 8)
        pFootStepsScrollMarker = apTile;
    else if (aiID == 9)
        pMusicScrollBar = apTile;
    else if (aiID == 10)
        pMusicScrollMarker = apTile;
}

#ifndef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00595240 XB1.2.1 - PC1.2 0x005951A0 PC1.1 0x00588510 PC1.0 0x005886C0 XB1.0 -.
Tile* AudioMenu::GetTileByID(SInt32 id)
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
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00595790 XB1.2.1 0x822F96F0 PC1.2 0x005956F0 PC1.1 0x00588820 PC1.0 0x005889D0 XB1.0 ?.
void AudioMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0xC)
    {
#ifndef XENON // the Xbox does not store the volumes back into the default settings
        AudioManager* paudiomanager = appMain->GetAudioManager();
        AudioManager::fDefaultMasterVolume.uValue.f = paudiomanager->GetMasterVolume();
        AudioManager::fDefaultFootVolume.uValue.f = paudiomanager->GetFootVolume();
        AudioManager::fDefaultVoiceVolume.uValue.f = paudiomanager->GetVoiceVolume();
        AudioManager::fDefaultEffectsVolume.uValue.f = paudiomanager->GetEffectsVolume();
        AudioManager::fDefaultMusicVolume.uValue.f = paudiomanager->MediaGetVolume();
#endif
        Close();
        OptionsMenu::Show();
    }
    else if (aiID == 0xB)
    {
        pMasterScrollBar->Set(Tile::eUser5, -99999.0f);
        pMasterScrollBar->Set(Tile::eUser5, 100.0f);
        pMasterScrollBar->Set(Tile::eUser5, 0.0f);
        pMusicScrollBar->Set(Tile::eUser5, -99999.0f);
        pMusicScrollBar->Set(Tile::eUser5, 30.0f);
        pMusicScrollBar->Set(Tile::eUser5, 0.0f);
        pFootStepsScrollBar->Set(Tile::eUser5, -99999.0f);
        pFootStepsScrollBar->Set(Tile::eUser5, 80.0f);
        pFootStepsScrollBar->Set(Tile::eUser5, 0.0f);
        pVoiceScrollBar->Set(Tile::eUser5, -99999.0f);
        pVoiceScrollBar->Set(Tile::eUser5, 80.0f);
        pVoiceScrollBar->Set(Tile::eUser5, 0.0f);
        pEffectsScrollBar->Set(Tile::eUser5, -99999.0f);
        pEffectsScrollBar->Set(Tile::eUser5, 80.0f);
        pEffectsScrollBar->Set(Tile::eUser5, 0.0f);
    }
}

#ifndef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00595300 XB1.2.1 - PC1.2 0x00595260 PC1.1 0x00588040 PC1.0 0x005881D0 XB1.0 -.
bool AudioMenu::IsWellFormedMenu()
{
    return pMasterScrollBar && pMasterScrollMarker && pVoiceScrollBar && pVoiceScrollMarker && pEffectsScrollBar && pEffectsScrollMarker && pFootStepsScrollBar && pFootStepsScrollMarker && pMusicScrollBar && pMusicScrollMarker && pReturnButton;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00595740 XB1.2.1 0x822F95B0 PC1.2 0x005956A0 PC1.1 - PC1.0 - XB1.0 ?.
void AudioMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eAudioMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
        {
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00595940 XB1.2.1 0x822F9910 PC1.2 0x005958A0 PC1.1 0x005885A0 PC1.0 0x00588750 XB1.0 ?.
void AudioMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 2 || aiID == 4 || aiID == 6 || aiID == 8 || aiID == 0xA)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        Tile* pScrollBar = GetTileByID(aiID - 1);
        int v = pim->GetCursorX();
        float imarker = ((float)v - pScrollBar->GetRealX()) / apTarget->GetFloat(Tile::eUser8);
        apTarget->Set(Tile::eUser9, -1000000000.0f);
        apTarget->Set(Tile::eUser9, (float)(int)imarker);
        apTarget->Set(Tile::eUser9, 0.0f);
    }
}

// Applies the slider values to the audio manager.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00595A20 XB1.2.1 0x822F9B30 PC1.2 0x00595980 PC1.1 0x00588670 PC1.0 0x00588820 XB1.0 ?.
void AudioMenu::DoIdle()
{
    AudioManager* paudiomanager = appMain->GetAudioManager();
    SInt32 imastervolume = (SInt32)pMasterScrollBar->GetFloat(Tile::eUser7);
    SInt32 ifootvolume = (SInt32)pFootStepsScrollBar->GetFloat(Tile::eUser7);
    SInt32 ivoicevolume = (SInt32)pVoiceScrollBar->GetFloat(Tile::eUser7);
    SInt32 ieffectvolume = (SInt32)pEffectsScrollBar->GetFloat(Tile::eUser7);
    SInt32 imusicvolume = (SInt32)pMusicScrollBar->GetFloat(Tile::eUser7);
    bool bvolumeChanged = false;
    float masterValue = (float)imastervolume;
    if (paudiomanager->GetMasterVolume() * 100.0f != masterValue)
    {
        paudiomanager->SetMasterVolume(masterValue / 100.0f);
        bvolumeChanged = true;
    }
    float musicValue = (float)imusicvolume;
    if (paudiomanager->MediaGetVolume() * 100.0f != musicValue)
    {
        paudiomanager->MediaSetVolume(musicValue / 100.0f, true);
        bvolumeChanged = true;
    }
    float valueC4 = (float)ieffectvolume;
    if (paudiomanager->GetEffectsVolume() * 100.0f != valueC4)
    {
        paudiomanager->SetEffectsVolume(valueC4 / 100.0f);
        bvolumeChanged = true;
    }
    float valueBC = (float)ifootvolume;
    if (paudiomanager->GetFootVolume() * 100.0f != valueBC)
    {
        paudiomanager->SetFootVolume(valueBC / 100.0f);
        bvolumeChanged = true;
    }
    float valueC0 = (float)ivoicevolume;
    if (paudiomanager->GetVoiceVolume() * 100.0f != valueC0)
    {
        paudiomanager->SetVoiceVolume(valueC0 / 100.0f);
        bvolumeChanged = true;
    }
#ifdef XENON // the Xbox also flags the profile and closes when the guide signs the player out
    if (bvolumeChanged)
    {
        paudiomanager->VolumeChanged();
        XGamerProfile::Instance()->bSettingsChanged = true;
    }
    XNotifyListener* pListener = XNotifyListener::Instance();
    bool bClose = pListener->bSaveDeviceChanged;
    pListener->bSaveDeviceChanged = false;
    if (bClose)
    {
        Close();
        OptionsMenu::Show();
    }
#else
    if (bvolumeChanged)
        paudiomanager->VolumeChanged();
#endif
}

// Sets one volume slider: range 0..100, step 25, value. Inlined.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00595380 XB1.2.1 0x822F8F50 PC1.2 0x005952E0 PC1.1 0x00588100 PC1.0 0x005882B0 XB1.0 ?.
bool AudioMenu::Create()
{
    Tile* pOld = (Tile*)Tile::GetMenuByClass(Interface::eAudioMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
    Tile* pTile = pManager->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Options\\audio_menu.xml");
    Menu* pBase = pTile->GetMenu();
    if (!pBase)
        return false;
    if (pBase->GetClass() == 0x3F9)
    {
        pTile->UpdateChildren(0);
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        AudioMenu* pMenu = dynamic_cast<AudioMenu*>(pBase);
        if (!pMenu->IsWellFormedMenu())
        {
            Warning("Audio Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        AudioManager* pAudio = appMain->GetAudioManager();
        SInt32 iValue;
        float fVol;
        fVol = pAudio->GetMasterVolume();
        iValue = (SInt32)(fVol * 100.0f);
        pMenu->pMasterScrollBar->Set(Tile::eUser1, 0.0f);
        pMenu->pMasterScrollBar->Set(Tile::eUser2, 100.0f);
        pMenu->pMasterScrollBar->Set(Tile::eUser4, 25.0f);
        pMenu->pMasterScrollBar->Set(Tile::eUser5, (float)iValue);
        pMenu->pMasterScrollBar->Set(Tile::eUser5, 0.0f);
        fVol = pAudio->MediaGetVolume();
        iValue = (SInt32)(fVol * 100.0f);
        pMenu->pMusicScrollBar->Set(Tile::eUser1, 0.0f);
        pMenu->pMusicScrollBar->Set(Tile::eUser2, 100.0f);
        pMenu->pMusicScrollBar->Set(Tile::eUser4, 25.0f);
        pMenu->pMusicScrollBar->Set(Tile::eUser5, (float)iValue);
        pMenu->pMusicScrollBar->Set(Tile::eUser5, 0.0f);
        fVol = pAudio->GetFootVolume();
        iValue = (SInt32)(fVol * 100.0f);
        pMenu->pFootStepsScrollBar->Set(Tile::eUser1, 0.0f);
        pMenu->pFootStepsScrollBar->Set(Tile::eUser2, 100.0f);
        pMenu->pFootStepsScrollBar->Set(Tile::eUser4, 25.0f);
        pMenu->pFootStepsScrollBar->Set(Tile::eUser5, (float)iValue);
        pMenu->pFootStepsScrollBar->Set(Tile::eUser5, 0.0f);
        fVol = pAudio->GetVoiceVolume();
        iValue = (SInt32)(fVol * 100.0f);
        pMenu->pVoiceScrollBar->Set(Tile::eUser1, 0.0f);
        pMenu->pVoiceScrollBar->Set(Tile::eUser2, 100.0f);
        pMenu->pVoiceScrollBar->Set(Tile::eUser4, 25.0f);
        pMenu->pVoiceScrollBar->Set(Tile::eUser5, (float)iValue);
        pMenu->pVoiceScrollBar->Set(Tile::eUser5, 0.0f);
        fVol = pAudio->GetEffectsVolume();
        iValue = (SInt32)(fVol * 100.0f);
        pMenu->pEffectsScrollBar->Set(Tile::eUser1, 0.0f);
        pMenu->pEffectsScrollBar->Set(Tile::eUser2, 100.0f);
        pMenu->pEffectsScrollBar->Set(Tile::eUser4, 25.0f);
        pMenu->pEffectsScrollBar->Set(Tile::eUser5, (float)iValue);
        pMenu->pEffectsScrollBar->Set(Tile::eUser5, 0.0f);
        pBase->PrepForVisibility(0);
        return true;
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void AudioManager::SetEffectsVolume(float aEffectsVolume)
{
    fEffectsVolume = aEffectsVolume;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void AudioManager::SetFootVolume(float aFootVolume)
{
    fFootVolume = aFootVolume;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void AudioManager::SetMasterVolume(float aMasterVolume)
{
    fMasterVolume = aMasterVolume;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void AudioManager::SetVoiceVolume(float aVoiceVolume)
{
    fVoiceVolume = aVoiceVolume;
}
