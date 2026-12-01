// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/ImpactMixer.h).
#ifndef OBLIVION_AUDIO_IMPACTMIXER_H
#define OBLIVION_AUDIO_IMPACTMIXER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

class bhkRigidBody;
enum MATERIAL_TYPE : int;
class TESForm;
class TESSound;
class AudioManager;

// Plays the impact sounds of collisions.
// CLASS ImpactMixer. Name src: OR PDB
class TESObjectREFR;
// Type location src: OR PDB.
class ImpactMixer
{
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006B1210 XB1.2.1 0x8246E8F0 PC1.2 0x006B0BF0 PC1.1 0x00698440 PC1.0 0x006983A0 XB1.0 ?.
    static void PlayFootstep(TESObjectREFR* apRef, SInt32 aiFoot);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006B1900 XB1.2.1 0x8246F128 PC1.2 0x006B12E0 PC1.1 0x00698A80 PC1.0 0x006989F0 XB1.0 ?.
    static void PlayJumpLand(TESObjectREFR* apRef, enum MATERIAL_TYPE aeMaterial);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AF880 XB1.2.1 0x8246DAF8 PC1.2 0x006AF260 PC1.1 0x00697880 PC1.0 0x006977B0 XB1.0 ?.
    static void PlayHitSound(Actor* attacker, float damage, float fatigue, Actor* target, SInt32 weaponType, SInt32 aiArmorType, SInt32 aiShieldType, bool abFakeHit, bool hit);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AFFF0 XB1.2.1 0x8246F710 PC1.2 0x006AF9D0 PC1.1 0x00696DD0 PC1.0 0x00696D00 XB1.0 ?.
    static void PlayWeaponBlock(SInt32 weaponType, SInt32 targetWeaponType, NiPoint3 attackerPos, NiPoint3 targetPos, bool bEnchantedWeapon);
    // One collision to sound: the point, the impact speed, the two materials, the pair key and the two bodies.
    // Type location src: inferred.
    // CLASS ImpactMixer::COLLISION_SOUND. Name src: OR PDB
    struct COLLISION_SOUND
    {
        NiPoint3 Location;              // 00. Name src: OR PDB
        float fVelocity;                // 0C. Name src: OR PDB
        float fFriction;                // 10. Name src: OR PDB
        char cMaterialType1;            // 14. Name src: OR PDB
        char cMaterialType2;            // 15. Name src: OR PDB
        UInt16 pad16;                   // 16. Name src: inferred
        SInt32 iID;                     // 18. Name src: OR PDB
        bhkRigidBody* pBody1;           // 1C. Name src: OR PDB
        bhkRigidBody* pBody2;           // 20. Name src: OR PDB
    };
private:
    // GLOBAL PC1.2.1 0x00B162E4 XB1.2.1 ? PC1.2 0x00B162E4 PC1.1 0x00B0005C PC1.0 0x00AE657C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLargeWpnSpeed;
    // GLOBAL PC1.2.1 0x00B162DC XB1.2.1 ? PC1.2 0x00B162DC PC1.1 0x00B00028 PC1.0 0x00AE6548 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fMedWpnSpeed;
    // GLOBAL PC1.2.1 0x00B162D4 XB1.2.1 ? PC1.2 0x00B162D4 PC1.1 0x00B000A0 PC1.0 0x00AE65C0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLargeWpnWeight;
    // GLOBAL PC1.2.1 0x00B162CC XB1.2.1 ? PC1.2 0x00B162CC PC1.1 0x00B00094 PC1.0 0x00AE65B4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fMedWpnWeight;
    // GLOBAL PC1.2.1 0x00B162C4 XB1.2.1 ? PC1.2 0x00B162C4 PC1.1 0x00B000D4 PC1.0 0x00AE65F4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fGlassLargeMass;
    // GLOBAL PC1.2.1 0x00B162BC XB1.2.1 ? PC1.2 0x00B162BC PC1.1 0x00AFFFC0 PC1.0 0x00AE64E0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fGlassMediumMass;
    // GLOBAL PC1.2.1 0x00B162B4 XB1.2.1 ? PC1.2 0x00B162B4 PC1.1 0x00AFFFB8 PC1.0 0x00AE64D8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fClothLargeMass;
    // GLOBAL PC1.2.1 0x00B162AC XB1.2.1 ? PC1.2 0x00B162AC PC1.1 0x00B00014 PC1.0 0x00AE6534 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fClothMediumMass;
    // GLOBAL PC1.2.1 0x00B1630C XB1.2.1 ? PC1.2 0x00B1630C PC1.1 0x00AFFFA0 PC1.0 0x00AE64C0 XB1.0 ?. Name src: OR PDB
    static NiTPointerMap<int, unsigned int> pImpactMap;
protected:
    // GLOBAL PC1.2.1 0x00B3C0F4 XB1.2.1 ? PC1.2 0x00B3C0F4 PC1.1 0x00000014 PC1.0 0x00000014 XB1.0 ?. Name src: OR PDB
    static NiPoint3 lastloc;
    // GLOBAL PC1.2.1 0x00B3C0F0 XB1.2.1 ? PC1.2 0x00B3C0F0 PC1.1 0x00AFFF9C PC1.0 0x00AE64BC XB1.0 ?. Name src: OR PDB
    static AudioManager* pAudioManager;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsInitialized() { return pAudioManager != 0; }
private:
    // GLOBAL PC1.2.1 0x00B162A4 XB1.2.1 ? PC1.2 0x00B162A4 PC1.1 0x00B00074 PC1.0 0x00AE6594 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fMetalLargeMass;
    // GLOBAL PC1.2.1 0x00B1629C XB1.2.1 ? PC1.2 0x00B1629C PC1.1 0x00B00000 PC1.0 0x00AE6520 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fMetalMediumMass;
    // GLOBAL PC1.2.1 0x00B16294 XB1.2.1 ? PC1.2 0x00B16294 PC1.1 0x00B000C4 PC1.0 0x00AE65E4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fChainLargeMass;
    // GLOBAL PC1.2.1 0x00B1628C XB1.2.1 ? PC1.2 0x00B1628C PC1.1 0x00B000B0 PC1.0 0x00AE65D0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fChainMediumMass;
    // GLOBAL PC1.2.1 0x00B16284 XB1.2.1 ? PC1.2 0x00B16284 PC1.1 0x00AFFFB0 PC1.0 0x00AE64D0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fSkinLargeMass;
    // GLOBAL PC1.2.1 0x00B1627C XB1.2.1 ? PC1.2 0x00B1627C PC1.1 0x00B0006C PC1.0 0x00AE658C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fSkinMediumMass;
    // GLOBAL PC1.2.1 0x00B16274 XB1.2.1 ? PC1.2 0x00B16274 PC1.1 0x00B0007C PC1.0 0x00AE659C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fEarthLargeMass;
    // GLOBAL PC1.2.1 0x00B1626C XB1.2.1 ? PC1.2 0x00B1626C PC1.1 0x00B0000C PC1.0 0x00AE652C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fEarthMediumMass;
    // GLOBAL PC1.2.1 0x00B16264 XB1.2.1 ? PC1.2 0x00B16264 PC1.1 0x00AFFFF4 PC1.0 0x00AE6514 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fStoneLargeMass;
    // GLOBAL PC1.2.1 0x00B1625C XB1.2.1 ? PC1.2 0x00B1625C PC1.1 0x00B00084 PC1.0 0x00AE65A4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fStoneMediumMass;
    // GLOBAL PC1.2.1 0x00B16254 XB1.2.1 ? PC1.2 0x00B16254 PC1.1 0x00B0003C PC1.0 0x00AE655C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fWoodLargeMass;
    // GLOBAL PC1.2.1 0x00B1624C XB1.2.1 ? PC1.2 0x00B1624C PC1.1 0x00AFFFD4 PC1.0 0x00AE64F4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fWoodMediumMass;
    // GLOBAL PC1.2.1 0x00B16304 XB1.2.1 ? PC1.2 0x00B16304 PC1.1 0x00B000A8 PC1.0 0x00AE65C8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iMaxImpactSoundCount;
    // GLOBAL PC1.2.1 0x00B16244 XB1.2.1 ? PC1.2 0x00B16244 PC1.1 0x00B00034 PC1.0 0x00AE6554 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iCollisionSoundTimeDelta;
    // GLOBAL PC1.2.1 0x00B162F4 XB1.2.1 ? PC1.2 0x00B162F4 PC1.1 0x00B00064 PC1.0 0x00AE6584 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fPlayerFootVolume;
    // GLOBAL PC1.2.1 0x00B162FC XB1.2.1 ? PC1.2 0x00B162FC PC1.1 0x00AFFFE4 PC1.0 0x00AE6504 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fMaxFootstepDistance;
    // GLOBAL PC1.2.1 0x00B162EC XB1.2.1 ? PC1.2 0x00B162EC PC1.1 0x00B00054 PC1.0 0x00AE6574 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseSpeedForWeaponSwish;
public:
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B0C70 XB1.2.1 0x8246E2D8 PC1.2 0x006B0650 PC1.1 0x00697F10 PC1.0 0x00697E50 XB1.0 ?.
    static void PlayCollisionSound(COLLISION_SOUND& arDataIn);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B0350 XB1.2.1 ? PC1.2 0x006AFD30 PC1.1 0x006970F0 PC1.0 0x00697020 XB1.0 ?.
    static TESSound* GetSoundForType(SInt32 aiType, float afMass);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AF870 XB1.2.1 ? PC1.2 0x006AF250 PC1.1 0x00697870 PC1.0 0x006977A0 XB1.0 ?.
    static void DeInitialize();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AF850 XB1.2.1 ? PC1.2 0x006AF230 PC1.1 0x00696DB0 PC1.0 0x00696CE0 XB1.0 ?.
    static void Initialize(AudioManager* apManager);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006B07F0 XB1.2.1 0x8246FF78 PC1.2 0x006B01D0 PC1.1 0x006974E0 PC1.0 0x00697410 XB1.0 ?.
    static void PlayEquipSound(TESObjectREFR* apRef, SInt32 aiType);
};

#endif
