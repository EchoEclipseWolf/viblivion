// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/ControlsMenu.cpp).
#include <mbstring.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/ControlsMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#ifdef XENON
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/XNotifyListener.h"
#endif
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectREFR.h"
#include "Types.h"
#include <windows.h>
#include "TESShared/MenuGameSettings.h"
#ifdef TES4_GAMEPAD_UI
#include "Port/Platform.h"
#endif
extern SettingT<GameSettingCollection> sNo;
extern SettingT<GameSettingCollection> sNoDevice;

// FUNCTION PC1.2.1 0x00587520 XB1.2.1 0x822E7988 PC1.2 0x005874F0 PC1.1 0x0057A950 PC1.0 0x0057AB20 XB1.0 ?.
// FUNCTION PC1.2.1 0x005874A0 XB1.2.1 ? PC1.2 0x00587470 PC1.1 0x0057A8F0 PC1.0 0x0057AAC0 XB1.0 ?.
ControlsMenu::ControlsMenu()
{
    memset(pTiles, 0, sizeof(pTiles));
    memset(nControlValues, 0, sizeof(nControlValues));
    eCurrentDevice = DEVICE_NONE;
    bUpdate = 0;
    pActive = 0;
    bSuppress = 0;
}

#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059B6E0 XB1.2.1 - PC1.2 0x0059B600 PC1.1 0x0058E1A0 PC1.0 0x0058E3A0 XB1.0 -.
void ControlsMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (GetIndex(aiID) == eSensitivityMarker)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorX();
        float fmarker = ((float)v - pTiles[4]->GetRealX()) / apTarget->GetFloat(Tile::eUser8);
        apTarget->Set(Tile::eUser9, -1000000000.0f);
        apTarget->Set(Tile::eUser9, (float)(int)fmarker);
        apTarget->Set(Tile::eUser9, 0.0f);
    }
    else if (GetIndex(aiID) == eVerticalScrollMarker)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorY();
        float fmarker = ((float)v - pTiles[1]->GetRealY()) / apTarget->GetFloat(Tile::eUser8);
        apTarget->Set(Tile::eUser9, -1000000000.0f);
        apTarget->Set(Tile::eUser9, (float)(int)fmarker);
        apTarget->Set(Tile::eUser9, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059B850 XB1.2.1 - PC1.2 0x0059B770 PC1.1 0x0058E300 PC1.0 0x0058E500 XB1.0 -.
void ControlsMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID > 13)
    {
        SInt32 scroll = (SInt32)InterfaceManager::Instance(false, true)->GetMouseWheel() / 120;
        pTiles[2]->Set(Tile::eUser9, (float)-scroll);
        pTiles[2]->Set(Tile::eUser9, 0.0f);
    }
}

#endif

// Control settings.
// GLOBAL PC1.2.1 0x00B14EC8 XB1.2.1 ? PC1.2 0x00B14EC8 PC1.1 0x00AFDF30 PC1.0 0x00AE47D0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickMoveFrontBack;
// GLOBAL PC1.2.1 0x00B14ED0 XB1.2.1 ? PC1.2 0x00B14ED0 PC1.1 0x00AFDF54 PC1.0 0x00AE47FC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickMoveLeftRight;
// GLOBAL PC1.2.1 0x00B14ED8 XB1.2.1 ? PC1.2 0x00B14ED8 PC1.1 0x00AFDED4 PC1.0 0x00AE477C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickLookUpDown;
// GLOBAL PC1.2.1 0x00B14EE0 XB1.2.1 ? PC1.2 0x00B14EE0 PC1.1 0x00AFDF94 PC1.0 0x00AE483C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickLookLeftRight;
// GLOBAL PC1.2.1 0x00B14EE8 XB1.2.1 ? PC1.2 0x00B14EE8 PC1.1 0x00AFDFA4 PC1.0 0x00AE484C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMouseSensitivity;
// GLOBAL PC1.2.1 0x00B14F38 XB1.2.1 ? PC1.2 0x00B14F38 PC1.1 0x00AFDF9C PC1.0 0x00AE4844 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bInvertYValues;
// GLOBAL PC1.2.1 0x00B38EF0 XB1.2.1 ? PC1.2 0x00B38EF0 PC1.1 0x00AF8844 PC1.0 0x00ADF8B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmReset1;
// GLOBAL PC1.2.1 0x00B38EF8 XB1.2.1 ? PC1.2 0x00B38EF8 PC1.1 0x00AF85CC PC1.0 0x00ADF240 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmReset2;
extern SettingT<GameSettingCollection> sYes;


