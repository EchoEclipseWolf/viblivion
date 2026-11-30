// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiD3DGeometryGroupManager.h).
#ifndef GAMEBRYO_NID3DGEOMETRYGROUPMANAGER_H
#define GAMEBRYO_NID3DGEOMETRYGROUPMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiGeometryGroupManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

class NiSkinPartition;

// Type location src: FNV PDB.
// CLASS NiD3DGeometryGroupManager. Name src: EXE
class NiD3DGeometryGroupManager : public NiGeometryGroupManager
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00778C80 XB1.2.1 ? PC1.2 0x008B4050 PC1.1 0x006DD910 PC1.0 0x006DD960 XB1.0 ?.
    void SetHWSkinning(bool bHWSkinning);
    // Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00778C90 XB1.2.1 ? PC1.2 0x008B4060 PC1.1 0x006DD920 PC1.0 0x006DD970 XB1.0 ?.
    virtual ~NiD3DGeometryGroupManager() throw();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00778EA0 XB1.2.1 0x825D80A0 PC1.2 0x008B4270 PC1.1 0x006DDB30 PC1.0 0x006DDB80 XB1.0 ?.
    virtual NiGeometryGroup* CreateGroup(RepackingBehavior eBehavior);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00778D50 XB1.2.1 0x825D7DD0 PC1.2 0x008B4120 PC1.1 0x006DD9D0 PC1.0 0x006DDA20 XB1.0 ?.
    virtual bool DestroyGroup(NiGeometryGroup* pkGroup);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00778BB0 XB1.2.1 ? PC1.2 0x008B3F80 PC1.1 0x006DD840 PC1.0 0x006DD890 XB1.0 ?.
    virtual bool IsGroupEmpty(NiGeometryGroup* pkGroup) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00778BC0 XB1.2.1 0x825D7EC0 PC1.2 0x008B3F90 PC1.1 0x006DD860 PC1.0 0x006DD8B0 XB1.0 ?.
    virtual bool AddObjectToGroup(NiGeometryGroup* pkGroup,
        NiScreenTexture* pkScreenTexture);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00778F40 XB1.2.1 0x825D8300 PC1.2 0x008B4310 PC1.1 0x006DDBC0 PC1.0 0x006DDC10 XB1.0 ?.
    virtual bool AddObjectToGroup(NiGeometryGroup* pkGroup, NiGeometryData* pkData, NiSkinInstance* pkSkinInstance = 0);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00778DB0 XB1.2.1 0x825D8168 PC1.2 0x008B4180 PC1.1 0x006DDA30 PC1.0 0x006DDA80 XB1.0 ?.
    bool AddObjectToGroup(NiGeometryGroup* pkGroup, NiGeometryData* pkData,
        NiSkinInstance* pkSkinInstance, bool bHWSkinning,
        unsigned int uiBonesPerPartition, unsigned int uiBonesPerVertex);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00778BE0 XB1.2.1 0x825D7F18 PC1.2 0x008B3FB0 PC1.1 0x006DD880 PC1.0 0x006DD8D0 XB1.0 ?.
    virtual bool RemoveObjectFromGroup(NiScreenTexture* pkScreenTexture);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00778E30 XB1.2.1 0x825D8240 PC1.2 0x008B4200 PC1.1 0x006DDAC0 PC1.0 0x006DDB10 XB1.0 ?.
    virtual bool RemoveObjectFromGroup(NiGeometryData* pkData, NiSkinInstance* pkSkinInstance = 0);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00778CF0 XB1.2.1 0x825D7D58 PC1.2 0x008B40C0 PC1.1 0x006DD980 PC1.0 0x006DD9D0 XB1.0 ?.
    static NiD3DGeometryGroupManager* Create(D3DDevicePtr pkD3DDevice, NiD3DVBManager* pkVBManager);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00778C20 XB1.2.1 0x825D7FA8 PC1.2 0x008B3FF0 PC1.1 0x006DD8B0 PC1.0 0x006DD900 XB1.0 ?.
    bool RemoveSkinPartitionFromGroup(NiSkinPartition* pkSkinPartition);

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DGeometryGroupManager() throw() :
        m_pkD3DDevice(0), m_pkVBManager(0), m_bHWSkinning(false)
    {
    }

protected:

    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0077D450 XB1.2.1 ? PC1.2 F0x008BF4A0 PC1.1 F0x006E21E0 PC1.0 F0x006E2280 XB1.0 ?.
    static void DeleteVertexBufferBlocks() throw();

    NiTSet<NiGeometryGroup*> m_kGroups;  // 04. Name src: Gamebryo 1.2.2.6
    D3DDevicePtr m_pkD3DDevice;       // 10. Name src: Gamebryo 1.2.2.6
    void* m_pkVBManager;                 // 14. Name src: Gamebryo 1.2.2.6
    bool m_bHWSkinning;                  // 18. Name src: Gamebryo 1.2.2.6
};

#endif
