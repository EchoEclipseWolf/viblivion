// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/middlelowprocess.h).
#ifndef OBLIVION_MIDDLELOWPROCESS_H
#define OBLIVION_MIDDLELOWPROCESS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/ModifierList.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS MiddleLowProcess. Name src: EXE
class MiddleLowProcess : public LowProcess
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629330 XB1.2.1 0x823E4B90 PC1.2 0x00629120 PC1.1 0x0061B9B0 PC1.0 0x0061BC30 XB1.0 ?.
    virtual void SetPackageEvaluateHour(SInt32 value);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006588C0 XB1.2.1 0x82404340 PC1.2 0x006583F0 PC1.1 0x00644360 PC1.0 0x006445A0 XB1.0 ?.
    virtual bool CheckforNewPackage(Actor* apActor, bool abFlag);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00658990 XB1.2.1 0x82403DF8 PC1.2 0x006584C0 PC1.1 0x00644040 PC1.0 0x00644280 XB1.0 ?.
    virtual void ProcessCombat(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00658B00 XB1.2.1 0x82404018 PC1.2 0x00658630 PC1.1 0x006441A0 PC1.0 0x006443E0 XB1.0 ?.
    virtual bool ProcessCombatOneHour(Actor* apActor, float afTimeDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658BC0 XB1.2.1 0x82405100 PC1.2 0x006586F0 PC1.1 0x006443E0 PC1.0 0x00644620 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 aiFlags, MobileObject* pmob);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658CB0 XB1.2.1 0x824051D0 PC1.2 0x006587E0 PC1.1 0x006444B0 PC1.0 0x006446F0 XB1.0 ?.
    virtual void SaveGame(UInt32 aiFlags, MobileObject* pmob);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658DF0 XB1.2.1 0x824052F8 PC1.2 0x00658920 PC1.1 0x006445F0 PC1.0 0x00644830 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk, MobileObject* object);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629340 XB1.2.1 0x823E4B88 PC1.2 0x00629130 PC1.1 0x0061B9C0 PC1.0 0x0061BC40 XB1.0 ?.
    virtual SInt32 GetPackageEvaluateHour();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658920 XB1.2.1 0x824050F8 PC1.2 0x00658450 PC1.1 0x006443D0 PC1.0 0x00644610 XB1.0 ?.
    virtual void Update(MobileObject* apRef, float fTimeDelta);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00659010 XB1.2.1 0x824043E0 PC1.2 0x00658B40 PC1.1 0x00644860 PC1.0 0x00644AA0 XB1.0 ?.
    virtual void Update(MobileObject* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658790 XB1.2.1 0x82404158 PC1.2 0x006582C0 PC1.1 0x00644240 PC1.0 0x00644480 XB1.0 ?.
    virtual SInt32 GetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006587E0 XB1.2.1 0x824041E8 PC1.2 0x00658310 PC1.1 0x00644290 PC1.0 0x006444D0 XB1.0 ?.
    virtual float GetActorFloatValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658830 XB1.2.1 0x82404250 PC1.2 0x00658360 PC1.1 0x006442D0 PC1.0 0x00644510 XB1.0 ?.
    virtual void MagicModActorValue(TESActorBase* apActorBase, ActorValue::Index avCode, SInt32 amount);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658850 XB1.2.1 0x82404290 PC1.2 0x00658380 PC1.1 0x006442F0 PC1.0 0x00644530 XB1.0 ?.
    virtual void MagicModActorValue(TESActorBase* actorBase, ActorValue::Index avCode, float amount);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006588A0 XB1.2.1 0x82404330 PC1.2 0x006583D0 PC1.1 0x00644340 PC1.0 0x00644580 XB1.0 ?.
    virtual void GameModActorValue(TESActorBase* actorBase, ActorValue::Index avCode, float amount);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658880 XB1.2.1 0x824042F0 PC1.2 0x006583B0 PC1.1 0x00644320 PC1.0 0x00644560 XB1.0 ?.
    virtual void GameModActorValue(TESActorBase* apActorBase, ActorValue::Index avCode, SInt32 amount);
    // FUNCTION PC1.2.1 0x00658690 XB1.2.1 ? PC1.2 0x006581C0 PC1.1 0x00643F60 PC1.0 0x006441A0 XB1.0 ?.
    MiddleLowProcess();
    // FUNCTION PC1.2.1 0x006586F0 XB1.2.1 0x824085F8 PC1.2 0x00658220 PC1.1 0x00643FB0 PC1.0 0x006441F0 XB1.0 ?.
    virtual ~MiddleLowProcess();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658870 XB1.2.1 0x824042A0 PC1.2 0x006583A0 PC1.1 0x00644310 PC1.0 0x00644550 XB1.0 ?.
    virtual float GetMagicModifier(ActorValue::Index aiWhich);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658940 XB1.2.1 0x82405460 PC1.2 0x00658470 PC1.1 0x00644810 PC1.0 0x00644A50 XB1.0 ?.
    virtual void Revert(UInt32 aiFlags, MobileObject* pmob);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658760 XB1.2.1 ? PC1.2 0x00658290 PC1.1 0x00644010 PC1.0 0x00644250 XB1.0 ?.
    void MiddleLowCopy(MiddleLowProcess* apProcess);

protected:
    SInt32 iHourPackageEvaluated;       // 90. Name src: OR PDB
    ModifierList pMagicModifiers;       // 94. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual PROCESS_TYPE GetProcessLevel() { return PROCESS_TYPE_MIDDLE_LOW; }
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629330 XB1.2.1 0x823E4B90 PC1.2 0x00629120 PC1.1 0x0061B9B0 PC1.0 0x0061BC30 XB1.0 ?.
inline void MiddleLowProcess::SetPackageEvaluateHour(SInt32 iHour)
{
    iHourPackageEvaluated = iHour;
}

#endif
