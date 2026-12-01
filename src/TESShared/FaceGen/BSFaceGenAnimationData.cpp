// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenAnimationData.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenKeyframe.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GlobalFunc.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "BSHavok/bhkUtilFunctions.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSFaceGenAnimationData::GetTrackEyeZMinMax(float& afMinOut, float& afMaxOut)
{
    afMaxOut = fTrackEyeZ.uValue.f * 0.01745329238474369f;
    if (afMaxOut < 0.0f)
        afMaxOut = 0.0f;
    if (afMaxOut > 1.5707963267948966)
        afMaxOut = 1.57079637f;
    afMinOut = afMaxOut * -1.0f;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSFaceGenAnimationData::GetTrackEyeXYMinMax(float& afMinOut, float& afMaxOut)
{
    afMaxOut = fTrackEyeXY.uValue.f * 0.01745329238474369f;
    if (afMaxOut < 0.0f)
        afMaxOut = 0.0f;
    if (afMaxOut > 1.5707963267948966)
        afMaxOut = 1.57079637f;
    afMinOut = afMaxOut * -1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054C060 XB1.2.1 0x822A22D8 PC1.2 0x0054C120 PC1.1 0x0053FB60 PC1.0 0x005401F0 XB1.0 ?.
bool BSFaceGenAnimationData::GetMustUpdate() const { return bMustUpdate; }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054C070 XB1.2.1 0x822A22D0 PC1.2 0x0054C130 PC1.1 0x0053FB70 PC1.0 0x00540200 XB1.0 ?.
void BSFaceGenAnimationData::SetMustUpdate(bool abMustUpdate) { bMustUpdate = abMustUpdate; }
// Current (0x10 + 0x5C * n) and target (0x48 + 0x5C * n) keyframes of each morph set.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005498C0 XB1.2.1 0x8229F308 PC1.2 0x00549980 PC1.1 0x0053DE20 PC1.0 0x0053E4A0 XB1.0 ?.
void BSFaceGenAnimationData::ClearKeyframeLists(bool abClearExpression, bool abClearPhonemes, bool abClearModifiers, bool abClearCustomMorphs)
{
    ClearSpeechKeyframeLists(abClearExpression, abClearPhonemes, abClearModifiers, abClearCustomMorphs);
    ClearAnimKeyframeLists(abClearExpression, abClearPhonemes, abClearModifiers, abClearCustomMorphs);
}

// Replaces the pending keyframe at 0C with one built from 13 weights.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00549910 XB1.2.1 0x8229F758 PC1.2 0x005499D0 PC1.1 0x0053DE60 PC1.0 0x0053E4E0 XB1.0 ?.
void BSFaceGenAnimationData::SetExpressionTarget(float* apQuantities)
{
    if (bDead || !apQuantities)
    {
        ClearExpressionTarget();
        return;
    }
    {
        if (pTargetExpressionData)
            delete this->pTargetExpressionData;
        this->pTargetExpressionData = new BSFaceGenKeyframeMultiple(BS_FG_MORPH_EXPRESSION, 0xD);
        for (UInt32 iexp = 0; iexp < 0xD; iexp++)
            this->pTargetExpressionData->SetQuantity(iexp, apQuantities[iexp]);
        if ((&CurrentTargetExpressionData)->Compare(this->pTargetExpressionData))
            return;
    }
    ClearExpressionTarget();
}

// Resets the pending keyframe at 0C and sets one weight on it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005499E0 XB1.2.1 0x8229F848 PC1.2 0x00549AA0 PC1.1 0x0053DF40 PC1.0 0x0053E5C0 XB1.0 ?.
void BSFaceGenAnimationData::SetExpressionTarget(BS_FACEGEN_EXPRESSION aeExpression, float afValue)
{
    if (aeExpression >= -1 && aeExpression <= 0xD && !(afValue < 0.0f) && !(afValue > 1.0f))
    {
        if (pTargetExpressionData)
            this->pTargetExpressionData->ClearData(true);
        else
        {
            this->pTargetExpressionData = new BSFaceGenKeyframeMultiple(BS_FG_MORPH_EXPRESSION, 0xD);
            this->pTargetExpressionData->SetToZero();
        }
        if (aeExpression != -1 && afValue != 0.0f)
        {
            this->pTargetExpressionData->SetQuantity(aeExpression, afValue);
            if (!(&CurrentTargetExpressionData)->Compare(this->pTargetExpressionData))
                ClearExpressionTarget();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054AF70 XB1.2.1 0x8229F690 PC1.2 0x0054B030 PC1.1 0x0053EE80 PC1.0 0x0053F4D0 XB1.0 ?.
bool BSFaceGenAnimationData::IsSpeechKeyframeListEmpty(BS_FACEGEN_MORPH_TYPE aeType)
{
    bool result;
    switch (aeType)
    {
    case BS_FG_MORPH_PHONEME:
        result = SpeechPhonemeKeyframeList.GetSize() == 0;
        return result;
    case BS_FG_MORPH_MODIFIER:
        result = SpeechModifierKeyframeList.GetSize() == 0;
        return result;
    case BS_FG_MORPH_CUSTOM:
        result = SpeechCustomMorphKeyframeList.GetSize() == 0;
        return result;
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054AFB0 XB1.2.1 0x8229F6E0 PC1.2 0x0054B070 PC1.1 0x0053EEC0 PC1.0 0x0053F510 XB1.0 ?.
bool BSFaceGenAnimationData::IsAnimKeyframeListEmpty(BS_FACEGEN_MORPH_TYPE aeType)
{
    bool result;
    switch (aeType)
    {
    case BS_FG_MORPH_EXPRESSION:
        result = AnimExpressionKeyframeList.GetSize() == 0;
        return result;
    case BS_FG_MORPH_PHONEME:
        result = AnimPhonemeKeyframeList.GetSize() == 0;
        return result;
    case BS_FG_MORPH_MODIFIER:
        result = AnimModifierKeyframeList.GetSize() == 0;
        return result;
    case BS_FG_MORPH_CUSTOM:
        result = AnimCustomMorphKeyframeList.GetSize() == 0;
        return result;
    }
    return true;
}

// Deletes the keyframes of a list, unlinking each head in place (RemoveHead).
#define FACEGEN_CLEAR_LIST(list) { for (BSFaceGenKeyframe* pValue = (list).GetSize() ? (list).GetHead() : 0; pValue; pValue = (list).GetSize() ? (list).GetHead() : 0) { delete pValue; (list).RemoveHead(); } }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054A6A0 XB1.2.1 0x8229EBD0 PC1.2 0x0054A760 PC1.1 0x0053D580 PC1.0 0x0053DC00 XB1.0 ?.
void BSFaceGenAnimationData::AddPhonemeKeyframe(float* apQuantities, float afTime)
{
    BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_PHONEME, 0x10);
    if (bDead || !apQuantities || afTime < 0.0f)
        return;
    for (UInt32 i = 0; i < 0x10; i++)
    {
        if (apQuantities[i] < 0.0f || apQuantities[i] > 1.0f)
            return;
    }
    morph.SetTime(afTime);
    for (UInt32 i = 0; i < 0x10; ++i)
    {
        float fValue = apQuantities[i];
        if (i < morph.GetNumQuantities() && morph.pQuantities[i] != fValue)
            morph.pQuantities[i] = fValue;
    }
    morph.AddToList(&SpeechPhonemeKeyframeList);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054A8A0 XB1.2.1 0x8229ED98 PC1.2 0x0054A960 PC1.1 0x0053D850 PC1.0 0x0053DED0 XB1.0 ?.
void BSFaceGenAnimationData::AddModifiersKeyframe(float* apQuantities, float afTime)
{
    BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_MODIFIER, 0x11);
    if (bDead || !apQuantities || afTime < 0.0f)
        return;
    morph.SetTime(afTime);
    for (UInt32 i = 0; i < 0x11; ++i)
    {
        float fValue = apQuantities[i];
        if (i < morph.GetNumQuantities() && morph.pQuantities[i] != fValue)
            morph.pQuantities[i] = fValue;
    }
    morph.AddToList(&SpeechModifierKeyframeList);
}

// Queues an empty keyframe of a morph set on the lists at 24 onwards.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00549750 XB1.2.1 0x8229F1C8 PC1.2 0x00549810 PC1.1 0x0053DCD0 PC1.0 0x0053E350 XB1.0 ?.
void BSFaceGenAnimationData::AddAnimEmptyKeyframe(BS_FACEGEN_MORPH_TYPE aeType, float afTime, bool abForceZero)
{
    if (bDead)
        return;
    switch (aeType)
    {
    case BS_FG_MORPH_EXPRESSION:
    {
        BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_EXPRESSION, 0xD);
        morph.SetTime(afTime);
        morph.AddToList(&AnimExpressionKeyframeList);
        break;
    }
    case BS_FG_MORPH_MODIFIER:
    {
        BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_MODIFIER, 0x11);
        morph.SetTime(afTime);
        morph.AddToList(&AnimModifierKeyframeList);
        break;
    }
    case BS_FG_MORPH_PHONEME:
    {
        BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_PHONEME, 0x10);
        morph.SetTime(afTime);
        morph.AddToList(&AnimPhonemeKeyframeList);
        break;
    }
    case BS_FG_MORPH_CUSTOM:
    {
        BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_CUSTOM, 1);
        morph.SetTime(afTime);
        morph.AddToList(&AnimCustomMorphKeyframeList);
        break;
    }
    }
}

// Deletes the queued keyframes of the selected morph sets.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054ACA0 XB1.2.1 0x8229F368 PC1.2 0x0054AD60 PC1.1 0x0053EBF0 PC1.0 0x0053F240 XB1.0 ?.
void BSFaceGenAnimationData::ClearSpeechKeyframeLists(bool abClearExpression, bool abClearPhonemes, bool abClearModifiers, bool abClearCustomMorphs)
{
    if (abClearExpression)
        ClearExpressionTarget();
    if (abClearModifiers)
        FACEGEN_CLEAR_LIST(SpeechModifierKeyframeList)
    if (abClearPhonemes)
        FACEGEN_CLEAR_LIST(SpeechPhonemeKeyframeList)
    if (abClearCustomMorphs)
        FACEGEN_CLEAR_LIST(SpeechCustomMorphKeyframeList)
}

// Deletes the queued keyframes of the selected morph sets.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054ADE0 XB1.2.1 0x8229F4D8 PC1.2 0x0054AEA0 PC1.1 0x0053ED10 PC1.0 0x0053F360 XB1.0 ?.
void BSFaceGenAnimationData::ClearAnimKeyframeLists(bool abClearExpression, bool abClearPhonemes, bool abClearModifiers, bool abClearCustomMorphs)
{
    if (abClearExpression)
        FACEGEN_CLEAR_LIST(AnimExpressionKeyframeList)
    if (abClearModifiers)
        FACEGEN_CLEAR_LIST(AnimModifierKeyframeList)
    if (abClearPhonemes)
        FACEGEN_CLEAR_LIST(AnimPhonemeKeyframeList)
    if (abClearCustomMorphs)
        FACEGEN_CLEAR_LIST(AnimCustomMorphKeyframeList)
}

// Sets the tracking target, restarting the track blend when it leaves the zero offset.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054C5D0 XB1.2.1 0x822A0A30 PC1.2 0x0054C690 PC1.1 0x0053EF20 PC1.0 0x0053F570 XB1.0 ?.
void BSFaceGenAnimationData::SetHeadTrackVector(NiPoint3 aPoint, bool abInstant)
{
    NiPoint3* pCurrent = &HeadTrackVector;
    if (pCurrent->x == NiPoint3::ZERO.x && pCurrent->y == NiPoint3::ZERO.y && pCurrent->z == NiPoint3::ZERO.z && aPoint != NiPoint3::ZERO)
    {
        TrackingState = ETrackingState_JustAcquired;
        fJustAcquiredTimer = 0.0f;
    }
    if (aPoint == NiPoint3::ZERO)
        TrackingState = ETrackingState_None;
    *pCurrent = aPoint;
    bShouldHeadTrack = 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054BE80 XB1.2.1 0x822A0B38 PC1.2 0x0054BF40 PC1.1 0x0053FB90 PC1.0 0x00540220 XB1.0 ?.
void BSFaceGenAnimationData::ClearHeadTracking(bool abInstant)
{
    HeadTrackVector = NiPoint3::ZERO;
    bFullTrackUpdate = abInstant;
}

// FUNCTION PC1.2.1 0x0054CDB0 XB1.2.1 0x8229DE90 PC1.2 0x0054CE70 PC1.1 0x00540680 PC1.0 0x00540D10 XB1.0 ?.

// INIT PC1.2.1 0x009F8530 XB1.2.1 0x82A03C18 PC1.2 0x009F8250 PC1.1 0x009C44C0 PC1.0 0x009B6000 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39AB0 XB1.2.1 0x82AF2AF8 PC1.2 0x00B39AB0 PC1.1 0x00AF8FA0 PC1.0 0x00AE0020 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSFaceGenAnimationData, NiExtraData);

// INIT PC1.2.1 0x009F8550 XB1.2.1 ? PC1.2 0x009F8270 PC1.1 0x009C44E0 PC1.0 0x009B6020 XB1.0 ?.
// DEST PC1.2.1 0x00A23180 XB1.2.1 ? PC1.2 0x00A22EA0 PC1.1 0x009F87A0 PC1.0 0x009E7120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39AB8 XB1.2.1 ? PC1.2 0x00B39AB8 PC1.1 0x00AF8EE0 PC1.0 0x00ADFF60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fExpressionChangePerSec("fExpressionChangePerSec", 2.0f);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00549590 XB1.2.1 0x8229EAC0 PC1.2 0x00549650 PC1.1 0x0053D4D0 PC1.0 0x0053DB50 XB1.0 ?.
void BSFaceGenAnimationData::SetDead(bool abDead, bool abInstant)
{
    if (abDead)
    {
        if (!bDead)
        {
            ResetCurrentMorphs(abInstant ? 0.0f : 1.0f, 1, 1, 1, 1, 1);
            this->bDead = abDead;
            bChangedLastUpdate = 1;
        }
    }
    else if (this->bDead)
    {
        this->bDead = 0;
        ResetCurrentMorphs(abInstant ? 0.0f : 1.0f, 1, 1, 1, 1, 0);
        bShouldHeadTrack = 1;
        this->bChangedLastUpdate = 1;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054ABC0 XB1.2.1 0x8229F008 PC1.2 0x0054AC80 PC1.1 0x0053DB10 PC1.0 0x0053E190 XB1.0 ?.
void BSFaceGenAnimationData::AddCustomMorphKeyframe(float* apQuantities, float afTime)
{
    BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_CUSTOM, 1);
    if (bDead || !apQuantities || afTime < 0.0f)
        return;
    morph.SetTime(afTime);
    float fWeight = *apQuantities;
    if (morph.GetNumQuantities() > 0 && morph.pQuantities[0] != fWeight)
        morph.pQuantities[0] = fWeight;
    morph.AddToList(&SpeechCustomMorphKeyframeList);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00549640 XB1.2.1 0x8229F0D8 PC1.2 0x00549700 PC1.1 0x0053DBD0 PC1.0 0x0053E250 XB1.0 ?.
void BSFaceGenAnimationData::AddSpeechEmptyKeyframe(BS_FACEGEN_MORPH_TYPE aeType, float afTime, bool abForceZero)
{
    if (bDead)
        return;
    switch (aeType)
    {
    case BS_FG_MORPH_PHONEME:
    {
        BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_PHONEME, 0x10);
        morph.SetTime(afTime);
        morph.AddToList(&SpeechPhonemeKeyframeList);
        break;
    }
    case BS_FG_MORPH_MODIFIER:
    {
        BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_MODIFIER, 0x11);
        morph.SetTime(afTime);
        morph.AddToList(&SpeechModifierKeyframeList);
        break;
    }
    case BS_FG_MORPH_CUSTOM:
    {
        BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_CUSTOM, 1);
        morph.SetTime(afTime);
        morph.AddToList(&SpeechCustomMorphKeyframeList);
        break;
    }
    }
}

float RandomFloat(float min, float max);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054A120 XB1.2.1 0x822A1368 PC1.2 0x0054A1E0 PC1.1 0x0053E990 PC1.0 0x0053F010 XB1.0 ?.
void BSFaceGenAnimationData::ModifyEyeHeadingAndPitchBasedOnExpression(BS_FACEGEN_EXPRESSION aexp, float& afHeading,
    float& afPitch, float afTime)
{
    afTime = fExpressionEyeOffsetTimer - afTime;
    fExpressionEyeOffsetTimer = afTime;
    if (afTime <= 0.0f)
    {
        switch (aexp)
        {
        case BS_FG_EXPRESSION_NONE:
        case BS_FG_EXPRESSION_ANGER:
        case BS_FG_EXPRESSION_DISP_ANGER_1:
        case BS_FG_EXPRESSION_DISP_ANGER_2:
        case BS_FG_EXPRESSION_DISP_ANGER_3:
        case BS_FG_EXPRESSION_DISP_ANGER_4:
            if (RandomBool(0.3f))
            {
                fExpressionEyeOffsetTimer = RandomFloat(2.0f, 3.0f);
                fExpressionEyeOffsetHeading = 0.0f;
                fExpressionEyeOffsetPitch = 0.0f;
            }
            else
            {
                fExpressionEyeOffsetTimer = RandomFloat(0.5f, 1.5f);
                fExpressionEyeOffsetPitch = RandomFloat(-0.05f, 0.15f);
                fExpressionEyeOffsetHeading = RandomFloat(-0.1f, 0.1f);
            }
            break;
        case BS_FG_EXPRESSION_HAPPY:
        case BS_FG_EXPRESSION_SURPRISE:
        case BS_FG_EXPRESSION_DISP_HAPPY_1:
        case BS_FG_EXPRESSION_DISP_HAPPY_2:
        case BS_FG_EXPRESSION_DISP_HAPPY_3:
        case BS_FG_EXPRESSION_DISP_HAPPY_4:
            if (RandomBool(0.3f))
            {
                fExpressionEyeOffsetTimer = RandomFloat(3.0f, 4.0f);
                fExpressionEyeOffsetHeading = 0.0f;
                fExpressionEyeOffsetPitch = 0.0f;
            }
            else
            {
                fExpressionEyeOffsetTimer = RandomFloat(0.5f, 1.5f);
                fExpressionEyeOffsetPitch = RandomFloat(-0.05f, 0.15f);
                fExpressionEyeOffsetHeading = RandomFloat(-0.2f, 0.2f);
            }
            break;
        case BS_FG_EXPRESSION_SAD:
            fExpressionEyeOffsetTimer = RandomFloat(2.0f, 3.0f);
            if (RandomBool(0.3f))
            {
                fExpressionEyeOffsetHeading = 0.0f;
                fExpressionEyeOffsetPitch = 0.0f;
            }
            else
            {
                fExpressionEyeOffsetPitch = RandomFloat(-0.15f, -0.05f);
                fExpressionEyeOffsetHeading = RandomFloat(-0.4f, 0.4f);
            }
            break;
        case BS_FG_EXPRESSION_FEAR:
            fExpressionEyeOffsetTimer = RandomFloat(0.5f, 1.5f);
            fExpressionEyeOffsetPitch = 0.0f;
            if (RandomBool(0.5f))
                fExpressionEyeOffsetHeading = 0.0f;
            else
                fExpressionEyeOffsetHeading = RandomFloat(-0.5f, 0.5f);
            break;
        }
    }
    afHeading += fExpressionEyeOffsetHeading;
    afPitch += fExpressionEyeOffsetPitch;
}

// Game settings defined in this file.
// INIT PC1.2.1 0x009F8580 XB1.2.1 ? PC1.2 0x009F82A0 PC1.1 0x009C4500 PC1.0 0x009B6040 XB1.0 ?.
// DEST PC1.2.1 0x00A23190 XB1.2.1 ? PC1.2 0x00A22EB0 PC1.1 0x009F87B0 PC1.0 0x009E7130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39AC0 XB1.2.1 ? PC1.2 0x00B39AC0 PC1.1 0x00AF8EFC PC1.0 0x00ADFF7C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fExpressionStrengthAdd("fExpressionStrengthAdd", 1.0f);
// INIT PC1.2.1 0x009F85B0 XB1.2.1 ? PC1.2 0x009F82D0 PC1.1 0x009C4520 PC1.0 0x009B6060 XB1.0 ?.
// DEST PC1.2.1 0x00A231A0 XB1.2.1 ? PC1.2 0x00A22EC0 PC1.1 0x009F87C0 PC1.0 0x009E7140 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39AC8 XB1.2.1 ? PC1.2 0x00B39AC8 PC1.1 0x00AF8EF4 PC1.0 0x00ADFF74 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fSpeechDelay("fSpeechDelay", 0.0083f);
// INIT PC1.2.1 0x009F85E0 XB1.2.1 ? PC1.2 0x009F8300 PC1.1 0x009C4540 PC1.0 0x009B6080 XB1.0 ?.
// DEST PC1.2.1 0x00A231B0 XB1.2.1 ? PC1.2 0x00A22ED0 PC1.1 0x009F87D0 PC1.0 0x009E7150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39AD0 XB1.2.1 ? PC1.2 0x00B39AD0 PC1.1 0x00AF8F1C PC1.0 0x00ADFF9C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fBlinkDownTime("fBlinkDownTime", 0.2f);
// INIT PC1.2.1 0x009F8610 XB1.2.1 ? PC1.2 0x009F8330 PC1.1 0x009C4560 PC1.0 0x009B60A0 XB1.0 ?.
// DEST PC1.2.1 0x00A231C0 XB1.2.1 ? PC1.2 0x00A22EE0 PC1.1 0x009F87E0 PC1.0 0x009E7160 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39AD8 XB1.2.1 ? PC1.2 0x00B39AD8 PC1.1 0x00AF8F78 PC1.0 0x00ADFFF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fBlinkUpTime("fBlinkUpTime", 0.17f);
// INIT PC1.2.1 0x009F8640 XB1.2.1 ? PC1.2 0x009F8360 PC1.1 0x009C4580 PC1.0 0x009B60C0 XB1.0 ?.
// DEST PC1.2.1 0x00A231D0 XB1.2.1 ? PC1.2 0x00A22EF0 PC1.1 0x009F87F0 PC1.0 0x009E7170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39AE0 XB1.2.1 ? PC1.2 0x00B39AE0 PC1.1 0x00AF8F34 PC1.0 0x00ADFFB4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fBlinkDelayMin("fBlinkDelayMin", 1.5f);
// INIT PC1.2.1 0x009F8670 XB1.2.1 ? PC1.2 0x009F8390 PC1.1 0x009C45A0 PC1.0 0x009B60E0 XB1.0 ?.
// DEST PC1.2.1 0x00A231E0 XB1.2.1 ? PC1.2 0x00A22F00 PC1.1 0x009F8800 PC1.0 0x009E7180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39AE8 XB1.2.1 ? PC1.2 0x00B39AE8 PC1.1 0x00AF8F98 PC1.0 0x00AE0018 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fBlinkDelayMax("fBlinkDelayMax", 4.0f);
// INIT PC1.2.1 0x009F86A0 XB1.2.1 ? PC1.2 0x009F83C0 PC1.1 0x009C45C0 PC1.0 0x009B6100 XB1.0 ?.
// DEST PC1.2.1 0x00A231F0 XB1.2.1 ? PC1.2 0x00A22F10 PC1.1 0x009F8810 PC1.0 0x009E7190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39AF0 XB1.2.1 0x82A74534 PC1.2 0x00B39AF0 PC1.1 0x00AF8F48 PC1.0 0x00ADFFC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackSpeed("fTrackSpeed", 4.0f);
// INIT PC1.2.1 0x009F86D0 XB1.2.1 ? PC1.2 0x009F83F0 PC1.1 0x009C45E0 PC1.0 0x009B6120 XB1.0 ?.
// DEST PC1.2.1 0x00A23200 XB1.2.1 ? PC1.2 0x00A22F20 PC1.1 0x009F8820 PC1.0 0x009E71A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39AF8 XB1.2.1 ? PC1.2 0x00B39AF8 PC1.1 0x00AF8F68 PC1.0 0x00ADFFE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackXY("fTrackXY", 6e+01f);
// INIT PC1.2.1 0x009F8700 XB1.2.1 ? PC1.2 0x009F8420 PC1.1 0x009C4600 PC1.0 0x009B6140 XB1.0 ?.
// DEST PC1.2.1 0x00A23210 XB1.2.1 ? PC1.2 0x00A22F30 PC1.1 0x009F8830 PC1.0 0x009E71B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39B00 XB1.2.1 ? PC1.2 0x00B39B00 PC1.1 0x00AF8F28 PC1.0 0x00ADFFA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackMinZ("fTrackMinZ", -6e+01f);
// INIT PC1.2.1 0x009F8730 XB1.2.1 ? PC1.2 0x009F8450 PC1.1 0x009C4620 PC1.0 0x009B6160 XB1.0 ?.
// DEST PC1.2.1 0x00A23220 XB1.2.1 ? PC1.2 0x00A22F40 PC1.1 0x009F8840 PC1.0 0x009E71C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39B08 XB1.2.1 ? PC1.2 0x00B39B08 PC1.1 0x00AF8FB8 PC1.0 0x00AE0038 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackMaxZ("fTrackMaxZ", 6e+01f);
// INIT PC1.2.1 0x009F8760 XB1.2.1 ? PC1.2 0x009F8480 PC1.1 0x009C4640 PC1.0 0x009B6180 XB1.0 ?.
// DEST PC1.2.1 0x00A23230 XB1.2.1 ? PC1.2 0x00A22F50 PC1.1 0x009F8850 PC1.0 0x009E71D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39B10 XB1.2.1 ? PC1.2 0x00B39B10 PC1.1 0x00AF8F14 PC1.0 0x00ADFF94 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackEyeXY("fTrackEyeXY", 28.0f);
// INIT PC1.2.1 0x009F8790 XB1.2.1 ? PC1.2 0x009F84B0 PC1.1 0x009C4660 PC1.0 0x009B61A0 XB1.0 ?.
// DEST PC1.2.1 0x00A23240 XB1.2.1 ? PC1.2 0x00A22F60 PC1.1 0x009F8860 PC1.0 0x009E71E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39B18 XB1.2.1 ? PC1.2 0x00B39B18 PC1.1 0x00AF8F8C PC1.0 0x00AE000C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackEyeZ("fTrackEyeZ", 2e+01f);
// INIT PC1.2.1 0x009F87C0 XB1.2.1 ? PC1.2 0x009F84E0 PC1.1 0x009C4680 PC1.0 0x009B61C0 XB1.0 ?.
// DEST PC1.2.1 0x00A23250 XB1.2.1 ? PC1.2 0x00A22F70 PC1.1 0x009F8870 PC1.0 0x009E71F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39B20 XB1.2.1 ? PC1.2 0x00B39B20 PC1.1 0x00AF8F70 PC1.0 0x00ADFFF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackDeadZoneXY("fTrackDeadZoneXY", 2e+01f);
// INIT PC1.2.1 0x009F87F0 XB1.2.1 ? PC1.2 0x009F8510 PC1.1 0x009C46A0 PC1.0 0x009B61E0 XB1.0 ?.
// DEST PC1.2.1 0x00A23260 XB1.2.1 ? PC1.2 0x00A22F80 PC1.1 0x009F8880 PC1.0 0x009E7200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39B28 XB1.2.1 ? PC1.2 0x00B39B28 PC1.1 0x00AF8FAC PC1.0 0x00AE002C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackDeadZoneZ("fTrackDeadZoneZ", 1e+01f);
// INIT PC1.2.1 0x009F8820 XB1.2.1 ? PC1.2 0x009F8540 PC1.1 0x009C46C0 PC1.0 0x009B6200 XB1.0 ?.
// DEST PC1.2.1 0x00A23270 XB1.2.1 ? PC1.2 0x00A22F90 PC1.1 0x009F8890 PC1.0 0x009E7210 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39B30 XB1.2.1 ? PC1.2 0x00B39B30 PC1.1 0x00AF8F40 PC1.0 0x00ADFFC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackFudgeXY("fTrackFudgeXY", 0.0f);
// INIT PC1.2.1 0x009F8850 XB1.2.1 ? PC1.2 0x009F8570 PC1.1 0x009C46E0 PC1.0 0x009B6220 XB1.0 ?.
// DEST PC1.2.1 0x00A23280 XB1.2.1 ? PC1.2 0x00A22FA0 PC1.1 0x009F88A0 PC1.0 0x009E7220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39B38 XB1.2.1 ? PC1.2 0x00B39B38 PC1.1 0x00AF8FC8 PC1.0 0x00AE0048 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackFudgeZ("fTrackFudgeZ", 0.0f);
// INIT PC1.2.1 0x009F8880 XB1.2.1 ? PC1.2 0x009F85A0 PC1.1 0x009C4700 PC1.0 0x009B6240 XB1.0 ?.
// DEST PC1.2.1 0x00A23290 XB1.2.1 ? PC1.2 0x00A22FB0 PC1.1 0x009F88B0 PC1.0 0x009E7230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39B40 XB1.2.1 ? PC1.2 0x00B39B40 PC1.1 0x00AF8F60 PC1.0 0x00ADFFE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSFaceGenAnimationData::fTrackJustAquiredDuration("fTrackJustAquiredDuration", 2.0f);

// Walks up from a node to the "Bip01 NonAccum" ancestor.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054B560 XB1.2.1 ? PC1.2 0x0054B620 PC1.1 0x0053E950 PC1.0 0x0053EFD0 XB1.0 ?.
NiNode* BSFaceGenAnimationData::FindBip01Node(NiNode* apHeadNode)
{
    NiNode* pNode = apHeadNode;
    while (pNode && _stricmp(pNode->GetName(), "Bip01 NonAccum"))
        pNode = pNode->GetParent();
    return pNode;
}

// Keyframe type names: Phoneme, Expression, Modifier, Custom.

// Expression names.
// Custom keyframe names.
// Modifier names.
// Phoneme names.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054A080 XB1.2.1 0x8229FE20 PC1.2 0x0054A140 PC1.1 0x0053E530 PC1.0 0x0053EBB0 XB1.0 ?.
void BSFaceGenAnimationData::ClearExpressionTarget()
{
    if (pTargetExpressionData)
        delete this->pTargetExpressionData;
    this->pTargetExpressionData = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054A0B0 XB1.2.1 ? PC1.2 0x0054A170 PC1.1 0x0053E8E0 PC1.0 0x0053EF60 XB1.0 ?.
BS_FACEGEN_EXPRESSION BSFaceGenAnimationData::GetCurrentExpression()
{
    float fBest = 0.0f;
    SInt32 iResult = -1;
    for (SInt32 i = -1; i < 13; ++i)
    {
        float fWeight = GetExpressionValue((BS_FACEGEN_EXPRESSION)i);
        if (fWeight > 0.0f && fWeight <= 1.0f && fWeight > fBest)
        {
            fBest = fWeight;
            iResult = i;
        }
    }
    return (BS_FACEGEN_EXPRESSION)iResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054B8C0 XB1.2.1 0x822A1618 PC1.2 0x0054B980 PC1.1 0x0053F460 PC1.0 0x0053FAB0 XB1.0 ?.
void BSFaceGenAnimationData::SetEyePosition(float afHeading, float afPitch)
{
    float fminEyeHeading, fmaxEyeHeading;
    GetTrackEyeXYMinMax(fminEyeHeading, fmaxEyeHeading);
    float fminEyePitch, fmaxEyePitch;
    GetTrackEyeZMinMax(fminEyePitch, fmaxEyePitch);
    afHeading = Clamp(afHeading, fminEyeHeading, fmaxEyeHeading);
    afPitch = Clamp(afPitch, fminEyePitch, fmaxEyePitch);
    BSFaceGenKeyframeMultiple* pKeyframe = (&CurrentModifierData);
    if (afHeading >= 0.0f)
    {
        pKeyframe->SetQuantity(10, afHeading / fmaxEyeHeading);
        pKeyframe->SetQuantity(9, 0.0f);
    }
    else
    {
        pKeyframe->SetQuantity(10, 0.0f);
        pKeyframe->SetQuantity(9, afHeading / fminEyeHeading);
    }
    if (afPitch >= 0.0f)
    {
        pKeyframe->SetQuantity(11, afPitch / fmaxEyePitch);
        pKeyframe->SetQuantity(8, 0.0f);
    }
    else
    {
        pKeyframe->SetQuantity(11, 0.0f);
        pKeyframe->SetQuantity(8, afPitch / fminEyePitch);
    }
}

// Eye tracking state stored inside the custom morph region. Names unknown.

// Resets the selected morph sets once the blend time is zero.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00549100 XB1.2.1 0x8229E408 PC1.2 0x005491C0 PC1.1 0x0053D0E0 PC1.0 0x0053D760 XB1.0 ?.
void BSFaceGenAnimationData::ResetCurrentMorphs(float afTime, bool abResetExpression, bool abResetPhoneme, bool abResetModifier, bool abResetCustomMorph, bool abForDeath)
{
    ResetSpeechCurrentMorphs(afTime, abResetExpression, abResetPhoneme, abResetModifier, abResetCustomMorph, abForDeath);
    ResetAnimCurrentMorphs(afTime, abResetExpression, abResetPhoneme, abResetModifier, abResetCustomMorph);
    if (afTime != 0.0f)
        return;
    if (abResetExpression)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentExpressionData;
        pSet->SetTime(0.0f);
        pSet->ClearData(true);
    }
    if (abResetModifier)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentModifierData;
        pSet->SetTime(0.0f);
        pSet->ClearData(true);
        if (abForDeath)
        {
            pSet->SetQuantity(0, 1.0f);
            pSet->SetQuantity(1, 1.0f);
        }
    }
    if (abResetPhoneme)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentPhonemeData;
        pSet->SetTime(0.0f);
        pSet->ClearData(true);
    }
    if (abResetCustomMorph)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentCustomMorphData;
        pSet->SetTime(0.0f);
        pSet->ClearData(true);
    }
}

