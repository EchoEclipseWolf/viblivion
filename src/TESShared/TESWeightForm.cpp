// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWeightForm.cpp).
#include "NativeMods/Records.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESWeightForm.h"

// Shared with TESQualityForm::Init.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00470590 XB1.2.1 ? PC1.2 F0x0046E1F0 PC1.1 0x00469A20 PC1.0 0x00469B30 XB1.0 ?.
void TESWeightForm::InitializeDataComponent()
{
    fWeight = 0.0f;
}

// FUNCTION PC1.2.1 0x004705A0 XB1.2.1 ? PC1.2 0x00470490 PC1.1 0x00469B30 PC1.0 0x00469C40 XB1.0 ?.
TESWeightForm::TESWeightForm()
{
    fWeight = 0.0f;
}

// FUNCTION PC1.2.1 0x00470580 XB1.2.1 ? PC1.2 0x00470480 PC1.1 0x00469A10 PC1.0 0x00469B20 XB1.0 ?.
TESWeightForm::~TESWeightForm()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004705B0 XB1.2.1 0x821996E8 PC1.2 0x004704A0 PC1.1 0x00469A30 PC1.0 0x00469B40 XB1.0 ?.
void TESWeightForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESWeightForm* pCopy = dynamic_cast<TESWeightForm*>(apCopyFC);
    if (pCopy)
        fWeight = pCopy->fWeight;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004705E0 XB1.2.1 0x82199740 PC1.2 0x004704D0 PC1.1 0x00469A60 PC1.0 0x00469B70 XB1.0 ?.
bool TESWeightForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESWeightForm* pCompare = dynamic_cast<TESWeightForm*>(apCompareFC);
    if (!pCompare)
        return true;
    return fWeight != pCompare->fWeight ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00470620 XB1.2.1 0x821997C0 PC1.2 0x00470510 PC1.1 0x00469AA0 PC1.0 0x00469BB0 XB1.0 ?.
float TESWeightForm::GetFormWeight(TESForm* apForm)
{
    if (apForm)
    {
        TESWeightForm* pweight;
        switch (apForm->GetFormType())
        {
        case INGR_ID:
            pweight = static_cast<IngredientItem*>(apForm);
            break;
        case ALCH_ID:
            pweight = static_cast<AlchemyItem*>(apForm);
            break;
        case BOOK_ID:
            pweight = static_cast<TESObjectBOOK*>(apForm);
            break;
        case WEAP_ID:
            pweight = static_cast<TESObjectWEAP*>(apForm);
            break;
        case APPA_ID:
            pweight = static_cast<TESObjectAPPA*>(apForm);
            break;
        case MISC_ID:
            pweight = static_cast<TESObjectMISC*>(apForm);
            break;
        case SLGM_ID:
            pweight = static_cast<TESSoulGem*>(apForm);
            break;
        case KEYM_ID:
            pweight = static_cast<TESKey*>(apForm);
            break;
        case SGST_ID:
            pweight = static_cast<TESSigilStone*>(apForm);
            break;
        case CONT_ID:
            pweight = static_cast<TESObjectCONT*>(apForm);
            break;
        case ARMO_ID:
            pweight = static_cast<TESObjectARMO*>(apForm);
            break;
        case CLOT_ID:
            pweight = static_cast<TESObjectCLOT*>(apForm);
            break;
        case LIGH_ID:
            pweight = static_cast<TESObjectLIGH*>(apForm);
            break;
        case AMMO_ID:
            pweight = static_cast<TESAmmo*>(apForm);
            break;
        default:
            return -1.0f;
        }
        if (pweight)
            return pweight->GetFormWeight();
    }
    return -1.0f;
}

float TESWeightForm::GetFormWeight()
{
    if (NativeMods::HasRecordField(VIB_RECORD_WEIGHT)) {
        auto* form = dynamic_cast<TESForm*>(this);
        double value;
        if (form && NativeMods::FindRecordEdit(form->GetFormID(), VIB_RECORD_WEIGHT, value)) return static_cast<float>(value);
    }
    return fWeight;
}
