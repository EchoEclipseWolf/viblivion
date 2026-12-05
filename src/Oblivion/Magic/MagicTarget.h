// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicTarget.h).
#ifndef TESSHARED_MAGICTARGET_H
#define TESSHARED_MAGICTARGET_H

#include "OblivionVersion.h"
#include "TESShared/Magic/MagicSystem.h"
#include "Types.h"

class MagicCaster;
class TESForm;
class TESBoundObject;
class MagicItem;
class ActiveEffect;
class Actor;
class TESObjectREFR;
template <class T> class BSSimpleList;

// Something that spells can be cast on.
// Type location src: OR PDB.
// CLASS MagicTarget. Name src: EXE
class MagicTarget
{
    friend class ActiveEffect;
    friend class Actor;
    bool ResolveEffect(MagicCaster*, MagicItem*, ActiveEffect*, bool checkDefenses);
public:
    // FUNCTION PC1.2.1 0x006A1D50 XB1.2.1 ? PC1.2 0x006A1930 PC1.1 0x0068A170 PC1.0 0x0068A4A0 XB1.0 ?.
    MagicTarget();
    // FUNCTION PC1.2.1 0x006A1D60 XB1.2.1 ? PC1.2 0x006A1940 PC1.1 0x0068A190 PC1.0 0x0068A4C0 XB1.0 ?.
    ~MagicTarget();
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0: no immediate flag; always dispels with Dispel(false).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x0068A8F0 XB1.0 ?.
    void DispelAllSpells();
#else
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2190 XB1.2.1 0x8245F960 PC1.2 0x006A1D60 PC1.1 0x0068A5C0 PC1.0 - XB1.0 -.
    void DispelAllSpells(bool abnow);
#endif
    // Dispels effects with the given effect code.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A24B0 XB1.2.1 0x8245F5E0 PC1.2 0x006A2080 PC1.1 0x0068A830 PC1.0 0x0068AB60 XB1.0 ?.
    void Dispel(MagicSystem::EffectID aeEffectID, MagicCaster* apCaster);
    // Looks up the target saved as a form ID.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1D90 XB1.2.1 0x8245FEE0 PC1.2 0x006A1970 PC1.1 0x0068A1E0 PC1.0 0x0068A510 XB1.0 ?.
    static MagicTarget* GetMagicTargetByNumericID(UInt32 aiFormID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2250 XB1.2.1 0x8245FE68 PC1.2 0x006A1E20 PC1.1 0x0068A1C0 PC1.0 0x0068A4F0 XB1.0 ?.
    UInt32 GetMagicTargetFormID();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1EE0 XB1.2.1 0x8245E4E0 PC1.2 0x006A1AB0 PC1.1 0x0068A310 PC1.0 0x0068A640 XB1.0 ?.
    bool HasHostileEffect(MagicCaster* apCaster);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2280 XB1.2.1 0x8245EF50 PC1.2 0x006A1E50 PC1.1 0x0068A660 PC1.0 0x0068A990 XB1.0 ?.
    void UpdateTarget(float afSecondsElapsed);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2160 XB1.2.1 0x8245F8B0 PC1.2 0x006A1D30 PC1.1 0x0068A580 PC1.0 0x0068A8B0 XB1.0 ?.
    void Dispel();
    // Dispels effects with an effect code.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2550 XB1.2.1 0x8245F6F0 PC1.2 0x006A2120 PC1.1 0x0068A8D0 PC1.0 0x0068AC00 XB1.0 ?.
    void Dispel(MagicSystem::EffectID aeEffectID, MagicItem* apSpellException);
    // Whether an effect of the item is active on the target.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1DF0 XB1.2.1 0x8245E388 PC1.2 0x006A19C0 PC1.1 0x0068A220 PC1.0 0x0068A550 XB1.0 ?.
    bool IsSpellTarget(MagicItem* apSpell);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1E20 XB1.2.1 0x8245E408 PC1.2 0x006A19F0 PC1.1 0x0068A250 PC1.0 0x0068A580 XB1.0 ?.
    bool IsEnchantmentTarget(TESBoundObject* apEnchantmentSource);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1EA0 XB1.2.1 ? PC1.2 0x006A1A70 PC1.1 0x0068A2D0 PC1.0 0x0068A600 XB1.0 ?.
    bool HasEffect(MagicSystem::EffectID aiEffectID);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1F30 XB1.2.1 0x8245E5C0 PC1.2 0x006A1B00 PC1.1 0x0068A360 PC1.0 0x0068A690 XB1.0 ?.
    float GetEffectMagnitude(MagicSystem::EffectID aeEffectID);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8245FAD8 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveEffect(ActiveEffect* apEffect);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1F70 XB1.2.1 0x8245F2B8 PC1.2 0x006A1B40 PC1.1 0x0068A3A0 PC1.0 0x0068A6D0 XB1.0 ?.
    void Dispel(MagicItem* apSpell, MagicCaster* apCaster, ActiveEffect* apActiveEffect);
    // Dispels the effects tied to the form without removing them.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2110 XB1.2.1 0x8245F7E8 PC1.2 0x006A1CE0 PC1.1 0x0068A530 PC1.0 0x0068A860 XB1.0 ?.
    void Dispel(TESBoundObject* apForm, bool abArg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A27F0 XB1.2.1 0x8245E7C8 PC1.2 0x006A23C0 PC1.1 0x0068AB50 PC1.0 0x0068AE80 XB1.0 ?.
    bool CheckAddEffect(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A23B0 XB1.2.1 0x8245F120 PC1.2 0x006A1F80 PC1.1 0x0068A740 PC1.0 0x0068AA70 XB1.0 ?.
    void StartSpell(MagicItem* apSpell);
    // Returns the actor owning this target, if any.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1D70 XB1.2.1 0x8245E338 PC1.2 0x006A1950 PC1.1 0x0068A1A0 PC1.0 0x0068A4D0 XB1.0 ?.
    Actor* GetTargetAsActor();
    // Dispels effects by type.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2000 XB1.2.1 0x8245F3E8 PC1.2 0x006A1BD0 PC1.1 0x0068A430 PC1.0 0x0068A760 XB1.0 ?.
    void Dispel(MagicSystem::SpellType aiType);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2CF0 XB1.2.1 0x8245E670 PC1.2 0x006A28C0 PC1.1 0x0068B000 PC1.0 0x0068B2E0 XB1.0 ?.
    virtual bool AddTarget(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abAreaTarget); // 00
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESObjectREFR* GetTargetStatsObject(void) { return 0; } // 01
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual BSSimpleList<ActiveEffect*>* GetActiveEffectList(void) { return 0; } // 02
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool MagicTargetIsActor(void) { return false; } // 03
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void EffectAdded(class ActiveEffect * apEffect) // 04
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void EffectRemoved(class ActiveEffect * apEffect) // 05
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void EffectReflected(class MagicCaster * apCaster,class ActiveEffect * apEffect) // 06
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void EffectAbsorbed(class MagicCaster * apCaster,class ActiveEffect * apEffect) // 07
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1DD0 XB1.2.1 ? PC1.2 0x006A19B0 PC1.1 0x0068A180 PC1.0 0x0068A4B0 XB1.0 ?.
    virtual float CheckResistance(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect); // 08
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1DE0 XB1.2.1 ? PC1.2 F0x008CCF80 PC1.1 F0x006F2FF0 PC1.0 F0x006F31D0 XB1.0 ?.
    virtual bool CheckAbsorb(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abReducedChance); // 09
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 F0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
    virtual bool CheckReflect(class MagicCaster * apCaster,class MagicItem * apSpell,class ActiveEffect * apActiveEffect) { return false; } // 0A

private:
    bool bShowTargetStats;        // 04. Name src: OR PDB
public:
    UInt8 pad05[3];  // Name src: inferred
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A25E0 XB1.2.1 0x8245FB60 PC1.2 0x006A21B0 PC1.1 0x0068A950 PC1.0 0x0068AC80 XB1.0 ?.
    static int ActiveEffectListCompareFn(ActiveEffect* apCompare1, ActiveEffect* apCompare2);
};

// Finishes loading the effects of a list after a save is loaded.

#endif