// Clears the selected morph sets, over afTime when it is positive.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00549420 XB1.2.1 0x8229E8A0 PC1.2 0x005494E0 PC1.1 0x0053D390 PC1.0 0x0053DA10 XB1.0 ?.
void BSFaceGenAnimationData::ResetAnimCurrentMorphs(float afTime, bool abResetExpression, bool abResetPhoneme, bool abResetModifier, bool abResetCustomMorph)
{
    ClearAnimKeyframeLists(abResetExpression, abResetPhoneme, abResetModifier, abResetCustomMorph);
    if (abResetExpression)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentAnimExpressionData;
        pSet->SetTime(0.0f);
        if (afTime > 0.0f)
            AddAnimEmptyKeyframe(BS_FG_MORPH_EXPRESSION, afTime, 1);
        else
            pSet->ClearData(true);
    }
    if (abResetModifier)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentAnimModifierData;
        pSet->SetTime(0.0f);
        if (afTime > 0.0f)
            AddAnimEmptyKeyframe(BS_FG_MORPH_MODIFIER, afTime, 1);
        else
            pSet->ClearData(true);
    }
    if (abResetPhoneme)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentAnimPhonemeData;
        pSet->SetTime(0.0f);
        if (afTime > 0.0f)
            AddAnimEmptyKeyframe(BS_FG_MORPH_PHONEME, afTime, 1);
        else
            pSet->ClearData(true);
    }
    if (abResetCustomMorph)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentAnimCustomMorphData;
        pSet->SetTime(0.0f);
        if (afTime > 0.0f)
            AddAnimEmptyKeyframe(BS_FG_MORPH_CUSTOM, afTime, 1);
        else
            pSet->ClearData(true);
    }
}

