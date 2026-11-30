// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/MagicItemObject.h).
#ifndef TESSHARED_MAGICITEMOBJECT_H
#define TESSHARED_MAGICITEMOBJECT_H

#include "TESShared/Magic/MagicItem.h"
#include "TESShared/TESObject.h"

// Declares the MagicItem virtuals that concrete magic items implement.
#define MAGICITEM_OVERRIDES \
public: \
    virtual MagicSystem::SpellType GetSpellType(); \
protected: \
    virtual CHUNK_ID GetChunkID();                                         \
    virtual void* GetData();                                                   \
    virtual size_t GetDataSize();                                              \
    virtual bool CompareMagicItemData(MagicItem* other);                                \
    virtual void CopyMagicItemData(MagicItem* other);

// Magic item that exists as an object in the world (potions, ingredients).
// Type location src: OR PDB.
// CLASS MagicItemObject. Name src: EXE
class MagicItemObject : public TESBoundObject, public MagicItem
{
public:
    // FUNCTION PC1.2.1 0x004127E0 XB1.2.1 0x821249E0 PC1.2 0x004127B0 PC1.1 0x004120A0 PC1.0 0x00412200 XB1.0 ?.
    MagicItemObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B490 XB1.2.1 0x8212F948 PC1.2 0x0041B250 PC1.1 0x0041A050 PC1.0 0x0041A1A0 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B560 XB1.2.1 0x8212FD50 PC1.2 0x0041B320 PC1.1 0x0041A110 PC1.0 0x0041A260 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B4F0 XB1.2.1 0x8212FCA0 PC1.2 0x0041B2B0 PC1.1 0x0041A0A0 PC1.0 0x0041A1F0 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B5B0 XB1.2.1 0x8212FA40 PC1.2 0x0041B370 PC1.1 0x0041A160 PC1.0 0x0041A2B0 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsMagicItem() { return true; }
    virtual bool IsAutoCalc() = 0;
    virtual void SetAutoCalc(bool abAutoCalc) = 0;
#ifdef XENON
    // Name src: FNV PDB
    virtual void Endian() = 0;
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004129B0 XB1.2.1 ? PC1.2 F0x00412970 PC1.1 F0x00412340 PC1.0 F0x004124F0 XB1.0 ?.
    virtual void SetAltered(bool abValue) { TESBoundObject::SetAltered(abValue); }
};

#endif
