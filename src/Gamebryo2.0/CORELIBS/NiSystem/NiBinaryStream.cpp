// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "SDK/BSMemory/MemoryHeap.h"

// The target keeps this process-wide stream policy as a byte in .data.
bool NiBinaryStream::ms_bEndianMatchHint = false;

// FUNCTION PC1.2.1 0x00748220 XB1.2.1 0x8263F0F0 PC1.2 0x008C5010 PC1.1 0x0070C1E0 PC1.0 0x0070C3C0 XB1.0 ?.
NiBinaryStream::NiBinaryStream()
{
    // Set read and write function pointers as explicitly invalid.
    // Derived classes MUST assign before reading/writing.
    m_pfnRead = 0;
    m_pfnWrite = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748240 XB1.2.1 0x8263F110 PC1.2 0x008C5030 PC1.1 0x0070C200 PC1.0 0x0070C3E0 XB1.0 ?.
NiBinaryStream::~NiBinaryStream()
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748330 XB1.2.1 0x8263F2B8 PC1.2 0x008C5120 PC1.1 0x0070C310 PC1.0 0x0070C4F0 XB1.0 ?.
UInt32 NiBinaryStream::GetLine(char* pBuffer, UInt32 uiMaxBytes)
{
    unsigned int uiBytesRead = 0;
    unsigned int i = 0;

    assert(uiMaxBytes > 0);

    while (i + 1 < uiMaxBytes)
    {
        char c;
        unsigned int uiRead = Read(&c, 1);
        uiBytesRead += uiRead;

        if (uiRead != 1 || c == '\n')
            break;

        if (c != '\r')
            pBuffer[i++] = c;
    }

    pBuffer[i] = 0;

    return uiBytesRead;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007483C0 XB1.2.1 0x8263F360 PC1.2 0x008C51B0 PC1.1 0x0070C3A0 PC1.0 0x0070C580 XB1.0 ?.
UInt32 NiBinaryStream::PutS(const char* pBuffer)
{
    unsigned int i = 0;

    while (*pBuffer != 0)
    {
        if (Write(pBuffer++, 1) == 1)
        {
            i++;
        }
        else
        {
            break;
        }
    }

    return i;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00748250 XB1.2.1 ? PC1.2 0x008C5040 PC1.1 0x0070C210 PC1.0 0x0070C3F0 XB1.0 ?.
bool NiBinaryStream::GetEndianMatchHint()
{
    return ms_bEndianMatchHint;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00748260 XB1.2.1 0x8263F130 PC1.2 0x008C5050 PC1.1 0x0070C220 PC1.0 0x0070C400 XB1.0 ?.
void NiBinaryStream::DoByteSwap(void* pvData, UInt32 uiTotalBytes, UInt32* puiComponentSizes, UInt32 uiNumComponents)
{
    UInt8* data = (UInt8*)pvData;
    UInt32 uiSize = 0;
    while (uiSize < uiTotalBytes)
    {
        for (UInt32 j = 0; j < uiNumComponents; ++j)
        {
            UInt32 uiCompSize = puiComponentSizes[j];
            switch (uiCompSize)
            {
            case 2:
                NiEndian::Swap16((char*)data, 1);
                break;
            case 4:
                NiEndian::Swap32((char*)data, 1);
                break;
            case 8:
                NiEndian::Swap64((char*)data, 1);
                break;
            case 1:
                if (uiNumComponents == 1)
                    return;
                break;
            }
            data = &data[uiCompSize];
            uiSize += uiCompSize;
        }
    }
    assert(uiSize == uiTotalBytes);
}

// FUNCTION PC1.2.1 0x00748310 XB1.2.1 ? PC1.2 0x008C5100 PC1.1 0x0070C2F0 PC1.0 0x0070C4D0 XB1.0 ?.

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007481D0 XB1.2.1 ? PC1.2 0x008C4FC0 PC1.1 - PC1.0 - XB1.0 ?.
void NiEndian::Swap64(char* pcValue, unsigned int uiCount)
{
    for (unsigned int ui = 0; ui < uiCount; ui++)
    {
        _NiSwap(&pcValue[0], &pcValue[7]);
        _NiSwap(&pcValue[1], &pcValue[6]);
        _NiSwap(&pcValue[2], &pcValue[5]);
        _NiSwap(&pcValue[3], &pcValue[4]);
        pcValue += 8;
    }
}
