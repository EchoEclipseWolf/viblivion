// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/TEShavokUtilities.cpp).
#include "BSHavok/bhkAabbPhantom.h"
#include "BSHavok/bhkAngularDashpotAction.h"
#include "BSHavok/bhkBallAndSocketConstraint.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkBreakableConstraint.h"
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkCachingShapePhantom.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConvexSweepShape.h"
#include "BSHavok/bhkConvexTransformShape.h"
#include "BSHavok/bhkConvexVerticesShape.h"
#include "BSHavok/bhkCylinderShape.h"
#include "BSHavok/bhkDashpotAction.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkExtraData.h"
#include "BSHavok/bhkFixedConstraint.h"
#include "BSHavok/bhkHingeConstraint.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "BSHavok/bhkMemory.h"
#include "BSHavok/bhkMoppBvTreeShape.h"
#include "BSHavok/bhkMotorAction.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkMultiSphereShape.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkNiTriStripsShape.h"
#include "BSHavok/bhkPackedNiTriStripsShape.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkPlaneShape.h"
#include "BSHavok/bhkPrismaticConstraint.h"
#include "BSHavok/bhkRagdollConstraint.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSPCollisionObject.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkSpringAction.h"
#include "BSHavok/bhkStiffSpringConstraint.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSHavok/bhkTriangleShape.h"
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkWheelConstraint.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSHavok/hkPackedNiTriStripsShape.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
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
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/ConvexVertices/hkConvexVerticesShape.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/Mopp/hkMoppBvTreeShape.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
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
#include <stdio.h>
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
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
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
#include "Oblivion/AI/Creature.h"

// Shape collection of a collision body.

// GLOBAL PC1.2.1 0x00A46C30 XB1.2.1 0x820BD5A4 PC1.2 0x00A46D60 PC1.1 0x009FDA8C PC1.0 0x009ECD9C XB1.0 ?. Name src: inferred
extern const float g_fThree;
// GLOBAL PC1.2.1 0x00A46C30 XB1.2.1 0x820BD5A4 PC1.2 0x00A46D60 PC1.1 0x009FDA8C PC1.0 0x009ECD9C XB1.0 ?. Name src: inferred
extern const float g_fThree;

