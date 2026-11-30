// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/precipitationshaderproperty.cpp).
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/PrecipitationShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <intrin.h>
#include <stdlib.h>
#include "Types.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/PrecipitationShader.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/TESObjectREFR.h"
#include <windows.h>
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DebugShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/HairShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/MapShader.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ParallaxShader.h"
#include "BSShader/ParticleShader.h"
#include "BSShader/RefractionShader.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectTREE.h"

// INIT PC1.2.1 0x00A11A00 XB1.2.1 ? PC1.2 0x00A04FD0 PC1.1 0x009EE6A0 PC1.0 0x009DD050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46720 XB1.2.1 0x82A8AEB8 PC1.2 0x00BA22A0 PC1.1 0x00B6C6F4 PC1.0 0x00B52A70 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(PrecipitationShaderProperty, BSShaderProperty);
// FUNCTION PC1.2.1 0x007EFCF0 XB1.2.1 0x8270A038 PC1.2 0x007FEF40 PC1.1 0x00893FB0 PC1.0 0x00893D20 XB1.0 ?.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EFA60 XB1.2.1 0x8270C1C8 PC1.2 0x00800CA0 PC1.1 0x00893D40 PC1.0 0x00893AB0 XB1.0 ?.
UInt32 PrecipitationShaderProperty::GetClampD3D()
{
    return TextureClampMode;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1A40 XB1.2.1 0x8270C1D0 PC1.2 0x007FECB0 PC1.1 0x00893D50 PC1.0 0x00893AC0 XB1.0 ?.
void PrecipitationShaderProperty::SetClampD3D(UInt32 aClampMode)
{
    TextureClampMode = aClampMode;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x007F23B0 XB1.2.1 ? PC1.2 0x007FEC40 PC1.1 0x00893CA0 PC1.0 0x00893A10 XB1.0 ?.
UInt32 PrecipitationShaderProperty::GetClampNI()
{
    switch ((D3DTEXTUREADDRESS)TextureClampMode)
    {
    case D3DTADDRESS_WRAP:
        return 3;
    case D3DTADDRESS_CLAMP:
        return 0;
    default:
        return 3;
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007EF9E0 XB1.2.1 ? PC1.2 F0x00801630 PC1.1 F0x00896400 PC1.0 F0x00896180 XB1.0 ?.
void PrecipitationShaderProperty::SetClampNI(NiTexturingProperty::ClampMode aClampMode)
{
    switch (aClampMode)
    {
    case 0:
        TextureClampMode = D3DTADDRESS_CLAMP;
        break;
    case 1:
    case 2:
    case 3:
        TextureClampMode = D3DTADDRESS_WRAP;
        break;
    }
}

// FUNCTION PC1.2.1 0x007EFA10 XB1.2.1 0x82709E40 PC1.2 0x007FEC60 PC1.1 0x00893CF0 PC1.0 0x00893A60 XB1.0 ?.
PrecipitationShaderProperty::PrecipitationShaderProperty()
    : iParticleCount(0), fRotationSpeed(0.0f), spBaseTexture(0), eFaceMode(NiBillboardNode::ROTATE_ABOUT_UP), ePrecipType(PRECIPTYPE_RAIN)
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007EFBF0 XB1.2.1 0x8270A088 PC1.2 0x007FEE40 PC1.1 0x00893EC0 PC1.0 0x00893C30 XB1.0 ?.
void PrecipitationShaderProperty::CopyMembers(PrecipitationShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderProperty::CopyMembers(pDest, arCloneData);
    pDest->iParticleCount = iParticleCount;
    pDest->kMin = kMin;
    pDest->kMax = kMax;
    pDest->kVelocity = kVelocity;
    pDest->spBaseTexture = spBaseTexture;
    pDest->TextureClampMode = TextureClampMode;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007EFD10 XB1.2.1 0x8270A390 PC1.2 0x007FEF60 PC1.1 0x00893FD0 PC1.0 0x00893D40 XB1.0 ?.
NiObject* PrecipitationShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    PrecipitationShaderProperty* pClone = new PrecipitationShaderProperty;
    CopyMembers(pClone, arCloneData);
    return pClone;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007EFDB0 XB1.2.1 0x8270A140 PC1.2 0x007FF000 PC1.1 0x00894070 PC1.0 0x00893DE0 XB1.0 ?.
BSShaderProperty::RenderPassList* PrecipitationShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    if (iLastRenderPassState != aiEnabledPasses)
    {
        ClearRenderPasses();
        RenderPass* pPass = new RenderPass(apGeom, BSSM_PRECIPITATION_RAIN, 1, 0, 0);
        pRenderPassList.AddHead(pPass);
        iLastRenderPassState = ((UInt16)BSShaderManager::usRenderMode << 8) | aiEnabledPasses;
    }
    return &pRenderPassList;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007EFA80 XB1.2.1 0x82709EB8 PC1.2 0x007FECD0 PC1.1 0x00893D60 PC1.0 0x00893AD0 XB1.0 ?.
PrecipitationShaderProperty::PrecipitationShaderProperty(SInt32 aiParticleCount, float afRotationSpeed, NiPoint3& akVelocity, NiPoint3& akMin, NiPoint3& akMax, PrecipitationType aePrecipType, NiBillboardNode::FaceMode aeFaceMode)
    : iParticleCount(aiParticleCount), fRotationSpeed(afRotationSpeed), kMin(akMin), kMax(akMax), kVelocity(akVelocity),
      spBaseTexture(0), TextureClampMode(D3DTADDRESS_CLAMP)
{
    ePrecipType = aePrecipType;
    eFaceMode = aeFaceMode ? NiBillboardNode::ROTATE_ABOUT_UP : NiBillboardNode::ALWAYS_FACE_CAMERA;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007EFE90 XB1.2.1 0x8270A3E0 PC1.2 0x007FF0E0 PC1.1 0x00894150 PC1.0 0x00893EC0 XB1.0 ?.
bool PrecipitationShaderProperty::SetupGeometry(NiGeometry* apGeometry)
{
    NiGeometry* pView = (NiGeometry*)apGeometry;
    NiPropertyState* ppropstate = pView->GetPropertyState();
    if (!ppropstate)
    {
        apGeometry->UpdateProperties();
        ppropstate = pView->GetPropertyState();
    }
    NiTexturingProperty* ptexprop = (NiTexturingProperty*)ppropstate->GetAt(NiPropertyState::TEXTURING);
    if (ptexprop)
    {
        spBaseTexture = (NiRefObject*)ptexprop->GetBaseTexture();
        SetClampNI(ptexprop->GetBaseClampMode());
        apGeometry->DetachProperty(ptexprop);
        return true;
    }
    return false;
}

// Gets the file name of a texture.
// Defined in BSShared/BSUtilities.cpp.
namespace BSUtilities { const char* GetTextureName(NiTexture* apTexture); }

// Folded helper shared with NiBillboardNode.
// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007EFF80 XB1.2.1 0x8270A1D0 PC1.2 0x007FF1D0 PC1.1 0x00894270 PC1.0 0x00893FE0 XB1.0 ?.
void PrecipitationShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(NiGetViewerString("iParticleCount", (int)iParticleCount));
    if (spBaseTexture != 0)
    {
        const char* pcName = BSUtilities::GetTextureName((NiTexture*)(NiRefObject*)spBaseTexture);
        if (pcName)
            apStrings->Add(NiGetViewerString("base texture", pcName));
        else
            apStrings->Add(NiGetViewerString("base texture", (const void*)(NiRefObject*)spBaseTexture));
    }
    if ((NiTexturingProperty::ClampMode)GetClampNI() == NiTexturingProperty::CLAMP_S_CLAMP_T)
        apStrings->Add(NiGetViewerString("clamp", true));
    apStrings->Add(NiBillboardNode::GetViewerString("billboard mode", eFaceMode));
}

// FUNCTION PC1.2.1 0x007EFB30 XB1.2.1 0x82709F88 PC1.2 0x007FED80 PC1.1 0x00893E10 PC1.0 0x00893B80 XB1.0 ?.
PrecipitationShaderProperty::~PrecipitationShaderProperty()
{
    iParticleCount = 0;
    spBaseTexture = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007EFA70 XB1.2.1 0x82709EA0 PC1.2 0x007FECC0 PC1.1 0x00809690 PC1.0 0x00809560 XB1.0 ?.
SInt32 WaterShaderDisplacement::GetShaderType()
{
    return 0xF;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007EFA70 XB1.2.1 ? PC1.2 F0x007FECC0 PC1.1 F0x00809690 PC1.0 F0x00809560 XB1.0 ?.
SInt32 PrecipitationShaderProperty::GetShaderPropertyType()
{
    return 15;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EF980 XB1.2.1 ? PC1.2 0x007FEBE0 PC1.1 0x00893C40 PC1.0 0x008939B0 XB1.0 ?.
void PrecipitationShaderProperty::GetParameters(NiPoint3& arVelocity, NiPoint3& arMin, NiPoint3& arMax, float& arRotationSpeed)
{
    arVelocity = kVelocity;
    arMin = kMin;
    arMax = kMax;
    arRotationSpeed = fRotationSpeed;
}