// Steps the head heading and pitch towards the tracking target, limited in range.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054B3E0 XB1.2.1 ? PC1.2 0x0054B4A0 PC1.1 0x0053F000 PC1.0 0x0053F650 XB1.0 ?.
bool BSFaceGenAnimationData::GetCurrentTorsoRotation(float afTime, NiNode* apParent, float& afReturnHeading, float& afReturnPitch)
{
    if (bDead)
    {
        afReturnHeading = 0.0f;
        afReturnPitch = 0.0f;
        return true;
    }
    float fdeltaHeading = fDesiredTorsoHeading - fCurrentTorsoHeading;
    float fdeltaPitch = fDesiredTorsoPitch - fCurrentTorsoPitch;
    float fmaxAbsDeltaThisTime = fCurrentTorsoTrackingSpeed * afTime * 0.5f;
    fdeltaHeading = Clamp(fdeltaHeading, -fmaxAbsDeltaThisTime, fmaxAbsDeltaThisTime);
    fdeltaPitch = Clamp(fdeltaPitch, -fmaxAbsDeltaThisTime, fmaxAbsDeltaThisTime);
    fCurrentTorsoHeading = fCurrentTorsoHeading + fdeltaHeading;
    fCurrentTorsoPitch = fdeltaPitch + fCurrentTorsoPitch;
    float& fH = fCurrentTorsoHeading;
    if (fH > 0.7853981852531433f)
        fH = 0.7853981852531433f;
    else if (fH < -0.7853981852531433f)
        fH = -0.7853981852531433f;
    float& fP = fCurrentTorsoPitch;
    if (fP > 0.39269909262657166f)
        fP = 0.39269909262657166f;
    else if (fP < -0.39269909262657166f)
        fP = -0.39269909262657166f;
    afReturnHeading = fCurrentTorsoHeading;
    afReturnPitch = fCurrentTorsoPitch;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054C6B0 XB1.2.1 0x822A1220 PC1.2 0x0054C770 PC1.1 0x00540060 PC1.0 0x005406F0 XB1.0 ?.
bool BSFaceGenAnimationData::UpdateEyeTracking(float afTime, NiNode* apHeadNode)
{
    if (bDead)
        return false;
    SInt32 iExpression = GetCurrentExpression();
    float fexpModDesiredHeading = fDesiredEyeHeading;
    float fexpModDesiredPitch = fDesiredEyePitch;
    if (iExpression < 13)
        ModifyEyeHeadingAndPitchBasedOnExpression((BS_FACEGEN_EXPRESSION)iExpression, fexpModDesiredHeading, fexpModDesiredPitch, afTime);
    float feyeHeadingDelta = fexpModDesiredHeading - fCurrentEyeHeading;
    float feyePitchDelta = fexpModDesiredPitch - fCurrentEyePitch;
    float fmaxAbsEyeDeltaThisTime = BSFaceGenAnimationData::fTrackSpeed.uValue.f * afTime;
    feyeHeadingDelta = Clamp(feyeHeadingDelta, -fmaxAbsEyeDeltaThisTime, fmaxAbsEyeDeltaThisTime);
    feyePitchDelta = Clamp(feyePitchDelta, -fmaxAbsEyeDeltaThisTime, fmaxAbsEyeDeltaThisTime);
    fCurrentEyeHeading = feyeHeadingDelta + fCurrentEyeHeading;
    fCurrentEyePitch = fCurrentEyePitch + feyePitchDelta;
    SetEyePosition(fCurrentEyeHeading - fCurrentHeadHeading, fCurrentEyePitch - fCurrentHeadPitch);
    return true;
}

// Defined in BSFaceGenUtils.cpp.

// Sets the selected morph sets to their rest state, blending over afTime when it is positive.

// Builds the current, target and queued keyframe sets of each morph type and clears the tracking state.
// FUNCTION PC1.2.1 0x0054CAF0 XB1.2.1 0x8229DC68 PC1.2 0x0054CBB0 PC1.1 0x005403E0 PC1.0 0x00540A70 XB1.0 ?.
BSFaceGenAnimationData::BSFaceGenAnimationData()
    : CurrentTargetExpressionData(BS_FG_MORPH_EXPRESSION, 0xD), CurrentAnimExpressionData(BS_FG_MORPH_EXPRESSION, 0xD), CurrentExpressionData(BS_FG_MORPH_EXPRESSION, 0xD),
      CurrentSpeechModifierData(BS_FG_MORPH_MODIFIER, 0x11), CurrentAnimModifierData(BS_FG_MORPH_MODIFIER, 0x11), CurrentModifierData(BS_FG_MORPH_MODIFIER, 0x11),
      CurrentSpeechPhonemeData(BS_FG_MORPH_PHONEME, 0x10), CurrentAnimPhonemeData(BS_FG_MORPH_PHONEME, 0x10), CurrentPhonemeData(BS_FG_MORPH_PHONEME, 0x10),
      CurrentSpeechCustomMorphData(BS_FG_MORPH_CUSTOM, 1), CurrentAnimCustomMorphData(BS_FG_MORPH_CUSTOM, 1), CurrentCustomMorphData(BS_FG_MORPH_CUSTOM, 1)
{
    pTargetExpressionData = NULL;
    HeadTrackVector = NiPoint3::ZERO;
    bChangedLastUpdate = 0;
    bFullTrackUpdate = 0;
    bMustUpdate = 0;
    bDead = 0;
    bDisregardDisposition = 0;
    fVampirismEffectAmount = 0.0f;
    TrackingState = BSFaceGenAnimationData::ETrackingState_None;
    fJustAcquiredTimer = 0.0f;
    fExpressionEyeOffsetTimer = 0.0f;
    fCurrentEyeHeading = 0.0f;
    fCurrentEyePitch = 0.0f;
    pBip01Node = 0;
    bAllowRotateTorso = 1;
    fCurrentHeadHeading = 0.0f;
    fCurrentHeadPitch = 0.0f;
    fCurrentTorsoHeading = 0.0f;
    fCurrentTorsoPitch = 0.0f;
    fDesiredEyeHeading = 0.0f;
    fDesiredEyePitch = 0.0f;
    fCurrentHeadTrackingSpeedH = 0.0f;
    fCurrentHeadTrackingSpeedP = 0.0f;
    fCurrentTorsoTrackingSpeed = 0.0f;
    fDesiredTorsoHeading = 0.0f;
    fDesiredTorsoPitch = 0.0f;
    fDesiredHeadHeading = 0.0f;
    fDesiredHeadPitch = 0.0f;
    bShouldHeadTrack = 1;
    bDoNotUpdateNextTime = 0;
    HeadTrackVector = NiPoint3::ZERO;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054A540 XB1.2.1 0x8229E290 PC1.2 0x0054A600 PC1.1 0x0053CF80 PC1.0 0x0053D600 XB1.0 ?.
bool BSFaceGenAnimationData::GetModifierValuesAsRotation(NiMatrix3& aMatrix) const
{
    const BSFaceGenKeyframeMultiple* pKeyframe = (&CurrentModifierData);
    float fpitch = pKeyframe->GetQuantity(16);
    float fyaw = pKeyframe->GetQuantity(15);
    float froll = pKeyframe->GetQuantity(14);
    // An unset weight (FLT_MAX) means no rotation about that axis.
    if (fpitch == FLT_MAX)
        fpitch = 0.0f;
    fpitch = (fpitch > -1.5707963267948966) ? ((fpitch < 1.5707963267948966) ? fpitch : 1.5707963267948966) : -1.5707963267948966;
    if (fyaw == FLT_MAX)
        fyaw = 0.0f;
    fyaw = (fyaw > -1.5707963267948966) ? ((fyaw < 1.5707963267948966) ? fyaw : 1.5707963267948966) : -1.5707963267948966;
    if (froll == FLT_MAX)
        froll = 0.0f;
    froll = (froll > -1.5707963267948966) ? ((froll < 1.5707963267948966) ? froll : 1.5707963267948966) : -1.5707963267948966;
    aMatrix.FromEulerAnglesXYZ(fpitch, fyaw, froll);
    return aMatrix != NiMatrix3::IDENTITY;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00549240 XB1.2.1 0x8229E5E0 PC1.2 0x00549300 PC1.1 0x0053D1F0 PC1.0 0x0053D870 XB1.0 ?.
void BSFaceGenAnimationData::ResetSpeechCurrentMorphs(float afTime, bool abResetExpression, bool abResetPhoneme, bool abResetModifier, bool abResetCustomMorph, bool abForDeath)
{
    float pmods[0x11];
    ClearKeyframeLists(abResetExpression, abResetPhoneme, abResetModifier, abResetCustomMorph);
    if (abResetExpression)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentTargetExpressionData;
        pSet->SetTime(0.0f);
        if (afTime > 0.0f)
            SetExpressionTarget(BS_FG_EXPRESSION_NONE, 1.0f);
        else
            pSet->ClearData(true);
    }
    if (abResetModifier)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentSpeechModifierData;
        pSet->SetTime(0.0f);
        if (afTime > 0.0f)
        {
            if (abForDeath)
            {
                BSFaceGenManager::ResetQuantityArray(pmods, 0x11, true);
                pmods[0] = 1.0f;
                pmods[1] = 1.0f;
                AddModifiersKeyframe(pmods, afTime);
            }
            else
                AddSpeechEmptyKeyframe(BS_FG_MORPH_MODIFIER, afTime, 1);
        }
        else
        {
            pSet->ClearData(true);
            if (abForDeath)
            {
                SetModifierValue(BS_FG_MODIFIER_BLINK_LEFT, 1.0f);
                SetModifierValue(BS_FG_MODIFIER_BLINK_RIGHT, 1.0f);
            }
        }
    }
    if (abResetPhoneme)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentSpeechPhonemeData;
        pSet->SetTime(0.0f);
        if (afTime > 0.0f)
            AddSpeechEmptyKeyframe(BS_FG_MORPH_PHONEME, afTime, 1);
        else
            pSet->ClearData(true);
    }
    if (abResetCustomMorph)
    {
        BSFaceGenKeyframeMultiple* pSet = &CurrentSpeechCustomMorphData;
        pSet->SetTime(0.0f);
        if (afTime > 0.0f)
            AddSpeechEmptyKeyframe(BS_FG_MORPH_CUSTOM, afTime, 1);
        else
            pSet->ClearData(true);
    }
}