#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059C5E0 XB1.2.1 - PC1.2 0x0059C500 PC1.1 0x0058EFF0 PC1.0 0x0058F1F0 XB1.0 -.
void ControlsMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (pActive)
        return;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (aiID > 0 && aiID <= 0xD)
#endif
    switch (aiID)
    {
    case 1:
        if (this->pMenu->GetFloat(Tile::eUser0) == 2.0f)
            pMenu->Set(Tile::eUser0, 1.0f);
        else
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fMouseSensitivity.uValue.f = pTiles[4]->GetFloat(Tile::eUser7) * 0.000095f + 0.0005f;
#else
            fMouseSensitivity.uValue.f = pTiles[4]->GetFloat(Tile::eUser7) / 100.0 * 0.0095f + 0.0005f;
#endif
            appMain->GetControls()->SaveControls();
#ifdef TES4_GAMEPAD_UI
            HUDInfoMenu::UpdateActivateButton(0);   // the activate prompt's pad glyph
#endif
            Close();
            OptionsMenu::Show();
        }
        break;
    case 10:
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        BSStringT<char> strconfirm;
        char tmp[16];
        const char** entry = psDevice[eCurrentDevice];
        strcpy(tmp, entry ? *entry : 0);
        _mbsupr((unsigned char*)tmp);
        strconfirm.SPrintF("%s %s %s?", sConfirmReset1.String(), tmp, sConfirmReset2.String());
        Interface::CreateMessageMenu(strconfirm.m_data, ConfirmResetToDefaults, 1, sNo.String(), sYes.String(), 0);
        break;
    }
    case 12:
    case 13:
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        if (GetIndex(aiID) == eDeviceLeft ? GetPrevActiveDevice() : GetNextActiveDevice())
            bUpdate = 1;
        else
        {
            Close();
            OptionsMenu::Show();
        }
        break;
    }
    case 9:
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        this->pMenu->Set(Tile::eUser0, 2.0f);
        break;
    case 8:
        InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
        iJoystickMoveFrontBack.uValue.i ^= iJoystickLookUpDown.uValue.i;
        iJoystickLookUpDown.uValue.i ^= iJoystickMoveFrontBack.uValue.i;
        iJoystickMoveFrontBack.uValue.i ^= iJoystickLookUpDown.uValue.i;
        iJoystickMoveLeftRight.uValue.i ^= iJoystickLookLeftRight.uValue.i;
        iJoystickLookLeftRight.uValue.i ^= iJoystickMoveLeftRight.uValue.i;
        iJoystickMoveLeftRight.uValue.i ^= iJoystickLookLeftRight.uValue.i;
        this->bUpdate = 1;
        break;
    case 7:
        InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
        bInvertYValues.uValue.b = !bInvertYValues.uValue.b;
        SetOnOffText(apTarget, bInvertYValues);
        break;
    }
    if ((SInt32)aiID > 0xD && !bSuppress)
        MakeActiveTile(apTarget);
}

#ifdef TES4_GAMEPAD_UI
bool ControlsMenu::DoGamepad(Interface::enumGamepadButtons aeButton, float afValue)
{
    if (!Interface::IsTopMenuID((Interface::enumMenus)0x3FD))
        return false;
    if (pActive)
    {
        if (eCurrentDevice != DEVICE_JOYSTICK && aeButton == Interface::eButtonB)
            bUpdate = 1;   // a key or mouse row: B gives up waiting
        return aeButton != Interface::eButtonNone;   // on the joystick page the press is DoIdle's new binding
    }
    if (aeButton == Interface::eButtonB)
    {
        DoClick(1, pTiles[eReturnButton]);
        return true;
    }
    if (aeButton == Interface::eButtonY && pMenu->GetFloat(Tile::eUser0) == 2.0f)
    {
        DoClick(10, pTiles[eDefaults]);
        return true;
    }
    return false;
}
#endif
#endif

