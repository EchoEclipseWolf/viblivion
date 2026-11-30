// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiStaticGeometryGroup.h).
#ifndef GAMEBRYO_NISTATICGEOMETRYGROUP_H
#define GAMEBRYO_NISTATICGEOMETRYGROUP_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"

// Type location src: FNV PDB.
// CLASS NiStaticGeometryGroup. Name src: EXE
class NiStaticGeometryGroup : public NiGeometryGroup
{
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D980 XB1.2.1 0x825E2868 PC1.2 0x008BFA00 PC1.1 0x006E27B0 PC1.0 0x006E2800 XB1.0 ?.
    virtual void Purge();
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077D7D0 XB1.2.1 0x825E3188 PC1.2 0x008BF850 PC1.1 0x006E2610 PC1.0 0x006E2680 XB1.0 ?.
    virtual void AddObject(NiScreenTexture* pkScreenTexture);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077DA00 XB1.2.1 ? PC1.2 F0x008BFDA0 PC1.1 0x006E2840 PC1.0 0x006E2890 XB1.0 ?.
    virtual void AddObject(NiGeometryData* pkData, NiSkinInstance* pkSkinInstance, NiSkinPartition::Partition* pkPartition);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiGeometryGroup::RemoveObject -> RemoveBuffer; NiDelete -> delete).
    // FUNCTION PC1.2.1 0x0077DAF0 XB1.2.1 0x825E2930 PC1.2 0x008BFA80 PC1.1 0x006E2940 PC1.0 F0x006E2D00 XB1.0 ?.
    virtual void RemoveObject(NiGeometryData* pkData);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiGeometryGroup::RemoveObject -> RemoveBuffer; NiDelete -> delete).
    // FUNCTION PC1.2.1 0x0077DD40 XB1.2.1 0x825E3038 PC1.2 0x008BF820 PC1.1 0x006E25E0 PC1.0 0x006E2BD0 XB1.0 ?.
    virtual void RemoveObject(NiSkinPartition::Partition* pkPartition);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiGeometryGroup::RemoveObject -> RemoveBuffer; NULL -> 0).
    // FUNCTION PC1.2.1 0x0077D810 XB1.2.1 0x825E3258 PC1.2 0x008BF890 PC1.1 0x006E2650 PC1.0 F0x006E2C50 XB1.0 ?.
    virtual void RemoveObject(NiScreenTexture* pkScreenTexture);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0077DB20 XB1.2.1 ? PC1.2 0x008BFAB0 PC1.1 0x006E2970 PC1.0 0x006E2990 XB1.0 ?.
    virtual NiVBChip* CreateChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0077D840 XB1.2.1 0x825E2A50 PC1.2 0x008BF8C0 PC1.1 0x006E2680 PC1.0 0x006E26C0 XB1.0 ?.
    virtual void ReleaseChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 0x006E2710 XB1.0 ?.
    virtual bool IsDynamic();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiStaticGeometryGroup() throw();

    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
    // FUNCTION PC1.2.1 0x0077DD20 XB1.2.1 0x825E2FF0 PC1.2 0x008BFCB0 PC1.1 0x006E2B90 PC1.0 0x006E2BB0 XB1.0 ?.
    static NiGeometryGroup* Create();

protected:
    // FUNCTION PC1.2.1 0x0077DC80 XB1.2.1 0x825E2C38 PC1.2 0x008BFC10 PC1.1 0x006E2B30 PC1.0 0x006E2B50 XB1.0 ?.
    NiStaticGeometryGroup() throw();

    NiTPointerMap<unsigned int, NiVBSet*> m_kSets; // 0C. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiStaticGeometryGroup; Gamebryo 2.3.0.1 / 1.2.2.6).
    enum { INDEX_MASK_STRIDE = 0x80000000, INDEX_MASK_SOFTWAREVP = 0x40000000 };
};

#endif
