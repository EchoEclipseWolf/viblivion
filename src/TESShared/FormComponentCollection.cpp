// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FormComponentCollection.cpp).
#include <ctype.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <intrin.h>
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESProduceForm.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSoundFile.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESTexture.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"
#include <time.h>
#include "Types.h"
#include <windows.h>

// FUNCTION PC1.2.1 0x0046C620 XB1.2.1 0x821922B8 PC1.2 0x0046C520 PC1.1 0x00465E50 PC1.0 0x00465EA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00466E60 XB1.2.1 ? PC1.2 0x00466D00 PC1.1 0x00460B70 PC1.0 0x00460B10 XB1.0 ?.
FormComponentCollection::FormComponentCollection()
{
    ClearFormComponentArray();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00466E80 XB1.2.1 0x8218D638 PC1.2 0x00466D20 PC1.1 0x00460B90 PC1.0 0x00460B30 XB1.0 ?.
void FormComponentCollection::InitFormComponentArray(TESForm* apForm)
{
    ClearFormComponentArray();
    for (SInt32 i = 0; i < 26; i++)
    {
        switch (i)
        {
        case 0:
            pFCArray[0] = apForm;
            break;
        case 1:
            this->pFCArray[1] = dynamic_cast<TESAIForm*>(apForm);
            break;
        case 3:
            pFCArray[3] = dynamic_cast<TESActorBaseData*>(apForm);
            break;
        case 4:
            pFCArray[4] = dynamic_cast<TESAttackDamageForm*>(apForm);
            break;
        case 5:
            pFCArray[5] = dynamic_cast<TESAttributes*>(apForm);
            break;
        case 6:
            pFCArray[6] = dynamic_cast<TESBipedModelForm*>(apForm);
            break;
        case 7:
            pFCArray[7] = dynamic_cast<TESContainer*>(apForm);
            break;
        case 8:
            pFCArray[8] = dynamic_cast<TESDescription*>(apForm);
            break;
        case 9:
            pFCArray[9] = dynamic_cast<TESEnchantableForm*>(apForm);
            break;
        case 10:
            pFCArray[10] = dynamic_cast<TESFullName*>(apForm);
            break;
        case 11:
            pFCArray[11] = dynamic_cast<TESHealthForm*>(apForm);
            break;
        case 12:
            pFCArray[12] = dynamic_cast<TESTexture*>(apForm);
            break;
        case 13:
            pFCArray[13] = dynamic_cast<TESLeveledList*>(apForm);
            break;
        case 14:
            pFCArray[14] = dynamic_cast<TESModel*>(apForm);
            break;
        case 15:
            pFCArray[15] = dynamic_cast<TESProduceForm*>(apForm);
            break;
        case 16:
            pFCArray[16] = dynamic_cast<TESQualityForm*>(apForm);
            break;
        case 17:
            pFCArray[17] = dynamic_cast<TESRaceForm*>(apForm);
            break;
        case 18:
            pFCArray[18] = dynamic_cast<TESScriptableForm*>(apForm);
            break;
        case 19:
            pFCArray[19] = dynamic_cast<TESSpellList*>(apForm);
            break;
        case 20:
            pFCArray[20] = dynamic_cast<TESUsesForm*>(apForm);
            break;
        case 21:
            pFCArray[21] = dynamic_cast<TESValueForm*>(apForm);
            break;
        case 22:
            pFCArray[22] = dynamic_cast<TESWeightForm*>(apForm);
            break;
        case 23:
            pFCArray[23] = dynamic_cast<TESSoundFile*>(apForm);
            break;
        case 24:
            pFCArray[24] = dynamic_cast<TESReactionForm*>(apForm);
            break;
        case 2:
            pFCArray[2] = dynamic_cast<TESAnimation*>(apForm);
            break;
        case 25:
            pFCArray[25] = dynamic_cast<TESModelList*>(apForm);
            break;
        default:
            Warning("Case not setup for form component type %i in InitFormComponentArray().", i);
            break;
        }
    }
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
FormComponentCollection::~FormComponentCollection()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00466D80 XB1.2.1 ? PC1.2 0x00466C20 PC1.1 0x00460AA0 PC1.0 0x00460A40 XB1.0 ?.
void FormComponentCollection::InitializeDataAllComponents()
{
    for (SInt32 i = 0; i < 26; i++)
    {
        if (pFCArray[i])
            this->pFCArray[i]->InitializeDataComponent();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00466DA0 XB1.2.1 ? PC1.2 0x00466C40 PC1.1 0x00460AC0 PC1.0 0x00460A60 XB1.0 ?.
void FormComponentCollection::ClearDataAllComponents()
{
    for (SInt32 i = 0; i < 26; i++)
    {
        if (pFCArray[i])
            this->pFCArray[i]->ClearDataComponent();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00466DD0 XB1.2.1 ? PC1.2 0x00466C70 PC1.1 0x00460AE0 PC1.0 0x00460A80 XB1.0 ?.
void FormComponentCollection::CopyAllComponents(FormComponentCollection* apFCC)
{
    if (!apFCC)
        return;
    for (SInt32 i = 0; i < 26; i++)
    {
        if (pFCArray[i] && apFCC->pFCArray[i])
            this->pFCArray[i]->CopyComponent(apFCC->pFCArray[i]);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00466E10 XB1.2.1 ? PC1.2 0x00466CB0 PC1.1 0x00460B20 PC1.0 0x00460AC0 XB1.0 ?.
bool FormComponentCollection::CompareAllComponents(FormComponentCollection* apFCC)
{
    if (!apFCC)
        return true;
    for (SInt32 i = 0; i < 26; i++)
    {
        if (pFCArray[i])
        {
            if (this->pFCArray[i]->CompareComponent(apFCC->pFCArray[i]))
                return true;
        }
        else if (apFCC->pFCArray[i])
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void FormComponentCollection::ClearFormComponentArray()
{
    memset(this, 0, sizeof(FormComponentCollection));
}
