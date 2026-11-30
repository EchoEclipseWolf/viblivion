// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h).
#ifndef GAMEBRYO_NIIMAGEREADER_H
#define GAMEBRYO_NIIMAGEREADER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Types.h"

class NiFile;
class NiPixelData;

// Type location src: OR PDB.
// CLASS NiImageReader. Name src: EXE
class NiImageReader
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00733860 XB1.2.1 ? PC1.2 0x00903280 PC1.1 0x007B7160 PC1.0 0x007BAEC0 XB1.0 ?.
    virtual inline ~NiImageReader()
    {
    }
    virtual bool CanReadFile(const char* pcFileExtension) const = 0;
    virtual NiPixelData* ReadFile(NiFile& kIst, NiPixelData* pkOptDest) = 0;
    virtual bool ReadHeader(NiFile& kIst, UInt32& uiWidth, UInt32& uiHeight,
        NiPixelFormat& kFormat, bool& bMipmap, UInt32& uiFaces) = 0;

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiImageReader() {}

protected:
    // Lands at 0x80 because NiCriticalSection is 128-byte aligned.
    NiCriticalSection m_kReadCriticalSection; // 80. Name src: Gamebryo 1.2.2.6
};

#endif
