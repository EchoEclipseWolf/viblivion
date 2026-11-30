// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiGeometryGroup.h).
#ifndef GAMEBRYO_NIGEOMETRYGROUP_H
#define GAMEBRYO_NIGEOMETRYGROUP_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Types.h"

class NiGeometryBufferData;
class NiGeometryData;
class NiVBChip;
class NiScreenTexture;

// Target vtable order used by NiGeometryBufferData::RefreshVBChips. The
// concrete DX9 group storage remains renderer-owned and intentionally opaque.
// Type location src: FNV PDB.
// CLASS NiGeometryGroup. Name src: EXE
class NiGeometryGroup
{
public:
    virtual void Purge() = 0;
    virtual void AddObject(NiGeometryData* pkData, NiSkinInstance* pkSkinInstance,
        NiSkinPartition::Partition* pkPartition) = 0;
    virtual void AddObject(NiScreenTexture* pkScreenTexture) = 0;
    virtual void RemoveObject(NiGeometryData* pkData) = 0;
    virtual void RemoveObject(NiSkinPartition::Partition* pkPartition) = 0;
    virtual void RemoveObject(NiScreenTexture* pkScreenTexture) = 0;
    virtual NiVBChip* CreateChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream) = 0;
    virtual void ReleaseChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream) = 0;
    virtual bool IsDynamic() = 0;
    // FUNCTION PC1.2.1 0x007828F0 XB1.2.1 0x825EE4B8 PC1.2 0x008C3A00 PC1.1 0x006E7670 PC1.0 0x006E77D0 XB1.0 ?.
    virtual ~NiGeometryGroup() throw();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEmpty() const { return m_uiRefCount == 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetD3DDevice(void* device) { m_pkD3DDevice = static_cast<D3DDevicePtr>(device); }

protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007828D0 XB1.2.1 0x825EE480 PC1.2 0x008C39E0 PC1.1 0x006E7650 PC1.0 0x006E77B0 XB1.0 ?.
    NiGeometryGroup() throw();

    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00782910 XB1.2.1 ? PC1.2 0x008C3A20 PC1.1 0x006E7690 PC1.0 0x006E77F0 XB1.0 ?.
    void FinalizeBuffer(NiGeometryBufferData* data);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00782930 XB1.2.1 0x825EE508 PC1.2 0x008C3A40 PC1.1 0x006E76B0 PC1.0 0x006E7810 XB1.0 ?.
    void RemoveBuffer(NiGeometryBufferData* data);

    UInt32 m_uiRefCount;                 // 04. Name src: Gamebryo 1.2.2.6
    D3DDevicePtr m_pkD3DDevice;                 // 08. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiGeometryGroup; Gamebryo 2.3.0.1 / 1.2.2.6).
    void SetVertexBufferSize(unsigned int uiVBSize);
};

#endif
