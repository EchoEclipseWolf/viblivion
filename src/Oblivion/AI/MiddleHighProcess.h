// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/MiddleHighProcess.h).
#ifndef OBLIVION_MIDDLEHIGHPROCESS_H
#define OBLIVION_MIDDLEHIGHPROCESS_H

#include "BSShared/BSFurnitureMarker.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/MagicSystem.h"
#include "Types.h"
#include "BSShader/BSShaderProperty.h"
class TESObjectREFR;
struct ObjectstoAquire;

class FurnitureMark;

class BSShaderPPLightingProperty;
class bhkCharacterController;
class NiProperty;

class Animation;

class BSBound;
class BSFaceGenAnimationData;
class NiAVObject;
class NiNode;
class NiControllerManager;

// GLOBAL PC1.2.1 0x00B3BA98 XB1.2.1 0x82AF1614 PC1.2 0x00B3BA98 PC1.1 0x00AFDCC8 PC1.0 0x00AE45C8 XB1.0 ?. Name src: OR PDB
extern NiNode* p1stPersonArrowBone;

// Type location src: OR PDB.
// CLASS MiddleHighProcess. Name src: EXE
class MiddleHighProcess : public MiddleLowProcess
{
    friend class Actor;
    friend class HighProcess;
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0064AE20 XB1.2.1 ? PC1.2 F0x0064AA30 PC1.1 F0x00617AF0 PC1.0 F0x00617C20 XB1.0 ?.
    virtual void ProcessAim(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006436C0 XB1.2.1 ? PC1.2 F0x006432D0 PC1.1 F0x00637330 PC1.0 F0x006375A0 XB1.0 ?.
    virtual void ProcessAccompany(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064ADA0 XB1.2.1 ? PC1.2 0x0064AA10 PC1.1 0x00637310 PC1.0 0x00637580 XB1.0 ?.
    bool DidPathingFail();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B350 XB1.2.1 0x824038C8 PC1.2 0x0064AFC0 PC1.1 0x00639CB0 PC1.0 0x00639EB0 XB1.0 ?.
    virtual BSFaceGenAnimationData* GetFaceAnimationData(Actor* actor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00651D60 XB1.2.1 0x82403948 PC1.2 0x00651890 PC1.1 0x006420F0 PC1.0 0x00642330 XB1.0 ?.
    virtual bool ShouldCheckFlare(BSSimpleList<ActiveEffect*>* apList, MagicSystem::FlareType aeFlareType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064CB10 XB1.2.1 0x823F4040 PC1.2 0x0064C780 PC1.1 0x0063B980 PC1.0 0x0063BB90 XB1.0 ?.
    virtual bool CheckforNewPackage(Actor* apActor, bool abFlag);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006516D0 XB1.2.1 0x82401D30 PC1.2 0x00651200 PC1.1 0x00640F10 PC1.0 0x00641150 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* pmob);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00651140 XB1.2.1 0x82400E08 PC1.2 0x00650C70 PC1.1 0x00640170 PC1.0 0x006403B0 XB1.0 ?.
    virtual void SaveGame(UInt32 aiFlags, MobileObject* pmob);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006564C0 XB1.2.1 0x824013E0 PC1.2 0x00655FF0 PC1.1 0x00640710 PC1.0 0x00640950 XB1.0 ?.
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, MobileObject* pmob);
    // Runs the current package procedure.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00653930 XB1.2.1 0x823F86B0 PC1.2 0x00653460 PC1.1 0x006430B0 PC1.0 0x006432F0 XB1.0 ?.
    virtual void Update(MobileObject* apRef, float afTimeDelta);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00657CC0 XB1.2.1 0x823F6F48 PC1.2 0x006577F0 PC1.1 0x006424E0 PC1.0 0x00642720 XB1.0 ?.
    virtual void Update(MobileObject* apRef);
protected:
    // Wander procedure step.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00654F10 XB1.2.1 0x823FE010 PC1.2 0x00654A40 PC1.1 0x0063E9B0 PC1.0 0x0063EBF0 XB1.0 ?.
    bool ProcessGetUp(Actor* apActor);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00656C90 XB1.2.1 0x82401F88 PC1.2 0x006567C0 PC1.1 0x006410D0 PC1.0 0x00641310 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* pmob);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006545E0 XB1.2.1 0x823FC9D0 PC1.2 0x00654110 PC1.1 0x0063E100 PC1.0 0x0063E340 XB1.0 ?.
    virtual void UpdateKnockState(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064C350 XB1.2.1 0x823F2EA0 PC1.2 0x0064BFC0 PC1.1 0x0063B210 PC1.0 0x0063B420 XB1.0 ?.
    virtual void ProcessEscort(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00650030 XB1.2.1 0x823FD868 PC1.2 0x0064FB60 PC1.1 0x00639050 PC1.0 0x00639250 XB1.0 ?.
    virtual bool SitOrSleep(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00655590 XB1.2.1 0x823FEE18 PC1.2 0x006550C0 PC1.1 0x0063EF30 PC1.0 0x0063F170 XB1.0 ?.
    virtual bool MountTheHorse(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00655BF0 XB1.2.1 0x823FF610 PC1.2 0x00655720 PC1.1 0x0063F4E0 PC1.0 0x0063F720 XB1.0 ?.
    virtual bool DismountTheHorse(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00652210 XB1.2.1 0x823F16A8 PC1.2 0x00651D40 PC1.1 0x0063A390 PC1.0 0x0063A5A0 XB1.0 ?.
    virtual bool ProcessActivate(Actor* apActor, bool abInterateindex);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00651880 XB1.2.1 0x82402830 PC1.2 0x006513B0 PC1.1 0x00641720 PC1.0 0x00641960 XB1.0 ?.
    virtual void Revert(UInt32 aiFlags, MobileObject* pmob);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00651EF0 XB1.2.1 0x82403C48 PC1.2 0x00651A20 PC1.1 0x006421E0 PC1.0 0x00642420 XB1.0 ?.
    virtual void MoveAttachedArrowsToParentCell(TESObjectREFR* apAttachedRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00654420 XB1.2.1 0x823FC7A8 PC1.2 0x00653F50 PC1.1 0x0063DF70 PC1.0 0x0063E1E0 XB1.0 ?.
    virtual void KnockExplosion(Actor* apActor, NiPoint3 aSourceLocation, float afMagnitude);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064F6A0 XB1.2.1 0x823FB8D0 PC1.2 0x0064F230 PC1.1 0x00638930 PC1.0 0x00638BA0 XB1.0 ?.
    virtual void AddToProcedureIndexRunning(Actor* actor, SInt32 aiNumber);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AF90 XB1.2.1 0x823FB7F0 PC1.2 0x0064AC00 PC1.1 0x00638880 PC1.0 0x00638AF0 XB1.0 ?.
    virtual void SetRunOncePackage(TESPackage* package);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00654C70 XB1.2.1 0x823FD328 PC1.2 0x006547A0 PC1.1 0x0063E750 PC1.0 0x0063E990 XB1.0 ?.
    virtual void ClearKnockState(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00634910 XB1.2.1 0x823E4A18 PC1.2 0x006347D0 PC1.1 0x0061C080 PC1.0 0x0061C310 XB1.0 ?.
    virtual void SetCharController(NiPointer<bhkCharacterController> controller);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064F5E0 XB1.2.1 0x823FB588 PC1.2 0x0064F170 PC1.1 0x006386C0 PC1.0 0x00638930 XB1.0 ?.
    virtual bool SetArrowBone(Animation* apAnim);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629450 XB1.2.1 0x823E4B80 PC1.2 0x00629230 PC1.1 0x0061BAB0 PC1.0 0x0061BD40 XB1.0 ?.
    virtual MagicItem* GetCurrentPackageSpell();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629460 XB1.2.1 0x823E4B78 PC1.2 0x00629240 PC1.1 0x0061BAC0 PC1.0 0x0061BD50 XB1.0 ?.
    virtual void SetCurrentPackageSpell(MagicItem* value);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629520 XB1.2.1 0x823E4B60 PC1.2 0x00629300 PC1.1 0x0061BB80 PC1.0 0x0061BE20 XB1.0 ?.
    virtual bool GetDoneOnce();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629530 XB1.2.1 0x823E4B58 PC1.2 0x00629310 PC1.1 0x0061BB90 PC1.0 0x0061BE30 XB1.0 ?.
    virtual void SetDoneOnce(bool abflag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629560 XB1.2.1 0x823E4B18 PC1.2 0x00629340 PC1.1 0x0061BBC0 PC1.0 0x0061BE60 XB1.0 ?.
    virtual bool GetPickpocketed();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629570 XB1.2.1 0x823E4B10 PC1.2 0x00629350 PC1.1 0x0061BBD0 PC1.0 0x0061BE70 XB1.0 ?.
    virtual void SetPickpocketed(bool abflag);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B050 XB1.2.1 0x823FBAA8 PC1.2 0x0064ACC0 PC1.1 0x00638A60 PC1.0 0x00638CD0 XB1.0 ?.
    virtual void SetCurrentMovementComplete(bool value);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B0B0 XB1.2.1 0x823FD740 PC1.2 0x0064AD20 PC1.1 0x00638FF0 PC1.0 0x006391F0 XB1.0 ?.
    virtual bool LoadDynamicIdle(Actor* actor);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064EC50 XB1.2.1 0x823FA258 PC1.2 0x0064E7E0 PC1.1 0x00637FC0 PC1.0 0x00638230 XB1.0 ?.
    bool ProcessFollowOneHour(Actor* apActor, float afDelta, bool abInterateIndex);
    // Procedure steps. Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064EE60 XB1.2.1 0x823FA550 PC1.2 0x0064E9F0 PC1.1 0x00638180 PC1.0 0x006383F0 XB1.0 ?.
    bool ProcessActivateOneHour(Actor* apActor);
    // Eats the best food item.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0064EE20 XB1.2.1 ? PC1.2 0x0064E9B0 PC1.1 0x0063D780 PC1.0 0x0063D9F0 XB1.0 ?.
    bool ProcessEatOneHour(Actor* actor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064E320 XB1.2.1 0x823F9538 PC1.2 0x0064DEB0 PC1.1 0x0063CE90 PC1.0 0x0063D100 XB1.0 ?.
    bool ProcessEscortOneHour(Actor* apActor);
public:
    // Loads the character controller state from the save.
    // Whether the path system failed to build a path.
    // Attaches the current weapon to the skeleton.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006541A0 XB1.2.1 0x823FB2B0 PC1.2 0x00653CD0 PC1.1 0x0063D9A0 PC1.0 0x0063DC10 XB1.0 ?.
    void StoreBonePointers(NiControllerManager* apManager, NiNode* ap3D);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006293F0 XB1.2.1 0x823E4B00 PC1.2 0x006291E0 PC1.1 0x0061BA70 PC1.0 0x0061BCF0 XB1.0 ?.
    virtual bool GetCurrentMovementComplete();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006293C0 XB1.2.1 0x823E4AE8 PC1.2 0x006291B0 PC1.1 0x0061BA40 PC1.0 0x0061BCC0 XB1.0 ?.
    virtual bool IsCurrentWeaponBow();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006293D0 XB1.2.1 0x823E4AE0 PC1.2 0x006291C0 PC1.1 0x0061BA50 PC1.0 0x0061BCD0 XB1.0 ?.
    virtual bool IsCurrentWeaponStaff();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629400 XB1.2.1 0x823E4A90 PC1.2 0x006291F0 PC1.1 0x0061BA80 PC1.0 0x0061BD00 XB1.0 ?.
    virtual TESPackage* GetRunOncePackage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PROCEDURE GetCurrentProcedureType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B020 XB1.2.1 0x823FB8B0 PC1.2 0x0064AC90 PC1.1 0x00638910 PC1.0 0x00638B80 XB1.0 ?.
    virtual SInt32 GetProcedureIndexPackingRunning();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629350 XB1.2.1 0x823E4918 PC1.2 0x00629140 PC1.1 0x0061B9D0 PC1.0 0x0061BC50 XB1.0 ?.
    virtual BSSimpleList<ActiveEffect*>* GetActiveEffectList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629360 XB1.2.1 0x823E4910 PC1.2 0x00629150 PC1.1 0x0061B9E0 PC1.0 0x0061BC60 XB1.0 ?.
    virtual MagicItem* GetCurrentSpell();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629370 XB1.2.1 0x823E4908 PC1.2 0x00629160 PC1.1 0x0061B9F0 PC1.0 0x0061BC70 XB1.0 ?.
    virtual void SetCurrentSpell(MagicItem* apCurrentSpell);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629380 XB1.2.1 0x823E4900 PC1.2 0x00629170 PC1.1 0x0061BA00 PC1.0 0x0061BC80 XB1.0 ?.
    virtual MagicTarget* GetDesiredTarget();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629390 XB1.2.1 0x823E48F8 PC1.2 0x00629180 PC1.1 0x0061BA10 PC1.0 0x0061BC90 XB1.0 ?.
    virtual void SetDesiredTarget(MagicTarget* apDesiredTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006293A0 XB1.2.1 0x823E48F0 PC1.2 0x00629190 PC1.1 0x0061BA20 PC1.0 0x0061BCA0 XB1.0 ?.
    virtual bool GetShouldCheckMagicNode();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006293B0 XB1.2.1 0x823E48E8 PC1.2 0x006291A0 PC1.1 0x0061BA30 PC1.0 0x0061BCB0 XB1.0 ?.
    virtual void SetShouldCheckMagicNode(bool abCheck);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629440 XB1.2.1 0x823E48E0 PC1.2 0x00629220 PC1.1 0x0061BAA0 PC1.0 0x0061BD30 XB1.0 ?.
    virtual void SetKnockState(KNOCK_STATE_ENUM value);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AD10 XB1.2.1 0x823F1650 PC1.2 0x0064A980 PC1.1 0x00637280 PC1.0 0x006374F0 XB1.0 ?.
    virtual bool GetWantWeaponDrawn();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AD20 XB1.2.1 0x823F1658 PC1.2 0x0064A990 PC1.1 0x00637290 PC1.0 0x00637500 XB1.0 ?.
    virtual void SetWantWeaponDrawn(bool value);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AD30 XB1.2.1 0x823F1660 PC1.2 0x0064A9A0 PC1.1 0x006372A0 PC1.0 0x00637510 XB1.0 ?.
    virtual bool GetWeaponDrawn();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AD40 XB1.2.1 0x823F1668 PC1.2 0x0064A9B0 PC1.1 0x006372B0 PC1.0 0x00637520 XB1.0 ?.
    virtual void SetWeaponDrawn(bool value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006295E0 XB1.2.1 0x823E4898 PC1.2 0x006293C0 PC1.1 0x0061BC40 PC1.0 0x0061BEE0 XB1.0 ?.
    virtual void Set3DUpdateFlag(bool aeFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006295F0 XB1.2.1 0x823E4890 PC1.2 0x006293D0 PC1.1 0x0061BC50 PC1.0 0x0061BEF0 XB1.0 ?.
    virtual bool Get3DUpdateFlag();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629610 XB1.2.1 0x823E4888 PC1.2 0x006293F0 PC1.1 0x0061BC70 PC1.0 0x0061BF10 XB1.0 ?.
    virtual float GetWeaponScore();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629620 XB1.2.1 0x823E4880 PC1.2 0x00629400 PC1.1 0x0061BC80 PC1.0 0x0061BF20 XB1.0 ?.
    virtual void SetWeaponScore(float value);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00654EA0 XB1.2.1 0x823FD688 PC1.2 0x006549D0 PC1.1 0x0063E940 PC1.0 0x0063EB80 XB1.0 ?.
    virtual UInt32 GetFurnitureMarkerID();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629630 XB1.2.1 0x823E4808 PC1.2 0x00629410 PC1.1 0x0061BC90 PC1.0 0x0061BF30 XB1.0 ?.
    virtual TESObjectREFR* GetCurrentFurniture();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B0A0 XB1.2.1 0x823FD738 PC1.2 0x0064AD10 PC1.1 0x00638FE0 PC1.0 0x006391E0 XB1.0 ?.
    virtual FurnitureMark* GetFurnitureMarker();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B220 XB1.2.1 0x823FFCE0 PC1.2 0x0064AE90 PC1.1 0x00639880 PC1.0 0x00639A80 XB1.0 ?.
    virtual bool HasBeenAttacked();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B230 XB1.2.1 0x823FFCE8 PC1.2 0x0064AEA0 PC1.1 0x00639890 PC1.0 0x00639A90 XB1.0 ?.
    virtual void SetBeenAttacked(bool abFlag);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00634A20 XB1.2.1 0x823E47E0 PC1.2 0x006348E0 PC1.1 0x0061C150 PC1.0 0x0061C3E0 XB1.0 ?.
    virtual BSShaderPPLightingProperty* GetLightingShaderProperty();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629470 XB1.2.1 0x823E47D0 PC1.2 0x00629250 PC1.1 0x0061BAD0 PC1.0 0x0061BD60 XB1.0 ?.
    virtual void SetCommandingActor(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629480 XB1.2.1 0x823E47C8 PC1.2 0x00629260 PC1.1 0x0061BAE0 PC1.0 0x0061BD70 XB1.0 ?.
    virtual Actor* GetCommandingActor();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629490 XB1.2.1 0x823E47C0 PC1.2 0x00629270 PC1.1 0x0061BAF0 PC1.0 0x0061BD80 XB1.0 ?.
    virtual void SetLastBoundWeapon(TESObjectWEAP* apWeapon);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006294A0 XB1.2.1 0x823E47B8 PC1.2 0x00629280 PC1.1 0x0061BB00 PC1.0 0x0061BD90 XB1.0 ?.
    virtual TESObjectWEAP* GetLastBoundWeapon();
    // FUNCTION PC1.2.1 0x0064B400 XB1.2.1 0x823F0CF8 PC1.2 0x0064B070 PC1.1 0x00639DA0 PC1.0 0x00639FA0 XB1.0 ?.
    MiddleHighProcess();
    // FUNCTION PC1.2.1 0x00651F70 XB1.2.1 0x823F0F58 PC1.2 0x00651AA0 PC1.1 0x00642260 PC1.0 0x006424A0 XB1.0 ?.
    virtual ~MiddleHighProcess();
    // Replaces the animation data, deleting the old one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064FFF0 XB1.2.1 ? PC1.2 0x0064FB20 PC1.1 0x0063DF30 PC1.0 0x0063E1A0 XB1.0 ?.
    void SetAnimation(Animation* apAnim);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Animation* GetAnimation() { return pAnimation; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00651ED0 XB1.2.1 0x82403B88 PC1.2 0x00651A00 PC1.1 0x006421C0 PC1.0 0x00642400 XB1.0 ?.
    virtual void RemoveAttachedArrow(ArrowProjectile* apArrow);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B240 XB1.2.1 0x82402B18 PC1.2 0x0064AEB0 PC1.1 0x00639BA0 PC1.0 0x00639DA0 XB1.0 ?.
    virtual ItemChange* GetCurrentWeapon(bool abCheck);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B270 XB1.2.1 0x82402B80 PC1.2 0x0064AEE0 PC1.1 0x00639BD0 PC1.0 0x00639DD0 XB1.0 ?.
    virtual ItemChange* GetCurrentTorch(bool abCheck);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B2A0 XB1.2.1 0x82402BE8 PC1.2 0x0064AF10 PC1.1 0x00639C00 PC1.0 0x00639E00 XB1.0 ?.
    virtual ItemChange* GetCurrentAmmo(bool abCheck);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B2D0 XB1.2.1 0x82402C50 PC1.2 0x0064AF40 PC1.1 0x00639C30 PC1.0 0x00639E30 XB1.0 ?.
    virtual ItemChange* GetCurrentShield(bool abCheck);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AE90 XB1.2.1 0x823FB610 PC1.2 0x0064AB00 PC1.1 0x00638730 PC1.0 0x006389A0 XB1.0 ?.
    virtual bool SetCurrentTorch(ItemChange* entry);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AED0 XB1.2.1 0x823FB660 PC1.2 0x0064AB40 PC1.1 0x00638770 PC1.0 0x006389E0 XB1.0 ?.
    virtual bool SetCurrentAmmo(ItemChange* entry);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AF10 XB1.2.1 0x823FB6B0 PC1.2 0x0064AB80 PC1.1 0x006387B0 PC1.0 0x00638A20 XB1.0 ?.
    virtual bool SetCurrentShield(ItemChange* entry);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B110 XB1.2.1 0x823FFBC0 PC1.2 0x0064AD80 PC1.1 0x00639720 PC1.0 0x00639920 XB1.0 ?.
    virtual NiNode* GetWeaponBone(BipedAnim* skinInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AE70 XB1.2.1 0x823F9520 PC1.2 0x0064AAE0 PC1.1 0x00637FA0 PC1.0 0x00638210 XB1.0 ?.
    virtual void TransferDisease(MagicCaster* apCaster, SpellItem* apSpell, MagicTarget* apDesiredTarget, bool abLoadCast);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B150 XB1.2.1 0x823FFBF0 PC1.2 0x0064ADC0 PC1.1 0x00639760 PC1.0 0x00639960 XB1.0 ?.
    virtual NiNode* GetTorchBone(BipedAnim* skinInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B1B0 XB1.2.1 0x823FFC38 PC1.2 0x0064AE20 PC1.1 0x006397C0 PC1.0 0x006399C0 XB1.0 ?.
    virtual NiNode* GetShieldBone(BipedAnim* apBiped);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B1D0 XB1.2.1 0x823FFCA0 PC1.2 0x0064AE40 PC1.1 0x00639830 PC1.0 0x00639A30 XB1.0 ?.
    virtual NiNode* GetQuiverBone(BipedAnim* apBiped);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B1F0 XB1.2.1 0x823FFCB8 PC1.2 0x0064AE60 PC1.1 0x00639850 PC1.0 0x00639A50 XB1.0 ?.
    virtual NiNode* GetArrowBone(BipedAnim* apBiped);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B170 XB1.2.1 0x823FFC08 PC1.2 0x0064ADE0 PC1.1 0x00639780 PC1.0 0x00639980 XB1.0 ?.
    virtual NiNode* GetRightWeaponBone(BipedAnim* apBiped);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B190 XB1.2.1 0x823FFC20 PC1.2 0x0064AE00 PC1.1 0x006397A0 PC1.0 0x006399A0 XB1.0 ?.
    virtual NiNode* GetLeftWeaponBone(BipedAnim* apBiped);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00650920 XB1.2.1 0x824002E8 PC1.2 0x00650450 PC1.1 0x006398A0 PC1.0 0x00639AA0 XB1.0 ?.
    virtual void ProcessChooseSpell(Actor* actor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064D530 XB1.2.1 0x823F4FB0 PC1.2 0x0064D1A0 PC1.1 0x00637590 PC1.0 0x00637800 XB1.0 ?.
    virtual void ProcessFleeNonCombat(Actor* apActor);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00650F50 XB1.2.1 0x82400BD0 PC1.2 0x00650A80 PC1.1 0x0063FFD0 PC1.0 0x00640210 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 aiFlags, MobileObject* pmob);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00651AD0 XB1.2.1 0x82402D10 PC1.2 0x00651600 PC1.1 0x00641960 PC1.0 0x00641BA0 XB1.0 ?.
    UInt16 GetCharControllerSaveSize(MobileObject* pmob);
    // Saves the actor's animation state.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00651B90 XB1.2.1 0x82402E10 PC1.2 0x006516C0 PC1.1 0x00641A20 PC1.0 0x00641C60 XB1.0 ?.
    void SaveCharController(MobileObject* pmob);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064CFB0 XB1.2.1 0x823F4738 PC1.2 0x0064CC20 PC1.1 0x0063BBC0 PC1.0 0x0063BDD0 XB1.0 ?.
    virtual void ProcessPursue(Actor* apActor, bool abNewpackage, bool abInterateIndex, SInt32 emovemode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064BBC0 XB1.2.1 0x823F22F8 PC1.2 0x0064B830 PC1.1 0x0063AAD0 PC1.0 0x0063ACE0 XB1.0 ?.
    virtual bool EnterCombat(Actor* apActor, Actor* apTarget, bool absendalarm, bool abfleeing, bool abForceFlee, bool abIsAggressor, char acTeam, bool bforcecombat, bool bIgnoreDefensivePackage, bool abCastSpell);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006508D0 XB1.2.1 0x823FFC50 PC1.2 0x00650400 PC1.1 0x006397E0 PC1.0 0x006399E0 XB1.0 ?.
    virtual NiNode* GetSheathedWeaponBone(BipedAnim* biped);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006506C0 XB1.2.1 0x823FEA80 PC1.2 0x006501F0 PC1.1 0x00639530 PC1.0 0x00639730 XB1.0 ?.
    virtual void ProcessMovementBlockedWait(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064ADC0 XB1.2.1 0x823F6E28 PC1.2 0x0064AA60 PC1.1 0x00637F20 PC1.0 0x00638190 XB1.0 ?.
    virtual void ProcessCast(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AE20 XB1.2.1 0x823F6ED8 PC1.2 0x0064AA30 PC1.1 0x00617AF0 PC1.0 0x00617C20 XB1.0 ?.
    virtual void ProcessNotify(Actor* apActor);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629420 XB1.2.1 0x823E4AF8 PC1.2 0x00629200 PC1.1 0x0061BA90 PC1.0 0x0061BD10 XB1.0 ?.
    virtual ObjectstoAquire* GetSavedAquireObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629430 XB1.2.1 0x823E4AF0 PC1.2 0x00629210 PC1.1 F0x0076DF50 PC1.0 F0x0061BD20 XB1.0 ?.
    virtual void SetSavedAquireObject(ObjectstoAquire* apobject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006294C0 XB1.2.1 0x823E4790 PC1.2 0x006292A0 PC1.1 0x0061BB20 PC1.0 0x0061BDC0 XB1.0 ?.
    virtual bool GetShouldRefreshMagicShadersEffects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006294E0 XB1.2.1 0x823E4780 PC1.2 0x006292C0 PC1.1 0x0061BB40 PC1.0 0x0061BDE0 XB1.0 ?.
    virtual float GetAlphaMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629500 XB1.2.1 0x823E4770 PC1.2 0x006292E0 PC1.1 0x0061BB60 PC1.0 0x0061BE00 XB1.0 ?.
    virtual float GetScriptRefractionPower();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006295B0 XB1.2.1 0x823E4720 PC1.2 0x00629390 PC1.1 0x0061BC10 PC1.0 0x0061BEB0 XB1.0 ?.
    virtual bool GetForceNextUpdate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006295D0 XB1.2.1 0x823E46E8 PC1.2 0x006293B0 PC1.1 0x0061BC30 PC1.0 0x0061BED0 XB1.0 ?.
    virtual bool GetIsSummonedCreature();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629600 XB1.2.1 0x823E46D8 PC1.2 0x006293E0 PC1.1 0x0061BC60 PC1.0 0x0061BF00 XB1.0 ?.
    virtual BSSimpleList<ArrowProjectile*>* GetAttachedArrowList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629550 XB1.2.1 0x823E4740 PC1.2 0x00629330 PC1.1 0x0061BBB0 PC1.0 0x0061BE50 XB1.0 ?.
    virtual void SetRefreshFlareFlags();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629640 XB1.2.1 0x823E4800 PC1.2 0x00629420 PC1.1 0x0061BCA0 PC1.0 0x0061BF40 XB1.0 ?.
    virtual UInt32 GetCurrentFurnitureIndex();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B080 XB1.2.1 0x823FC798 PC1.2 0x0064ACF0 PC1.1 0x00638FC0 PC1.0 0x006391C0 XB1.0 ?.
    virtual KNOCK_STATE_ENUM GetKnockState();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B090 XB1.2.1 0x823FD430 PC1.2 0x0064AD00 PC1.1 0x00638FD0 PC1.0 0x006391D0 XB1.0 ?.
    virtual SIT_SLEEP_STATE GetSitSleepState();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006293E0 XB1.2.1 0x823E4970 PC1.2 0x006291D0 PC1.1 0x0061BA60 PC1.0 0x0061BCE0 XB1.0 ?.
    virtual bool IsRunningRunOnce();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629540 XB1.2.1 0x823E4B68 PC1.2 0x00629320 PC1.1 0x0061BBA0 PC1.0 0x0061BE40 XB1.0 ?.
    virtual void ClearFaceAnimationData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006294B0 XB1.2.1 0x823E4798 PC1.2 0x00629290 PC1.1 0x0061BB10 PC1.0 0x0061BDB0 XB1.0 ?.
    virtual void SetWeaponEnchantmentVisuals(TESEffectShader* apEffect);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006575B0 XB1.2.1 0x82403520 PC1.2 0x006570E0 PC1.1 0x00641E70 PC1.0 0x006420B0 XB1.0 ?.
    virtual void RefreshMagicShaderEffects(Actor* actor, bool abWeapon, bool abBody, bool abLoading);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006294D0 XB1.2.1 0x823E4788 PC1.2 0x006292B0 PC1.1 0x0061BB30 PC1.0 0x0061BDD0 XB1.0 ?.
    virtual void SetShouldRefreshMagicShadersEffects(bool abRefresh);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006294F0 XB1.2.1 0x823E4778 PC1.2 0x006292D0 PC1.1 0x0061BB50 PC1.0 0x0061BDF0 XB1.0 ?.
    virtual void SetAlphaMult(float afAlpha);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629510 XB1.2.1 0x823E4768 PC1.2 0x006292F0 PC1.1 0x0061BB70 PC1.0 0x0061BE10 XB1.0 ?.
    virtual void SetScriptRefractionPower(float afRefractPower);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006295A0 XB1.2.1 0x823E4728 PC1.2 0x00629380 PC1.1 0x0061BC00 PC1.0 0x0061BEA0 XB1.0 ?.
    virtual void SetForceNextUpdate(bool abForce);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006295C0 XB1.2.1 0x823E46F0 PC1.2 0x006293A0 PC1.1 0x0061BC20 PC1.0 0x0061BEC0 XB1.0 ?.
    virtual void SetIsSummonedCreature(bool abValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B040 XB1.2.1 0x823FB9E8 PC1.2 0x0064ACB0 PC1.1 0x006389F0 PC1.0 0x00638C60 XB1.0 ?.
    virtual TESPackage* GetPackageThatIsRunning();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AD50 XB1.2.1 0x823F1670 PC1.2 0x0064A9C0 PC1.1 0x006372C0 PC1.0 0x00637530 XB1.0 ?.
    virtual void SetFurniture(TESObjectREFR* pref, UInt8 aiindex, FurnitureMark* apMarker);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064CD60 XB1.2.1 0x823F43D8 PC1.2 0x0064C9D0 PC1.1 0x00637350 PC1.0 0x006375C0 XB1.0 ?.
    virtual bool SetupPathFinding(Actor* apActor, NiPoint3 aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00650D20 XB1.2.1 0x824008F0 PC1.2 0x00650850 PC1.1 0x00639980 PC1.0 0x00639B80 XB1.0 ?.
    virtual void RemoveAndAttachItems(MobileObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00656270 XB1.2.1 0x823FFF78 PC1.2 0x00655DA0 PC1.1 0x0063FAD0 PC1.0 0x0063FD10 XB1.0 ?.
    virtual void ForceWeaponDrawnSheathed(bool abDrawn, BipedAnim* apBiped, Animation* apAnim, Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00651DD0 XB1.2.1 0x824039F8 PC1.2 0x00651900 PC1.1 0x00639D00 PC1.0 0x00639F00 XB1.0 ?.
    void ForceBoneScale();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetAnimationActiveFlag(bool abflag)
    {
    }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064F650 XB1.2.1 0x823FB748 PC1.2 0x0064F1E0 PC1.1 0x00638830 PC1.0 0x00638AA0 XB1.0 ?.
    virtual void ResetTarget();
protected:
    // Steal procedure.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064FBF0 XB1.2.1 0x823FC120 PC1.2 0x0064F720 PC1.1 0x00638BB0 PC1.0 0x00638DB0 XB1.0 ?.
    virtual void ProcessBuyObject(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064F900 XB1.2.1 0x823FBC58 PC1.2 0x0064F430 PC1.1 0x0063DC10 PC1.0 0x0063DE80 XB1.0 ?.
    virtual void ProcessAquire(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064DF40 XB1.2.1 0x823F7A60 PC1.2 0x0064DBB0 PC1.1 0x0063CB50 PC1.0 0x0063CD60 XB1.0 ?.
    virtual void SetTargetForPackage(Actor* apActor);
    // Follows the package target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064DB20 XB1.2.1 0x823F57F0 PC1.2 0x0064D790 PC1.1 0x00637B70 PC1.0 0x00637DE0 XB1.0 ?.
    virtual void ProcessFollow(Actor* apActor, bool abflag, SInt32 emovemode, bool abpursuit);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064D710 XB1.2.1 0x823F52A8 PC1.2 0x0064D380 PC1.1 0x00637760 PC1.0 0x006379D0 XB1.0 ?.
    virtual void ProcessFlee(Actor* apActor);
public:
    // Rates the owned objects the actor has noticed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00653520 XB1.2.1 0x823F7EF0 PC1.2 0x00653050 PC1.1 0x00642D10 PC1.0 0x00642F50 XB1.0 ?.
    virtual void EvaluateOrderAquireList(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064E240 XB1.2.1 ? PC1.2 0x0062D790 PC1.1 0x0061E9B0 PC1.0 0x0063D040 XB1.0 ?.
    void SortObjectListByType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064E2B0 XB1.2.1 ? PC1.2 0x0062D800 PC1.1 0x0063CE30 PC1.0 0x0063D0A0 XB1.0 ?.
    void SortObjectListByDistance();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B060 XB1.2.1 0x823FBC40 PC1.2 0x0064ACD0 PC1.1 0x00638B90 PC1.0 0x00638D90 XB1.0 ?.
    virtual void ProcessSteal(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0064B060 XB1.2.1 ? PC1.2 F0x0064ACD0 PC1.1 F0x00638B90 PC1.0 F0x00638D90 XB1.0 ?.
    virtual void ProcessPickPocket(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064FF30 XB1.2.1 0x823FC658 PC1.2 0x0064FA60 PC1.1 0x00638F00 PC1.0 0x00639100 XB1.0 ?.
    virtual void ProcessDialogue(Actor* apActor);                          // 161
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064BAC0 XB1.2.1 0x823F14F0 PC1.2 0x0064B730 PC1.1 0x00637180 PC1.0 0x006373F0 XB1.0 ?.
    virtual void ProcessRemoveWorn(Actor* apActor, bool bInterateindex, bool bOnlyifClothes); // 162
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00652A20 XB1.2.1 0x823F5DC8 PC1.2 0x00652550 PC1.1 0x0063C100 PC1.0 0x0063C310 XB1.0 ?.
    virtual void ProcessTravel(Actor* apActor, bool abNewpackage, bool abInterateindex, SInt32 aemovemode); // 163
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00658550 XB1.2.1 0x823FB150 PC1.2 0x00658080 PC1.1 0x006438A0 PC1.0 0x00643AE0 XB1.0 ?.
    virtual bool SetCurrentWeapon(ItemChange* apweap, NiNode* ap3D);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00654D00 XB1.2.1 0x823FD438 PC1.2 0x00654830 PC1.1 0x0063E7D0 PC1.0 0x0063EA10 XB1.0 ?.
    virtual void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState, TESObjectREFR* apFurnitureRef, UInt8 acFurnitureIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006507C0 XB1.2.1 0x823FEC68 PC1.2 0x006502F0 PC1.1 0x00639620 PC1.0 0x00639820 XB1.0 ?.
    virtual void ProcessGetUpOneHour(Actor* apActor);
public:
    // Copies the state of another process.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B650 XB1.2.1 0x823F11D8 PC1.2 0x0064B2C0 PC1.1 0x00639FD0 PC1.0 0x0063A1E0 XB1.0 ?.
    void MiddleHighCopy(MiddleHighProcess* apProcess);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00650A00 XB1.2.1 0x82400428 PC1.2 0x00650530 PC1.1 0x0063FD10 PC1.0 0x0063FF50 XB1.0 ?.
    virtual void ClearCurrentDataforProcess(Actor* apActor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006578B0 XB1.2.1 0x823F38E8 PC1.2 0x006573E0 PC1.1 0x00643B70 PC1.0 0x00643DB0 XB1.0 ?.
    virtual void ProcessSleep(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00657A80 XB1.2.1 0x823F3C30 PC1.2 0x006575B0 PC1.1 0x00643D30 PC1.0 0x00643F70 XB1.0 ?.
    virtual void ProcessEat(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064F140 XB1.2.1 0x823FA9F8 PC1.2 0x0064ECD0 PC1.1 0x00638430 PC1.0 0x006386A0 XB1.0 ?.
    virtual void ProcessCombat(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064F400 XB1.2.1 0x823FADE8 PC1.2 0x0064EF90 PC1.1 0x0063D7C0 PC1.0 0x0063DA30 XB1.0 ?.
    virtual void ProcessAlarm(Actor* apActor);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00650BA0 XB1.2.1 0x82400640 PC1.2 0x006506D0 PC1.1 0x0063FE50 PC1.0 0x00640090 XB1.0 ?.
    virtual void SetLocationForPackage(Actor* apActor);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064F2D0 XB1.2.1 0x823FAC08 PC1.2 0x0064EE60 PC1.1 0x006385A0 PC1.0 0x00638810 XB1.0 ?.
    virtual bool ProcessCombatOneHour(Actor* apActor, float afTimeDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00652A00 XB1.2.1 0x823F38D8 PC1.2 0x00652530 PC1.1 0x0063B960 PC1.0 0x0063BB70 XB1.0 ?.
    virtual void ProcessAccompanyOneHour(Actor* apActor);                          // 164
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void FreeUpSpecialIdle(class Actor * apActor) // 165
    {
    }
public:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006349C0 XB1.2.1 0x823E4B08 PC1.2 0x00634880 PC1.1 - PC1.0 - XB1.0 -.
    virtual void RemoveActorFromDeadList(Actor* apActor);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006348E0 XB1.2.1 0x823E4A58 PC1.2 0x006347A0 PC1.1 0x0061C050 PC1.0 0x0061C2E0 XB1.0 ?.
    virtual NiPointer<bhkCharacterController> GetCharController();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B300 XB1.2.1 0x82402CB8 PC1.2 0x0064AF70 PC1.1 0x00639C60 PC1.0 0x00639E60 XB1.0 ?.
    virtual SInt32 GetCreatureSoul(Creature* apCreature);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AF50 XB1.2.1 0x823FB700 PC1.2 0x0064ABC0 PC1.1 0x006387F0 PC1.0 0x00638A60 XB1.0 ?.
    virtual void SetTarget(TESObjectREFR* ref);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064B340 XB1.2.1 0x82402D08 PC1.2 0x0064AFB0 PC1.1 0x00639CA0 PC1.0 0x00639EA0 XB1.0 ?.
    virtual void SetCreatureSoul(SInt32 aiSoul);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006349D0 XB1.2.1 0x823E47D8 PC1.2 0x00634890 PC1.1 0x0061C110 PC1.0 0x0061C3A0 XB1.0 ?.
    virtual void SetLightingShaderProperty(BSShaderPPLightingProperty* aplight);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00651E70 XB1.2.1 0x82403A90 PC1.2 0x006519A0 PC1.1 0x00642160 PC1.0 0x006423A0 XB1.0 ?.
    virtual void AddAttachedArrow(ArrowProjectile* apArrow);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064F760 XB1.2.1 0x823FBA00 PC1.2 0x0064F2F0 PC1.1 0x00638A00 PC1.0 0x00638C70 XB1.0 ?.
    virtual void SetProcedureIndexRunning(SInt32 ainumb);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0064F7D0 XB1.2.1 0x823FBAB0 PC1.2 0x0064F3C0 PC1.1 0x00638A70 PC1.0 0x00638D30 XB1.0 ?.
    virtual void CreatePathSystem();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064F840 XB1.2.1 0x823FBB58 PC1.2 0x0062FF40 PC1.1 0x00638AD0 PC1.0 0x00619750 XB1.0 ?.
    virtual bool CheckIfHasObject(Actor* apActor, SInt32 ainumb);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064AE50 XB1.2.1 0x823F9510 PC1.2 0x0064AAC0 PC1.1 0x00637F80 PC1.0 0x006381F0 XB1.0 ?.
    virtual void CastAbility(MagicCaster* apCaster, SpellItem* apSpell, bool abLoadCast);
protected:
    // Light level around the actor, 0 to 100.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00655FE0 XB1.2.1 0x823FFCF0 PC1.2 0x00655B10 PC1.1 0x0063F860 PC1.0 0x0063FAA0 XB1.0 ?.
    virtual float CalculateLightValue(Actor* apActor, bool LightingValueWithTorch);

public:
    BSSimpleList<TESObjectREFR*> DeadDetectList; // A8. Name src: OR PDB
    BSSimpleList<TESObjectREFR*> RefListChairBed;          // B0. Name src: OR PDB
    float fPursueTimer;                        // B8. Name src: OR PDB
    float fTorchEvalTimer;                        // BC. Name src: OR PDB
    TESPackage* pRunOncePackage;                  // C0. Name src: OR PDB
    float fEquippedWeight;                        // C4. Name src: OR PDB
    bool bDoneOnce;                        // C8. Name src: OR PDB
    UInt8 padC9[0x3];                   // C9. Name src: inferred
protected:
    SInt32 iRunOnceProcedureIndex;                  // CC. Name src: OR PDB
    bool bCompleteMovement;  // D0. Name src: OR PDB
public:
    UInt8 padD1[3];  // D1. never accessed in 2006. Name src: inferred
protected:
    NiPoint3 lastSeenPostion;          // D4. Name src: OR PDB
    PACKAGE_OBJECT_TYPE eUseItem;                       // E0. Name src: OR PDB
    ItemChange* pWeapon;        // E4. Name src: OR PDB
    ItemChange* pTorch;         // E8. Name src: OR PDB
    ItemChange* pAmmo;          // EC. Name src: OR PDB
    ItemChange* pShield;        // F0. Name src: OR PDB
    bool bWeaponBow;                        // F4. Name src: OR PDB
    bool bWeaponStaff;                        // F5. Name src: OR PDB
public:
    UInt8 padF6[0x2];                   // F6. Name src: inferred
protected:
    float fWeaponValue;                        // F8. Name src: OR PDB
    NiNode* pWeaponBone;                  // FC. Name src: OR PDB
    NiNode* pTorchBone;                 // 100. Name src: OR PDB
    NiNode* pShieldBone;                 // 104. Name src: OR PDB
    NiNode* pSheathedWeaponBone;                 // 108. Name src: OR PDB
    NiNode* pQuiverBone;                 // 10C. Name src: OR PDB
    NiNode* pArrowBone;                     // 110. Name src: OR PDB
    bool bWantWeaponDrawn;                       // 114. Name src: OR PDB
    bool bWeaponDrawn;                       // 115. Name src: OR PDB
public:
    UInt8 pad116[0x2];                  // 116. Name src: inferred
protected:
    NiPointer<bhkCharacterController> spCharController; // 118. Name src: OR PDB
    char cKnockState;                       // 11C. Name src: OR PDB
    UInt8 cSitSleepState;                       // 11D. Name src: OR PDB
public:
    UInt8 pad11E[0x2];                  // 11E. Name src: inferred
protected:
    TESObjectREFR* pCurrentFurniture;                      // 120. Name src: OR PDB
    UInt8 cCurrentFurnitureIndex;                       // 124. Name src: OR PDB
public:
    UInt8 pad125[0x3];                  // 125. Name src: inferred
protected:
    FurnitureMark FurnitureMarker;      // 128. Name src: OR PDB
    SInt16 iSoul;                       // 138. Name src: OR PDB
public:
    UInt8 pad13A[0x2];                  // 13A. Name src: inferred
protected:
    Actor* pCommandingActor;            // 13C. Name src: OR PDB
    TESObjectWEAP* pLastBoundWeapon;    // 140. Name src: OR PDB
    MagicItem* pCurrentSpell;                      // 144. Name src: OR PDB
    MagicItem* pCurrentPackageSpell;               // 148. Name src: OR PDB
    bool bCheckMagicNode;                       // 14C. Name src: OR PDB
public:
    UInt8 pad14D[0x3];                  // 14D. Name src: inferred
protected:
    TESEffectShader* pCurrentWeaponEffect;                      // 150. Name src: OR PDB
    float fAlphaMult;                   // 154. Name src: OR PDB
    float fScriptRefractPower;          // 158. Name src: OR PDB
    BSFaceGenAnimationData* m_pFaceAnimationData; // 15C. Name src: OR PDB
    bool bRefreshMagicShaderEffects;    // 160. Name src: OR PDB
    bool bRefreshFlareFlags;            // 161. Name src: OR PDB
public:
    UInt8 pad162[0x2];                  // 162. Name src: inferred
protected:
    UInt32 uiFlareFlags;                // 164. Name src: OR PDB
    bool bPickPocketed;                       // 168. Name src: OR PDB
    bool bDoneClothesChange;                       // 169. Name src: OR PDB
    bool bDetectLifeDetected;                       // 16A. Name src: OR PDB
    bool bSummonedCreature;             // 16B. Name src: OR PDB
    bool bUpdate3dModel;                       // 16C. Name src: OR PDB
    bool bForceNextUpdate;              // 16D. Name src: OR PDB
public:
    UInt8 pad16E[0x2];                  // 16E. Name src: inferred
protected:
    BSSimpleList<ArrowProjectile*>* pAttachedArrowList; // 170. Name src: OR PDB
private:
    BSSimpleList<ActiveEffect*>* pActiveEffectList;                      // 174. Name src: OR PDB
    MagicTarget* pDesiredTarget;        // 178. Name src: OR PDB
    Animation* pAnimation;            // 17C. Name src: OR PDB
    bool bBeenAttacked;                       // 180. Name src: OR PDB
public:
    UInt8 pad181[0x3];                  // 181. Name src: inferred
private:
    NiPointer<BSShaderPPLightingProperty> pLightingProperty; // 184. Name src: OR PDB
    BSBound* pBSBound;                    // 188 bounding box. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00629EE0 XB1.2.1 ? PC1.2 0x0064F360 PC1.1 F0x006170F0 PC1.0 0x00638CE0 XB1.0 ?.
    virtual void EndMoveMessage(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00629580 XB1.2.1 ? PC1.2 F0x00629360 PC1.1 F0x0061BBE0 PC1.0 F0x0061BE80 XB1.0 ?.
    virtual BSBound* GetBSBound() { return pBSBound; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00629590 XB1.2.1 ? PC1.2 F0x00629370 PC1.1 F0x0061BBF0 PC1.0 F0x0061BE90 XB1.0 ?.
    virtual void SetBSBound(BSBound* apBound) { pBSBound = apBound; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual PROCESS_TYPE GetProcessLevel() { return PROCESS_TYPE_MIDDLE_HIGH; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00629410 XB1.2.1 ? PC1.2 F0x004AEE90 PC1.1 F0x004A7460 PC1.0 F0x004A75E0 XB1.0 ?.
    virtual void SetAquireObject(ObjectstoAquire* apaquire) { pAquireObject = apaquire; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042BB10 XB1.2.1 ? PC1.2 F0x0042B920 PC1.1 F0x0042A8A0 PC1.0 F0x0061BDA0 XB1.0 ?.
    virtual TESEffectShader* GetWeaponEnchantmentVisuals() { return (TESEffectShader*)pCurrentWeaponEffect; }
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006505D0 XB1.2.1 0x823FE918 PC1.2 0x00650100 PC1.1 0x0063EE40 PC1.0 0x0063F080 XB1.0 ?.
    static bool EvaluateReferenceforSitSleep(TESObjectREFR* apRef, intptr_t aiFilterData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006553E0 XB1.2.1 0x823FE6D0 PC1.2 0x00654F10 PC1.1 0x006439E0 PC1.0 0x00643C20 XB1.0 ?.
    void FindBedChairs(Actor* apActor, bool abSit);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00657340 XB1.2.1 0x82402FE8 PC1.2 0x00656E70 PC1.1 0x00641C00 PC1.0 0x00641E40 XB1.0 ?.
    void LoadCharController(MobileObject* pmob);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDetectLifeDetected() { return bDetectLifeDetected ? true : false; }
};

// Theft ratings. Names unknown.
namespace AiFormulas { SInt32 WantstoStealFromGround(SInt32 aiSneakSkillModed, SInt32 aiResponsibility); }
namespace AiFormulas { SInt32 WantstoPickPocket(SInt32 aiSneakSkillModed, SInt32 aiResponsibility); }
namespace AiFormulas { SInt32 WantstoKillForItem(SInt32 aiCombatLevelTowardsTarget, SInt32 aiResponsibility); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629370 XB1.2.1 0x823E4908 PC1.2 0x00629160 PC1.1 0x0061B9F0 PC1.0 0x0061BC70 XB1.0 ?.
inline void MiddleHighProcess::SetCurrentSpell(MagicItem* apCurrentSpell)
{
    pCurrentSpell = apCurrentSpell;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006293B0 XB1.2.1 0x823E48E8 PC1.2 0x006291A0 PC1.1 0x0061BA30 PC1.0 0x0061BCB0 XB1.0 ?.
inline void MiddleHighProcess::SetShouldCheckMagicNode(bool abCheck)
{
    bCheckMagicNode = abCheck;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006293C0 XB1.2.1 0x823E4AE8 PC1.2 0x006291B0 PC1.1 0x0061BA40 PC1.0 0x0061BCC0 XB1.0 ?.
inline bool MiddleHighProcess::IsCurrentWeaponBow()
{
    return bWeaponBow;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006293F0 XB1.2.1 0x823E4B00 PC1.2 0x006291E0 PC1.1 0x0061BA70 PC1.0 0x0061BCF0 XB1.0 ?.
inline bool MiddleHighProcess::GetCurrentMovementComplete()
{
    return bCompleteMovement;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629440 XB1.2.1 0x823E48E0 PC1.2 0x00629220 PC1.1 0x0061BAA0 PC1.0 0x0061BD30 XB1.0 ?.
inline void MiddleHighProcess::SetKnockState(KNOCK_STATE_ENUM aeKnockState)
{
    cKnockState = aeKnockState;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629450 XB1.2.1 0x823E4B80 PC1.2 0x00629230 PC1.1 0x0061BAB0 PC1.0 0x0061BD40 XB1.0 ?.
inline MagicItem* MiddleHighProcess::GetCurrentPackageSpell()
{
    return pCurrentPackageSpell;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629460 XB1.2.1 0x823E4B78 PC1.2 0x00629240 PC1.1 0x0061BAC0 PC1.0 0x0061BD50 XB1.0 ?.
inline void MiddleHighProcess::SetCurrentPackageSpell(MagicItem* apSpell)
{
    pCurrentPackageSpell = apSpell;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629470 XB1.2.1 0x823E47D0 PC1.2 0x00629250 PC1.1 0x0061BAD0 PC1.0 0x0061BD60 XB1.0 ?.
inline void MiddleHighProcess::SetCommandingActor(Actor* apActor)
{
    pCommandingActor = apActor;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629480 XB1.2.1 0x823E47C8 PC1.2 0x00629260 PC1.1 0x0061BAE0 PC1.0 0x0061BD70 XB1.0 ?.
inline Actor* MiddleHighProcess::GetCommandingActor()
{
    return pCommandingActor;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629490 XB1.2.1 0x823E47C0 PC1.2 0x00629270 PC1.1 0x0061BAF0 PC1.0 0x0061BD80 XB1.0 ?.
inline void MiddleHighProcess::SetLastBoundWeapon(TESObjectWEAP* apBoundWeapon)
{
    pLastBoundWeapon = apBoundWeapon;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006294A0 XB1.2.1 0x823E47B8 PC1.2 0x00629280 PC1.1 0x0061BB00 PC1.0 0x0061BD90 XB1.0 ?.
inline TESObjectWEAP* MiddleHighProcess::GetLastBoundWeapon()
{
    return pLastBoundWeapon;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629530 XB1.2.1 0x823E4B58 PC1.2 0x00629310 PC1.1 0x0061BB90 PC1.0 0x0061BE30 XB1.0 ?.
inline void MiddleHighProcess::SetDoneOnce(bool abflag)
{
    bDoneOnce = abflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629560 XB1.2.1 0x823E4B18 PC1.2 0x00629340 PC1.1 0x0061BBC0 PC1.0 0x0061BE60 XB1.0 ?.
inline bool MiddleHighProcess::GetPickpocketed()
{
    return bPickPocketed;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629570 XB1.2.1 0x823E4B10 PC1.2 0x00629350 PC1.1 0x0061BBD0 PC1.0 0x0061BE70 XB1.0 ?.
inline void MiddleHighProcess::SetPickpocketed(bool abflag)
{
    bPickPocketed = abflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006295E0 XB1.2.1 0x823E4898 PC1.2 0x006293C0 PC1.1 0x0061BC40 PC1.0 0x0061BEE0 XB1.0 ?.
inline void MiddleHighProcess::Set3DUpdateFlag(bool abflag)
{
    bUpdate3dModel = abflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006295F0 XB1.2.1 0x823E4890 PC1.2 0x006293D0 PC1.1 0x0061BC50 PC1.0 0x0061BEF0 XB1.0 ?.
inline bool MiddleHighProcess::Get3DUpdateFlag()
{
    return bUpdate3dModel;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629610 XB1.2.1 0x823E4888 PC1.2 0x006293F0 PC1.1 0x0061BC70 PC1.0 0x0061BF10 XB1.0 ?.
inline float MiddleHighProcess::GetWeaponScore()
{
    return fWeaponValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629620 XB1.2.1 0x823E4880 PC1.2 0x00629400 PC1.1 0x0061BC80 PC1.0 0x0061BF20 XB1.0 ?.
inline void MiddleHighProcess::SetWeaponScore(float afvalue)
{
    fWeaponValue = afvalue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629630 XB1.2.1 0x823E4808 PC1.2 0x00629410 PC1.1 0x0061BC90 PC1.0 0x0061BF30 XB1.0 ?.
inline TESObjectREFR* MiddleHighProcess::GetCurrentFurniture()
{
    return (TESObjectREFR*)pCurrentFurniture;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006294B0 XB1.2.1 0x823E4798 PC1.2 0x00629290 PC1.1 0x0061BB10 PC1.0 0x0061BDB0 XB1.0 ?.
inline void MiddleHighProcess::SetWeaponEnchantmentVisuals(TESEffectShader* apEffect)
{
    pCurrentWeaponEffect = apEffect;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006294D0 XB1.2.1 0x823E4788 PC1.2 0x006292B0 PC1.1 0x0061BB30 PC1.0 0x0061BDD0 XB1.0 ?.
inline void MiddleHighProcess::SetShouldRefreshMagicShadersEffects(bool abRefresh)
{
    bRefreshMagicShaderEffects = abRefresh;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006294E0 XB1.2.1 0x823E4780 PC1.2 0x006292C0 PC1.1 0x0061BB40 PC1.0 0x0061BDE0 XB1.0 ?.
inline float MiddleHighProcess::GetAlphaMult()
{
    return fAlphaMult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006294F0 XB1.2.1 0x823E4778 PC1.2 0x006292D0 PC1.1 0x0061BB50 PC1.0 0x0061BDF0 XB1.0 ?.
inline void MiddleHighProcess::SetAlphaMult(float afAlpha)
{
    fAlphaMult = afAlpha;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629510 XB1.2.1 0x823E4768 PC1.2 0x006292F0 PC1.1 0x0061BB70 PC1.0 0x0061BE10 XB1.0 ?.
inline void MiddleHighProcess::SetScriptRefractionPower(float afRefractPower)
{
    fScriptRefractPower = afRefractPower;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629550 XB1.2.1 0x823E4740 PC1.2 0x00629330 PC1.1 0x0061BBB0 PC1.0 0x0061BE50 XB1.0 ?.
inline void MiddleHighProcess::SetRefreshFlareFlags()
{
    bRefreshFlareFlags = true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006295A0 XB1.2.1 0x823E4728 PC1.2 0x00629380 PC1.1 0x0061BC00 PC1.0 0x0061BEA0 XB1.0 ?.
inline void MiddleHighProcess::SetForceNextUpdate(bool abForce)
{
    bForceNextUpdate = abForce;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006295B0 XB1.2.1 0x823E4720 PC1.2 0x00629390 PC1.1 0x0061BC10 PC1.0 0x0061BEB0 XB1.0 ?.
inline bool MiddleHighProcess::GetForceNextUpdate()
{
    return bForceNextUpdate;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006295C0 XB1.2.1 0x823E46F0 PC1.2 0x006293A0 PC1.1 0x0061BC20 PC1.0 0x0061BEC0 XB1.0 ?.
inline void MiddleHighProcess::SetIsSummonedCreature(bool abValue)
{
    bSummonedCreature = abValue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629540 XB1.2.1 0x823E4B68 PC1.2 0x00629320 PC1.1 0x0061BBA0 PC1.0 0x0061BE40 XB1.0 ?.
inline void MiddleHighProcess::ClearFaceAnimationData()
{
    m_pFaceAnimationData = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006295D0 XB1.2.1 0x823E46E8 PC1.2 0x006293B0 PC1.1 0x0061BC30 PC1.0 0x0061BED0 XB1.0 ?.
inline bool MiddleHighProcess::GetIsSummonedCreature()
{
    return bSummonedCreature;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006349D0 XB1.2.1 0x823E47D8 PC1.2 0x00634890 PC1.1 0x0061C110 PC1.0 0x0061C3A0 XB1.0 ?.
inline void MiddleHighProcess::SetLightingShaderProperty(BSShaderPPLightingProperty* aplight)
{
    pLightingProperty = aplight;
}

#endif
