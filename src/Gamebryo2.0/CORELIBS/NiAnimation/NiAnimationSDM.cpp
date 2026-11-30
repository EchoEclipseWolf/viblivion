// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationSDM.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiActorManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAlphaController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationSDM.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendQuaternionInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolTimelineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplinePoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFlipController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatsExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatsExtraDataPoint3Controller.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLightColorController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLightDimmerController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLookAtController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLookAtInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMaterialColorController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMorphData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiOldAnimationConverter.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPathController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPathInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuaternionInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRollController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequenceStreamHelper.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStringPalette.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextureTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiUVController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiUVData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiVisController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"

typedef NiTAbstractPoolAllocator<NiActorManager::TimelineData> NiTimelineDataPool;

// GLOBAL PC1.2.1 0x00B3EA68 XB1.2.1 ? PC1.2 0x00BA9670 PC1.1 0x00B655F0 PC1.0 0x00B4B978 XB1.0 ? NiTAbstractPoolAllocator<class NiActorManager::TimelineData>::ms_pkFreeMem. Name src: FNV PDB
template <> NiTimelineDataPool::AllocNode* NiTimelineDataPool::ms_pkFreeMem = 0;
// GLOBAL PC1.2.1 0x00B3EA64 XB1.2.1 ? PC1.2 0x00BA966C PC1.1 0x00B655EC PC1.0 0x00B4B974 XB1.0 ? NiTAbstractPoolAllocator<class NiActorManager::TimelineData>::ms_pkBlockHeader. Name src: FNV PDB
template <> NiTimelineDataPool::AllocNode* NiTimelineDataPool::ms_pkBlockHeader = 0;

// FUNCTION PC1.2.1 0x00401160 XB1.2.1 ? PC1.2 0x00401160 PC1.1 0x004011D0 PC1.0 0x00401750 XB1.0 ?.
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x006C31A0 XB1.2.1 ? PC1.2 0x0095E3F0 PC1.1 0x006F07A0 PC1.0 0x006F0920 XB1.0 ?.
template <>
void NiTimelineDataPool::_SDMShutdown()
{
    AllocNode* block = ms_pkBlockHeader;
    while (block)
    {
        AllocNode* next = block->m_pkNext;
        delete[] block;
        block = next;
    }
    ms_pkBlockHeader = 0;
    ms_pkFreeMem = 0;
}

