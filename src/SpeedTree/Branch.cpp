// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/Branch.cpp).
///////////////////////////////////////////////////////////////////////  
//         Name: Branch.cpp
//
//  *** INTERACTIVE DATA VISUALIZATION (IDV) PROPRIETARY INFORMATION ***
//
//      Copyright (c) 2001-2004 IDV, Inc.
//      All Rights Reserved.
//
//      IDV, Inc.
//      1233 Washington St. Suite 610
//      Columbia, SC 29201
//      Voice: (803) 799-1699
//      Fax:   (803) 931-0320
//      Web:   http://www.idvinc.com
//
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Interactive Data Visualization and may not 
//  be copied or disclosed except in accordance with the terms of that 
//  agreement.

#include <algorithm>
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
#include <fstream>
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
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include "LibRandom_Source/IdvRandom.h"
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
#include "SpeedTree/BillboardLeaf.h"
#include "SpeedTree/StructsInfo.h"
#include "SpeedTree/Debug.h"
#include "SpeedTree/FileAccess.h"
#include "SpeedTree/FrondEngine.h"
#include "SpeedTree/IndexedGeometry.h"
#include "SpeedTree/LibSpline_Source/IdvSpline.h"
#include "SpeedTree/LightingEngine.h"
#include "SpeedTree/Random.h"
#include "SpeedTree/SpeedTreeRT.h"
#include "SpeedTree/TreeEngine.h"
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
#include "BSHavok/bhkUtilFunctions.h"
#include "TESShared/GlobalFunc.h"

// branch-related constants
// GLOBAL PC1.2.1 0x00B2B718 XB1.2.1 ? PC1.2 0x00B2F96C PC1.1 0x00AE83FC PC1.0 0x00AD2DEC XB1.0 ?. Name src: SpeedTreeRT 1.6.0
const CVec3 g_cOut(1.0f, 0.0f, 0.0f);
// GLOBAL PC1.2.1 0x00B2B724 XB1.2.1 ? PC1.2 0x00B2F978 PC1.1 0x00AE8408 PC1.0 0x00AD2DF8 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
const CVec3 g_cDown(0.0f, 0.0f, -1.0f);
// GLOBAL PC1.2.1 0x00B2B730 XB1.2.1 ? PC1.2 0x00B2F984 PC1.1 0x00AE8414 PC1.0 0x00AD2E04 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
const CVec3 g_cUp(0.0f, 0.0f, 1.0f);
const float c_fInverseOf90 = 1.0f / 90.0f;
const float c_fParentRadiusFactor = 0.85f;

// static variables
// INIT PC1.2.1 0x00A10CA0 XB1.2.1 ? PC1.2 0x00A0CA50 PC1.1 0x009EED30 PC1.0 0x009DD6E0 XB1.0 ?.
// DEST PC1.2.1 0x00A26F40 XB1.2.1 ? PC1.2 0x00A276E0 PC1.1 0x009FB620 PC1.0 0x009E9FB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B429EC XB1.2.1 ? PC1.2 0x00BA6A48 PC1.1 0x00B6DA6C PC1.0 0x00B53DDC XB1.0 ?. Name src: SpeedTreeRT 1.6.0
vector<int> CIdvBranch::m_vBlossoms;
// INIT PC1.2.1 0x00A10CB0 XB1.2.1 ? PC1.2 0x00A0CA60 PC1.1 0x009EED40 PC1.0 0x009DD6F0 XB1.0 ?.
// DEST PC1.2.1 0x00A26F80 XB1.2.1 ? PC1.2 0x00A27720 PC1.1 0x009FB660 PC1.0 0x009E9FF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B429CC XB1.2.1 ? PC1.2 0x00BA6A28 PC1.1 0x00B6DA48 PC1.0 0x00B53DB8 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
vector<int> CIdvBranch::m_vNonBlossoms;

// INIT PC1.2.1 0x00A10CC0 XB1.2.1 ? PC1.2 0x00A0CA70 PC1.1 0x009EED50 PC1.0 0x009DD700 XB1.0 ?.
// DEST PC1.2.1 0x00A26FC0 XB1.2.1 ? PC1.2 0x00A27760 PC1.1 0x009FB6A0 PC1.0 0x009EA030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B429DC XB1.2.1 ? PC1.2 0x00BA6A38 PC1.1 0x00B6DA58 PC1.0 0x00B53DC8 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
vector<const SIdvBranchInfo*> CIdvBranch::m_vBranchInfo;
// GLOBAL PC1.2.1 0x00B2B704 XB1.2.1 ? PC1.2 0x00B2F958 PC1.1 0x00AE83E8 PC1.0 0x00AD2DD8 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
bool CIdvBranch::m_bComputeLeaves = true;
// GLOBAL PC1.2.1 0x00B429B8 XB1.2.1 0x82A870AC PC1.2 0x00BA6A14 PC1.1 0x00B6DA24 PC1.0 0x00B53D94 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
SIdvLeafInfo* CIdvBranch::m_pLeafInfo = NULL;
// INIT PC1.2.1 0x00A10CD0 XB1.2.1 ? PC1.2 0x00A0CA80 PC1.1 0x009EED60 PC1.0 0x009DD710 XB1.0 ?.
// DEST PC1.2.1 0x00A27000 XB1.2.1 ? PC1.2 0x00A277A0 PC1.1 0x009FB6E0 PC1.0 0x009EA070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B429FC XB1.2.1 ? PC1.2 0x00BA6A58 PC1.1 0x00B6DA38 PC1.0 0x00B53DA8 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
vector<CBillboardLeaf*> CIdvBranch::m_vLocalLeaves;

// GLOBAL PC1.2.1 0x00B429BC XB1.2.1 ? PC1.2 0x00BA6A18 PC1.1 0x00B6DA28 PC1.0 0x00B53D98 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
CLightingEngine* CIdvBranch::m_pLightingEngine = NULL;
// INIT PC1.2.1 0x00A10CE0 XB1.2.1 ? PC1.2 0x00A0CA90 PC1.1 0x009EED70 PC1.0 0x009DD720 XB1.0 ?.
// DEST PC1.2.1 0x00A26F30 XB1.2.1 ? PC1.2 0x00A276D0 PC1.1 0x009FB610 PC1.0 0x009E9FA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B429C9 XB1.2.1 0x82A870BD PC1.2 0x00BA6A25 PC1.1 0x00B6DA68 PC1.0 0x00B53DD8 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
CIdvRandom CIdvBranch::m_cRandom;
// GLOBAL PC1.2.1 0x00B2B708 XB1.2.1 ? PC1.2 0x00B2F95C PC1.1 0x00AE83EC PC1.0 0x00AD2DDC XB1.0 ?. Name src: SpeedTreeRT 1.6.0
int CIdvBranch::m_nWeightLevel = 1;
// GLOBAL PC1.2.1 0x00B429C0 XB1.2.1 ? PC1.2 0x00BA6A1C PC1.1 0x00B6DA2C PC1.0 0x00B53D9C XB1.0 ?. Name src: SpeedTreeRT 1.6.0
int CIdvBranch::m_nRoundRobinWindLevel = 0;
// GLOBAL PC1.2.1 0x00B429C4 XB1.2.1 ? PC1.2 0x00BA6A20 PC1.1 0x00B6DA30 PC1.0 0x00B53DA0 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
CFrondEngine* CIdvBranch::m_pFrondEngine = NULL;

