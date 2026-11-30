// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiNIFImageReader.h).
#ifndef GAMEBRYO_NINIFIMAGEREADER_H
#define GAMEBRYO_NINIFIMAGEREADER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <stddef.h>

// Type location src: OR PDB.
// CLASS NiNIFImageReader. Name src: EXE
class NiNIFImageReader : public NiImageReader
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733940 XB1.2.1 0x8262D158 PC1.2 0x00903330 PC1.1 0x007B7200 PC1.0 0x007B7140 XB1.0 ?.
    NiNIFImageReader();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007338B0 XB1.2.1 0x8262D010 PC1.2 0x009032A0 PC1.1 0x007B7180 PC1.0 0x007B70C0 XB1.0 ?.
    virtual ~NiNIFImageReader();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733920 XB1.2.1 ? PC1.2 0x00903310 PC1.1 0x007B71E0 PC1.0 0x007B7120 XB1.0 ?.
    virtual bool CanReadFile(const char* pcFileExtension) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPixelData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x007339E0 XB1.2.1 0x8262D228 PC1.2 0x009033D0 PC1.1 0x007B7290 PC1.0 0x007B71D0 XB1.0 ?.
    virtual NiPixelData* ReadFile(NiFile& kIst, NiPixelData* pkOptDest);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NiPixelDataPtr -> NiPointer<NiPixelData>).
    // FUNCTION PC1.2.1 0x00733AA0 XB1.2.1 0x8262D058 PC1.2 0x00903490 PC1.1 0x007B7340 PC1.0 0x007B7280 XB1.0 ?.
    virtual bool ReadHeader(NiFile& kIst, UInt32& uiWidth, UInt32& uiHeight,
        NiPixelFormat& kFormat, bool& bMipmap, UInt32& uiFaces);

protected:
    NiStream m_kStream; // 100. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
struct NiNIFImageReaderLayoutCheck
{
};

#endif
