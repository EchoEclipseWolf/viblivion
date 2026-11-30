// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/BSPackedAdditionalGeometryData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/BSPackedAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A0E0 XB1.2.1 ? PC1.2 0x00A060F0 PC1.1 0x009DD940 PC1.0 0x009CC2F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD98 XB1.2.1 0x82A85704 PC1.2 0x00BA4C98 PC1.1 0x00B630F8 PC1.0 0x00B49478 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSPackedAdditionalGeometryData, NiAdditionalGeometryData);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00727C30 XB1.2.1 ? PC1.2 0x008F3560 PC1.1 0x007470E0 PC1.0 0x007471D0 XB1.0 ?.
UInt8* BSPackedAdditionalGeometryData::NiBSPackedAGDDataBlock::AllocateBuffer(
    UInt32 uiBufferSize)
{
    return
        NiRenderer::GetRenderer()->AllocateVertexBufferMemory(uiBufferSize);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00727C40 XB1.2.1 ? PC1.2 0x008F3570 PC1.1 0x007470F0 PC1.0 0x007471E0 XB1.0 ?.
void BSPackedAdditionalGeometryData::NiBSPackedAGDDataBlock::ProtectBuffer(
    void* pvBuffer, UInt32 uiBufferSize)
{
    if (!pvBuffer && m_bOwnData)
    {
        pvBuffer = m_pucDataBlock;
        uiBufferSize = m_uiDataBlockSize;
    }
    if (!m_bBSHeap)
        NiRenderer::GetRenderer()->ProtectVertexBufferMemory(pvBuffer, uiBufferSize);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00727C80 XB1.2.1 ? PC1.2 0x008F35B0 PC1.1 0x00747130 PC1.0 0x00747220 XB1.0 ?.
void BSPackedAdditionalGeometryData::NiBSPackedAGDDataBlock::UnprotectBuffer(
    void* pvBuffer, UInt32 uiBufferSize)
{
    if (!pvBuffer && m_bOwnData)
    {
        pvBuffer = m_pucDataBlock;
        uiBufferSize = m_uiDataBlockSize;
    }
    if (!m_bBSHeap)
        NiRenderer::GetRenderer()->UnprotectVertexBufferMemory(pvBuffer, uiBufferSize);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00727CC0 XB1.2.1 ? PC1.2 0x008F35F0 PC1.1 0x00747170 PC1.0 0x00747260 XB1.0 ?.
void BSPackedAdditionalGeometryData::NiBSPackedAGDDataBlock::FreeBuffer(
    void* pvBuffer)
{
    if (!pvBuffer && m_bOwnData)
        pvBuffer = m_pucDataBlock;
    NiRenderer::GetRenderer()->FreeVertexBufferMemory(pvBuffer);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSPackedAdditionalGeometryData::BSPackedAdditionalGeometryData()
    : NiAdditionalGeometryData(), m_uiShaderDeclarationIndex(0),
      m_uiVertexStride(0)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00727CF0 XB1.2.1 0x8261DFB8 PC1.2 0x008F3620 PC1.1 0x007471A0 PC1.0 0x00747290 XB1.0 ?.
NiAdditionalGeometryData::NiAGDDataBlock*
BSPackedAdditionalGeometryData::CreateAGDDataBlock()
{
    return new NiBSPackedAGDDataBlock;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00727DD0 XB1.2.1 0x8261E1B0 PC1.2 0x008F3700 PC1.1 0x00747280 PC1.0 0x00747370 XB1.0 ?.
void BSPackedAdditionalGeometryData::LoadBinary(NiStream& kStream)
{
    NiAdditionalGeometryData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uiShaderDeclarationIndex);
    NiStreamLoadBinary(kStream, m_uiVertexStride);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
void BSPackedAdditionalGeometryData::LinkObject(NiStream& kStream)
{ NiAdditionalGeometryData::LinkObject(kStream); }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool BSPackedAdditionalGeometryData::RegisterStreamables(NiStream& kStream)
{ return NiAdditionalGeometryData::RegisterStreamables(kStream); }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00727E30 XB1.2.1 0x8261E140 PC1.2 0x008F3760 PC1.1 0x007472E0 PC1.0 0x007473D0 XB1.0 ?.
void BSPackedAdditionalGeometryData::SaveBinary(NiStream& kStream)
{
    NiAdditionalGeometryData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uiShaderDeclarationIndex);
    NiStreamSaveBinary(kStream, m_uiVertexStride);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00727D20 XB1.2.1 0x8261DE28 PC1.2 0x008F3650 PC1.1 0x007471D0 PC1.0 0x007472C0 XB1.0 ?.
bool BSPackedAdditionalGeometryData::IsEqual(NiObject* pkObject)
{
    if (!NiAdditionalGeometryData::IsEqual(pkObject))
        return false;

    BSPackedAdditionalGeometryData* other =
        static_cast<BSPackedAdditionalGeometryData*>(pkObject);
    if (m_uiShaderDeclarationIndex != other->m_uiShaderDeclarationIndex ||
        m_uiVertexStride != other->m_uiVertexStride)
        return false;

    return true;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00727E90 XB1.2.1 0x8261E220 PC1.2 0x008F37C0 PC1.1 0x00747340 PC1.0 0x00747430 XB1.0 ?.
void BSPackedAdditionalGeometryData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiAdditionalGeometryData::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_uiShaderDeclarationIndex", m_uiShaderDeclarationIndex));
}

// FUNCTION PC1.2.1 0x004C15C0 XB1.2.1 0x821FF380 PC1.2 0x004C15D0 PC1.1 0x004B7550 PC1.0 0x004B76A0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00727D50 XB1.2.1 0x8261E0D0 PC1.2 0x008F3680 PC1.1 0x00747200 PC1.0 0x007472F0 XB1.0 ?.
NiObject* BSPackedAdditionalGeometryData::CreateObject()
{
    return new BSPackedAdditionalGeometryData;
}
