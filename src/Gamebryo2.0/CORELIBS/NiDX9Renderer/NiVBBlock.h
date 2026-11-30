// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiVBBlock.h).
#ifndef GAMEBRYO_NIVBBLOCK_H
#define GAMEBRYO_NIVBBLOCK_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Types.h"

class NiVBSet;
class NiVBChip;
class NiD3DGeometryGroupManager;

// Donor: Gamebryo 2.3 CoreLibs/NiDX9Renderer/NiVBBlock.{h,inl,cpp}.
// Type location src: FNV PDB.
// CLASS NiVBBlock. Name src: Gamebryo 1.2.2.6
class NiVBBlock
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetCurrOffset() const { return m_uiCurrOffset; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFVF() const { return m_uiFVF; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags() const { return m_uiFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFVF(UInt32 v) { m_uiFVF = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(UInt32 v) { m_uiFlags = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIndex(UInt32 v) { m_uiIndex = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPool(UInt32 v) { m_ePool = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSize(UInt32 v) { m_uiSize = v; m_uiFreeBytes = v; m_uiTotalFreeBytes = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUsage(UInt32 v) { m_uiUsage = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBSet* GetSet() const { return m_pkSet; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetIndex() const { return m_uiIndex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    D3DVertexBufferPtr GetVB() const { return m_pkVB; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSize() const { return m_uiSize; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFreeBytes() const { return m_uiFreeBytes; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTotalFreeBytes() const { return m_uiTotalFreeBytes; }

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782840 XB1.2.1 0x825EE3E8 PC1.2 0x008C3950 PC1.1 0x006E75B0 PC1.0 0x006E7710 XB1.0 ?.
    NiVBChip* AllocateChip(UInt32 uiSize);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782700 XB1.2.1 0x825EE060 PC1.2 0x008C3810 PC1.1 0x006E7470 PC1.0 0x006E75D0 XB1.0 ?.
    UInt32 FreeChip(UInt32 uiChipIndex);

private:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiVBBlock() throw() { ClearAllData(); }
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007826E0 XB1.2.1 ? PC1.2 0x008C37F0 PC1.1 0x006E7450 PC1.0 0x006E75B0 XB1.0 ?.
    ~NiVBBlock() throw();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVB(D3DVertexBufferPtr vertexBuffer) { m_pkVB = vertexBuffer; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077D390 XB1.2.1 0x825E2298 PC1.2 0x008BF3E0 PC1.1 0x006E2120 PC1.0 0x006E21C0 XB1.0 ?.
    void ClearAllData();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007827A0 XB1.2.1 0x825EE150 PC1.2 0x008C38B0 PC1.1 0x006E7510 PC1.0 0x006E7670 XB1.0 ?.
    static void AllocateChips();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782810 XB1.2.1 ? PC1.2 0x008C3920 PC1.1 0x006E7580 PC1.0 0x006E76E0 XB1.0 ?.
    static void DeleteChips() throw();

    NiVBSet* m_pkSet;                 // 00. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiIndex;                 // 04. Name src: Gamebryo 1.2.2.6
    LPDIRECT3DVERTEXBUFFER9 m_pkVB;                     // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiSize;                  // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFVF;                   // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFlags;                 // 14. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiUsage;                 // 18. Name src: Gamebryo 1.2.2.6
    UInt32 m_ePool;                   // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCurrOffset;            // 20. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFreeBytes;             // 24. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiTotalFreeBytes;        // 28. Name src: Gamebryo 1.2.2.6
    NiTArray<NiVBChip*> m_apkChips;   // 2C. Name src: Gamebryo 1.2.2.6
    NiVBBlock* m_pkNextBlock;         // 3C. Name src: Gamebryo 1.2.2.6
    NiVBBlock* m_pkPrevBlock;         // 40. Name src: Gamebryo 1.2.2.6

    // GLOBAL PC1.2.1 0x00B428D4 XB1.2.1 ? PC1.2 0x00BA3EE0 PC1.1 0x00B00EF4 PC1.0 0x00AE7274 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiVBChip* ms_pkChipDump;
    // GLOBAL PC1.2.1 0x00B2B598 XB1.2.1 ? PC1.2 0x00B2C150 PC1.1 0x00AE4D18 PC1.0 0x00ACF708 XB1.0 ?. Name src: inferred
    static UInt32 ms_uiDefClipAllocSize;

    friend class NiVBSet;
    friend class NiD3DGeometryGroupManager;

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBChip* GetChip(unsigned int uiChipIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetChipSize(unsigned int uiChipIndex);
    protected:
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetSet(NiVBSet* pkSet);

public:
    // Donor API declarations (NiVBBlock; Gamebryo 2.3.0.1 / 1.2.2.6).
    static NiVBBlock* Create(NiVBSet* pkSet, D3DVertexBufferPtr pkVB, unsigned int uiSize, unsigned int uiFVF, unsigned int uiFlags, D3DPOOL ePool, unsigned int uiUsage, unsigned int uiIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBChip* GetFreeChip(void);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiVBChip* NiVBBlock::GetChip(unsigned int uiChipIndex)
{
    return m_apkChips.GetAt(uiChipIndex);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiVBBlock::GetChipSize(unsigned int uiChipIndex)
{
    NiVBChip* pkVBChip = m_apkChips.GetAt(uiChipIndex);
    if (pkVBChip)
        return pkVBChip->GetSize();

    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiVBBlock::SetSet(NiVBSet* pkSet)
{
    m_pkSet = pkSet;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D390 XB1.2.1 0x825E2298 PC1.2 0x008BF3E0 PC1.1 0x006E2120 PC1.0 0x006E21C0 XB1.0 ?.
inline void NiVBBlock::ClearAllData()
{
    SetSet(0);
    SetVB(0);
    SetSize(0);
    SetFVF(0);
    SetFlags(0);
    SetIndex(0);

    m_uiUsage = 0;
    m_ePool = D3DPOOL_DEFAULT;
    m_uiCurrOffset = 0;
    m_uiFreeBytes = 0;
    m_uiTotalFreeBytes = 0;
    m_apkChips.RemoveAll();
    m_pkNextBlock = 0;
    m_pkPrevBlock = 0;
}

#endif
