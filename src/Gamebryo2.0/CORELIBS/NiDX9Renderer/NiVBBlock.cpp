// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiVBBlock.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"

NiVBChip* NiVBBlock::ms_pkChipDump = 0;
UInt32 NiVBBlock::ms_uiDefClipAllocSize = 32;

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007826E0 XB1.2.1 ? PC1.2 0x008C37F0 PC1.1 0x006E7450 PC1.0 0x006E75B0 XB1.0 ?.
NiVBBlock::~NiVBBlock() throw()
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782810 XB1.2.1 ? PC1.2 0x008C3920 PC1.1 0x006E7580 PC1.0 0x006E76E0 XB1.0 ?.
void NiVBBlock::DeleteChips() throw()
{
    //  Delete the Chip pool
    NiVBChip* pkVBChip = ms_pkChipDump;
    NiVBChip* pkNext;

    while (pkVBChip)
    {
        pkNext = pkVBChip->m_pkNextChip;

        delete pkVBChip;

        pkVBChip = pkNext;
    }
    ms_pkChipDump = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007827A0 XB1.2.1 0x825EE150 PC1.2 0x008C38B0 PC1.1 0x006E7510 PC1.0 0x006E7670 XB1.0 ?.
void NiVBBlock::AllocateChips()
{
    assert(ms_pkChipDump == 0);
    assert(ms_uiDefClipAllocSize != 0);

    NiVBChip* pkVBChip;

    for (unsigned int ui = 0; ui < ms_uiDefClipAllocSize; ui++)
    {
        pkVBChip = new NiVBChip;
        assert(pkVBChip);

        if (ms_pkChipDump)
            ms_pkChipDump->m_pkPrevChip = pkVBChip;
        pkVBChip->m_pkNextChip = ms_pkChipDump;
        pkVBChip->m_pkPrevChip = 0;
        ms_pkChipDump = pkVBChip;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782840 XB1.2.1 0x825EE3E8 PC1.2 0x008C3950 PC1.1 0x006E75B0 PC1.0 0x006E7710 XB1.0 ?.
NiVBChip* NiVBBlock::AllocateChip(UInt32 uiSize)
{
    if (m_uiFreeBytes < uiSize)
        return 0;

    //  Grab a free chip...
    NiVBChip* pkChip = GetFreeChip();
    assert(pkChip);

    //  Set some parameters...
    pkChip->SetBlock(this);
    pkChip->SetVB(m_pkVB);
    pkChip->SetOffset(m_uiCurrOffset);
    pkChip->SetSize(uiSize);

    //  Update local tracking parameters
    m_uiCurrOffset += uiSize;
    m_uiFreeBytes -= uiSize;
    m_uiTotalFreeBytes -= uiSize;

    //  Add to the array...
    unsigned int uiIndex = m_apkChips.AddFirstEmpty(pkChip);
    assert(uiIndex != 0xffffffff);

    pkChip->SetIndex(uiIndex);

    return pkChip;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiVBChip* NiVBBlock::GetFreeChip(void)
{
    if (ms_pkChipDump == 0)
        AllocateChips();

    NiVBChip* pkVBChip = ms_pkChipDump;

    ms_pkChipDump = ms_pkChipDump->m_pkNextChip;
    if (ms_pkChipDump)
        ms_pkChipDump->m_pkPrevChip = 0;

    pkVBChip->m_pkNextChip = 0;
    pkVBChip->m_pkPrevChip = 0;

    return pkVBChip;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782700 XB1.2.1 0x825EE060 PC1.2 0x008C3810 PC1.1 0x006E7470 PC1.0 0x006E75D0 XB1.0 ?.
UInt32 NiVBBlock::FreeChip(UInt32 uiChipIndex)
{
    unsigned int uiFreed = 0;

    NiVBChip* pkVBChip = m_apkChips.GetAt(uiChipIndex);
    if (pkVBChip)
    {
        unsigned int uiChipSize = pkVBChip->GetSize();
        if ((m_uiCurrOffset - uiChipSize) == pkVBChip->GetOffset())
        {
            //  This is the last chip in the block, in terms of order.
            //  Find current last block to reset offset and free size
            m_uiCurrOffset = 0;
            assert (uiChipIndex < m_apkChips.GetSize());
            for (unsigned int i = 0; i < uiChipIndex; i++)
            {
                NiVBChip* pkChip = m_apkChips.GetAt(i);
                if (pkChip)
                {
                    unsigned int uiOffset = 
                        pkChip->GetOffset() + pkChip->GetSize();
                    if (uiOffset > m_uiCurrOffset)
                        m_uiCurrOffset = uiOffset;
                }
            }
        }
        m_uiFreeBytes = m_uiSize - m_uiCurrOffset;
        m_uiTotalFreeBytes += uiChipSize;
        uiFreed = uiChipSize;

        //  Remove it from the array...
        m_apkChips.SetAt(uiChipIndex, 0);

        //  Add to the 'dump'
        pkVBChip->m_pkPrevChip = 0;
        pkVBChip->m_pkNextChip = ms_pkChipDump;
        if (ms_pkChipDump)
            ms_pkChipDump->m_pkPrevChip = pkVBChip;
        ms_pkChipDump = pkVBChip;
    }

    return uiFreed;
}
