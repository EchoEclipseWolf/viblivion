// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiMemStream.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiMemStream.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00748C10 XB1.2.1 ? PC1.2 0x009A96B0 PC1.1 0x00811140 PC1.0 0x00811070 XB1.0 ?.
UInt32 NiMemStream::ReadNoSwap(NiBinaryStream* pkThis, void* pvBuffer, UInt32 uiBytes,
                              UInt32* componentSizes, UInt32 numComponents)
{
    return ((NiMemStream*)pkThis)->MemRead(pvBuffer, uiBytes);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00748C30 XB1.2.1 ? PC1.2 0x009A96D0 PC1.1 0x00811160 PC1.0 0x00811090 XB1.0 ?.
UInt32 NiMemStream::WriteNoSwap(NiBinaryStream* pkThis, const void* pvBuffer, UInt32 uiBytes,
                               UInt32* componentSizes, UInt32 numComponents)
{
    return ((NiMemStream*)pkThis)->MemWrite(pvBuffer, uiBytes);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00748C50 XB1.2.1 0x8263FDC0 PC1.2 0x009A96F0 PC1.1 0x00811180 PC1.0 0x008110B0 XB1.0 ?.
UInt32 NiMemStream::ReadAndSwap(NiBinaryStream* pkThis, void* pvBuffer, UInt32 uiBytes,
                            UInt32* puiComponentSizes, UInt32 uiNumComponents)
{
    if (uiBytes <= 0)
        return 0;
    UInt32 uiBytesRead = ((NiMemStream*)pkThis)->MemRead(pvBuffer, uiBytes);
    DoByteSwap(pvBuffer, uiBytes, puiComponentSizes, uiNumComponents);
    return uiBytesRead;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00748C90 XB1.2.1 0x8263FE20 PC1.2 0x009A9730 PC1.1 0x008111C0 PC1.0 0x008110F0 XB1.0 ?.
UInt32 NiMemStream::WriteAndSwap(NiBinaryStream* pkThis, const void* pvBuffer, UInt32 uiBytes,
                             UInt32* puiComponentSizes, UInt32 uiNumComponents)
{
    if (uiBytes <= 0)
        return 0;
    UInt8* pucTmpArray = new UInt8[uiBytes];
    memcpy(pucTmpArray, pvBuffer, uiBytes);
    DoByteSwap(pucTmpArray, uiBytes, puiComponentSizes, uiNumComponents);
    UInt32 uiBytesWritten = ((NiMemStream*)pkThis)->MemWrite(pucTmpArray, uiBytes);
    delete[] pucTmpArray;
    return uiBytesWritten;
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00748CF0 XB1.2.1 0x8263FEA8 PC1.2 0x009A9790 PC1.1 0x00811220 PC1.0 0x00811150 XB1.0 ?.
void NiMemStream::SetEndianSwap(bool bDoSwap) throw()
{
    if (bDoSwap)
    {
        m_pfnRead = ReadAndSwap;
        m_pfnWrite = WriteAndSwap;
    }
    else
    {
        m_pfnRead = ReadNoSwap;
        m_pfnWrite = WriteNoSwap;
    }
}