// FUNCTION PC1.2.1 0x0054BCE0 XB1.2.1 0x8229DF50 PC1.2 0x0054BDA0 PC1.1 0x0053F7E0 PC1.0 0x0053FE70 XB1.0 ?.
BSFaceGenAnimationData::~BSFaceGenAnimationData()
{
    // Called through a pointer: the game makes these virtual calls through the vtable.
    BSFaceGenAnimationData* pThis = this;
    pThis->ClearSpeechKeyframeLists(true, true, true, true);
    pThis->ClearAnimKeyframeLists(true, true, true, true);
}

// Advances a morph set's current keyframe by a time step, merging in every
// queued keyframe whose time has elapsed and partially merging the next one.
// Returns whether any weights changed.
// Name src: FNV PDB. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054BA90 XB1.2.1 0x822A1C30 PC1.2 0x0054BB50 PC1.1 0x0053F600 PC1.0 0x0053FC50 XB1.0 ?.
bool BSFaceGenAnimationData::UpdateKeyframeList(float afTime, FaceGenKeyframePtrList* apList, BSFaceGenKeyframe* apDest, bool abClearDestValueIfNoUpdate)
{
    bool bchanged = false;
    if (!apDest || !apList)
        return false;
    if (apList->GetSize())
    {
        if (apList->GetHead())
        {
            if (apList->GetHead()->GetType() != apDest->GetType())
                return false;
        }
    }
    if (apList->GetSize() <= 0)
    {
        apDest->SetTime(0.0f);
        return false;
    }

    apDest->SetTime(apDest->GetTime() + afTime);
    BSFaceGenKeyframe* pfirst = apList->GetHead();
    while (pfirst && apDest->GetTime() >= pfirst->GetTime())
    {
        bchanged |= apDest->MergeMorphDataFrom(pfirst, 1.0f, true, abClearDestValueIfNoUpdate);
        apDest->SetTime(apDest->GetTime() - pfirst->GetTime());
        apList->RemoveHead();
        delete pfirst;
        pfirst = apList->GetSize() > 0 ? apList->GetHead() : 0;
    }
    if (pfirst)
        bchanged |= apDest->MergeMorphDataFrom(pfirst, apDest->GetTime() / pfirst->GetTime(), true, abClearDestValueIfNoUpdate);
    else
        apDest->SetTime(0.0f);
    return bchanged;
}