// GLOBAL PC1.2.1 0x00B429C8 XB1.2.1 ? PC1.2 0x00BA6A24 PC1.1 0x00B6DA34 PC1.0 0x00B53DA4 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
bool CIdvBranch::m_bPropagateFlexibility = false;

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::CIdvBranch definition
// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007915C0 XB1.2.1 ? PC1.2 0x00932EE0 PC1.1 0x009415C0 PC1.0 0x00941370 XB1.0 ?.
CIdvBranch::CIdvBranch(CIdvBranch* pParent) :
    m_pParent(pParent),
    m_fPercentOfParent(0.0f),
    m_pVertices(NULL),
    m_nVertexCount(-1),
    m_usCrossSectionSegments(0),
    m_nStartingOffset(-1),
    m_fVolume(0.0f),
    m_fFuzzyVolume(0.0f)
{
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::~CIdvBranch definition
// Args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00790D00 XB1.2.1 0x826A7090 PC1.2 0x00932980 PC1.1 0x00940C10 PC1.0 0x009409C0 XB1.0 ?.
CIdvBranch::~CIdvBranch( )
{
    delete[] m_pVertices;
    m_pVertices = NULL;
    for (unsigned int i = 0; i < m_vChildren.size( ); ++i)
    {
        delete m_vChildren[i].m_pBranch;
        m_vChildren[i].m_pBranch = NULL;
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::Compute definition
// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007925B0 XB1.2.1 0x826A86E0 PC1.2 0x00933E30 PC1.1 0x009424E0 PC1.0 0x00942290 XB1.0 ?.
void CIdvBranch::Compute(unsigned int nSeed,
                         float fSize,
                         int nLevel,
                         const CVec3& cBasePos,
                         float fPercentOfParent,
                         float fCombinedPercentOfParent,
                         const CRotTransform& cBaseTransform, 
                         const CVec3& cZAxis,
                         CIndexedGeometry* pBranchGeometry,
                         vector<CBillboardLeaf*>& vLeaves,
                         float fWindWeight,
                         int nWindGroup,
                         float fParentRadius)
{
    // find out if fronds instead of branches will be generated from this level
    bool bFrond = m_pFrondEngine->Enabled( ) && nLevel >= m_pFrondEngine->GetLevel( );

    // determine which wind group will be assigned to this branch (uses round-robin approach).
    // the wind group will be adjusted to fit into the specified wind matrix start and span
    // values after Compute()
    //static int s_nWindGroup = nWindGroup;
    if (nLevel == m_nWeightLevel)
        nWindGroup = m_nRoundRobinWindLevel++;

    // since level 0 only occurs once per tree, we use this condition to initialize
    // the blossom vectors used in creating the leaves
    if (nLevel == 0)
        BuildBlossomVectors( );

    // setup up the texture tiling parameters
    const SIdvBranchInfo& sInfo = *m_vBranchInfo[nLevel];
    if (!bFrond)
        m_nStartingOffset = pBranchGeometry->GetVertexCounter( ); // remember where this branch's geometry is stored in the branch geometry class
    m_fPercentOfParent = fPercentOfParent;

    // compute the flare entries
    if (!bFrond)
        ComputeFlareEntries(sInfo);

    // this branch was created from a parent - fPercentOfParent is the location
    // (from 0.0f to 1.0f) along the length of the parent where this branch was created.
    // the attributes that govern this branch start by looking at the parent's
    // attributes at the point of the child's creation.
    float fLength = sInfo.GetLength( )->Evaluate(fPercentOfParent) * fSize;
    float fSegmentLength = fLength / sInfo.m_nSegments;
    float fAzimuth = m_cRandom.GetUniform(-180.0f, 180.0f);
    float fStartAngle = sInfo.GetStartAngle( )->Evaluate(fPercentOfParent);
    float fGravity = sInfo.GetGravity( )->Evaluate(fPercentOfParent);
    float fRadius = sInfo.GetRadius( )->Evaluate(fPercentOfParent) * fSize;
    float fFlexibility = sInfo.GetFlexibility( )->Evaluate(fPercentOfParent);
    m_usCrossSectionSegments = static_cast<unsigned short>(sInfo.m_nCrossSectionSegments);

    // set tex coord tiling
    float fTileOffset = sInfo.m_bRandomTCoordOffset ? ((fAzimuth + 180.0f / 360.0f) + fPercentOfParent) : 0.0f;
    const CVec3 cTile(sInfo.m_bSTileAbsolute ? sInfo.m_fSTile : sInfo.m_fSTile * fRadius * c_fTwoPi,
                      sInfo.m_bTTileAbsolute ? sInfo.m_fTTile : sInfo.m_fTTile * (fLength / fSize),
                      (nSeed + m_vChildren.size( )) % 2 == 0 ? sInfo.m_fTwist : -sInfo.m_fTwist);

    // make sure radius of this child branch does not exceed radius at parent
    float fFirstRadius = fRadius * sInfo.GetRadiusScale( )->Evaluate(0.0f);
    if (fParentRadius > 0.0f &&
        fFirstRadius > fParentRadius * c_fParentRadiusFactor)
        fRadius = fFirstRadius = fParentRadius * c_fParentRadiusFactor;

    // setup geometry information, passing indices into pBranchGeometry
    m_nVertexCount = sInfo.m_nSegments + 1;
    if (m_nVertexCount >= 2)
    {
        m_pVertices = new SIdvBranchVertex[m_nVertexCount];

        if (!bFrond)
        {
            unsigned short nIndexCount = static_cast<unsigned short>((m_nVertexCount - 1) * (2 + 2 * (sInfo.m_nCrossSectionSegments + 1)));
            unsigned short* pBranchStrip = new unsigned short[nIndexCount];
            unsigned short nStart = pBranchGeometry->GetVertexCounter( );

            int nVertexIndex = 0, nIndex2 = 0;
            for (int i = 0; i < m_nVertexCount - 1; ++i)
            {
                int nLoopAround = nIndex2;
                for (int j = 0; j < sInfo.m_nCrossSectionSegments + 1; ++j)
                {
                    pBranchStrip[nVertexIndex++] = static_cast<unsigned short>(nStart + (sInfo.m_nCrossSectionSegments + 1) + nIndex2);
                    pBranchStrip[nVertexIndex++] = static_cast<unsigned short>(nStart + nIndex2);
                    nIndex2++;
                }
                // repeat this vertex so we can combine the multiple segments of one branch
                pBranchStrip[nVertexIndex++] = static_cast<unsigned short>(nStart + (sInfo.m_nCrossSectionSegments + 1) + nLoopAround);
                // repeat it again to counteract the clockwise vertex ordering that would result otherwise
                pBranchStrip[nVertexIndex++] = static_cast<unsigned short>(nStart + (sInfo.m_nCrossSectionSegments + 1) + nLoopAround);
            }
            pBranchGeometry->AddStrip(0, pBranchStrip, nIndexCount);
            pBranchGeometry->AdvanceStripCounter( );
        }

        // compute the first vertex of the branch - it's different than the
        // subsequent vertices.
        SIdvBranchVertex* pLastVertex = m_pVertices;
        pLastVertex->m_cPos = cBasePos;
        float fAzimuthDisturbance = sInfo.GetDisturbance( )->ScaledVariance(0.0f);
        float fPitchDisturbance = sInfo.GetDisturbance( )->ScaledVariance(0.0f);
        pLastVertex->m_cTrans = cBaseTransform;
        CVec3 cRotAxis = cBaseTransform * cZAxis;
        pLastVertex->m_cTrans.RotateAxis(fAzimuth, cRotAxis);
        pLastVertex->m_cTrans.RotateYZ(fStartAngle + fPitchDisturbance, fAzimuthDisturbance);
        pLastVertex->m_cDirection = g_cOut * pLastVertex->m_cTrans;
        pLastVertex->m_fRadius = fRadius * sInfo.GetRadiusScale( )->Evaluate(0.0f);
        float fVertexFlexibility = fFlexibility * (sInfo.GetFlexibilityScale( )->Evaluate(0.0f));

        // adjust first vertex for gravity effect
        float fGravityAngle(VecRad2Deg(pLastVertex->m_cDirection.AngleBetween(g_cDown)));
        float fFacingFactor(1.0f - c_fInverseOf90 * (NiAbs(90.0f - fGravityAngle)));
        CVec3 cAdjustmentAxis(pLastVertex->m_cDirection * g_cDown);
        cAdjustmentAxis.Normalize( );
        float fGravityProfile = -1.0f * ((sInfo.GetAngleProfile( )->Evaluate(0.0f) - 0.5f) * 2.0f); 
        CRotTransform cTransformAdjustment;
        cTransformAdjustment.RotateAxisFromIdentity(fGravityProfile * fGravity * fGravityAngle * fFacingFactor, cAdjustmentAxis);
        pLastVertex->m_cTrans = pLastVertex->m_cTrans * cTransformAdjustment;
        pLastVertex->m_cDirection = g_cOut * pLastVertex->m_cTrans;

        // not in the 1.6.0 SDK: the trunk records its base diameter and first-branch height
        if (pBranchGeometry && nLevel == 0)
            pBranchGeometry->SetTrunkDimensions(pLastVertex->m_fRadius * 2.0f, sInfo.m_fFirstBranch * fLength);

        // build the cross section associated with this first vertex
        float fCrossSectionWeight = fWindWeight;
        if (nLevel <= m_nWeightLevel)
            fCrossSectionWeight = pLastVertex->m_fWindWeight = ComputeVertexWeight(nLevel, 0.0f, fVertexFlexibility);
        else if (m_bPropagateFlexibility)
            fCrossSectionWeight = pLastVertex->m_fWindWeight = ComputeHighLevelVertexWeight(fWindWeight, fVertexFlexibility);

        if (!bFrond)
        {
            // regular branch geometry
            BuildCrossSection(pLastVertex, 0.0f, nLevel ? fCombinedPercentOfParent : 0.0f, m_usCrossSectionSegments, pBranchGeometry, cTile, fCrossSectionWeight, nWindGroup, fTileOffset, nLevel);
        }
        else
        {
            // start a new frond and add a vertex
            m_pFrondEngine->StartGuide( );
            m_pFrondEngine->AddGuideVertex(pLastVertex->m_cPos, pLastVertex->m_cTrans, fCrossSectionWeight, nWindGroup);
        }

        float fRunningLength = 0.0f;
        m_pVertices[0].m_fRunningLength = 0.0f;
        // calculate the rest of the branch's vertices
		int i;
        for (i = 1; i < m_nVertexCount; ++i)
        {
            SIdvBranchVertex* pVertex = m_pVertices + i;

            // calculate how far along the branch's length we are
            float fLinearProgress = i / static_cast<float>(m_nVertexCount - 1);
            float fProgress = powf(fLinearProgress, sInfo.m_fSegmentPackingExponent);
            fSegmentLength = (fProgress * fLength) - fRunningLength;

            // evaluate radius and flexibility
            pVertex->m_fRadius = fRadius * sInfo.GetRadiusScale( )->Evaluate(fProgress);
            float fLocalVertexFlexibility = fFlexibility * (sInfo.GetFlexibilityScale( )->Evaluate(fProgress));

            // adjust growth direction, taking disturbance into account
            pVertex->m_cTrans = pLastVertex->m_cTrans;
            pVertex->m_cDirection = g_cOut * pVertex->m_cTrans;

            // adjust for gravity effect
            float fLocalGravityAngle = VecRad2Deg(pVertex->m_cDirection.AngleBetween(g_cDown));
            float fLocalFacingFactor = (1.0f - c_fInverseOf90 * (fabsf(90.0f - fLocalGravityAngle)));
            CVec3 cThisAdjustmentAxis(pVertex->m_cDirection * g_cDown);
            cThisAdjustmentAxis.Normalize( );
            float fLocalGravityProfile = -1.0f * ((sInfo.GetAngleProfile( )->Evaluate(fProgress) - 0.5f) * 2.0f);
            cTransformAdjustment.RotateAxisFromIdentity(fLocalGravityProfile * fGravity * fLocalGravityAngle * fLocalFacingFactor, cThisAdjustmentAxis);
            pVertex->m_cTrans = pVertex->m_cTrans * cTransformAdjustment;

            // keep the branch from being perfectly straight
            float fLocalAzimuthDisturbance = sInfo.GetDisturbance( )->ScaledVariance(fProgress);
            float fLocalPitchDisturbance = sInfo.GetDisturbance( )->ScaledVariance(fProgress);
            pVertex->m_cTrans.RotateYZ(fLocalPitchDisturbance, fLocalAzimuthDisturbance);
            pVertex->m_cDirection = g_cOut * pVertex->m_cTrans;

            // apply final vertex position
            pVertex->m_cPos = pLastVertex ? pLastVertex->m_cPos + (pLastVertex->m_cDirection * fSegmentLength) : cBasePos;

            // pass geometry data into the pBranchGeometry class via BuildCrossSection()
            float fLocalCrossSectionWeight = fWindWeight;
            if (nLevel <= m_nWeightLevel)
                fLocalCrossSectionWeight = pVertex->m_fWindWeight = ComputeVertexWeight(nLevel, fProgress, fLocalVertexFlexibility);
            else if (m_bPropagateFlexibility)
                fLocalCrossSectionWeight = pVertex->m_fWindWeight = ComputeHighLevelVertexWeight(fWindWeight, fLocalVertexFlexibility);

            if (!bFrond)
            {
                // regular branch geometry
                BuildCrossSection(pVertex, fProgress, !nLevel ? (sInfo.m_fFirstBranch > fProgress ? 1.0f : sInfo.m_fFirstBranch * -1.0f / (1.0f - sInfo.m_fFirstBranch)) : fCombinedPercentOfParent,
                                  m_usCrossSectionSegments, pBranchGeometry, cTile, fLocalCrossSectionWeight, nWindGroup, fTileOffset, nLevel);
            }
            else
            {
                // frond geometry
                m_pFrondEngine->AddGuideVertex(pVertex->m_cPos, pVertex->m_cTrans, fLocalCrossSectionWeight, nWindGroup);
            }

            pLastVertex = pVertex;
            fRunningLength += fSegmentLength;
            m_pVertices[i].m_fRunningLength = fRunningLength;
        }

        if (bFrond)
        {
            m_pFrondEngine->EndGuide(fFirstRadius);
        }
        else
        {
            pBranchGeometry->SetVertexCounter(static_cast<unsigned short>(m_nStartingOffset));
            ComputeBranchNormals(pBranchGeometry, m_usCrossSectionSegments);
        }

        // this branch's geometry is complete, now determine the number of children - 
        // children can be additional branches or "buds" that contain no actual geometry
        // but are used as placeholders for leaf clusters
        int nNumChildBranches = static_cast<int>((sInfo.m_fFrequency / fSize) * fLength);

        ++nLevel; // level 0 = trunk, level 1 = trunk's immediate children, etc.

        // bChildrenAreBuds tells us if buds will be created from this branch
        bool bChildrenAreBuds = nLevel >= static_cast<int>(m_vBranchInfo.size( ) - 1);
        if (!bChildrenAreBuds || m_bComputeLeaves)
        {
            for (i = 0; i < nNumChildBranches; ++i)
            {
                SIdvBranch sBranch;

                // the random number generator is reseeded here in order to make EstimateCompute give
                // exact predictions of the size of the tree.  it is only reseeded for normal branches
                // and not buds because it is a relatively expensive operation
                if (!bChildrenAreBuds)
                {
                    nSeed += 3;
                    m_cRandom.Reseed(nSeed);
                }

                // make sure that at least one branch (the first one) grows near the end of the parent.
                // trust us, this makes for better looking trees.
                float fPercent = 0.0f;
                if (!bChildrenAreBuds && i == 0)
                    fPercent = m_cRandom.GetUniform(VecInterpolate(sInfo.m_fFirstBranch, sInfo.m_fLastBranch, 0.85f), VecInterpolate(sInfo.m_fFirstBranch, sInfo.m_fLastBranch, 0.95f));
                else
                    fPercent = m_cRandom.GetUniform(sInfo.m_fFirstBranch, sInfo.m_fLastBranch);

                // find out which of the parent's vertexes the child is created between
                FillBranch(sBranch, fPercent * fLength);

                // what's the vertex weight where the child will be spawned?
                float fWeightAtChild = fWindWeight;
                if (nLevel - 1 == m_nWeightLevel || m_bPropagateFlexibility)
                    fWeightAtChild = VecInterpolate(m_pVertices[sBranch.m_nPreVertexIndex].m_fWindWeight, m_pVertices[sBranch.m_nPreVertexIndex + 1].m_fWindWeight, sBranch.m_fPercent);

                // another reseeding operation (for predictability in EstimateCompute)
                if (!bChildrenAreBuds)
                {
                    m_cRandom.Reseed(nSeed);
                    (void) m_cRandom.GetUniform(0.0f, 100.0f);
                }

                // allocate child CIdvBranch 
                CVec3 cPos = VecInterpolate(m_pVertices[sBranch.m_nPreVertexIndex].m_cPos, m_pVertices[sBranch.m_nPreVertexIndex + 1].m_cPos, sBranch.m_fPercent);
                float fProfilePercent = 1.0f;
                if (sInfo.m_fLastBranch != sInfo.m_fFirstBranch)
                    fProfilePercent = (fPercent - sInfo.m_fFirstBranch) / (sInfo.m_fLastBranch - sInfo.m_fFirstBranch);
                if (bChildrenAreBuds)
                {
                    // create the bud and possibly the leaf
                    ComputeBud(this, fSize, nLevel, cPos, fProfilePercent, m_pVertices[sBranch.m_nPreVertexIndex].m_cTrans, m_pVertices[sBranch.m_nPreVertexIndex].m_cDirection, vLeaves, fWeightAtChild, nWindGroup);
                }
                else
                {
                    // make a new child branch and recusively call CIdvBranch::Compute()
                    float fRadiusOfParentAtBranch = VecInterpolate(m_pVertices[sBranch.m_nPreVertexIndex].m_fRadius, m_pVertices[sBranch.m_nPreVertexIndex + 1].m_fRadius, sBranch.m_fPercent);
                    sBranch.m_pBranch = new CIdvBranch(this);
                    float fcombined = fCombinedPercentOfParent + (1.0f - fCombinedPercentOfParent) * fProfilePercent;
                    if (nLevel <= 1)
                        fcombined = fcombined * fcombined;
                    sBranch.m_pBranch->Compute(nSeed, fSize, nLevel, cPos, fProfilePercent, fcombined, m_pVertices[sBranch.m_nPreVertexIndex].m_cTrans, m_pVertices[sBranch.m_nPreVertexIndex].m_cDirection, pBranchGeometry, vLeaves, fWeightAtChild, nWindGroup, fRadiusOfParentAtBranch);

                    if (!m_pFrondEngine->Enabled( ) || (nLevel < m_pFrondEngine->GetLevel( )))
                    {
                        m_vChildren.push_back(sBranch);
                    }
                    else
                    {
                        delete sBranch.m_pBranch;
                        sBranch.m_pBranch = NULL;
                    }
                }
            }
        }

        if (bChildrenAreBuds)
            m_vLocalLeaves.clear( );
        ComputeVolume( );
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::ComputeBud definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
// FUNCTION PC1.2.1 0x007920A0 XB1.2.1 0x826A8270 PC1.2 0x00933920 PC1.1 0x00942010 PC1.0 0x00941DC0 XB1.0 ?.
void CIdvBranch::ComputeBud(const CIdvBranch* pParent,
                            float fSize,
                            int nLevel,
                            const CVec3& cBasePos,
                            float fPercentOfParent,
                            const CRotTransform& cBaseTransform, 
                            const CVec3& cZAxis,
                            vector<CBillboardLeaf*>& vLeaves,
                            float fWindWeight, 
                            int nWindGroup) const
{
    const SIdvBranchInfo& sInfo = *m_vBranchInfo[nLevel];
    const float c_fStartAngle = 60.0f;

    // always need 2 vertices for a bud - one on the parent branch and another for the leaf location
    const int c_nBudVertexCount = 2;
    SIdvBranchVertex acVertices[c_nBudVertexCount];

    float fLength = sInfo.GetLength( )->Evaluate(fPercentOfParent) * fSize;
    float fSegmentLength = fLength / sInfo.m_nSegments > 0.01 ? fLength / sInfo.m_nSegments : 0.01;
    float fAzimuth = m_cRandom.GetUniform(-180.0f, 180.0f);
    CVec3 cRotAxis = cBaseTransform * cZAxis;

    // compute position and orientation of first vertex
    SIdvBranchVertex *pFirstVertex = acVertices + 0;
    pFirstVertex->m_cPos = cBasePos;
    pFirstVertex->m_cTrans = cBaseTransform;
    pFirstVertex->m_cTrans.RotateAxis(fAzimuth, cRotAxis);
    pFirstVertex->m_cTrans.RotateY(c_fStartAngle);
    pFirstVertex->m_cDirection = g_cOut * pFirstVertex->m_cTrans;

    // compute leaf vertex
    SIdvBranchVertex *pVertex = acVertices + 1;
    pVertex->m_cPos = pFirstVertex->m_cPos + (pFirstVertex->m_cDirection * fSegmentLength);

    // compute geometric normal of leaf
    CVec3 cNormal = acVertices[1].m_cPos - acVertices[0].m_cPos;
    cNormal.Normalize( );

    // compute the general direction the parent branch was growing
    CVec3 cParentDir;
    if (pParent == NULL || pParent->m_nVertexCount == 0)
        cParentDir = cNormal;
    else
    {
        CVec3 cBase = pParent->m_pVertices[0].m_cPos;

        // back up to the dimming level if necessary
        if (m_pLeafInfo->m_nBlossomLevel != 0)
        {
            int nLevels = 0;
            const CIdvBranch* pBranch = pParent;

            while (pBranch && nLevels < m_pLeafInfo->m_nBlossomLevel)
            {
                pBranch = pBranch->GetParent( );
                nLevels++;
            }
            if (pBranch)
                cBase = pBranch->m_pVertices[0].m_cPos;
        }

        cParentDir = acVertices[1].m_cPos - cBase;
    }
    cParentDir.Normalize( );

    // attempt to grow leaf based on this bud's parameters
    MakeLeaf(acVertices[c_nBudVertexCount - 1].m_cPos,
             fPercentOfParent,
             this,
             cNormal,
             cParentDir,
             fWindWeight,
             nWindGroup,
             vLeaves);
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::ComputeLod definition
//
//  Each of the discrete branch LOD's share the same vertex table.  A lower
//  LOD of the branch structure simply drops some of the lower-volume branches.
//  ComputeLod() assigns the new indexes for the requested LOD.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CIdvBranch::ComputeLod(int nDiscreteLodLevel, CIndexedGeometry* pGeometry) const
{
    // new cross section count
    if (m_usCrossSectionSegments >= 2)
    {
        int nTargetCrossSection = m_usCrossSectionSegments;
        float fCrossSectionStep = !nTargetCrossSection ? 1.0f : float(m_usCrossSectionSegments) / nTargetCrossSection;

        // new vertex count
        int nTargetVertexCount = m_nVertexCount;

        int nIndexCount = (nTargetVertexCount - 1) * (2 + 2 * (nTargetCrossSection + 1));
        unsigned short* pStrip = new unsigned short[nIndexCount];

        pGeometry->AddStrip(static_cast<unsigned short>(nDiscreteLodLevel), pStrip, static_cast<unsigned short>(nIndexCount));

        int nInterleavedIndex = 0;
        float fCrossSectionIndex = 0.0f;
		int i;
        for (i = 0; i < nTargetVertexCount - 1; ++i)
        {
            int nLoopAround = int(fCrossSectionIndex);

            // first vertex in cross section
            pStrip[nInterleavedIndex++] = static_cast<unsigned short>(m_nStartingOffset + (m_usCrossSectionSegments + 1) + int(fCrossSectionIndex));
            pStrip[nInterleavedIndex++] = static_cast<unsigned short>(m_nStartingOffset + int(fCrossSectionIndex));
            fCrossSectionIndex += fCrossSectionStep;

            // we use crosssection + 1 because we must loop around and include the first point again (tex coords)
            for (int j = 1; j < nTargetCrossSection; ++j)
            {
                pStrip[nInterleavedIndex++] = static_cast<unsigned short>(m_nStartingOffset + (m_usCrossSectionSegments + 1) + int(fCrossSectionIndex));
                pStrip[nInterleavedIndex++] = static_cast<unsigned short>(m_nStartingOffset + int(fCrossSectionIndex));
                fCrossSectionIndex += fCrossSectionStep;
            }

            // last vertex in cross section
            pStrip[nInterleavedIndex++] = static_cast<unsigned short>(m_nStartingOffset + (m_usCrossSectionSegments + 1) + nLoopAround + m_usCrossSectionSegments);
            pStrip[nInterleavedIndex++] = static_cast<unsigned short>(m_nStartingOffset + nLoopAround + m_usCrossSectionSegments);

            // get ready for next cross section
            fCrossSectionIndex = static_cast<float>(nLoopAround + (m_usCrossSectionSegments + 1));

            // repeat this vertex so we can combine the multiple segments of one branch
            pStrip[nInterleavedIndex++] = static_cast<unsigned short>(m_nStartingOffset + (m_usCrossSectionSegments + 1) + nLoopAround);
            // repeat it again to counteract the clockwise vertex ordering that would result otherwise
            pStrip[nInterleavedIndex++] = static_cast<unsigned short>(m_nStartingOffset + (m_usCrossSectionSegments + 1) + nLoopAround);
        }
        pGeometry->AdvanceStripCounter( );
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::BuildBranchVector definition
//
//  This is a convenience function that builds a linear vector from the
//  branch tree structure.

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007917E0 XB1.2.1 0x826A78C0 PC1.2 0x00933060 PC1.1 0x00941780 PC1.0 0x00941530 XB1.0 ?.
void CIdvBranch::BuildBranchVector(vector<CIdvBranch*>& vAllBranches)
{
    vAllBranches.push_back(this);

    for (unsigned int i = 0; i < m_vChildren.size( ); ++i)
        m_vChildren[i].m_pBranch->BuildBranchVector(vAllBranches);
}

///////////////////////////////////////////////////////////////////////  
//  class CBranchVolumeSorter definition
//
//  Function object used to sort the branches by volume.

// Type location src: FNV PDB.
// CLASS CBranchVolumeSorter. Name src: SpeedTreeRT 1.6.0
class CBranchVolumeSorter
{
public:
    bool operator()(const CIdvBranch* pLeft, const CIdvBranch* pRight)
    {
        return (pLeft->GetFuzzyVolume( ) > pRight->GetFuzzyVolume( ));
    }
};

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::SortBranchVector definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00791410 XB1.2.1 0x826A7628 PC1.2 0x00932DE0 PC1.1 0x009414B0 PC1.0 0x00941260 XB1.0 ?.
void CIdvBranch::SortBranchVector(vector<CIdvBranch*>& vAllBranches)
{
    sort(vAllBranches.begin( ), vAllBranches.end( ), CBranchVolumeSorter( ));
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::Parse definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CIdvBranch::Parse(CTreeFileAccess& cFile)
{
    ClearBranchInfo( );

    int nSize = cFile.ParseToken( );
    for (int i = 0; i < nSize; ++i)
    {
        SIdvBranchInfo sInfo;
        int nToken = cFile.ParseToken( );
        if (nToken != File_BeginBranchLevel)
            throw(IdvFileError("malformed branch data"));

        nToken = cFile.ParseToken( );
        do
        {
            switch (nToken)
            {
                case File_Branch_Disturbance:
                    sInfo.SetDisturbance(cFile.ParseBranchParameter( ));
                    break;
                case File_Branch_EndAngle:
                    sInfo.SetGravity(cFile.ParseBranchParameter( ));
                    break;
                case File_Branch_Flexibility:
                    sInfo.SetFlexibility(cFile.ParseBranchParameter( ));
                    break;
                case File_Branch_FlexibilityScale:
                    sInfo.SetFlexibilityScale(cFile.ParseBranchParameter( ));
                    break;
                case File_Branch_Length:
                    sInfo.SetLength(cFile.ParseBranchParameter( ));
                    break;
                case File_Branch_Radius:
                    sInfo.SetRadius(cFile.ParseBranchParameter( ));
                    break;
                case File_Branch_RadiusScale:
                    sInfo.SetRadiusScale(cFile.ParseBranchParameter( ));
                    break;
                case File_Branch_StartAngle:
                    sInfo.SetStartAngle(cFile.ParseBranchParameter( ));
                    break;
                case File_Branch_CrossSectionSegments:
                    sInfo.m_nCrossSectionSegments = cFile.ParseInt( );
                    break;
                case File_Branch_Segments:
                    sInfo.m_nSegments = cFile.ParseInt( );
                    break;
                case File_Branch_FirstBranch:
                    sInfo.m_fFirstBranch = cFile.ParseFloat( );
                    break;
                case File_Branch_LastBranch:
                    sInfo.m_fLastBranch = cFile.ParseFloat( );
                    break;
                case File_Branch_Frequency:
                    sInfo.m_fFrequency = cFile.ParseFloat( );
                    break;
                case File_Branch_STile:
                    sInfo.m_fSTile = cFile.ParseFloat( );
                    break;
                case File_Branch_TTile:
                    sInfo.m_fTTile = cFile.ParseFloat( );
                    break;
                case File_Branch_STileAbsolute:
                    sInfo.m_bSTileAbsolute = cFile.ParseBool( );
                    break;
                case File_Branch_TTileAbsolute:
                    sInfo.m_bTTileAbsolute = cFile.ParseBool( );
                    break;
                default:
                    throw(IdvFileError("malformed general branch information"));
            }
            nToken = cFile.ParseToken( );
        } while (nToken != File_EndBranchLevel);
    }

    int nToken = cFile.ParseToken( );
    if (nToken != File_EndBranchInfo)
        throw(IdvFileError("malformed branch data"));
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::BuildBlossomVectors definition
//
//  Each leaf texture's index is added either to m_vBlossoms or
//  m_vNonBlossoms.  Each texture index also has a mirror that is the
//  same texture with the s coordinates mirrored.

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00791870 XB1.2.1 0x826A7978 PC1.2 0x009330F0 PC1.1 0x00941810 PC1.0 0x009415C0 XB1.0 ?.
void CIdvBranch::BuildBlossomVectors(void)
{
    m_vBlossoms.clear( );
    m_vNonBlossoms.clear( );

    for (unsigned int i = 0; i < m_pLeafInfo->m_vLeafTextures.size( ); ++i)
        if (m_pLeafInfo->m_vLeafTextures[i].m_bBlossom)
        {
            m_vBlossoms.push_back(i * 2);
            m_vBlossoms.push_back(i * 2 + 1);
        }
        else
        {
            m_vNonBlossoms.push_back(i * 2);
            m_vNonBlossoms.push_back(i * 2 + 1);
        }
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::IsBlossom definition
//
//  Uses the parameters specified in SpeedTreeCAD to determine if position
//  fPercentOfParent on branch pParent will result in a blossom.

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078F600 XB1.2.1 0x826A57F0 PC1.2 0x009313A0 PC1.1 0x0093FAC0 PC1.0 0x0093F960 XB1.0 ?.
bool CIdvBranch::IsBlossom(const CIdvBranch* pParent, float fPercentOfParent) const
{
    bool bIsBlossom = false;

    float fTestPercent = fPercentOfParent;
    if (!m_pLeafInfo->m_nBlossomLevel)
    {
        // blossoms are created at the branch level m_pLeafInfo->m_nBlossomLevel - pBranch
        // is advanced to the correct level

        int nLevels = 1; // "this" is already pointing to the parent of the bud so start one level up

        const CIdvBranch* pBranch = pParent;
        while (pBranch &&
               pBranch->GetParent( ) &&
               nLevels < m_pLeafInfo->m_nBlossomLevel)
        {
            pBranch = pBranch->GetParent( );
            nLevels++;
        }

        if (pBranch)
            fTestPercent = pBranch->GetPercentOfParent( );
    }

    // random numbers are used because not every leaf should be a blossom - the weighting
    // of which is specified by the user in SpeedTreeCAD
    if (fTestPercent > m_pLeafInfo->m_fBlossomDistance &&
        m_cRandom.GetUniform(0.0f, 1.0f) <= m_pLeafInfo->m_fBlossomWeighting)
        bIsBlossom = true;

    return bIsBlossom;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::MakeLeaf definition
// Name & args src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007919D0 XB1.2.1 0x826A7AF0 PC1.2 0x00933250 PC1.1 0x00941A20 PC1.0 0x009417D0 XB1.0 ?.
void CIdvBranch::MakeLeaf(const CVec3& cPos,
                          float fPercent,
                          const CIdvBranch* pParent,
                          const CVec3& cNormal,
                          const CVec3& cParentDir,
                          float fWindWeight,
                          int nWindGroup,
                          vector<CBillboardLeaf*>& vLeaves) const
{
    // are there any leaf textures to use?
    if (!m_pLeafInfo->m_vLeafTextures.empty( ))
    {
        int nTextureIndex = 0;

        // determine if this leaf will be a blossom
        bool bIsBlossom = m_vBlossoms.empty( ) ? false : IsBlossom(pParent, fPercent);
        if (bIsBlossom)
        {
            // randomly pick which blossom it will be based on the m_vBlossoms vector
            unsigned int nIndex = 0;
            if (m_vBlossoms.size( ) > 1)
                nIndex = static_cast<unsigned int>(m_cRandom.GetUniform(0.0, 100000.0)) % m_vBlossoms.size( );
            nTextureIndex = m_vBlossoms[nIndex];
        }
        else
        {
            // randomly pick which non-blossom texture will be used
            unsigned int nIndex = 0;
            if (m_vNonBlossoms.size( ) > 1)
            {
                float fRandom = m_cRandom.GetUniform(0.0, 1000000.0);
                nIndex = static_cast<unsigned int>(fRandom) % m_vNonBlossoms.size( );
                nTextureIndex = m_vNonBlossoms[nIndex];
            }
            else if (m_vNonBlossoms.empty( ))
                return;
            else
                nTextureIndex = m_vNonBlossoms[0];
        }

        // test to see if the leaf will be too crowded
        bool bValid = true;
        switch (m_pLeafInfo->m_eCollisionType)
        {
        case SIdvLeafInfo::NONE:    // no leaf will ever be crowded
            break;
        case SIdvLeafInfo::BRANCH:  // test only against leaves that are spawned from a common branch
            bValid = RoomForLeaf(cPos, nTextureIndex / 2, m_vLocalLeaves);
            break;
        case SIdvLeafInfo::TREE:    // test against all leaves in the tree
            bValid = RoomForLeaf(cPos, nTextureIndex / 2, vLeaves);
            break;
        default:
            st_assert("invalid case in switch in CIdvBranch::MakeLeaf()");
            break;
        }

        if (bValid)
        {
            float fColorScale = 1.0f;

            // if dimming is enabled, modify the color scalar to darken it an appropriate amount.
            // m_nBlossomLevel is also used as the dimming level
            float fDimPercent = fPercent;
            if (m_pLeafInfo->m_bDimming)
            {
                float fCumulativePercent = LeafVertexColorHelp(pParent);
                fDimPercent = (1.0f - fCumulativePercent) * fPercent + fCumulativePercent;
                fDimPercent = fDimPercent * fDimPercent * fDimPercent;

                fColorScale = VecInterpolate(fDimPercent, 1.0f, 1.0f - m_pLeafInfo->m_fDimmingScalar);
            }

            // actually make the leaf now
            //lint -esym(429,pLeaf)  { pLeaf is not freed or returned from MakeLeaf(), but it is stored in vLeaves for later deletion }
            CBillboardLeaf* pLeaf = new CBillboardLeaf(cPos, short(255.0f * fColorScale), 
                static_cast<int>(m_cRandom.GetUniform(0.0, 10000.0)) % m_pLeafInfo->m_nNumRockingGroups, fWindWeight, nWindGroup);
            vLeaves.push_back(pLeaf);
            if (m_pLeafInfo->m_eCollisionType == SIdvLeafInfo::BRANCH)
                m_vLocalLeaves.push_back(pLeaf);

            const SIdvLeafTexture& sTexture = m_pLeafInfo->m_vLeafTextures[nTextureIndex / 2];
            pLeaf->SetTextureIndex(nTextureIndex);

            // let the color variance perturb the leaf normal (for dynamic lighting)
            CVec3 cAdjustedNormal;
            if (cNormal.Magnitude( ) < 0.0001)
                cAdjustedNormal = cParentDir;
            else
                cAdjustedNormal = VecInterpolate(cParentDir, cNormal, sTexture.m_fColorVariance);
            cAdjustedNormal.Normalize( );

            pLeaf->SetNormal(cAdjustedNormal);

            // bump mapping
            CVec3 cTangent = cAdjustedNormal;
            pLeaf->SetTangent(cTangent);

            CVec3 cBinormal = cTangent * cAdjustedNormal;
            cBinormal.Normalize( );
            pLeaf->SetBinormal(cBinormal);

            // directly adjust the color (for static lighting)
            float fOffset = m_cRandom.GetUniform(-sTexture.m_fColorVariance, sTexture.m_fColorVariance);
            CVec3 cColor(sTexture.m_cColor[0] + fOffset, sTexture.m_cColor[1] + fOffset, sTexture.m_cColor[2] + fOffset);
            pLeaf->SetColor(cColor);
        }
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::LeafVertexColorHelp definition
// Name src: SpeedTreeRT 1.6.0. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0078FA00 XB1.2.1 0x826A5BF8 PC1.2 0x009317A0 PC1.1 0x0093FE30 PC1.0 0x0093FCD0 XB1.0 ?.
float CIdvBranch::LeafVertexColorHelp(const CIdvBranch* apBranch)
{
    if (apBranch && apBranch->GetParent())
    {
        float fstart = LeafVertexColorHelp(apBranch->GetParent());
        return fstart + (1.0f - fstart) * apBranch->m_fPercentOfParent;
    }
    return 0.0f;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::RoomForLeaf definition
//
//  This function checks against the leaves in the vLeaves vector to see if
//  the leaf at position cPos will be too crowded.

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078FD30 XB1.2.1 0x826A5E70 PC1.2 0x00931A10 PC1.1 0x00940870 PC1.0 0x00940680 XB1.0 ?.
bool CIdvBranch::RoomForLeaf(const CVec3& cPos, int nTextureIndex, const vector<CBillboardLeaf*>& vLeaves) const
{
    bool bIsRoom = true;

    if (!m_pLeafInfo->m_vLeafTextures.empty( ))
    {
        // get the larger of the width and height of the leaf
        const SIdvLeafTexture& sTexture = m_pLeafInfo->m_vLeafTextures[nTextureIndex];
        float fLargerSide = sTexture.m_cSizeUsed[0] > sTexture.m_cSizeUsed[1] ? sTexture.m_cSizeUsed[0] : sTexture.m_cSizeUsed[1];

        // adjust the size by the spacing tolerance (allows adjustment of leaf density)
        fLargerSide *= m_pLeafInfo->m_fSpacingTolerance;
        for (unsigned int i = 0; i < vLeaves.size( ) && bIsRoom; ++i)
        {
            const CVec3& cOther = vLeaves[i]->GetPosition( );
            if ( ((cPos[0] < cOther[0] + fLargerSide) && (cPos[0] > cOther[0] - fLargerSide)) &&
                 ((cPos[1] < cOther[1] + fLargerSide) && (cPos[1] > cOther[1] - fLargerSide)) &&
                 ((cPos[2] < cOther[2] + fLargerSide) && (cPos[2] > cOther[2] - fLargerSide)) )
                 bIsRoom = false;
        }
    }
    else
        bIsRoom = false;

    return bIsRoom;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::BuildCrossSection definition
//
//  This function "skins" the branch at pVertex.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0078FEB0 XB1.2.1 0x826A6008 PC1.2 0x00931B90 PC1.1 0x00940340 PC1.0 0x00940180 XB1.0 ?.
void CIdvBranch::BuildCrossSection(const SIdvBranchVertex* pVertex,
                                   float fBranchProgress, 
                                   float fCombinedBranchProgress,
                                   int nSegments, 
                                   CIndexedGeometry* pBranchGeometry, 
                                   const CVec3& cTile, 
                                   float fWindWeight, 
                                   int nWindGroup,
                                   float fTileOffset,
                                   int nLevel) const
{
    float fProgress = 0.0f;
    const float fProgressInc = 1.0f / nSegments;

    // not in the 1.6.0 SDK: branch vertices are darkened like dimmed leaves; fDimmingOffset remaps
    // fBranchProgress (the trunk is dimmed quadratically)
    float fcolorVal;
    if (m_pLeafInfo)
    {
        float fDimPercent = fCombinedBranchProgress + (1.0f - fCombinedBranchProgress) * fBranchProgress;
        if (nLevel == 0)
            fDimPercent = fDimPercent * fDimPercent;
        fcolorVal = m_pLeafInfo->m_fBranchDimmingScalar * fDimPercent + (1.0f - m_pLeafInfo->m_fBranchDimmingScalar);
    }
    else
        fcolorVal = 1.0f;
    float afColor[4];
    afColor[0] = afColor[1] = afColor[2] = fcolorVal;
    afColor[3] = 1.0f;
    for (int i = 0; i <= nSegments; ++i)
    {
        float fAngle = c_fTwoPi * fProgress;

        // compute and add tex coords
        float afTexCoords[2];
        afTexCoords[0] = fProgress * cTile[0];
        // twist the map
        afTexCoords[0] += cTile[2] * fBranchProgress;
        afTexCoords[1] = (fBranchProgress + fTileOffset) * cTile[1];
        pBranchGeometry->AddVertexTexCoord0(afTexCoords);

        // compute and add normal
        CVec3 cNormal;
        float fCosine = cosf(fAngle);
        float fSine = sinf(fAngle);
        cNormal[0] = fCosine * pVertex->m_cTrans.m_afData[1][0] +
                      fSine * pVertex->m_cTrans.m_afData[2][0];
        cNormal[1] = fCosine * pVertex->m_cTrans.m_afData[1][1] +
                      fSine * pVertex->m_cTrans.m_afData[2][1];
        cNormal[2] = fCosine * pVertex->m_cTrans.m_afData[1][2] +
                      fSine * pVertex->m_cTrans.m_afData[2][2];

        // bump mapping (compute tangent and binormal)
        fCosine = cosf(fAngle + c_fHalfPi);
        fSine = sinf(fAngle + c_fHalfPi);
        CVec3 cTangent;
        cTangent[0] = fCosine * pVertex->m_cTrans.m_afData[1][0] +
                      fSine * pVertex->m_cTrans.m_afData[2][0];
        cTangent[1] = fCosine * pVertex->m_cTrans.m_afData[1][1] +
                      fSine * pVertex->m_cTrans.m_afData[2][1];
        cTangent[2] = fCosine * pVertex->m_cTrans.m_afData[1][2] +
                      fSine * pVertex->m_cTrans.m_afData[2][2];
        pBranchGeometry->AddVertexTangent(cTangent);
        pBranchGeometry->AddVertexBinormal(cTangent * cNormal);

        // adjust for flares
        float fFlareAdjust = 1.0f, fFlareAdditions = 0.0f;

        for (unsigned int j = 0; j < m_vFlares.size( ); ++j)
            fFlareAdditions += m_vFlares[j].Distance(fAngle, fBranchProgress);

        fFlareAdjust += fFlareAdditions;

        // position (uses previous normal calculation)
        float afOriginalPos[3];
        afOriginalPos[0] = pVertex->m_cPos.m_afData[0] + (cNormal[0] * pVertex->m_fRadius);
        afOriginalPos[1] = pVertex->m_cPos.m_afData[1] + (cNormal[1] * pVertex->m_fRadius);
        afOriginalPos[2] = pVertex->m_cPos.m_afData[2] + (cNormal[2] * pVertex->m_fRadius);

        if (fFlareAdjust != 1.0f)
        {
            float afPos[3];
            afPos[0] = pVertex->m_cPos.m_afData[0] + (cNormal[0] * pVertex->m_fRadius * fFlareAdjust);
            afPos[1] = pVertex->m_cPos.m_afData[1] + (cNormal[1] * pVertex->m_fRadius * fFlareAdjust);
            afPos[2] = pVertex->m_cPos.m_afData[2] + (cNormal[2] * pVertex->m_fRadius * fFlareAdjust);

            CVec3 cNewNormal(afPos[0] - afOriginalPos[0], afPos[1] - afOriginalPos[1], afPos[2] - afOriginalPos[2]);
            cNewNormal.Normalize( );
            cNormal = cNewNormal;

            memcpy(afOriginalPos, afPos, 3 * sizeof(float));
        }
        pBranchGeometry->AddVertexCoord(afOriginalPos);
        pBranchGeometry->AddVertexColor(afColor);

        // set wind information
        if (pBranchGeometry->IsVertexWeightingEnabled( ))
            pBranchGeometry->AddVertexWind(fWindWeight, static_cast<unsigned char>(nWindGroup));

        pBranchGeometry->AdvanceVertexCounter( );
        fProgress += fProgressInc;
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::ComputeVertexWeight definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float CIdvBranch::ComputeVertexWeight(int nLevel, float fProgress, float fFlexibility)
{
    float fWeight = 1.0f;

    if (nLevel == m_nWeightLevel)
        fWeight -= fProgress * fFlexibility;

    return fWeight;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::ComputeHighLevelVertexWeight definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float CIdvBranch::ComputeHighLevelVertexWeight(float fBaseWeight, float fFlexibility)
{
    float fWeight = VecInterpolate(fBaseWeight, 0.0f, fFlexibility);

    return fWeight;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::ComputeVertexWeight definition
//
//  To compute the volume of the branch, we will add the volumes
//  of each segment.  Each segment is rougly a cone with a non-zero
//  radius at the top.  The volume formula for this type of cone is:
//
//      Volume = PI * (R2^2 + R1 * R2 + R1^2) * Height / 3
//      Cross Sectional Area = Height * (R1 + R2)   
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078F690 XB1.2.1 ? PC1.2 0x00931430 PC1.1 0x0093FB30 PC1.0 0x0093F9D0 XB1.0 ?.
void CIdvBranch::ComputeVolume(void)
{
    if (m_pVertices && m_nVertexCount > 1)
    {
        m_fVolume = 0.0f;
        for (int i = 0; i < m_nVertexCount - 1; ++i)
        {
            SIdvBranchVertex* pVertex1 = m_pVertices + i;
            SIdvBranchVertex* pVertex2 = m_pVertices + i + 1;

            float fDistance = pVertex1->m_cPos.Distance(pVertex2->m_cPos);
            m_fVolume += fDistance * (pVertex1->m_fRadius + pVertex2->m_fRadius);
        }
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::FillBranch definition
//
//  FillBranch() determines the vertex of the parent just before the child
//  is grown - stored as sBranch.m_nPreVertexIndex.  sBranch.m_fPercent
//  is the percentage distance from this vertex to the next where the child
//  is created.
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078F720 XB1.2.1 ? PC1.2 0x009314C0 PC1.1 0x0093FBC0 PC1.0 0x0093FA60 XB1.0 ?.
void CIdvBranch::FillBranch(SIdvBranch& sBranch, float fChildGrowthPos) const
{
    if (m_pVertices && m_nVertexCount >= 2)
    {
        sBranch.m_nPreVertexIndex = 0;
        for (int i = 1; i < m_nVertexCount; ++i)
        {
            if (fChildGrowthPos < m_pVertices[i].m_fRunningLength)
            {
                sBranch.m_nPreVertexIndex = i - 1;
                break;
            }
        }

        sBranch.m_fPercent = (fChildGrowthPos - m_pVertices[sBranch.m_nPreVertexIndex].m_fRunningLength) /
                            (m_pVertices[sBranch.m_nPreVertexIndex + 1].m_fRunningLength - m_pVertices[sBranch.m_nPreVertexIndex].m_fRunningLength);
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::ComputeFlareEntries definition
//
//  This function uses the system random numbers in an attempt to preserve
//  seed compatibility and not disturb EstimateCompute( ).
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00791E80 XB1.2.1 0x826A8098 PC1.2 0x00933700 PC1.1 0x00941E70 PC1.0 0x00941C20 XB1.0 ?.
void CIdvBranch::ComputeFlareEntries(const SIdvBranchInfo& sInfo)
{
    if (sInfo.m_nNumFlares != 0)
    {
        float fInitialAngle = GetRandom(0.0f, c_fTwoPi);
        float fBalanceAngle = c_fTwoPi / (sInfo.m_nNumFlares);

        for (int i = 0; i < sInfo.m_nNumFlares; ++i)
        {
            SIdvBranchFlare sFlare;

            // andgle
            sFlare.m_fAngle = fInitialAngle + (i * GetRandom(sInfo.m_fFlareBalance * fBalanceAngle, fBalanceAngle));
            if (sFlare.m_fAngle > c_fTwoPi)
                sFlare.m_fAngle -= c_fTwoPi;

            // focus
            sFlare.m_fRadialExponent = sInfo.m_fRadialExponent;
            sFlare.m_fLengthExponent = sInfo.m_fLengthExponent;

            // angle influence
            sFlare.m_fRadialInfluence = VecDeg2Rad(GetRandom(sInfo.m_fRadialInfluence - sInfo.m_fRadialInfluenceVariance, sInfo.m_fRadialInfluence + sInfo.m_fRadialInfluenceVariance));

            // distance influence
            sFlare.m_fLengthInfluence = GetRandom(sInfo.m_fLengthDistance - sInfo.m_fLengthVariance, sInfo.m_fLengthDistance + sInfo.m_fLengthVariance);

            // distance
            sFlare.m_fDistance = GetRandom(sInfo.m_fRadialDistance - sInfo.m_fRadialVariance, sInfo.m_fRadialDistance + sInfo.m_fRadialVariance);
            
            m_vFlares.push_back(sFlare);
        }
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBranch::ComputeBranchNormals definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
// FUNCTION PC1.2.1 0x0078F7A0 XB1.2.1 0x826A5A08 PC1.2 0x00931540 PC1.1 0x0093FC40 PC1.0 0x0093FAE0 XB1.0 ?.
void CIdvBranch::ComputeBranchNormals(CIndexedGeometry* pBranchGeometry, unsigned short usSegments)
{
    for (int i = 0; i < m_nVertexCount; ++i)
    {
        int nBase = i * (usSegments + 1);
        for (int j = 0; j <= usSegments; ++j)
        {
            // get horizontal vector
            int nHorizPrev;
            if (j == 0)
                nHorizPrev = nBase + usSegments - 1;
            else
                nHorizPrev = nBase + j - 1;

            int nHorizNext;
            if (j == usSegments)
                nHorizNext = nBase + 1;
            else
                nHorizNext = nBase + j + 1;

            nHorizPrev += m_nStartingOffset;
            nHorizNext += m_nStartingOffset;

            const float* pHorizPrev = pBranchGeometry->GetVertexCoord(nHorizPrev);
            const float* pHorizNext = pBranchGeometry->GetVertexCoord(nHorizNext);
            CVec3 cHoriz = CVec3(pHorizNext[0] - pHorizPrev[0], pHorizNext[1] - pHorizPrev[1], pHorizNext[2] - pHorizPrev[2]);
            cHoriz.Normalize( );

            // get vertical vector
            int nVertPrev;
            if (i == 0)
                nVertPrev = nBase + j;
            else
                nVertPrev = ((i - 1) * (usSegments + 1)) + j;

            int nVertNext;
            if (i == m_nVertexCount - 1)
                nVertNext = nBase + j;
            else
                nVertNext = ((i + 1) * (usSegments + 1)) + j;

            nVertPrev += m_nStartingOffset;
            nVertNext += m_nStartingOffset;

            const float* pVertPrev = pBranchGeometry->GetVertexCoord(nVertPrev);
            const float* pVertNext = pBranchGeometry->GetVertexCoord(nVertNext);
            CVec3 cVert = CVec3(pVertNext[0] - pVertPrev[0], pVertNext[1] - pVertPrev[1], pVertNext[2] - pVertPrev[2]);
            cVert.Normalize( );

            // compute new normal
            CVec3 cNormal = cHoriz * cVert;

            // Oblivion build: no static branch lighting, the normal is always stored.
            pBranchGeometry->AddVertexNormal(cNormal);

            pBranchGeometry->AdvanceVertexCounter( );
        }
    }
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784040 XB1.2.1 ? PC1.2 0x009251B0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078EDD0 XB1.2.1 0x826A4EB0 PC1.2 0x00930B70 PC1.1 0x0093F3E0 PC1.0 0x0093F280 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078F250 XB1.2.1 ? PC1.2 0x00930FF0 PC1.1 0x0093F800 PC1.0 0x0093F6A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0078F3E0 XB1.2.1 ? PC1.2 0x00931180 PC1.1 0x0093F900 PC1.0 0x0093F7A0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078FBC0 XB1.2.1 ? PC1.2 0x009318A0 PC1.1 0x00940010 PC1.0 0x0093FE90 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078FC20 XB1.2.1 0x826A5D80 PC1.2 0x00931900 PC1.1 0x00940060 PC1.0 0x0093FEE0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790350 XB1.2.1 ? PC1.2 0x00932030 PC1.1 0x0093FFB0 PC1.0 0x0093FE30 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007903B0 XB1.2.1 0x826A64E8 PC1.2 0x00932090 PC1.1 0x00940240 PC1.0 0x00940080 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007904B0 XB1.2.1 0x826A6600 PC1.2 0x00932140 PC1.1 0x00940190 PC1.0 0x0093FFD0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790560 XB1.2.1 0x826A66A8 PC1.2 0x009321F0 PC1.1 0x00940830 PC1.0 0x00940640 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007905D0 XB1.2.1 0x826A67A8 PC1.2 0x00932290 PC1.1 0x00940680 PC1.0 0x00940490 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790930 XB1.2.1 0x826A6D48 PC1.2 0x009325F0 PC1.1 0x009409E0 PC1.0 0x00940790 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790AB0 XB1.2.1 0x826A6F08 PC1.2 0x009327E0 PC1.1 0x00940A60 PC1.0 0x00940810 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790C10 XB1.2.1 0x826A6F70 PC1.2 0x00932890 PC1.1 0x00940B20 PC1.0 0x009408D0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F1080 XB1.2.1 0x826B1218 PC1.2 0x00556880 PC1.1 0x0054B100 PC1.0 0x00959180 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F10A0 XB1.2.1 0x82599EC0 PC1.2 0x0094ED30 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F11A0 XB1.2.1 ? PC1.2 0x0094EDE0 PC1.1 0x00959510 PC1.0 0x00959380 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F1290 XB1.2.1 ? PC1.2 0x00932100 PC1.1 0x00940150 PC1.0 0x00959300 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F1380 XB1.2.1 ? PC1.2 0x0094EFF0 PC1.1 0x00940980 PC1.0 0x00949880 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F15A0 XB1.2.1 ? PC1.2 F0x0094F220 PC1.1 0x00959550 PC1.0 0x009593C0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00783FE0 XB1.2.1 ? PC1.2 0x00925150 PC1.1 0x00934DA0 PC1.0 0x0093FD00 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784A70 XB1.2.1 0x826AAD20 PC1.2 0x00932730 PC1.1 0x009557F0 PC1.0 0x0094FBA0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007876A0 XB1.2.1 ? PC1.2 0x00928A00 PC1.1 0x00938170 PC1.0 0x00938000 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078FA40 XB1.2.1 ? PC1.2 0x009317E0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078FA80 XB1.2.1 ? PC1.2 0x00931820 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078FAA0 XB1.2.1 ? PC1.2 0x0093BCB0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078FB00 XB1.2.1 0x826A5C90 PC1.2 0x00931840 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078FB60 XB1.2.1 0x82599F10 PC1.2 0x00944510 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790420 XB1.2.1 0x826A65A8 PC1.2 0x007C8C60 PC1.1 0x009622B0 PC1.0 0x00962120 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790B60 XB1.2.1 ? PC1.2 0x00944820 PC1.1 0x00940650 PC1.0 0x0094FBD0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00791140 XB1.2.1 0x826A71C8 PC1.2 0x00932B10 PC1.1 0x00941000 PC1.0 0x00940DB0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00791510 XB1.2.1 0x826A7678 PC1.2 0x00932E30 PC1.1 0x00941550 PC1.0 0x00941300 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007916D0 XB1.2.1 0x826A77D0 PC1.2 0x00932F50 PC1.1 0x009416A0 PC1.0 0x00941450 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0079A8F0 XB1.2.1 ? PC1.2 0x0094EF00 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0079AAA0 XB1.2.1 ? PC1.2 0x00932230 PC1.1 0x0093FEB0 PC1.0 0x00959250 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x009CBC10 XB1.2.1 ? PC1.2 0x009D4F60 PC1.1 0x00996E60 PC1.0 0x00996B80 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0054F7A0 XB1.2.1 ? PC1.2 0x00944480 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790460 XB1.2.1 ? PC1.2 0x0093C6C0 PC1.1 0x00949280 PC1.0 0x009591A0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078F420 XB1.2.1 0x826A5458 PC1.2 0x009311C0 PC1.1 0x0093F940 PC1.0 0x0093F7E0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790B00 XB1.2.1 ? PC1.2 0x00932830 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x0078F250 XB1.2.1 ? PC1.2 0x00930FF0 PC1.1 0x0093F800 PC1.0 0x0093F6A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x007909D0 XB1.2.1 0x826A6E30 PC1.2 0x00932690 PC1.1 0x009402B0 PC1.0 0x009400F0 XB1.0 ?.

// Template code the callers above emit, named by their call sites.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00791770 XB1.2.1 ? PC1.2 0x00932FF0 PC1.1 0x00941730 PC1.0 0x009414E0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 F0x006F1780 XB1.2.1 ? PC1.2 F0x0094F3D0 PC1.1 F0x009595B0 PC1.0 F0x00959420 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F1C40 XB1.2.1 0x8259ADD8 PC1.2 0x0094F5E0 PC1.1 0x00959820 PC1.0 0x00959940 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784000 XB1.2.1 ? PC1.2 0x00925170 PC1.1 - PC1.0 - XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784140 XB1.2.1 ? PC1.2 0x009252B0 PC1.1 0x0093FE60 PC1.0 0x00934CA0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007841C0 XB1.2.1 ? PC1.2 0x00925330 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007847F0 XB1.2.1 ? PC1.2 0x00925960 PC1.1 0x00935020 PC1.0 0x0051A590 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007848E0 XB1.2.1 ? PC1.2 0x00925A50 PC1.1 0x00935090 PC1.0 0x00934EA0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007849C0 XB1.2.1 ? PC1.2 0x00925B30 PC1.1 0x0093FF60 PC1.0 0x0093FDE0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007902F0 XB1.2.1 ? PC1.2 0x00931FD0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790490 XB1.2.1 ? PC1.2 0x00944570 PC1.1 0x00944090 PC1.0 0x0094FB40 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007905A0 XB1.2.1 ? PC1.2 0x00932260 PC1.1 0x00934EB0 PC1.0 0x0093FD20 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00790A70 XB1.2.1 ? PC1.2 0x00932770 PC1.1 0x009409B0 PC1.0 0x00935500 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A25C0 XB1.2.1 ? PC1.2 0x009327B0 PC1.1 0x00944460 PC1.0 0x00935420 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x005254A0 XB1.2.1 0x8259A1C0 PC1.2 0x00944590 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.


class NiAVObject;
class TESObjectREFR;
// Builds a box of the given extents in a colour.
NiTriShape* __cdecl MakeTriBox(float afX, float afY, float afZ, const NiColorA& aColor);


// Builds a box of the given extents in a colour.

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 F0x00790B90 XB1.2.1 ? PC1.2 F0x005573C0 PC1.1 F0x00949AF0 PC1.0 F0x009498B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00790B90 XB1.2.1 0x826B2650 PC1.2 0x005573C0 PC1.1 0x00949AF0 PC1.0 0x009498B0 XB1.0 ?.
__declspec(noreturn) void ThrowVectorLengthError()
{
    throw std::length_error("vector<T> too long");
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const CIdvBezierSpline* SIdvBranchInfo::GetAngleProfile(void) const
{
    return m_pAngleProfile;
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const CIdvBezierSpline* SIdvBranchInfo::GetDisturbance(void) const
{
    return m_pDisturbance;
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const CIdvBezierSpline* SIdvBranchInfo::GetFlexibility(void) const
{
    return m_pFlexibility;
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const CIdvBezierSpline* SIdvBranchInfo::GetFlexibilityScale(void) const
{
    return m_pFlexibilityScale;
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const CIdvBezierSpline* SIdvBranchInfo::GetRadiusScale(void) const
{
    return m_pRadiusScale;
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const CIdvBezierSpline* SIdvBranchInfo::GetStartAngle(void) const
{
    return m_pStartAngle;
}

// 1.0/1.1 unfolded template copies.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0094A040 PC1.0 0x00949E00 XB1.0 ?.
