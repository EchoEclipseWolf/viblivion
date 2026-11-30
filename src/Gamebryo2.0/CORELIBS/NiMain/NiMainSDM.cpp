// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiMainSDM.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/BSPackedAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBooleanExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBSPNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColorExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDitherProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatsExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFogProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegersExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLinesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMainSDM.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticles.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRangeLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRendererSpecificProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiShadeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSortAdjustNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSpecularProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSpotLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStringExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStringsExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSwitchNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSwitchStringExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTextureEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVectorExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertWeightsExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00731260 XB1.2.1 0x8262A760 PC1.2 0x009016F0 PC1.1 0x0078BA90 PC1.0 0x0078BCF0 XB1.0 ?.
void NiTAbstractPoolAllocator<unsigned int>::_SDMShutdown()
{
    NiTAbstractPoolAllocator<unsigned int>::AllocNode* pkCurr = ms_pkBlockHeader;
    while (pkCurr)
    {
        NiTAbstractPoolAllocator<unsigned int>::AllocNode* pkNext = pkCurr->m_pkNext;
        operator delete(pkCurr);
        pkCurr = pkNext;
    }
    ms_pkBlockHeader = 0;
    ms_pkFreeMem = 0;
}

#ifdef WIN32
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#endif

bool NiMainSDM::ms_bInitialized = false;