// Runs a face animation text key: "Clear <type> [value]" clears the morphs of a type, "<morph> <weight> <start>
// <peak> [end]" queues keyframes ramping a single morph up (and back down by the end time).

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054CDD0 XB1.2.1 0x8229FE70 PC1.2 0x0054CE90 PC1.1 0x005406A0 PC1.0 0x00540D30 XB1.0 ?.
void BSFaceGenAnimationData::AddAnimationDataFromNote(const char* apNote)
{
    BSFaceGenKeyframeMultiple morph(BS_FG_MORPH_NONE, 0);
    if (!apNote)
        return;
    char pnote[MAX_PATH];
    strcpy(pnote, apNote);
    char* pcurrent = pnote;
    while (*pcurrent == ' ')
        pcurrent++;
    char* pnext = strchr(pcurrent, ' ');
    if (!pnext)
        return;
    *pnext = 0;
    BS_FACEGEN_MORPH_TYPE ewhich;
    float fduration;
    if (!_stricmp(pcurrent, "Clear"))
    {
        pcurrent = pnext + 1;
        while (*pcurrent == ' ')
            pcurrent++;
        pnext = strchr(pcurrent, ' ');
        if (!pnext)
            return;
        *pnext = 0;
        ewhich = BSFaceGenManager::GetFaceGenMorphTypeFromText(pcurrent);
        pcurrent = pnext + 1;
        while (*pcurrent == ' ')
            pcurrent++;
        if (strchr(pcurrent, ' '))
        {
            fduration = (float)atof(pcurrent);
            if (fduration < 0.0f)
                fduration = 0.0f;
        }
        else
            fduration = 0.5f;
        switch (ewhich)
        {
        case BS_FG_MORPH_EXPRESSION:
            ResetAnimCurrentMorphs(fduration, true, false, false, false);
            break;
        case BS_FG_MORPH_MODIFIER:
            ResetAnimCurrentMorphs(fduration, false, true, false, false);
            break;
        case BS_FG_MORPH_PHONEME:
            ResetAnimCurrentMorphs(fduration, false, false, true, false);
            break;
        case BS_FG_MORPH_CUSTOM:
            ResetAnimCurrentMorphs(fduration, false, false, false, true);
            break;
        }
        return;
    }
    SInt32 ianim = BSFaceGenManager::GetFaceGenAnimationFromText(pcurrent, ewhich);
    if (ianim < 0)
        return;
    NiTPointerList<BSFaceGenKeyframe*>* pTarget;
    BSFaceGenKeyframeMultiple* pKeyframe;
    UInt32 icount;
    switch (ewhich)
    {
    case BS_FG_MORPH_EXPRESSION:
        pTarget = &AnimExpressionKeyframeList;
        pKeyframe = &CurrentAnimExpressionData;
        icount = 0xD;
        break;
    case BS_FG_MORPH_MODIFIER:
        pTarget = &AnimModifierKeyframeList;
        pKeyframe = &CurrentAnimModifierData;
        icount = 0x11;
        break;
    case BS_FG_MORPH_PHONEME:
        pTarget = &AnimPhonemeKeyframeList;
        pKeyframe = &CurrentAnimPhonemeData;
        icount = 0x10;
        break;
    case BS_FG_MORPH_CUSTOM:
        pTarget = &AnimCustomMorphKeyframeList;
        pKeyframe = &CurrentAnimCustomMorphData;
        icount = 1;
        break;
    default:
        return;
    }
    if (!pTarget || !pKeyframe)
        return;
    pcurrent = pnext + 1;
    while (*pcurrent == ' ')
        pcurrent++;
    pnext = strchr(pcurrent, ' ');
    if (!pnext)
        return;
    *pnext = 0;
    float fmax = (float)atof(pcurrent);
    if (fmax < 0.0f)
        return;
    if (fmax > 1.0f)
        fmax = 1.0f;
    pcurrent = pnext + 1;
    while (*pcurrent == ' ')
        pcurrent++;
    pnext = strchr(pcurrent, ' ');
    if (!pnext)
        return;
    *pnext = 0;
    float fattack = (float)atof(pcurrent);
    if (fattack < 0.0f)
        return;
    pcurrent = pnext + 1;
    pnext = strchr(pcurrent, ' ');
    if (!pnext)
        return;
    *pnext = 0;
    fduration = (float)atof(pcurrent);
    if (fduration < 0.0f)
        return;
    pcurrent = pnext + 1;
    while (*pcurrent == ' ')
        pcurrent++;
    pnext = strchr(pcurrent, ' ');
    if (pnext)
        *pnext = 0;
    float fdecay = (float)atof(pcurrent);
    if (fdecay < 0.0f)
        return;
    NiTPointerList<BSFaceGenKeyframe*>* plistNew = new NiTPointerList<BSFaceGenKeyframe*>;
    morph.SetType((BS_FACEGEN_MORPH_TYPE)ewhich);
    morph.ResetQuantityArray(icount, false);
    morph.SetTime(fattack);
    morph.SetQuantity(ianim, fmax);
    morph.AddToList(plistNew);
    morph.ResetQuantityArray(icount, false);
    morph.SetTime(fduration);
    morph.SetQuantity(ianim, fmax);
    morph.AddToList(plistNew);
    if (fdecay > 0.0f)
    {
        morph.ResetQuantityArray(icount, false);
        morph.SetTime(fdecay);
        morph.SetQuantity(ianim, 0.0f);
        morph.AddToList(plistNew);
    }
    MergeKeyframeLists(pKeyframe, plistNew, pTarget);
    while (plistNew->GetHeadPos())
    {
        BSFaceGenKeyframe* pdelete = plistNew->GetHead();
        if (pdelete)
            delete pdelete;
        plistNew->RemoveHead();
    }
    delete plistNew;
}

