// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiVBSet.h).
#ifndef GAMEBRYO_NIVBSET_H
#define GAMEBRYO_NIVBSET_H

#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Types.h"

class NiVBBlock;
class NiVBChip;
class NiD3DGeometryGroupManager;

// Donor: Gamebryo 2.3 CoreLibs/NiDX9Renderer/NiVBSet.{h,inl,cpp}.
// Type location src: FNV PDB.
// CLASS NiVBSet. Name src: Gamebryo 1.2.2.6
class NiVBSet
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetBlockSize() const { return m_uiBlockSize; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFVF() const { return m_uiFVF; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags() const { return m_uiFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFreeSpaceThreshold() const { return m_uiFreeSpaceThreshold; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetIndex() const { return m_uiIndex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetPool() const { return m_ePool; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetUsage() const { return m_uiUsage; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBlockSize(UInt32 v) { m_uiBlockSize = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFVF(UInt32 v) { m_uiFVF = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(UInt32 v) { m_uiFlags = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFreeSpaceThreshold(UInt32 v) { m_uiFreeSpaceThreshold = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIndex(UInt32 v) { m_uiIndex = v; }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D900 XB1.2.1 ? PC1.2 0x008BF980 PC1.1 0x006E2740 PC1.0 0x006E2790 XB1.0 ?.
    static NiVBSet* Create(UInt32 uiBlockSize, D3DDevicePtr pkD3DDevice, UInt32 uiFVF,
        UInt32 uiFlags, UInt32 uiIndex);

    // Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0077D490 XB1.2.1 0x825E23B8 PC1.2 0x008BF4E0 PC1.1 0x006E2220 PC1.0 0x006E22C0 XB1.0 ?.
    ~NiVBSet() throw();

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D720 XB1.2.1 0x825E2758 PC1.2 0x008BF770 PC1.1 0x006E2530 PC1.0 0x006E25D0 XB1.0 ?.
    NiVBChip* AllocateChip(UInt32 uiSize, bool bForceNewBlock = false);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D560 XB1.2.1 0x825E24D0 PC1.2 0x008BF5B0 PC1.1 0x006E22F0 PC1.0 0x006E2390 XB1.0 ?.
    void FreeChip(UInt32 uiBlockIndex, UInt32 uiChipIndex);

private:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D890 XB1.2.1 ? PC1.2 0x008BF910 PC1.1 0x006E26D0 PC1.0 0x006E2720 XB1.0 ?.
    NiVBSet();
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0077D1F0 XB1.2.1 ? PC1.2 0x008BF1F0 PC1.1 0x006E1F70 PC1.0 0x006E1FC0 XB1.0 ?.
    static void DetermineUsageAndPool(NiVBSet* pkSet);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D220 XB1.2.1 ? PC1.2 0x008BF220 PC1.1 0x006E1FA0 PC1.0 0x006E1FF0 XB1.0 ?.
    NiVBBlock* FindBlockWithFreeSpace(UInt32 uiFreeSize);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D270 XB1.2.1 ? PC1.2 0x008BF270 PC1.1 0x006E2000 PC1.0 0x006E2050 XB1.0 ?.
    void InsertBlockIntoFreeSpaceList(NiVBBlock* pkVBBlock);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D2E0 XB1.2.1 ? PC1.2 0x008BF2E0 PC1.1 0x006E2070 PC1.0 0x006E20C0 XB1.0 ?.
    void RemoveBlockFromFreeSpaceList(NiVBBlock* pkVBBlock);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D5C0 XB1.2.1 0x825E2568 PC1.2 0x008BF610 PC1.1 0x006E2350 PC1.0 0x006E23F0 XB1.0 ?.
    static void AllocateBlocks();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077D650 XB1.2.1 0x825E2698 PC1.2 0x008BF6A0 PC1.1 0x006E2460 PC1.0 0x006E2500 XB1.0 ?.
    NiVBBlock* CreateBlock(UInt32 uiSize);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0077D3F0 XB1.2.1 0x825E2318 PC1.2 0x008BF440 PC1.1 0x006E2180 PC1.0 0x006E2220 XB1.0 ?.
    void FreeBlock(NiVBBlock* pkBlock);

    UInt32 m_uiIndex;                         // 00. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFVF;                           // 04. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFlags;                         // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiBlockSize;                     // 0C. Name src: Gamebryo 1.2.2.6
    D3DDevicePtr m_pkD3DDevice;                      // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiUsage;                         // 14. Name src: Gamebryo 1.2.2.6
    UInt32 m_ePool;                           // 18. Name src: Gamebryo 1.2.2.6
    NiTArray<NiVBBlock*> m_apkBlocks;          // 1C. Name src: Gamebryo 1.2.2.6
    NiVBBlock* m_pkBlockList;                  // 2C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFreeSpaceThreshold;             // 30. Name src: Gamebryo 1.2.2.6

    // GLOBAL PC1.2.1 0x00B4289C XB1.2.1 0x82A84924 PC1.2 0x00BA3EC8 PC1.1 0x00B00EBC PC1.0 0x00AE723C XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiVBBlock* ms_pkBlockDump;
    // GLOBAL PC1.2.1 0x00B2AD48 XB1.2.1 ? PC1.2 0x00B2BDE4 PC1.1 0x00AE4D08 PC1.0 0x00ACF6F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt32 ms_uiDefBlockAllocSize;
    // GLOBAL PC1.2.1 0x00B2AD4C XB1.2.1 ? PC1.2 0x00B2BDE8 PC1.1 0x00AE4D0C PC1.0 0x00ACF6FC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt32 ms_uiDefBlockSize;
    // GLOBAL PC1.2.1 0x00B2AD50 XB1.2.1 ? PC1.2 0x00B2BDEC PC1.1 0x00AE4D10 PC1.0 0x00ACF700 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt32 ms_uiDefFreeSpaceThreshold;

    friend class NiD3DGeometryGroupManager;

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBBlock* GetBlock(unsigned int uiBlockIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void AddToBlockDump(NiVBBlock* pkVBBlock);

public:
    // Donor API declarations (NiVBSet; Gamebryo 2.3.0.1 / 1.2.2.6).
    enum { NIVBSET_DEF_BLOCKSIZE = 65536, NIVBSET_DEF_FREETHRESHOLD = 128, };
    enum { NIVBSET_FLAG_SOFTWAREVP = 0x80000000 };
    NiVBChip* GetChip(unsigned int uiBlockIndex, unsigned int uiChipIndex);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D450 XB1.2.1 ? PC1.2 0x008BF4A0 PC1.1 0x006E21E0 PC1.0 0x006E2280 XB1.0 ?.
    static void DeleteBlocks(void);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetD3DDevice(D3DDevicePtr pkD3DDevice);
    void DestroyBlock(unsigned int uiBlockIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBBlock* GetFreeBlock(void);
    static unsigned int m_uiFrameBytesAllocated;
    void GetStats( unsigned int& uiTotalBlockCount, unsigned int& uiTotalBlockBytesAllocated, unsigned int& uiRunningBlockCount, unsigned int& uiRunningBlockBytesAllocated, unsigned int& uiRunningChipCount, unsigned int& uiRunningChipSize);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiVBBlock* NiVBSet::GetBlock(unsigned int uiBlockIndex)
{
    return m_apkBlocks.GetAt(uiBlockIndex);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiVBBlock* NiVBSet::GetFreeBlock(void)
{
    if (ms_pkBlockDump == 0)
        AllocateBlocks();

    NiVBBlock* pkVBBlock = ms_pkBlockDump;
    assert(pkVBBlock);

    ms_pkBlockDump = ms_pkBlockDump->m_pkNextBlock;
    if (ms_pkBlockDump)
        ms_pkBlockDump->m_pkPrevBlock = 0;

    pkVBBlock->m_pkNextBlock = 0;
    pkVBBlock->m_pkPrevBlock = 0;

    return pkVBBlock;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiVBSet::AddToBlockDump(NiVBBlock* pkVBBlock)
{
    assert (pkVBBlock);

    // Remove from any existing lists
    NiVBBlock* pkNext = pkVBBlock->m_pkNextBlock;
    NiVBBlock* pkPrev = pkVBBlock->m_pkPrevBlock;

    if (pkNext)
        pkNext->m_pkPrevBlock = pkPrev;
    if (pkPrev)
        pkPrev->m_pkNextBlock = pkNext;

    if (ms_pkBlockDump)
        ms_pkBlockDump->m_pkPrevBlock = pkVBBlock;
    pkVBBlock->m_pkNextBlock = ms_pkBlockDump;
    pkVBBlock->m_pkPrevBlock = 0;
    ms_pkBlockDump = pkVBBlock;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiVBSet::SetD3DDevice(D3DDevicePtr pkD3DDevice)
{
    if (pkD3DDevice)
    {
        m_pkD3DDevice = pkD3DDevice;
        D3D_POINTER_REFERENCE(pkD3DDevice);
    }
    else
    {
        if (m_pkD3DDevice)
            D3D_POINTER_RELEASE(m_pkD3DDevice);
        m_pkD3DDevice = 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D900 XB1.2.1 ? PC1.2 0x008BF980 PC1.1 0x006E2740 PC1.0 0x006E2790 XB1.0 ?.
inline NiVBSet* NiVBSet::Create(UInt32 uiBlockSize, D3DDevicePtr pkD3DDevice, UInt32 uiFVF, UInt32 uiFlags, UInt32 uiIndex)
{
    NiVBSet* pkSet = new NiVBSet();
    if (pkSet)
    {
        pkSet->SetBlockSize(uiBlockSize);
        pkSet->SetD3DDevice(pkD3DDevice);
        pkSet->SetFVF(uiFVF);
        pkSet->SetFlags(uiFlags);
        pkSet->SetIndex(uiIndex);

        DetermineUsageAndPool(pkSet);
    }

    return pkSet;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D890 XB1.2.1 ? PC1.2 0x008BF910 PC1.1 0x006E26D0 PC1.0 0x006E2720 XB1.0 ?.
inline NiVBSet::NiVBSet()
{
    SetBlockSize(ms_uiDefBlockSize);
    SetFVF(0);
    SetFlags(0);
    SetIndex(0);
    
    m_pkD3DDevice = 0;
    m_uiUsage = 0;
    m_ePool = D3DPOOL_DEFAULT;
    
    m_apkBlocks.RemoveAll();

    m_pkBlockList = 0;
    m_uiFreeSpaceThreshold = ms_uiDefFreeSpaceThreshold;

#if defined(_NIVB_TRACK_STATS_)
    m_uiTotalBlockBytesAllocated = 0;
    m_uiTotalBlockCount = 0;
    m_uiRunningBlockBytesAllocated = 0;
    m_uiRunningBlockCount = 0;
    m_uiRunningChipSize = 0;
    m_uiRunningChipCount = 0;
#endif  //#if defined(_NIVB_TRACK_STATS_)

}

#endif