// GLOBAL PC1.2.1 0x00B11760 XB1.2.1 ? PC1.2 0x00B11760 PC1.1 0x00AD26F0 PC1.0 0x00ABD0F0 XB1.0 ?. Name src: OR PDB
float TESHavokUtilities::pfExplosionMult[32] = { 1.0f, 1.0f, 1.5f, 1.5f, 1.5f, 0.75f, 0.25f, 0.5f, 0.5f, 0.25f, 0.25f, 0.75f, 0.5f, 0.5f, 0.5f, 0.25f, 0.25f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bhkShape* TESHavok_GetUserData(const hkShape* apShape)
{
    bhkShape* pResult = apShape ? (bhkShape*)apShape->getUserData() : 0;
    return pResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00536140 XB1.2.1 0x8228A790 PC1.2 0x00536030 PC1.1 0x0052AB60 PC1.0 0x0052B0D0 XB1.0 ?.
MATERIAL_TYPE TESHavokUtilities::GetMaterial(const hkCdBody& arBody, const NiPoint3& arPosition)
{
    bhkShape* ps1 = TESHavok_GetUserData(arBody.getShape());
    if (!ps1)
    {
        if ((arBody.getRootCollidable()->getCollisionFilterInfo() & 0x3F) == 0x11)
            return (MATERIAL_TYPE)(SInt8)tes->GetLandMaterialType(arPosition);
        return (MATERIAL_TYPE)(SInt8)bhkUtilFunctions::GetMaterialValue(arBody);
    }
    SInt32 iMaterial = ps1->QMaterial();
    SInt8 cMaterial = (SInt8)iMaterial;
    if (iMaterial >= 30)
        cMaterial = 30;
    return (MATERIAL_TYPE)cMaterial;
}

// Reference owning a collidable.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00536110 XB1.2.1 0x8228AC70 PC1.2 0x00536000 PC1.1 0x0052AD10 PC1.0 0x0052B280 XB1.0 ?.
TESObjectREFR* TESHavokUtilities::FindCollidableRef(const hkCollidable* apCol)
{
    TESObjectREFR* pRef = 0;
    if (apCol)
    {
        NiAVObject* pav = bhkUtilFunctions::GetNiAVObject(apCol);
        if (pav)
            pRef = TESObjectREFR::FindReferenceFor3D(pav);
    }
    return pRef;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005364B0 XB1.2.1 0x8228ACC8 PC1.2 0x005363A0 PC1.1 0x0052AED0 PC1.0 0x0052B440 XB1.0 ?.
void TESHavokUtilities::AddExplosionImpulse(NiAVObject* apObject, hkVector4& aLocation, float afMagnitude)
{
    if (!apObject)
        return;
    bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(apObject);
    bhkWorldObject* object;
    if (pcol && (object = pcol->GetWorldObject()) != 0)
    {
        hkRigidBody* phkBody = (hkRigidBody*)object->GethkObject();
        const hkCollidable* collidable = phkBody ? phkBody->getCollidable() : 0;
        UInt32 I = collidable ? collidable->getCollisionFilterInfo() : 0;
        float fadjustedMagnitude = TESHavokUtilities::pfExplosionMult[CFilter(I).GetPart()] * afMagnitude;
        hkVector4 force;
        bhkRigidBody* prb = (bhkRigidBody*)object;
        prb->GetCenterOfMassInWorld(force);
        hkRigidBody* phk = (hkRigidBody*)object->GethkObject();
        force.sub4(aLocation);
        force.normalize3();
        force.mul4((phk->getRigidMotion()->m_linearDamping * 0.25 + 0.75) * fadjustedMagnitude);
        force.add4(phk->getRigidMotion()->m_linearVelocity);
        phk->activate();
        phk->getRigidMotion()->setLinearVelocity(force);
    }
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
        {
            NiAVObject* pchild = pnode->GetAt(i);
            TESHavokUtilities::AddExplosionImpulse(pchild, aLocation, afMagnitude);
        }
    }
}

// Whether a door model has collision that can move.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005368B0 XB1.2.1 0x8228B1E0 PC1.2 0x005367A0 PC1.1 0x0052B290 PC1.0 0x0052B800 XB1.0 ?.
bool TESHavokUtilities::CheckForDynamicRigidBody(NiAVObject* apObject)
{
    bool bresult = false;
    if (apObject)
    {
        bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(apObject);
        bhkRigidBody* prb;
        if (pcol && (prb = (bhkRigidBody*)(bhkWorldObject*)pcol->GetWorldObject()) != NULL
            && prb->GetMotionType() != hkMotion::MOTION_KEYFRAMED
            && prb->GetMotionType() != hkMotion::MOTION_FIXED)
            bresult = true;
        else
        {
            NiNode* pnode = apObject->IsNode();
            if (pnode)
            {
                for (UInt32 I = 0; I < pnode->GetArrayCount(); I++)
                {
                    NiAVObject* pchild = pnode->GetAt(I);
                    bresult = TESHavokUtilities::CheckForDynamicRigidBody((NiNode*)pchild);
                    if (bresult)
                        break;
                }
            }
        }
    }
    return bresult;
}

// Collision layer of a filter info.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline char TESHavok_GetLayer(UInt32 auiFilterInfo)
{
    return (char)(auiFilterInfo & 0x3F);
}

// Mouse-spring force multiplier per collision layer.

// GLOBAL PC1.2.1 0x00B116E0 XB1.2.1 ? PC1.2 0x00B116E0 PC1.1 0x00AD2670 PC1.0 0x00ABD070 XB1.0 ?. Name src: OR PDB
float TESHavokUtilities::pfMouseForceMult[32] = { 1.0f, 1.0f, 0.5f, 0.75f, 0.75f, 0.75f, 1.0f, 3.0f, 0.75f, 1.0f, 3.0f, 0.75f, 1.0f, 3.0f, 0.75f, 1.0f, 3.0f, 1.5f, 1.0f, 1.5f, 1.0f, 1.0f, 1.5f, 1.0f, 1.0f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f };

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00536460 XB1.2.1 ? PC1.2 0x00536350 PC1.1 0x0052AE80 PC1.0 0x0052B3F0 XB1.0 ?.
float TESHavokUtilities::GetMouseSpringForceMult(hkRigidBody* apBody)
{
    bhkWorldObject* pbody = apBody ? (bhkWorldObject*)apBody->getUserData() : 0;
    if (pbody)
    {
        hkWorldObject* pObject = (hkWorldObject*)pbody->GethkObject();
        const hkCollidable* pCollidable = pObject ? pObject->getCollidable() : 0;
        UInt32 uiFilterInfo = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
        return TESHavokUtilities::pfMouseForceMult[CFilter(uiFilterInfo).GetPart()];
    }
    return 1.0f;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00536660 XB1.2.1 0x8228AE88 PC1.2 0x00536550 PC1.1 0x0052B070 PC1.0 0x0052B5E0 XB1.0 ?.
void TESHavokUtilities::AddVelocity(NiAVObject* apObject, hkVector4& aVelocity)
{
    if (!apObject)
        return;
    bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(apObject);
    if (pcol)
    {
        bhkRigidBody* prb = (bhkRigidBody*)(bhkWorldObject*)pcol->GetWorldObject();
        if (prb)
        {
            hkVector4 velocity;
            velocity(0) = aVelocity(0);
            velocity(1) = aVelocity(1);
            velocity(2) = aVelocity(2);
            velocity(3) = 0.0f;
            hkRigidBody* pchild = (hkRigidBody*)prb->GethkObject();
            velocity.add4(pchild ? pchild->getLinearVelocity() : hkVector4Zero);
            prb->SetLinearVelocity(velocity);
        }
    }
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 I = 0; I < pnode->GetArrayCount(); I++)
            AddVelocity(pnode->GetAt(I), aVelocity);
    }
}

// The collidable-like block the shape and the filter info are read from.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline hkCollidable* GetBuoyancyBlock(bhkRigidBody* apBody)
{
    hkRigidBody* pData = apBody ? **apBody : 0;
    return pData ? pData->getCollidable() : 0;
}

// Counts the Havok objects under a scene graph.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005367B0 XB1.2.1 0x8228B050 PC1.2 0x005366A0 PC1.1 0x0052B1A0 PC1.0 0x0052B710 XB1.0 ?.
void TESHavokUtilities::InspectHavokObjects(NiAVObject* apObject, SInt32& aiConvexVerticesCount, SInt32& aiShapeCollectionTriCount)
{
    if (!apObject)
        return;
    bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(apObject);
    bhkWorldObject* prb;
    if (pcol && (prb = pcol->spWorldObject) != 0)
    {
        hkWorldObject* pWorldObject = (hkWorldObject*)prb->phkObject;
        const hkCollidable* pCollidable = pWorldObject ? pWorldObject->getCollidable() : 0;
        const hkShape* pHolder;
        bhkShape* pshape = (pCollidable && (pHolder = pCollidable->getShape()) != 0) ? (bhkShape*)pHolder->getUserData() : 0;
        hkShape* phk = pshape ? (hkShape*)pshape->phkObject : 0;
        if (phk)
        {
            if (phk->getType() == HK_SHAPE_TRIANGLE_COLLECTION)
            {
                aiShapeCollectionTriCount += ((hkShapeCollection*)phk)->getNumChildShapes();
            }
            else if (phk->getType() == HK_SHAPE_CONVEX_VERTICES)
            {
                hkSphereRepShape::hkCollisionSpheresInfo infoOut;
                ((hkConvexVerticesShape*)phk)->getCollisionSpheresInfo(infoOut);
                aiConvexVerticesCount += infoOut.m_numSpheres;
            }
            else if (phk->getType() == HK_SHAPE_MOPP)
            {
                const hkShapeCollection* pmoppCollection = ((hkMoppBvTreeShape*)phk)->getShapeCollection();
                if (pmoppCollection)
                    aiShapeCollectionTriCount += pmoppCollection->getNumChildShapes();
            }
        }
    }
    if (apObject->IsNode())
    {
        NiNode* pNode = (NiNode*)apObject;
        for (UInt32 ui = 0; ui < pNode->GetArrayCount(); ui++)
            InspectHavokObjects(pNode->GetAt(ui), aiConvexVerticesCount, aiShapeCollectionTriCount);
    }
}

// GLOBAL PC1.2.1 0x00B37A78 XB1.2.1 ? PC1.2 0x00B37A78 PC1.1 0x00AF6B8C PC1.0 0x00ADDD48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyStone;
// GLOBAL PC1.2.1 0x00B37A80 XB1.2.1 ? PC1.2 0x00B37A80 PC1.1 0x00AF6DA0 PC1.0 0x00ADDF08 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyCloth;
// GLOBAL PC1.2.1 0x00B37A88 XB1.2.1 ? PC1.2 0x00B37A88 PC1.1 0x00AF70E8 PC1.0 0x00ADE060 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyDirt;
// GLOBAL PC1.2.1 0x00B37A90 XB1.2.1 ? PC1.2 0x00B37A90 PC1.1 0x00AF6DD0 PC1.0 0x00ADD970 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyGlass;
// GLOBAL PC1.2.1 0x00B37A98 XB1.2.1 ? PC1.2 0x00B37A98 PC1.1 0x00AF6B60 PC1.0 0x00ADDCE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyGrass;
// GLOBAL PC1.2.1 0x00B37AA0 XB1.2.1 ? PC1.2 0x00B37AA0 PC1.1 0x00AF6AF8 PC1.0 0x00ADDD18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyMetal;
// GLOBAL PC1.2.1 0x00B37AA8 XB1.2.1 ? PC1.2 0x00B37AA8 PC1.1 0x00AF689C PC1.0 0x00ADDA30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyOrganic;
// GLOBAL PC1.2.1 0x00B37AB0 XB1.2.1 ? PC1.2 0x00B37AB0 PC1.1 0x00AF67A8 PC1.0 0x00ADD938 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancySkin;
// GLOBAL PC1.2.1 0x00B37AB8 XB1.2.1 ? PC1.2 0x00B37AB8 PC1.1 0x00AF708C PC1.0 0x00ADE1B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyWater;
// GLOBAL PC1.2.1 0x00B37AC0 XB1.2.1 ? PC1.2 0x00B37AC0 PC1.1 0x00AF6F84 PC1.0 0x00ADE0D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyWood;

// Buoyancy factor of a Havok material.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00536260 XB1.2.1 0x8228A970 PC1.2 0x00536150 PC1.1 0x0052AC80 PC1.0 0x0052B1F0 XB1.0 ?.
float TESHavokUtilities::GetMaterialBuoyancy(UInt32 auiMaterial)
{
    switch (auiMaterial)
    {
    case 0:
        return fBuoyancyStone.uValue.f;
    case 1:
        return fBuoyancyCloth.uValue.f;
    case 2:
        return fBuoyancyDirt.uValue.f;
    case 3:
        return fBuoyancyGlass.uValue.f;
    case 4:
        return fBuoyancyGrass.uValue.f;
    case 5:
        return fBuoyancyMetal.uValue.f;
    case 6:
        return fBuoyancyOrganic.uValue.f;
    case 7:
        return fBuoyancySkin.uValue.f;
    case 8:
        return fBuoyancyWater.uValue.f;
    case 9:
        return fBuoyancyWood.uValue.f;
    }
    return 0.0f;
}

// GLOBAL PC1.2.1 0x00B37AC8 XB1.2.1 ? PC1.2 0x00B37AC8 PC1.1 0x00AF6E50 PC1.0 0x00ADE1C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyMultBody;
// GLOBAL PC1.2.1 0x00B37AD0 XB1.2.1 ? PC1.2 0x00B37AD0 PC1.1 0x00AF6BDC PC1.0 0x00ADD948 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBuoyancyMultExtremity;

// Layer class to multiplier slot (0 and 1 pick a setting, 2 zeroes it).
static const UInt8 g_aucBuoyancyClass[24] =
{
    0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 1, 0, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1,
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005362F0 XB1.2.1 0x8228AA40 PC1.2 0x005361E0 PC1.1 0x0052AD40 PC1.0 0x0052B2B0 XB1.0 ?.
float TESHavokUtilities::GetTotalBuoyancy(bhkRigidBody* apBody)
{
    float fSum = 0.0f;
    bhkShape* pshape;
    hkCollidable* pBlock = GetBuoyancyBlock(apBody);
    if (pBlock)
    {
        const hkShape* pHolder = pBlock->getShape();
        if (pHolder)
            pshape = (bhkShape*)pHolder->getUserData();
        else
            pshape = 0;
    }
    else
        pshape = 0;
    float fAverage;
    bhkShapeCollection* pshapeCol = pshape->FindShapeCollection();
    if (pshapeCol)
    {
        SInt32 icount = 0;
        hkShapeCollection* pCursor = (hkShapeCollection*)pshapeCol->GethkObject();
        hkShapeKey iIndex = pCursor->getFirstKey();
        while (iIndex != HK_INVALID_SHAPE_KEY)
        {
            MATERIAL_TYPE iMaterial = pshapeCol->QSubMaterial(iIndex);
            fSum += TESHavokUtilities::GetMaterialBuoyancy(iMaterial);
            icount++;
            pCursor = (hkShapeCollection*)pshapeCol->GethkObject();
            iIndex = pCursor->getNextKey(iIndex);
        }
        fAverage = fSum / icount;
    }
    else
    {
        fAverage = TESHavokUtilities::GetMaterialBuoyancy(pshape->QMaterial());
    }
    float fMultiplier = 1.0f;
    UInt32 key;
    pBlock = GetBuoyancyBlock(apBody);
    if (pBlock)
        key = pBlock->getCollisionFilterInfo();
    else
        key = 0;
    if (CFilter(key).GetLayer() == L_BIPED)
    {
        if (fAverage > 0.0f)
        {
            UInt32 uiClass = CFilter(key).GetPart();
            switch (uiClass)
            {
            case 1: case 2: case 3: case 4: case 5: case 8: case 11: case 14:
                fMultiplier = fBuoyancyMultBody.uValue.f;
                break;
            case 6: case 7: case 9: case 10: case 12: case 13: case 15: case 16: case 24:
                fMultiplier = fBuoyancyMultExtremity.uValue.f;
                break;
            case 17: case 18: case 19: case 20: case 21: case 22: case 23:
                fMultiplier = 0.0f;
                break;
            }
        }
        else
        {
            fMultiplier = fBuoyancyMultBody.uValue.f;
        }
    }
    return fAverage * fMultiplier;
}

// GLOBAL PC1.2.1 0x00B37150 XB1.2.1 ? PC1.2 0x00B37150 PC1.1 0x00AF615C PC1.0 0x00ADD2E4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleStone;
// GLOBAL PC1.2.1 0x00B37158 XB1.2.1 ? PC1.2 0x00B37158 PC1.1 0x00AF6078 PC1.0 0x00ADD200 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleCloth;
// GLOBAL PC1.2.1 0x00B37160 XB1.2.1 ? PC1.2 0x00B37160 PC1.1 0x00AF6604 PC1.0 0x00ADD78C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleDirt;
// GLOBAL PC1.2.1 0x00B37168 XB1.2.1 ? PC1.2 0x00B37168 PC1.1 0x00AF6368 PC1.0 0x00ADD4F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleGlass;
// GLOBAL PC1.2.1 0x00B37170 XB1.2.1 ? PC1.2 0x00B37170 PC1.1 0x00AF64B0 PC1.0 0x00ADD638 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleGrass;
// GLOBAL PC1.2.1 0x00B37178 XB1.2.1 ? PC1.2 0x00B37178 PC1.1 0x00AF60FC PC1.0 0x00ADD284 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleMetal;
// GLOBAL PC1.2.1 0x00B37180 XB1.2.1 ? PC1.2 0x00B37180 PC1.1 0x00AF6488 PC1.0 0x00ADD610 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleOrganic;
// GLOBAL PC1.2.1 0x00B37188 XB1.2.1 ? PC1.2 0x00B37188 PC1.1 0x00AF65B0 PC1.0 0x00ADD738 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleSkin;
// GLOBAL PC1.2.1 0x00B37190 XB1.2.1 ? PC1.2 0x00B37190 PC1.1 0x00AF61F0 PC1.0 0x00ADD378 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleWater;
// GLOBAL PC1.2.1 0x00B37198 XB1.2.1 ? PC1.2 0x00B37198 PC1.1 0x00AF6684 PC1.0 0x00ADD80C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleWood;
// GLOBAL PC1.2.1 0x00B371A0 XB1.2.1 ? PC1.2 0x00B371A0 PC1.1 0x00AF6058 PC1.0 0x00ADD1E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleChain;
// GLOBAL PC1.2.1 0x00B371A8 XB1.2.1 ? PC1.2 0x00B371A8 PC1.1 0x00AF6288 PC1.0 0x00ADD410 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleSnow;

// Particle model path for a hit-effect kind; the kinds repeat every 15 entries.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005361B0 XB1.2.1 ? PC1.2 0x005360A0 PC1.1 0x0052ABD0 PC1.0 0x0052B140 XB1.0 ?.
const char* TESHavokUtilities::GetParticleFilenameForMaterial(MATERIAL_TYPE aemat)
{
    const char* pstring;
    switch (aemat) {
    case MT_STONE: case MT_HEAVYSTONE: case MT_STONESTAIRS: case MT_HEAVYSTONESTAIRS: pstring = sHitParticleStone.uValue.str; break;
    case MT_CLOTH: case MT_CLOTHSTAIRS: pstring = sHitParticleCloth.uValue.str; break;
    case MT_DIRT: case MT_DIRTSTAIRS: pstring = sHitParticleDirt.uValue.str; break;
    case MT_GLASS: case MT_GLASSSTAIRS: pstring = sHitParticleGlass.uValue.str; break;
    case MT_GRASS: case MT_GRASSSTAIRS: pstring = sHitParticleGrass.uValue.str; break;
    case MT_METAL: case MT_METALSTAIRS: pstring = sHitParticleMetal.uValue.str; break;
    case MT_ORGANIC: case MT_ORGANICSTAIRS: pstring = sHitParticleOrganic.uValue.str; break;
    case MT_SKIN: case MT_SKINSTAIRS: pstring = sHitParticleSkin.uValue.str; break;
    case MT_WATER: case MT_WATERSTAIRS: pstring = sHitParticleWater.uValue.str; break;
    case MT_WOOD: case MT_WOODSTAIRS: pstring = sHitParticleWood.uValue.str; break;
    case MT_HEAVYMETAL: case MT_HEAVYMETALSTAIRS: pstring = sHitParticleMetal.uValue.str; break;
    case MT_HEAVYWOOD: case MT_HEAVYWOODSTAIRS: pstring = sHitParticleWood.uValue.str; break;
    case MT_CHAIN: case MT_CHAINSTAIRS: pstring = sHitParticleChain.uValue.str; break;
    case MT_SNOW: case MT_SNOWSTAIRS: pstring = sHitParticleSnow.uValue.str; break;
    default: pstring = sHitParticleStone.uValue.str; break;
    }
    return pstring;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00536740 XB1.2.1 0x8228AFB8 PC1.2 0x00536630 PC1.1 0x0052B140 PC1.0 0x0052B6B0 XB1.0 ?.
void TESHavokUtilities::RemoveHavokFromSceneGraph(NiAVObject* apObject)
{
    if (!apObject)
        return;
    if (apObject->GetCollisionObject())
        apObject->SetCollisionObject(0);
    if (!apObject->IsNode())
        return;
    NiNode* node = (NiNode*)apObject;
    for (UInt32 ui = 0; ui < node->GetArrayCount(); ui++)
        TESHavokUtilities::RemoveHavokFromSceneGraph(node->GetAt(ui));
}
