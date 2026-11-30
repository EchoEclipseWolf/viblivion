// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiUnsharedGeometryGroup.h).
#ifndef GAMEBRYO_NIUNSHAREDGEOMETRYGROUP_H
#define GAMEBRYO_NIUNSHAREDGEOMETRYGROUP_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryGroup.h"

// Type location src: FNV PDB.
// CLASS NiUnsharedGeometryGroup. Name src: EXE
class NiUnsharedGeometryGroup : public NiGeometryGroup
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0060D0A0 XB1.2.1 ? PC1.2 0x009569D0 PC1.1 F0x005287E0 PC1.0 0x00463110 XB1.0 ?.
    virtual void Purge();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077DD70 XB1.2.1 ? PC1.2 0x008BFCD0 PC1.1 0x006E2BB0 PC1.0 0x006E2C00 XB1.0 ?.
    virtual void AddObject(NiScreenTexture* pkScreenTexture);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0077DA00 XB1.2.1 ? PC1.2 0x008BFDA0 PC1.1 F0x006E2840 PC1.0 F0x006E2890 XB1.0 ?.
    virtual void AddObject(NiGeometryData* pkData, NiSkinInstance* pkSkinInstance, NiSkinPartition::Partition* pkPartition);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0077DAF0 XB1.2.1 ? PC1.2 F0x008BFA80 PC1.1 F0x006E2940 PC1.0 0x006E2D00 XB1.0 ?.
    virtual void RemoveObject(NiGeometryData* pkData);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiGeometryGroup::RemoveObject -> RemoveBuffer; NULL -> 0).
    // FUNCTION PC1.2.1 F0x0077DD40 XB1.2.1 ? PC1.2 F0x008BF820 PC1.1 F0x006E25E0 PC1.0 F0x006E2BD0 XB1.0 ?.
    virtual void RemoveObject(NiSkinPartition::Partition* pkPartition);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiGeometryGroup::RemoveObject -> RemoveBuffer; NULL -> 0).
    // FUNCTION PC1.2.1 F0x0077D810 XB1.2.1 ? PC1.2 F0x008BF890 PC1.1 F0x006E2650 PC1.0 0x006E2C50 XB1.0 ?.
    virtual void RemoveObject(NiScreenTexture* pkScreenTexture);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; -NIMETRICS_DX9RENDERER_AGGREGATEVALUE; VERTEX_BUFFER_SIZE,uiBufferSize -> (void)0).
    // FUNCTION PC1.2.1 0x0077DE40 XB1.2.1 0x825E32B8 PC1.2 0x008BFE90 PC1.1 0x006E2C80 PC1.0 0x006E2D30 XB1.0 ?.
    virtual NiVBChip* CreateChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
    // FUNCTION PC1.2.1 0x0077DEE0 XB1.2.1 ? PC1.2 0x008BFF30 PC1.1 0x006E2D20 PC1.0 0x006E2DD0 XB1.0 ?.
    virtual void ReleaseChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0069D990 XB1.2.1 ? PC1.2 0x004D9B30 PC1.1 0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsDynamic();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiUnsharedGeometryGroup() throw();

    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
    // FUNCTION PC1.2.1 0x0077DE00 XB1.2.1 0x825E3110 PC1.2 0x008BFD60 PC1.1 0x006E2C40 PC1.0 0x006E2CC0 XB1.0 ?.
    static NiGeometryGroup* Create();

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiUnsharedGeometryGroup() throw() {}

    // GLOBAL PC1.2.1 0x00B428A0 XB1.2.1 ? PC1.2 0x00BA3ECC PC1.1 0x00B00EC0 PC1.0 0x00AE7240 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiUnsharedGeometryGroup* ms_pkGroup;
};

#endif
