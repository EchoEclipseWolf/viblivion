// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/bit_res.cpp).
#include "BSShared/BSArchive.h"
#include <intrin.h>
#include <math.h>
#include "Oblivion/Audio/MP3Decoder.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x006AF660 XB1.2.1 ? PC1.2 0x006AF040 PC1.1 0x00696BE0 PC1.0 0x00696B10 XB1.0 ?.
BitReserve::BitReserve()
{
    UInt32 uiBit = 1;
    offset = 0;
    totbit = 0;
    buf_byte_idx = 0;
    buf = (UInt32*)operator new(0x4000);
    buf_bit_idx = 8;
    putmask = (UInt32*)operator new(0x80);
    *putmask = 0;
    for (SInt32 i = 1; i < 0x20; i++)
    {
        putmask[i] = putmask[i - 1] + uiBit;
        uiBit <<= 1;
    }
}

// FUNCTION PC1.2.1 0x006AF6D0 XB1.2.1 ? PC1.2 0x006AF0B0 PC1.1 0x00696C50 PC1.0 0x00696B80 XB1.0 ?.
BitReserve::~BitReserve()
{
    delete putmask;
    delete buf;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AF6F0 XB1.2.1 ? PC1.2 0x006AF0D0 PC1.1 0x00696C70 PC1.0 0x00696BA0 XB1.0 ?.
UInt32 BitReserve::hgetbits(UInt32 auiBits)
{
    totbit += auiBits;
    UInt32 uiValue = 0;
    while (auiBits > 0)
    {
        if (!buf_bit_idx)
        {
            buf_bit_idx = 8;
            buf_byte_idx += 1;
        }
        UInt32 k = buf_bit_idx;
        if (auiBits < k)
            k = auiBits;
        SInt32 tmp = buf[buf_byte_idx & 0xFFF] & putmask[buf_bit_idx];
        buf_bit_idx -= k;
        tmp >>= buf_bit_idx;
        auiBits -= k;
        uiValue |= tmp << auiBits;
    }
    return uiValue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AF750 XB1.2.1 ? PC1.2 0x006AF130 PC1.1 0x00696CE0 PC1.0 0x00696C10 XB1.0 ?.
UInt32 BitReserve::hget1bit()
{
    totbit += 1;
    if (!buf_bit_idx)
    {
        buf_bit_idx = 8;
        buf_byte_idx += 1;
    }
    UInt32 uiValue = buf[buf_byte_idx & 0xFFF] & putmask[buf_bit_idx];
    buf_bit_idx--;
    return uiValue >> buf_bit_idx;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AF7E0 XB1.2.1 ? PC1.2 0x006AF1C0 PC1.1 0x00696D90 PC1.0 0x00696CC0 XB1.0 ?.
void BitReserve::rewindNbytes(SInt32 aiBytes)
{
    totbit -= aiBytes << 3;
    buf_byte_idx -= aiBytes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AF790 XB1.2.1 ? PC1.2 0x006AF170 PC1.1 0x00696D20 PC1.0 0x00696C50 XB1.0 ?.
void BitReserve::hputbuf(SInt32 auiValue)
{
    buf[offset] = auiValue;
    offset = (offset + 1) & 0xFFF;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AF7B0 XB1.2.1 ? PC1.2 0x006AF190 PC1.1 0x00696D40 PC1.0 0x00696C70 XB1.0 ?.
void BitReserve::rewindNbits(SInt32 aiBits)
{
    totbit -= aiBits;
    buf_bit_idx += aiBits;
    while (buf_bit_idx >= 8)
    {
        buf_bit_idx -= 8;
        buf_byte_idx--;
    }
}
