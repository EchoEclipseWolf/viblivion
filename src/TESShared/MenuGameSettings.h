// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/MenuGameSettings.h).
#ifndef TESSHARED_MENUGAMESETTINGS_H
#define TESSHARED_MENUGAMESETTINGS_H

class Setting;

extern const char** psDevice[3];
extern Setting* pfEnchantEffectLimits[6];
extern const char** psUserActions[29];
extern Setting* psWeaponTypes[6];
extern Setting* psMouse[9];
extern Setting* psKeyboard[238];
extern Setting* psJoystick[8];
extern Setting* psXboxGamepadText[31];


// GLOBAL PC1.2.1 0x00B38CF0 XB1.2.1 0x82A73CBC PC1.2 0x00B38CF0 PC1.1 0x00AF78D8 PC1.0 0x00ADE800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOk;
// GLOBAL PC1.2.1 0x00B386A8 XB1.2.1 ? PC1.2 0x00B386A8 PC1.1 0x00AF7ED8 PC1.0 0x00ADEF48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoLockPick;
// GLOBAL PC1.2.1 0x00B38690 XB1.2.1 ? PC1.2 0x00B38690 PC1.1 0x00AF8288 PC1.0 0x00ADF208 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sImpossibleLock;

#endif