// GLOBAL PC1.2.1 0x00B3FFB4 XB1.2.1 0x82A85818 PC1.2 0x00BA4F38 PC1.1 0x00B65650 PC1.0 0x00B4B9D8 XB1.0 ? `NiMainSDM::NiMainSDM'::`2'::siCounter. Name src: Gamebryo 1.2.2.6
// Args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007315F0 XB1.2.1 0x8262ABA8 PC1.2 0x00901A80 PC1.1 0x0078BE20 PC1.0 0x0078C080 XB1.0 ?.
NiMainSDM::NiMainSDM()
{
    static int siCounter = 0;
    if (siCounter++ == 0)
    {
        NiStaticDataManager::SetRootLibrary(NiMainSDM::Init,
            NiMainSDM::Shutdown);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00730D80 XB1.2.1 0x8262A128 PC1.2 0x00901210 PC1.1 0x0078B5B0 PC1.0 0x0078B810 XB1.0 ?.
void NiMainSDM::Init()
{
    NiImplementSDMInitCheck();

    NiAlphaProperty::_SDMInit();
    NiFogProperty::_SDMInit();
    NiMaterialProperty::_SDMInit();
    NiRendererSpecificProperty::_SDMInit();
    NiShadeProperty::_SDMInit();
    NiStencilProperty::_SDMInit();
    NiTexturingProperty::_SDMInit();
    NiVertexColorProperty::_SDMInit();
    NiWireframeProperty::_SDMInit();
    NiZBufferProperty::_SDMInit();

    NiImageConverter::_SDMInit();

    NiStream::_SDMInit();
    NiStream::RegisterLoader("BSPackedAdditionalGeometryData", BSPackedAdditionalGeometryData::CreateObject);
    NiStream::RegisterLoader("NiAdditionalGeometryData", NiAdditionalGeometryData::CreateObject);
    NiStream::RegisterLoader("NiAlphaAccumulator", NiAlphaAccumulator::CreateObject);
    NiStream::RegisterLoader("NiAlphaProperty", NiAlphaProperty::CreateObject);
    NiStream::RegisterLoader("NiAmbientLight", NiAmbientLight::CreateObject);
    NiStream::RegisterLoader("NiAutoNormalParticles", NiParticles::CreateObject);
    NiStream::RegisterLoader("NiAutoNormalParticlesData", NiParticlesData::CreateObject);
    NiStream::RegisterLoader("NiBillboardNode", NiBillboardNode::CreateObject);
    NiStream::RegisterLoader("NiBinaryExtraData", NiBinaryExtraData::CreateObject);
    NiStream::RegisterLoader("NiBooleanExtraData", NiBooleanExtraData::CreateObject);
    NiStream::RegisterLoader("NiBSPNode", NiBSPNode::CreateObject);
    NiStream::RegisterLoader("NiCamera", NiCamera::CreateObject);
    NiStream::RegisterLoader("NiClusterAccumulator", NiAlphaAccumulator::CreateObject);
    NiStream::RegisterLoader("NiCollisionSwitch", NiNode::CreateObject);
    NiStream::RegisterLoader("NiColorExtraData", NiColorExtraData::CreateObject);
    NiStream::RegisterLoader("NiDefaultAVObjectPalette", NiDefaultAVObjectPalette::CreateObject);
    NiStream::RegisterLoader("NiDirectionalLight", NiDirectionalLight::CreateObject);
    NiStream::RegisterLoader("NiDitherProperty", NiDitherProperty::CreateObject);
    NiStream::RegisterLoader("NiExtraData", NiExtraData::CreateObject);
    NiStream::RegisterLoader("NiFloatExtraData", NiFloatExtraData::CreateObject);
    NiStream::RegisterLoader("NiFloatsExtraData", NiFloatsExtraData::CreateObject);
    NiStream::RegisterLoader("NiFogProperty", NiFogProperty::CreateObject);
    NiStream::RegisterLoader("NiIntegerExtraData", NiIntegerExtraData::CreateObject);
    NiStream::RegisterLoader("NiIntegersExtraData", NiIntegersExtraData::CreateObject);
    NiStream::RegisterLoader("NiLODNode", NiLODNode::CreateObject);
    NiStream::RegisterLoader("NiLines", NiLines::CreateObject);
    NiStream::RegisterLoader("NiLinesData", NiLinesData::CreateObject);
    NiStream::RegisterLoader("NiMaterialProperty", NiMaterialProperty::CreateObject);
    NiStream::RegisterLoader("NiNode", NiNode::CreateObject);
    NiStream::RegisterLoader("NiPalette", NiPalette::CreateObject);
    NiStream::RegisterLoader("NiParticleMeshes", NiParticleMeshes::CreateObject);
    NiStream::RegisterLoader("NiParticleMeshesData", NiParticleMeshesData::CreateObject);
    NiStream::RegisterLoader("NiParticles", NiParticles::CreateObject);
    NiStream::RegisterLoader("NiParticlesData", NiParticlesData::CreateObject);
    NiStream::RegisterLoader("NiPixelData", NiPixelData::CreateObject);
    NiStream::RegisterLoader("NiPointLight", NiPointLight::CreateObject);
    NiStream::RegisterLoader("NiRangeLODData", NiRangeLODData::CreateObject);
    NiStream::RegisterLoader("NiRendererSpecificProperty", NiRendererSpecificProperty::CreateObject);
    NiStream::RegisterLoader("NiRotatingParticles", NiParticles::CreateObject);
    NiStream::RegisterLoader("NiRotatingParticlesData", NiParticlesData::CreateOldRotatingParticlesObject);
    NiStream::RegisterLoader("NiScreenLODData", NiScreenLODData::CreateObject);
    NiStream::RegisterLoader("NiScreenElements", NiScreenElements::CreateObject);
    NiStream::RegisterLoader("NiScreenTexture", NiScreenTexture::CreateObject);
    NiStream::RegisterLoader("NiShadeProperty", NiShadeProperty::CreateObject);
    NiStream::RegisterLoader("NiSkinData", NiSkinData::CreateObject);
    NiStream::RegisterLoader("NiSkinInstance", NiSkinInstance::CreateObject);
    NiStream::RegisterLoader("NiSkinPartition", NiSkinPartition::CreateObject);
    NiStream::RegisterLoader("NiSortAdjustNode", NiSortAdjustNode::CreateObject);
    NiStream::RegisterLoader("NiSourceTexture",
        NiSourceTexture::CreateObject);
    NiStream::RegisterLoader("NiSourceCubeMap",
        NiSourceCubeMap::CreateObject);
    NiStream::RegisterLoader("NiSpecularProperty", NiSpecularProperty::CreateObject);
    NiStream::RegisterLoader("NiSpotLight", NiSpotLight::CreateObject);
    NiStream::RegisterLoader("NiStencilProperty", NiStencilProperty::CreateObject);
    NiStream::RegisterLoader("NiStringExtraData", NiStringExtraData::CreateObject);
    NiStream::RegisterLoader("NiStringsExtraData", NiStringsExtraData::CreateObject);
    NiStream::RegisterLoader("NiSwitchNode", NiSwitchNode::CreateObject);
    NiStream::RegisterLoader("NiSwitchStringExtraData", NiSwitchStringExtraData::CreateObject);
    NiStream::RegisterLoader("NiTextureEffect", NiTextureEffect::CreateObject);
    NiStream::RegisterLoader("NiTexturingProperty", NiTexturingProperty::CreateObject);
    NiStream::RegisterLoader("NiTriShape", NiTriShape::CreateObject);
    NiStream::RegisterLoader("NiTriShapeData", NiTriShapeData::CreateObject);
    NiStream::RegisterLoader("NiTriShapeDynamicData", NiTriShapeDynamicData::CreateObject);
    NiStream::RegisterLoader("NiTriStrips", NiTriStrips::CreateObject);
    NiStream::RegisterLoader("NiTriStripsData", NiTriStripsData::CreateObject);
    NiStream::RegisterLoader("NiTriStripsDynamicData", NiTriStripsDynamicData::CreateObject);
    NiStream::RegisterLoader("NiVectorExtraData", NiVectorExtraData::CreateObject);
    NiStream::RegisterLoader("NiVertexColorProperty", NiVertexColorProperty::CreateObject);
    NiStream::RegisterLoader("NiVertWeightsExtraData", NiVertWeightsExtraData::CreateObject);
    NiStream::RegisterLoader("NiWireframeProperty", NiWireframeProperty::CreateObject);
    NiStream::RegisterLoader("NiZBufferProperty", NiZBufferProperty::CreateObject);
    NiStream::RegisterLoader("NiScreenSpaceCamera", NiScreenSpaceCamera::CreateObject);
    NiStream::RegisterLoader("NiScreenGeometry", NiScreenGeometry::CreateObject);
    NiStream::RegisterLoader("NiScreenGeometryData", NiScreenGeometryData::CreateObject);
    NiStream::RegisterLoader("NiScreenPolygon", NiScreenPolygon::CreateObject);

    NiScreenGeometryData::_SDMInit();

    NiTexture::RendererData::_SDMInit();

    NiPoint3::_SDMInit();

#if defined(WIN32) && !defined(_XENON)
// identify processor to ensure that optimizations for it are installed
    NiProcessorSpecificCode::OptimizeMainEngineForProcessor();
#ifdef _DEBUG
    char acStr[256];
    NiSprintf(acStr, 256, "Gamebryo Processor Detection:  Processor is: %s\n",
        NiProcessorSpecificCode::GetIdentityString());
    ((void)0);
#endif // #ifdef _DEBUG
#endif // #ifdef WIN32
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00731290 XB1.2.1 0x8262A7C0 PC1.2 0x00901720 PC1.1 0x0078BAC0 PC1.0 0x0078BD20 XB1.0 ?.
void NiMainSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiStream::UnregisterLoader("BSPackedAdditionalGeometryData");
    NiStream::UnregisterLoader("NiAdditionalGeometryData");
    NiStream::UnregisterLoader("NiAlphaAccumulator");
    NiStream::UnregisterLoader("NiAlphaProperty");
    NiStream::UnregisterLoader("NiAmbientLight");
    NiStream::UnregisterLoader("NiAutoNormalParticles");
    NiStream::UnregisterLoader("NiAutoNormalParticlesData");
    NiStream::UnregisterLoader("NiBillboardNode");
    NiStream::UnregisterLoader("NiBinaryExtraData");
    NiStream::UnregisterLoader("NiBooleanExtraData");
    NiStream::UnregisterLoader("NiBSPNode");
    NiStream::UnregisterLoader("NiCamera");
    NiStream::UnregisterLoader("NiClusterAccumulator");
    NiStream::UnregisterLoader("NiCollisionSwitch");
    NiStream::UnregisterLoader("NiColorExtraData");
    NiStream::UnregisterLoader("NiDefaultAVObjectPalette");
    NiStream::UnregisterLoader("NiDirectionalLight");
    NiStream::UnregisterLoader("NiDitherProperty");
    NiStream::UnregisterLoader("NiExtraData");
    NiStream::UnregisterLoader("NiFloatExtraData");
    NiStream::UnregisterLoader("NiFloatsExtraData");
    NiStream::UnregisterLoader("NiFogProperty");
    NiStream::UnregisterLoader("NiIntegerExtraData");
    NiStream::UnregisterLoader("NiIntegersExtraData");
    NiStream::UnregisterLoader("NiLODNode");
    NiStream::UnregisterLoader("NiLines");
    NiStream::UnregisterLoader("NiLinesData");
    NiStream::UnregisterLoader("NiMaterialProperty");
    NiStream::UnregisterLoader("NiNode");
    NiStream::UnregisterLoader("NiPalette");
    NiStream::UnregisterLoader("NiParticleMeshes");
    NiStream::UnregisterLoader("NiParticleMeshesData");
    NiStream::UnregisterLoader("NiParticles");
    NiStream::UnregisterLoader("NiParticlesData");
    NiStream::UnregisterLoader("NiPixelData");
    NiStream::UnregisterLoader("NiPointLight");
    NiStream::UnregisterLoader("NiRangeLODData");
    NiStream::UnregisterLoader("NiRendererSpecificProperty");
    NiStream::UnregisterLoader("NiRotatingParticles");
    NiStream::UnregisterLoader("NiRotatingParticlesData");
    NiStream::UnregisterLoader("NiScreenLODData");
    NiStream::UnregisterLoader("NiScreenTexture");
    NiStream::UnregisterLoader("NiShadeProperty");
    NiStream::UnregisterLoader("NiSkinData");
    NiStream::UnregisterLoader("NiSkinInstance");
    NiStream::UnregisterLoader("NiSkinPartition");
    NiStream::UnregisterLoader("NiSortAdjustNode");
    NiStream::UnregisterLoader("NiScreenElements");
    NiStream::UnregisterLoader("NiSourceTexture");
    NiStream::UnregisterLoader("NiSpecularProperty");
    NiStream::UnregisterLoader("NiSpotLight");
    NiStream::UnregisterLoader("NiStencilProperty");
    NiStream::UnregisterLoader("NiStringExtraData");
    NiStream::UnregisterLoader("NiStringsExtraData");
    NiStream::UnregisterLoader("NiSwitchNode");
    NiStream::UnregisterLoader("NiSwitchStringExtraData");
    NiStream::UnregisterLoader("NiTextureEffect");
    NiStream::UnregisterLoader("NiTexturingProperty");
    NiStream::UnregisterLoader("NiTriShape");
    NiStream::UnregisterLoader("NiTriShapeData");
    NiStream::UnregisterLoader("NiTriShapeDynamicData");
    NiStream::UnregisterLoader("NiTriStrips");
    NiStream::UnregisterLoader("NiTriStripsData");
    NiStream::UnregisterLoader("NiTriStripsDynamicData");
    NiStream::UnregisterLoader("NiVectorExtraData");
    NiStream::UnregisterLoader("NiVertexColorProperty");
    NiStream::UnregisterLoader("NiVertWeightsExtraData");
    NiStream::UnregisterLoader("NiWireframeProperty");
    NiStream::UnregisterLoader("NiZBufferProperty");
    NiStream::UnregisterLoader("NiScreenGeometry");
    NiStream::UnregisterLoader("NiScreenGeometryData");
    NiStream::UnregisterLoader("NiScreenPolygon");
    NiStream::UnregisterLoader("NiScreenSpaceCamera");
    NiAlphaProperty::_SDMShutdown();
    NiFogProperty::_SDMShutdown();
    NiMaterialProperty::_SDMShutdown();
    NiRendererSpecificProperty::_SDMShutdown();
    NiShadeProperty::_SDMShutdown();
    NiStencilProperty::_SDMShutdown();
    NiTexturingProperty::_SDMShutdown();
    NiVertexColorProperty::_SDMShutdown();
    NiWireframeProperty::_SDMShutdown();
    NiZBufferProperty::_SDMShutdown();

    NiImageConverter::_SDMShutdown();
    NiStream::_SDMShutdown();
    NiRenderer::_SDMShutdown();

    NiScreenGeometryData::_SDMShutdown();
    NiTexture::RendererData::ShutdownReplacementData();
    NiPoint3::_SDMShutdown();
    NiTPointerAllocator<unsigned int>::_SDMShutdown();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709CE0 XB1.2.1 ? PC1.2 F0x008FB880 PC1.1 F0x007DF5B0 PC1.0 F0x007DF4E0 XB1.0 ?.
void NiScreenGeometry::LinkObject(NiStream& kStream)
{
    NiTriShape::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709CF0 XB1.2.1 ? PC1.2 F0x008FB890 PC1.1 F0x007DF5C0 PC1.0 F0x007DF4F0 XB1.0 ?.
bool NiScreenGeometry::RegisterStreamables(NiStream& kStream)
{
    return NiTriShape::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00738890 XB1.2.1 ? PC1.2 F0x008FB8A0 PC1.1 F0x007DF5D0 PC1.0 F0x007DF500 XB1.0 ?.
void NiScreenGeometry::SaveBinary(NiStream& kStream)
{
    NiTriShape::SaveBinary(kStream);
}







// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiStream::BackgroundLoadOnExit(void)
{
}
