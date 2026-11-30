// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h).
#ifndef GAMEBRYO_NIVISIBLEARRAY_H
#define GAMEBRYO_NIVISIBLEARRAY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Types.h"

class NiAVObject;
class NiGeometry;

class NiCamera;
class NiCullingProcess;
// Target-visible array used by NiCullingProcess. Unlike NiTArray, this
// Bethesda-era specialization has no vtable and uses 32-bit counters.
// Type location src: OR PDB.
// CLASS NiVisibleArray. Name src: Gamebryo 2.3.0.1
class NiVisibleArray
{
    friend void NiDrawScene(NiCamera* pkCamera, NiAVObject* pkScene, NiCullingProcess& kCuller, NiVisibleArray* pkVisibleSet);
public:
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00732200 XB1.2.1 ? PC1.2 0x00901E60 PC1.1 0x007A0980 PC1.0 0x007A0B30 XB1.0 ?.
    void SetAllocatedSize(UInt32 capacity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiVisibleArray() { delete m_ppkArray; }

protected:
    NiGeometry** m_ppkArray;          // 00. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiCurrentSize;                    // 04. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiAllocatedSize;                // 08. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiGrowBy;                  // 0C. Name src: Gamebryo 2.3.0.1

public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetCount() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetAllocatedSize() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetGrowBy() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGrowBy(unsigned int uiGrowBy);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometry& GetAt(unsigned int uiIndex) const { return *m_ppkArray[uiIndex]; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Add(NiGeometry& kObj)
    {
        if (m_uiCurrentSize == m_uiAllocatedSize)
            SetAllocatedSize(m_uiAllocatedSize + m_uiGrowBy);
        m_ppkArray[m_uiCurrentSize++] = &kObj;
    }

public:
    enum
    {
        DEF_GROW_BY = 1024,
    };
public:
    enum
    {
        DEF_MAX_SIZE = 1024,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveAll();
};

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiVisibleArray::GetCount() const
{
    return m_uiCurrentSize;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiVisibleArray::GetAllocatedSize() const
{
    return m_uiAllocatedSize;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiVisibleArray::GetGrowBy() const
{
    return m_uiGrowBy;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiVisibleArray::SetGrowBy(unsigned int uiGrowBy)
{
    if (uiGrowBy == 0)
        m_uiGrowBy = 1;
    else
        m_uiGrowBy = uiGrowBy;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiVisibleArray::RemoveAll()
{
    // Because we don't need to worry about smart pointers, this can be an
    // extremely fast function.
    m_uiCurrentSize = 0;
}

#endif
