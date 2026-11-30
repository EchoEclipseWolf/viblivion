// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAttributes.cpp).
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include <time.h>

// FUNCTION PC1.2.1 0x00468BB0 XB1.2.1 ? PC1.2 0x00468A60 PC1.1 0x00462850 PC1.0 0x00462890 XB1.0 ?.
TESAttributes::TESAttributes()
{
    for (UInt32 i = 0; i < sizeof(cAttribute); i++)
        cAttribute[i] = 50;
}

// FUNCTION PC1.2.1 0x00468AB0 XB1.2.1 ? PC1.2 0x00468960 PC1.1 0x00462710 PC1.0 0x00462750 XB1.0 ?.
TESAttributes::~TESAttributes()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00468AC0 XB1.2.1 0x8218FA28 PC1.2 0x00468970 PC1.1 0x00462720 PC1.0 0x00462760 XB1.0 ?.
void TESAttributes::InitializeDataComponent()
{
    for (UInt32 i = 0; i < sizeof(cAttribute); i++)
        cAttribute[i] = 50;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00468BD0 XB1.2.1 0x8218FA48 PC1.2 0x00468A80 PC1.1 0x00462870 PC1.0 0x004628B0 XB1.0 ?.
void TESAttributes::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESAttributes* pCopy = dynamic_cast<TESAttributes*>(apCopyFC);
    if (pCopy)
    {
        for (int n = 0; n < kAttribute_Count; n++)
            cAttribute[n] = pCopy->cAttribute[ActorValue::ToArrayIndex(ActorValue::ATTRIBUTE, (ActorValue::Index)n)];
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468C20 XB1.2.1 0x8218FAC0 PC1.2 0x00468AD0 PC1.1 0x004628C0 PC1.0 0x00462900 XB1.0 ?.
bool TESAttributes::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESAttributes* pCompare = dynamic_cast<TESAttributes*>(apCompareFC);
    if (!pCompare)
        return true;
    for (int n = 0; n < kAttribute_Count; n++)
    {
        UInt8 value = pCompare->cAttribute[ActorValue::ToArrayIndex(ActorValue::ATTRIBUTE, (ActorValue::Index)n)];
        if (this->cAttribute[n] != value)
            return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468AD0 XB1.2.1 ? PC1.2 0x00468980 PC1.1 0x00462770 PC1.0 0x004627B0 XB1.0 ?.
UInt8 TESAttributes::GetAttributeValue(ActorValue::Index aeAttribute) const
{
    return cAttribute[ActorValue::ToArrayIndex(ActorValue::ATTRIBUTE, aeAttribute)];
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00468AF0 XB1.2.1 0x8218FB58 PC1.2 0x004689A0 PC1.1 0x00462790 PC1.0 0x004627D0 XB1.0 ?.
void TESAttributes::SetAttributeValue(ActorValue::Index aeAttribute, UInt8 acValue)
{
    cAttribute[ActorValue::ToArrayIndex(ActorValue::ATTRIBUTE, aeAttribute)] = acValue;
    TESForm* pform = dynamic_cast<TESForm*>(this);
    if (pform)
        pform->AddChange(kModified_BaseAttributes);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468C80 XB1.2.1 ? PC1.2 0x00468B30 PC1.1 0x00462730 PC1.0 0x00462770 XB1.0 ?.
UInt32 TESAttributes::FillComponentValues(void* attributes)
{
    memcpy(attributes, cAttribute, sizeof(cAttribute));
    return 8;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468CA0 XB1.2.1 ? PC1.2 0x00468B50 PC1.1 0x00462750 PC1.0 0x00462790 XB1.0 ?.
UInt32 TESAttributes::UpdateComponentValues(void* attributes)
{
    memcpy(cAttribute, attributes, sizeof(cAttribute));
    return 8;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468B40 XB1.2.1 0x8218FBD0 PC1.2 0x004689F0 PC1.1 0x004627E0 PC1.0 0x00462820 XB1.0 ?.
UInt16 TESAttributes::GetSaveSize(UInt32 aiFlags)
{
    UInt16 size = 0;
    if (aiFlags & kModified_BaseAttributes)
        size += kAttribute_Count;
    return size;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468B60 XB1.2.1 0x8218FBE8 PC1.2 0x00468A10 PC1.1 0x00462800 PC1.0 0x00462840 XB1.0 ?.
void TESAttributes::SaveGame(UInt32 aiFlags)
{
    if (aiFlags & kModified_BaseAttributes)
        pSaveLoadGame->SaveGameData(cAttribute, kAttribute_Count);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468B80 XB1.2.1 0x8218FC10 PC1.2 0x00468A30 PC1.1 0x00462820 PC1.0 0x00462860 XB1.0 ?.
void TESAttributes::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    if (aiFlags & kModified_BaseAttributes)
        pSaveLoadGame->LoadGameData(cAttribute, kAttribute_Count);
}
