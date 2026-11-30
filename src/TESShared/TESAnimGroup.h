// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAnimGroup.h).
#ifndef TESSHARED_TESANIMGROUP_H
#define TESSHARED_TESANIMGROUP_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include <string.h>
#include "Types.h"
#include "TESShared/TESAnimGroupDef.h"

class NiControllerSequence;

class TESSound;

// Sound played at a time of an animation group.
// Type location src: inferred.
// CLASS GROUP_SOUND. Name src: OR PDB
struct GROUP_SOUND
{
    float fTime;                    // 00. Name src: OR PDB
    union
    {
        UInt8 cVolume;              // 04. Name src: OR PDB
        UInt8 eType;                // 04. Name src: OR PDB
    };
    union
    {
        float fPitch;               // 08. Name src: OR PDB
        UInt32 iEnumData;           // 08. Name src: OR PDB
    };
    TESSound* pSound;               // 0C. Name src: OR PDB
};

// Animation group data of a loaded animation (sequence timing and events).
// Type location src: OR PDB.
// CLASS TESAnimGroup. Name src: EXE
class TESAnimGroup : public NiRefObject
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051B490 XB1.2.1 0x8226A038 PC1.2 0x0051B6E0 PC1.1 0x00510610 PC1.0 0x00510B70 XB1.0 ?.
    static TESAnimGroup* LoadAnimGroup(NiControllerSequence* apSequence, const char* apModelName);
