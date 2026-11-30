// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDynamicGeometryGroup.h).
#ifndef GAMEBRYO_NIDYNAMICGEOMETRYGROUP_H
#define GAMEBRYO_NIDYNAMICGEOMETRYGROUP_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"

class NiVBDynamicSet;

// Type location src: FNV PDB.
// CLASS NiDynamicGeometryGroup. Name src: EXE
class NiDynamicGeometryGroup : public NiGeometryGroup
{
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077E130 XB1.2.1 0x825E3430 PC1.2 0x008C01F0 PC1.1 0x006E2F60 PC1.0 0x006E30C0 XB1.0 ?.
    virtual void Purge();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077DF80 XB1.2.1 ? PC1.2 0x008BFFD0 PC1.1 0x006E2DC0 PC1.0 0x006E2E70 XB1.0 ?.
    virtual void AddObject(NiScreenTexture* pkScreenTexture);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077E2D0 XB1.2.1 ? PC1.2 0x008C0390 PC1.1 0x006E3110 PC1.0 0x006E3270 XB1.0 ?.
    virtual void AddObject(NiGeometryData* pkData, NiSkinInstance* pkSkinInstance,
        NiSkinPartition::Partition* pkPartition);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiGeometryGroup::RemoveObject -> RemoveBuffer; RemoveAllVBChips -> ClearVBChips; NULL -> 0).
    // FUNCTION PC1.2.1 0x0077DFD0 XB1.2.1 0x825E3890 PC1.2 0x008C0020 PC1.1 0x006E2E10 PC1.0 0x006E2EC0 XB1.0 ?.
    virtual void RemoveObject(NiScreenTexture* pkScreenTexture);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiGeometryGroup::RemoveObject -> RemoveBuffer; RemoveAllVBChips -> ClearVBChips; NiDelete -> delete).
    // FUNCTION PC1.2.1 0x0077DF30 XB1.2.1 0x825E3740 PC1.2 0x008BFF80 PC1.1 0x006E2D70 PC1.0 0x006E2E20 XB1.0 ?.
    virtual void RemoveObject(NiSkinPartition::Partition* pkPartition);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiGeometryGroup::RemoveObject -> RemoveBuffer; RemoveAllVBChips -> ClearVBChips; NiDelete -> delete).
    // FUNCTION PC1.2.1 0x0077E3E0 XB1.2.1 0x825E36C8 PC1.2 0x008C04A0 PC1.1 0x006E3220 PC1.0 0x006E3380 XB1.0 ?.
    virtual void RemoveObject(NiGeometryData* pkData);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077E430 XB1.2.1 0x825E41A0 PC1.2 0x008C04F0 PC1.1 0x006E3270 PC1.0 0x006E33D0 XB1.0 ?.
    virtual NiVBChip* CreateChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0077E020 XB1.2.1 0x825E3908 PC1.2 0x008C0070 PC1.1 0x006E2E60 PC1.0 0x006E2F10 XB1.0 ?.
    virtual void ReleaseChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsDynamic();
    // Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077E7A0 XB1.2.1 0x825E3B80 PC1.2 0x008C0860 PC1.1 0x006E3520 PC1.0 0x006E3680 XB1.0 ?.
    virtual ~NiDynamicGeometryGroup() throw();

    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
    // FUNCTION PC1.2.1 0x0077EA10 XB1.2.1 0x825E3F30 PC1.2 0x008C0AD0 PC1.1 0x006E3950 PC1.0 0x006E3AB0 XB1.0 ?.
    static NiGeometryGroup* Create();

protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0077E6C0 XB1.2.1 0x825E3A80 PC1.2 0x008C0780 PC1.1 0x006E3850 PC1.0 0x006E39B0 XB1.0 ?.
    NiDynamicGeometryGroup() throw();

    NiTPointerMap<unsigned int, NiVBDynamicSet*> m_kSets; // 0C. Name src: Gamebryo 1.2.2.6
    NiTPointerMap<unsigned int, NiVBChip*> m_kChips;      // 1C. Name src: Gamebryo 1.2.2.6
    NiTArray<NiVBDynamicSet*> m_kMultiStreamSets;  // 2C. Name src: Gamebryo 1.2.2.6
    NiTArray<NiVBChip*> m_kMultiStreamChips;       // 3C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNextIndex;                          // 4C. Name src: Gamebryo 1.2.2.6

    // GLOBAL PC1.2.1 0x00B428A4 XB1.2.1 0x82A8492C PC1.2 0x00BA3ED0 PC1.1 0x00B00EC4 PC1.0 0x00AE7244 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiDynamicGeometryGroup* ms_pkGroup;

public:
    // Donor API declarations (NiDynamicGeometryGroup; Gamebryo 2.3.0.1 / 1.2.2.6).
    enum { INDEX_MASK_STRIDE = 0x80000000 };
    enum { XBOX_DYNAMIC_MAX_STREAMS = 16, XBOX_DYNAMIC_DEFAULT_SIZE = 2048, XBOX_DYNAMIC_DEFAULT_QUEUE = 10, XBOX_DYNAMIC_DEFAULT_COUNT = 2, XBOX_DYNAMIC_QUAD_DEFAULT_QUEUE = 10, XBOX_DYNAMIC_QUAD_DEFAULT_SIZE = 2048 };
    static unsigned int ms_uiDynamicQueueCount;
    static unsigned int ms_uiDynamicQueueSize;
    static unsigned int ms_uiDynamicQueueStreamCount;
    static unsigned int ms_auiDynamicQueueStreamEntries[XBOX_DYNAMIC_MAX_STREAMS];
    static unsigned int ms_auiDynamicQueueStreamSizes[XBOX_DYNAMIC_MAX_STREAMS];
    static unsigned int ms_uiDynamicQuadQueueCount;
    static unsigned int ms_uiDynamicQuadQueueSize;
    void AllocateDynamicArray();
    void ReleaseDynamicArray();
    void SetDynamicFence();
    void SetDynamicQuadFence();
    static void SetDynamicQueueInfo(unsigned int uiDynamicQueueCount, unsigned int uiDynamicQueueSize);
    static void SetDynamicQueueCountAndStreamInfo(unsigned int uiStreamCount, unsigned int uiDefaultQueueEntries, unsigned int uiDefaultQueueSize);
    static void SetDynamicQueueStreamInfo(unsigned int uiStream, unsigned int uiQueueEntries, unsigned int uiQueueSize);
};

#endif