// Sets the pending keyframe at 0C from a value clamped to 0..100. With the flag the value fades weight 0 out
// below 50 and weight 2 in above 50; without it the value walks weights 8, 7, 6 and 5 below 50 and 9 to 12
// above 50, blending neighbours in steps of 12.5.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00549B00 XB1.2.1 0x8229F988 PC1.2 0x00549BC0 PC1.1 0x0053E040 PC1.0 0x0053E6C0 XB1.0 ?.
void BSFaceGenAnimationData::SetExpressionTargetFromDisposition(float afDisposition, bool abTalking)
{
    if (bDisregardDisposition)
        return;
    float fDisposition = afDisposition;
    if (fDisposition < 0.0f)
        fDisposition = 0.0f;
    if (fDisposition > 100.0f)
        fDisposition = 100.0f;
    if (pTargetExpressionData)
        this->pTargetExpressionData->ClearData(true);
    else
    {
        this->pTargetExpressionData = new BSFaceGenKeyframeMultiple(BS_FG_MORPH_EXPRESSION, 0xD);
        this->pTargetExpressionData->SetToZero();
    }
    if (bDead)
        return;
    if (abTalking)
    {
        if (fDisposition < 50.0f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            this->pTargetExpressionData->SetQuantity(0, (fDisposition * -0.02f) + 1.0f);
#else
            this->pTargetExpressionData->SetQuantity(0, (fDisposition * -1.0f) / 50.0f + 1.0f);
#endif
        else if (fDisposition > 50.0f)
            this->pTargetExpressionData->SetQuantity(2, (fDisposition - 50.0f) / 50.0f);
    }
    else if (fDisposition == 0.0f)
        this->pTargetExpressionData->SetQuantity(8, 1.0f);
    else if (fDisposition < 12.5f)
    {
        this->pTargetExpressionData->SetQuantity(8, (fDisposition * -0.08f) + 1.0f);
        this->pTargetExpressionData->SetQuantity(7, fDisposition * 0.08f);
    }
    else if (fDisposition == 12.5f)
        this->pTargetExpressionData->SetQuantity(7, 1.0f);
    else if (fDisposition < 25.0f)
    {
        this->pTargetExpressionData->SetQuantity(7, ((fDisposition - 12.5f) * -0.08f) + 1.0f);
        this->pTargetExpressionData->SetQuantity(6, (fDisposition - 12.5f) * 0.08f);
    }
    else if (fDisposition == 25.0f)
        this->pTargetExpressionData->SetQuantity(6, 1.0f);
    else if (fDisposition < 37.5f)
    {
        this->pTargetExpressionData->SetQuantity(6, ((fDisposition - 25.0f) * -0.08f) + 1.0f);
        this->pTargetExpressionData->SetQuantity(5, (fDisposition - 25.0f) * 0.08f);
    }
    else if (fDisposition == 37.5f)
        this->pTargetExpressionData->SetQuantity(5, 1.0f);
    else if (fDisposition < 50.0f)
        this->pTargetExpressionData->SetQuantity(5, ((fDisposition - 37.5f) * -0.08f) + 1.0f);
    else if (fDisposition == 50.0f)
        this->pTargetExpressionData->ClearData(true);
    else if (fDisposition < 62.5f)
        this->pTargetExpressionData->SetQuantity(9, (fDisposition - 50.0f) * 0.08f);
    else if (fDisposition == 62.5f)
        this->pTargetExpressionData->SetQuantity(9, 1.0f);
    else if (fDisposition < 75.0f)
    {
        this->pTargetExpressionData->SetQuantity(9, ((fDisposition - 62.5f) * -0.08f) + 1.0f);
        this->pTargetExpressionData->SetQuantity(10, (fDisposition - 62.5f) * 0.08f);
    }
    else if (fDisposition == 75.0f)
        this->pTargetExpressionData->SetQuantity(10, 1.0f);
    else if (fDisposition < 87.5f)
    {
        this->pTargetExpressionData->SetQuantity(10, ((fDisposition - 75.5f) * -0.08f) + 1.0f);
        this->pTargetExpressionData->SetQuantity(11, (fDisposition - 75.5f) * 0.08f);
    }
    else if (fDisposition == 87.5f)
        this->pTargetExpressionData->SetQuantity(11, 1.0f);
    else if (fDisposition < 100.0f)
    {
        this->pTargetExpressionData->SetQuantity(11, ((fDisposition - 87.5f) * -0.08f) + 1.0f);
        this->pTargetExpressionData->SetQuantity(12, (fDisposition - 87.5f) * 0.08f);
    }
    else if (fDisposition == 100.0f)
        this->pTargetExpressionData->SetQuantity(12, 1.0f);
    if (!(&CurrentTargetExpressionData)->Compare(this->pTargetExpressionData))
        ClearExpressionTarget();
}

// Advances the four morph sets by a time step and rebuilds their blended keyframes, queues the next blink when
// no modifier keyframes are pending, and refreshes the vampirism morph. Returns whether anything changed.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054C090 XB1.2.1 0x822A0418 PC1.2 0x0054C150 PC1.1 0x0053FBC0 PC1.0 0x00540250 XB1.0 ?.
bool BSFaceGenAnimationData::Update(float afTime)
{
    if (afTime <= 0.0f)
        return false;
    bChangedLastUpdate = 0;
    bool bchangedSpeech = CurrentTargetExpressionData.UpdateToTarget(afTime, (BSFaceGenKeyframe*)pTargetExpressionData);
    bool bchangedAnim = BSFaceGenAnimationData::UpdateKeyframeList(afTime, (FaceGenKeyframePtrList*)&AnimExpressionKeyframeList, &CurrentAnimExpressionData, true);
    if (!bchangedAnim && !bchangedSpeech)
        ClearExpressionTarget();
    if (bchangedSpeech)
    {
        CurrentExpressionData.CopyFrom(&this->CurrentTargetExpressionData);
        if (bchangedAnim)
            CurrentExpressionData.MergeMorphDataFrom(&CurrentAnimExpressionData, 1.0f, false, false);
    }
    else if (bchangedAnim)
        CurrentExpressionData.CopyFrom(&CurrentAnimExpressionData);
    bool bchangedExp = bchangedSpeech || bchangedAnim;
    bchangedSpeech = BSFaceGenAnimationData::UpdateKeyframeList(afTime, (FaceGenKeyframePtrList*)&SpeechModifierKeyframeList, &CurrentSpeechModifierData, false);
    bchangedAnim = BSFaceGenAnimationData::UpdateKeyframeList(afTime, (FaceGenKeyframePtrList*)&AnimModifierKeyframeList, &CurrentAnimModifierData, true);
    if (bchangedSpeech)
    {
        CurrentModifierData.CopyFrom(&this->CurrentSpeechModifierData);
        if (bchangedAnim)
            CurrentModifierData.MergeMorphDataFrom(&CurrentAnimModifierData, 1.0f, false, false);
    }
    else if (bchangedAnim)
        CurrentModifierData.CopyFrom(&CurrentAnimModifierData);
    bool bchangedMod = bchangedSpeech || bchangedAnim;
    bchangedSpeech = BSFaceGenAnimationData::UpdateKeyframeList(afTime, (FaceGenKeyframePtrList*)&SpeechPhonemeKeyframeList, &CurrentSpeechPhonemeData, false);
    bchangedAnim = BSFaceGenAnimationData::UpdateKeyframeList(afTime, (FaceGenKeyframePtrList*)&AnimPhonemeKeyframeList, &CurrentAnimPhonemeData, true);
    if (bchangedSpeech)
    {
        CurrentPhonemeData.CopyFrom(&this->CurrentSpeechPhonemeData);
        if (bchangedAnim)
            CurrentPhonemeData.MergeMorphDataFrom(&CurrentAnimPhonemeData, 1.0f, false, false);
    }
    else if (bchangedAnim)
        CurrentPhonemeData.CopyFrom(&CurrentAnimPhonemeData);
    bool bchangedPhon = bchangedSpeech || bchangedAnim;
    bchangedSpeech = BSFaceGenAnimationData::UpdateKeyframeList(afTime, (FaceGenKeyframePtrList*)&SpeechCustomMorphKeyframeList, &CurrentSpeechCustomMorphData, false);
    bchangedAnim = BSFaceGenAnimationData::UpdateKeyframeList(afTime, (FaceGenKeyframePtrList*)&AnimCustomMorphKeyframeList, &CurrentAnimCustomMorphData, true);
    if (bchangedSpeech)
    {
        CurrentCustomMorphData.CopyFrom(&this->CurrentSpeechCustomMorphData);
        if (bchangedAnim)
            CurrentCustomMorphData.MergeMorphDataFrom(&CurrentAnimCustomMorphData, 1.0f, false, false);
    }
    else if (bchangedAnim)
        CurrentCustomMorphData.CopyFrom(&CurrentAnimCustomMorphData);
    bool bchangedCust = bchangedSpeech || bchangedAnim;
    this->bChangedLastUpdate = bchangedExp || bchangedMod || bchangedPhon || bchangedCust;
    if (!bDead && !SpeechModifierKeyframeList.GetSize() && BSFaceGenAnimationData::fBlinkDownTime.uValue.f > 0.0f && BSFaceGenAnimationData::fBlinkUpTime.uValue.f > 0.0f
        && *BSFaceGenAnimationData::fBlinkDelayMin.GetFloatPtr() > 0.0f
        && *BSFaceGenAnimationData::fBlinkDelayMax.GetFloatPtr() >= *BSFaceGenAnimationData::fBlinkDelayMin.GetFloatPtr())
    {
        float fblinkdelay = (double)*BSFaceGenAnimationData::fBlinkDelayMax.GetFloatPtr() - *BSFaceGenAnimationData::fBlinkDelayMin.GetFloatPtr();
        float pmods[0x11];
        BSFaceGenManager::ResetQuantityArray(pmods, 0x11, false);
        pmods[0] = 0.0f;
        pmods[1] = 0.0f;
        AddModifiersKeyframe(pmods, *BSFaceGenAnimationData::fBlinkDelayMin.GetFloatPtr() + Random() * fblinkdelay / 32767.0f);
        BSFaceGenManager::ResetQuantityArray(pmods, 0x11, false);
        pmods[0] = 1.0f;
        pmods[1] = 1.0f;
        AddModifiersKeyframe(pmods, *BSFaceGenAnimationData::fBlinkDownTime.GetFloatPtr());
        BSFaceGenManager::ResetQuantityArray(pmods, 0x11, false);
        pmods[0] = 0.0f;
        pmods[1] = 0.0f;
        AddModifiersKeyframe(pmods, *BSFaceGenAnimationData::fBlinkUpTime.GetFloatPtr());
    }
    if (CurrentCustomMorphData.GetQuantity(0) != fVampirismEffectAmount / 100.0f
        || this->CurrentSpeechCustomMorphData.GetQuantity(0) != fVampirismEffectAmount / 100.0f)
    {
        ClearKeyframeLists(false, false, false, true);
        float pmods[1];
        BSFaceGenManager::ResetQuantityArray(pmods, 1, false);
        pmods[0] = fVampirismEffectAmount / 100.0f;
        AddCustomMorphKeyframe(pmods, 0.0f);
        this->bChangedLastUpdate = 1;
    }
    return this->bChangedLastUpdate;
}

// Copies the keyframes of a source keyframe list, as multiple keyframes, to the tail of a list.
// Returns a new copy of the animation data: the keyframe sets, the keyframe lists, the tracking target and the
// tracking flags.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054D2C0 XB1.2.1 0x822A1770 PC1.2 0x0054D380 PC1.1 0x00540B70 PC1.0 0x00541200 XB1.0 ?.
BSFaceGenAnimationData* BSFaceGenAnimationData::CreateCopyBS()
{
    BSFaceGenAnimationData* pretval = new BSFaceGenAnimationData();
    pretval->CurrentTargetExpressionData = this->CurrentTargetExpressionData;
    pretval->CurrentAnimExpressionData = CurrentAnimExpressionData;
    pretval->CurrentExpressionData = CurrentExpressionData;
    pretval->CurrentSpeechModifierData = this->CurrentSpeechModifierData;
    pretval->CurrentAnimModifierData = CurrentAnimModifierData;
    pretval->CurrentModifierData = CurrentModifierData;
    pretval->CurrentSpeechPhonemeData = this->CurrentSpeechPhonemeData;
    pretval->CurrentAnimPhonemeData = CurrentAnimPhonemeData;
    pretval->CurrentPhonemeData = CurrentPhonemeData;
    pretval->CurrentSpeechCustomMorphData = this->CurrentSpeechCustomMorphData;
    pretval->CurrentAnimCustomMorphData = CurrentAnimCustomMorphData;
    pretval->CurrentCustomMorphData = CurrentCustomMorphData;
    pretval->HeadTrackVector = HeadTrackVector;
    pretval->bChangedLastUpdate = this->bChangedLastUpdate;
    pretval->bFullTrackUpdate = this->bFullTrackUpdate;
    pretval->bMustUpdate = this->bMustUpdate;
    if (pTargetExpressionData)
        pretval->pTargetExpressionData = new BSFaceGenKeyframeMultiple(*this->pTargetExpressionData);
    else
        pretval->pTargetExpressionData = 0;
    for (NiTListItem<BSFaceGenKeyframe*>* iter = AnimExpressionKeyframeList.m_pkHead; iter; iter = iter->m_pkNext)
    {
        BSFaceGenKeyframe* ptemp = iter->m_element;
        BSFaceGenKeyframeMultiple* pcurrent = ptemp->IsMultiple() ? (BSFaceGenKeyframeMultiple*)ptemp : 0;
        BSFaceGenKeyframeMultiple*pcopy = pcurrent ? new BSFaceGenKeyframeMultiple(*pcurrent) : 0;
        pretval->AnimExpressionKeyframeList.AddTail(pcopy);
    }
    for (NiTListItem<BSFaceGenKeyframe*>* iter = SpeechModifierKeyframeList.m_pkHead; iter; iter = iter->m_pkNext)
    {
        BSFaceGenKeyframe* ptemp = iter->m_element;
        BSFaceGenKeyframeMultiple* pcurrent = ptemp->IsMultiple() ? (BSFaceGenKeyframeMultiple*)ptemp : 0;
        BSFaceGenKeyframe* pcopy = pcurrent ? new BSFaceGenKeyframeMultiple(*pcurrent) : 0;
        pretval->SpeechModifierKeyframeList.AddTail(pcopy);
    }
    for (NiTListItem<BSFaceGenKeyframe*>* iter = AnimModifierKeyframeList.m_pkHead; iter; iter = iter->m_pkNext)
    {
        BSFaceGenKeyframe* ptemp = iter->m_element;
        BSFaceGenKeyframeMultiple* pcurrent = ptemp->IsMultiple() ? (BSFaceGenKeyframeMultiple*)ptemp : 0;
        BSFaceGenKeyframe* pcopy = pcurrent ? new BSFaceGenKeyframeMultiple(*pcurrent) : 0;
        pretval->AnimModifierKeyframeList.AddTail(pcopy);
    }
    for (NiTListItem<BSFaceGenKeyframe*>* iter = SpeechPhonemeKeyframeList.m_pkHead; iter; iter = iter->m_pkNext)
    {
        BSFaceGenKeyframe* ptemp = iter->m_element;
        BSFaceGenKeyframeMultiple* pcurrent = ptemp->IsMultiple() ? (BSFaceGenKeyframeMultiple*)ptemp : 0;
        BSFaceGenKeyframe* pcopy = pcurrent ? new BSFaceGenKeyframeMultiple(*pcurrent) : 0;
        pretval->SpeechPhonemeKeyframeList.AddTail(pcopy);
    }
    for (NiTListItem<BSFaceGenKeyframe*>* iter = AnimPhonemeKeyframeList.m_pkHead; iter; iter = iter->m_pkNext)
    {
        BSFaceGenKeyframe* ptemp = iter->m_element;
        BSFaceGenKeyframeMultiple* pcurrent = ptemp->IsMultiple() ? (BSFaceGenKeyframeMultiple*)ptemp : 0;
        BSFaceGenKeyframe* pcopy = pcurrent ? new BSFaceGenKeyframeMultiple(*pcurrent) : 0;
        pretval->AnimPhonemeKeyframeList.AddTail(pcopy);
    }
    for (NiTListItem<BSFaceGenKeyframe*>* iter = SpeechCustomMorphKeyframeList.m_pkHead; iter; iter = iter->m_pkNext)
    {
        BSFaceGenKeyframe* ptemp = iter->m_element;
        BSFaceGenKeyframeMultiple* pcurrent = ptemp->IsMultiple() ? (BSFaceGenKeyframeMultiple*)ptemp : 0;
        BSFaceGenKeyframe* pcopy = pcurrent ? new BSFaceGenKeyframeMultiple(*pcurrent) : 0;
        pretval->SpeechCustomMorphKeyframeList.AddTail(pcopy);
    }
    for (NiTListItem<BSFaceGenKeyframe*>* iter = AnimCustomMorphKeyframeList.m_pkHead; iter; iter = iter->m_pkNext)
    {
        BSFaceGenKeyframe* ptemp = iter->m_element;
        BSFaceGenKeyframeMultiple* pcurrent = ptemp->IsMultiple() ? (BSFaceGenKeyframeMultiple*)ptemp : 0;
        BSFaceGenKeyframe* pcopy = pcurrent ? new BSFaceGenKeyframeMultiple(*pcurrent) : 0;
        pretval->AnimCustomMorphKeyframeList.AddTail(pcopy);
    }
    return pretval;
}

// Declarations of code that stayed in its original file.

class NiAVObject;
class TESObjectREFR;

// Builds a box of the given extents in a colour.

// Sets the byte at +0x198.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054A0A0 XB1.2.1 ? PC1.2 0x0054A160 PC1.1 0x0053E550 PC1.0 0x0053EBD0 XB1.0 ?.
void BSFaceGenAnimationData::SetHeadTrackRotateTorso(bool abRotateTorso)
{
    bAllowRotateTorso = abRotateTorso;
}

// Head tracking update: the target yaw and pitch from the look vector (relative to the head's frame) or from the
// bone chain's rotation, the per-axis speeds that reach both targets together and the eased turn speed.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054B010 XB1.2.1 0x822A0B68 PC1.2 0x0054B0D0 PC1.1 0x0053E560 PC1.0 0x0053EBE0 XB1.0 ?.
bool BSFaceGenAnimationData::UpdateTracking(float afTime, NiNode* apHeadNode, NiNode* apBip01NonAccumNode)
{
    if (bDead)
        return 0;
    float fdesiredLocalHeading = 0.0f;
    float fdesiredLocalPitch = 0.0f;
    if (bShouldHeadTrack && (&HeadTrackVector)->Length() > 0.0f)
    {
        NiPoint3* pLook = &HeadTrackVector;
        NiMatrix3 refBipToNeck1;
        refBipToNeck1.FromEulerAnglesXYZ(0.0f, 0.0f, -1.4287885f);
        NiPoint3 headTrackVectorLocal = (apBip01NonAccumNode->GetWorldTransform().m_Rotate.Inverse() * refBipToNeck1) * *pLook;
        fdesiredLocalHeading = atan2(headTrackVectorLocal.x, headTrackVectorLocal.y);
        fdesiredLocalPitch = atan2(headTrackVectorLocal.z, sqrt(headTrackVectorLocal.x * headTrackVectorLocal.x + headTrackVectorLocal.y * headTrackVectorLocal.y));
    }
    else
    {
        NiMatrix3 refHeadToPelvis;
        refHeadToPelvis.FromEulerAnglesXYZ(1.5524637f, 0.1352797f, 1.5694213f);
        NiAVObject* pBone0 = apHeadNode;
        NiAVObject* pnodeNeck1 = pBone0->GetParent();
        NiAVObject* pnodeNeck = pnodeNeck1->GetParent();
        NiAVObject* pnodeSpine2 = pnodeNeck->GetParent();
        NiAVObject* pnodeSpine1 = pnodeSpine2->GetParent();
        NiAVObject* pnodeSpine = pnodeSpine1->GetParent();
        NiAVObject* pnodePelvis = pnodeSpine->GetParent();
        NiMatrix3 headToPelvis = pnodePelvis->GetLocalTransform().m_Rotate * pnodeSpine->GetLocalTransform().m_Rotate * pnodeSpine1->GetLocalTransform().m_Rotate * pnodeSpine2->GetLocalTransform().m_Rotate * pnodeNeck1->GetLocalTransform().m_Rotate
            * pnodeNeck->GetLocalTransform().m_Rotate * pBone0->GetLocalTransform().m_Rotate;
        float dummy;
        NiMatrix3 mat = headToPelvis * refHeadToPelvis.Inverse();
        mat.ToEulerAnglesZXY(fdesiredLocalHeading, dummy, fdesiredLocalPitch);
    }
    fDesiredEyeHeading = fdesiredLocalHeading;
    fDesiredEyePitch = fdesiredLocalPitch;
    float fYawDelta = fabs(fCurrentHeadHeading - fdesiredLocalHeading);
    float fPitchDelta = fabs(fCurrentHeadPitch - fdesiredLocalPitch);
    if (fYawDelta > fPitchDelta)
    {
        fCurrentHeadTrackingSpeedH = BSFaceGenAnimationData::fTrackSpeed.uValue.f;
        float fTime = fYawDelta / fCurrentHeadTrackingSpeedH;
        fCurrentHeadTrackingSpeedP = fPitchDelta / fTime;
    }
    else
    {
        fCurrentHeadTrackingSpeedP = BSFaceGenAnimationData::fTrackSpeed.uValue.f;
        float fTime = fPitchDelta / fCurrentHeadTrackingSpeedP;
        fCurrentHeadTrackingSpeedH = fYawDelta / fTime;
    }
    float fMin;
    float fmaxHeading;
    BSFaceGenAnimationData::GetTrackXYMinMax(fMin, fmaxHeading);
    float fRemain = fmaxHeading - fabs(fCurrentHeadHeading);
    fCurrentTorsoTrackingSpeed = (float)(((1.0f - fRemain / fmaxHeading) * 0.699999988079071f
        + 0.30000001192092896f) * BSFaceGenAnimationData::fTrackSpeed.uValue.f);
    if (bAllowRotateTorso && fabs(fdesiredLocalHeading) > 0.7853981852531433f)
        fDesiredTorsoHeading = (float)(0.75f * fdesiredLocalHeading);
    else
        fDesiredTorsoHeading = 0.0f;
    fDesiredTorsoPitch = 0.0f;
    fDesiredHeadHeading = fdesiredLocalHeading;
    fDesiredHeadPitch = fdesiredLocalPitch;
    if (bFullTrackUpdate)
    {
        bFullTrackUpdate = 0;
        fCurrentHeadHeading = fdesiredLocalHeading;
        fCurrentHeadPitch = fdesiredLocalPitch;
        fCurrentTorsoHeading = fDesiredTorsoHeading;
        fCurrentTorsoPitch = 0.0f;
        fCurrentEyeHeading = fdesiredLocalHeading;
        fCurrentEyePitch = fdesiredLocalPitch;
    }
    return 1;
}

// Turns the tracked head yaw and pitch toward their targets at the tracking rates, within the tracking limits around
// the base angles, and returns the head rotation relative to the node's non-accum ancestor.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054B5A0 XB1.2.1 0x822A0F50 PC1.2 0x0054B660 PC1.1 0x0053F160 PC1.0 0x0053F7B0 XB1.0 ?.
NiMatrix3 BSFaceGenAnimationData::GetHeadTrackRotation(float afTime, NiNode* apHeadNode)
{
    if (bDead)
    {
        return NiMatrix3::IDENTITY;
    }
    float* pfYaw = &fCurrentHeadHeading;
    float* pfPitch = &fCurrentHeadPitch;
    float fdeltaHeading = fDesiredHeadHeading - *pfYaw;
    float fdeltaPitch = fDesiredHeadPitch - *pfPitch;
    if (fdeltaHeading > 3.1415927410125732f)
        fdeltaHeading = (float)(fdeltaHeading - 6.2831854820251465f);
    if (fdeltaHeading < -3.1415927410125732f)
        fdeltaHeading = (float)(fdeltaHeading + 6.2831854820251465f);
    if (fdeltaPitch > 3.1415927410125732f)
        fdeltaPitch = (float)(fdeltaPitch - 6.2831854820251465f);
    if (fdeltaPitch < -3.1415927410125732f)
        fdeltaPitch = (float)(fdeltaPitch + 6.2831854820251465f);
    float fmaxAbsDeltaHeadingThisTime = fCurrentHeadTrackingSpeedH * afTime;
    float fmaxAbsDeltaPitchThisTime = afTime * fCurrentHeadTrackingSpeedP;
    float fMinYaw = -fmaxAbsDeltaHeadingThisTime;
    float fYaw = Clamp(fdeltaHeading, fMinYaw, fmaxAbsDeltaHeadingThisTime);
    float fminPitch = -fmaxAbsDeltaPitchThisTime;
    float fPitch = Clamp(fdeltaPitch, fminPitch, fmaxAbsDeltaPitchThisTime);
    fdeltaHeading = fYaw;
    fdeltaPitch = fPitch;
    *pfYaw += fdeltaHeading;
    *pfPitch += fdeltaPitch;
    float fminHeading, fmaxHeading, fPitchMin, fmaxPitch;
    BSFaceGenAnimationData::GetTrackXYMinMax(fminHeading, fmaxHeading);
    BSFaceGenAnimationData::GetTrackZMinMax(fPitchMin, fmaxPitch);
    float fYawLow = (float)(fminHeading * 0.75f + fCurrentTorsoHeading);
    float fYawHigh = (float)(fmaxHeading * 0.75f + fCurrentTorsoHeading);
    Limit(*pfYaw, fYawLow, fYawHigh);
    float fPitchLow = (float)(fPitchMin * 0.5f + fCurrentTorsoPitch);
    float fPitchHigh = (float)(fmaxPitch * 0.5f + fCurrentTorsoPitch);
    Limit(*pfPitch, fPitchLow, fPitchHigh);
    NiMatrix3 refHeadToPelvis;
    refHeadToPelvis.FromEulerAnglesXYZ(1.5524636507034302f, 0.13527970016002655f, 1.5694212913513184f);
    NiMatrix3 desiredRotInPelvisSpace;
    desiredRotInPelvisSpace.FromEulerAnglesZXY(*pfYaw, 0.0f, *pfPitch);
    NiMatrix3 desiredHeadToPelvis = desiredRotInPelvisSpace * refHeadToPelvis;
    NiNode* pnodeSpine = BSFaceGenAnimationData::FindBip01Node(apHeadNode);
    NiMatrix3 headToPelvis = pnodeSpine->GetWorldRotate().Inverse() * apHeadNode->GetWorldRotate();
    NiMatrix3 headToNeck1 = headToPelvis.Inverse() * desiredHeadToPelvis;
    return headToNeck1;
}

__declspec(noreturn) void ThrowVectorLengthError();
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakBootWeightMult;
extern SettingT<GameSettingCollection> fSneakBootWeightBase;
extern SettingT<GameSettingCollection> fSneakTargetInCombatBonus;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakTargetAttackBonus;
extern SettingT<GameSettingCollection> fSneakSwimmingLightMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakBaseValue;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bFileSkipIconChecks;
extern SettingT<INISettingCollection> bFileShowIcons;
extern SettingT<INISettingCollection> bFileShowTextures;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> iHavokUpdateType;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<INISettingCollection> iMaxPicks;
extern SettingT<INISettingCollection> fChaseDeltaMult;
extern SettingT<INISettingCollection> iEntityBatchRemoveRate;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> sSurfaceTexture;
extern SettingT<GameSettingCollection> sPlural;
extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fPotionT1MagMult;
extern SettingT<GameSettingCollection> fPotionT1RetMagMult;
extern SettingT<GameSettingCollection> fPotionT1RetDurMult;
extern SettingT<GameSettingCollection> fPotionT1CalMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleDurMult;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;
extern SettingT<GameSettingCollection> fWeatherTransMax;
extern SettingT<GameSettingCollection> fWeatherTransMin;
extern SettingT<GameSettingCollection> fWeatherTransAccel;


// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Horizontal head tracking limits in radians from fTrackXY, symmetric and at most a quarter turn.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054A450 XB1.2.1 ? PC1.2 0x0054A510 PC1.1 - PC1.0 - XB1.0 ?.
void BSFaceGenAnimationData::GetTrackXYMinMax(float& afMinOut, float& afMaxOut)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: float literal, no double round trip
    float fLimit = BSFaceGenAnimationData::fTrackXY.uValue.f * 0.017453292f;
#else
    float fLimit = (float)(BSFaceGenAnimationData::fTrackXY.uValue.f * 0.01745329238474369);
#endif
    afMaxOut = fLimit;
    if (fLimit < 0.0f)
        afMaxOut = 0.0f;
    if (afMaxOut > 1.5707963267948966)
        afMaxOut = 1.5707964f;
    afMinOut = (float)(afMaxOut * -1.0);
}

