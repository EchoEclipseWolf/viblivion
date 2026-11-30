// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00732200 XB1.2.1 ? PC1.2 0x00901E60 PC1.1 0x007A0980 PC1.0 0x007A0B30 XB1.0 ?.
void NiVisibleArray::SetAllocatedSize(UInt32 uiSize)
{
    if (uiSize == m_uiAllocatedSize)
        return;
    if (uiSize < m_uiCurrentSize)
        m_uiCurrentSize = uiSize;

    NiGeometry** ppkSaveArray = m_ppkArray;
    m_uiAllocatedSize = uiSize;
    if (uiSize > 0)
    {
        m_ppkArray = new NiGeometry*[uiSize];
        if (m_uiCurrentSize)
            memcpy(m_ppkArray, ppkSaveArray, m_uiCurrentSize * sizeof(NiGeometry*));
    }
    else
    {
        m_ppkArray = 0;
    }
    delete[] ppkSaveArray;
}
