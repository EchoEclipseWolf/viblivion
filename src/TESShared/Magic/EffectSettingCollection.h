// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/EffectSettingCollection.h).
#ifndef TESSHARED_EFFECTSETTINGCOLLECTION_H
#define TESSHARED_EFFECTSETTINGCOLLECTION_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicSystem.h"
#include "Types.h"

template <class T0, class T1> class NiTMap;
template <class T0> class DFALL;

// Type location src: inferred.
// CLASS NiTMapBase. Name src: EXE
template <>
class NiTMapBase<DFALL<EffectSetting * >, MagicSystem::EffectID, EffectSetting * >
{
public:
    void SetAt(MagicSystem::EffectID key, EffectSetting* val);
    void RemoveAll();
    virtual ~NiTMapBase();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiTMapBase(UInt32 auiHashSize = 37)
    {
        hashSize = auiHashSize;
        count = 0;
        buckets = (void**)new Item*[hashSize];
        memset(buckets, 0, hashSize * sizeof(Item*));
    }

    virtual UInt32 KeyToHashIndex(MagicSystem::EffectID key) const;
    // The generic SetAt calls them.
    virtual bool IsKeysEqual(MagicSystem::EffectID key1, MagicSystem::EffectID key2) const;
    virtual void SetValue(struct Item* item, MagicSystem::EffectID key, EffectSetting* val);
    virtual void ClearValue(struct Item* item);
    virtual struct Item* NewItem() = 0;
    virtual void DeleteItem(struct Item* item) = 0;
    // NiTMapBase::GetAt; shares code with the other 32-bit-key maps.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAt(MagicSystem::EffectID key, EffectSetting*& val) const
    {
        for (Item* item = (Item*)buckets[KeyToHashIndex(key)]; item; item = item->next)
        {
            if (IsKeysEqual(key, item->key))
            {
                val = item->val;
                return true;
            }
        }
        return false;
    }
    // NiTMapBase::GetNext; shares code with the other 32-bit-key maps.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetNext(void*& pos, MagicSystem::EffectID& key, EffectSetting*& val) const
    {
        Item* item = (Item*)pos;
        key = item->key;
        val = item->val;
        if (item->next)
        {
            pos = item->next;
            return;
        }
        for (UInt32 i = KeyToHashIndex(item->key) + 1; i < hashSize; i++)
        {
            void* bucket = buckets[i];
            if (bucket)
            {
                pos = bucket;
                return;
            }
        }
        pos = 0;
    }
    // Map entry.
    // Type location src: inferred.
    // CLASS Item. Name src: OR PDB
    struct Item
    {
        Item* next;                     // 00. Name src: OR PDB
        MagicSystem::EffectID key;      // 04. Name src: inferred
        EffectSetting* val;             // 08. Name src: inferred
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void* GetFirstPos() const
    {
        for (UInt32 i = 0; i < hashSize; i++)
        {
            if (buckets[i])
                return buckets[i];
        }
        return 0;
    }