#if defined(XENON) || defined(TES4_GAMEPAD_UI)
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A750B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fXenonHorizLookSpeed("fXenonHorizLookSpeed:Controls", 1500.0f);
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A750B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fXenonVertLookSpeed("fXenonVertLookSpeed:Controls", 1200.0f);
// Name src: inferred
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF115D PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
#ifdef XENON
bool g_bXenonVibration;
#else
bool g_bXenonVibration = true;   // no profile to load it from
#endif
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A73EC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
extern SettingT<GameSettingCollection> sXBox360Controller;
#endif
#ifdef XENON

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82303828 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool ControlsMenu::DoGamepad(Interface::enumGamepadButtons aeButton, float afValue)
{
    if (!Interface::IsTopMenuID((Interface::enumMenus)0x3FD))
        return false;
    if (pActive)
        return true;
    if (aeButton == Interface::eButtonB)
    {
        if (pMenu->GetFloat(Tile::eUser2) == 1.0f)
        {
            float fVert = pTiles[4]->GetFloat(Tile::eUser7) * 18.0f + 200.0f;
            float fHoriz = pTiles[6]->GetFloat(Tile::eUser7) * 18.0f + 200.0f;
            if (fXenonVertLookSpeed.uValue.f != fVert || fXenonHorizLookSpeed.uValue.f != fHoriz)
                XGamerProfile::Instance()->bSettingsChanged = true;
            fXenonVertLookSpeed.uValue.f = fVert;
            fXenonHorizLookSpeed.uValue.f = fHoriz;
            HUDInfoMenu::UpdateActivateButton(0);
            Close();
            OptionsMenu::Show();
            return true;
        }
        pMenu->Set(Tile::eUser2, 1.0f);
        return false;
    }
    if (aeButton == Interface::eButtonY)
    {
        if (pMenu->GetFloat(Tile::eUser2) == 2.0f)
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
            BSStringT<char> strconfirm;
            strconfirm.SPrintF("%s %s %s?", sConfirmReset1.String(), sXBox360Controller.String(), sConfirmReset2.String());
            Interface::CreateMessageMenu(strconfirm.m_data, ConfirmResetToDefaults, 1, sNo.String(), sYes.String(), 0);
            return true;
        }
        return false;
    }
    if (aeButton == Interface::eButtonX)
    {
        if (pMenu->GetFloat(Tile::eUser2) == 1.0f)
            pMenu->Set(Tile::eUser2, 2.0f);
        return false;
    }
    if (aeButton == Interface::eButtonA)
    {
        Tile* pFocus = InterfaceManager::Instance(false, false)->pMouseOverTarget;
        if (pFocus && pFocus->GetFloat(Tile::eID) > 10.0f)
        {
            MakeActiveTile(pFocus);
            appMain->GetControls()->ClearMenuButton(Interface::eButtonA);
            return true;
        }
        if (pFocus == pTiles[8])
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
            bInvertYValues.uValue.b = !bInvertYValues.uValue.b;
            if (pFocus)
                SetOnOffText(pFocus, bInvertYValues.uValue.b);
            XGamerProfile::Instance()->bSettingsChanged = true;
        }
        else if (pFocus == pTiles[9])
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
            g_bXenonVibration = !g_bXenonVibration;
            if (pFocus)
                SetOnOffText(pFocus, g_bXenonVibration);
            XGamerProfile::Instance()->bSettingsChanged = true;
        }
    }
    return false;
}
#endif

