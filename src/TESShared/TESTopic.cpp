// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTopic.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "BSShared/BSTPersistentList.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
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
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTexture.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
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
#include "xmmintrin.h"
#include "TESShared/GlobalFunc.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESTopic::HasQuest(TESQuest* apQuest)
{
    for (BSSimpleList<QUEST_INFO*>* pQuest = &m_listQuestInfo; pQuest; )
    {
        QUEST_INFO* pInfos = pQuest->m_item;
        if (!pInfos)
            break;
        pQuest = pQuest->m_pkNext;
        if (pInfos->pQuest == apQuest)
            return true;
    }
    return false;
}

struct LoadFormHeader;

// Speaker and target of the running dialogue result script.

// GLOBAL PC1.2.1 0x00B36510 XB1.2.1 0x82AF14F8 PC1.2 0x00B36510 PC1.1 0x00AF4BB8 PC1.0 0x00ADC108 XB1.0 ?. Name src: OR PDB
BSSimpleList<TESTopicInfo*>* TESTopic::pMatchingInfoList;

// FUNCTION PC1.2.1 0x00530340 XB1.2.1 0x82282310 PC1.2 0x0052FF20 PC1.1 0x00524C90 PC1.0 0x00525060 XB1.0 ?.

// FUNCTION PC1.2.1 0x00531D30 XB1.2.1 0x82284308 PC1.2 0x00531970 PC1.1 0x005266C0 PC1.0 0x00526BF0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052EC60 XB1.2.1 0x82282550 PC1.2 0x0052E970 PC1.1 0x00523740 PC1.0 0x00523BA0 XB1.0 ?.
bool TESTopic::SaveEdit(TESFile* apFile)
{
    return Save(apFile);
}

