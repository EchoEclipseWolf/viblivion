// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESValueForm.cpp).
#include "NativeMods/Records.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESValueForm.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ExteriorCellLoader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESWater.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0046C9C0 XB1.2.1 ? PC1.2 0x004702B0 PC1.1 F0x00469A20 PC1.0 F0x00469B30 XB1.0 ?.
void TESValueForm::InitializeDataComponent()
{
    iValue = 0;
}

// FUNCTION PC1.2.1 0x00470470 XB1.2.1 ? PC1.2 0x00470370 PC1.1 0x004699A0 PC1.0 0x00469AB0 XB1.0 ?.
TESValueForm::TESValueForm()
{
    iValue = 0;
}

// FUNCTION PC1.2.1 0x004703B0 XB1.2.1 ? PC1.2 0x004702A0 PC1.1 0x00469840 PC1.0 0x00469950 XB1.0 ?.
TESValueForm::~TESValueForm()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00470480 XB1.2.1 0x82199460 PC1.2 0x00470380 PC1.1 0x004699B0 PC1.0 0x00469AC0 XB1.0 ?.
void TESValueForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESValueForm* pCopy = dynamic_cast<TESValueForm*>(apCopyFC);
    if (pCopy)
    {
        SetFormValue(pCopy->iValue);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004704E0 XB1.2.1 0x821994C0 PC1.2 0x004703E0 PC1.1 0x00469850 PC1.0 0x00469960 XB1.0 ?.
bool TESValueForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESValueForm* pCompare = dynamic_cast<TESValueForm*>(apCompareFC);
    if (!pCompare)
        return true;
    return iValue != pCompare->iValue ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00470520 XB1.2.1 0x82199540 PC1.2 0x00470420 PC1.1 0x00469890 PC1.0 0x004699A0 XB1.0 ?.
SInt32 TESValueForm::GetFormValue(TESForm* apForm)
{
    TESValueForm* pComponent = dynamic_cast<TESValueForm*>(apForm);
    if (pComponent)
        return pComponent->GetFormValue();
    MagicItem* pmagicItem = dynamic_cast<MagicItem*>(apForm);
    if (pmagicItem) {
        double gold;
        if (NativeMods::HasRecordField(VIB_RECORD_VALUE) && NativeMods::FindRecordEdit(apForm->GetFormID(), VIB_RECORD_VALUE, gold))
            return static_cast<SInt32>(gold);
        return (SInt32)((EffectItemList*)pmagicItem)->GetCost(0);
    }
    return -1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004703C0 XB1.2.1 0x821995F8 PC1.2 0x004702C0 PC1.1 0x004698F0 PC1.0 0x00469A00 XB1.0 ?.
CPP_INLINE void TESValueForm::SetFormValue(SInt32 aiValue)
{
    iValue = aiValue;
    TESForm* pform = dynamic_cast<TESForm*>(this);
    if (pform)
        pform->AddChange(8);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00470400 XB1.2.1 0x82199650 PC1.2 0x00470300 PC1.1 0x00469930 PC1.0 0x00469A40 XB1.0 ?.
UInt16 TESValueForm::GetSaveSize(UInt32 aiFlags)
{
    UInt16 size = 0;
    if (aiFlags & kModified_GoldValue)
        size += 4;
    return size;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00470420 XB1.2.1 0x82199668 PC1.2 0x00470320 PC1.1 0x00469950 PC1.0 0x00469A60 XB1.0 ?.
void TESValueForm::SaveGame(UInt32 aiFlags)
{
    if (aiFlags & kModified_GoldValue)
        pSaveLoadGame->SaveGameData(&iValue, 4);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00470440 XB1.2.1 0x82199690 PC1.2 0x00470340 PC1.1 0x00469970 PC1.0 0x00469A80 XB1.0 ?.
void TESValueForm::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    if (aiFlags & kModified_GoldValue)
        pSaveLoadGame->LoadGameData(&iValue, 4);
}

SInt32 TESValueForm::GetFormValue()
{
    if (NativeMods::HasRecordField(VIB_RECORD_VALUE)) {
        auto* form = dynamic_cast<TESForm*>(this);
        double value;
        if (form && NativeMods::FindRecordEdit(form->GetFormID(), VIB_RECORD_VALUE, value)) return static_cast<SInt32>(value);
    }
    return iValue;
}
