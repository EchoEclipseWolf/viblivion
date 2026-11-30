// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiOldAnimationConverter.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLookAtController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLookAtInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiOldAnimationConverter.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPathController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPathInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRollController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiObjectNET::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x006D43E0 XB1.2.1 0x8267B580 PC1.2 0x00970B00 PC1.1 0x00774620 PC1.0 0x007748C0 XB1.0 ?.
void NiOldAnimationConverter::Convert(NiStream& kStream, NiObject* pkObject)
{
    // If this file is greater than 10.1.0.104, then it is already correct
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }

    if (NiObjectNET::IsKindOf(&NiObjectNET::ms_RTTI, pkObject))
    {
        RecurseScene(kStream, (NiObjectNET*) pkObject);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D42D0 XB1.2.1 0x8267B448 PC1.2 0x009709F0 PC1.1 0x00774510 PC1.0 0x007747B0 XB1.0 ?.
void NiOldAnimationConverter::RecurseScene(NiStream& kStream, NiObjectNET* pkObject)
{
    if (pkObject == NULL)
        return;

    if (NiAVObject::IsKindOf(&NiAVObject::ms_RTTI, pkObject))
    {
        NiTimeController* pkController = pkObject->GetControllers();
        NiTimeController* pkNextController = 0;
        while (pkController != 0)
        {
            pkNextController = pkController->GetNext();
            if (pkController->IsKindOf(&NiRollController::ms_RTTI))
                ConvertRollController(
                    static_cast<NiRollController*>(pkController));
            else if (pkController->IsKindOf(&NiLookAtController::ms_RTTI))
                ConvertLookAtController(
                    static_cast<NiLookAtController*>(pkController));
            else if (pkController->IsKindOf(&NiPathController::ms_RTTI))
                ConvertPathController(
                    static_cast<NiPathController*>(pkController));

            pkController = pkNextController;
        }

        if (pkObject->IsNode())
        {
            NiNode* pkNode = (NiNode*) pkObject;
            for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
                RecurseScene(kStream, pkNode->GetAt(ui));
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D3BD0 XB1.2.1 0x8267AC58 PC1.2 0x009702F0 PC1.1 0x00773E60 PC1.0 0x00774100 XB1.0 ?.
void NiOldAnimationConverter::ConvertLookAtController(NiLookAtController* pkController)
{
    NiObjectNET* pkTarget = pkController->GetTarget();

    bool bSetOnTarget = false;
    NiTransformController* pkTransformController =
        static_cast<NiTransformController*>(
            pkTarget->GetController(&NiTransformController::ms_RTTI));

    NiInterpolator* existingInterp = 0;
    if (pkTransformController)
        existingInterp = pkTransformController->GetInterpolator();
    if (pkTransformController == 0 ||
        !NiIsKindOf(NiTransformInterpolator, existingInterp))
    {
        bSetOnTarget = true;
        pkTransformController = new NiTransformController();
        SynchronizeTimeControllers(pkController, pkTransformController);
    }

    NiLookAtInterpolator* pkLookAtInterp = new NiLookAtInterpolator();
    pkLookAtInterp->SetLookAt(pkController->GetLookAt());
    pkLookAtInterp->SetFlip(pkController->GetFlip());
    pkLookAtInterp->SetAxis((NiLookAtInterpolator::Axis) 
        pkController->GetAxis());

    NiPointer<NiInterpolator> spInterp = pkTransformController->GetInterpolator();

    if (spInterp && spInterp->IsKindOf(&NiTransformInterpolator::ms_RTTI))
    {
        NiTransformInterpolator* pkOldInterp = NiSmartPointerCast(
            NiTransformInterpolator, spInterp);

        if (pkOldInterp->GetNumPosKeys())
        {
            UInt32 uiNumKeys;
            NiAnimationKey::KeyType eType;
            UInt8 size;

            NiPoint3Interpolator* pkTranslateInterp = new NiPoint3Interpolator;
            NiPosKey* pkKeys = pkOldInterp->GetPosData(uiNumKeys, eType, size);

            pkTranslateInterp->SetKeys(pkKeys, uiNumKeys, eType);
            pkOldInterp->GetTransformData()->SetPosAnim(0, 0,
                NiAnimationKey::NOINTERP);
            pkLookAtInterp->SetTranslateInterpolator(pkTranslateInterp);
        }

        if (pkOldInterp->GetNumScaleKeys())
        {
            UInt32 uiNumKeys;
            NiAnimationKey::KeyType eType;
            UInt8 size;

            NiFloatInterpolator* pkScaleInterp = new NiFloatInterpolator;
            NiFloatKey* pkKeys = pkOldInterp->GetScaleData(uiNumKeys, eType, size);

            pkScaleInterp->SetKeys(pkKeys, uiNumKeys, eType);
            pkOldInterp->GetTransformData()->SetScaleAnim(0, 0,
                NiAnimationKey::NOINTERP);
            pkLookAtInterp->SetScaleInterpolator(pkScaleInterp);
        }
    }

    pkTransformController->SetInterpolator(pkLookAtInterp);
    pkLookAtInterp->Collapse();

    if (bSetOnTarget)
    {
        pkTransformController->SetTarget(pkTarget);
    }

    if (pkTarget)
    {
        pkTarget->RemoveController(pkController);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D3EB0 XB1.2.1 0x8267AFB8 PC1.2 0x009705D0 PC1.1 0x00774130 PC1.0 0x007743D0 XB1.0 ?.
void NiOldAnimationConverter::ConvertRollController(NiRollController* pkController)
{
    NiObjectNET* pkTarget = pkController->GetTarget();

    NiTransformController* pkTransformController = NULL;
    NiLookAtInterpolator* pkLookAtInterpolator = NULL;
    NiTimeController* pkCtlr = pkTarget->GetControllers();
    while (pkCtlr)
    {
        if (NiTransformController::IsKindOf(&NiTransformController::ms_RTTI, pkCtlr))
        {
            NiInterpolator* pkInterp = ((NiTransformController*) pkCtlr)
                ->GetInterpolator();
            if (NiLookAtInterpolator::IsKindOf(&NiLookAtInterpolator::ms_RTTI, pkInterp))
            {
                pkTransformController = (NiTransformController*) pkCtlr;
                pkLookAtInterpolator = (NiLookAtInterpolator*) pkInterp;
                break;
            }
        }
        pkCtlr = pkCtlr->GetNext();
    }

    if (pkTransformController != NULL && pkLookAtInterpolator != NULL)
    {
        NiFloatData* pkData = pkController->GetFloatData();
        NiFloatInterpolator* pkRollInterp = new NiFloatInterpolator(pkData);

        pkLookAtInterpolator->SetRollInterpolator(pkRollInterp);
        SynchronizeTimeControllers(pkController, pkTransformController);
            
        float fStart;
        float fEnd;

        pkLookAtInterpolator->GetActiveTimeRange(fStart, fEnd);
        pkLookAtInterpolator->GuaranteeTimeRange(fStart, fEnd);
        pkTransformController->ResetTimeExtrema();
        pkLookAtInterpolator->Collapse();
    }

    if (pkTarget)
    {
        pkTarget->RemoveController(pkController);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006D4000 XB1.2.1 0x8267B128 PC1.2 0x00970720 PC1.1 0x00774260 PC1.0 0x00774500 XB1.0 ?.
void NiOldAnimationConverter::ConvertPathController(NiPathController* pkController)
{
    NiObjectNET* pkTarget = pkController->GetTarget();

    NiPointer<NiTransformController> spTransformController =
        static_cast<NiTransformController*>(
            pkTarget->GetController(&NiTransformController::ms_RTTI));

    NiPathInterpolator* pkInterp = new NiPathInterpolator(
        pkController->GetPathData(), pkController->GetPctData());

    pkInterp->SetAllowFlip(pkController->GetAllowFlip());
    pkInterp->SetBank(pkController->GetBank());
    pkInterp->SetBankDir((NiPathInterpolator::BankDir) 
        pkController->GetBankDir());
    pkInterp->SetConstVelocity(pkController->GetConstVelocity());
    pkInterp->SetFollow(pkController->GetFollow());
    pkInterp->SetMaxBankAngle(pkController->GetMaxBankAngle());
    pkInterp->SetSmoothing(pkController->GetSmoothing());
    pkInterp->SetFollowAxis(pkController->GetFollowAxis());
    pkInterp->SetFlip(pkController->GetFlip());
    pkInterp->SetCurveTypeOpen(pkController->GetCurveTypeOpen());

    // If a transform controller does not exist or the one that was found
    // already has an interpolator, create and attach a new transform
    // controller.
    if (spTransformController == NULL ||
        spTransformController->GetInterpolator() != NULL)
    {
        spTransformController = new NiTransformController();
        spTransformController->SetInterpolator(pkInterp);
        spTransformController->SetTarget(pkTarget);
        SynchronizeTimeControllers(pkController, spTransformController);

        pkTarget->SetControllers(spTransformController->GetNext());
        spTransformController->SetNext(pkController->GetNext());
        pkController->SetNext(spTransformController);
    }
    else
    {
        spTransformController->SetInterpolator(pkInterp);
        SynchronizeTimeControllers(pkController, spTransformController);
    }

    pkInterp->Collapse();

    if (pkTarget)
        pkTarget->RemoveController(pkController);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D3B40 XB1.2.1 0x8267AB98 PC1.2 0x00970260 PC1.1 0x00773DD0 PC1.0 0x00774070 XB1.0 ?.
void NiOldAnimationConverter::SynchronizeTimeControllers(const NiTimeController* pkSrc, NiTimeController* pkDest)
{
    NiTimeController::AnimType animType = pkSrc->GetAnimType();
    pkDest->SetAnimType(animType);
    pkDest->SetActive(animType == NiTimeController::APP_TIME);
    pkDest->SetCycleType(pkSrc->GetCycleType());
    pkDest->SetPlayBackwards(pkSrc->GetPlayBackwards());
    pkDest->SetFrequency(pkSrc->GetFrequency());
    pkDest->SetBeginKeyTime(pkSrc->GetBeginKeyTime());
    pkDest->SetEndKeyTime(pkSrc->GetEndKeyTime());
    pkDest->SetActive(pkSrc->GetActive());
}