// Vertical head tracking limits in radians from fTrackMinZ and fTrackMaxZ, each clamped to a quarter turn on its
// own side of zero.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054A4B0 XB1.2.1 ? PC1.2 0x0054A570 PC1.1 0x0053CF00 PC1.0 0x0053D580 XB1.0 ?.
void BSFaceGenAnimationData::GetTrackZMinMax(float& afMinOut, float& afMaxOut)
{
    float fMin = (float)(BSFaceGenAnimationData::fTrackMinZ.uValue.f * 0.01745329238474369f);
    afMinOut = fMin;
    if (fMin > 0.0f)
        afMinOut = 0.0f;
    if (afMinOut < -1.5707963267948966)
        afMinOut = -1.5707964f;
    float fMax = (float)(BSFaceGenAnimationData::fTrackMaxZ.uValue.f * 0.01745329238474369f);
    afMaxOut = fMax;
    if (fMax < 0.0f)
        afMaxOut = 0.0f;
    if (afMaxOut > 1.5707963267948966)
        afMaxOut = 1.5707964f;
}

// Places a segment into a time-ordered list at a time offset, blending it with its neighbours.
// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x005B1E20 XB1.2.1 ? PC1.2 F0x007C1150 PC1.1 F0x00859B00 PC1.0 F0x00856300 XB1.0 ?.
// FUNCTION PC1.2.1 0x0054C810 XB1.2.1 0x822A1EB0 PC1.2 0x0054C8D0 PC1.1 0x00540180 PC1.0 0x00540810 XB1.0 ?.
void BSFaceGenAnimationData::EvaluateKeyframeListAtTime(float afTime, BSFaceGenKeyframe* apCurrent, NiTPointerList<BSFaceGenKeyframe*>* apList, BSFaceGenKeyframe* apDest, bool abDataOnly)
{
    BSFaceGenKeyframe* pcurrent = 0;
    if (!apCurrent || !apList || !apDest)
        return;
    if (afTime < apCurrent->GetTime())
        return;
    float ftotalTimeLast = 0.0f;
    float ftotalTime = apCurrent->GetTime();
    for (NiTListItem<BSFaceGenKeyframe*>* iter = apList->m_pkHead; iter; iter = iter->m_pkNext)
    {
        BSFaceGenKeyframe* pprev = pcurrent;
        pcurrent = iter->m_element;
        if (pcurrent)
        {
            ftotalTimeLast = ftotalTime;
            ftotalTime = pcurrent->GetTime() + ftotalTime;
        }
        if (afTime <= ftotalTime)
        {
            if (!pcurrent)
                break;
            BSFaceGenKeyframe* pFrom = pprev ? pprev : apCurrent;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
            double dOffset = afTime - ftotalTimeLast;
#else
            float dOffset = afTime - ftotalTimeLast;
#endif
            apDest->MergeMorphDataFrom(pFrom, pcurrent, (float)(dOffset / pcurrent->GetTime()));
            if (abDataOnly)
                return;
            apDest->SetTime((float)dOffset);
            pcurrent->SetTime(pcurrent->GetTime() - apDest->GetTime());
            apList->InsertBefore(iter, apDest);
            return;
        }
    }
    if (!abDataOnly)
    {
        apDest->SetTime(afTime - ftotalTime);
        apList->AddTail(apDest);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054C9C0 XB1.2.1 0x822A20F8 PC1.2 0x0054CA80 PC1.1 0x005402D0 PC1.0 0x00540960 XB1.0 ?.
bool BSFaceGenAnimationData::MergeKeyframeLists(BSFaceGenKeyframe* apCurrent, NiTPointerList<BSFaceGenKeyframe*>* apSourceList, NiTPointerList<BSFaceGenKeyframe*>* apDestList)
{
    if (!apCurrent || !apSourceList || !apSourceList->GetSize() || !apDestList)
        return false;
    float ftimeSave = apCurrent->GetTime();
    float ftime = 0.0f - ftimeSave;
    apCurrent->SetTime(0.0f);
    for (NiTListItem<BSFaceGenKeyframe*>* iter = apDestList->m_pkHead; iter; iter = iter->m_pkNext)
    {
        BSFaceGenKeyframe* pcurrent = iter->m_element;
        if (pcurrent)
        {
            ftime = pcurrent->GetTime() + ftime;
            EvaluateKeyframeListAtTime(ftime, apCurrent, apSourceList, pcurrent, true);
        }
    }
    apCurrent->SetTime(ftimeSave);
    NiTListItem<BSFaceGenKeyframe*>* iter = apSourceList->m_pkHead;
    float fEnd = apCurrent->GetTime();
    for (; iter; iter = iter->m_pkNext)
    {
        BSFaceGenKeyframe* pcurrent = iter->m_element;
        if (pcurrent)
        {
            BSFaceGenKeyframe* pnew = pcurrent->CreateCopy();
            if (pnew)
            {
                fEnd = pcurrent->GetTime() + fEnd;
                EvaluateKeyframeListAtTime(fEnd, apCurrent, apDestList, pnew, false);
                pnew->MergeMorphDataFrom(pcurrent, 1.0f, true, false);
            }
        }
    }
    return true;
}

// FUNCTION PC1.2.1 0x0054BCB0 XB1.2.1 ? PC1.2 0x0054BD70 PC1.1 F0x0053F770 PC1.0 F0x0053FDC0 XB1.0 ?.
