// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionPoint.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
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
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionObject.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// FUNCTION PC1.2.1 0x004A6920 XB1.2.1 ? PC1.2 0x004A6760 PC1.1 0x0055C6E0 PC1.0 0x0055CD30 XB1.0 ?.
TESRegionPoint::TESRegionPoint()
{
    SetX(0.0f);
    SetY(0.0f);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6970 XB1.2.1 ? PC1.2 0x004A67B0 PC1.1 0x00708960 PC1.0 0x00708B40 XB1.0 ?.
TESRegionPoint::TESRegionPoint(float afX, float afY)
{
    SetX(afX);
    SetY(afY);
}

// FUNCTION PC1.2.1 0x004A6930 XB1.2.1 ? PC1.2 0x004A6770 PC1.1 0x0049F250 PC1.0 0x0049F370 XB1.0 ?.
TESRegionPoint::TESRegionPoint(const TESRegionPoint& arOther)
    : Point(arOther.Point)
{
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6950 XB1.2.1 ? PC1.2 0x004A6790 PC1.1 F0x0049F250 PC1.0 F0x0049F370 XB1.0 ?.
TESRegionPoint::TESRegionPoint(const NiPoint3& aNP3)
{
    SetX(aNP3.x);
    SetY(aNP3.y);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6A20 XB1.2.1 0x821D5EA0 PC1.2 0x004A6860 PC1.1 0x0049F2F0 PC1.0 0x0049F410 XB1.0 ?.
TESRegionPoint* TESRegionPoint::Copy(TESRegionPoint* apCopyInto)
{
    TESRegionPoint* pcopy = apCopyInto;
    if (!pcopy)
        pcopy = new TESRegionPoint;
    pcopy->SetX(Point.x);
    pcopy->Point.y = Point.y;
    return pcopy;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6D20 XB1.2.1 ? PC1.2 0x004A6B60 PC1.1 0x0049F5F0 PC1.0 0x0049F710 XB1.0 ?.
float TESRegionPoint::GetDistance(const TESRegionPoint* apOther) const
{
    if (!apOther)
        return -1.0f;
    return (float)sqrt(GetDistanceSquared(apOther));
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool RegionClose(float a, float b) { if (a > b) { if (a-b < 0.001f) return true; return false; } if (b-a < 0.001f) return true; return false; }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6990 XB1.2.1 ? PC1.2 0x004A67D0 PC1.1 0x0049F270 PC1.0 0x0049F390 XB1.0 ?.
bool TESRegionPoint::operator==(const TESRegionPoint& aRP) const
{
    if (RegionClose(GetX(), aRP.GetX()) && RegionClose(GetY(), aRP.GetY())) return true; return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A6A60 XB1.2.1 ? PC1.2 0x004A68A0 PC1.1 0x0049F340 PC1.0 0x0049F460 XB1.0 ?.
float TESRegionPoint::GetDistanceSquared(const TESRegionPoint* apOther) const
{
    if (!apOther)
        return -1.0f;
    float fxDiff = Point.x - apOther->Point.x;
    float fyDiff = Point.y - apOther->Point.y;
    return fxDiff * fxDiff + fyDiff * fyDiff;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A6AA0 XB1.2.1 ? PC1.2 0x004A68E0 PC1.1 0x0049F370 PC1.0 0x0049F490 XB1.0 ?.
float TESRegionPoint::XIntercept(TESRegionPoint* apVertex1, TESRegionPoint* apVertex2, float afTestY)
{
    if (!apVertex1 || !apVertex2)
        return 0.0f;
    float fxV2 = apVertex2->GetX();
    float fyV2 = apVertex2->GetY();
    return fxV2 - (fyV2 - afTestY) * ((apVertex1->GetX() - fxV2) / (apVertex1->GetY() - fyV2));
}

// Segment AB against segment CD: bounding boxes first, then the orientation of each segment's end points.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A6AF0 XB1.2.1 ? PC1.2 0x004A6930 PC1.1 0x0049F3B0 PC1.0 0x0049F4D0 XB1.0 ?.
bool TESRegionPoint::LineSegmentsIntersect(TESRegionPoint* apP1, TESRegionPoint* apP2, TESRegionPoint* apR1, TESRegionPoint* apR2)
{
    if (!apP1 || !apP2 || !apR1 || !apR2)
        return false;
    float fxDistP1P2 = apP2->GetX() - apP1->GetX();
    float fxDistR1R2 = apR1->GetX() - apR2->GetX();
    float fxLow, fxHigh;
    if (fxDistP1P2 < 0.0f) { fxLow = apP2->GetX(); fxHigh = apP1->GetX(); }
    else { fxHigh = apP2->GetX(); fxLow = apP1->GetX(); }
    if (fxDistR1R2 > 0.0f)
    {
        if (fxHigh < apR2->GetX() || apR1->GetX() < fxLow)
            return false;
    }
    else if (fxHigh < apR1->GetX() || apR2->GetX() < fxLow)
        return false;

    float fyDistP1P2 = apP2->GetY() - apP1->GetY();
    float fyDistR1R2 = apR1->GetY() - apR2->GetY();
    float fyLow, fyHigh;
    if (fyDistP1P2 < 0.0f) { fyLow = apP2->GetY(); fyHigh = apP1->GetY(); }
    else { fyHigh = apP2->GetY(); fyLow = apP1->GetY(); }
    if (fyDistR1R2 > 0.0f)
    {
        if (fyHigh < apR2->GetY() || apR1->GetY() < fyLow)
            return false;
    }
    else if (fyHigh < apR1->GetY() || apR2->GetY() < fyLow)
        return false;

    float fxDistP1R1 = apP1->GetX() - apR1->GetX();
    float fyDistP1R1 = apP1->GetY() - apR1->GetY();
    float fP1R1xR1R2 = fyDistR1R2 * fxDistP1R1 - fxDistR1R2 * fyDistP1R1;
    float fP1P2xR1R2 = fyDistP1P2 * fxDistR1R2 - fxDistP1P2 * fyDistR1R2;
    float fP1P2xP1R1 = fxDistP1P2 * fyDistP1R1 - fyDistP1P2 * fxDistP1R1;
    if (fP1P2xR1R2 == 0.0f)
        return true;
    if (fP1P2xR1R2 > 0.0f)
    {
        if (fP1R1xR1R2 < 0.0f || fP1R1xR1R2 > fP1P2xR1R2)
            return false;
        return !(fP1P2xP1R1 < 0.0f) && !(fP1P2xR1R2 < fP1P2xP1R1);
    }
    if (fP1R1xR1R2 > 0.0f || fP1R1xR1R2 < fP1P2xR1R2)
        return false;
    return !(fP1P2xP1R1 > 0.0f) && !(fP1P2xR1R2 > fP1P2xP1R1);
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6D70 XB1.2.1 ? PC1.2 0x006A2B90 PC1.1 F0x0068B340 PC1.0 F0x0066ACA0 XB1.0 ?.
void TESPathGrid::SetParentCell(TESObjectCELL* apParentCell)
{
    pParentCell = (TESObjectCELL*)apParentCell;
}
