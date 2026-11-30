// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h).
#ifndef GAMEBRYO_NIBINARYSTREAM_H
#define GAMEBRYO_NIBINARYSTREAM_H

#include "Types.h"


// Gamebryo byte stream. Reads and writes go through function-pointer members
// (not virtuals) so endian-swapping variants can be swapped in.
// Type location src: OR PDB.
// CLASS NiBinaryStream. Name src: EXE
class NiBinaryStream
{
    friend class TESSaveLoadGame;
public:
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00748250 XB1.2.1 ? PC1.2 0x008C5040 PC1.1 0x0070C210 PC1.0 0x0070C3F0 XB1.0 ?.
    static bool GetEndianMatchHint();
    typedef unsigned int (*ReadFunction)(NiBinaryStream* stream, void* buffer, unsigned int bytes,
                                         unsigned int* componentSizes, unsigned int numComponents);
    typedef unsigned int (*WriteFunction)(NiBinaryStream* stream, const void* buffer, unsigned int bytes,
                                          unsigned int* componentSizes, unsigned int numComponents);

    // FUNCTION PC1.2.1 0x00748220 XB1.2.1 0x8263F0F0 PC1.2 0x008C5010 PC1.1 0x0070C1E0 PC1.0 0x0070C3C0 XB1.0 ?.
    NiBinaryStream();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00748240 XB1.2.1 0x8263F110 PC1.2 0x008C5030 PC1.1 0x0070C200 PC1.0 0x0070C3E0 XB1.0 ?.
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void SetEndianSwap(bool swap) throw() = 0;

protected:
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00748260 XB1.2.1 0x8263F130 PC1.2 0x008C5050 PC1.1 0x0070C220 PC1.0 0x0070C400 XB1.0 ?.
    static void DoByteSwap(void* pvData, unsigned int uiBytes,
                           unsigned int* puiComponentSizes, unsigned int uiNumComponents);

public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int BinaryRead(void* buffer, unsigned int bytes, unsigned int* componentSizes,
                            unsigned int numComponents)
    {
        return m_pfnRead(this, buffer, bytes, componentSizes, numComponents);
    }

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int BinaryWrite(const void* buffer, unsigned int bytes, unsigned int* componentSizes,
                             unsigned int numComponents)
    {
        return m_pfnWrite(this, buffer, bytes, componentSizes, numComponents);
    }

    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0042C8E0 XB1.2.1 ? PC1.2 0x0042C680 PC1.1 0x0042AFA0 PC1.0 0x0042B010 XB1.0 ?.
    UInt32 Read(void* pvBuffer, UInt32 uiBytes)
    {
        unsigned int size = 1;
        return BinaryRead(pvBuffer, uiBytes, &size, 1);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 Write(const void* buffer, UInt32 bytes)
    {
        unsigned int size = 1;
        return BinaryWrite(buffer, bytes, &size, 1);
    }
    // Old spellings, kept for files edited elsewhere.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 ReadBytes(void* buffer, UInt32 bytes) { return NiBinaryStream::Read(buffer, bytes); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 WriteBytes(const void* buffer, UInt32 bytes) { return NiBinaryStream::Write(buffer, bytes); }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00748330 XB1.2.1 0x8263F2B8 PC1.2 0x008C5120 PC1.1 0x0070C310 PC1.0 0x0070C4F0 XB1.0 ?.
    UInt32 GetLine(char* pvBuffer, UInt32 uiMaxBytes);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007483C0 XB1.2.1 0x8263F360 PC1.2 0x008C51B0 PC1.1 0x0070C3A0 PC1.0 0x0070C580 XB1.0 ?.
    UInt32 PutS(const char* pvBuffer);

protected:
    ReadFunction m_pfnRead;     // 04. Name src: Gamebryo 2.3.0.1
    WriteFunction m_pfnWrite;   // 08. Name src: Gamebryo 2.3.0.1
public:
    typedef unsigned int (*NIBINARYSTREAM_READFN)( NiBinaryStream* pkThis, void* pvBuffer, unsigned int uiBytes, unsigned int* puiComponentSizes, unsigned int uiNumComponents);
    typedef unsigned int (*NIBINARYSTREAM_WRITEFN)( NiBinaryStream* pkThis, const void* pvBuffer, unsigned int uiBytes, unsigned int* puiComponentSizes, unsigned int uiNumComponents);
protected:
    static bool ms_bEndianMatchHint;

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetEndianMatchHint(bool bForceMatch);
};

// Reads/writes count elements of T.
// BinaryRead directly) is needed to match the original instruction order.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiBinaryStreamLoad(NiBinaryStream* stream, T* value, unsigned int count)
{
    unsigned int size = sizeof(T);
    unsigned int bytesToRead = sizeof(T) * count;
    stream->BinaryRead(value, bytesToRead, &size, 1);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiBinaryStreamSave(NiBinaryStream* stream, const T* value, unsigned int count)
{
    unsigned int size = sizeof(T);
    unsigned int bytesToWrite = size * count;
    stream->BinaryWrite(value, bytesToWrite, &size, 1);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiBinaryStreamLoad(NiBinaryStream& stream, T* value, unsigned int count)
{
    NiBinaryStreamLoad(&stream, value, count);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiBinaryStreamSave(NiBinaryStream& stream, const T* value, unsigned int count)
{
    NiBinaryStreamSave(&stream, value, count);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& binstream, T& value)
{
    NiBinaryStreamLoad(binstream, &value, 1);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& binstream, T* value, unsigned int uiNumEls)
{
    NiBinaryStreamLoad(binstream, value, uiNumEls);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& binstream, T& value)
{
    NiBinaryStreamSave(binstream, &value, 1);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& binstream, T* value, unsigned int uiNumEls)
{
    NiBinaryStreamSave(binstream, value, uiNumEls);
}

// Enums are streamed as an int. Name src: Gamebryo 1.2
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiBinaryStreamLoadEnum(NiBinaryStream& is, T* pValue)
{
    int iDummy;
    NiBinaryStreamLoad(is, &iDummy, 1);
    *pValue = (T)iDummy;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiBinaryStreamSaveEnum(NiBinaryStream& os, const T& value)
{
    int iValue = (int)value;
    NiBinaryStreamSave(os, &iValue, 1);
}

// Reads/writes uiNumEls elements made of the given component sizes (each
// component is endian swapped on its own).
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBinaryStreamLoad(NiBinaryStream* stream, void* value,
    unsigned int numEls, unsigned int* componentSizes,
    unsigned int numComponents)
{
    unsigned int size = 0;
    for (unsigned int i = 0; i < numComponents; ++i)
        size += componentSizes[i];
    stream->BinaryRead(value, numEls * size, componentSizes, numComponents);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBinaryStreamSave(NiBinaryStream* stream, const void* value,
    unsigned int numEls, unsigned int* componentSizes,
    unsigned int numComponents)
{
    unsigned int size = 0;
    for (unsigned int i = 0; i < numComponents; ++i)
        size += componentSizes[i];
    stream->BinaryWrite(value, numEls * size, componentSizes, numComponents);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBinaryStream::SetEndianMatchHint(bool bForceMatch)
{
    ms_bEndianMatchHint = bForceMatch;
}

#endif