// Key, mouse button and joystick names.
// GLOBAL PC1.2.1 0x00B38EB0 XB1.2.1 ? PC1.2 0x00B38EB0 PC1.1 0x00AF7D8C PC1.0 0x00ADF460 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sButton;
// GLOBAL PC1.2.1 0x00B38EB8 XB1.2.1 ? PC1.2 0x00B38EB8 PC1.1 0x00AF880C PC1.0 0x00ADF870 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sLook;
// GLOBAL PC1.2.1 0x00B38EC0 XB1.2.1 ? PC1.2 0x00B38EC0 PC1.1 0x00AF8774 PC1.0 0x00ADE790 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMove;
// GLOBAL PC1.2.1 0x00B38ED0 XB1.2.1 ? PC1.2 0x00B38ED0 PC1.1 0x00AF8678 PC1.0 0x00ADF720 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sKeyLocked;
// Time the next joystick hat input is accepted.
// GLOBAL PC1.2.1 0x00B3B28C XB1.2.1 ? PC1.2 0x00B3B28C PC1.1 0x00AFBD18 PC1.0 0x00AE2770 XB1.0 ?. Name src: inferred
UInt32 g_uiNextJoystickBindTime;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059BD80 XB1.2.1 0x823030F8 PC1.2 0x0059BCA0 PC1.1 0x0058E810 PC1.0 0x0058EA10 XB1.0 ?.
void ControlsMenu::DoIdle()
{
#ifdef XENON
    if (Interface::GetTopMenuID() == 0x3FD)
    {
        if (bUpdate)
        {
            for (NiTListIterator node = pTiles[2]->xChildren.GetHeadPos(); node;)
            {
                Tile* pchild = pTiles[2]->xChildren.GetNext(node);
                USERACTIONS eaction = (USERACTIONS)((SInt32)pchild->GetFloat(Tile::eID) - 0xB);
                pchild->Set(0xFB1, Controls::cPadControlMap[eaction][0] - 6);
                pchild->Set(Tile::eTarget, 2.0f);
                pchild->Set(Tile::eRed, 117.0f);
                pchild->Set(Tile::eGreen, 59.0f);
                pchild->Set(Tile::eBlue, 33.0f);
            }
            if (pActive)
            {
                pTiles[0]->Set(Tile::eUser3, fSaveValue[0]);
                pTiles[0]->Set(Tile::eUser4, fSaveValue[1]);
                pMenu->Set(Tile::eUser1, 2.0f);
                pActive = 0;
            }
            bUpdate = 0;
        }
        if (pActive)
        {
            pActive->Set(Tile::eMouseOver, 1.0f);
            USERACTIONS eaction = (USERACTIONS)((SInt32)pActive->GetFloat(Tile::eID) - 0xB);
            Controls* pControls = appMain->GetControls();
            for (SInt32 nButton = 0; nButton < XInputManager::NUM_BUTTONS; nButton++)
            {
                if (pControls->GetPadButtonState(nButton) & 0x10)
                {
                    bUpdate = pControls->SetControl(eaction, nButton);
                    InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
                    if (bUpdate)
                        XGamerProfile::Instance()->bSettingsChanged = true;
                    else
                        Interface::CreateMessageMenu(sKeyLocked.String(), 0, 1, sOk.String(), 0);
                    break;
                }
            }
        }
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
    if (bUpdate)
    {
        const char** control = psDevice[eCurrentDevice];
        pMenu->Set(Tile::eUser5, control ? *control : 0);
        for (NiTListIterator node = pTiles[3]->xChildren.GetHeadPos(); node;)
        {
            Tile* pchild = pTiles[3]->xChildren.GetNext(node);
            USERACTIONS eaction = (USERACTIONS)((SInt32)pchild->GetFloat(Tile::eID) - 0xE);
            UInt8 ucControl = appMain->GetControls()->cControlMap[this->eCurrentDevice][eaction];
            BSStringT<char> strControl;
            if (ucControl == 0xFF)
                strControl.Set("--", 0);
            else if (eCurrentDevice == DEVICE_KEYBOARD && ucControl < 0xEE && psKeyboard[ucControl])
                strControl.SPrintF("%s", psKeyboard[ucControl]->uValue.str);
            else if (eCurrentDevice == DEVICE_MOUSE && ucControl < 9 && psMouse[ucControl])
                strControl.SPrintF("%s", psMouse[ucControl]->uValue.str);
            else if (eCurrentDevice == DEVICE_JOYSTICK)
            {
#ifdef TES4_GAMEPAD_UI  // an Xbox-layout pad names its buttons (Port/SDL/InputSDL.cpp order)
                static const char* const kapPadButton[12] = { "A", "B", "X", "Y", "LB", "RB", "Back", "Start", "LS", "RS", "LT", "RT" };
                if (port::InputPadIsController(0) && ucControl < 12)
                    strControl.Set(kapPadButton[ucControl], 0);
                else
#endif
                if (ucControl < appMain->GetControls()->GetButtonCount(0))
                    strControl.SPrintF("%s %d", sButton.String(), ucControl + 1);
                else if (ucControl >= 0x20 && ucControl < 0x28 && psJoystick[ucControl - 0x20])
                    strControl.SPrintF("%s", psJoystick[ucControl - 0x20]->uValue.str);
                else
                    strControl.Set("--", 0);
            }
            else
                strControl.SPrintF("%d", ucControl);
            pchild->Set(Tile::eUser3, strControl.m_data);
            pchild->Set(Tile::eTarget, 2.0f);
            pchild->Set(Tile::eRed, 117.0f);
            pchild->Set(Tile::eGreen, 59.0f);
            pchild->Set(Tile::eBlue, 33.0f);
        }
        if (iJoystickMoveLeftRight.uValue.i== 1)
        {
            this->pMenu->Set(Tile::eUser2, sMove.String());
            pMenu->Set(Tile::eUser3, sLook.String());
        }
        else
        {
            pMenu->Set(Tile::eUser2, sLook.String());
            pMenu->Set(Tile::eUser3, sMove.String());
        }
        if (pActive)
        {
            pTiles[11]->Set(Tile::eTarget, 2.0f);
            pTiles[12]->Set(Tile::eTarget, 2.0f);
            ((Tile*)this->pActive)->Set(Tile::eMouseOver, 0.0f);
            pTiles[1]->Set(Tile::eUser3, fSaveValue[0]);
            pTiles[1]->Set(Tile::eUser4, fSaveValue[1]);
            pMenu->Set(Tile::eUser4, 2.0f);
            this->pActive = 0;
        }
        this->bUpdate = 0;
    }
    else if (appMain->GetControls()->GetMouseButton(0, 2))
        bSuppress = 0;
    if (!this->pActive)
        return;
    ((Tile*)this->pActive)->Set(Tile::eMouseOver, 1.0f);
    USERACTIONS eaction = (USERACTIONS)((SInt32)((Tile*)this->pActive)->GetFloat(Tile::eID) - 0xE);
    switch (eCurrentDevice)
    {
    case DEVICE_JOYSTICK:
    {
        for (SInt32 nButton = 0; !this->bUpdate && nButton < appMain->GetControls()->GetButtonCount(0); nButton++)
        {
#ifdef TES4_GAMEPAD_UI  // not the pad press that picked the row
            if (appMain->GetControls()->GetJoystickButton(0, nButton, 1) && GetTickCount() >= g_uiNextJoystickBindTime)
#else
            if (appMain->GetControls()->GetJoystickButton(0, nButton, 1))
#endif
            {
                this->bUpdate = appMain->GetControls()->SetControl(eaction, DEVICE_JOYSTICK, nButton);
                InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
            }
        }
        for (SInt32 nDIKey = 0; !this->bUpdate && nDIKey < appMain->GetControls()->GetHatCount(0); nDIKey++)
        {
            SInt32 nHat = appMain->GetControls()->GetJoystickHat(0, nDIKey);
            this->bUpdate = (nHat != -1 && GetTickCount() >= g_uiNextJoystickBindTime && appMain->GetControls()->SetControl(eaction, DEVICE_JOYSTICK, nHat)) ? 1 : 0;
            InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
            if (this->bUpdate)
                g_uiNextJoystickBindTime = GetTickCount() + 100;
        }
        if (!appMain->GetControls()->GetUserAction(UACTN_OPTIONSMENU, TF_PRESSED))
            return;
        this->bUpdate = 1;
        appMain->GetControls()->SetActionMapping(eaction, DEVICE_JOYSTICK, 0xFF);
        InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
        return;
    }
    case DEVICE_MOUSE:
    {
        SInt32 nButton = 0;
        for (; !this->bUpdate && nButton < appMain->GetControls()->GetMouseButtonCount(); nButton++)
        {
            if (appMain->GetControls()->GetMouseButton(nButton, 1))
            {
                InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
                this->bUpdate = appMain->GetControls()->SetControl(eaction, DEVICE_MOUSE, nButton);
            }
        }
        if (appMain->GetControls()->GetUserAction(UACTN_OPTIONSMENU, TF_PRESSED))
        {
            this->bUpdate = 1;
            appMain->GetControls()->SetActionMapping(eaction, DEVICE_MOUSE, 0xFF);
            InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
        }
        if (this->bUpdate && nButton == 1)
            this->bSuppress = 1;
        return;
    }
    case DEVICE_KEYBOARD:
    {
        for (SInt32 ucControl = 0; !(ucControl & 0x100); ucControl++)
        {
            if (appMain->GetControls()->GetKeyboardButton(ucControl, 1))
            {
                this->bUpdate = (appMain->GetControls()->SetControl(eaction, DEVICE_KEYBOARD, ucControl) || ucControl == 1) ? 1 : 0;
                InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
                if (!this->bUpdate)
                    Interface::CreateMessageMenu(sKeyLocked.String(), 0, 1, sOk.String(), 0);
                return;
            }
        }
        return;
    }
    }
#endif
}


// Name src: inferred.
// FUNCTION PC1.2.1 0x0059B670 XB1.2.1 ? PC1.2 0x0059B590 PC1.1 0x0058E110 PC1.0 0x0058E310 XB1.0 ?.
UInt32 ControlsMenu::IsRemappableControl(UInt32 auiControl)
{
    if (auiControl == 0 || auiControl == 1 || auiControl == 2 || auiControl == 3 || auiControl == 4
        || auiControl == 5 || auiControl == 6 || auiControl == 7 || auiControl == 8 || auiControl == 9
        || auiControl == 10 || auiControl == 11 || auiControl == 12 || auiControl == 13 || auiControl == 14
        || auiControl == 15 || auiControl == 16 || auiControl == 26 || auiControl == 27 || auiControl == 28)
        return 1;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059B8C0 XB1.2.1 ? PC1.2 0x0059B7E0 PC1.1 0x0058E360 PC1.0 0x0058E560 XB1.0 ?.
void ControlsMenu::ConfirmResetToDefaults()
{
    if (Interface::GetMessageMenuResult() == 2)
    {
        Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eControlsMenu);
        ControlsMenu* pMenu = dynamic_cast<ControlsMenu*>(pTile ? pTile->GetMenu() : 0);
        if (pMenu)
        {
            appMain->GetControls()->ResetControlMap(pMenu->eCurrentDevice);
            pMenu->bUpdate = 1;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059B9E0 XB1.2.1 0x82303CC8 PC1.2 0x0059B900 PC1.1 0x0058E480 PC1.0 0x0058E680 XB1.0 ?.
void ControlsMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eControlsMenu);
    if (pTile)
    {
        ControlsMenu* pMenu = dynamic_cast<ControlsMenu*>(pTile->GetMenu());
        if (pMenu)
        {
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

// Whether the input device of a control scheme exists.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 IsSchemeAvailable(Controls* apInput, SInt32 aiScheme)
{
    switch (aiScheme)
    {
#ifdef TES4_SDL
    case 0:
    case 1:
        return 1;   // SDL always has a keyboard and mouse
#else
    case 0:
        return apInput->pKeyboardDevice != 0;
    case 1:
        return apInput->pMouseDevice != 0;
#endif
    case 2:
        return apInput->GetJoystickCount();
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059B920 XB1.2.1 ? PC1.2 0x0059B840 PC1.1 0x0058E3C0 PC1.0 0x0058E5C0 XB1.0 ?.
bool ControlsMenu::GetNextActiveDevice()
{
    UInt8 ucTries = 3;
    do
    {
        ++eCurrentDevice;
        if (IsSchemeAvailable(appMain->GetControls(), this->eCurrentDevice))
            break;
    } while (--ucTries);
    return ucTries > 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059B980 XB1.2.1 ? PC1.2 0x0059B8A0 PC1.1 0x0058E420 PC1.0 0x0058E620 XB1.0 ?.
bool ControlsMenu::GetPrevActiveDevice()
{
    UInt8 ucTries = 3;
    do
    {
        --eCurrentDevice;
        if (IsSchemeAvailable(appMain->GetControls(), this->eCurrentDevice))
            break;
    } while (--ucTries);
    return ucTries > 0;
}

// GLOBAL PC1.2.1 0x00B38EE0 XB1.2.1 ? PC1.2 0x00B38EE0 PC1.1 0x00AF84B0 PC1.0 0x00ADF568 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sInstructions1;
// GLOBAL PC1.2.1 0x00B38EE8 XB1.2.1 ? PC1.2 0x00B38EE8 PC1.1 0x00AF7E24 PC1.0 0x00ADEE98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sInstructions2;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059C3F0 XB1.2.1 0x823034B0 PC1.2 0x0059C310 PC1.1 0x0058EE30 PC1.0 0x0058F030 XB1.0 ?.
void ControlsMenu::MakeActiveTile(Tile* apSelectedTile)
{
    if (!apSelectedTile)
        return;
#ifdef XENON // no device arrows; the instructions always name the Xbox 360 controller
    NiTListItem<Tile*>* node = pTiles[2]->xChildren.m_pkHead;
    while (node)
    {
        Tile*& rpChild = node->m_element;
        node = node->m_pkNext;
        Tile* pchild = rpChild;
        if (pchild && pchild != apSelectedTile)
        {
            pchild->Set(Tile::eTarget, 1.0f);
            pchild->Set(Tile::eRed, 128.0f);
            pchild->Set(Tile::eGreen, 128.0f);
            pchild->Set(Tile::eBlue, 128.0f);
        }
    }
    fSaveValue[0] = pTiles[0]->GetFloat(Tile::eUser3);
    fSaveValue[1] = pTiles[0]->GetFloat(Tile::eUser4);
    pTiles[0]->Set(Tile::eUser3, 0.0f);
    pTiles[0]->Set(Tile::eUser4, 0.0f);
    pMenu->Set(Tile::eUser1, 1.0f);
    BSStringT<char> strinstructions;
    strinstructions.SPrintF("%s %s %s", sInstructions1.String(), sXBox360Controller.String(), sInstructions2.String());
    pTiles[3]->Set(Tile::eString, strinstructions.m_data);
    pActive = (Tile*)apSelectedTile;
#else
#ifdef TES4_GAMEPAD_UI
    g_uiNextJoystickBindTime = GetTickCount() + 250;   // the pad button that picked the row binds nothing
#endif
    NiTListItem<Tile*>* node = pTiles[3]->xChildren.m_pkHead;
    while (node)
    {
        Tile*& rpChild = node->m_element;
        node = node->m_pkNext;
        Tile* pchild = rpChild;
        if (pchild && pchild != apSelectedTile)
        {
            pchild->Set(Tile::eTarget, 1.0f);
            pchild->Set(Tile::eRed, 128.0f);
            pchild->Set(Tile::eGreen, 128.0f);
            pchild->Set(Tile::eBlue, 128.0f);
        }
    }
    Tile* pTile11 = pTiles[11];
    pTile11->Set(Tile::eTarget, 1.0f);
    Tile* pTile12 = pTiles[12];
    pTile12->Set(Tile::eTarget, 1.0f);
    fSaveValue[0] = pTiles[1]->GetFloat(Tile::eUser3);
    fSaveValue[1] = pTiles[1]->GetFloat(Tile::eUser4);
    Tile* pTileX = pTiles[1];
    pTileX->Set(Tile::eUser3, 0.0f);
    Tile* pTile = pTiles[1];
    pTile->Set(Tile::eUser4, 0.0f);
    this->GetMenuTile()->Set(Tile::eUser4, 1.0f);
    BSStringT<char> strinstructions;
    char tmp[16];
    const char** entry = psDevice[eCurrentDevice];
    strcpy(tmp, entry ? *entry : 0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 lower-case the device name inside the SPrintF argument list (args evaluated right to left).
    strinstructions.SPrintF("%s %s %s", sInstructions1.String(), _mbslwr((unsigned char*)tmp), sInstructions2.String());
#else
    const char* s2 = sInstructions2.String();
    unsigned char* dev = _mbslwr((unsigned char*)tmp);
    strinstructions.SPrintF("%s %s %s", sInstructions1.String(), dev, s2);
#endif
    pTiles[10]->Set(Tile::eString, strinstructions.m_data);
    pActive = (Tile*)apSelectedTile;
#endif
}

extern SettingT<GameSettingCollection> sOk;
// GLOBAL PC1.2.1 0x00B14EE8 XB1.2.1 ? PC1.2 0x00B14EE8 PC1.1 0x00AFDFA4 PC1.0 0x00AE484C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMouseSensitivity;
// GLOBAL PC1.2.1 0x00B14F38 XB1.2.1 ? PC1.2 0x00B14F38 PC1.1 0x00AFDF9C PC1.0 0x00AE4844 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bInvertYValues;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059BA40 XB1.2.1 0x82302B48 PC1.2 0x0059B960 PC1.1 0x0058E4E0 PC1.0 0x0058E6E0 XB1.0 ?.
bool ControlsMenu::Create()
{
    Tile* pOld = (Tile*)Tile::GetMenuByClass(Interface::eControlsMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
    Tile* pTile = pManager->GetMenusRoot()->ReadFile("Data\\Menus\\Options\\controls_menu.xml");
    Menu* pBase = pTile->GetMenu();
    if (!pBase)
        return false;
    if (pBase->GetClass() == 0x3FD)
    {
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        ControlsMenu* pMenu = dynamic_cast<ControlsMenu*>(pBase);
#ifdef XENON
        if (!pMenu->IsWellFormedMenu())
            return false;
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        pMenu->pTiles[4]->Set(Tile::eUser5, (fXenonVertLookSpeed.uValue.f - 200.0f) * 0.055555556f);
        pMenu->pTiles[4]->Set(Tile::eUser5, 0.0f);
        pMenu->pTiles[6]->Set(Tile::eUser5, (fXenonHorizLookSpeed.uValue.f - 200.0f) * 0.055555556f);
        pMenu->pTiles[6]->Set(Tile::eUser5, 0.0f);
        if (pMenu->pTiles[8])
            pMenu->SetOnOffText(pMenu->pTiles[8], bInvertYValues.uValue.b);
        if (pMenu->pTiles[9])
            pMenu->SetOnOffText(pMenu->pTiles[9], g_bXenonVibration);
        SInt32 iRow = 0;
        for (SInt32 i = 0; i < 35; i++)
        {
            if (!Controls::IsMappableAction(i))
                continue;
            Tile* pRow = pMenu->RenderTemplate(pMenu->pTiles[2], "xcontrols_template", 0);
            if (!pRow)
                continue;
            pRow->SetName(psUserActions[i] ? *psUserActions[i] : 0);
            pRow->Set(Tile::eID, (float)(i + 0xB));
            pRow->Set(Tile::eUser0, (float)iRow);
            iRow++;
            pRow->Set(Tile::eUser1, psUserActions[i] ? *psUserActions[i] : 0);
            pRow->Set(Tile::eHeight, pTile->GetFloat(Tile::eUser0));
            pRow->Set(Tile::eRed, pTile->GetFloat(Tile::eRed));
            pRow->Set(Tile::eGreen, pTile->GetFloat(Tile::eGreen));
            pRow->Set(Tile::eBlue, pTile->GetFloat(Tile::eBlue));
        }
        pMenu->pTiles[0]->Set(Tile::eUser5, -9999999.0f);
        pMenu->pTiles[0]->Set(Tile::eUser5, 0.0f);
        pMenu->fSaveValue[0] = pMenu->pTiles[0]->GetFloat(Tile::eUser3);
        pMenu->fSaveValue[1] = pMenu->pTiles[0]->GetFloat(Tile::eUser4);
        pMenu->bUpdate = 1;
        pBase->PrepForVisibility(0);
        return true;
#else
        if (!pMenu->GetNextActiveDevice())
            Interface::CreateMessageMenu(sNoDevice.uValue.str, 0, 1, sOk.uValue.str, 0);
        if (!pMenu->IsWellFormedMenu())
        {
            Warning("Controls Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        pMenu->pTiles[4]->Set(Tile::eUser5, (float)((fMouseSensitivity.uValue.f - 0.0005000000237487257f) / 0.009499999694526196f * 100.0f));
        pMenu->pTiles[4]->Set(Tile::eUser5, 0.0f);
        pMenu->SetOnOffText(pMenu->pTiles[6], bInvertYValues.uValue.b);
        if (!appMain->GetControls()->GetJoystickCount())
            pMenu->pTiles[7]->Set(Tile::eTarget, 1.0f);
        SInt32 iRow = 0;
        for (SInt32 i = 0; i < 0x1D; i++)
        {
            if (!(UInt8)IsRemappableControl(i))
                continue;
            Tile* pList = pMenu->pTiles[3];
            Tile* pRow = pMenu->RenderTemplate(pList, "controls_template", 0);
            if (!pRow)
                continue;
            pRow->Set(Tile::eID, (float)(i + 0xE));
            pRow->Set(Tile::eUser0, (float)iRow);
            iRow++;
            pRow->Set(Tile::eUser1, psUserActions[i] ? *psUserActions[i] : 0);
            pRow->Set(Tile::eHeight, pTile->GetFloat(Tile::eUser1));
            pRow->Set(Tile::eRed, pTile->GetFloat(Tile::eRed));
            pRow->Set(Tile::eGreen, pTile->GetFloat(Tile::eGreen));
            pRow->Set(Tile::eBlue, pTile->GetFloat(Tile::eBlue));
        }
        pMenu->pTiles[1]->Set(Tile::eUser5, -9999999.0f);
        pMenu->pTiles[1]->Set(Tile::eUser5, 0.0f);
        pMenu->fSaveValue[0] = pMenu->pTiles[1]->GetFloat(Tile::eUser3);
        pMenu->fSaveValue[1] = pMenu->pTiles[1]->GetFloat(Tile::eUser4);
        pMenu->bUpdate = 1;
        pBase->PrepForVisibility(0);
        return true;
#endif
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return false;
}
