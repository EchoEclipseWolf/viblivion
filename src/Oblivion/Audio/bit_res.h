// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/bit_res.h).
#ifndef OBLIVION_AUDIO_BIT_RES_H
#define OBLIVION_AUDIO_BIT_RES_H

#include "Types.h"

// Decoder helper owned by L3Decoder at +04.
// CLASS BitReserve. Name src: OR PDB
// MPEG main data bit reservoir.
// Type location src: OR PDB.
// CLASS BitReserve. Name src: OR PDB
class BitReserve
{
    friend class L3Decoder;
public:
    // FUNCTION PC1.2.1 0x006AF660 XB1.2.1 ? PC1.2 0x006AF040 PC1.1 0x00696BE0 PC1.0 0x00696B10 XB1.0 ?.
    BitReserve();
    // FUNCTION PC1.2.1 0x006AF6D0 XB1.2.1 ? PC1.2 0x006AF0B0 PC1.1 0x00696C50 PC1.0 0x00696B80 XB1.0 ?.
    ~BitReserve();

    // Reads n bits.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AF6F0 XB1.2.1 ? PC1.2 0x006AF0D0 PC1.1 0x00696C70 PC1.0 0x00696BA0 XB1.0 ?.
    UInt32 hgetbits(UInt32 auiBits);
    // Reads one bit.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AF750 XB1.2.1 ? PC1.2 0x006AF130 PC1.1 0x00696CE0 PC1.0 0x00696C10 XB1.0 ?.
    UInt32 hget1bit();
    // Steps the bit position back. Name src: ISO dist10
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AF7B0 XB1.2.1 ? PC1.2 0x006AF190 PC1.1 0x00696D40 PC1.0 0x00696C70 XB1.0 ?.
    void rewindNbits(SInt32 aiBits);
    // Stores a byte in the main data ring buffer. Name src: ISO dist10
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AF790 XB1.2.1 ? PC1.2 0x006AF170 PC1.1 0x00696D20 PC1.0 0x00696C50 XB1.0 ?.
    void hputbuf(SInt32 auiValue);
    // Steps the byte position back. Name src: ISO dist10
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AF7E0 XB1.2.1 ? PC1.2 0x006AF1C0 PC1.1 0x00696D90 PC1.0 0x00696CC0 XB1.0 ?.
    void rewindNbytes(SInt32 aiBytes);

private:
    UInt32 offset;          // 00. Name src: OR PDB
    UInt32 totbit;          // 04. Name src: OR PDB
    UInt32 buf_byte_idx;    // 08. Name src: OR PDB
    UInt32* buf;            // 0C. Name src: OR PDB
    UInt32 buf_bit_idx;     // 10. Name src: OR PDB
    UInt32* putmask;        // 14. Name src: OR PDB
};

#endif // OBLIVION_AUDIO_BIT_RES_H
