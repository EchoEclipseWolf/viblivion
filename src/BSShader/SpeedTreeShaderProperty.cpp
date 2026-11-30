// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/speedtreeshaderproperty.cpp).
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/GethitShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeLeafShaderProperty.h"
#include "BSShader/SpeedTreeShaderProperty.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"

// INIT PC1.2.1 0x00A11B40 XB1.2.1 ? PC1.2 0x00A05110 PC1.1 0x009EE720 PC1.0 0x009DD0D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B468D4 XB1.2.1 0x82A8B048 PC1.2 0x00BA2454 PC1.1 0x00B6C888 PC1.0 0x00B52C00 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SpeedTreeShaderLightingProperty, BSShaderLightingProperty);

// INIT PC1.2.1 0x00A11B20 XB1.2.1 ? PC1.2 0x00A050F0 PC1.1 0x009EE700 PC1.0 0x009DD0B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B468DC XB1.2.1 ? PC1.2 0x00BA245C PC1.1 0x00B6C890 PC1.0 0x00B52C08 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SpeedTreeShaderPPLightingProperty, BSShaderPPLightingProperty);
#include "TESShared/ModelLoader.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>

// FUNCTION PC1.2.1 0x007F23D0 XB1.2.1 ? PC1.2 0x00801660 PC1.1 0x00896430 PC1.0 0x008961B0 XB1.0 ?.
STSPData::~STSPData()
{
    if (pWindInfo && sVertexCount > 0)
        operator delete(pWindInfo);
}

// FUNCTION PC1.2.1 0x007F2360 XB1.2.1 0x8270BEC8 PC1.2 0x008015E0 PC1.1 0x00896350 PC1.0 0x008960D0 XB1.0 ?.
STSPData::STSPData()
{
    pWindInfo = 0;
    sVertexCount = 0;
}

// FUNCTION PC1.2.1 0x007F27A0 XB1.2.1 0x8270C338 PC1.2 0x00801A30 PC1.1 0x008967F0 PC1.0 0x00896570 XB1.0 ?.

// FUNCTION PC1.2.1 0x007F27C0 XB1.2.1 0x8270C388 PC1.2 0x00801A50 PC1.1 0x00896810 PC1.0 0x00896590 XB1.0 ?.

// FUNCTION PC1.2.1 0x007F2690 XB1.2.1 0x8270C248 PC1.2 0x00801920 PC1.1 0x008966F0 PC1.0 0x00896470 XB1.0 ?.
SpeedTreeShaderLightingProperty::~SpeedTreeShaderLightingProperty()
{
    spDataA4 = 0;
    spBaseTexture = 0;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F25A0 XB1.2.1 0x8270C158 PC1.2 0x00801830 PC1.1 0x00896610 PC1.0 0x00896390 XB1.0 ?.
SpeedTreeShaderLightingProperty::SpeedTreeShaderLightingProperty(STSPData* apData)
{
    spDataA4 = apData;
    spBaseTexture = 0;
    TextureClampMode = D3DTADDRESS_WRAP;
}

// FUNCTION PC1.2.1 0x007F24E0 XB1.2.1 0x8270C0B0 PC1.2 0x00801770 PC1.1 0x00896560 PC1.0 0x008962E0 XB1.0 ?.
SpeedTreeShaderPPLightingProperty::~SpeedTreeShaderPPLightingProperty()
{
    m_spData = 0;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F23A0 XB1.2.1 ? PC1.2 0x00801620 PC1.1 0x008963D0 PC1.0 0x00896150 XB1.0 ?.
void SpeedTreeShaderPPLightingProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderPPLightingProperty::GetViewerStrings(apStrings);
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2420 XB1.2.1 0x8270BFE8 PC1.2 0x008016B0 PC1.1 0x00896450 PC1.0 0x008961D0 XB1.0 ?.
SpeedTreeShaderPPLightingProperty::SpeedTreeShaderPPLightingProperty(STSPData* apData)
{
    m_spData = apData;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F23B0 XB1.2.1 0x82709DF8 PC1.2 F0x007FEC40 PC1.1 0x008963E0 PC1.0 0x00896160 XB1.0 ?.
UInt32 SpeedTreeShaderLightingProperty::GetClampNI()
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
