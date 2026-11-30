// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FormComponentCollection.h).
#ifndef TESSHARED_FORMCOMPONENTCOLLECTION_H
#define TESSHARED_FORMCOMPONENTCOLLECTION_H

#include <string.h>
#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"
#include "OblivionVersion.h"

// The base form components of a form, one pointer per component type.
// Type location src: OR PDB.
// CLASS FormComponentCollection. Name src: OR PDB
class FormComponentCollection
{
public:
    // FUNCTION PC1.2.1 0x0046C620 XB1.2.1 0x821922B8 PC1.2 0x0046C520 PC1.1 0x00465E50 PC1.0 0x00465EA0 XB1.0 ?.
    FormComponentCollection();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearFormComponentArray();
    // Fills the components by casting the form.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00466E80 XB1.2.1 0x8218D638 PC1.2 0x00466D20 PC1.1 0x00460B90 PC1.0 0x00460B30 XB1.0 ?.
    void InitFormComponentArray(TESForm* apForm);
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~FormComponentCollection();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00466DD0 XB1.2.1 ? PC1.2 0x00466C70 PC1.1 0x00460AE0 PC1.0 0x00460A80 XB1.0 ?.
    void CopyAllComponents(FormComponentCollection* other);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00466D80 XB1.2.1 ? PC1.2 0x00466C20 PC1.1 0x00460AA0 PC1.0 0x00460A40 XB1.0 ?.
    void InitializeDataAllComponents();
    // Calls Unk_01 on every component.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00466DA0 XB1.2.1 ? PC1.2 0x00466C40 PC1.1 0x00460AC0 PC1.0 0x00460A60 XB1.0 ?.
    void ClearDataAllComponents();
    // Whether any component differs.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00466E10 XB1.2.1 ? PC1.2 0x00466CB0 PC1.1 0x00460B20 PC1.0 0x00460AC0 XB1.0 ?.
    bool CompareAllComponents(FormComponentCollection* other);

private:
    BaseFormComponent* pFCArray[26]; // 00. Name src: OR PDB
};

#endif // TESSHARED_FORMCOMPONENTCOLLECTION_H
