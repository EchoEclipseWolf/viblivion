// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/MagicItem.h).
#ifndef TESSHARED_MAGICITEM_H
#define TESSHARED_MAGICITEM_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TESFullName.h"

class Actor;
class EffectSetting;

// Base of everything that carries magic effects.
// Type location src: OR PDB.
// CLASS MagicItem. Name src: EXE
class MagicItem : public TESFullName, public EffectItemList
{
    friend class QueuedMagicItem;
protected:
    // GLOBAL PC1.2.1 0x00B33518 XB1.2.1 ? PC1.2 0x00B33518 PC1.1 0x00AEB460 PC1.0 0x00AD5738 XB1.0 ?. Name src: OR PDB
    static SInt32 iSummonedCreatureLoadedCount;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetSummonedCreatureLoadedCount() { return iSummonedCreatureLoadedCount; }
    // Whether another summon may be cast. Name src: OR PDB
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00419C50 XB1.2.1 0x8212D630 PC1.2 0x00419A10 PC1.1 0x004188F0 PC1.0 0x00418A40 XB1.0 ?.
    bool CanLoadSpell();
    // Loads the visual effects of the item once its queued files finish.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041AB90 XB1.2.1 0x8212DF98 PC1.2 0x0041A950 PC1.1 0x004196D0 PC1.0 0x00419820 XB1.0 ?.
    void FinishedLoading();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CannotCastReason
    {
        NOCAST_OK = 0,
        NOCAST_MAGICKA = 1,
        NOCAST_SILENCED = 2,
        NOCAST_SKILLCHECK = 3,
        NOCAST_POWERUSED = 4,
        NOCAST_MULTIPLEBOUNDEFFECTS = 5,
        NOCAST_RANGEDUNDERWATER = 6
    };
    // Form ID of the spell, enchantment or potion form.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00419A20 XB1.2.1 0x8212D300 PC1.2 0x004197E0 PC1.1 0x00418720 PC1.0 0x00418850 XB1.0 ?.
    UInt32 GetMagicItemFormID();
    // Looks up the spell, enchantment or potion with a form ID.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004199C0 XB1.2.1 0x8212D388 PC1.2 0x00419780 PC1.1 0x00418770 PC1.0 0x004188A0 XB1.0 ?.
    static MagicItem* GetMagicItemByNumericID(UInt32 aiFormID);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041A610 XB1.2.1 0x8212D7A8 PC1.2 0x0041A3D0 PC1.1 0x00419120 PC1.0 0x00419270 XB1.0 ?.
    void Preload(bool abNow);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00419D90 XB1.2.1 0x8212E8E8 PC1.2 0x00419B50 PC1.1 0x00418A40 PC1.0 0x00418B90 XB1.0 ?.
    bool IsLoadingOrLoaded();
    // Whether the effect models and associated items are loaded.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00419CF0 XB1.2.1 0x8212E780 PC1.2 0x00419AB0 PC1.1 0x004189A0 PC1.0 0x00418AF0 XB1.0 ?.
    bool IsLoaded();
    // Whether some effect data is still queued (none missing).
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00419E50 XB1.2.1 0x8212EA78 PC1.2 0x00419C10 PC1.1 0x00418AF0 PC1.0 0x00418C40 XB1.0 ?.
    bool IsLoading();
    // Builds the message for a failed cast.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041A4B0 XB1.2.1 0x8212F3C8 PC1.2 0x0041A270 PC1.1 0x00419C80 PC1.0 0x00419DD0 XB1.0 ?.
    BSStringT<char> GetCannotCastString(MagicItem::CannotCastReason aeReason);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00419B30 XB1.2.1 0x8212D438 PC1.2 0x004198F0 PC1.1 0x004187D0 PC1.0 0x00418920 XB1.0 ?.
    EffectSetting* GetAVEffect(MagicSystem::Range aeRange);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00419F10 XB1.2.1 0x8212EC18 PC1.2 0x00419CD0 PC1.1 0x00418BB0 PC1.0 0x00418D00 XB1.0 ?.
    void Unload(bool abRelease);

    // FUNCTION PC1.2.1 0x00412AE0 XB1.2.1 ? PC1.2 0x00412B70 PC1.1 0x004123C0 PC1.0 0x00412570 XB1.0 ?.
    MagicItem();
    // FUNCTION PC1.2.1 0x0041A5A0 XB1.2.1 0x8212D2A8 PC1.2 0x0041A360 PC1.1 0x00419D70 PC1.0 0x00419EC0 XB1.0 ?.
    ~MagicItem();

    virtual bool IsAutoCalc() = 0;                              // 04
    virtual void SetAutoCalc(bool autoCalc) = 0;                // 05
    virtual MagicSystem::SpellType GetSpellType() = 0;                       // 06
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IgnoreResistance() { return false; }                         // 07
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetNoAbsorbOrReflect() { return false; }                             // 08
protected:
    virtual CHUNK_ID GetChunkID() = 0;                 // 09
    virtual void* GetData() = 0;                           // 0A
    virtual size_t GetDataSize() = 0;                      // 0B
    virtual bool CompareMagicItemData(MagicItem* other) = 0;        // 0C
    virtual void CopyMagicItemData(MagicItem* other) = 0;           // 0D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void SaveMagicItemComponents() {}                                   // 0E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void LoadMagicItemChunk(TESFile* apFile, CHUNK_ID apChunkID) {}       // 0F
public:
#ifdef XENON
    // Byte-swaps the record data (Xbox only: the data is stored little-endian).
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Endian() {}                                                  // 10
#endif
};

#endif
