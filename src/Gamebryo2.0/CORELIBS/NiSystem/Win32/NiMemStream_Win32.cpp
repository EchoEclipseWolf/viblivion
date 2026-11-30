// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/Win32/NiMemStream_Win32.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiMemStream.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00748820 XB1.2.1 0x8263F840 PC1.2 0x009A94E0 PC1.1 0x007A1F20 PC1.0 0x007A20D0 XB1.0 ?.
NiMemStream::NiMemStream(const void* pBuffer, UInt32 uiSize)
{
    m_pBuffer = (char*)pBuffer;
    m_uiWrite = uiSize;
    m_uiRead = 0;
    m_uiAllocSize = 0;
    m_bFreeze = false;
    SetEndianSwap(false);
}

// FUNCTION PC1.2.1 0x00748860 XB1.2.1 0x8263F898 PC1.2 0x009A9520 PC1.1 0x007A1F60 PC1.0 0x007A2110 XB1.0 ?.
NiMemStream::NiMemStream() throw()
{
    m_pBuffer = new char[m_uiAllocSize = 1024];
    m_uiRead = m_uiWrite = 0;
    m_bFreeze = false;
    SetEndianSwap(false);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007488B0 XB1.2.1 0x8263F908 PC1.2 0x009A9570 PC1.1 0x007A1FA0 PC1.0 0x007A2150 XB1.0 ?.
NiMemStream::~NiMemStream()
{
    if (m_uiAllocSize > 0 && !m_bFreeze)
    {
        delete[] m_pBuffer;
    }
}

// Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007488E0 XB1.2.1 0x8263F968 PC1.2 0x009A95A0 PC1.1 0x007A1FD0 PC1.0 0x007A2180 XB1.0 ?.
UInt32 NiMemStream::MemRead(void* pBuffer, UInt32 uiBytes)
{
    unsigned int uiUnreadBytes;

    uiUnreadBytes = m_uiWrite - m_uiRead;
    if (uiBytes > uiUnreadBytes)
    {
        uiBytes = uiUnreadBytes;
    }
    
    memcpy(pBuffer, &m_pBuffer[m_uiRead], uiBytes);
    m_uiRead += uiBytes;
    return uiBytes;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00748920 XB1.2.1 0x8263F9D8 PC1.2 0x009A95E0 PC1.1 0x007A2010 PC1.0 0x007A21C0 XB1.0 ?.
UInt32 NiMemStream::MemWrite(const void* pBuffer, UInt32 uiBytes)
{
    // can't write to a stream created with a user-specified buffer
    if (m_uiAllocSize == 0)
        return 0;
    UInt32 uiUnwrittenBytes = m_uiAllocSize - m_uiWrite;
    if (uiBytes > uiUnwrittenBytes)
    {
        UInt32 capacity = uiBytes <= m_uiAllocSize + uiUnwrittenBytes
            ? 2 * m_uiAllocSize : m_uiAllocSize - uiUnwrittenBytes + uiBytes;
        char* pNewBuffer = new char[capacity];
        memcpy(pNewBuffer, m_pBuffer, m_uiWrite);
        delete[] m_pBuffer;
        m_pBuffer = pNewBuffer;
        m_uiAllocSize = capacity;
    }
    memcpy(&m_pBuffer[m_uiWrite], pBuffer, uiBytes);
    m_uiWrite += uiBytes;
    return uiBytes;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007489A0 XB1.2.1 ? PC1.2 0x009A9660 PC1.1 0x007A20B0 PC1.0 0x007A2260 XB1.0 ?.
void* NiMemStream::Str()
{
    m_bFreeze = true;
    return m_pBuffer;
}

// FUNCTION PC1.2.1 0x007489B0 XB1.2.1 0x8263FAA8 PC1.2 0x009A9670 PC1.1 0x007A20C0 PC1.0 0x007A2270 XB1.0 ?.
