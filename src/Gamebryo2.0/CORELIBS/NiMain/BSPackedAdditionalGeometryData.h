// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/BSPackedAdditionalGeometryData.h).
#ifndef GAMEBRYO_BSPACKEDADDITIONALGEOMETRYDATA_H
#define GAMEBRYO_BSPACKEDADDITIONALGEOMETRYDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"

// Type location src: OR PDB.
// CLASS BSPackedAdditionalGeometryData. Name src: EXE
class BSPackedAdditionalGeometryData : public NiAdditionalGeometryData
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum SD_FLAGS
    {
        SD_SKINNED = 1,
        SD_COLOR = 2,
        SD_COMP_VERTICES = 4,
        SD_COMP_NORMALS = 8,
        SD_COMP_TEXCOORDS = 16,
        SD_COMP_COLORS = 32,
        SD_COMP_TANGENTS = 64,
        SD_COMP_BLENDW = 128,
        SD_MAX_PERMUTATIONS = 256,
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00727D50 XB1.2.1 0x8261E0D0 PC1.2 0x008F3680 PC1.1 0x00747200 PC1.0 0x007472F0 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: OR PDB.
    // CLASS NiBSPackedAGDDataBlock. Name src: OR PDB
    class NiBSPackedAGDDataBlock : public NiAdditionalGeometryData::NiAGDDataBlock
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiBSPackedAGDDataBlock() { m_bBSHeap = false; }

        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x00727C30 XB1.2.1 ? PC1.2 0x008F3560 PC1.1 0x007470E0 PC1.0 0x007471D0 XB1.0 ?.
        virtual UInt8* AllocateBuffer(UInt32 size);
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x00727C40 XB1.2.1 ? PC1.2 0x008F3570 PC1.1 0x007470F0 PC1.0 0x007471E0 XB1.0 ?.
        virtual void ProtectBuffer(void* buffer, UInt32 size);
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x00727C80 XB1.2.1 ? PC1.2 0x008F35B0 PC1.1 0x00747130 PC1.0 0x00747220 XB1.0 ?.
        virtual void UnprotectBuffer(void* buffer, UInt32 size);
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x00727CC0 XB1.2.1 ? PC1.2 0x008F35F0 PC1.1 0x00747170 PC1.0 0x00747260 XB1.0 ?.
        virtual void FreeBuffer(void* buffer);
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004C15B0 XB1.2.1 0x821FF3E8 PC1.2 0x004C15C0 PC1.1 0x004B7540 PC1.0 0x004B7690 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00727DD0 XB1.2.1 0x8261E1B0 PC1.2 0x008F3700 PC1.1 0x00747280 PC1.0 0x00747370 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00727E30 XB1.2.1 0x8261E140 PC1.2 0x008F3760 PC1.1 0x007472E0 PC1.0 0x007473D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00727D20 XB1.2.1 0x8261DE28 PC1.2 0x008F3650 PC1.1 0x007471D0 PC1.0 0x007472C0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00727E90 XB1.2.1 0x8261E220 PC1.2 0x008F37C0 PC1.1 0x00747340 PC1.0 0x00747430 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    virtual NiAGDDataBlock* CreateAGDDataBlock();
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004B7570 PC1.0 0x004B76C0 XB1.0 ? BSPackedAdditionalGeometryData::~BSPackedAdditionalGeometryData.
    virtual ~BSPackedAdditionalGeometryData() {}

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSPackedAdditionalGeometryData();

    UInt32 m_uiShaderDeclarationIndex;   // 2C. Name src: OR PDB
    UInt32 m_uiVertexStride;             // 30. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool GetVBReady() const { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetShaderDeclarationIndex() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetShaderDeclarationIndex(UInt32 aShaderDeclarationIndex) { m_uiShaderDeclarationIndex = aShaderDeclarationIndex; }
};

#endif