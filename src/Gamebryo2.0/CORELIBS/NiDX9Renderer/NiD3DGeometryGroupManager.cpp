// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DGeometryGroupManager.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DGeometryGroupManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDynamicGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiStaticGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiUnsharedGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "SDK/BSMemory/MemoryHeap.h"

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0077D450 XB1.2.1 ? PC1.2 F0x008BF4A0 PC1.1 F0x006E21E0 PC1.0 F0x006E2280 XB1.0 ?.
void NiD3DGeometryGroupManager::DeleteVertexBufferBlocks() throw()
{
    NiVBBlock::DeleteChips();
    NiVBBlock* block = NiVBSet::ms_pkBlockDump;
    while (block)
    {
        NiVBBlock* next = block->m_pkNextBlock;
        delete block;
        block = next;
    }
    NiVBSet::ms_pkBlockDump = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00778CF0 XB1.2.1 0x825D7D58 PC1.2 0x008B40C0 PC1.1 0x006DD980 PC1.0 0x006DD9D0 XB1.0 ?.
NiD3DGeometryGroupManager* NiD3DGeometryGroupManager::Create(D3DDevicePtr pkD3DDevice, NiD3DVBManager* pkVBManager)
{
    NiD3DGeometryGroupManager* pkManager = new NiD3DGeometryGroupManager;
    assert (pkManager);

    pkManager->m_pkD3DDevice = pkD3DDevice;
    D3D_POINTER_REFERENCE(pkManager->m_pkD3DDevice);
    pkManager->m_pkVBManager = pkVBManager;

    return pkManager;
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00778C90 XB1.2.1 ? PC1.2 0x008B4060 PC1.1 0x006DD920 PC1.0 0x006DD970 XB1.0 ?.
NiD3DGeometryGroupManager::~NiD3DGeometryGroupManager() throw()
{
    unsigned int uiSize = m_kGroups.GetSize();

    for (unsigned int i = 0; i < uiSize; i++)
    {
        delete m_kGroups.GetAt(i);
    }

    NiVBSet::DeleteBlocks();

    if (m_pkD3DDevice)
    {
        NiD3DRenderer::ReleaseDevice(m_pkD3DDevice);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00778EA0 XB1.2.1 0x825D80A0 PC1.2 0x008B4270 PC1.1 0x006DDB30 PC1.0 0x006DDB80 XB1.0 ?.
NiGeometryGroup* NiD3DGeometryGroupManager::CreateGroup(RepackingBehavior eBehavior)
{
    NiGeometryGroup* pkGroup = 0;
    switch (eBehavior) {
    case STATIC:
        pkGroup = NiStaticGeometryGroup::Create();
        break;
    case UNSHARED:
        pkGroup = NiUnsharedGeometryGroup::Create();
        break;
    case DYNAMIC:
        pkGroup = NiDynamicGeometryGroup::Create();
        break;
    }

    if (pkGroup && m_kGroups.Find(pkGroup) < 0) {
        m_kGroups.Add(pkGroup);
        D3DDevicePtr device = m_pkD3DDevice;
        pkGroup->SetD3DDevice(device);
        device->AddRef();
    }

    return pkGroup;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00778D50 XB1.2.1 0x825D7DD0 PC1.2 0x008B4120 PC1.1 0x006DD9D0 PC1.0 0x006DDA20 XB1.0 ?.
bool NiD3DGeometryGroupManager::DestroyGroup(NiGeometryGroup* pkGroup)
{
    if (!pkGroup || !IsGroupEmpty(pkGroup))
        return false;

    unsigned int uiIndex = m_kGroups.Find(pkGroup);
    m_kGroups.RemoveAt(uiIndex);

    delete pkGroup;

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00778BB0 XB1.2.1 ? PC1.2 0x008B3F80 PC1.1 0x006DD840 PC1.0 0x006DD890 XB1.0 ?.
bool NiD3DGeometryGroupManager::IsGroupEmpty(NiGeometryGroup* pkGroup) const
{
    return pkGroup->IsEmpty();
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00778BC0 XB1.2.1 0x825D7EC0 PC1.2 0x008B3F90 PC1.1 0x006DD860 PC1.0 0x006DD8B0 XB1.0 ?.
bool NiD3DGeometryGroupManager::AddObjectToGroup(NiGeometryGroup* pkGroup, NiScreenTexture* pkScreenTexture)
{
    // Check to see if object is already in a group
    NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)
        (NiGeometryBufferData*)pkScreenTexture->GetRendererData();
    if (pkBuffData)
        return false;

    pkGroup->AddObject(pkScreenTexture);

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00778BE0 XB1.2.1 0x825D7F18 PC1.2 0x008B3FB0 PC1.1 0x006DD880 PC1.0 0x006DD8D0 XB1.0 ?.
bool NiD3DGeometryGroupManager::RemoveObjectFromGroup(NiScreenTexture* pkScreenTexture)
{
    NiGeometryBufferData* pkBuffData = 
        (NiGeometryBufferData*)pkScreenTexture->GetRendererData();
    if (!pkBuffData)
        return false;

    NiGeometryGroup* pkGroup = pkBuffData->GetGeometryGroup();
    assert(pkGroup);
    pkGroup->RemoveObject(pkScreenTexture);

    if (pkGroup->IsEmpty())
        pkGroup->Purge();

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00778C20 XB1.2.1 0x825D7FA8 PC1.2 0x008B3FF0 PC1.1 0x006DD8B0 PC1.0 0x006DD900 XB1.0 ?.
bool NiD3DGeometryGroupManager::RemoveSkinPartitionFromGroup(NiSkinPartition* pkSkinPartition)
{
    unsigned int uiPartitionCount = pkSkinPartition->GetPartitionCount();
    NiSkinPartition::Partition* pkPartitions = 
        pkSkinPartition->GetPartitions();

    NiGeometryBufferData* pkBuffData = 
        (NiGeometryBufferData*)pkPartitions->m_pkBuffData;
    NiGeometryGroup* pkGroup = pkBuffData->GetGeometryGroup();
    assert(pkGroup);

    bool bReturn = false;

    for (unsigned int ui = 0; ui < uiPartitionCount; ui++)
    {
        NiSkinPartition::Partition& kPartition = pkPartitions[ui];
        NiGeometryBufferData* pkBuffData = 
            (NiGeometryBufferData*)kPartition.m_pkBuffData;
        if (pkBuffData)
        {
            NiGeometryGroup* pkPartitionGroup = 
                pkBuffData->GetGeometryGroup();
            assert(pkPartitionGroup);
            pkPartitionGroup->RemoveObject(&kPartition);
            bReturn = true;
        }
    }

    if (bReturn && pkGroup->IsEmpty())
        pkGroup->Purge();

    return bReturn;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00778E30 XB1.2.1 0x825D8240 PC1.2 0x008B4200 PC1.1 0x006DDAC0 PC1.0 0x006DDB10 XB1.0 ?.
bool NiD3DGeometryGroupManager::RemoveObjectFromGroup(NiGeometryData* pkData, NiSkinInstance* pkSkinInstance)
{
    NiSkinPartition* pkSkinPartition = NULL;
    if (pkSkinInstance)
        pkSkinPartition = pkSkinInstance->GetSkinPartition();

    if (pkSkinPartition == NULL)
    {
        NiGeometryBufferData* pkBuffData = 
            (NiGeometryBufferData*)pkData->GetRendererData();
        if (!pkBuffData)
            return false;

        NiGeometryGroup* pkGroup = pkBuffData->GetGeometryGroup();
        assert(pkGroup);
        pkGroup->RemoveObject(pkData);

        if (pkGroup->IsEmpty())
            pkGroup->Purge();

        return true;
    }
    else
    {
        return RemoveSkinPartitionFromGroup(pkSkinPartition);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00778DB0 XB1.2.1 0x825D8168 PC1.2 0x008B4180 PC1.1 0x006DDA30 PC1.0 0x006DDA80 XB1.0 ?.
bool NiD3DGeometryGroupManager::AddObjectToGroup(NiGeometryGroup* pkGroup, NiGeometryData* pkData, NiSkinInstance* pkSkinInstance, bool bHWSkinning, unsigned int, unsigned int)
{
    // Check for skinned object!
    if (pkSkinInstance && bHWSkinning)
    {
        // Check for partitions, but don't generate them if they are not there.
        NiSkinPartition* pkSkinPartition = pkSkinInstance->GetSkinPartition();
        if (pkSkinPartition)
        {
            // Check to see if object is already in a group
            if (pkSkinPartition->GetPartitions()->m_pkBuffData)
                return false;

            NiSkinPartition::Partition* pkPartitionArray = 
                pkSkinPartition->GetPartitions();

            unsigned int uiNumPartitions = 
                pkSkinPartition->GetPartitionCount();

            // Add each of Partition to group and pack
            for (unsigned int i = 0; i < uiNumPartitions; i++)
            {
                pkGroup->AddObject(pkData, pkSkinInstance, 
                    &pkPartitionArray[i]);
            }

            return true;
        }
    }

    // Check to see if object is already in a group
    NiGeometryBufferData* pkBuffData = 
        (NiGeometryBufferData*)pkData->GetRendererData();
    if (pkBuffData)
        return false;

    pkGroup->AddObject(pkData, pkSkinInstance, NULL);

    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00778F40 XB1.2.1 0x825D8300 PC1.2 0x008B4310 PC1.1 0x006DDBC0 PC1.0 0x006DDC10 XB1.0 ?.
bool NiD3DGeometryGroupManager::AddObjectToGroup(
    NiGeometryGroup* pkGroup, NiGeometryData* pkData, NiSkinInstance* pkSkinInstance)
{
    return AddObjectToGroup(pkGroup, pkData, pkSkinInstance,
        m_bHWSkinning, 0, 0);
}

// FUNCTION PC1.2.1 0x00778E80 XB1.2.1 ? PC1.2 0x008B4250 PC1.1 0x006DDB10 PC1.0 0x006DDB60 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00778C80 XB1.2.1 ? PC1.2 0x008B4050 PC1.1 0x006DD910 PC1.0 0x006DD960 XB1.0 ?.
void NiD3DGeometryGroupManager::SetHWSkinning(bool bHWSkinning)
{
    m_bHWSkinning = bHWSkinning;
}