    UInt32 hashSize;                    // 04. Name src: inferred
    void** buckets;                     // 08. Name src: inferred
    UInt32 count;                       // 0C. Name src: inferred
};

// Type location src: inferred.
// CLASS NiTMap. Name src: EXE
template <>
class NiTMap<MagicSystem::EffectID, EffectSetting * > : public NiTMapBase<DFALL<EffectSetting * >, MagicSystem::EffectID, EffectSetting * >
{
public:
    virtual ~NiTMap();
    virtual ::Item* NewItem();
    virtual void DeleteItem(::Item* item);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiTMap(UInt32 hashSize = 37) : NiTMapBase<DFALL<EffectSetting * >, MagicSystem::EffectID, EffectSetting * >(hashSize) {}
};

// Type location src: OR PDB.
// CLASS EffectSettingCollection. Name src: EXE
class EffectSettingCollection : public NiTMap<MagicSystem::EffectID, EffectSetting * >
{
    friend class TESSaveLoadGame;
    // FUNCTION PC1.2.1 0x00416A20 XB1.2.1 ? PC1.2 0x00416930 PC1.1 0x004163D0 PC1.0 0x00416600 XB1.0 ?.
    virtual ~EffectSettingCollection();
    // FUNCTION PC1.2.1 0x00418DB0 XB1.2.1 0x829DBED0 PC1.2 0x00418C70 PC1.1 0x00417BA0 PC1.0 0x00417DD0 XB1.0 ?.
    EffectSettingCollection();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void DeleteInstance();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00416760 XB1.2.1 0x82128960 PC1.2 0x00416670 PC1.1 0x00415D50 PC1.0 0x00415F80 XB1.0 ?.
    void ClearData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004167E0 XB1.2.1 0x82128A28 PC1.2 0x004166F0 PC1.1 0x00415DD0 PC1.0 0x00416000 XB1.0 ?.
    static void ClearKnownEffects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00418E50 XB1.2.1 ? PC1.2 0x00418D10 PC1.1 0x00417C30 PC1.0 0x00417E60 XB1.0 ?.
    static void Reset();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00416DE0 XB1.2.1 0x82128E40 PC1.2 0x00416CF0 PC1.1 0x00416420 PC1.0 0x00416650 XB1.0 ?.
    static void LoadKnownEffects();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00416870 XB1.2.1 0x82129018 PC1.2 0x00416780 PC1.1 0x00416190 PC1.0 0x004163C0 XB1.0 ?.
    static EffectSetting* GetEffectSetting(MagicSystem::EffectID apEffectID);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004168A0 XB1.2.1 ? PC1.2 0x004167B0 PC1.1 0x004161C0 PC1.0 0x004163F0 XB1.0 ?.
    static EffectSetting* GetEffectSetting(char* apEffectID);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004170B0 XB1.2.1 0x82129120 PC1.2 0x00416FC0 PC1.1 0x004166C0 PC1.0 0x004168F0 XB1.0 ?.
    static BSSimpleList<EffectSetting*>* GetEffectSettings(EffectSetting* apFilter, bool abAnyFlags, UInt32 aiFlagsNotSet, bool abSortByEffectName);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00417220 XB1.2.1 0x82129290 PC1.2 0x004170E0 PC1.1 0x00416810 PC1.0 0x00416A40 XB1.0 ?.
    static void RegisterEffect(MagicSystem::EffectID aiEffectID, char* apEffectName, MagicSystem::School aiMagicSchool,
                               float afBaseCost, UInt32 aiAssociatedItemID, UInt32 aiFlags,
                               ActorValue::Index aiResistVariable, UInt16 aiNumCounterEffects, ...);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00417420 XB1.2.1 0x82129418 PC1.2 0x004172E0 PC1.1 0x004169D0 PC1.0 0x00416C00 XB1.0 ?.
    void RegisterAllEffects();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00416900 XB1.2.1 ? PC1.2 0x00416810 PC1.1 0x00416280 PC1.0 0x004164B0 XB1.0 ?.
    static void InitItems();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00416A80 XB1.2.1 0x82128AF8 PC1.2 0x00416990 PC1.1 0x00415E50 PC1.0 0x00416080 XB1.0 ?.
    static SInt32 GetKnownEffectsSaveSize();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00416BA0 XB1.2.1 0x82128C20 PC1.2 0x00416AB0 PC1.1 0x00415F60 PC1.0 0x00416190 XB1.0 ?.
    static void SaveKnownEffects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00417040 XB1.2.1 ? PC1.2 0x00416F50 PC1.1 0x00416220 PC1.0 0x00416450 XB1.0 ?.
    static int SortByName(EffectSetting* apEffect1, EffectSetting* apEffect2);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static EffectSettingCollection* GetInstance();
    class exNoRangeFlags;
    class exMultipleAssociatedFlags;
private:
    // GLOBAL PC1.2.1 0x00B33508 XB1.2.1 0x82A6FE84 PC1.2 0x00B33508 PC1.1 0x00AEB380 PC1.0 0x00AD5728 XB1.0 ?. Name src: OR PDB
    static EffectSettingCollection Instance;
};
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline EffectSettingCollection* EffectSettingCollection::GetInstance() { return &EffectSettingCollection::Instance; }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void EffectSettingCollection::DeleteInstance() { GetInstance()->ClearData(); }

#endif