private:
    // A key starting with a line break holds its notes on the following lines: the first of them, or 0.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char* GetTextKey(char* apText);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AC80 XB1.2.1 0x82269690 PC1.2 0x0051AED0 PC1.1 0x00510100 PC1.0 0x00510660 XB1.0 ?.
    static bool IsAttackAction(UInt16 asGroup);
    // Name src: OR PDB
    static bool IsAttackAction(ANIM_GROUP_ACTION_TYPE);
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0051AB30 XB1.2.1 0x82269428 PC1.2 0x0051AD80 PC1.1 0x00510020 PC1.0 0x00510580 XB1.0 ?.
    TESAnimGroup(UInt16 ausCode);
    // FUNCTION PC1.2.1 0x0051ABD0 XB1.2.1 ? PC1.2 0x0051AE20 PC1.1 0x0050FC00 PC1.0 0x00510140 XB1.0 ?.
    virtual ~TESAnimGroup();
    // Sets the group code and allocates the action times.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AA10 XB1.2.1 0x82269598 PC1.2 0x0051AC70 PC1.1 0x0050FCC0 PC1.0 0x00510200 XB1.0 ?.
    void SetType(UInt16 asType);
    // Name src: OR PDB
    void SetType(ANIM_GROUP_MOVE_ENUM, ANIM_GROUP_WEAPON_ENUM, ANIM_GROUP_ENUM);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AC70 XB1.2.1 ? PC1.2 0x0051AEC0 PC1.1 0x005100F0 PC1.0 0x00510650 XB1.0 ?.
    ANIM_GROUP_ENUM GetType();
    // Group byte of a 16-bit group code. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AA00 XB1.2.1 ? PC1.2 0x0051AC60 PC1.1 0x0050FCB0 PC1.0 0x005101F0 XB1.0 ?.
    static ANIM_GROUP_ENUM GetType(UInt16 asType);
    // Whether the group is an idle group. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AF00 XB1.2.1 ? PC1.2 0x0051B150 PC1.1 0x00510FA0 PC1.0 0x00511500 XB1.0 ?.
    bool IsIdleAnim();
    // Whether the group is one of the attack groups (0x16 to 0x1A).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AAA0 XB1.2.1 ? PC1.2 0x0051AD00 PC1.1 0x0050FD50 PC1.0 0x00510290 XB1.0 ?.
    bool IsPowerAttack();
    // Whether a group ID is 0x00, 0x01, 0x1B or 0x21.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AAE0 XB1.2.1 ? PC1.2 0x0051AD30 PC1.1 0x0050FFD0 PC1.0 0x00510530 XB1.0 ?.
    static bool IsIdleAnim(UInt16 groupID);
    // Time of an action in the group, or 0 if invalid.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AE20 XB1.2.1 0x82269F50 PC1.2 0x0051B070 PC1.1 0x0050FEC0 PC1.0 0x00510400 XB1.0 ?.
    float GetTime(ANIM_GROUP_ACTION action);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AAB0 XB1.2.1 ? PC1.2 0x0051AD10 PC1.1 0x0050FFB0 PC1.0 0x00510510 XB1.0 ?.
    NiPoint3 GetDeltaPerSecond();
    // Length of the movement speed vector.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AED0 XB1.2.1 ? PC1.2 0x0051B120 PC1.1 0x0050FF80 PC1.0 0x005104E0 XB1.0 ?.
    float GetSpeed();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BEF50 XB1.2.1 ? PC1.2 F0x004E7C40 PC1.1 F0x004DDBF0 PC1.0 F0x005104C0 XB1.0 ?.
    void SetSpeed(NiPoint3* apSpeed);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051ACF0 XB1.2.1 0x82269740 PC1.2 0x0051AF40 PC1.1 0x0050FD70 PC1.0 0x005102B0 XB1.0 ?.
    void SetSoundCount(UInt32 aiCount);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSoundEnum(UInt32 auiIndex, ANIM_ENUM aucEnum, UInt32 auiCode);
    // Plays the sounds and sound events whose times fall between two times of the group.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AF70 XB1.2.1 0x82269900 PC1.2 0x0051B1C0 PC1.1 0x00510170 PC1.0 0x005106D0 XB1.0 ?.
    void PlaySounds(class TESObjectREFR* apRef, float afPrevious, float afCurrent, class BSAnimGroupSequence* apSequence);
    // Packs a full group code: (high nibble, second nibble, group byte).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051A9B0 XB1.2.1 ? PC1.2 0x0051AC10 PC1.1 0x0050FC70 PC1.0 0x005101B0 XB1.0 ?.
    static UInt16 AnimGroup(ANIM_GROUP_MOVE_ENUM aeMove, ANIM_GROUP_WEAPON_ENUM aeWeapon, ANIM_GROUP_ENUM aeType);
    // High nibble of a 16-bit group code.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051A9D0 XB1.2.1 ? PC1.2 0x0051AC30 PC1.1 0x0050FC90 PC1.0 0x005101D0 XB1.0 ?.
    static ANIM_GROUP_MOVE_ENUM GetMove(UInt16 asType);
    // Second nibble of a group code.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051A9E0 XB1.2.1 ? PC1.2 0x0051AC40 PC1.1 0x0050FCA0 PC1.0 0x005101E0 XB1.0 ?.
    static ANIM_GROUP_WEAPON_ENUM GetWeapon(UInt16 asType);
    // High nibble of this group's code.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AC50 XB1.2.1 ? PC1.2 0x0051AEA0 PC1.1 0x005100D0 PC1.0 0x00510630 XB1.0 ?.
    ANIM_GROUP_MOVE_ENUM GetMove();
    // Second nibble of this group's code.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AC60 XB1.2.1 ? PC1.2 0x0051AEB0 PC1.1 0x005100E0 PC1.0 0x00510640 XB1.0 ?.
    ANIM_GROUP_WEAPON_ENUM GetWeapon();
    // Full 16-bit group code.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051A9F0 XB1.2.1 ? PC1.2 0x0051AC50 PC1.1 F0x00517470 PC1.0 F0x004610F0 XB1.0 ?.
    UInt16 GetAnimGroupType();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFrameCount() { return frameCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float* GetTimeData() { return times; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetTime(UInt32 auiFrame, float afTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMorphType(char acKey) { cMorphKey = (UInt8)acKey; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AAD0 XB1.2.1 ? PC1.2 F0x00629000 PC1.1 F0x0061B880 PC1.0 F0x0061BAE0 XB1.0 ?.
    char GetMorphType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetBlendFrames() { return cBlendFrames; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBlendFrames(UInt8 aucFrames) { cBlendFrames = aucFrames; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSoundCount() { return soundCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    GROUP_SOUND* GetSound(UInt32 auiIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSoundTime(UInt32 aiIndex, float afValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSoundObject(UInt32 auiIndex, TESSound* apSound) { if (GetSound(auiIndex)) sounds[auiIndex].pSound = apSound; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSoundVolume(UInt32 auiIndex, float afVolume) { if (GetSound(auiIndex)) sounds[auiIndex].fPitch = afVolume; }

private:
    UInt16 sType;                   // 08. Name src: OR PDB
public:
    UInt8 pad0A[2];                 // 0A. Name src: inferred
private:
    UInt32 frameCount;                // 0C. Name src: OR PDB
    float* times;                   // 10. Name src: OR PDB
    NiPoint3 speed;                 // 14. Name src: OR PDB
    char cMorphKey;                    // 20. Name src: OR PDB
    UInt8 cBlendFrames;                    // 21. Name src: OR PDB
public:
    UInt8 pad22[2];                 // 22. Name src: inferred
private:
    UInt32 soundCount;                   // 24 sound count. Name src: OR PDB
    GROUP_SOUND* sounds;            // 28 form heap block of sounds. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051ACC0 XB1.2.1 0x822696F8 PC1.2 0x0051AF10 PC1.1 0x00510140 PC1.0 0x005106A0 XB1.0 ?.
    static bool IsPowerAttackAction(UInt16 aeType);
    // Name src: OR PDB
    static bool IsPowerAttackAction(ANIM_GROUP_ACTION_TYPE);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline GROUP_SOUND* TESAnimGroup::GetSound(UInt32 auiIndex)
{
    return auiIndex < soundCount ? &sounds[auiIndex] : 0;
}

// A key starting with a line break holds its notes on the following lines: the first of them, or 0.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82269FC0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char* TESAnimGroup::GetTextKey(char* apKeyText)
{
    char* pNext = strchr(apKeyText, '\n');
    for (; pNext && *pNext; pNext++)
    {
        if (*pNext != '\r' && *pNext != '\n')
            return pNext;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESAnimGroup::SetSoundEnum(UInt32 auiIndex, ANIM_ENUM aucEnum, UInt32 auiCode)
{
    if (auiIndex <= soundCount && sounds)
    {
        sounds[auiIndex].cVolume = aucEnum;
        sounds[auiIndex].iEnumData = auiCode;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESAnimGroup::SetTime(UInt32 auiFrame, float afTime)
{
    if (auiFrame >= frameCount)
        return false;
    times[auiFrame] = afTime;
    return true;
}

extern const char* animGroupSectionNames[5];
extern const char* animMoveInfo[4];
extern const char* animWeaponInfo[6];
extern const char* animGroupActionNames[5][8];

#endif
