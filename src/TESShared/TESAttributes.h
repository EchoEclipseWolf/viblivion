// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAttributes.h).
#ifndef TESSHARED_TESATTRIBUTES_H
#define TESSHARED_TESATTRIBUTES_H

#include "TESShared/ActorValue.h"
#include "TESShared/BaseFormComponent.h"

// Type location src: OR PDB.
// CLASS TESAttributes. Name src: EXE
class TESAttributes : public BaseFormComponent
{
public:
    // Writes the attributes to a buffer and returns their size.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468C80 XB1.2.1 ? PC1.2 0x00468B30 PC1.1 0x00462730 PC1.0 0x00462770 XB1.0 ?.
    UInt32 FillComponentValues(void* out);
    // Reads the attributes from a buffer and returns their size.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468CA0 XB1.2.1 ? PC1.2 0x00468B50 PC1.1 0x00462750 PC1.0 0x00462790 XB1.0 ?.
    UInt32 UpdateComponentValues(void* in);
    // Returns the attribute of an actor value code.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468AD0 XB1.2.1 ? PC1.2 0x00468980 PC1.1 0x00462770 PC1.0 0x004627B0 XB1.0 ?.
    UInt8 GetAttributeValue(ActorValue::Index aeActorValue) const;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468AF0 XB1.2.1 0x8218FB58 PC1.2 0x004689A0 PC1.1 0x00462790 PC1.0 0x004627D0 XB1.0 ?.
    void SetAttributeValue(ActorValue::Index aeActorValue, UInt8 aiValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetStrength() { return GetAttributeValue(ActorValue::STRENGTH); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetIntelligence() { return GetAttributeValue(ActorValue::INTELLIGENCE); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetWillpower() { return GetAttributeValue(ActorValue::WILLPOWER); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetAgility() { return GetAttributeValue(ActorValue::AGILITY); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetSpeed() { return GetAttributeValue(ActorValue::SPEED); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetEndurance() { return GetAttributeValue(ActorValue::ENDURANCE); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetPersonality();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetLuck();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStrength(UInt8 aiValue) { SetAttributeValue(ActorValue::STRENGTH, aiValue); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIntelligence(UInt8 aiValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWillpower(UInt8 aiValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAgility(UInt8 aiValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpeed(UInt8 aiValue) { SetAttributeValue(ActorValue::SPEED, aiValue); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEndurance(UInt8 aiValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPersonality(UInt8 aiValue) { SetAttributeValue(ActorValue::PERSONALITY, aiValue); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLuck(UInt8 aiValue);
    enum
    {
        kAttribute_Count = 8,
        kModified_BaseAttributes = 0x00000008,
    };

    // FUNCTION PC1.2.1 0x00468BB0 XB1.2.1 ? PC1.2 0x00468A60 PC1.1 0x00462850 PC1.0 0x00462890 XB1.0 ?.
    TESAttributes();
    // FUNCTION PC1.2.1 0x00468AB0 XB1.2.1 ? PC1.2 0x00468960 PC1.1 0x00462710 PC1.0 0x00462750 XB1.0 ?.
    ~TESAttributes();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468AC0 XB1.2.1 0x8218FA28 PC1.2 0x00468970 PC1.1 0x00462720 PC1.0 0x00462760 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468BD0 XB1.2.1 0x8218FA48 PC1.2 0x00468A80 PC1.1 0x00462870 PC1.0 0x004628B0 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468C20 XB1.2.1 0x8218FAC0 PC1.2 0x00468AD0 PC1.1 0x004628C0 PC1.0 0x00462900 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468B40 XB1.2.1 0x8218FBD0 PC1.2 0x004689F0 PC1.1 0x004627E0 PC1.0 0x00462820 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);                      // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468B60 XB1.2.1 0x8218FBE8 PC1.2 0x00468A10 PC1.1 0x00462800 PC1.0 0x00462840 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);                           // 05
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468B80 XB1.2.1 0x8218FC10 PC1.2 0x00468A30 PC1.1 0x00462820 PC1.0 0x00462860 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);               // 06

private:
    UInt8 cAttribute[kAttribute_Count]; // 04. Name src: OR PDB
};

#endif
