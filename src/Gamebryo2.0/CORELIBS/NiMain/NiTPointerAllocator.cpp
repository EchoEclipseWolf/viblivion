// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0044D810 XB1.2.1 0x8216F7C8 PC1.2 0x0044D9F0 PC1.1 0x00430880 PC1.0 0x00430930 XB1.0 ?.
void* NiTPointerAllocator<unsigned int>::Allocate()
{
    ms_kCriticalSection.Lock();
    NiTAbstractPoolAllocator<unsigned int>::AllocNode* pTmp = ms_pkFreeMem;
    if (!pTmp)
    {
        CreateFreeMem();
        pTmp = ms_pkFreeMem;
    }
    ms_pkFreeMem = pTmp->m_pkNext;
    pTmp->m_element = 0;
    pTmp->m_pkNext = 0;
    pTmp->m_pkData = 0;
    ms_kCriticalSection.Unlock();
    return pTmp;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0044D880 XB1.2.1 0x8216F858 PC1.2 0x0044DA60 PC1.1 0x00444C10 PC1.0 0x00444D40 XB1.0 ?.
void NiTPointerAllocator<unsigned int>::Deallocate(void* memory)
{
    ms_kCriticalSection.Lock();
    NiTAbstractPoolAllocator<unsigned int>::AllocNode* item = (NiTAbstractPoolAllocator<unsigned int>::AllocNode*)memory;
    item->m_pkData = 0;
    item->m_pkNext = ms_pkFreeMem;
    ms_pkFreeMem = item;
    ms_kCriticalSection.Unlock();
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0044D770 XB1.2.1 0x821701F8 PC1.2 0x0044D950 PC1.1 0x00430900 PC1.0 0x004309B0 XB1.0 ?.
void NiTAbstractPoolAllocator<unsigned int>::CreateFreeMem()
{
    ms_pkFreeMem = new NiTAbstractPoolAllocator<unsigned int>::AllocNode[ms_uiBlockSize];
    ms_pkFreeMem[ms_uiBlockSize - 1].m_pkNext = 0;
    // Element zero links blocks; elements one through the end are free items.
    UInt32 i = 1;
    do
    {
        ms_pkFreeMem[i].m_pkNext = &ms_pkFreeMem[i + 1];
    } while (i++ < ms_uiBlockSize - 2);

    if (ms_pkBlockHeader)
    {
        ms_pkFreeMem->m_pkNext = ms_pkBlockHeader;
        ms_pkBlockHeader = ms_pkFreeMem;
        ms_pkFreeMem = &ms_pkFreeMem[1];
    }
    else
    {
        ms_pkBlockHeader = ms_pkFreeMem;
        ms_pkBlockHeader->m_pkNext = 0;
        ms_pkFreeMem = &ms_pkFreeMem[1];
    }
}

// INIT PC1.2.1 0x009DC350 XB1.2.1 ? PC1.2 0x009DC070 PC1.1 0x009A2750 PC1.0 0x0099C6F0 XB1.0 ?.
// DEST PC1.2.1 0x00A186D0 XB1.2.1 ? PC1.2 0x00A183F0 PC1.1 0x009F01C0 PC1.0 0x009DEB70 XB1.0 ?.
NiCriticalSection NiTAbstractPoolAllocator<unsigned int>::ms_kCriticalSection;

// GLOBAL PC1.2.1 0x00B0686C XB1.2.1 ? PC1.2 0x00B0686C PC1.1 0x00AC82F4 PC1.0 0x00AB2CF4 XB1.0 ? NiTAbstractPoolAllocator<unsigned int>::ms_uiBlockSize. Name src: OR PDB
UInt32 NiTAbstractPoolAllocator<unsigned int>::ms_uiBlockSize = 2048;
// GLOBAL PC1.2.1 0x00B33EA8 XB1.2.1 ? PC1.2 0x00B33EA8 PC1.1 0x00AEEB5C PC1.0 0x00AD7EF4 XB1.0 ? NiTAbstractPoolAllocator<unsigned int>::ms_pkBlockHeader. Name src: OR PDB
NiTAbstractPoolAllocator<unsigned int>::AllocNode* NiTAbstractPoolAllocator<unsigned int>::ms_pkBlockHeader = 0;
// GLOBAL PC1.2.1 0x00B33EAC XB1.2.1 ? PC1.2 0x00B33EAC PC1.1 0x00AEEB5C PC1.0 0x00AD7EF4 XB1.0 ? NiTAbstractPoolAllocator<unsigned int>::ms_pkFreeMem. Name src: OR PDB
NiTAbstractPoolAllocator<unsigned int>::AllocNode* NiTAbstractPoolAllocator<unsigned int>::ms_pkFreeMem = 0;
