// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataSound.h).
#ifndef TESSHARED_TESREGIONDATASOUND_H
#define TESSHARED_TESREGIONDATASOUND_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"
#include "TESShared/ExtraDataList.h"

class TESFile;

// One RDSD entry.
// Type location src: FNV PDB.
class TESSound;

// Type location src: FNV PDB.
// CLASS TESRegionSound. Name src: OR PDB
struct TESRegionSound
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESRegionSound() : uiSoundID(0), uiFlags(0xF), uiChance(0) {}

    // 00 TESSound form ID, then pointer. Name src: OR PDB
    union
    {
        UInt32 uiSoundID;
        TESSound* pSound;
    };
    UInt32 uiFlags;   // 04 weather flags. Name src: OR PDB
    UInt32 uiChance;  // 08. Name src: OR PDB
};

// STRUCT TESRegionSounds. Name src: OR PDB
// Type location src: FNV PDB.
struct TESRegionSounds
{
    CELL_MUSIC_TYPE eType;                    // 00. Name src: OR PDB
    BSSimpleList<TESRegionSound*> soundList;  // 04. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS TESRegionDataSound. Name src: EXE
class TESRegionDataSound : public TESRegionData
{
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5000 XB1.2.1 0x821D47D8 PC1.2 F0x004A55A0 PC1.1 F0x0049C540 PC1.0 0x0049DB70 XB1.0 ?.
    virtual TESRegionData* Blend(const TESRegionData* other) const;
    // Deletes every sound; returns whether the list ended up empty.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5390 XB1.2.1 0x821D3ED8 PC1.2 0x004A51A0 PC1.1 0x0049DF00 PC1.0 0x0049E010 XB1.0 ?.
    bool ClearSoundList() throw();

    // FUNCTION PC1.2.1 0x004A55C0 XB1.2.1 ? PC1.2 0x004A53D0 PC1.1 0x0049DFC0 PC1.0 0x0049E0D0 XB1.0 ?.
    TESRegionDataSound();
    // FUNCTION PC1.2.1 0x004A5060 XB1.2.1 ? PC1.2 0x004A4E70 PC1.1 0x0049DBE0 PC1.0 0x0049DCF0 XB1.0 ?.
    TESRegionDataSound(const TESRegionData& aData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0049DFE0 PC1.0 0x0049E0F0 XB1.0 ?.
    virtual ~TESRegionDataSound();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004059C0 XB1.2.1 ? PC1.2 F0x004129A0 PC1.1 F0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
    virtual REGION_DATA_ID GetID() const;                                     // 03
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A53F0 XB1.2.1 0x821D4388 PC1.2 0x004A5200 PC1.1 0x0049DF60 PC1.0 0x0049E070 XB1.0 ?.
    virtual TESRegionData* Copy() const;                                      // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5460 XB1.2.1 0x821D4450 PC1.2 0x004A5270 PC1.1 0x0049DA80 PC1.0 0x0049DB90 XB1.0 ?.
    virtual void BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending);           // 06
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5020 XB1.2.1 0x821D4690 PC1.2 0x004A4E30 PC1.1 0x0049DBC0 PC1.0 0x0049DCD0 XB1.0 ?.
    virtual bool Validate() const;                                              // 07
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A5040 XB1.2.1 ? PC1.2 F0x004A4E50 PC1.1 F0x0049DA40 PC1.0 F0x0049DB30 XB1.0 ?.
    virtual bool LoadRegionDataSound(TESFile* apFile);                    // 08
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    virtual CELL_MUSIC_TYPE GetMusicType() const { return (CELL_MUSIC_TYPE)sounds.eType; } // 09
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4FE0 XB1.2.1 0x821D4358 PC1.2 0x004A4E10 PC1.1 0x0049DA60 PC1.0 0x0049DB50 XB1.0 ?.
    virtual bool SetMusicType(CELL_MUSIC_TYPE type);                             // 0A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A50E0 XB1.2.1 0x821D3F80 PC1.2 0x004A4EF0 PC1.1 0x0049DC60 PC1.0 0x0049DD70 XB1.0 ?.
    virtual void Save();                                                // 01

protected:
    TESRegionSounds sounds;                                     // 08. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESRegionSound*>* GetSoundList() { return &sounds.soundList; }
};

#endif
