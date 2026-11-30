// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiMemStream.h).
#ifndef GAMEBRYO_NIMEMSTREAM_H
#define GAMEBRYO_NIMEMSTREAM_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"

// Type location src: OR PDB.
// CLASS NiMemStream. Name src: EXE
class NiMemStream : public NiBinaryStream
{
public:
    // FUNCTION PC1.2.1 0x00748860 XB1.2.1 0x8263F898 PC1.2 0x009A9520 PC1.1 0x007A1F60 PC1.0 0x007A2110 XB1.0 ?.
    NiMemStream() throw();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00748820 XB1.2.1 0x8263F840 PC1.2 0x009A94E0 PC1.1 0x007A1F20 PC1.0 0x007A20D0 XB1.0 ?.
    NiMemStream(const void* pBuffer, UInt32 uiSize);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007488B0 XB1.2.1 0x8263F908 PC1.2 0x009A9570 PC1.1 0x007A1FA0 PC1.0 0x007A2150 XB1.0 ?.
    virtual ~NiMemStream();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual operator bool() const { return true; }
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00748CF0 XB1.2.1 0x8263FEA8 PC1.2 0x009A9790 PC1.1 0x00811220 PC1.0 0x00811150 XB1.0 ?.
    virtual void SetEndianSwap(bool bDoSwap) throw();

protected:
    // Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x007488E0 XB1.2.1 0x8263F968 PC1.2 0x009A95A0 PC1.1 0x007A1FD0 PC1.0 0x007A2180 XB1.0 ?.
    UInt32 MemRead(void* buffer, UInt32 bytes);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00748920 XB1.2.1 0x8263F9D8 PC1.2 0x009A95E0 PC1.1 0x007A2010 PC1.0 0x007A21C0 XB1.0 ?.
    UInt32 MemWrite(const void* pBuffer, UInt32 uiBytes);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007489A0 XB1.2.1 ? PC1.2 0x009A9660 PC1.1 0x007A20B0 PC1.0 0x007A2260 XB1.0 ?.
    void* Str();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSize() const { return m_uiWrite; }

protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00748C10 XB1.2.1 ? PC1.2 0x009A96B0 PC1.1 0x00811140 PC1.0 0x00811070 XB1.0 ?.
    static UInt32 ReadNoSwap(NiBinaryStream* stream, void* buffer, UInt32 bytes,
                             UInt32* componentSizes, UInt32 numComponents);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00748C30 XB1.2.1 ? PC1.2 0x009A96D0 PC1.1 0x00811160 PC1.0 0x00811090 XB1.0 ?.
    static UInt32 WriteNoSwap(NiBinaryStream* stream, const void* buffer, UInt32 bytes,
                              UInt32* componentSizes, UInt32 numComponents);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00748C50 XB1.2.1 0x8263FDC0 PC1.2 0x009A96F0 PC1.1 0x00811180 PC1.0 0x008110B0 XB1.0 ?.
    static UInt32 ReadAndSwap(NiBinaryStream* pkThis, void* pvBuffer, UInt32 uiBytes,
                           UInt32* puiComponentSizes, UInt32 uiNumComponents);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00748C90 XB1.2.1 0x8263FE20 PC1.2 0x009A9730 PC1.1 0x008111C0 PC1.0 0x008110F0 XB1.0 ?.
    static UInt32 WriteAndSwap(NiBinaryStream* pkThis, const void* pvBuffer, UInt32 uiBytes,
                            UInt32* puiComponentSizes, UInt32 uiNumComponents);

    char* m_pBuffer;    // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRead; // 10 read position. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiWrite;     // 14 bytes available. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiAllocSize; // 18 zero for externally supplied buffers. Name src: Gamebryo 1.2.2.6
    bool m_bUserMemory;       // 1C. Name src: Gamebryo 1.2.2.6
    bool m_bFreeze;  // 1D ownership transferred to caller. Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Freeze(bool bFreeze);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiMemStream::Freeze(bool bFreeze)
{
    m_bFreeze = bFreeze;
}

#endif
