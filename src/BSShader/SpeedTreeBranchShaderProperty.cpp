// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/speedtreebranchshaderproperty.cpp).
#include "BSShader/BSShaderProperty.h"
#include "BSShader/SpeedTreeBranchShaderProperty.h"
#include "BSShader/SpeedTreeShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x007F2150 XB1.2.1 0x8270C4B0 PC1.2 0x008013D0 PC1.1 0x008968F0 PC1.0 0x00896670 XB1.0 ?.

// INIT PC1.2.1 0x00A11B00 XB1.2.1 ? PC1.2 0x00A050D0 PC1.1 0x009EE740 PC1.0 0x009DD0F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B468C8 XB1.2.1 0x82A8B050 PC1.2 0x00BA2448 PC1.1 0x00B6C898 PC1.0 0x00B52C10 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SpeedTreeBranchShaderProperty, SpeedTreeShaderPPLightingProperty);

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2060 XB1.2.1 0x8270C418 PC1.2 0x008012E0 PC1.1 0x00896870 PC1.0 0x008965F0 XB1.0 ?.
void SpeedTreeBranchShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    SpeedTreeShaderPPLightingProperty::GetViewerStrings(apStrings);
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2030 XB1.2.1 0x8270C3D8 PC1.2 0x008012B0 PC1.1 0x00896830 PC1.0 0x008965B0 XB1.0 ?.
SpeedTreeBranchShaderProperty::SpeedTreeBranchShaderProperty(STSPData* apData)
    : SpeedTreeShaderPPLightingProperty(apData)
{
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2070 XB1.2.1 0x8270C420 PC1.2 0x008012F0 PC1.1 0x00896880 PC1.0 0x00896600 XB1.0 ?.
SpeedTreeBranchShaderProperty* SpeedTreeBranchShaderProperty::CreateCopy()
{
    return new SpeedTreeBranchShaderProperty(GetData());
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2180 XB1.2.1 0x8270C510 PC1.2 0x00801400 PC1.1 0x00896910 PC1.0 0x00896690 XB1.0 ?.
NiObject* SpeedTreeBranchShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    SpeedTreeBranchShaderProperty* pClone = new SpeedTreeBranchShaderProperty(GetData());
    BSShaderPPLightingProperty::CopyMembers(pClone, arCloneData);
    return pClone;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2210 XB1.2.1 0x8270C588 PC1.2 0x00801490 PC1.1 0x00896990 PC1.0 0x00896710 XB1.0 ?.
NiAdditionalGeometryData* SpeedTreeBranchShaderProperty::CreateRendererSpecificProperty(NiGeometry* apGeometry)
{
    if (apGeometry && (UInt16)apGeometry->GetModelData()->GetVertexCount() <= (UInt16)GetVertexCount())
    {
        UInt32 uiCount = apGeometry->GetModelData()->GetVertexCount();
        NiAdditionalGeometryData* pData = new NiAdditionalGeometryData((UInt16)uiCount, 3);
        pData->SetDataBlockCount(3);
        UInt32 uiSize = uiCount * 12;
        pData->SetDataBlock(0, (UInt8*)((TangentSpaceData*)spTangentSpaceData)->pTangentExtraData, uiSize, false);
        pData->SetDataStream(0, 0, 0, 3, uiCount, 12, 12);
        pData->SetDataBlock(1, (UInt8*)((TangentSpaceData*)spTangentSpaceData)->pBinormalExtraData, uiSize, false);
        pData->SetDataStream(1, 1, 0, 3, uiCount, 12, 12);
        pData->SetDataBlock(2, (UInt8*)(uintptr_t)GetWindInfo(), uiCount << 4, false);
        pData->SetDataStream(2, 2, 0, 4, uiCount, 16, 16);
        return pData;
    }
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F20E0 XB1.2.1 0x822BE0B8 PC1.2 0x00801360 PC1.1 0x00895EA0 PC1.0 0x00895C20 XB1.0 ?.
STSPData* SpeedTreeShaderPPLightingProperty::GetData() { return m_spData; }

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F20F0 XB1.2.1 0x8270C058 PC1.2 0x00801370 PC1.1 0x00896500 PC1.0 0x00896280 XB1.0 ?.
D3DXVECTOR4* SpeedTreeShaderPPLightingProperty::GetWindInfo()
{
    STSPData* pData = m_spData;
    return m_spData ? pData->pWindInfo : 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2110 XB1.2.1 0x8270C078 PC1.2 0x00801390 PC1.1 0x00896520 PC1.0 0x008962A0 XB1.0 ?.
UInt32 SpeedTreeShaderPPLightingProperty::GetVertexCount()
{
    STSPData* pData = m_spData;
    return m_spData ? pData->sVertexCount : 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2130 XB1.2.1 0x8270C098 PC1.2 0x008013B0 PC1.1 0x00896540 PC1.0 0x008962C0 XB1.0 ?.
void SpeedTreeShaderPPLightingProperty::SetData(D3DXVECTOR4* apWindInfo, UInt16 asVertexCount)
{
    STSPData* pData = m_spData;
    if (m_spData)
    {
        pData->pWindInfo = apWindInfo;
        pData->sVertexCount = asVertexCount;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004059C0 XB1.2.1 ? PC1.2 F0x004129A0 PC1.1 F0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
SInt32 SpeedTreeBranchShaderProperty::GetShaderPropertyType()
{
    return 7;
}
