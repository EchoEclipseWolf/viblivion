// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Atmosphere.cpp).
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
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SkyShader.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiFogProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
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
#include "Oblivion/BSFogProperty.h"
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
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Atmosphere.h"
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

// FUNCTION PC1.2.1 0x0053AE60 XB1.2.1 ? PC1.2 0x0053AED0 PC1.1 0x0052F8D0 PC1.0 0x0052FE70 XB1.0 ?.
Atmosphere::Atmosphere()
{
    spAtmosphere = 0;
    spSkyQuad = 0;
    spSkyQuadNode = 0;
    spFog = 0;
    bUpdateFogDistance = 1;
}

// FUNCTION PC1.2.1 0x0053AF60 XB1.2.1 0x8228F2F8 PC1.2 0x0053AFD0 PC1.1 0x0052F9C0 PC1.0 0x0052FF60 XB1.0 ?.
Atmosphere::~Atmosphere()
{
    spFog = 0;
    spAtmosphere = 0;
    spSkyQuad = 0;
    spSkyQuadNode = 0;
}

// FUNCTION PC1.2.1 0x0053B3D0 XB1.2.1 0x8228F298 PC1.2 0x0053B440 PC1.1 0x0052FDD0 PC1.0 0x00530380 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
NiRefObject* Atmosphere::GetAthmosphereGeo()
{
    return spAtmosphere;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
BSFogProperty* Atmosphere::GetFog()
{
    return spFog;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0095F870 XB1.2.1 ? PC1.2 F0x0053AEC0 PC1.1 F0x007B5FA0 PC1.0 0x005300C0 XB1.0 ?.
NiRefObject* Atmosphere::GetSkyQuadGeo()
{
    return spSkyQuad;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0053B3F0 XB1.2.1 0x8228F3D0 PC1.2 0x0053B460 PC1.1 0x0052FDF0 PC1.0 0x005303A0 XB1.0 ?.
void Atmosphere::Initialize(NiNode* apSkyRoot, BSFogProperty* apFog)
{
    SkyObject::Initialize(apSkyRoot);
    spRoot->SetName("Atmosphere Root");
    if (!BSShaderManager::bHDR)
    {
        spSkyQuad = *(const NiPointer<NiTriShape>*)&SkyShader::CreateSkyQuad();
        ((NiAVObject*)(NiTriShape*)(NiRefObject*)this->spSkyQuad)->SetName("Atmosphere Quad");
        ((NiAVObject*)(NiTriShape*)(NiRefObject*)this->spSkyQuad)->m_uFlags |= 2;
        NiAVObject* pFirst = ((NiNode*)Main::spWorldRoot)->GetAt(0);
        ((NiAVObject*)(NiTriShape*)(NiRefObject*)this->spSkyQuad)->SetTranslate(pFirst->GetTranslate());
        spSkyQuadNode = (NiNode*)new NiNode(0);
        ((NiNode*)(NiRefObject*)this->spSkyQuadNode)->SetName("Atmosphere Quad Node");
        ((NiNode*)(NiRefObject*)this->spSkyQuadNode)->m_uFlags |= 2;
        ((NiNode*)(NiRefObject*)this->spSkyQuadNode)->AttachChild((NiTriShape*)(NiRefObject*)this->spSkyQuad, false);
        spRoot->AttachChild((NiNode*)(NiRefObject*)this->spSkyQuadNode, false);
    }
    {
        BSStream stream;
        BSStringT<char> kPath;
        kPath.SPrintF("Meshes\\Sky\\Atmosphere.nif");
        NiAVObject* pMesh = 0;
        if (stream.Load(kPath.m_data, 0) && stream.GetObjectCount() == 1)
        {
            NiObject* pkTop = stream.GetObjectAt(0);
            if (pkTop)
            {
                if (pkTop->IsNode())
                    pMesh = ((NiNode*)pkTop)->GetAt(0);
                else if (NiRTTI::IsObjectOfRTTIType(&NiTriShape::ms_RTTI, pkTop))
                    pMesh = (NiAVObject*)pkTop;
            }
        }
        if (!pMesh)
        {
            Warning("Cannot load the atmosphere model.");
            return;
        }
        spAtmosphere = (NiTriShape*)pMesh;
        ((NiAVObject*)(NiRefObject*)this->spAtmosphere)->SetName("Atmosphere Mesh");
        ((NiAVObject*)(NiRefObject*)spAtmosphere)->m_uFlags |= 2;
        spRoot->AttachChild((NiAVObject*)(NiRefObject*)spAtmosphere, false);
    }
    spFog = apFog;
}

// Zeroes three floats.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0053B6D0 XB1.2.1 ? PC1.2 0x0053B740 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void __fastcall ZeroFloat3(float* apThis)
{
    apThis[0] = 0.0f;
    apThis[1] = 0.0f;
    apThis[2] = 0.0f;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0053B0E0 XB1.2.1 0x8228F6D8 PC1.2 0x0053B150 PC1.1 0x0052FB20 PC1.0 0x005300D0 XB1.0 ?.
void Atmosphere::Update(Sky* apSky, float afSecondsPassed)
{
    if (!apSky)
        return;
    SkyObject::Update(apSky, afSecondsPassed);
    if (apSky->GetMode() == 3 || apSky->GetMode() == 2)
    {
        if (!spAtmosphere)
            return;
        if (pPlayer && pPlayer->GetParentCell()
            && Main::spWorldRoot->GetFirstChildOutOfLine()->GetWorldTranslate()[2] < pPlayer->GetParentCell()->GetWaterHeight())
        {
            SkyShader::pSkyColor[0] = NiColorA(apSky->SkyColor[1].r, apSky->SkyColor[1].g, apSky->SkyColor[1].b, 1.0f);
            SkyShader::pSkyColor[1] = NiColorA(apSky->SkyColor[1].r, apSky->SkyColor[1].g, apSky->SkyColor[1].b, 1.0f);
            SkyShader::pSkyColor[2] = NiColorA(apSky->SkyColor[1].r, apSky->SkyColor[1].g, apSky->SkyColor[1].b, 1.0f);
        }
        else
        {
            SkyShader::pSkyColor[0] = NiColorA(apSky->SkyColor[8].r, apSky->SkyColor[8].g, apSky->SkyColor[8].b, 1.0f);
            SkyShader::pSkyColor[1] = NiColorA(apSky->SkyColor[7].r, apSky->SkyColor[7].g, apSky->SkyColor[7].b, 1.0f);
            SkyShader::pSkyColor[2] = NiColorA(apSky->SkyColor[0].r, apSky->SkyColor[0].g, apSky->SkyColor[0].b, 1.0f);
        }
    }
    if (spFog)
    {
        float* pfRange = apSky->fFogDistances;
        bool bSame = pfRange[1] > pfRange[0];
        spFog->SetFog(bSame);
        if (bUpdateFogDistance)
        {
            spFog->SetDistance(pfRange[0], pfRange[1]);
        }
        spFog->SetFogColor(apSky->SkyColor[1]);
    }
    if (!this->bUpdateFogDistance)
        return;
    float fFar = Main::spWorldRoot->GetFarDistance();
    NiCamera* pCamera = Main::spWorldRoot->GetCamera();
    if (!pCamera)
        return;
    {
        NiFrustum kfrustum = pCamera->GetViewFrustum();
        if (fFar != kfrustum.m_fFar)
        {
            kfrustum.m_fFar = fFar;
            pCamera->SetMaxFarNearRatio(fFar / kfrustum.m_fNear);
            pCamera->SetViewFrustum(kfrustum);
        }
    }
}
