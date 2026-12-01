// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/HavokStream.cpp).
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
#include <hkbase/string/hkString.h>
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
#include "TESShared/Havok/HavokStream.h"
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
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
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
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E42A0 XB1.2.1 0x829E5E88 PC1.2 0x009E3FC0 PC1.1 0x009B21C0 PC1.0 0x009A4C20 XB1.0 ?.
// DEST PC1.2.1 0x00A1C5B0 XB1.2.1 0x82A19AC0 PC1.2 0x00A1C2D0 PC1.1 0x009F24C0 PC1.0 0x009E0E40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11638 XB1.2.1 ? PC1.2 0x00B11638 PC1.1 0x00AF4E34 PC1.0 0x00ADC29C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iSimType("iSimType:HAVOK", 1);

// Shuts down Havok.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00533CD0 XB1.2.1 ? PC1.2 0x00533B90 PC1.1 0x005287D0 PC1.0 0x00528D00 XB1.0 ?.
void KillHavokSystem()
{
    bhkWorld::QuitSystem();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00533DA0 XB1.2.1 0x82288698 PC1.2 0x00533C60 PC1.1 0x005287F0 PC1.0 0x00528D10 XB1.0 ?.
int HavokStreambufWriter::write(const void* apBuf, int aiBytes)
{
    const char* pcText = static_cast<const char*>(apBuf);
    UInt32* puiLength = &MessageHandler::pHandler->iMessageLen;
    char* pcBuffer = MessageHandler::pHandler->pMessage;
    strcat(pcBuffer + *puiLength, pcText);
    *puiLength += strlen(pcText);
    bToFlush = true;
    return aiBytes;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005341C0 XB1.2.1 ? PC1.2 0x005340D0 PC1.1 0x00528B80 PC1.0 F0x00758ED0 XB1.0 ?.
UInt32 HavokStreambufWriter::seek(UInt32 aiOffset, UInt32 aeWhence)
{
    return 0x1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00534280 XB1.2.1 0x822887A8 PC1.2 0x00534190 PC1.1 0x00528C40 PC1.0 0x00529150 XB1.0 ?.
int HavokFileStreambufReader::read(void* apBuf, int aiBytes)
{
    return pFile->NiBinaryStream::Read(apBuf, aiBytes);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00533D00 XB1.2.1 0x822887E8 PC1.2 0x00533BC0 PC1.1 0x00528910 PC1.0 0x00528E30 XB1.0 ?.
UInt32 HavokFileStreambufReader::seek(UInt32 aiOffset, UInt32 aeWhence)
{
    UInt32 uiResult = 1;
    if (pFile)
    {
        pFile->Seek(aiOffset, aeWhence);
        uiResult = 0;
    }
    return uiResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00533D00 XB1.2.1 ? PC1.2 F0x00533BC0 PC1.1 F0x00528910 PC1.0 F0x00528E30 XB1.0 ?.
UInt32 HavokFileStreambufWriter::seek(UInt32 aiOffset, UInt32 aeWhence)
{
    UInt32 uiResult = 1;
    if (pFile)
    {
        pFile->Seek(aiOffset, aeWhence);
        uiResult = 0;
    }
    return uiResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00533FE0 XB1.2.1 0x82288830 PC1.2 0x00533DA0 PC1.1 0x00528A50 PC1.0 0x00528F90 XB1.0 ?.
SInt32 HavokFileStreambufReader::tell()
{
    BSFile* pStream = pFile;
    if (pStream)
    {
        SInt32 iPosition = pStream->iAuxTrueFilePos;
        if (iPosition == -1)
            return pStream->QTrueFilePos();
        return iPosition;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00533FE0 XB1.2.1 ? PC1.2 F0x00533DA0 PC1.1 F0x00528A50 PC1.0 F0x00528F90 XB1.0 ?.
SInt32 HavokFileStreambufWriter::tell()
{
    BSFile* pStream = pFile;
    if (pStream)
    {
        SInt32 iPosition = pStream->iAuxTrueFilePos;
        if (iPosition == -1)
            return pStream->QTrueFilePos();
        return iPosition;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00533CE0 XB1.2.1 0x82288858 PC1.2 0x00533BA0 PC1.1 0x00528940 PC1.0 0x00528E60 XB1.0 ?.
SInt32 HavokFileStreambufReader::sysGetFileSize()
{
    if (pFile)
        return pFile->GetSize();
    return -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00534000 XB1.2.1 0x822889A0 PC1.2 0x00533EC0 PC1.1 0x00528A70 PC1.0 0x00528E80 XB1.0 ?.
hkBool HavokFileStreambufReader::isOk() const
{
    return pFile ? pFile->m_bGood : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00534000 XB1.2.1 ? PC1.2 F0x00533EC0 PC1.1 F0x00528A70 PC1.0 F0x00528E80 XB1.0 ?.
hkBool HavokFileStreambufWriter::isOk() const
{
    return pFile ? pFile->m_bGood : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005342E0 XB1.2.1 0x82288960 PC1.2 0x005341F0 PC1.1 0x00528CA0 PC1.0 0x005291B0 XB1.0 ?.
int HavokFileStreambufWriter::write(const void* apBuf, int aiBytes)
{
    return pFile->NiBinaryStream::Write(apBuf, aiBytes);
}

SInt32 HavokPrintf(UInt32 auiLevel, const char* apFormat, ...);

// Flushes the buffered text to the warning log.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00533E20 XB1.2.1 0x822886B0 PC1.2 0x00533CE0 PC1.1 0x00528870 PC1.0 0x00528D90 XB1.0 ?.
void HavokStreambufWriter::flush()
{
    if (bToFlush)
    {
        MessageHandler* pLog = MessageHandler::pHandler;
        char* pcText = pLog->pMessage;
        SInt32 iResult = HavokPrintf(eType, pcText);
        pLog->pMessage[0] = 0;
        pLog->iMessageResult = iResult;
        pLog->iMessageLen = 0;
        bToFlush = false;
    }
}

// FUNCTION PC1.2.1 0x00533E70 XB1.2.1 0x82288738 PC1.2 0x00533D30 PC1.1 0x005288B0 PC1.0 0x00528DD0 XB1.0 ?.
HavokFileStreambufReader::~HavokFileStreambufReader()
{
    if (pFile && bOwned)
        delete pFile;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00533EE0 XB1.2.1 ? PC1.2 0x00533DC0 PC1.1 0x00528960 PC1.0 0x00528EA0 XB1.0 ?.
HavokFileStreambufWriter::HavokFileStreambufWriter(const char* apName)
{
    bOwned = true;
    pFile = new BSFile(apName, NiFile::WRITE_ONLY, 0x2800, false);
}

// FUNCTION PC1.2.1 0x00533F70 XB1.2.1 0x822888F0 PC1.2 0x00533E50 PC1.1 0x005289F0 PC1.0 0x00528F30 XB1.0 ?.
HavokFileStreambufWriter::~HavokFileStreambufWriter()
{
    if (pFile && bOwned)
        delete pFile;
}

// FUNCTION PC1.2.1 0x005341D0 XB1.2.1 ? PC1.2 0x005340E0 PC1.1 0x00528B90 PC1.0 0x005290A0 XB1.0 ?.
HavokStreambufWriter::~HavokStreambufWriter()
{
    if (bToFlush)
    {
        MessageHandler* pLog = MessageHandler::pHandler;
        char* pcText = pLog->pMessage;
        pLog->iMessageResult = HavokPrintf(eType, pcText);
        pLog->pMessage[0] = 0;
        pLog->iMessageLen = 0;
        bToFlush = false;
    }
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline HavokFileStreambufReader::HavokFileStreambufReader()
{
    bOwned = true;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline HavokStreambufWriter::HavokStreambufWriter(TES_MESSAGE_TYPES aeType)
{
    eType = aeType;
    bToFlush = false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00534400 XB1.2.1 ? PC1.2 F0x0079DF50 PC1.1 F0x00528EA0 PC1.0 F0x005293F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005343B0 XB1.2.1 0x82288B30 PC1.2 0x005342C0 PC1.1 0x00528E50 PC1.0 0x005293A0 XB1.0 ?.
hkStreamWriter* HavokStreambufFactory::openConsole(hkStreambufFactory::StdStream aeStr)
{
    HavokStreambufWriter* pWriter = new HavokStreambufWriter(M_WARNING);
    switch (aeStr)
    {
    case STDOUT:
        pWriter->SetType(M_DEBUGSTRING);
        break;
    case STDERR:
        pWriter->SetType(M_ERROR);
        break;
    }
    return pWriter;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00534310 XB1.2.1 0x82288BD0 PC1.2 0x00534220 PC1.1 0x00528DA0 PC1.0 0x005292F0 XB1.0 ?.
hkStreamReader* HavokStreambufFactory::openReader(const char* apName)
{
    return new HavokFileStreambufReader();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00534340 XB1.2.1 0x82288C30 PC1.2 0x00534250 PC1.1 0x00528DD0 PC1.0 0x00529320 XB1.0 ?.
hkStreamWriter* HavokStreambufFactory::openWriter(const char* apName)
{
    return new HavokFileStreambufWriter(apName);
}

// FUNCTION PC1.2.1 0x00534250 XB1.2.1 0x822886C8 PC1.2 0x00534160 PC1.1 0x00528C10 PC1.0 0x00529120 XB1.0 ?.
// FUNCTION PC1.2.1 0x005342B0 XB1.2.1 0x82288880 PC1.2 0x005341C0 PC1.1 0x00528C70 PC1.0 0x00529180 XB1.0 ?.
// FUNCTION PC1.2.1 0x005352E0 XB1.2.1 0x82288610 PC1.2 0x005351F0 PC1.1 0x00529D00 PC1.0 0x0052A250 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00533D80 XB1.2.1 ? PC1.2 0x00533C40 PC1.1 0x00528E30 PC1.0 0x00529380 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00533E60 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool HavokStreambufWriter::isOk() const
{
    return true;
}

// Declarations of code that stayed in its original file.
namespace SkillLevel { SInt32 GetSkillLevelMinimum(Value aeLevel); }

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void MessageHandler::Flush(UInt32 auiLevel)
{
    iMessageResult = HavokPrintf(auiLevel, pMessage);
    pMessage[0] = 0;
    iMessageLen = 0;
}

// FUNCTION PC1.2.1 0x00534430 XB1.2.1 0x82288188 PC1.2 0x00534340 PC1.1 0x00528ED0 PC1.0 0x00529420 XB1.0 ?.
HavokError::HavokError()
{
    m_disabledAssertIds.insert(0x6E8D163B, 1);
    m_disabledAssertIds.insert(0x6CEE9071, 1);
    m_disabledAssertIds.insert(0xF0DE4355, 1);
    m_disabledAssertIds.insert(0x2FF8C16F, 1);
    m_disabledAssertIds.insert(0xF0FE4356, 1);
    m_disabledAssertIds.insert(0x275EC1FD, 1);
    m_disabledAssertIds.insert(0x1ADAAD0E, 1);
    m_disabledAssertIds.insert(0x70DC41CB, 1);
    m_disabledAssertIds.insert(0x1FF88F0E, 1);
    m_disabledAssertIds.insert(0x475D86B1, 1);
    m_disabledAssertIds.insert(0x6FE84A9B, 1);
    m_disabledAssertIds.insert(0x21C8AB2A, 1);
    m_disabledAssertIds.insert(0x309314D9, 1);
    m_disabledAssertIds.insert(0xAD67FA3A, 1);
    m_disabledAssertIds.insert(0xAD67FA3A, 1);
    m_disabledAssertIds.insert(0xF032DE34, 1);
    m_disabledAssertIds.insert(0x34DF5494, 1);
    m_disabledAssertIds.insert(0xF02E32DF, 1);
    m_disabledAssertIds.insert(0xF043D534, 1);
    m_disabledAssertIds.insert(0xF02DE43E, 1);
    m_disabledAssertIds.insert(0xF02132DF, 1);
    m_disabledAssertIds.insert(0xF02132FF, 1);
    m_disabledAssertIds.insert(0x2A1DB936, 1);
    m_disabledAssertIds.insert(0x68C4E1DC, 1);
    disableReport("hkVisualDebugger.cpp", 38);
    disableReport("hkVisualDebugger.cpp", 86);
    disableReport("hkVisualDebugger.cpp", 93);
    disableReport("hkVisualDebugger.cpp", 106);
    disableReport("hkVisualDebugger.cpp", 110);
    disableReport("hkVisualDebugger.cpp", 115);
    disableReport("hkVisualDebugger.cpp", 126);
    disableReport("hkVisualDebugger.cpp", 133);
    disableReport("hkVisualDebugger.cpp", 191);
    disableReport("hkVisualDebugger.cpp", 246);
    disableReport("hkVisualDebugger.cpp", 277);
    pRootDir[0] = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00534C20 XB1.2.1 0x82289770 PC1.2 0x00534B30 PC1.1 0x005296A0 PC1.0 0x00529BF0 XB1.0 ?.
void HavokError::showString(const char* apStr)
{
    (*MessageHandler::pHandler << MessageHandler::START << apStr << MessageHandler::ENDL).Flush(4);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00534D70 XB1.2.1 0x82289040 PC1.2 0x00534C80 PC1.1 0x00529950 PC1.0 0x00529EA0 XB1.0 ?.
bool HavokError::isReportEnabled(const char* apFile, int aiLine)
{
    char acExtension[32];
    char acName[128];

    if (m_disabledReports.getSize() != 0)
    {
        _splitpath(apFile, 0, 0, acName, acExtension);
        strcat(acName, acExtension);
        for (int i = 0; i < m_disabledReports.getSize(); i++)
        {
            hkFileLine kRecord = m_disabledReports[i];
            if (hkString::strCasecmp(acName, kRecord.m_file) == 0 && aiLine == kRecord.m_line)
                return false;
        }
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005346A0 XB1.2.1 0x82289288 PC1.2 0x005345B0 PC1.1 0x00529130 PC1.0 0x00529680 XB1.0 ?.
void HavokError::assertMessage(const char* apWhat, int aiID, const char* apDescription, const char* apFile, int aiLine)
{
    char pfile[260];
    char pmsg[1024];
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    const char* pfileName;
#endif
    if (apWhat)
        strcpy(pmsg, apWhat);
    else
        pmsg[0] = 0;

    if (apDescription)
    {
        strcat(pmsg, " : ");
        strcat(pmsg, apDescription);
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    const char* pfileName = apFile;
#endif
    if (pRootDir[0])
    {
        const char* pcRelative = strstr(apFile, "TES4");
        if (!pcRelative)
            pcRelative = strstr(apFile, "tes4");

        if (pcRelative)
        {
            strcpy(pfile, pRootDir);
            strcat(pfile, pcRelative);
            pfileName = pfile;
        }
        else if (apFile[0] == '.' && apFile[1] == '.')
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            strcpy(pfile, pRootDir);
#else
            BSstrcpy(pfile, pRootDir);
#endif
            AppendStringToBuffer(pfile, "TES4\\Havok\\SDK\\Include\\");
            AppendStringToBuffer(pfile, apFile + 3);
            pfileName = pfile;
        }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        else
        {
            pfileName = apFile;
        }
    }
    else
    {
        pfileName = apFile;
    }
#else
    }
#endif

    const int iResult = ShowAssertionDialog(pmsg, pfileName, aiLine);
    if (iResult == 5)
        setEnabled(aiID, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00534860 XB1.2.1 0x822894D8 PC1.2 0x00534770 PC1.1 0x005292E0 PC1.0 0x00529830 XB1.0 ?.
void HavokError::errorMessage(const char* apWhat, int aiID, const char* apDescription, const char* apFile, int aiLine)
{
    MessageHandler& kLog = *MessageHandler::pHandler << MessageHandler::START;
    kLog << apFile << ':' << aiLine << ": " << apWhat << " : " << apDescription << "'";
    kLog.Flush(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00534A40 XB1.2.1 ? PC1.2 0x00534950 PC1.1 0x005294C0 PC1.0 0x00529A10 XB1.0 ?.
void HavokError::warningMessage(const char* apWhat, int aiID, const char* apDescription, const char* apFile, int aiLine)
{
    MessageHandler& kLog = *MessageHandler::pHandler << MessageHandler::START;
    kLog << apFile << ':' << aiLine << ": " << apWhat << " : " << apDescription << "'";
    kLog.Flush(1);
}

// FUNCTION PC1.2.1 0x005350C0 XB1.2.1 0x82288DF0 PC1.2 0x00534FD0 PC1.1 0x00529A20 PC1.0 0x00529F70 XB1.0 ?.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00534D30 XB1.2.1 ? PC1.2 0x00534C40 PC1.1 0x00529AF0 PC1.0 0x0052A040 XB1.0 ?.
void HavokError::KillArray(hkArray<HavokError::hkFileLine>& arArray)
{
    for (int i = 0; i < arArray.getSize(); i++)
    {
        hkFileLine kRecord = arArray[i];
        hkDeallocate(const_cast<char*>(kRecord.m_file));
    }
}

// FUNCTION PC1.2.1 0x00535010 XB1.2.1 0x82288E60 PC1.2 0x00534F20 PC1.1 0x00529A50 PC1.0 0x00529FA0 XB1.0 ?.
HavokError::~HavokError()
{
    KillArray(m_disabledReports);
}

extern SettingT<GameSettingCollection> fMaximumWind;
extern SettingT<GameSettingCollection> fJumpMoveBase;
extern SettingT<GameSettingCollection> fJumpMoveMult;
extern SettingT<GameSettingCollection> fJumpDoubleMult;
extern SettingT<GameSettingCollection> fJumpFallVelocityMin;
extern SettingT<INISettingCollection> iSimType;
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void HavokError::SetRootDir(const char* apRoot)
{
    const char* pcRoot = strstr(apRoot, "TES4");
    if (pcRoot || (pcRoot = strstr(apRoot, "tes4")) != 0)
    {
        UInt32 uiLength = pcRoot - apRoot;
        strncpy(pRootDir, apRoot, uiLength);
        pRootDir[uiLength] = 0;
    }
}

// Installs the Havok error handler and stream factory, records the source root and applies the Havok settings.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005350F0 XB1.2.1 0x82288478 PC1.2 0x00535000 PC1.1 0x00529B30 PC1.0 0x0052A080 XB1.0 ?.
void InitHavokSystem()
{
    bhkWorld::InitSystem();
    HavokError* pe = new HavokError();
    hkError::replaceInstance(pe);
    hkStreambufFactory::replaceInstance(new HavokStreambufFactory());
    char pcurrentDir[260];
#ifdef XENON
    // The Xbox has no current directory; the data root is the D: drive.
    strcpy(pcurrentDir, XENON_DATA_ROOT);
#else
    GetCurrentDirectoryA(260, pcurrentDir);
#endif
    pe->SetRootDir(pcurrentDir);
    bhkWindListener::fMaxWind = fMaximumWind.uValue.f;
    bhkCharacterController::fJumpMoveBase = fJumpMoveBase.uValue.f;
    bhkCharacterController::fJumpMoveMult = fJumpMoveMult.uValue.f;
    bhkCharacterController::fJumpDoubleSkill = (float)(SkillLevel::GetSkillLevelMinimum(SkillLevel::EXPERT) * 0.01f);
    bhkCharacterController::fJumpDoubleMult = fJumpDoubleMult.uValue.f;
    bhkCharacterController::SetJumpFallVelocityMin(NI2HK(fJumpFallVelocityMin.uValue.f));
    bhkWorldCinfo::SetSimulationType(iSimType.uValue.i);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00534020 XB1.2.1 0x822889C8 PC1.2 0x00533EE0 PC1.1 0x00528AB0 PC1.0 0x00528FD0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00534070 XB1.2.1 0x82288A48 PC1.2 0x00533F30 PC1.1 0x00528B00 PC1.0 0x00529020 XB1.0 ?.

// Formats a warning at a level.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00533D30 XB1.2.1 ? PC1.2 0x00533BF0 PC1.1 0x005287A0 PC1.0 0x00528CD0 XB1.0 ?.
SInt32 HavokPrintf(UInt32 auiLevel, const char* apFormat, ...)
{
    va_list args;
    va_start(args, apFormat);
    return MessageHandler::VSend((TES_MESSAGE_TYPES)auiLevel, apFormat, args);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void HavokError::sectionBegin(int,const char *)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void HavokError::sectionEnd(void)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkCharacterController::SetJumpFallVelocityMin(float afVelocity)
{
    fJumpFallVelocityMin = afVelocity;
}