bool NiAnimationSDM::ms_bInitialized = false;

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. GLOBAL PC1.2.1 0x00B3CA30 XB1.2.1 ? PC1.2 0x00BA7638 PC1.1 0x00B01798 PC1.0 0x00AE7B18 XB1.0 ? `NiAnimationSDM::NiAnimationSDM'::`2'::siCounter
// FUNCTION PC1.2.1 0x006C34A0 XB1.2.1 ? PC1.2 0x0095E6F0 PC1.1 0x006F0AA0 PC1.0 0x006F0C20 XB1.0 ?.
NiAnimationSDM::NiAnimationSDM()
{
    static int siCounter = 0;
    if (siCounter++ == 0)
    {
        NiStaticDataManager::AddLibrary(NiAnimationSDM::Init,
            NiAnimationSDM::Shutdown);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C2DB0 XB1.2.1 0x8265C3C0 PC1.2 0x0095E000 PC1.1 0x006F03B0 PC1.0 0x006F0530 XB1.0 ?.
void NiAnimationSDM::Init()
{
    NiImplementSDMInitCheck();

    NiStream::RegisterLoader("NiAlphaController", NiAlphaController::CreateObject);
    NiStream::RegisterLoader("NiBlendAccumTransformInterpolator", NiBlendAccumTransformInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBlendBoolInterpolator", NiBlendBoolInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBlendColorInterpolator", NiBlendColorInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBlendFloatInterpolator", NiBlendFloatInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBlendPoint3Interpolator", NiBlendPoint3Interpolator::CreateObject);
    NiStream::RegisterLoader("NiBlendQuaternionInterpolator", NiBlendQuaternionInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBlendTransformInterpolator", NiBlendTransformInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBoneLODController", NiBoneLODController::CreateObject);
    NiStream::RegisterLoader("NiBoolData", NiBoolData::CreateObject);
    NiStream::RegisterLoader("NiBoolInterpolator", NiBoolInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBoolTimelineInterpolator", NiBoolTimelineInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBSplineBasisData", NiBSplineBasisData::CreateObject);
    NiStream::RegisterLoader("NiBSplineData", NiBSplineData::CreateObject);
    NiStream::RegisterLoader("NiBSplineColorInterpolator", NiBSplineColorInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBSplineCompColorInterpolator", NiBSplineCompColorInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBSplineCompFloatInterpolator", NiBSplineCompFloatInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBSplineCompPoint3Interpolator", NiBSplineCompPoint3Interpolator::CreateObject);
    NiStream::RegisterLoader("NiBSplineCompTransformInterpolator", NiBSplineCompTransformInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBSplineFloatInterpolator", NiBSplineFloatInterpolator::CreateObject);
    NiStream::RegisterLoader("NiBSplinePoint3Interpolator", NiBSplinePoint3Interpolator::CreateObject);
    NiStream::RegisterLoader("NiBSplineTransformInterpolator", NiBSplineTransformInterpolator::CreateObject);
    NiStream::RegisterLoader("NiColorData", NiColorData::CreateObject);
    NiStream::RegisterLoader("NiColorExtraDataController", NiColorExtraDataController::CreateObject);
    NiStream::RegisterLoader("NiColorInterpolator", NiColorInterpolator::CreateObject);
    NiStream::RegisterLoader("NiControllerManager", NiControllerManager::CreateObject);
    NiStream::RegisterLoader("NiControllerSequence", NiControllerSequence::CreateObject);
    NiStream::RegisterLoader("NiFlipController", NiFlipController::CreateObject);
    NiStream::RegisterLoader("NiFloatData", NiFloatData::CreateObject);
    NiStream::RegisterLoader("NiFloatExtraDataController", NiFloatExtraDataController::CreateObject);
    NiStream::RegisterLoader("NiFloatInterpolator", NiFloatInterpolator::CreateObject);
    NiStream::RegisterLoader("NiFloatsExtraDataController", NiFloatsExtraDataController::CreateObject);
    NiStream::RegisterLoader("NiFloatsExtraDataPoint3Controller", NiFloatsExtraDataPoint3Controller::CreateObject);
    NiStream::RegisterLoader("NiGeomMorpherController", NiGeomMorpherController::CreateObject);
    NiStream::RegisterLoader("NiKeyframeController", NiTransformController::CreateObject);
    NiStream::RegisterLoader("NiKeyframeData", NiTransformData::CreateObject);
    NiStream::RegisterLoader("NiKeyframeManager", NiKeyframeManager::CreateObject);
    NiStream::RegisterLoader("NiLightColorController", NiLightColorController::CreateObject);
    NiStream::RegisterLoader("NiLightDimmerController", NiLightDimmerController::CreateObject);
    NiStream::RegisterLoader("NiLookAtController", NiLookAtController::CreateObject);
    NiStream::RegisterLoader("NiLookAtInterpolator", NiLookAtInterpolator::CreateObject);
    NiStream::RegisterLoader("NiMaterialColorController", NiMaterialColorController::CreateObject);
    NiStream::RegisterLoader("NiMorphData", NiMorphData::CreateObject);
    NiStream::RegisterLoader("NiMultiTargetTransformController", NiMultiTargetTransformController::CreateObject);
    NiStream::RegisterLoader("NiPathController", NiPathController::CreateObject);
    NiStream::RegisterLoader("NiPathInterpolator", NiPathInterpolator::CreateObject);
    NiStream::RegisterLoader("NiPoint3Interpolator", NiPoint3Interpolator::CreateObject);
    NiStream::RegisterLoader("NiPosData", NiPosData::CreateObject);
    NiStream::RegisterLoader("NiQuaternionInterpolator", NiQuaternionInterpolator::CreateObject);
    NiStream::RegisterLoader("NiRollController", NiRollController::CreateObject);
    NiStream::RegisterLoader("NiRotData", NiRotData::CreateObject);
    NiStream::RegisterLoader("NiSequence", NiSequence::CreateObject);
    NiStream::RegisterLoader("NiSequenceStreamHelper", NiSequenceStreamHelper::CreateObject);
    NiStream::RegisterLoader("NiStringPalette", NiStringPalette::CreateObject);
    NiStream::RegisterLoader("NiTextKeyExtraData", NiTextKeyExtraData::CreateObject);
    NiStream::RegisterLoader("NiTextureTransformController", NiTextureTransformController::CreateObject);
    NiStream::RegisterLoader("NiTransformController", NiTransformController::CreateObject);
    NiStream::RegisterLoader("NiTransformData", NiTransformData::CreateObject);
    NiStream::RegisterLoader("NiTransformInterpolator", NiTransformInterpolator::CreateObject);
    NiStream::RegisterLoader("NiUVController", NiUVController::CreateObject);
    NiStream::RegisterLoader("NiUVData", NiUVData::CreateObject);
    NiStream::RegisterLoader("NiVisController", NiVisController::CreateObject);
    NiStream::RegisterLoader("NiVisData", NiBoolData::CreateObject);
    NiStream::RegisterPostProcessFunction(NiOldAnimationConverter::Convert);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C31F0 XB1.2.1 0x8265C958 PC1.2 0x0095E440 PC1.1 0x006F07F0 PC1.0 0x006F0970 XB1.0 ?.
void NiAnimationSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiStream::UnregisterLoader("NiAlphaController");
    NiStream::UnregisterLoader("NiBlendAccumTransformInterpolator");
    NiStream::UnregisterLoader("NiBlendBoolInterpolator");
    NiStream::UnregisterLoader("NiBlendColorInterpolator");
    NiStream::UnregisterLoader("NiBlendFloatInterpolator");
    NiStream::UnregisterLoader("NiBlendPoint3Interpolator");
    NiStream::UnregisterLoader("NiBlendQuaternionInterpolator");
    NiStream::UnregisterLoader("NiBlendTransformInterpolator");
    NiStream::UnregisterLoader("NiBoneLODController");
    NiStream::UnregisterLoader("NiBoolData");
    NiStream::UnregisterLoader("NiBoolInterpolator");
    NiStream::UnregisterLoader("NiBoolTimelineInterpolator");
    NiStream::UnregisterLoader("NiBSplineBasisData");
    NiStream::UnregisterLoader("NiBSplineData");
    NiStream::UnregisterLoader("NiBSplineColorInterpolator");
    NiStream::UnregisterLoader("NiBSplineCompColorInterpolator");
    NiStream::UnregisterLoader("NiBSplineCompFloatInterpolator");
    NiStream::UnregisterLoader("NiBSplineCompPoint3Interpolator");
    NiStream::UnregisterLoader("NiBSplineCompTransformInterpolator");
    NiStream::UnregisterLoader("NiBSplineFloatInterpolator");
    NiStream::UnregisterLoader("NiBSplinePoint3Interpolator");
    NiStream::UnregisterLoader("NiBSplineTransformInterpolator");
    NiStream::UnregisterLoader("NiColorData");
    NiStream::UnregisterLoader("NiColorExtraDataController");
    NiStream::UnregisterLoader("NiColorInterpolator");
    NiStream::UnregisterLoader("NiControllerManager");
    NiStream::UnregisterLoader("NiControllerSequence");
    NiStream::UnregisterLoader("NiFlipController");
    NiStream::UnregisterLoader("NiFloatData");
    NiStream::UnregisterLoader("NiFloatExtraDataController");
    NiStream::UnregisterLoader("NiFloatInterpolator");
    NiStream::UnregisterLoader("NiFloatsExtraDataController");
    NiStream::UnregisterLoader("NiFloatsExtraDataPoint3Controller");
    NiStream::UnregisterLoader("NiGeomMorpherController");
    NiStream::UnregisterLoader("NiKeyframeController");
    NiStream::UnregisterLoader("NiKeyframeData");
    NiStream::UnregisterLoader("NiKeyframeManager");
    NiStream::UnregisterLoader("NiLightColorController");
    NiStream::UnregisterLoader("NiLightDimmerController");
    NiStream::UnregisterLoader("NiLookAtController");
    NiStream::UnregisterLoader("NiLookAtInterpolator");
    NiStream::UnregisterLoader("NiMaterialColorController");
    NiStream::UnregisterLoader("NiMorphData");
    NiStream::UnregisterLoader("NiMultiTargetTransformController");
    NiStream::UnregisterLoader("NiPathController");
    NiStream::UnregisterLoader("NiPathInterpolator");
    NiStream::UnregisterLoader("NiPoint3Interpolator");
    NiStream::UnregisterLoader("NiPosData");
    NiStream::UnregisterLoader("NiQuaternionInterpolator");
    NiStream::UnregisterLoader("NiRollController");
    NiStream::UnregisterLoader("NiRotData");
    NiStream::UnregisterLoader("NiSequence");
    NiStream::UnregisterLoader("NiSequenceStreamHelper");
    NiStream::UnregisterLoader("NiStringPalette");
    NiStream::UnregisterLoader("NiTextKeyExtraData");
    NiStream::UnregisterLoader("NiTextureTransformController");
    NiStream::UnregisterLoader("NiTransformController");
    NiStream::UnregisterLoader("NiTransformData");
    NiStream::UnregisterLoader("NiTransformInterpolator");
    NiStream::UnregisterLoader("NiUVController");
    NiStream::UnregisterLoader("NiUVData");
    NiStream::UnregisterLoader("NiVisController");
    NiStream::UnregisterLoader("NiVisData");
    NiStream::UnregisterPostProcessFunction(NiOldAnimationConverter::Convert);

    NiTimelineDataPool::_SDMShutdown();
}
