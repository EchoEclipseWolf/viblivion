// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/AlarmPackage.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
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
#include <malloc.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/AlarmPackage.h"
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
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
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
#include "TESShared/TESFile.h"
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

// FUNCTION PC1.2.1 0x00606860 XB1.2.1 ? PC1.2 0x006066A0 PC1.1 0x005F6E50 PC1.0 0x005F6F40 XB1.0 ?.
AlarmPackage::AlarmPackage()
{
    pCrimeList = new BSSimpleList<Crime*>;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006068D0 XB1.2.1 ? PC1.2 0x00606710 PC1.1 0x005F6ED0 PC1.0 0x005F6FC0 XB1.0 ?.
AlarmPackage::AlarmPackage(Crime* apcrime)
{
    pCrimeList = new BSSimpleList<Crime*>;
    if (apcrime)
        this->pCrimeList->AddHead(apcrime);
}

// FUNCTION PC1.2.1 0x00605E80 XB1.2.1 0x823A1F40 PC1.2 0x00605CC0 PC1.1 0x005F65D0 PC1.0 0x005F66C0 XB1.0 ?.
Crime::~Crime()
{
    if (pDataHandler && !pDataHandler->GetClearingData())
        g_processManager.GetActorsProcessCrimeAlarm(this, true);
    pActorsknowofCrime.RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Crime::SetCrimeNumber()
{
    iCrimeNumber = g_processManager.GetNumberofCrimes(ecrime, pcriminal) + 1;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006070B0 XB1.2.1 ? PC1.2 0x00606EF0 PC1.1 0x005F6570 PC1.0 0x005F6660 XB1.0 ?.
Crime::Crime(TESPackage::CRIME_TYPE aeCrime, TESObjectREFR* apTarget, Actor* apActor, TESBoundObject* apObject, SInt32 ainumb, TESForm* apownership)
{
    iRefCount = 0;
    this->ecrime = aeCrime;
    this->pcrimetarget = apTarget;
    this->pcriminal = apActor;
    breported = false;
    bgoldadded = false;
    pObjectStolen = apObject;
    inumberstolen = ainumb;
    this->pOwnership = apownership;
    bguardrespond = false;
    SetCrimeNumber();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00605ED0 XB1.2.1 ? PC1.2 0x00605D10 PC1.1 0x005F6600 PC1.0 0x005F66F0 XB1.0 ?.
bool Crime::DoesActorKnowaboutCrime(Actor* apActor)
{
    return pActorsknowofCrime.IsInList(apActor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00605F00 XB1.2.1 ? PC1.2 0x00605D40 PC1.1 0x005F6630 PC1.0 0x005F6720 XB1.0 ?.
void Crime::AddtoActorKnowList(Actor* apActor)
{
    if (!pActorsknowofCrime.IsInList(apActor))
        this->pActorsknowofCrime.AddHead(apActor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00607110 XB1.2.1 ? PC1.2 0x00606F50 PC1.1 0x005F6660 PC1.0 0x005F6750 XB1.0 ?.
void Crime::RemoveActorKnowList(Actor* apActor)
{
    pActorsknowofCrime.Remove(apActor);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00607120 XB1.2.1 0x82395980 PC1.2 0x00606F60 PC1.1 0x005F6670 PC1.0 0x005F6760 XB1.0 ?.
void Crime::ModActorKnowListDispositionBack()
{
    for (BSSimpleList<Actor*>* plist = &pActorsknowofCrime; plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        Actor* pactor = plist->m_item;
        if (!pactor->IsActoraGuard())
        {
            float fmodamount = (float)GetDispositionModforCrime(pactor, 0);
            if (pactor == pcrimetarget)
                fmodamount = fmodamount + fmodamount;
            pactor->ModifyDispositionTowardActor(pcriminal, fmodamount * -1.0f);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00605F30 XB1.2.1 0x82395A78 PC1.2 0x00605D70 PC1.1 0x005F66E0 PC1.0 0x005F67D0 XB1.0 ?.
SInt32 Crime::GetRefCount()
{
    if (pActorsknowofCrime.IsEmpty())
        return 0;
    return this->pActorsknowofCrime.ItemsInList();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006061F0 XB1.2.1 0x82395EC0 PC1.2 0x00606030 PC1.1 0x005F6710 PC1.0 0x005F6800 XB1.0 ?.
UInt16 Crime::GetSaveSize()
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 0x23;
    isize += pActorsknowofCrime.ItemsInList() * 4 + 2;
    LOG_SAVE_SIZE(isize, 0xFA, ".\\AI\\AlarmPackage.cpp");
    return isize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006062B0 XB1.2.1 0x82395F90 PC1.2 0x006060F0 PC1.1 0x005F67C0 PC1.0 0x005F68B0 XB1.0 ?.
void Crime::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    pSaveLoadGame->SaveGameData(&breported, 1);
    pSaveLoadGame->SaveGameData(&bgoldadded, 1);
    pSaveLoadGame->SaveGameData(&bguardrespond, 1);
    pSaveLoadGame->SaveGameData(&ecrime, 4);
    pSaveLoadGame->SaveGameData(&inumberstolen, 4);
    pSaveLoadGame->SaveGameData(&iCrimeNumber, 4);
    UInt32 icrimetargetID = 0;
    if (pcrimetarget)
        icrimetargetID = this->pcrimetarget->GetFormID();
    pSaveLoadGame->SaveNumericID(&icrimetargetID, 4);
    UInt32 icriminalID = 0;
    if (pcriminal)
        icriminalID = this->pcriminal->GetFormID();
    pSaveLoadGame->SaveNumericID(&icriminalID, 4);
    UInt32 iobjectStolenID = 0;
    if (pObjectStolen)
        iobjectStolenID = ((TESForm*)this->pObjectStolen)->GetFormID();
    pSaveLoadGame->SaveNumericID(&iobjectStolenID, 4);
    UInt32 iownershipID = 0;
    if (pOwnership)
        iownershipID = this->pOwnership->GetFormID();
    pSaveLoadGame->SaveNumericID(&iownershipID, 4);
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<Actor*>* plist = &pActorsknowofCrime; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        UInt32 iactorID = plist->m_item->GetFormID();
        pSaveLoadGame->SaveNumericID(&iactorID, 4);
        ++icount;
    }
#ifdef XENON  // saves are little-endian
    *pcount = SwapSaveUInt16(icount);
#else
    *pcount = icount;
#endif
    SAVE_BLOCK_END(0x132, ".\\AI\\AlarmPackage.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00606520 XB1.2.1 0x82396230 PC1.2 0x00606360 PC1.1 0x005F6A30 PC1.0 0x005F6B20 XB1.0 ?.
void Crime::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(0x138, ".\\AI\\AlarmPackage.cpp");
    pSaveLoadGame->LoadGameData(&breported, 1);
    pSaveLoadGame->LoadGameData(&bgoldadded, 1);
    pSaveLoadGame->LoadGameData(&bguardrespond, 1);
    pSaveLoadGame->LoadGameData(&ecrime, 4);
    pSaveLoadGame->LoadGameData(&inumberstolen, 4);
    pSaveLoadGame->LoadGameData(&iCrimeNumber, 4);
    UInt32 icrimetargetID;
    pSaveLoadGame->LoadNumericID(&icrimetargetID, 4);
    pcrimetarget = (TESObjectREFR*)(uintptr_t)icrimetargetID;
    UInt32 icriminalID;
    pSaveLoadGame->LoadNumericID(&icriminalID, 4);
    pcriminal = (Actor*)(uintptr_t)icriminalID;
    UInt32 iobjectStolenID;
    pSaveLoadGame->LoadNumericID(&iobjectStolenID, 4);
    pObjectStolen = (TESBoundObject*)(uintptr_t)iobjectStolenID;
    UInt32 iownershipID;
    pSaveLoadGame->LoadNumericID(&iownershipID, 4);
    TESForm* pform = (TESForm*)(uintptr_t)iownershipID;
    pOwnership = pform;
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (SInt32 i = 0; i < icount; ++i)
    {
        UInt32 iactorID;
        pSaveLoadGame->LoadNumericID(&iactorID, 4);
        Actor* pactor = (Actor*)(uintptr_t)iactorID;
        pActorsknowofCrime.AddHead(pactor);
    }
    LOAD_BLOCK_END(0x161, ".\\AI\\AlarmPackage.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006071A0 XB1.2.1 ? PC1.2 0x00606FE0 PC1.1 0x005F6D30 PC1.0 0x005F6E20 XB1.0 ?.
void Crime::InitLoadGame()
{
    UInt32 icrimetargetID = (UInt32)(uintptr_t)pcrimetarget;
    if (icrimetargetID)
        this->pcrimetarget = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(icrimetargetID));
    UInt32 icriminalID = (UInt32)(uintptr_t)pcriminal;
    if (icriminalID)
        this->pcriminal = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(icriminalID));
    UInt32 iobjectStolenID = (UInt32)(uintptr_t)pObjectStolen;
    if (iobjectStolenID)
        this->pObjectStolen = (TESBoundObject*)dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(iobjectStolenID));
    UInt32 iownershipID = (UInt32)(uintptr_t)pOwnership;
    if (iownershipID)
        this->pOwnership = TESForm::GetFormByNumericID(iownershipID);
    BSSimpleList<Actor*>* plist = &pActorsknowofCrime;
    BSSimpleList<Actor*>* plastList = 0;
    if (!plist)
        return;
    do
    {
        if (plist->IsEmpty())
            break;
        Actor* pactor = plist->m_item;
        Actor* iactorID = pactor;
        pactor = pactor ? dynamic_cast<Actor*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)pactor)) : 0;
        if (!pactor)
        {
            if (!plastList)
                plist->RemoveHead();
            else
            {
                plastList->Remove(iactorID);
                plist = plastList->m_pkNext;
            }
        }
        else
        {
            plist->m_item = pactor;
            plastList = plist;
            plist = plist->m_pkNext;
        }
    } while (plist);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00606A20 XB1.2.1 0x82396750 PC1.2 0x00606860 PC1.1 0x005F6F80 PC1.0 0x005F7070 XB1.0 ?.
void AlarmPackage::Copy(TESForm* apCopy)
{
    TESPackage::Copy(apCopy);
    BSSimpleList<Crime*>* plist = pCrimeList;
    plist->RemoveAll();
    AlarmPackage* pcopy = dynamic_cast<AlarmPackage*>(apCopy);
    if (pcopy)
    {
        for (BSSimpleList<Crime*>* node = pcopy->pCrimeList; node && node->GetItem(); node = node->m_pkNext)
            this->pCrimeList->AddHead(node->m_item);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00606AD0 XB1.2.1 ? PC1.2 0x00606910 PC1.1 0x005F6FE0 PC1.0 0x005F70D0 XB1.0 ?.
bool AlarmPackage::IsCrimeInList(Crime* apCrime)
{
    BSSimpleList<Crime*>* node = pCrimeList;
    while (node && node->m_item != apCrime)
        node = node->m_pkNext;
    return node != 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00606B00 XB1.2.1 ? PC1.2 0x00606940 PC1.1 0x005F7010 PC1.0 0x005F7100 XB1.0 ?.
void AlarmPackage::AddCrime(Crime* apcrime)
{
    pCrimeList->AddHead(apcrime);
}

// The list removal and the empty-list callback are not recovered; called by address.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00606B50 XB1.2.1 ? PC1.2 0x00606990 PC1.1 0x005F7020 PC1.0 0x005F7110 XB1.0 ?.
void AlarmPackage::RemoveCrime(Crime* apcrime, Actor* apActor)
{
    pCrimeList->Remove(apcrime);
    if (this->pCrimeList->IsEmpty())
        ((Actor*)apActor)->EndInterruptPackage();
}

// FUNCTION PC1.2.1 0x00605E50 XB1.2.1 ? PC1.2 0x00605C90 PC1.1 0x005F6540 PC1.0 0x005F6630 XB1.0 ?.
Crime::Crime()
{
    iRefCount = 0;
    ecrime = (TESPackage::CRIME_TYPE)0xFFFFFFFF;
    pcrimetarget = 0;
    pcriminal = 0;
    breported = false;
    pObjectStolen = 0;
    inumberstolen = 0;
    bgoldadded = false;
    pOwnership = 0;
    iCrimeNumber = 0;
    bguardrespond = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00606B80 XB1.2.1 0x823967E8 PC1.2 0x006069C0 PC1.1 0x005F7050 PC1.0 0x005F7140 XB1.0 ?.
UInt16 AlarmPackage::GetSaveSize()
{
    UInt16 isize = TESPackage::GetSaveSize();
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += pCrimeList->ItemsInList() * 3 + 2;
    LOG_SAVE_SIZE((UInt16)isize - base, OBLIVION_SRC_LINE(0x1F3, 0x1EE, 0x1EE), ".\\AI\\AlarmPackage.cpp");
    return isize;
}

// FUNCTION PC1.2.1 0x00606960 XB1.2.1 ? PC1.2 0x006067A0 PC1.1 0x005F6F50 PC1.0 0x005F7040 XB1.0 ?.
AlarmPackage::~AlarmPackage()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    bool unloading = pDataHandler->GetClearingData();
    if (!unloading)
        g_processManager.NullOutActorsPackage(this);
#endif
    pCrimeList->RemoveAll();
    delete this->pCrimeList;
    this->pCrimeList = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00606C50 XB1.2.1 0x823968C0 PC1.2 0x00606A90 PC1.1 0x005F7120 PC1.0 0x005F7210 XB1.0 ?.
void AlarmPackage::SaveGame()
{
    TESPackage::SaveGame();
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<Crime*>* plist = pCrimeList; plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        Crime* pcrime = plist->m_item;
        // The process level is read from the byte at +4.
        char ccrimeType = pcrime->GetCrimeType();
        pSaveLoadGame->SaveGameData(&ccrimeType, 1);
        UInt16 icrimeIndex = g_processManager.GetCrimeIndex((TESPackage::CRIME_TYPE)ccrimeType, pcrime);
        pSaveLoadGame->SaveGameData(&icrimeIndex, 2);
        icount++;
    }
#ifdef XENON  // saves are little-endian
    *pcount = SwapSaveUInt16(icount);
#else
    *pcount = icount;
#endif
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x216, 0x211, 0x211), ".\\AI\\AlarmPackage.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00606E10 XB1.2.1 0x82396AF0 PC1.2 0x00606C50 PC1.1 0x005F72E0 PC1.0 0x005F73D0 XB1.0 ?.
void AlarmPackage::LoadGame()
{
    TESPackage::LoadGame();
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x21E, 0x219, 0x219), ".\\AI\\AlarmPackage.cpp");
    UInt16 icount;
    LoadGameData(&icount, 2);
    for (SInt32 i = 0; i < icount; i++)
    {
        char ccrimeType;
        pSaveLoadGame->LoadGameData(&ccrimeType, 1);
        UInt16 icrimeIndex;
        pSaveLoadGame->LoadGameData(&icrimeIndex, 2);
        Crime* pcrime = g_processManager.GetCrimeByIndex((TESPackage::CRIME_TYPE)ccrimeType, icrimeIndex);
        if (pcrime)
            pCrimeList->AddHead(pcrime);
    }
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x232, 0x22D, 0x22D), ".\\AI\\AlarmPackage.cpp");
}

namespace AiFormulas { bool ComputeShouldSendAlarm(SInt32 aiThreshold, SInt32 aiValue); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00605E20 XB1.2.1 0x823958F8 PC1.2 0x00605C60 PC1.1 0x005F62D0 PC1.0 0x005F63C0 XB1.0 ?.
bool Crime::DoesActorCareAboutCrime(SInt32 aidisp, Actor* apactor)
{
    return AiFormulas::ComputeShouldSendAlarm(aidisp, apactor->GetActorValue(ActorValue::RESPONSIBILITY));
}

// GLOBAL PC1.2.1 0x00B37688 XB1.2.1 ? PC1.2 0x00B37688 PC1.1 0x00AF66E8 PC1.0 0x00ADDA58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeGoldAttack;
// GLOBAL PC1.2.1 0x00B37690 XB1.2.1 ? PC1.2 0x00B37690 PC1.1 0x00AF68B0 PC1.0 0x00ADDAA0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeGoldMurder;
// GLOBAL PC1.2.1 0x00B37698 XB1.2.1 ? PC1.2 0x00B37698 PC1.1 0x00AF6874 PC1.0 0x00ADDD20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCrimeGoldSteal;
// GLOBAL PC1.2.1 0x00B376A0 XB1.2.1 ? PC1.2 0x00B376A0 PC1.1 0x00AF66D8 PC1.0 0x00ADD8A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeGoldPickpocket;
// GLOBAL PC1.2.1 0x00B376A8 XB1.2.1 ? PC1.2 0x00B376A8 PC1.1 0x00AF6CB8 PC1.0 0x00ADD8A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeGoldTresspass;
// GLOBAL PC1.2.1 0x00B376B0 XB1.2.1 ? PC1.2 0x00B376B0 PC1.1 0x00AF6A2C PC1.0 0x00ADE1F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeGoldStealHorse;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00606140 XB1.2.1 0x82395D88 PC1.2 0x00605F80 PC1.1 0x005F64B0 PC1.0 0x005F65A0 XB1.0 ?.
float Crime::GetCrimeGoldAmount()
{
    float amount = 0.0f;
    switch (ecrime)
    {
    case TESPackage::CRIME_TYPE_STEAL:
    {
        SInt32 value = !pObjectStolen ? inumberstolen : TESValueForm::GetFormValue((TESForm*)pObjectStolen);
        if (!value)
            value = 1;
        amount = value * fCrimeGoldSteal.uValue.f;
        break;
    }
    case TESPackage::CRIME_TYPE_ATTACK:
        amount = iCrimeGoldAttack.uValue.i;
        break;
    case TESPackage::CRIME_TYPE_STEAL_HORSE:
        amount = iCrimeGoldStealHorse.uValue.i;
        break;
    case TESPackage::CRIME_TYPE_MURDER:
        amount = iCrimeGoldMurder.uValue.i;
        break;
    case TESPackage::CRIME_TYPE_PICKPOCKET:
        amount = iCrimeGoldPickpocket.uValue.i;
        break;
    case TESPackage::CRIME_TYPE_TRESPASS:
        amount = iCrimeGoldTresspass.uValue.i;
        break;
    }
    return amount;
}

// GLOBAL PC1.2.1 0x00B376C0 XB1.2.1 ? PC1.2 0x00B376C0 PC1.1 0x00AF6D60 PC1.0 0x00ADDD88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCrimeDispAttack;
// GLOBAL PC1.2.1 0x00B376C8 XB1.2.1 ? PC1.2 0x00B376C8 PC1.1 0x00AF6C98 PC1.0 0x00ADDEC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCrimeDispMurder;
// GLOBAL PC1.2.1 0x00B376D0 XB1.2.1 ? PC1.2 0x00B376D0 PC1.1 0x00AF6840 PC1.0 0x00ADD9D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCrimeDispSteal;
// GLOBAL PC1.2.1 0x00B376D8 XB1.2.1 ? PC1.2 0x00B376D8 PC1.1 0x00AF70C4 PC1.0 0x00ADE208 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCrimeDispPickpocket;
// GLOBAL PC1.2.1 0x00B376E0 XB1.2.1 ? PC1.2 0x00B376E0 PC1.1 0x00AF6D38 PC1.0 0x00ADDBC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCrimeDispTresspass;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00605F60 XB1.2.1 0x82395AD8 PC1.2 0x00605DA0 PC1.1 0x005F62F0 PC1.0 0x005F63E0 XB1.0 ?.
SInt32 Crime::GetDispositionModforCrime(Actor* apactor, bool abPersonal)
{
    float disp = 0.0f;
    SInt32 value;
    switch (ecrime)
    {
    case TESPackage::CRIME_TYPE_STEAL:
        value = !pObjectStolen ? inumberstolen : TESValueForm::GetFormValue((TESForm*)pObjectStolen);
        if (!value)
            value = 1;
        if (abPersonal)
            disp = value * fCrimeDispSteal.uValue.f;
        else
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            disp = (apactor->GetActorFloatValue(ActorValue::RESPONSIBILITY) / 100.0f) * value * fCrimeDispSteal.uValue.f;
#else
            disp = apactor->GetActorFloatValue(ActorValue::RESPONSIBILITY) / 100.0f * (value * fCrimeDispSteal.uValue.f);
#endif
        break;
    case TESPackage::CRIME_TYPE_STEAL_HORSE:
        value = iCrimeGoldStealHorse.uValue.i;
        if (abPersonal)
            disp = value * fCrimeDispSteal.uValue.f;
        else
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            disp = (apactor->GetActorFloatValue(ActorValue::RESPONSIBILITY) / 100.0f) * value * fCrimeDispSteal.uValue.f;
#else
            disp = apactor->GetActorFloatValue(ActorValue::RESPONSIBILITY) / 100.0f * (value * fCrimeDispSteal.uValue.f);
#endif
        break;
    case TESPackage::CRIME_TYPE_ATTACK:
        if (abPersonal)
            disp = fCrimeDispAttack.uValue.f;
        else
            disp = apactor->GetActorFloatValue(ActorValue::RESPONSIBILITY) / 100.0f * fCrimeDispAttack.uValue.f;
        break;
    case TESPackage::CRIME_TYPE_MURDER:
        if (abPersonal)
            disp = fCrimeDispMurder.uValue.f;
        else
            disp = apactor->GetActorFloatValue(ActorValue::RESPONSIBILITY) / 100.0f * fCrimeDispMurder.uValue.f;
        break;
    case TESPackage::CRIME_TYPE_PICKPOCKET:
        if (abPersonal)
            disp = fCrimeDispPickpocket.uValue.f;
        else
            disp = apactor->GetActorFloatValue(ActorValue::RESPONSIBILITY) / 100.0f * fCrimeDispPickpocket.uValue.f;
        break;
    case TESPackage::CRIME_TYPE_TRESPASS:
        if (abPersonal)
            disp = fCrimeDispTresspass.uValue.f;
        else
            disp = apactor->GetActorFloatValue(ActorValue::RESPONSIBILITY) / 100.0f * fCrimeDispTresspass.uValue.f;
        break;
    }
    return disp;
}

template bool BSSimpleList<Crime*>::IsInList(Crime* item) const;
template void BSSimpleList<Crime*>::AddHead(Crime* item);
