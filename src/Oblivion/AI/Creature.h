// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/Creature.h).
#ifndef TESSHARED_CREATURE_H
#define TESSHARED_CREATURE_H

#include "Oblivion/AI/Actor.h"
#include "TESShared/ActorValue.h"
#include "TESShared/Settings/Setting.h"

// Reach multiplier of giant creatures.
// GLOBAL PC1.2.1 0x00B37268 XB1.2.1 ? PC1.2 0x00B37268 PC1.1 0x00AF60D0 PC1.0 0x00ADD258 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatGiantCreatureReachMult;

class NiAVObject;

// Hides an object and its children.

// Type location src: OR PDB.
// CLASS Creature. Name src: EXE
class Creature : public Actor
{
public:
    // Mount entry point.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00625290 XB1.2.1 0x823BC910 PC1.2 0x00625010 PC1.1 0x00613CB0 PC1.0 0x00613E50 XB1.0 ?.
    NiPoint3 GetEntryPoint();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ActorValue::Index MapActorValue(ActorValue::Index aiWhich);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060E350 XB1.2.1 ? PC1.2 F0x0060DFF0 PC1.1 F0x005FED20 PC1.0 0x00613E30 XB1.0 ?.
    virtual Character* GetRider();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00625850 XB1.2.1 0x823BCDE0 PC1.2 0x006255D0 PC1.1 0x00614360 PC1.0 0x00614500 XB1.0 ?.
    bool FindRagDoll(NiAVObject* apObject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00624FC0 XB1.2.1 ? PC1.2 0x00624D40 PC1.1 0x00613BF0 PC1.0 0x00613D80 XB1.0 ?.
    float GetWeaponSkill();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006258D0 XB1.2.1 0x823BCEA8 PC1.2 0x00625650 PC1.1 0x006143E0 PC1.0 0x00614580 XB1.0 ?.
    void CheckMissingLimbs();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625070 XB1.2.1 ? PC1.2 0x00624DF0 PC1.1 0x00613E00 PC1.0 0x00613FA0 XB1.0 ?.
    SInt32 GetCreatureSoul();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625090 XB1.2.1 ? PC1.2 0x00624E10 PC1.1 0x00613E10 PC1.0 0x00613FB0 XB1.0 ?.
    void SetCreatureSoul(SInt32 aiSoul);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00625220 XB1.2.1 0x823BC860 PC1.2 0x00624FA0 PC1.1 0x00613C40 PC1.0 0x00613DD0 XB1.0 ?.
    virtual float GetReach();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625570 XB1.2.1 0x823BCBE8 PC1.2 0x006252F0 PC1.1 0x006140C0 PC1.0 0x00614260 XB1.0 ?.
    virtual void MagicModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625640 XB1.2.1 0x823BCC48 PC1.2 0x006253C0 PC1.1 0x00614180 PC1.0 0x00614320 XB1.0 ?.
    virtual void ScriptModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625710 XB1.2.1 0x823BCCA8 PC1.2 0x00625490 PC1.1 0x00614240 PC1.0 0x006143E0 XB1.0 ?.
    virtual void GameModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006254B0 XB1.2.1 0x823BCB88 PC1.2 0x00625230 PC1.1 0x00614000 PC1.0 0x006141A0 XB1.0 ?.
    virtual void SetActorValue(ActorValue::Index aiWhich, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006257E0 XB1.2.1 0x823BCD30 PC1.2 0x00625560 PC1.1 0x00614300 PC1.0 0x006144A0 XB1.0 ?.
    virtual void ModActorBaseValue(ActorValue::Index aiWhich, float afValue);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625020 XB1.2.1 0x823BCA20 PC1.2 0x00624DA0 PC1.1 0x00613D90 PC1.0 0x00613F30 XB1.0 ?.
    virtual void Set3D(NiAVObject* node);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006253C0 XB1.2.1 0x823BCAF8 PC1.2 0x00625140 PC1.1 0x00613EE0 PC1.0 0x00614080 XB1.0 ?.
    virtual SInt32 GetActorValue(ActorValue::Index avCode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625410 XB1.2.1 0x823BCB28 PC1.2 0x00625190 PC1.1 0x00613F40 PC1.0 0x006140E0 XB1.0 ?.
    virtual float GetActorFloatValue(ActorValue::Index avCode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625460 XB1.2.1 0x823BCB58 PC1.2 0x006251E0 PC1.1 0x00613FA0 PC1.0 0x00614140 XB1.0 ?.
    virtual void SetActorValue(ActorValue::Index aiWhich, SInt32 afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625520 XB1.2.1 0x823BCBB8 PC1.2 0x006252A0 PC1.1 0x00614060 PC1.0 0x00614200 XB1.0 ?.
    virtual void MagicModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006255F0 XB1.2.1 0x823BCC18 PC1.2 0x00625370 PC1.1 0x00614120 PC1.0 0x006142C0 XB1.0 ?.
    virtual void ScriptModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006256C0 XB1.2.1 0x823BCC78 PC1.2 0x00625440 PC1.1 0x006141E0 PC1.0 0x00614380 XB1.0 ?.
    virtual void GameModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625790 XB1.2.1 0x823BCCD8 PC1.2 0x00625510 PC1.1 0x006142A0 PC1.0 0x00614440 XB1.0 ?.
    virtual void ModActorBaseValue(ActorValue::Index aiWhich, SInt32 afValue);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00625360 XB1.2.1 0x823BCAB0 PC1.2 0x006250E0 PC1.1 0x00613DD0 PC1.0 0x00613F70 XB1.0 ?.
    virtual float GetTurningSpeed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual ACTOR_TYPE GetActorType() { return ACTOR_TYPE_CREATURE; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00624F90 XB1.2.1 0x823BC798 PC1.2 0x00624D10 PC1.1 0x00613BC0 PC1.0 0x00613D50 XB1.0 ?.
    virtual SInt32 GetAttackDamage();
    // FUNCTION PC1.2.1 0x006250A0 XB1.2.1 0x823BC658 PC1.2 0x00624E20 PC1.1 0x00613B20 PC1.0 0x00613CB0 XB1.0 ?.
    Creature();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625100 XB1.2.1 ? PC1.2 0x00624E80 PC1.1 0x00613B80 PC1.0 0x00613D10 XB1.0 ?.
    Creature(bool abadd);
    // FUNCTION PC1.2.1 0x00625140 XB1.2.1 ? PC1.2 0x00624EC0 PC1.1 0x00613E20 PC1.0 0x00613FC0 XB1.0 ?.
    virtual ~Creature();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006250E0 XB1.2.1 0x823BCFF0 PC1.2 0x00624E60 PC1.1 0x00613B60 PC1.0 0x00613CF0 XB1.0 ?.
    virtual void SetRagDoll(bool abRagDoll);                // 9D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006250F0 XB1.2.1 0x823BCFE8 PC1.2 0x00624E70 PC1.1 0x00613B70 PC1.0 0x00613D00 XB1.0 ?.
    virtual bool HasRagDoll();                              // 9E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625010 XB1.2.1 0x823BC908 PC1.2 0x00624D90 PC1.1 0x00613CA0 PC1.0 0x00613E40 XB1.0 ?.
    virtual void SetRider(Character* apRider);             // E3

private:
    bool bRagDoll;                   // 104. Name src: OR PDB
public:
    UInt8 pad105[3];                // 105. Name src: inferred
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006250E0 XB1.2.1 0x823BCFF0 PC1.2 0x00624E60 PC1.1 0x00613B60 PC1.0 0x00613CF0 XB1.0 ?.
inline void Creature::SetRagDoll(bool abFound)
{
    bRagDoll = abFound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006250F0 XB1.2.1 0x823BCFE8 PC1.2 0x00624E70 PC1.1 0x00613B70 PC1.0 0x00613D00 XB1.0 ?.
inline bool Creature::HasRagDoll()
{
    return bRagDoll;
}

#endif
