// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScriptableForm.h).
#ifndef TESSHARED_TESSCRIPTABLEFORM_H
#define TESSHARED_TESSCRIPTABLEFORM_H

#include "TESShared/BaseFormComponent.h"

class TESForm;

class Script;

// Type location src: OR PDB.
// CLASS TESScriptableForm. Name src: EXE
class TESScriptableForm : public BaseFormComponent
{
    friend class AlchemyItem;
    friend class TESCreature;
    friend class TESFlora;
    friend class TESFurniture;
    friend class TESLevCreature;
    friend class TESNPC;
    friend class TESObjectACTI;
    friend class TESObjectAPPA;
    friend class TESObjectARMO;
    friend class TESObjectBOOK;
    friend class TESObjectCLOT;
    friend class TESObjectCONT;
    friend class TESObjectDOOR;
    friend class TESObjectLIGH;
    friend class TESObjectMISC;
    friend class TESObjectWEAP;
    friend class TESQuest;
    friend class TESSigilStone;
    friend class TESSoulGem;
public:
    // FUNCTION PC1.2.1 0x0046EF60 XB1.2.1 ? PC1.2 0x0046EE60 PC1.1 0x00468670 PC1.0 0x00468750 XB1.0 ?.
    TESScriptableForm();

    // Returns the script attached to a form, or null if it has none.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469570 XB1.2.1 0x82191790 PC1.2 0x00469430 PC1.1 0x00463070 PC1.0 0x004630B0 XB1.0 ?.
    static Script* GetFormScript(TESForm* form);
    // Sets the script of a form that has one.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetFormScript(TESForm* apForm, Script* apScript);

    // Writes the SCRI subrecord.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046EF80 XB1.2.1 ? PC1.2 0x0046EE80 PC1.1 0x004684F0 PC1.0 0x004685D0 XB1.0 ?.
    void Save();
    
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F020 XB1.2.1 0x82197C48 PC1.2 0x0046EF20 PC1.1 0x00468590 PC1.0 0x00468670 XB1.0 ?.
    void InitItem(TESForm* owner);
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046EF50 XB1.2.1 0x82197B60 PC1.2 0x0046EE50 PC1.1 0x004684E0 PC1.0 0x004685C0 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046EFB0 XB1.2.1 0x82197B70 PC1.2 0x0046EEB0 PC1.1 0x00468520 PC1.0 0x00468600 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046EFE0 XB1.2.1 0x82197BC8 PC1.2 0x0046EEE0 PC1.1 0x00468550 PC1.0 0x00468630 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Script* GetFormScript() { return pFormScript; }
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFormScript(Script* apScript);

private:
    Script* pFormScript;     // 04. Name src: OR PDB
    bool bIsInitialized;      // 08 script form ID has been resolved to a pointer. Name src: OR PDB
public:
    UInt8 pad09[3];     // 09. Name src: inferred
};

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469570 XB1.2.1 0x82191790 PC1.2 0x00469430 PC1.1 0x00463070 PC1.0 0x004630B0 XB1.0 ?.
inline Script* TESScriptableForm::GetFormScript(TESForm* apForm)
{
    TESScriptableForm* pSF = dynamic_cast<TESScriptableForm*>(apForm);
    if (pSF)
        return pSF->pFormScript;
    return 0;
}

#endif