// GLOBAL PC1.2.1 0x00B3650C XB1.2.1 0x82AF14F4 PC1.2 0x00B3650C PC1.1 0x00AF4BB4 PC1.0 0x00ADC104 XB1.0 ?. Name src: OR PDB
TESTopic* TESTopic::pLastTopic;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052EC30 XB1.2.1 0x82282500 PC1.2 0x0052E940 PC1.1 0x00523710 PC1.0 0x00523B70 XB1.0 ?.
void TESTopic::Save()
{
    StartForm();
    TESForm::AddChunk(XIDX_ID, &m_iJournalIndex, sizeof(m_iJournalIndex));
    TESTopic::pLastTopic = this;
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052EC70 XB1.2.1 0x82282A58 PC1.2 0x0052FF40 PC1.1 0x00523750 PC1.0 0x00523BB0 XB1.0 ?.
bool TESTopic::SavesBefore(FORM* apGroupFORM)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        switch (apGroupFORM->iFormID)
        {
        case 0:
            bretval = TESForm::SavesBefore(apGroupFORM);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            bretval = false;
            break;
        case 7:
            {
                TESTopic* pothertopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(apGroupFORM->flags));
                if (pothertopic)
                    bretval = SavesBefore(pothertopic);
            }
            break;
        }
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052FBA0 XB1.2.1 0x82282960 PC1.2 0x0052F780 PC1.1 0x005249E0 PC1.0 0x00524DB0 XB1.0 ?.
bool TESTopic::SavesBefore(TESForm* apForm)
{
    bool bretval = false;
    switch (apForm->GetFormType())
    {
    case DIAL_ID:
        {
            TESTopic* pothertopic = dynamic_cast<TESTopic*>(apForm);
            if (pothertopic && GetFormID() < pothertopic->GetFormID())
                bretval = true;
        }
        break;
    case INFO_ID:
        {
            TESTopicInfo* pinfo = dynamic_cast<TESTopicInfo*>(apForm);
            if (pinfo)
            {
                TESTopic* pothertopic = TESTopic::GetOwnerTopic(pinfo);
                if (pothertopic)
                {
                    if (pothertopic == this)
                        bretval = true;
                    else
                        bretval = SavesBefore(pothertopic);
                }
            }
        }
        break;
    default:
        bretval = TESForm::SavesBefore(apForm);
        break;
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052EDB0 XB1.2.1 0x82282560 PC1.2 0x0052EA20 PC1.1 0x00523900 PC1.0 0x00523D60 XB1.0 ?.
bool TESTopic::Save(TESFile* apFile)
{
    if (!TESForm::Save(apFile)) return false;
    BSSimpleList<QUEST_INFO*>* pList = &m_listQuestInfo;
    if (pList)
    {
        do
        {
            if (!pList->GetItem())
                break;
            QUEST_INFO* entry = pList->m_item;
            UInt32 maxSize = entry->infoArray.size;
            pList = pList->m_pkNext;
            for (UInt32 i = 0; i < maxSize; i++)
            {
                TESTopicInfo* info = entry->infoArray.base[i];
                if (info)
                    pDataHandler->SaveForm(info, apFile->GetMaster());
            }
        } while (pList);
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052F480 XB1.2.1 0x822821C0 PC1.2 0x0052F060 PC1.1 0x00523FC0 PC1.0 0x00524390 XB1.0 ?.
bool TESTopic::SetFormEditorID(const char* apEditorID)
{
    char* pEditorID = (char*)_alloca(strlen(apEditorID) + 1);
    strcpy(pEditorID, apEditorID);
    if (!cFormEditorID.CompareI(pEditorID))
        return false;
    this->cFormEditorID.Set(pEditorID, 0);
    return true;
}

// FUNCTION PC1.2.1 0x00530050 XB1.2.1 0x82282370 PC1.2 0x0052FC30 PC1.1 0x005246F0 PC1.0 0x00524AC0 XB1.0 ?.
TESTopic::~TESTopic()
{
    BSSimpleList<QUEST_INFO*>* pList = &m_listQuestInfo;
    {
        while (pList && pList->GetItem())
        {
            QUEST_INFO* pQuestInfo = pList->m_item;
            UInt32 maxSize = pQuestInfo->infoArray.size;
            for (UInt32 i = 0; i < maxSize; i++)
            {
                TESTopicInfo* info = pQuestInfo->infoArray.GetAt(i);
                if (info)
                {
                    pQuestInfo->infoArray.SetAt(i, 0);
                    info->iInfoIndex = 0xFFFF;
                    delete info;
                }
            }
            delete pQuestInfo;
            pList->RemoveHead();
        }
    }
    if (TESTopic::pMatchingInfoList)
    {
        TESTopic::pMatchingInfoList->RemoveAll();
        delete TESTopic::pMatchingInfoList;
        TESTopic::pMatchingInfoList = 0;
    }
    ClearData();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x005301E0 XB1.2.1 0x82282618 PC1.2 0x0052FDC0 PC1.1 0x00524890 PC1.0 0x00524C60 XB1.0 ?.
bool TESTopic::Load(TESFile* pFile)
{
    if ((UInt8)pFile->GetTESForm() != DIAL_ID)
        return false;
    LoadForm(pFile);
    for (SInt32 chunkid = pFile->GetTESChunk(); chunkid; chunkid = pFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(pFile->GetChunkSize());
                pFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'ATAD':
            pFile->GetChunkData(&m_Data, 1);
            break;
        case 'ITSQ':
            {
                UInt32 questID = 0;
                pFile->GetChunkData(questID);
                AddCompileIndex(questID, GetFile(-1));
                QUEST_INFO* entry = InsertQuest((TESQuest*)(uintptr_t)questID, false);
                if (entry)
                {
                    entry->infoArray.SetSize(entry->infoArray.maxSize + 100);
                    entry->infoArray.growBy = 10;
                }
            }
            break;
        case 'XDIX':
            pFile->GetChunkData(m_iJournalIndex);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, pFile);
            break;
        }
        if (!pFile->NextChunk())
            break;
    }
    TESTopic::pLastTopic = this;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052EE30 XB1.2.1 0x82282810 PC1.2 0x0052EAA0 PC1.1 0x00523970 PC1.0 0x00523DD0 XB1.0 ?.
void TESTopic::InitItem()
{
    if (GetInitialized())
        return;
    for (BSSimpleList<QUEST_INFO*>* pList = &m_listQuestInfo; pList; pList = pList->m_pkNext)
    {
        if (!pList->GetItem())
            break;
        QUEST_INFO* pQuestInfo = pList->m_item;
        if (!pQuestInfo->bInitialized)
        {
            if (pQuestInfo->pQuest)
                pQuestInfo->pQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)pQuestInfo->pQuest));
            else if (pQuestInfo->pRemovedQuest)
            {
                UInt32 tempID = (UInt32)(uintptr_t)pQuestInfo->pRemovedQuest;
                AddCompileIndex(tempID, GetFile(-1));
                pQuestInfo->pRemovedQuest = (TESQuest*)dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(tempID));
            }
            else
            {
                SInt32 ibadcount = 0;
                if (&pQuestInfo->infoArray)
                    ibadcount = pQuestInfo->infoArray.size;
                SInt32 icount = 0;
                for (SInt32 i = 0; i < ibadcount; i++)
                {
                    bool deleted = pQuestInfo->infoArray.base[i]->GetDelete();
                    if (!deleted)
                        icount++;
                }
                if (icount > 0)
                    Warning("No Quest Reference on Topic \"%s\" (%d non-deleted infos attached to this quest).",
                                 GetFormEditorID(), icount);
            }
            pQuestInfo->bInitialized = 1;
        }
        TopicQuestInfoArray* infos = &pQuestInfo->infoArray;
        if (infos)
        {
            infos->Compact();
            UInt32 ibadcount = infos->size;
            for (UInt32 i = 0; i < ibadcount; i++)
            {
                TESTopicInfo* info = infos->base[i];
                if (info)
                {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    info->InitItem(this);
#else
                    info->InitItem();
#endif
                    info->SetInfoIndex(i);
                }
            }
        }
    }
    SetInitialized(1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052FC40 XB1.2.1 0x82282B50 PC1.2 0x0052F820 PC1.1 0x00524050 PC1.0 0x00524420 XB1.0 ?.
QUEST_INFO* TESTopic::InsertQuest(TESQuest* apQuest, bool abReSort)
{
    if (!apQuest)
        return 0;
    QUEST_INFO* pQuestInfo = 0;
    BSSimpleList<QUEST_INFO*>* pList = &m_listQuestInfo;
    while (pList && pList->GetItem())
    {
        if (pQuestInfo)
            break;
        pQuestInfo = pList->m_item;
        pList = pList->m_pkNext;
#if OBLIVION_VERSION < OBLIVION_1_2_0416
        // 1.0 - 1.2.0214 let an initialized entry whose quest id matches fall through to the unresolved
        // pointer test, which then drops it; 1.2.0416 nests the tests.
        if (pQuestInfo->bInitialized
            && (!pQuestInfo->pQuest || pQuestInfo->pQuest->iFormID != (UInt32)apQuest)
            && (!pQuestInfo->pRemovedQuest || ((TESForm*)pQuestInfo->pRemovedQuest)->iFormID != (UInt32)apQuest))
            pQuestInfo = 0;
        else if (pQuestInfo->pQuest != apQuest && pQuestInfo->pRemovedQuest != apQuest)
            pQuestInfo = 0;
#else
        if (pQuestInfo->bInitialized)
        {
            if ((!pQuestInfo->pQuest || pQuestInfo->pQuest->GetFormID() != (UInt32)(uintptr_t)apQuest)
                && (!pQuestInfo->pRemovedQuest || ((TESForm*)pQuestInfo->pRemovedQuest)->GetFormID() != (UInt32)(uintptr_t)apQuest))
                pQuestInfo = 0;
        }
        else if (pQuestInfo->pQuest != apQuest && pQuestInfo->pRemovedQuest != apQuest)
            pQuestInfo = 0;
#endif
    }
    if (!pQuestInfo)
    {
        pQuestInfo = new QUEST_INFO;
        pQuestInfo->pQuest = apQuest;
        this->m_listQuestInfo.Append(pQuestInfo);
    }
    return pQuestInfo;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052F570 XB1.2.1 0x82282EF8 PC1.2 0x0052F150 PC1.1 0x00524190 PC1.0 0x00524560 XB1.0 ?.
TESQuest* TESTopic::GetOwnerQuest(TESTopicInfo* apInfo)
{
    if (!apInfo)
        return 0;
    for (BSSimpleList<QUEST_INFO*>* pList = &m_listQuestInfo; pList; )
    {
        QUEST_INFO* pQuestInfo = pList->GetItem();
        if (!pQuestInfo)
            break;
        pList = pList->m_pkNext;
        UInt32 maxSize = pQuestInfo->infoArray.size;
        if (maxSize)
        {
            for (UInt32 i = 0; i < maxSize; i++)
            {
                if (GetInfoByIndex(pQuestInfo, i) == apInfo)
                    return pQuestInfo->pQuest;
            }
        }
    }
    return 0;
}

// Renumbers the infos of an array after a change.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052EFE0 XB1.2.1 ? PC1.2 0x0052EC50 PC1.1 0x00523B20 PC1.0 0x00523F80 XB1.0 ?.
void TESTopic::ResetInfoIndexes(TopicQuestInfoArray* apInfoArray)
{
    if (!apInfoArray)
        return;
    UInt32 maxSize = apInfoArray->size;
    for (UInt32 i = 0; i < maxSize; i++)
    {
        TESTopicInfo* pInfo = apInfoArray->base[i];
        if (pInfo)
            pInfo->SetInfoIndex(i);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052F690 XB1.2.1 0x822831D8 PC1.2 0x0052F270 PC1.1 0x005242A0 PC1.0 0x00524670 XB1.0 ?.
TESTopic* TESTopic::GetOwnerTopic(TESTopicInfo* pInfo)
{
    for (BSSimpleList<TESTopic*>* pList = pDataHandler->GetTopicList(); pList; )
    {
        if (!pList->GetItem())
            break;
        TESTopic* pTopic = pList->GetItem();
        pList = pList->m_pkNext;
        if (pTopic->GetInfoByID(pInfo->GetFormID(), false) == pInfo)
            return pTopic;
    }
    return 0;
}

// Finds an info by form ID, searching each quest's infos from the back when fromEnd is set.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0052F5D0 XB1.2.1 ? PC1.2 0x0052F1B0 PC1.1 0x005241F0 PC1.0 0x005245C0 XB1.0 ?.
TESTopicInfo* TESTopic::GetInfoByID(UInt32 aiInfoID, bool abReverse)
{
    BSSimpleList<QUEST_INFO*>* pList = &m_listQuestInfo;
    while (pList && pList->m_item)
    {
        QUEST_INFO* entry = pList->m_item;
        pList = pList->m_pkNext;
        UInt32 count = entry->infoArray.size;
        if (count)
        {
            if (abReverse)
            {
                for (SInt32 i = count - 1; i >= 0; i--)
                {
                    TESTopicInfo* info = GetInfoByIndex(entry, i);
                    if (info && info->GetFormID() == aiInfoID)
                        return info;
                }
            }
            else
            {
                for (UInt32 i = 0; i < count; i++)
                {
                    TESTopicInfo* info = GetInfoByIndex(entry, i);
                    if (info && info->GetFormID() == aiInfoID)
                        return info;
                }
            }
        }
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052F790 XB1.2.1 0x82283850 PC1.2 0x0052F370 PC1.1 0x00524340 PC1.0 0x00524710 XB1.0 ?.
DialogueItem* TESTopic::CreateDialogueItem(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopic* apPreviousTopic, BSSimpleList<DialogueItem*>* apConversationList)
{
    bool bIgnoreMe;
    TESTopicInfo* info = GetMatchingInfo(bIgnoreMe, apSpeaker, apTarget, 1, apPreviousTopic, apConversationList);
    if (info)
    {
        DialogueItem* pConvItem = new DialogueItem(GetOwnerQuest(info), this, info, apSpeaker);
        return pConvItem;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A56F0 XB1.2.1 0x8216FCB8 PC1.2 0x005A5560 PC1.1 0x0048D6E0 PC1.0 0x0048DA00 XB1.0 ?.
void NiTLargeArray<TESTopicInfo*>::Compact()
{
    if (eSize == size)
        return;
    if (eSize)
    {
        UInt32 j = 0;
        for (UInt32 i = 0; i < size; i++)
        {
            TESTopicInfo* element = base[i];
            if (element)
            {
                if (base[j] != element)
                    base[j] = element;
                j++;
            }
        }
    }
    TESTopicInfo** saveBase = base;
    size = eSize;
    maxSize = size;
    if (maxSize > 0)
    {
        base = new TESTopicInfo*[maxSize];
        for (UInt32 i = 0; i < size; i++)
            base[i] = saveBase[i];
    }
    else
        base = 0;
    delete saveBase;
}

// Name & locals src: OR PDB. Args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x00452910 XB1.2.1 ? PC1.2 F0x004528F0 PC1.1 F0x00452C40 PC1.0 F0x00452D90 XB1.0 ?.
void NiTLargeArray<TESTopicInfo*>::SetSize(UInt32 uiMaxSize)
{
    if (uiMaxSize == maxSize)
        return;
    UInt32 i;
    if (uiMaxSize < size)
    {
        for (i = uiMaxSize; i < size; i++)
        {
            if (base[i])
            {
                base[i] = 0;
                eSize--;
            }
        }
        size = uiMaxSize;
    }
    TESTopicInfo** pSaveBase = base;
    maxSize = uiMaxSize;
    if (uiMaxSize > 0)
    {
        base = new TESTopicInfo*[maxSize];
        for (i = 0; i < size; i++)
            base[i] = pSaveBase[i];
        for (i = size; i < maxSize; i++)
            base[i] = 0;
    }
    else
        base = 0;
    delete pSaveBase;
}

// FUNCTION PC1.2.1 0x0052F450 XB1.2.1 0x82283EF0 PC1.2 0x0052F030 PC1.1 0x00523890 PC1.0 0x00523CF0 XB1.0 ?.
// Name & args src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005238E0 PC1.0 0x00523D40 XB1.0 ? TopicInfoArray::`scalar deleting destructor'.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052F520 XB1.2.1 ? PC1.2 0x0052F100 PC1.1 0x00524140 PC1.0 0x00524510 XB1.0 ?.
QUEST_INFO* TESTopic::GetQuestInfoElement(TESTopicInfo* apInfo)
{
    BSSimpleList<QUEST_INFO*>* pList = &m_listQuestInfo;
    while (pList)
    {
        QUEST_INFO* pQuestInfo = pList->m_item;
        if (!pQuestInfo)
            break;
        UInt32 maxSize = pQuestInfo->infoArray.size;
        pList = pList->m_pkNext;
        if (maxSize)
        {
            for (UInt32 i = 0; i < maxSize; i++)
            {
                TESTopicInfo* pInfo = GetInfoByIndex(pQuestInfo, i);
                if (pInfo == apInfo)
                    return pQuestInfo;
            }
        }
    }
    return 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0052FB40 XB1.2.1 0x82282270 PC1.2 0x0052F720 PC1.1 0x00524C30 PC1.0 0x00525000 XB1.0 ?.
TESTopic::TESTopic(DIALOGUE_TYPE type)
{
    memset(&m_Data, 0, sizeof(m_Data));
    m_iJournalIndex = 0;
    m_Data.type = type;
    SetFormType(DIAL_ID);
}

// GLOBAL PC1.2.1 0x00B10DA0 XB1.2.1 ? PC1.2 0x00B10DA0 PC1.1 0x00AD1D38 PC1.0 0x00ABC738 XB1.0 ?. Name src: inferred
DEFAULT_TOPIC DefaultTopicTopic[1] = {
    { 0, 0xC8, "GREETING" },
};

// GLOBAL PC1.2.1 0x00B10DAC XB1.2.1 ? PC1.2 0x00B10DAC PC1.1 0x00AD2100 PC1.0 0x00ABCB00 XB1.0 ?. Name src: inferred
DEFAULT_TOPIC DefaultTopicMiscellaneous[5] = {
    { 0, 0x118, "InfoRefusal" },
    { 0, 0x119, "Idle" },
    { 0, 0x11A, "ObserveCombat" },
    { 0, 0x11B, "Corpse" },
    { 0, 0x11C, "TimeToGo" },
};

// GLOBAL PC1.2.1 0x00B10DE8 XB1.2.1 ? PC1.2 0x00B10DE8 PC1.1 0x00AD1D48 PC1.0 0x00ABC748 XB1.0 ?. Name src: inferred
DEFAULT_TOPIC DefaultTopicConversation[6] = {
    { 0, 0xD2, "HELLO" },
    { 0, 0xD3, "ANY" },
    { 0, 0xD4, "GOODBYE" },
    { 0, 0xD5, "Idle Chatter" },
    { 0, 0xD6, "SPELL HELP" },
    { 0, 0xD7, "INFO GENERAL" },
};

// GLOBAL PC1.2.1 0x00B10E30 XB1.2.1 ? PC1.2 0x00B10E30 PC1.1 0x00AD1D90 PC1.0 0x00ABC790 XB1.0 ?. Name src: inferred
DEFAULT_TOPIC DefaultTopicCombat[16] = {
    { 0, 0xDC, "Attack" },
    { 0, 0xDD, "Hit" },
    { 0, 0xDE, "Flee" },
    { 0, 0xDF, "Steal" },
    { 0, 0xE0, "Trespass" },
    { 0, 0xE1, "Yield" },
    { 0, 0xE2, "AcceptYield" },
    { 0, 0xE3, "Pickpocket" },
    { 0, 0xE4, "Assault" },
    { 0, 0xE5, "Murder" },
    { 0, 0xE6, "PowerAttack" },
    { 0, 0xE7, "AssaultNoCrime" },
    { 0, 0xE8, "MurderNoCrime" },
    { 0, 0xE9, "PickpocketNoCrime" },
    { 0, 0xEA, "StealNoCrime" },
    { 0, 0xEB, "TrespassNoCrime" },
};

// GLOBAL PC1.2.1 0x00B10EF0 XB1.2.1 ? PC1.2 0x00B10EF0 PC1.1 0x00AD1E50 PC1.0 0x00ABC850 XB1.0 ?. Name src: inferred
DEFAULT_TOPIC DefaultTopicPersuasion[39] = {
    { 0, 0xF0, "AdmireSuccess" },
    { 0, 0xF1, "AdmireFail" },
    { 0, 0xF2, "AdmireNeutral" },
    { 0, 0xF3, "TauntSuccess" },
    { 0, 0xF4, "TauntFail" },
    { 0, 0xF5, "TauntNeutral" },
    { 0, 0xF6, "BoastSuccess" },
    { 0, 0xF7, "BoastFail" },
    { 0, 0xF8, "BoastNeutral" },
    { 0, 0xF9, "JokeSuccess" },
    { 0, 0xFA, "JokeFail" },
    { 0, 0xFB, "JokeNeutral" },
    { 0, 0xFC, "BribeSuccess" },
    { 0, 0xFD, "BribeFail" },
    { 0, 0xFE, "DemandSuccess" },
    { 0, 0xFF, "DemandFail" },
    { 0, 0x100, "DemandNoMoney" },
    { 0, 0x101, "DemandNoMoreCircle" },
    { 0, 0x102, "BribeNoMoreCircle" },
    { 0, 0x103, "BribeNoMoney" },
    { 0, 0xAA, "ADMIRE_HATE" },
    { 0, 0xAB, "ADMIRE_LOVE" },
    { 0, 0xAC, "ADMIRE_LIKE" },
    { 0, 0xAD, "ADMIRE_DISLIKE" },
    { 0, 0xAE, "COERCE_HATE" },
    { 0, 0xAF, "COERCE_LOVE" },
    { 0, 0xB0, "COERCE_LIKE" },
    { 0, 0xB1, "COERCE_DISLIKE" },
    { 0, 0xB2, "BOAST_HATE" },
    { 0, 0xB3, "BOAST_LOVE" },
    { 0, 0xB4, "BOAST_LIKE" },
    { 0, 0xB5, "BOAST_DISLIKE" },
    { 0, 0xB6, "JOKE_HATE" },
    { 0, 0xB7, "JOKE_LOVE" },
    { 0, 0xB8, "JOKE_LIKE" },
    { 0, 0xB9, "JOKE_DISLIKE" },
    { 0, 0xBA, "BRIBE" },
    { 0, 0xBB, "PERSUASION_ENTER" },
    { 0, 0xBC, "PERSUASION_EXIT" },
};

// GLOBAL PC1.2.1 0x00B110C4 XB1.2.1 ? PC1.2 0x00B110C4 PC1.1 0x00AD2024 PC1.0 0x00ABCA24 XB1.0 ?. Name src: inferred
DEFAULT_TOPIC DefaultTopicDetection[4] = {
    { 0, 0x104, "Noticed" },
    { 0, 0x105, "Seen" },
    { 0, 0x106, "Unseen" },
    { 0, 0x107, "Lost" },
};

// GLOBAL PC1.2.1 0x00B110F4 XB1.2.1 ? PC1.2 0x00B110F4 PC1.1 0x00AD213C PC1.0 0x00ABCB3C XB1.0 ?. Name src: OR PDB
SInt32 topicCount[7] = { 1, 6, 16, 39, 4, 14, 5 };

// GLOBAL PC1.2.1 0x00B11110 XB1.2.1 ? PC1.2 0x00B11110 PC1.1 0x00AD2058 PC1.0 0x00ABCA58 XB1.0 ?. Name src: inferred
DEFAULT_TOPIC DefaultTopicService[14] = {
    { 0, 0x10E, "ServiceRefusal" },
    { 0, 0x10F, "BarterStart" },
    { 0, 0x110, "BarterFail" },
    { 0, 0x111, "Repair" },
    { 0, 0x112, "Travel" },
    { 0, 0x113, "Training" },
    { 0, 0x114, "BarterBuyItem" },
    { 0, 0x115, "BarterSellItem" },
    { 0, 0x116, "BarterExit" },
    { 0, 0x117, "BarterStolen" },
    { 0, 0x11D, "RepairExit" },
    { 0, 0x120, "Recharge" },
    { 0, 0x121, "RechargeExit" },
    { 0, 0x124, "TrainingExit" },
};

// GLOBAL PC1.2.1 0x00B111B8 XB1.2.1 ? PC1.2 0x00B111B8 PC1.1 0x00AD2158 PC1.0 0x00ABCB58 XB1.0 ?. Name src: OR PDB
DEFAULT_TOPIC* defaultTopic[7] = { DefaultTopicTopic, DefaultTopicConversation, DefaultTopicCombat, DefaultTopicPersuasion, DefaultTopicDetection, DefaultTopicService, DefaultTopicMiscellaneous };

// GLOBAL PC1.2.1 0x00B36508 XB1.2.1 ? PC1.2 0x00B36508 PC1.1 0x00AF4BB0 PC1.0 0x00ADC100 XB1.0 ?. Name src: OR PDB
bool TESTopic::bShowConversationStats;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052FE90 XB1.2.1 0x82283048 PC1.2 0x0052FA70 PC1.1 0x00524CB0 PC1.0 0x00525080 XB1.0 ?.
void TESTopic::AddDefaultTopics()
{
    for (SInt32 i = 0; i < 7; i++)
    {
        for (SInt32 j = 0; j < topicCount[i]; j++)
        {
            if (defaultTopic[i][j].pTopic)
                continue;
            defaultTopic[i][j].pTopic = new TESTopic((DIALOGUE_TYPE)i);
            defaultTopic[i][j].pTopic->SetFormID(defaultTopic[i][j].iID, 1);
            defaultTopic[i][j].pTopic->SetFormEditorID(defaultTopic[i][j].pEdID);
            defaultTopic[i][j].pTopic->SetFullName(defaultTopic[i][j].pEdID);
            pDataHandler->AddTopic(defaultTopic[i][j].pTopic);
            TESForm::allFormsByEditorID.SetAt(defaultTopic[i][j].pEdID, defaultTopic[i][j].pTopic);
        }
    }
}

// SetAt is specialized in TESSaveLoadGame.cpp; declared so the instantiation below doesn't define the primary one.
template <> void NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned char, BSSimpleList<LoadFormHeader*>*>::SetAt(unsigned char key, BSSimpleList<LoadFormHeader*>* value);

// Name src: EXE.
// FUNCTION PC1.2.1 0x00452870 XB1.2.1 0x8218C420 PC1.2 0x00452850 PC1.1 0x00452B10 PC1.0 0x00452BB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00452880 XB1.2.1 0x8218C440 PC1.2 0x00452860 PC1.1 0x00452B20 PC1.0 0x00452BC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00452890 XB1.2.1 0x8218C460 PC1.2 0x00452870 PC1.1 0x00452B40 PC1.0 0x00452BE0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,unsigned char,BSSimpleList<LoadFormHeader *> *>;

// FUNCTION PC1.2.1 0x004528E0 XB1.2.1 0x8218C538 PC1.2 0x004528C0 PC1.1 0x00452BE0 PC1.0 0x00452CA0 XB1.0 ?.
template class NiTLargeArray<unsigned int >;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052F770 XB1.2.1 ? PC1.2 0x0052F350 PC1.1 0x00524320 PC1.0 0x005246F0 XB1.0 ?.
TESTopicInfo* TESTopic::GetMatchingInfo(bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget)
{
    return GetMatchingInfo(abDispositionFailure, apSpeaker, apTarget, 0, 0, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052ED10 XB1.2.1 ? PC1.2 0x0052E980 PC1.1 0x005237F0 PC1.0 0x00523C50 XB1.0 ?.
void TESTopic::RemoveDefaultTopics()
{
    for (SInt32 i = 0; i < 7; i++)
    {
        for (SInt32 j = 0; j < topicCount[i]; j++)
            defaultTopic[i][j].pTopic = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00530020 XB1.2.1 ? PC1.2 0x0052FC00 PC1.1 0x00524BF0 PC1.0 0x00524FC0 XB1.0 ?.
TESTopicInfo* TESTopic::GetMatchingInfo(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget)
{
    bool bDispositionInfoFailure = false;
    TESTopicInfo* info = GetMatchingInfo(bDispositionInfoFailure, apSpeaker, apTarget, 0, 0, 0);
    return bDispositionInfoFailure ? 0 : info;
}

template <>
UInt32 NiTLargeArray<TESObjectCELL*>::SetAtGrow(UInt32 index, TESObjectCELL* const& element);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052FD20 XB1.2.1 0x82282CD8 PC1.2 0x0052F900 PC1.1 0x00524A80 PC1.0 0x00524E50 XB1.0 ?.
bool TESTopic::InsertInfo(TESQuest* apQuest, TESTopicInfo* apInfo, UInt32 auiPrevInfoID)
{
    if (!apQuest || !apInfo || GetInitialized())
        return false;
    QUEST_INFO* pQuestInfo = InsertQuest(apQuest, false);
    if (auiPrevInfoID)
    {
        if (auiPrevInfoID != 0xFFFFFFFF)
        {
            UInt16 usIndex = apInfo->GetInfoIndex();
            if (usIndex != 0xFFFF)
                ((NiFormArray*)&pQuestInfo->infoArray)->SetAt(usIndex, (TESForm*)0);
            TESTopicInfo* pPrev = GetInfoByID(auiPrevInfoID, true);
            if (pPrev)
            {
                UInt32 uiIndex = 0xFFFFFFFF;
                if (pPrev->GetInfoIndex() == 0xFFFF)
                {
                    for (UInt32 i = 0; i < pQuestInfo->infoArray.size; i++)
                    {
                        if (pQuestInfo->infoArray.base[i] == pPrev)
                        {
                            uiIndex = i + 1;
                            break;
                        }
                    }
                }
                else
                    uiIndex = pPrev->GetInfoIndex() + 1;
                ((NiFormArray*)&pQuestInfo->infoArray)->InsertFormAt(uiIndex, (TESIdleForm*)apInfo);
            }
            else
            {
                UInt32 uiFormID = GetFormID();
                Warning("Could not find previous info (%08X) for TopicInfo (%08X) in Topic \"%s\" (%08X).", auiPrevInfoID,
                    uiFormID, TESTopic::pLastTopic->GetFormEditorID(), TESTopic::pLastTopic->GetFormID());
                ((NiFormArray*)&pQuestInfo->infoArray)->InsertFormAt(0, (TESIdleForm*)apInfo);
            }
        }
        else if (apInfo->GetInfoIndex() == 0xFFFF)
        {
            SInt32 i = pQuestInfo->infoArray.size - 1;
            while (i > 0 && ((UInt32)i >= pQuestInfo->infoArray.size || !pQuestInfo->infoArray.base[i]))
                i--;
            i++;
            apInfo->SetInfoIndex((UInt16)i);
            ((NiTLargeArray<TESObjectCELL*>*)&pQuestInfo->infoArray)->SetAtGrow(i, (TESObjectCELL* const&)apInfo);
        }
    }
    else
        ((NiFormArray*)&pQuestInfo->infoArray)->InsertFormAt(0, (TESIdleForm*)apInfo);
    ((NiFormArray*)&pQuestInfo->infoArray)->Compact();
    ResetInfoIndexes(apQuest);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052F330 XB1.2.1 ? PC1.2 0x0052EFA0 PC1.1 0x00523EA0 PC1.0 0x00524300 XB1.0 ?.
bool TESTopic::SortQuests()
{
    SInt32 iCount = m_listQuestInfo.ItemsInList();
    BSSimpleList<QUEST_INFO*>* pList = &this->m_listQuestInfo;
    if (iCount - 1 > 0)
    {
        SInt32 iPasses = iCount - 1;
        do
        {
            BSSimpleList<QUEST_INFO*>* pIter = &m_listQuestInfo;
            for (; pIter && pIter->m_item; pIter = pIter->m_pkNext)
            {
                QUEST_INFO* pCurrent = pIter->m_item;
                BSSimpleList<QUEST_INFO*>* pNext = pIter->m_pkNext;
                if (pNext && pNext->m_item)
                {
                    QUEST_INFO* pOther = pNext->m_item;
                    SInt32 iCurrent = pCurrent->pQuest ? pCurrent->pQuest->GetData()->ucPriority : -1;
                    SInt32 iOther = pOther->pQuest ? pOther->pQuest->GetData()->ucPriority : -1;
                    if (iOther > iCurrent)
                    {
                        pIter->m_item = pOther;
                        pNext->m_item = pCurrent;
                    }
                }
            }
        } while (--iPasses);
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052FAE0 XB1.2.1 ? PC1.2 0x0052F6C0 PC1.1 0x00524690 PC1.0 0x00524A60 XB1.0 ?.
bool TESTopic::SortQuestsOnAllTopics(TESQuest* apQuest)
{
    bool bResult = true;
    for (BSSimpleList<TESTopic*>* pList = pDataHandler->GetTopicList(); pList; pList = pList->m_pkNext)
    {
        TESTopic* pTopic = pList->m_item;
        if (!pTopic || !bResult)
            break;
        if (!apQuest || pTopic->HasQuest(apQuest))
            bResult = pTopic->SortQuests();
    }
    return bResult;
}

// The text of a dialogue response, printed by value.
// Type location src: inferred.
struct ConversationResponseText
{
    UInt32 uiData;  // 00. Name src: inferred
    UInt32 uiLength; // 04. Name src: inferred
};

// Builds a conversation from a topic: each picked info adds a dialogue item and one of its choices (picked at
// random) continues the conversation, swapping the speakers as the info asks. Prints the conversation when the
// conversation stats are shown.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052F830 XB1.2.1 0x822838E8 PC1.2 0x0052F410 PC1.1 0x005243E0 PC1.0 0x005247B0 XB1.0 ?.
UInt32 TESTopic::CreateConversation(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, BSSimpleList<DialogueItem*>* apConversationList, TESTopic* apStartingTopic)
{
    BSSimpleList<DialogueItem*>* pList = apConversationList;
    if (!pList)
        return 0;
    while (pList && !pList->IsEmpty())
    {
        delete pList->GetItem();
        pList->RemoveHead();
    }
    if (!apSpeaker || !apTarget)
        return 0;
    TESObjectREFR* pCurrentSpeaker = apSpeaker;
    TESObjectREFR* pCurrentTarget = apTarget;
    TESTopic* pPrevTopic = 0;
    TESTopic* pTopic = apStartingTopic;
    if (!pTopic)
        pTopic = pDataHandler->GetTopic(0xD2);
    while (pTopic && pList->ItemsInList() < 100)
    {
        DialogueItem* pConvItem = pTopic->CreateDialogueItem(pCurrentSpeaker, pCurrentTarget,
            pPrevTopic, pList);
        if (!pConvItem)
            pConvItem = pTopic->CreateDialogueItem(pCurrentSpeaker, pCurrentTarget, pPrevTopic,
                pList);
        if (!pConvItem)
        {
            pTopic = pDataHandler->GetTopic(0xD4);
            pConvItem = pTopic->CreateDialogueItem(pCurrentSpeaker, pCurrentTarget, pPrevTopic,
                pList);
            if (!pConvItem)
                break;
        }
        if (pConvItem->GetInfo() && pConvItem->GetInfo()->IsRunImmediately())
        {
            pConvItem->GetInfo()->RunResult(apSpeaker);
            pConvItem->GetInfo()->AddTopicList();
        }
        pList->Append(pConvItem);
        TESConversationData* pChoices = pConvItem->GetInfo()->GetConversationData();
        pPrevTopic = pTopic;
        pTopic = 0;
        if (!pChoices)
            break;
        BSSimpleList<TESTopic*>* pChoice = pChoices->GetLinkToList();
        SInt32 iCount = 0;
        for (BSSimpleList<TESTopic*>* pIter = pChoice; pIter; pIter = pIter->m_pkNext)
            if (pIter->GetItem())
                iCount++;
        SInt32 iNextTopic = iCount;
        if (iCount)
            iNextTopic = rand() % iCount + 1;
        for (SInt32 i = 0; i < iNextTopic; i++)
        {
            if (!pChoice)
                break;
            BSSimpleList<TESTopic*>* pNextChoice = pChoice->m_pkNext;
            if (!pNextChoice && !pChoice->GetItem())
                break;
            TESTopic* pNextTopic = (TESTopic*)pChoice->m_item;
            pTopic = pNextTopic;
            pChoice = pNextChoice;
        }
        switch ((SInt8)pConvItem->GetInfo()->GetNextSpeaker())
        {
        case DS_EITHER:
            if (rand() % 2)
                break;
        case DS_TARGET:
        {
            TESObjectREFR* pOldSpeaker = pCurrentSpeaker;
            pCurrentSpeaker = pCurrentTarget;
            pCurrentTarget = pOldSpeaker;
            break;
        }
        }
    }
    if (TESTopic::bShowConversationStats)
    {
        Interface::PrintLine("------NEW CONVERSATION CREATED---------------------");
        BSSimpleList<DialogueItem*>* pIter = pList;
        SInt32 i = 1;
        while (pIter)
        {
            DialogueItem* pConvItem = pIter->m_item;
            if (!pConvItem)
                break;
            pIter = pIter->m_pkNext;
            if (pConvItem->FirstResponse())
            {
                TESObjectREFR* pRef = pConvItem->GetSpeaker();
                ConversationResponseText kText = *(ConversationResponseText*)pConvItem->GetCurrentResponse();
                Interface::PrintLine("Item %d: %s says '%s'", i, pRef->GetFormEditorID(), kText);
            }
            else
                Interface::PrintLine("Item %d: %s has no response!", i, pConvItem->GetSpeaker()->GetFormEditorID());
            i++;
        }
    }
    return pList->ItemsInList();
}

extern SettingT<GameSettingCollection> iLevelUpSkillCount;

extern SettingT<GameSettingCollection> fPlayerDropDistance;

extern SettingT<GameSettingCollection> fVanityModeWheelDefault;
extern SettingT<INISettingCollection> fDifficulty;

// GLOBAL PC1.2.1 0x00B14EE8 XB1.2.1 ? PC1.2 0x00B14EE8 PC1.1 0x00AFDFA4 PC1.0 0x00AE484C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMouseSensitivity;

// GLOBAL PC1.2.1 0x00B14F38 XB1.2.1 ? PC1.2 0x00B14F38 PC1.1 0x00AFDF9C PC1.0 0x00AE4844 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bInvertYValues;

extern SettingT<GameSettingCollection> sSkillDecreased;
extern SettingT<GameSettingCollection> sSkillIncreased;
extern SettingT<GameSettingCollection> sYour;
extern SettingT<GameSettingCollection> sOk;

extern SettingT<GameSettingCollection> iLevelUpSkillCount;
extern SettingT<GameSettingCollection> sMeditate;
extern SettingT<GameSettingCollection> sSkillIncreased;
extern SettingT<GameSettingCollection> sYour;
extern SettingT<GameSettingCollection> sOk;

#include "TESShared/BSTimer.h"
#include "TESShared/BipedAnim.h"
// GLOBAL PC1.2.1 0x00B36BC0 XB1.2.1 ? PC1.2 0x00B36BC0 PC1.1 0x00AF5C5C PC1.0 0x00ADCE48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFirstPersonHandFollowMult;
// GLOBAL PC1.2.1 0x00B36BC8 XB1.2.1 ? PC1.2 0x00B36BC8 PC1.1 0x00AF5F1C PC1.0 0x00ADD0B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFirstPersonScaleSeconds;

extern SettingT<GameSettingCollection> fPowerAttackDelay;
extern SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance;
extern SettingT<GameSettingCollection> fArrowFOVTimeStart;

// GLOBAL PC1.2.1 0x00B36BD8 XB1.2.1 ? PC1.2 0x00B36BD8 PC1.1 0x00AF5B6C PC1.0 0x00ADCD48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChase3rdPersonVanityXYMult;
// GLOBAL PC1.2.1 0x00B36BE0 XB1.2.1 ? PC1.2 0x00B36BE0 PC1.1 0x00AF5A8C PC1.0 0x00ADCC98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChase3rdPersonXYMult;
// GLOBAL PC1.2.1 0x00B36BE8 XB1.2.1 ? PC1.2 0x00B36BE8 PC1.1 0x00AF5EBC PC1.0 0x00ADD0A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChase3rdPersonZUnitsPerSecond;
// GLOBAL PC1.2.1 0x00B36B60 XB1.2.1 ? PC1.2 0x00B36B60 PC1.1 0x00AF5A94 PC1.0 0x00ADCC70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeWheelMin;
// GLOBAL PC1.2.1 0x00B36B68 XB1.2.1 ? PC1.2 0x00B36B68 PC1.1 0x00AF5F44 PC1.0 0x00ADD0C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeWheelMax;
extern SettingT<INISettingCollection> fCameraCasterSize;

extern SettingT<GameSettingCollection> iClassCharactergenClass;
extern SettingT<GameSettingCollection> iClassAcrobat;
extern SettingT<GameSettingCollection> iClassAgent;
extern SettingT<GameSettingCollection> iClassAssassin;
extern SettingT<GameSettingCollection> iClassPilgrim;
extern SettingT<GameSettingCollection> iClassKnight;
extern SettingT<GameSettingCollection> iClassHealer;
extern SettingT<GameSettingCollection> iClassMage;
extern SettingT<GameSettingCollection> iClassBard;
extern SettingT<GameSettingCollection> iClassWarrior;
extern SettingT<GameSettingCollection> iClassBarbarian;
extern SettingT<GameSettingCollection> iClassCrusader;
extern SettingT<GameSettingCollection> iClassScout;
extern SettingT<GameSettingCollection> iClassArcher;
extern SettingT<GameSettingCollection> iClassRogue;
extern SettingT<GameSettingCollection> iClassThief;
extern SettingT<GameSettingCollection> iClassMonk;
extern SettingT<GameSettingCollection> iClassSorcerer;
extern SettingT<GameSettingCollection> iClassBattlemage;
extern SettingT<GameSettingCollection> iClassWitchhunter;
extern SettingT<GameSettingCollection> iClassSpellsword;
extern SettingT<GameSettingCollection> iClassNightblade;

// GLOBAL PC1.2.1 0x00B45DA4 XB1.2.1 0x82A8A580 PC1.2 0x00BA1924 PC1.1 0x00B6BDAC PC1.0 0x00B5212C XB1.0 ?. Name src: inferred
extern bool g_bForceNonProjectiveShadows;

extern SettingT<GameSettingCollection> sPlayerLeavingBorderRegion;
extern SettingT<GameSettingCollection> sOk;

extern SettingT<GameSettingCollection> sNoFastTravelCombat;
extern SettingT<GameSettingCollection> sNoFastTravelAlarm;
extern SettingT<GameSettingCollection> sNoFastTravelScriptBlock;
extern SettingT<GameSettingCollection> sFastTravelNoTravelHealthDamage;
extern SettingT<GameSettingCollection> sNoFastTravelCell;

extern bool g_bDialogueZoomEasing;

// GLOBAL PC1.2.1 0x00B14F10 XB1.2.1 ? PC1.2 0x00B14F10 PC1.1 0x00AFE054 PC1.0 0x00AE48FC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgFocus;
// GLOBAL PC1.2.1 0x00B14F18 XB1.2.1 ? PC1.2 0x00B14F18 PC1.1 0x00AFE018 PC1.0 0x00AE48C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookDegStart;
// GLOBAL PC1.2.1 0x00B14F20 XB1.2.1 ? PC1.2 0x00B14F20 PC1.1 0x00AFDF5C PC1.0 0x00AE4804 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookDegStop;
// GLOBAL PC1.2.1 0x00B14F28 XB1.2.1 ? PC1.2 0x00B14F28 PC1.1 0x00AFDEE4 PC1.0 0x00AE478C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookAdj;
// GLOBAL PC1.2.1 0x00B14F30 XB1.2.1 ? PC1.2 0x00B14F30 PC1.1 0x00AFDF64 PC1.0 0x00AE480C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookMult;

extern SettingT<GameSettingCollection> fGrabPower;
extern SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult;

extern SettingT<GameSettingCollection> sQuestCompleted;
extern SettingT<GameSettingCollection> sQuestAdded;
extern SettingT<GameSettingCollection> sQuestUpdated;

extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> iLevelUpSkillCount;

extern SettingT<GameSettingCollection> fFirstPersonCameraMult;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052ED50 XB1.2.1 ? PC1.2 0x0052E9C0 PC1.1 0x00523830 PC1.0 0x00523C90 XB1.0 ?.
TESTopic* TESTopic::GetTopic(DIALOGUE_TYPE type, SInt32 index)
{
    if (index < 0)
        return 0;
    if (index >= topicCount[type])
        return 0;
    return defaultTopic[type][index].pTopic;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052ED80 XB1.2.1 ? PC1.2 0x0052E9F0 PC1.1 0x00523860 PC1.0 0x00523CC0 XB1.0 ?.
template <>
inline UInt32 NiTLargeArray<TESObjectCELL*>::SetAtGrow(UInt32 index,
    TESObjectCELL* const& element)
{
    if (index >= m_uiMaxSize)
        SetSize(index + m_uiGrowBy);
    SetAt(index, element);
    return index;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052F6D0 XB1.2.1 0x82283248 PC1.2 0x0052F2B0 PC1.1 0x00523B50 PC1.0 0x00523FB0 XB1.0 ?.
void TESTopic::SortTopics(BSSimpleList<TESTopic*>* apTopicList)
{
    BSSimpleList<TESTopic*>* pBaseList = apTopicList;
    if (!apTopicList)
        pBaseList = pDataHandler->GetTopicList();
    SInt32 passes = pBaseList->ItemsInList() - 1;
    for (SInt32 i = 0; i < passes; i++)
    {
        for (BSSimpleList<TESTopic*>* pList = pBaseList; pList; pList = pList->m_pkNext)
        {
            if (!pList->GetItem())
                break;
            TESTopic* topic1 = pList->m_item;
            if (pList->GetNext())
            {
                TESTopic* topic2 = pList->GetNext()->m_item;
                if (topic2 && _mbsicmp((const unsigned char*)topic1->GetFullName(), (const unsigned char*)topic2->GetFullName()) > 0)
                {
                    pList->m_item = topic2;
                    pList->m_pkNext->m_item = topic1;
                }
            }
        }
    }
}

class NiAVObject;
class TESObjectREFR;

// Builds a box of the given extents in a colour.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0052EFA0 XB1.2.1 ? PC1.2 0x0052EC10 PC1.1 0x00523AE0 PC1.0 0x00523F40 XB1.0 ?.
TopicQuestInfoArray* TESTopic::GetInfoArray(TESQuest* apQuest)
{
    BSSimpleList<QUEST_INFO*>* pNode = &m_listQuestInfo;
    if (pNode)
    {
        do
        {
            QUEST_INFO* pItem = pNode->m_item;
            if (!pItem)
                break;
            BSSimpleList<QUEST_INFO*>* pNext = pNode->m_pkNext;
            if (pItem->pQuest == apQuest && (apQuest || pItem->pRemovedQuest == apQuest))
                return &pItem->infoArray;
            pNode = pNext;
        } while (pNode);
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052F650 XB1.2.1 ? PC1.2 0x0052F230 PC1.1 0x00524270 PC1.0 0x00524640 XB1.0 ?.
void TESTopic::ResetInfoIndexes(TESQuest* apQuest)
{
    TopicQuestInfoArray* pArray = GetInfoArray(apQuest);
    if (pArray)
    {
        UInt32 maxSize = pArray->size;
        for (UInt32 i = 0; i < maxSize; i++)
        {
            TESTopicInfo* pInfo = pArray->base[i];
            if (pInfo)
                pInfo->SetInfoIndex((UInt16)i);
        }
    }
}

// Picks the info of the topic to say: the infos of the running quests whose conditions pass, filtered by the
// choice list (apPreviousTopic, or the player when there is none) and the infos already said (apConversationList) when abIsConversation is set. Random
// infos are collected and one is picked; the player's topics of types 2-4 and 6 retry without the player flag.
// The matching-info list holds topic infos; it is read from the global at each use.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline BSSimpleList<TESTopicInfo*>* MatchingInfoList()
{
    return TESTopic::pMatchingInfoList;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052F010 XB1.2.1 0x82283340 PC1.2 0x0052EC80 PC1.1 0x00523BF0 PC1.0 0x00524050 XB1.0 ?.
TESTopicInfo* TESTopic::GetMatchingInfo(bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, bool abIsConversation, TESTopic* apPreviousTopic, BSSimpleList<DialogueItem*>* apConversationList)
{
    abDispositionFailure = false;
    bool bDeleted = GetDelete();
    if (bDeleted)
        return 0;
    if (TESTopic::pMatchingInfoList)
        TESTopic::pMatchingInfoList->RemoveAll();
    else
        TESTopic::pMatchingInfoList = new BSSimpleList<TESTopicInfo*>;
    bool bFinished = false;
    TESTopicInfo* plastInfo = 0;
    BSSimpleList<QUEST_INFO*>* pQuestInfoList = &m_listQuestInfo;
    while (pQuestInfoList && pQuestInfoList->m_item && !bFinished)
    {
        QUEST_INFO* pQuestInfo = pQuestInfoList->m_item;
        pQuestInfoList = pQuestInfoList->m_pkNext;
        if (!pQuestInfo || !pQuestInfo->pQuest || !pQuestInfo->pQuest->GetEnabled())
            continue;
        UInt32 maxSize = pQuestInfo->infoArray.size;
        for (UInt32 i = 0; i < maxSize; i++)
        {
            TESTopicInfo* info = pQuestInfo->infoArray.base[i];
            bool bPass = false;
            bool bSkip = false;
            if (info && info->CheckCondition(bPass, pQuestInfo->pQuest, apSpeaker, apTarget))
            {
                abDispositionFailure = false;
                if (abIsConversation)
                {
                    BSSimpleList<TESForm*>* pChoices = (BSSimpleList<TESForm*>*)info->GetConversationData();
                    if (pChoices)
                    {
                        if (apPreviousTopic)
                        {
                            BSSimpleList<TESForm*>* pChoice = pChoices;
                            do
                            {
                                if (pChoice->IsEmpty())
                                {
                                    bSkip = true;
                                    break;
                                }
                                if (pChoice->m_item == (TESForm*)apPreviousTopic || pChoice->m_item->GetFormID() == 0xD3)
                                    break;
                                pChoice = pChoice->m_pkNext;
                            } while (pChoice);
                            if (!pChoice)
                                bSkip = true;
                        }
                        else if (!pChoices->IsEmpty() && apTarget != pPlayer)
                            bSkip = true;
                    }
                    if (!bSkip)
                    {
                        if (info->IsRandomEnd())
                            bFinished = true;
                        for (BSSimpleList<DialogueItem*>* pDialogueItemList = (BSSimpleList<DialogueItem*>*)apConversationList;
                             pDialogueItemList && !pDialogueItemList->IsEmpty(); pDialogueItemList = pDialogueItemList->m_pkNext)
                        {
                            DialogueItem* pItem = pDialogueItemList->m_item;
                            if (pItem->GetInfo() == info || (!pQuestInfo->pQuest->GetAllowRepeats() && pItem->GetQuest() == pQuestInfo->pQuest
                                && pItem->GetTopic() == this))
                            {
                                bSkip = true;
                                break;
                            }
                        }
                    }
                }
                if (!bSkip)
                {
                    if (info->IsRandomEnd())
                        bFinished = true;
                    if (MatchingInfoList()->IsEmpty() && !info->IsRandom())
                        return info;
                    if (!info->IsRandom())
                    {
                        bFinished = true;
                        break;
                    }
                    MatchingInfoList()->AddHead(info);
                }
            }
            if (!abIsConversation && bPass)
            {
                plastInfo = info;
                abDispositionFailure = true;
            }
            if (bFinished)
                break;
        }
    }
    if (MatchingInfoList()->IsEmpty())
    {
        if (abIsConversation)
        {
            TESTopicInfo* info = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // Shivering Isles (1.2): retry as if outside the SE world
            SInt32 iType;
            if (pPlayer->bInSEWorld && (iType = GetDialogueType(), iType >= 2 && (iType <= 4 || iType == 6)))
            {
                pPlayer->bInSEWorld = false;
                info = GetMatchingInfo(abDispositionFailure, apSpeaker, apTarget, abIsConversation, apPreviousTopic, apConversationList);
                pPlayer->bInSEWorld = true;
            }
#endif
            return info;
        }
        return plastInfo;
    }
    UInt32 maxSize = 0;
    for (BSSimpleList<TESTopicInfo*>* pQuestInfoList = MatchingInfoList(); pQuestInfoList; pQuestInfoList = pQuestInfoList->m_pkNext)
        if (pQuestInfoList->m_item)
            maxSize++;
    SInt32 dieRoll = Random() % maxSize + 1;
    SInt32 iIndex = 0;
    TESTopicInfo* preturninfo = 0;
    for (BSSimpleList<TESTopicInfo*>* pRandomList = MatchingInfoList(); iIndex < dieRoll && pRandomList; pRandomList = pRandomList->m_pkNext)
    {
        if (pRandomList->m_item)
        {
            preturninfo = pRandomList->m_item;
            iIndex++;
        }
    }
    return preturninfo;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<TESTopic*>* TESDataHandler::GetTopicList()
{
    return &listTopics;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESQuest::GetAllowRepeats()
{
    return (data.ucFlags & 0x4) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
DIALOGUE_TYPE TESTopic::GetDialogueType()
{
    return (DIALOGUE_TYPE)m_Data.type;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
DIALOGUE_SPEAKER TESTopicInfo::GetNextSpeaker()
{
    return (DIALOGUE_SPEAKER)m_Data.nextSpeaker;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESTopicInfo::IsRandom()
{
    return (m_Data.flags & TIF_RANDOM) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESTopicInfo::IsRandomEnd()
{
    return (m_Data.flags & TIF_RANDOM_END) ? true : false;
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005238C0 PC1.0 0x00523D20 XB1.0 ?.
