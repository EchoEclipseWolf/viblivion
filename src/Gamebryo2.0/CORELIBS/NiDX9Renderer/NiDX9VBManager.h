// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9VBManager.h).
#ifndef GAMEBRYO_NIDX9VBMANAGER_H
#define GAMEBRYO_NIDX9VBMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Resource.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <stddef.h>
#include "Types.h"

// Type location src: inferred.
// CLASS NiDX9VertexBufferManager. Name src: EXE
class NiDX9VertexBufferManager : public NiRefObject
{
public:
    // One pooled vertex buffer record: the managed resource that wraps a
    // D3D buffer, tracked per pool.
    // Type location src: inferred.
    class NiDX9VBResource : public NiDX9Resource
    {
    public:
        // Name src: inferred.
        // FUNCTION PC1.2.1 0x0077D1D0 XB1.2.1 0x825E1E18 PC1.2 0x008C0BA0 PC1.1 0x006E1F50 PC1.0 0x006E1FA0 XB1.0 ?.
        void ReleaseManaged();

        UInt32 m_uiLength;                   // 14. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiFVF;                      // 18. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiRevID;                    // 1C. Name src: Gamebryo 1.2.2.6
        LPDIRECT3DVERTEXBUFFER9 m_pkVB;      // 20. Name src: Gamebryo 1.2.2.6
    };
    // Type location src: inferred.
    class NiDX9VBInfo
    {
    public:
        UInt32 m_uiVBID;                      // 00. Name src: Gamebryo 1.2.2.6
        UInt8 m_ucIndex;                     // 04. Name src: Gamebryo 1.2.2.6
        UInt8 m_aucPad[3];                   // 05. Name src: inferred
        NiDX9VBResource* m_pkVBRes[5];  // 08. Name src: Gamebryo 1.2.2.6
    };
    typedef NiTPointerMap<UInt32, NiDX9VBInfo*> NiDX9VBInfoMap;
    // FUNCTION PC1.2.1 0x00777B40 XB1.2.1 0x825D4E28 PC1.2 0x008B8CE0 PC1.1 0x006DCAC0 PC1.0 0x006DCB10 XB1.0 ?.
    NiDX9VertexBufferManager(void* device = 0) throw();
    // Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00777C90 XB1.2.1 0x825D4F58 PC1.2 0x008B8E30 PC1.1 0x006DC870 PC1.0 0x006DC8C0 XB1.0 ?.
    virtual ~NiDX9VertexBufferManager() throw();

    // Packs pre-transformed screen-space vertices (XYZRHW, diffuse, one UV).
    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00777240 XB1.2.1 0x825D4578 PC1.2 0x008B83D0 PC1.1 0x006DBFC0 PC1.0 0x006DC010 XB1.0 ?.
    class NiVBChip* PackTransformedVB(class NiGeometryBufferData* buffer, UInt16 vertexCount, const class NiPoint2* positions, const class NiColorA* colors, const class NiPoint2* textures, UInt16 dirtyFlags, class NiVBChip* oldChip, void* lockedBuffer = 0);
    // Packs one stream of a skin partition into its vertex buffer.
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007774C0 XB1.2.1 0x825D4858 PC1.2 0x008B8650 PC1.1 0x006DC240 PC1.0 0x006DC290 XB1.0 ?.
    class NiVBChip* PackSkinnedVB(class NiGeometryData* pkData, const class NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition, unsigned short usDirtyFlags,
#ifdef XENON
        struct _D3DVERTEXELEMENT9* pakVertexElements,
#endif
        class NiVBChip* pkOldVBChip, void* pvLockedBuff = 0);
    // Packs the single stream of an unskinned geometry.
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00776E90 XB1.2.1 0x825D4170 PC1.2 0x008B8020 PC1.1 0x006DBC70 PC1.0 0x006DBCC0 XB1.0 ?.
    class NiVBChip* PackUntransformedVB(class NiGeometryData* data, class NiSkinInstance* skin, UInt32 dirtyFlags,
#ifdef XENON
        struct _D3DVERTEXELEMENT9* pakVertexElements,
#endif
        class NiVBChip* oldChip, void* lockedBuffer = 0);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00776C90 XB1.2.1 0x825D3E70 PC1.2 0x008B7E20 PC1.1 0x006DBA50 PC1.0 0x006DBAA0 XB1.0 ?.
    void* LockVB(D3DVertexBufferPtr vertexBuffer, UInt32 offset, UInt32 size,
        UInt32 lockFlags);
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00776D80 XB1.2.1 0x825D3E88 PC1.2 0x008B7F10 PC1.1 0x006DBB50 PC1.0 0x006DBBA0 XB1.0 ?.
    bool UnlockVB(D3DVertexBufferPtr vertexBuffer);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00777A40 XB1.2.1 0x825D3D58 PC1.2 0x008B8BD0 PC1.1 0x006DC760 PC1.0 0x006DC7B0 XB1.0 ?.
    void EndFrame();

