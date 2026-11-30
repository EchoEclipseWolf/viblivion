// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiFile.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>





NiFile::CreateFunc NiFile::ms_pfnFileCreateFunc = NiFile::DefaultFileCreateFunc;
NiFile::AccessFunc NiFile::ms_pfnFileAccessFunc = NiFile::DefaultFileAccessFunc;

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007480D0 XB1.2.1 ? PC1.2 0x008C4EC0 PC1.1 0x0070BDA0 PC1.0 0x0070BF80 XB1.0 ?.
void NiFile::SetEndianSwap(bool bDoSwap) throw()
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00747FF0 XB1.2.1 ? PC1.2 0x008C4DE0 PC1.1 0x0070BCC0 PC1.0 0x0070BEA0 XB1.0 ?.
UInt32 NiFile::ReadNoSwap(NiBinaryStream* pkThis, void* pvBuffer, UInt32 uiBytes,
                              UInt32* componentSizes, UInt32 numComponents)
{
    return ((NiFile*)pkThis)->FileRead((UInt8*)pvBuffer, uiBytes);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00748010 XB1.2.1 ? PC1.2 0x008C4E00 PC1.1 0x0070BCE0 PC1.0 0x0070BEC0 XB1.0 ?.
UInt32 NiFile::WriteNoSwap(NiBinaryStream* pkThis, const void* pvBuffer, UInt32 uiBytes,
                               UInt32* componentSizes, UInt32 numComponents)
{
    return ((NiFile*)pkThis)->FileWrite((const UInt8*)pvBuffer, uiBytes);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00748030 XB1.2.1 0x8263EEB0 PC1.2 0x008C4E20 PC1.1 0x0070BD00 PC1.0 0x0070BEE0 XB1.0 ?.
UInt32 NiFile::ReadAndSwap(NiBinaryStream* pkThis, void* pvBuffer, UInt32 uiBytes,
                            UInt32* puiComponentSizes, UInt32 uiNumComponents)
{
    if (uiBytes <= 0)
        return 0;
    UInt32 uiBytesRead = ((NiFile*)pkThis)->FileRead((UInt8*)pvBuffer, uiBytes);
    DoByteSwap(pvBuffer, uiBytes, puiComponentSizes, uiNumComponents);
    return uiBytesRead;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00748070 XB1.2.1 0x8263F020 PC1.2 0x008C4E60 PC1.1 0x0070BD40 PC1.0 0x0070BF20 XB1.0 ?.
UInt32 NiFile::WriteAndSwap(NiBinaryStream* pkThis, const void* pvBuffer, UInt32 uiBytes,
                             UInt32* puiComponentSizes, UInt32 uiNumComponents)
{
    if (uiBytes <= 0)
        return 0;
    UInt8* pucTmpArray = new UInt8[uiBytes];
    memcpy(pucTmpArray, pvBuffer, uiBytes);
    DoByteSwap(pucTmpArray, uiBytes, puiComponentSizes, uiNumComponents);
    UInt32 uiBytesWritten = ((NiFile*)pkThis)->FileWrite(pucTmpArray, uiBytes);
    delete[] pucTmpArray;
    return uiBytesWritten;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748100 XB1.2.1 0x8263EF10 PC1.2 0x008C4EF0 PC1.1 0x0070BDD0 PC1.0 0x0070BFB0 XB1.0 ?.
NiFile* NiFile::GetFile(const char* pcName, OpenMode eMode, UInt32 uiSize)
{
    return ms_pfnFileCreateFunc(pcName, eMode, uiSize);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748110 XB1.2.1 0x8263EF20 PC1.2 0x008C4F00 PC1.1 0x0070BDE0 PC1.0 0x0070BFC0 XB1.0 ?.
NiFile* NiFile::DefaultFileCreateFunc(const char* pcName, OpenMode eMode, UInt32 uiSize)
{
    return new NiFile(pcName, eMode, uiSize);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748140 XB1.2.1 ? PC1.2 0x008C4F30 PC1.1 0x0070BE10 PC1.0 0x0070BFF0 XB1.0 ?.
void NiFile::SetFileCreateFunc(CreateFunc pfnFunc)
{
    ms_pfnFileCreateFunc = (pfnFunc == NULL) ? DefaultFileCreateFunc : pfnFunc;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748160 XB1.2.1 0x8263EF98 PC1.2 0x008C4F50 PC1.1 0x0070BE30 PC1.0 0x0070C010 XB1.0 ?.
bool NiFile::Access(const char* pcName, OpenMode eMode)
{
    return ms_pfnFileAccessFunc(pcName, eMode);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748170 XB1.2.1 0x8263EFA8 PC1.2 0x008C4F60 PC1.1 0x0070BE40 PC1.0 0x0070C020 XB1.0 ?.
bool NiFile::DefaultFileAccessFunc(const char* pcName, OpenMode eMode)
{
    NiFile kFile(pcName, eMode, 0);
    return kFile.m_bGood;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007481A0 XB1.2.1 ? PC1.2 0x008C4F90 PC1.1 0x0070BE70 PC1.0 0x0070C050 XB1.0 ?.
void NiFile::SetFileAccessFunc(AccessFunc pfnFunc)
{
    ms_pfnFileAccessFunc = (pfnFunc == NULL) ? DefaultFileAccessFunc : pfnFunc;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007481C0 XB1.2.1 ? PC1.2 0x008C4FB0 PC1.1 0x0070BE90 PC1.0 0x0070C070 XB1.0 ?.
NiFile::operator bool() const
{
    return m_bGood;
}
