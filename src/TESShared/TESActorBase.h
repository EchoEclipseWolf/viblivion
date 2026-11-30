// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESActorBase.h).
#ifndef TESSHARED_TESACTORBASE_H
#define TESSHARED_TESACTORBASE_H

#include "Oblivion/AI/ModifierList.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSpellList.h"
#include "Oblivion/AI/Actor.h"

class TESCombatStyle;

// Base form of NPCs and creatures. Slot names follow xOBSE (obse/GameForms.h).
// Type location src: OR PDB.
// CLASS TESActorBase. Name src: EXE
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer,
                     public TESSpellList, public TESAIForm, public TESHealthForm,
                     public TESAttributes, public TESAnimation, public TESFullName,
                     public TESModel, public TESScriptableForm
{
public:
    // False for creatures without the weapon and shield flag.
    void SetHealth(SInt32 arg);
    bool DoesFly();
    bool FightsInWater();
    bool DoesWalk();
    bool DoesSwim();
    // Score of an item for this actor when picking equipment.
    float GetDesirability(TESForm* item);
    bool GetUseWeaponShield();
    SInt32 GetHealth();
    virtual UInt16 GetSaveSize(UInt32 mask);
    virtual bool IsAutoCalc();
    virtual void SetAutoCalc(bool set);
    enum
    {
        kModified_BaseHealth    = 0x00000004,
        kModified_FullName      = 0x00000080,
        kModified_CombatStyle   = 0x00000400,
        kModified_BaseModifiers = 0x10000000,
    };

    TESActorBase();
    virtual void SaveGame(UInt32 mask);                                 // 14
    virtual void LoadGame(UInt32 mask, UInt32 unk);                     // 15
    virtual void Revert(UInt32 arg);                                    // 18

    // Returns 0 for male and 1 for female NPCs, -1 for other forms.
    SEX GetSex();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESCombatStyle* GetCombatStyle() { return 0; }                           // 48
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetCombatStyle(TESCombatStyle* apCombatStyle) {}                 // 49
    virtual SInt32 GetActorValue(ActorValue::Index avCode);                        // 4A
    virtual float GetActorFloatValue(ActorValue::Index avCode);                    // 4B
    virtual void SetActorValue(ActorValue::Index avCode, SInt32 aiValue);            // 4D
    virtual void SetActorValue(ActorValue::Index avCode, float value);             // 4C
    virtual void ModActorValue(ActorValue::Index avCode, SInt32 afValue);            // 4F
    virtual void ModActorValue(ActorValue::Index avCode, float value);              // 4E

private:
    ModifierList pModifierList;    // D0. Name src: OR PDB
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051E790 XB1.2.1 0x8226E4D8 PC1.2 0x0051E9F0 PC1.1 0x005135A0 PC1.0 0x00513B20 XB1.0 ?.
inline float TESActorBase::GetActorFloatValue(ActorValue::Index aiWhich)
{
    return GetActorValue(aiWhich);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051E7E0 XB1.2.1 0x8226E400 PC1.2 0x0051EA40 PC1.1 0x005135F0 PC1.0 0x00513B70 XB1.0 ?.
inline void TESActorBase::ModActorValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    SetActorValue(aiWhich, GetActorValue(aiWhich) + aiValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051E810 XB1.2.1 0x8226E448 PC1.2 0x0051EA70 PC1.1 0x00513620 PC1.0 0x00513BA0 XB1.0 ?.
inline void TESActorBase::ModActorValue(ActorValue::Index aiWhich, float afValue)
{
    SetActorValue(aiWhich, GetActorFloatValue(aiWhich) + afValue);
}

#endif