    D3DDevicePtr m_pkD3DDevice9;                 // 08. Name src: Gamebryo 1.2.2.6
    NiDX9VBInfoMap m_kDefaultResources;    // 0C. Name src: Gamebryo 1.2.2.6
    NiDX9VBInfoMap m_kManagedResources;    // 1C. Name src: Gamebryo 1.2.2.6
    NiDX9VBInfoMap m_kSystemMemResources;  // 2C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFrameID;                    // 3C. Name src: Gamebryo 1.2.2.6
    void* m_pvTempBuffer;                  // 40. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiTempBufferSize;             // 44. Name src: Gamebryo 1.2.2.6
    void* m_pvLockedBuffer;                // 48. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLockedBufferSize;           // 4C. Name src: Gamebryo 1.2.2.6
    NiCriticalSection m_kCriticalSection;  // 80. Name src: inferred

public:
    // Donor API declarations (NiDX9VertexBufferManager; Gamebryo 2.3.0.1 / 1.2.2.6).
    enum { DX9_MAX_VBS = 5 };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00776C40 XB1.2.1 0x825D3DF0 PC1.2 0x008B7DD0 PC1.1 0x006DBA10 PC1.0 0x006DBA60 XB1.0 ?.
    bool AllocateBufferSpace(NiGeometryBufferData* pkBuffData, unsigned int uiStream);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00776DD0 XB1.2.1 0x825D3EB0 PC1.2 0x008B7F60 PC1.1 0x006DBBB0 PC1.0 0x006DBC00 XB1.0 ?.
#ifdef XENON
    // Args src: FNV PDB (NiXenonVertexBufferManager: blend indices get their own offset; also fills a vertex declaration).
    void GenerateVertexParameters(NiGeometryData* pkData, NiSkinPartition::Partition* pkPartition, unsigned int& uiVertexTypeDesc, unsigned int& uiVertexStride, unsigned int& uiPosOffset, unsigned int& uiIndexOffset, unsigned int& uiWeightOffset, unsigned int& uiNormOffset, unsigned int& uiColorOffset, unsigned int& uiTexOffset, struct _D3DVERTEXELEMENT9* pakVertexElements);
#else
    void GenerateVertexParameters(NiGeometryData* pkData, NiSkinPartition::Partition* pkPartition, unsigned int& uiVertexTypeDesc, unsigned int& uiVertexSize, unsigned int& uiPosOffset, unsigned int& uiWeightOffset, unsigned int& uiNormOffset, unsigned int& uiColorOffset, unsigned int& uiTexOffset);
#endif
    // Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (uiVertexStride -> uiVertexSize).
    // FUNCTION PC1.2.1 0x00776D40 XB1.2.1 ? PC1.2 0x008B7ED0 PC1.1 0x006DBB00 PC1.0 0x006DBB50 XB1.0 ?.
    void PackVB(unsigned char* pucDestBuffer, unsigned char* pucSrcBuffer, unsigned int uiVertexSize, unsigned int uiDataSize, unsigned int uiNumVerts);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00777A50 XB1.2.1 ? PC1.2 0x008B8BF0 PC1.1 0x006DC770 PC1.0 0x006DC7C0 XB1.0 ?.
    void DestroyDefaultBuffers();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00422DE0 XB1.2.1 ? PC1.2 0x008B8BE0 PC1.1 F0x0041FB30 PC1.0 F0x0041FCA0 XB1.0 ?.
    unsigned int GetFrameID() const;
    NiDX9VBInfo* GetVBInfo(unsigned int uiUsage, unsigned int uiFVF, D3DPOOL ePool);
    NiDX9VBInfo* CreateVBInfo();
    LPDIRECT3DVERTEXBUFFER9 CreateVertexBuffer(unsigned int uiLength, unsigned int uiUsage, unsigned int uiFVF, D3DPOOL ePool, D3DVERTEXBUFFER_DESC* pkDesc = 0);
    NiVBChip* PackScreenPolyVB(NiScreenPolygon* pkScreenPoly, float fDepthMin, float fDepthRange, unsigned short usDirtyFlags, NiVBChip* pkOldVBChip, void* pvLockedBuff = 0);
};

#endif
