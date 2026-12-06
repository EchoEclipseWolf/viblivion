// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLevCreature.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <malloc.h>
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
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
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
#include "Oblivion/Misc/SeenData.h"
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
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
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
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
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
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
struct BASE_DISTANT_DATA;

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006ECC80 XB1.2.1 ? PC1.2 F0x0051C110 PC1.1 F0x007B4860 PC1.0 0x004A7AF0 XB1.0 ?.
TESActorBase* TESLevCreature::GetTemplateActorBase()
{
    return pTemplate;
}

// FUNCTION PC1.2.1 0x004AF620 XB1.2.1 ? PC1.2 0x004AF370 PC1.1 0x004A7950 PC1.0 0x004A7B10 XB1.0 ?.
TESLevCreature::TESLevCreature()
{
    SetFormType(LVLC_ID);
    pTemplate = 0;
    TESForm::InitializeData();
    SetInitialized(1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF610 XB1.2.1 0x821DF748 PC1.2 0x004AF360 PC1.1 0x004A7760 PC1.0 0x004A7910 XB1.0 ?.
void TESLevCreature::InitializeData()
{
    pTemplate = 0;
    TESForm::InitializeData();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AF6E0 XB1.2.1 0x821DF758 PC1.2 0x004AF430 PC1.1 0x004A7770 PC1.0 0x004A7920 XB1.0 ?.
void TESLevCreature::Save()
{
    StartForm();
    TESLeveledList::Save();
    TESScriptableForm::Save();
    if (pTemplate)
    {
        UInt32 itempint = this->pTemplate->GetFormIDForSave();
        TESForm::AddChunk(TNAM_ID, &itempint, 4);
    }
    CloseForm();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AF730 XB1.2.1 0x821DF7F0 PC1.2 0x004AF480 PC1.1 0x004A77C0 PC1.0 0x004A7970 XB1.0 ?.
bool TESLevCreature::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != LVLC_ID)
        return false;
    LoadForm(apFile);
    do
    {
        switch ((SInt32)apFile->GetTESChunk())
        {
        case 'DLVL':
            {
                UInt8 cdata = 0;
                apFile->GetChunkData(&cdata, 0);
                if (cdata & 0x80)
                    SetCalcAllBelow(true);
                else
                    SetCalcAllBelow(false);
                cdata &= 0x7F;
                SetChanceNone(cdata);
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'MANT':
            {
                UInt32 itempint = 0;
                apFile->GetChunkData(itempint);
                pTemplate = (TESActorBase*)(uintptr_t)itempint;
            }
            break;
        case 'FLVL':
            apFile->GetChunkData(&this->TESLeveledList::cLLFlags, 0);
            break;
        case 'OLVL':
            {
                LEVELED_OBJECT::ReadWriteData fileLevObjReadWrite;
                memset(&fileLevObjReadWrite, 0, sizeof(fileLevObjReadWrite));
                fileLevObjReadWrite.sCount = 1;
                apFile->GetChunkData(&fileLevObjReadWrite, 0xC);
                AddLeveledObject(fileLevObjReadWrite.sLevel, fileLevObjReadWrite.sCount, (TESForm*)(uintptr_t)fileLevObjReadWrite.pForm);
            }
            break;
        }
    } while (apFile->NextChunk());
    SetInitialized(0);
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AF8C0 XB1.2.1 0x821DFA58 PC1.2 0x004AF610 PC1.1 0x004A7A00 PC1.0 0x004A7BC0 XB1.0 ?.
void TESLevCreature::Copy(TESForm* apCopy)
{
    TESLevCreature* pllcopy = dynamic_cast<TESLevCreature*>(apCopy);
    if (pllcopy)
    {
        CopyAllComponents(apCopy);
        pTemplate = pllcopy->pTemplate;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AF900 XB1.2.1 0x821DFAB8 PC1.2 0x004AF650 PC1.1 0x004A7A40 PC1.0 0x004A7C00 XB1.0 ?.
bool TESLevCreature::Compare(TESForm* apCompare)
{
    TESLevCreature* pcomp = dynamic_cast<TESLevCreature*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else
        return pTemplate != pcomp->pTemplate ? true : false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AF950 XB1.2.1 0x821DFB50 PC1.2 0x004AF6A0 PC1.1 0x004A7A90 PC1.0 0x004A7C50 XB1.0 ?.
void TESLevCreature::InitItem()
{
    if (!GetInitialized())
    {
        if (pTemplate)
        {
            UInt32 itempint = (UInt32)(uintptr_t)this->pTemplate;
            AddCompileIndex(itempint, GetFile(-1));
            pTemplate = dynamic_cast<TESActorBase*>(TESForm::GetFormByNumericID(itempint));
            if (!pTemplate)
            {
                Warning("Unable to find template actorbase (%08X) on leveled creature %s (%08X).",
                             itempint, GetFormEditorID(), (GetFormID()));
            }
        }
        TESLeveledList::InitItem(this);
        TESScriptableForm::InitItem(this);
        for (BSSimpleList<LEVELED_OBJECT*>* plist = &(TESLeveledList::leveledList); plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            LEVELED_OBJECT* plev = plist->m_item;
            TESActorBase* pactor = dynamic_cast<TESActorBase*>(plev->pForm);
            if (pactor && pactor->GetRunsInLow())
            {
                Warning("LeveledCreature '%s' (%08X) contains actors that process in low.\r\n"
                             "Remove actor '%s' (%08X) or change it to not run in low.",
                             GetFormEditorID(), (GetFormID()), pactor->GetFormEditorID(), (pactor->GetFormID()));
            }
        }
        SetInitialized(1);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AFD80 XB1.2.1 0x821DFC70 PC1.2 0x004AFAD0 PC1.1 0x004A7BB0 PC1.0 0x004A8090 XB1.0 ?.
NiAVObject* TESLevCreature::Clone3D(TESObjectREFR* apRequester)
{
    NiNode* pdata3D = new NiNode(0);
    pdata3D->SetName(GetFormEditorID());
    if (!apRequester->GetLeveledCreature() && !apRequester->GetDestroyed() && !pSaveLoadGame->GetLoading())
    {
        bool bcreated = false;
        {
            TESContainer tempcont;
            SInt32 imod = apRequester->GetExtra()->GetLevCreaModifier();
            SInt32 threatLevel = imod + pPlayer->GetLevel();
            if (threatLevel < 1)
                threatLevel = 1;
            CalculateCurrentFormList(threatLevel, 1, &tempcont);
#if OBLIVION_VERSION < OBLIVION_1_1_425
            // 1.1 change: existing creatures are no longer reused when memory is low.
            if (g_formHeap.IsMemoryLow(0))
                TryToFindExistingObjectsForContainer(&tempcont);
#endif
    
            TESObject* pobject = tempcont.GetObjectbyIndex(0);
            UInt16 scount = tempcont.GetObjectCount(pobject);
            SInt32 cellIndex = 0;
            while (pobject && scount && cellIndex <= 0xFFFFFFFF)
            {
                TESActorBase* actorBase = dynamic_cast<TESActorBase*>((TESObject*)pobject);
                if (actorBase)
                {
                    for (; scount > 0; scount--)
                    {
                        TESObjectREFR* tempActor = pDataHandler->CreateReferenceAtLocation(actorBase,
                            apRequester->GetLocationOnReference(), apRequester->GetData()->Angle, apRequester->GetParentCell(),
                            apRequester->GetWorldSpace(), 0);
                        if (tempActor)
                        {
                            tempActor->SetScale(apRequester->GetScale());
                            TESActorBase* pbasecrea = pTemplate;
                            tempActor->SetTemplateActorBase(pbasecrea);
                            tempActor->SetLeveledCreature(true);
                            bcreated = true;
                            cellIndex++;
                        }
                    }
                }
                tempcont.RemoveObjectIndex(0);
                pobject = tempcont.GetObjectbyIndex(0);
                scount = tempcont.GetObjectCount(pobject);
            }
        }
        apRequester->SetLeveledCreature(bcreated);
    }
    return pdata3D;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AFA70 XB1.2.1 0x821E0020 PC1.2 0x004AF7C0 PC1.1 0x004A7940 PC1.0 0x004A7B00 XB1.0 ?.
SInt32 TESLevCreature::GetMaxLevelDifference()
{
    return TESLevCreature::iLevCreaLevelDifferenceMax.uValue.u;
}

// FUNCTION PC1.2.1 0x004AF590 XB1.2.1 ? PC1.2 0x004AF2E0 PC1.1 0x004A76F0 PC1.0 0x004A78A0 XB1.0 ?.
TESLevCreature::~TESLevCreature()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B25D0 XB1.2.1 ? PC1.2 0x004B2330 PC1.1 0x004AAAA0 PC1.0 0x004AACB0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,unsigned int,BSSimpleList<BASE_DISTANT_DATA *> *>;

// FUNCTION PC1.2.1 0x004B2620 XB1.2.1 0x821E4E40 PC1.2 0x004B2380 PC1.1 0x004AAB30 PC1.0 0x004AAD40 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<BASE_DISTANT_DATA * > * >;

// FUNCTION PC1.2.1 0x004B2E60 XB1.2.1 0x821E51A0 PC1.2 0x004B2BC0 PC1.1 0x004AAAC0 PC1.0 0x004AACD0 XB1.0 ?.
template <>
NiTPointerMap<unsigned int, BSSimpleList<BASE_DISTANT_DATA * > * >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004B2FB0 XB1.2.1 0x821E4F88 PC1.2 0x004B2CF0 PC1.1 0x004AADB0 PC1.0 0x004AAFC0 XB1.0 ?.
template class NiTPointerMap<unsigned int, BSSimpleList<BASE_DISTANT_DATA * > * >;

// Game settings defined in this file.
// INIT PC1.2.1 0x009E21F0 XB1.2.1 0x829E3D98 PC1.2 0x009E1F10 PC1.1 0x009AA9F0 PC1.0 0x009A0CB0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B3A0 XB1.2.1 0x82A19048 PC1.2 0x00A1B0C0 PC1.1 0x009F1A60 PC1.0 0x009E03E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35AB0 XB1.2.1 0x82A70FD4 PC1.2 0x00B35AB0 PC1.1 0x00AF23A0 PC1.0 0x00ADA6B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESLevCreature::iLevCreaLevelDifferenceMax("iLevCreaLevelDifferenceMax", 0);

// Replaces the creature entries of a container with the creatures of the leveled list (or of the container itself)
// whose models are loaded, spreading the difference between the old and new totals over them.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AFA80 XB1.2.1 0x821E0030 PC1.2 0x004AF7D0 PC1.1 0x004A7DE0 PC1.0 0x004A7D70 XB1.0 ?.
void TESLevCreature::TryToFindExistingObjectsForContainer(TESContainer* apCont)
{
    BSSimpleList<ContainerObject*> foundList;
    BSSimpleList<ContainerObject*>* pItems = apCont->GetObjectList();
    BSSimpleList<ContainerObject*>* pNode = pItems;
    UInt32 uiActors = 0;
    SInt32 iOldTotal = 0;
    UInt32 uiCreatures = 0;
    SInt32 iNewTotal = 0;
    if (pItems)
    {
        while (pNode && !pNode->IsEmpty())
        {
            ContainerObject* pData = pNode->m_item;
            TESActorBase* pBase = dynamic_cast<TESActorBase*>((TESBoundObject*)pData->pObj);
            if (pBase)
            {
                uiActors++;
                iOldTotal += pData->i_count;
                bool bCreature = !dynamic_cast<TESNPC*>(pBase) && pModelLoader->FindModel(static_cast<TESModel*>(pBase)->GetModel());
                if (bCreature)
                {
                    uiCreatures++;
                    iNewTotal += pData->i_count;
                    ContainerObject* pCopy = new ContainerObject;
                    pCopy->i_count = pData->i_count;
                    pCopy->pObj = pData->pObj;
                    foundList.AddHead(pCopy);
                }
            }
            pNode = pNode->m_pkNext;
        }
    }
    if (uiActors)
    {
        if (!uiCreatures)
        {
            for (BSSimpleList<LEVELED_OBJECT*>* pNode = GetLeveledList();
                pNode; pNode = pNode->m_pkNext)
            {
                if (pNode->IsEmpty())
                    break;
                LEVELED_OBJECT* pEntry = pNode->m_item;
                TESActorBase* pBase = dynamic_cast<TESActorBase*>(pEntry->pForm);
                if (!pBase || dynamic_cast<TESNPC*>(pBase) || !pModelLoader->FindModel(static_cast<TESModel*>(pBase)->GetModel()))
                    continue;
                uiCreatures++;
                iNewTotal += pEntry->sCount;
                ContainerObject* pCopy = new ContainerObject;
                pCopy->i_count = pEntry->sCount;
                pCopy->pObj = pBase;
                foundList.AddHead(pCopy);
            }
        }
        if (uiCreatures)
        {
            SInt32 iShare = (iNewTotal - iOldTotal) / (SInt32)uiCreatures;
            BSSimpleList<ContainerObject*>* pList = apCont->GetObjectList();
            while (pList && !pList->IsEmpty())
            {
                ContainerObject* pData = pList->GetItem();
                if (pData)
                {
                    delete pData;
                }
                pList->RemoveHead();
            }
            for (BSSimpleList<ContainerObject*>* pNode = &foundList; pNode; pNode = pNode->m_pkNext)
            {
                if (pNode->IsEmpty())
                    break;
                ContainerObject* pData = pNode->m_item;
                pData->i_count += iShare;
                pItems->AddHead(pData);
            }
        }
    }
    foundList.RemoveAll();
}

template <>
NiTPointerMap<char const *,NiObject * (*)(void)>::~NiTPointerMap();

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x004B2ED0 XB1.2.1 0x825E4C18 PC1.2 0x006AB510 PC1.1 0x00430140 PC1.0 0x006CD480 XB1.0 ?.
void NiTPointerMap<NiObject*, NiObject*>::DeleteItem(NiTMapItem<NiObject*, NiObject*>* pkItem)
{
    pkItem->m_val = 0;
    m_kAllocator.Deallocate(pkItem);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESLevCreature::UnClone3D(TESObjectREFR* apRequester)
{
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<LEVELED_OBJECT*>* TESLeveledList::GetLeveledList()
{
    return &leveledList;
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (pkItem -> item; pkItem -> item).
// FUNCTION PC1.2.1 F0x004B2ED0 XB1.2.1 ? PC1.2 F0x006AB510 PC1.1 F0x00430140 PC1.0 F0x006CD480 XB1.0 ?.
void NiTPointerMap<const NiObject*, unsigned int>::DeleteItem(NiTMapItem<const NiObject*, unsigned int>* item)
{
    item->m_val = 0;
    m_kAllocator.Deallocate(item);
}
