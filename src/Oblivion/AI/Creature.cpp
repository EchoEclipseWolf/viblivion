// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/Creature.cpp).
#include "BSHavok/bhkNiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/Creature.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Animation.h"
#include "TESShared/TESCreature.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESObjectREFR.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00625100 XB1.2.1 ? PC1.2 0x00624E80 PC1.1 0x00613B80 PC1.0 0x00613D10 XB1.0 ?.
Creature::Creature(bool abadd)
    : Actor(abadd)
{
    SetFormType(ACRE_ID);
    bRagDoll = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625010 XB1.2.1 0x823BC908 PC1.2 0x00624D90 PC1.1 0x00613CA0 PC1.0 0x00613E40 XB1.0 ?.
void Creature::SetRider(Character* apRider)
{
    pHorseRider = apRider;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00625290 XB1.2.1 0x823BC910 PC1.2 0x00625010 PC1.1 0x00613CB0 PC1.0 0x00613E50 XB1.0 ?.
NiPoint3 Creature::GetEntryPoint()
{
    NiNode* p3d = (NiNode*)Get3D();
    if (!p3d)
        return GetLocationOnReference();
    NiAVObject* pentry = p3d->GetObjectByName("EntryPoint");
    if (!pentry)
    {
        Warning("Missing 'EntryPoint' node for creature '%s'.",
            TESModel::GetModel(GetObjectReference()));
        return p3d->GetLocalTransform().m_Translate;
    }
    return p3d->GetLocalTransform().m_Translate
        + p3d->GetLocalTransform().m_Rotate * pentry->GetLocalTransform().m_Translate;
}

// FUNCTION PC1.2.1 0x006253A0 XB1.2.1 0x823BC6C8 PC1.2 0x00625120 PC1.1 0x00614490 PC1.0 0x00614630 XB1.0 ?.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00625360 XB1.2.1 0x823BCAB0 PC1.2 0x006250E0 PC1.1 0x00613DD0 PC1.0 0x00613F70 XB1.0 ?.
float Creature::GetTurningSpeed()
{
    float fretval = 0.0f;
    TESCreature* pcrea = static_cast<TESCreature*>(GetActorBase(false));
    if (pcrea)
        fretval = pcrea->GetTurnSpeed();
    if (fretval == 0.0f)
        fretval = fPathPointTurningSpeed.uValue.f;
    return fretval;
}

// Creatures have only three skills, combat, magic and stealth; each actor value
// of a skill group maps to the first value of the group (Blade, Alchemy, Acrobatics).
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ActorValue::Index Creature::MapActorValue(ActorValue::Index aiWhich)
{
    if (ActorValue::IsCombatSkill(aiWhich) || aiWhich == ActorValue::MARKSMAN)
        return ActorValue::ARMORER;
    if (ActorValue::IsMagicSkill(aiWhich))
        return ActorValue::ALCHEMY;
    if (ActorValue::IsStealthSkill(aiWhich))
        return ActorValue::ACROBATICS;
    return aiWhich;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00624F90 XB1.2.1 0x823BC798 PC1.2 0x00624D10 PC1.1 0x00613BC0 PC1.0 0x00613D50 XB1.0 ?.
SInt32 Creature::GetAttackDamage()
{
    float fdamage = CombatFormulas::CalcCreatureDamage(GetFatiguePercentage(), GetBaseLevel(GetActorBase(false)));
    return fdamage;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00624FC0 XB1.2.1 ? PC1.2 0x00624D40 PC1.1 0x00613BF0 PC1.0 0x00613D80 XB1.0 ?.
float Creature::GetWeaponSkill()
{
    TESCreature* pcreature = dynamic_cast<TESCreature*>(GetActorBase(false));
    return (float)(pcreature ? GetActorValue(ActorValue::ARMORER) : 0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00625220 XB1.2.1 0x823BC860 PC1.2 0x00624FA0 PC1.1 0x00613C40 PC1.0 0x00613DD0 XB1.0 ?.
float Creature::GetReach()
{
    float freach;
    TESCreature* pcreature = dynamic_cast<TESCreature*>(GetActorBase(false));
    if (!pcreature)
        freach = Actor::GetReach();
    else
    {
        freach = pcreature->GetHandReach();
        if (pcreature->GetData()->eType == 5)
            freach = fCombatGiantCreatureReachMult.uValue.f * freach;
    }
    return freach;
}

// FUNCTION PC1.2.1 0x00625140 XB1.2.1 ? PC1.2 0x00624EC0 PC1.1 0x00613E20 PC1.0 0x00613FC0 XB1.0 ?.
Creature::~Creature()
{
    if (!GetTemporary())
    {
        if (pHorseRider)
        {
            this->pHorseRider->SetHorse(0);
            pHorseRider = 0;
        }
        Actor* actor = this;
        if (actor->Get3D() && actor->GetRider())
            actor->GetRider()->GetOffHorseQuick();
        TESObjectREFR::Set3D(0);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00625020 XB1.2.1 0x823BCA20 PC1.2 0x00624DA0 PC1.1 0x00613D90 PC1.0 0x00613F30 XB1.0 ?.
void Creature::Set3D(NiAVObject* apObject)
{
    if (Get3D() && GetRider())
        GetRider()->GetOffHorseQuick();
    TESObjectREFR::Set3D(apObject);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006254B0 XB1.2.1 0x823BCB88 PC1.2 0x00625230 PC1.1 0x00614000 PC1.0 0x006141A0 XB1.0 ?.
void Creature::SetActorValue(ActorValue::Index aiWhich, float afValue)
{
    Actor::SetActorValue(MapActorValue(aiWhich), afValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006257E0 XB1.2.1 0x823BCD30 PC1.2 0x00625560 PC1.1 0x00614300 PC1.0 0x006144A0 XB1.0 ?.
void Creature::ModActorBaseValue(ActorValue::Index aiWhich, float afValue)
{
    Actor::ModActorBaseValue(MapActorValue(aiWhich), afValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625570 XB1.2.1 0x823BCBE8 PC1.2 0x006252F0 PC1.1 0x006140C0 PC1.0 0x00614260 XB1.0 ?.
void Creature::MagicModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker)
{
    Actor::MagicModActorValue(MapActorValue(aiWhich), afValue, apAttacker);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625640 XB1.2.1 0x823BCC48 PC1.2 0x006253C0 PC1.1 0x00614180 PC1.0 0x00614320 XB1.0 ?.
void Creature::ScriptModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker)
{
    Actor::ScriptModActorValue(MapActorValue(aiWhich), afValue, apAttacker);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625710 XB1.2.1 0x823BCCA8 PC1.2 0x00625490 PC1.1 0x00614240 PC1.0 0x006143E0 XB1.0 ?.
void Creature::GameModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker)
{
    Actor::GameModActorValue(MapActorValue(aiWhich), afValue, apAttacker);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006253C0 XB1.2.1 0x823BCAF8 PC1.2 0x00625140 PC1.1 0x00613EE0 PC1.0 0x00614080 XB1.0 ?.
SInt32 Creature::GetActorValue(ActorValue::Index aiWhich)
{
    return Actor::GetActorValue(MapActorValue(aiWhich));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625410 XB1.2.1 0x823BCB28 PC1.2 0x00625190 PC1.1 0x00613F40 PC1.0 0x006140E0 XB1.0 ?.
float Creature::GetActorFloatValue(ActorValue::Index aiWhich)
{
    return Actor::GetActorFloatValue(MapActorValue(aiWhich));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625460 XB1.2.1 0x823BCB58 PC1.2 0x006251E0 PC1.1 0x00613FA0 PC1.0 0x00614140 XB1.0 ?.
void Creature::SetActorValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    Actor::SetActorValue(MapActorValue(aiWhich), aiValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625520 XB1.2.1 0x823BCBB8 PC1.2 0x006252A0 PC1.1 0x00614060 PC1.0 0x00614200 XB1.0 ?.
void Creature::MagicModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker)
{
    Actor::MagicModActorValue(MapActorValue(aiWhich), aiValue, apAttacker);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006255F0 XB1.2.1 0x823BCC18 PC1.2 0x00625370 PC1.1 0x00614120 PC1.0 0x006142C0 XB1.0 ?.
void Creature::ScriptModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker)
{
    Actor::ScriptModActorValue(MapActorValue(aiWhich), aiValue, apAttacker);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006256C0 XB1.2.1 0x823BCC78 PC1.2 0x00625440 PC1.1 0x006141E0 PC1.0 0x00614380 XB1.0 ?.
void Creature::GameModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker)
{
    Actor::GameModActorValue(MapActorValue(aiWhich), aiValue, apAttacker);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625790 XB1.2.1 0x823BCCD8 PC1.2 0x00625510 PC1.1 0x006142A0 PC1.0 0x00614440 XB1.0 ?.
void Creature::ModActorBaseValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    Actor::ModActorBaseValue(MapActorValue(aiWhich), aiValue);
}

// Recursion depth of Creature::FindRagDoll.
// GLOBAL PC1.2.1 0x00B3B918 XB1.2.1 0x82AF39A8 PC1.2 0x00B3B918 PC1.1 0x00AFD8C4 PC1.0 0x00AE41F0 XB1.0 ?. Name src: inferred
SInt32 idepth;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625070 XB1.2.1 ? PC1.2 0x00624DF0 PC1.1 0x00613E00 PC1.0 0x00613FA0 XB1.0 ?.
SInt32 Creature::GetCreatureSoul()
{
    return pCurrentProcess->GetCreatureSoul(this);
}

// FUNCTION PC1.2.1 0x006250A0 XB1.2.1 0x823BC658 PC1.2 0x00624E20 PC1.1 0x00613B20 PC1.0 0x00613CB0 XB1.0 ?.
Creature::Creature()
{
    SetFormType(ACRE_ID);
    bRagDoll = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625090 XB1.2.1 ? PC1.2 0x00624E10 PC1.1 0x00613E10 PC1.0 0x00613FB0 XB1.0 ?.
void Creature::SetCreatureSoul(SInt32 aiSoul)
{
    pCurrentProcess->SetCreatureSoul(aiSoul);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060E350 XB1.2.1 ? PC1.2 F0x0060DFF0 PC1.1 F0x005FED20 PC1.0 0x00613E30 XB1.0 ?.
Character* Creature::GetRider()
{
    return static_cast<Character*>(pHorseRider);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt8 TESCreature::GetHandReach()
{
    return cHandReach;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float TESCreature::GetTurnSpeed()
{
    return fTurnSpeed;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00625850 XB1.2.1 0x823BCDE0 PC1.2 0x006255D0 PC1.1 0x00614360 PC1.0 0x00614500 XB1.0 ?.
bool Creature::FindRagDoll(NiAVObject* apObject)
{
    bool bretVal = false;
    if (!apObject)
        return false;
    NiCollisionObject* pcol = bhkNiCollisionObject::GetbhkNiCollisionObject(apObject);
    idepth++;
    if (pcol)
        bretVal = 1;
    else if (idepth < 4)
    {
        NiNode* pnode = apObject->IsNode();
        if (pnode)
            bretVal = FindRagDoll(pnode->GetAt(0));
    }
    idepth--;
    return bretVal;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006258D0 XB1.2.1 0x823BCEA8 PC1.2 0x00625650 PC1.1 0x006143E0 PC1.0 0x00614580 XB1.0 ?.
void Creature::CheckMissingLimbs()
{
    TESCreature* pcrea = dynamic_cast<TESCreature*>(GetActorBase(false));
    if (pcrea)
    {
        Animation* panim = GetAnimation();
        if (panim && panim->GetControllerManager())
        {
            NiAVObjectPalette* ppalette = panim->GetControllerManager()->GetObjectPalette();
            if (pcrea->GetNoLeftArm())
            {
                NiAVObject* pobj = ppalette->GetAVObject("Bip01 L UpperArm");
                TESHavokUtilities::RemoveHavokFromSceneGraph(pobj);
            }
            if (pcrea->GetNoRightArm())
            {
                NiAVObject* pobj = ppalette->GetAVObject("Bip01 R UpperArm");
                TESHavokUtilities::RemoveHavokFromSceneGraph(pobj);
            }
            if (pcrea->GetNoHead())
            {
                NiAVObject* pobj = ppalette->GetAVObject("Bip01 Head");
                TESHavokUtilities::RemoveHavokFromSceneGraph(pobj);
            }
        }
    }
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00613E00 PC1.0 ? XB1.0 ?.
