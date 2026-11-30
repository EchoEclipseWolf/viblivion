// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiVBSet.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9VBManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

NiVBBlock* NiVBSet::ms_pkBlockDump = 0;
UInt32 NiVBSet::ms_uiDefBlockAllocSize = 32;
UInt32 NiVBSet::ms_uiDefBlockSize = 65536;
// GLOBAL PC1.2.1 0x00B2AD50 XB1.2.1 ? PC1.2 0x00B2BDEC PC1.1 0x00AE4D10 PC1.0 0x00ACF700 XB1.0 ?. Name src: Gamebryo 1.2.2.6
UInt32 NiVBSet::ms_uiDefFreeSpaceThreshold = 128;

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D5C0 XB1.2.1 0x825E2568 PC1.2 0x008BF610 PC1.1 0x006E2350 PC1.0 0x006E23F0 XB1.0 ?.
void NiVBSet::AllocateBlocks()
{
    assert(ms_uiDefBlockAllocSize != 0);
    //  This should not be called if there are already blocks in the dump
    assert(!ms_pkBlockDump);

    NiVBBlock* pkVBBlock;

    for (unsigned int ui = 0; ui < ms_uiDefBlockAllocSize; ui++)
    {
        pkVBBlock = new NiVBBlock;
        assert(pkVBBlock);

        //  Add to the 'dump'
        AddToBlockDump(pkVBBlock);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077D650 XB1.2.1 0x825E2698 PC1.2 0x008BF6A0 PC1.1 0x006E2460 PC1.0 0x006E2500 XB1.0 ?.
NiVBBlock* NiVBSet::CreateBlock(UInt32 uiSize)
{
    UInt32 bufferSize;
    if (m_uiFlags & 0x10000000 || uiSize > m_uiBlockSize)
        bufferSize = uiSize;
    else
        bufferSize = m_uiBlockSize;

    NiVBBlock* pkVBBlock;
    D3DVertexBufferPtr pkVB = 0;
    HRESULT d3dRet = m_pkD3DDevice->CreateVertexBuffer(bufferSize, m_uiUsage,
        m_uiFVF, (D3DPOOL)m_ePool, &pkVB, NULL);
    if (FAILED(d3dRet))
        return 0;

    pkVBBlock = GetFreeBlock();
    if (pkVBBlock)
    {
        pkVBBlock->SetSet(this);
        pkVBBlock->SetVB(pkVB);
        pkVBBlock->SetSize(bufferSize);
        pkVBBlock->SetFVF(m_uiFVF);
        pkVBBlock->SetFlags(m_uiFlags);
        pkVBBlock->SetPool(m_ePool);
        pkVBBlock->SetUsage(m_uiUsage);

        //  Add the block to the array...
        unsigned int uiIndex = m_apkBlocks.AddFirstEmpty(pkVBBlock);
        assert(uiIndex != 0xffffffff);

        pkVBBlock->SetIndex(uiIndex);
    }

    return pkVBBlock;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0077D3F0 XB1.2.1 0x825E2318 PC1.2 0x008BF440 PC1.1 0x006E2180 PC1.0 0x006E2220 XB1.0 ?.
void NiVBSet::FreeBlock(NiVBBlock* pkBlock)
{
    if (pkBlock == 0)
        return;

    D3DVertexBufferPtr pkVB = pkBlock->GetVB();
    if (pkVB)
    {
        NiD3DRenderer::ReleaseVBResource(pkVB);
        pkBlock->SetVB(0);
    }

#if defined(_NIVB_TRACK_STATS_)
    m_uiRunningBlockBytesAllocated -= pkBlock->GetTotalFreeBytes();
    m_uiRunningBlockCount--;
#endif  //#if defined(_NIVB_TRACK_STATS_)

    pkBlock->ClearAllData();

    //  Add to the 'dump'
    AddToBlockDump(pkBlock);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0077D1D0 XB1.2.1 0x825E1E18 PC1.2 0x008C0BA0 PC1.1 0x006E1F50 PC1.0 0x006E1FA0 XB1.0 ?.
void NiDX9VertexBufferManager::NiDX9VBResource::ReleaseManaged()
{
    if (m_pkD3DResource)
    {
        m_pkD3DResource->Release();
        m_pkD3DResource = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0077D1F0 XB1.2.1 ? PC1.2 0x008BF1F0 PC1.1 0x006E1F70 PC1.0 0x006E1FC0 XB1.0 ?.
void NiVBSet::DetermineUsageAndPool(NiVBSet* pkSet)
{
    pkSet->m_uiUsage = D3DUSAGE_WRITEONLY;
    if ((pkSet->m_uiFlags & NIVBSET_FLAG_SOFTWAREVP) != 0)
        pkSet->m_uiUsage |= D3DUSAGE_SOFTWAREPROCESSING;
    pkSet->m_ePool = D3DPOOL_MANAGED;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D220 XB1.2.1 ? PC1.2 0x008BF220 PC1.1 0x006E1FA0 PC1.0 0x006E1FF0 XB1.0 ?.
NiVBBlock* NiVBSet::FindBlockWithFreeSpace(UInt32 uiFreeSize)
{
    //  Do we want to do a linear search through this list?
    //  Is so, when we add it, do we want to add it in inc/decr order???
    NiVBBlock* pkVBBlock = 0;
    NiVBBlock* pkVBCheckBlock = m_pkBlockList;

    while (pkVBCheckBlock)
    {
        if (pkVBCheckBlock->GetFreeBytes() >= uiFreeSize)
        {
            //  Got one.
            pkVBBlock = pkVBCheckBlock;
            //  Remove it from the list...
            if (pkVBCheckBlock->m_pkNextBlock)
            {
                pkVBCheckBlock->m_pkNextBlock->m_pkPrevBlock = 
                    pkVBCheckBlock->m_pkPrevBlock;
            }
            if (pkVBCheckBlock->m_pkPrevBlock)
            {
                pkVBCheckBlock->m_pkPrevBlock->m_pkNextBlock = 
                    pkVBCheckBlock->m_pkNextBlock;
            }
            //  See if it was the top
            if (pkVBCheckBlock == m_pkBlockList)
                m_pkBlockList = pkVBCheckBlock->m_pkNextBlock;

            break;
        }

        pkVBCheckBlock = pkVBCheckBlock->m_pkNextBlock;
    }

    return pkVBBlock;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D270 XB1.2.1 ? PC1.2 0x008BF270 PC1.1 0x006E2000 PC1.0 0x006E2050 XB1.0 ?.
void NiVBSet::InsertBlockIntoFreeSpaceList(NiVBBlock* pkVBBlock)
{
    assert(pkVBBlock);

    // Determine list ordering method:
    // For now, do an ordered insertion - low to high.
    // This is to ensure that we pack as efficiently as possibly,
    // in terms of memory usage.
    if (m_pkBlockList)
    {
        //  See if it goes on the front.
        NiVBBlock* pkVBPrevBlock = 0;
        NiVBBlock* pkVBCheckBlock = m_pkBlockList;
        bool bInserted = false;

        while (pkVBCheckBlock)
        {
            if (pkVBCheckBlock->GetFreeBytes() >
                pkVBBlock->GetFreeBytes())
            {
                //  Stick it in here.
                if (pkVBPrevBlock)
                    pkVBPrevBlock->m_pkNextBlock = pkVBBlock;
                pkVBCheckBlock->m_pkPrevBlock = pkVBBlock;
                pkVBBlock->m_pkNextBlock = pkVBCheckBlock;
                pkVBBlock->m_pkPrevBlock = pkVBPrevBlock;

                if (pkVBCheckBlock == m_pkBlockList)
                    m_pkBlockList = pkVBBlock;

                bInserted = true;
                break;
            }

            pkVBPrevBlock = pkVBCheckBlock;
            pkVBCheckBlock = pkVBCheckBlock->m_pkNextBlock;
        }

        //  Tag it on the end of the list
        if (!bInserted)
        {
            //  pkVBPrevBlock should be the last block in the list
            assert(pkVBPrevBlock);

            pkVBPrevBlock->m_pkNextBlock = pkVBBlock;
            pkVBBlock->m_pkPrevBlock = pkVBPrevBlock;
            pkVBBlock->m_pkNextBlock = 0;
        }
    }
    else
    {
        m_pkBlockList = pkVBBlock;
        m_pkBlockList->m_pkNextBlock = 0;
        m_pkBlockList->m_pkPrevBlock = 0;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D2E0 XB1.2.1 ? PC1.2 0x008BF2E0 PC1.1 0x006E2070 PC1.0 0x006E20C0 XB1.0 ?.
void NiVBSet::RemoveBlockFromFreeSpaceList(NiVBBlock* pkVBBlock)
{
    NiVBBlock* pkVBCheckBlock = m_pkBlockList;

    while (pkVBCheckBlock)
    {
        if (pkVBCheckBlock == pkVBBlock)
        {
            //  Remove it from the list...
            if (pkVBCheckBlock->m_pkNextBlock)
            {
                pkVBCheckBlock->m_pkNextBlock->m_pkPrevBlock = 
                    pkVBCheckBlock->m_pkPrevBlock;
            }
            if (pkVBCheckBlock->m_pkPrevBlock)
            {
                pkVBCheckBlock->m_pkPrevBlock->m_pkNextBlock = 
                    pkVBCheckBlock->m_pkNextBlock;
            }
            //  See if it was the top
            if (pkVBCheckBlock == m_pkBlockList)
                m_pkBlockList = pkVBCheckBlock->m_pkNextBlock;

            break;
        }

        pkVBCheckBlock = pkVBCheckBlock->m_pkNextBlock;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D720 XB1.2.1 0x825E2758 PC1.2 0x008BF770 PC1.1 0x006E2530 PC1.0 0x006E25D0 XB1.0 ?.
NiVBChip* NiVBSet::AllocateChip(UInt32 uiSize, bool bForceNewBlock)
{
    assert(uiSize != 0);

    NiVBChip* pkVBChip = 0;

    // See if there is a block with enough free space
    NiVBBlock* pkVBBlock = NULL;
    if (bForceNewBlock == false)
        pkVBBlock = FindBlockWithFreeSpace(uiSize);
    if (!pkVBBlock)
    {
        //  There wasn't one with enough space... create a new one
        pkVBBlock = CreateBlock(uiSize);
    }

    if (pkVBBlock)
    {
        pkVBChip = pkVBBlock->AllocateChip(uiSize);

#if defined(_NIVB_TRACK_STATS_)
        m_uiRunningChipSize += uiSize;
        m_uiRunningChipCount++
#endif  //#if defined(_NIVB_TRACK_STATS_)
        
        //  Now, if there is free space > threshold, add to free list
        if (pkVBBlock->GetFreeBytes() > m_uiFreeSpaceThreshold)
            InsertBlockIntoFreeSpaceList(pkVBBlock);
    }

    return pkVBChip;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D560 XB1.2.1 0x825E24D0 PC1.2 0x008BF5B0 PC1.1 0x006E22F0 PC1.0 0x006E2390 XB1.0 ?.
void NiVBSet::FreeChip(UInt32 uiBlockIndex, UInt32 uiChipIndex)
{
    //  Find the block...
    NiVBBlock* pkVBBlock = m_apkBlocks.GetAt(uiBlockIndex);

    if (!pkVBBlock)
        return;

    unsigned int uiPreFreeSpace = pkVBBlock->GetFreeBytes();

#if defined(_NIVB_TRACK_STATS_)
    unsigned int uiChipSize = pkVBBlock->GetChipSize(uiChipIndex);
    m_uiRunningChipSize -= uiChipSize;
    m_uiRunningChipCount--;
#endif  //#if defined(_NIVB_TRACK_STATS_)

    //  Free the chip.
    pkVBBlock->FreeChip(uiChipIndex);

    if (uiPreFreeSpace != pkVBBlock->GetFreeBytes())
    {
        //  If not, shift it's position in the list.
        RemoveBlockFromFreeSpaceList(pkVBBlock);
    
        //  See if the block is totally empty now... if so, free it
        if (pkVBBlock->GetTotalFreeBytes() == pkVBBlock->GetSize())
        {
            //  The block is now completely empty...
            //  Free it and throw it on the empty block list
            m_apkBlocks.RemoveAt(uiBlockIndex);
            FreeBlock(pkVBBlock);
        }
        else
        {
            //  Reinsert it
            InsertBlockIntoFreeSpaceList(pkVBBlock);
        }
    }
    else
    {
        //  We can leave it be, since it has the same 'free' space
    }
}

// Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0077D490 XB1.2.1 0x825E23B8 PC1.2 0x008BF4E0 PC1.1 0x006E2220 PC1.0 0x006E22C0 XB1.0 ?.
NiVBSet::~NiVBSet() throw()
{
    // Release blocks
    for (unsigned int i = 0; i < m_apkBlocks.GetSize(); i++)
    {
        NiVBBlock* pkBlock = m_apkBlocks.RemoveAt(i);
        FreeBlock(pkBlock);
    }

    //  Release our D3DDevice
    if (m_pkD3DDevice)
        NiD3DRenderer::ReleaseDevice(m_pkD3DDevice);
    m_pkD3DDevice = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D450 XB1.2.1 ? PC1.2 0x008BF4A0 PC1.1 0x006E21E0 PC1.0 0x006E2280 XB1.0 ?.
void NiVBSet::DeleteBlocks(void)
{
    // Delete the chips from the blocks...
    NiVBBlock::DeleteChips();

    // Delete the block pool
    NiVBBlock* pkVBBlock = ms_pkBlockDump;
    NiVBBlock* pkNext;
    while (pkVBBlock)
    {
        pkNext = pkVBBlock->m_pkNextBlock;
        delete pkVBBlock;
        pkVBBlock = pkNext;
    }
    ms_pkBlockDump = 0;
}

// FUNCTION PC1.2.1 0x0077D360 XB1.2.1 ? PC1.2 0x008BF3B0 PC1.1 0x006E20F0 PC1.0 0x006E2190 XB1.0 ?.
template class NiTArray<NiVBBlock * >;

// FUNCTION PC1.2.1 0x0077D330 XB1.2.1 ? PC1.2 0x008BF380 PC1.1 0x006E20C0 PC1.0 0x006E2160 XB1.0 ?.
template class NiTArray<NiVBChip * >;
