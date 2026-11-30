// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/NiVBChip.h).
#ifndef GAMEBRYO_NIVBCHIP_H
#define GAMEBRYO_NIVBCHIP_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Types.h"

class NiVBBlock;
class NiVBDynamicSet;

// Donor: Gamebryo 2.3 CoreLibs/NiDX9Renderer/NiVBChip.{h,inl}.
// Type location src: FNV PDB.
// CLASS NiVBChip. Name src: Gamebryo 1.2.2.6
class NiVBChip
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBChip() throw()
    {
        m_uiIndex = 0;
        m_pkBlock = 0;
        m_pkVB = 0;
        m_uiOffset = 0;
        m_uiSize = 0;
        m_uiLockFlags = 0;
        m_pkNextChip = 0;
        m_pkPrevChip = 0;
    }

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiVBChip() { m_pkVB = 0; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiVBChip* Create(NiVBBlock* block, D3DVertexBufferPtr vertexBuffer,
        UInt32 offset, UInt32 size, UInt32 index)
    {
        NiVBChip* chip = new NiVBChip;
        if (chip) {
            chip->m_uiIndex = index;
            chip->m_pkBlock = block;
            chip->m_pkVB = vertexBuffer;
            chip->m_uiOffset = offset;
            chip->m_uiSize = size;
            chip->m_uiLockFlags = 0;
        }
        return chip;
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBBlock* GetBlock() const { return m_pkBlock; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBDynamicSet* GetDynamicSet() const
    { return reinterpret_cast<NiVBDynamicSet*>(m_pkBlock); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    D3DVertexBufferPtr GetVB() const { return m_pkVB; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetOffset() const { return m_uiOffset; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetLockFlags() const { return m_uiLockFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSize() const { return m_uiSize; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetIndex() const { return m_uiIndex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBChip* GetNext() const { return m_pkNextChip; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVBChip* GetPrev() const { return m_pkPrevChip; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNext(NiVBChip* chip) { m_pkNextChip = chip; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPrev(NiVBChip* chip) { m_pkPrevChip = chip; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBlock(NiVBBlock* block) { m_pkBlock = block; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDynamicSet(NiVBDynamicSet* set)
    { m_pkBlock = reinterpret_cast<NiVBBlock*>(set); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVB(D3DVertexBufferPtr buffer) { m_pkVB = buffer; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOffset(UInt32 offset) { m_uiOffset = offset; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLockFlags(UInt32 flags) { m_uiLockFlags = flags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSize(UInt32 size) { m_uiSize = size; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIndex(UInt32 index) { m_uiIndex = index; }

private:
    UInt32 m_uiIndex;                     // 00. Name src: Gamebryo 1.2.2.6
    NiVBBlock* m_pkBlock;                 // 04. Name src: Gamebryo 1.2.2.6
    LPDIRECT3DVERTEXBUFFER9 m_pkVB;                         // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiOffset;                    // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLockFlags;                 // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiSize;                      // 14. Name src: Gamebryo 1.2.2.6
    NiVBChip* m_pkNextChip;               // 18. Name src: Gamebryo 1.2.2.6
    NiVBChip* m_pkPrevChip;               // 1C. Name src: Gamebryo 1.2.2.6

    friend class NiVBBlock;

public:
    // Donor API declarations (NiVBChip; Gamebryo 2.3.0.1 / 1.2.2.6).
    DWORD GetVBFence();
    void SetVBFence(DWORD dwFence);
};

#endif
