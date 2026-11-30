// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/MP3Decoder.h).
#ifndef OBLIVION_AUDIO_MP3DECODER_H
#define OBLIVION_AUDIO_MP3DECODER_H

#include "Types.h"

// Side information of one granule.
// Type location src: inferred.
// CLASS gr_info_s. Name src: OR PDB
class gr_info_s
{
public:
    UInt32 part2_3_length;          // 00. Name src: OR PDB
    UInt32 big_values;              // 04. Name src: OR PDB
    UInt32 global_gain;             // 08. Name src: OR PDB
    UInt32 scalefac_compress;       // 0C. Name src: OR PDB
    UInt32 window_switching_flag;   // 10. Name src: OR PDB
    UInt32 block_type;              // 14. Name src: OR PDB
    UInt32 mixed_block_flag;        // 18. Name src: OR PDB
    UInt32 table_select[3];         // 1C. Name src: OR PDB
    UInt32 subblock_gain[3];        // 28. Name src: OR PDB
    UInt32 region0_count;           // 34. Name src: OR PDB
    UInt32 region1_count;           // 38. Name src: OR PDB
    UInt32 preflag;                 // 3C. Name src: OR PDB
    UInt32 scalefac_scale;          // 40. Name src: OR PDB
    UInt32 count1table_select;      // 44. Name src: OR PDB
};

// Type location src: inferred.
// CLASS L3SideInfo. Name src: OR PDB
class L3SideInfo
{
public:
    UInt32 main_data_begin;         // 00. Name src: OR PDB
    UInt32 private_bits;            // 04. Name src: OR PDB
    UInt32 scfsi[4];                // 08. Name src: OR PDB
    gr_info_s gr[2];            // 18. Name src: OR PDB
};

// Header of the current MP3 frame.
// Type location src: inferred.
// CLASS Level3Header. Name src: OR PDB
class Level3Header
{
public:
    UInt32 flags;                   // 00. Name src: OR PDB
    UInt8 bitrate;                  // 04. Name src: OR PDB
    UInt8 pad05[3];                 // 05. Name src: inferred
    UInt32 samplefrequency;         // 08. Name src: OR PDB
    UInt32 frameLengthInBytes;      // 0C. Name src: OR PDB
    UInt32 nSlots;                  // 10. Name src: OR PDB
    L3SideInfo si;                  // 14. Name src: OR PDB
    UInt8 sideInfo[17];             // BC. Name src: OR PDB
    UInt8 padCD[3];                 // CD. Name src: inferred
};

// MP3 bitstream read from a whole file loaded into memory.
// Type location src: OR PDB.
// CLASS L3Stream. Name src: OR PDB
class L3Stream
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B45C0 XB1.2.1 ? PC1.2 0x006B3FA0 PC1.1 0x0069B540 PC1.0 0x0069B4B0 XB1.0 ?.
    L3Stream(char* filename);
    // FUNCTION PC1.2.1 0x006B31D0 XB1.2.1 ? PC1.2 0x006B2BB0 PC1.1 0x0069A1B0 PC1.0 0x0069A120 XB1.0 ?.
    ~L3Stream();
    // Loads the file and counts its frame sync words.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B4500 XB1.2.1 ? PC1.2 0x006B3EE0 PC1.1 0x0069A780 PC1.0 0x0069A6F0 XB1.0 ?.
    bool LoadBuffer(char* apPath);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B3240 XB1.2.1 ? PC1.2 0x006B2C20 PC1.1 0x0069A220 PC1.0 0x0069A190 XB1.0 ?.
    UInt32 GetBits(SInt32 n);
    // Advances to the next frame sync word.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B3200 XB1.2.1 ? PC1.2 0x006B2BE0 PC1.1 0x0069A1E0 PC1.0 0x0069A150 XB1.0 ?.
    bool ScanForFrameHeader();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B3790 XB1.2.1 ? PC1.2 0x006B3170 PC1.1 0x0069A840 PC1.0 0x0069A7B0 XB1.0 ?.
    bool ReadHeader();

    SInt32 FrameCount;  // 00. Name src: OR PDB
    Level3Header* m_FrameHeader;  // 04. Name src: OR PDB
    UInt8* buffer;  // 08. Name src: OR PDB
    UInt32 bufferSize;  // 0C. Name src: OR PDB
    SInt32 m_iCurrentIndex;  // 10. Name src: OR PDB
    SInt32 m_iBitIndex;  // 14. Name src: OR PDB
    bool m_bReady;  // 18. Name src: OR PDB
};

#include "Oblivion/Audio/bit_res.h"

// Huffman code table of the MPEG reference decoder.
// Type location src: inferred.
// CLASS huffcodetab. Name src: ISO dist10
struct huffcodetab
{
    char tablename[3];      // 00. Name src: OR PDB
    UInt32 xlen;            // 04. Name src: OR PDB
    UInt32 ylen;            // 08. Name src: OR PDB
    UInt32 linbits;         // 0C. Name src: OR PDB
    UInt32 linmax;          // 10. Name src: OR PDB
    SInt32 ref;             // 14. Name src: OR PDB
    UInt32* table;          // 18. Name src: OR PDB
    UInt8* hlen;            // 1C. Name src: OR PDB
    UInt8 (*val)[2];        // 20. Name src: OR PDB
    UInt32 treelen;         // 24. Name src: OR PDB
};

// Name src: ISO dist10.
// FUNCTION PC1.2.1 0x006B32F0 XB1.2.1 ? PC1.2 0x006B2CD0 PC1.1 0x0069A2C0 PC1.0 0x0069A230 XB1.0 ?.
SInt32 huffman_decoder(huffcodetab* h, SInt32* x, SInt32* y, SInt32* v, SInt32* w, BitReserve* apBits);

class Obuffer;

#include "Oblivion/Audio/synfilt.h"

#include "Oblivion/Audio/synfilt.h"

// Long and short block scale factors of a granule.
// Type location src: inferred.
// CLASS L3ScaleFactor. Name src: OR PDB
class L3ScaleFactor
{
public:
    SInt32 l[23];                   // 00. Name src: OR PDB
    SInt32 s[3][13];                // 5C. Name src: OR PDB
};

struct SBI;

// MPEG layer 3 decoder.
// Type location src: OR PDB.
// CLASS L3Decoder. Name src: OR PDB
class L3Decoder
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B1D40 XB1.2.1 ? PC1.2 0x006B1720 PC1.1 0x00698FB0 PC1.0 0x00698F20 XB1.0 ?.
    L3Decoder(L3Stream* apStream);
    // FUNCTION PC1.2.1 0x006B3500 XB1.2.1 ? PC1.2 0x006B2EE0 PC1.1 0x0069A4F0 PC1.0 0x0069A460 XB1.0 ?.
    ~L3Decoder();
    // Name src: ISO dist10.
    // FUNCTION PC1.2.1 0x006B3560 XB1.2.1 ? PC1.2 0x006B2F40 PC1.1 0x0069A550 PC1.0 0x0069A4C0 XB1.0 ?.
    void III_hufman_decode(SInt32 aiGranule);
    // Name src: ISO dist10.
    // FUNCTION PC1.2.1 0x006B2F30 XB1.2.1 ? PC1.2 0x006B2910 PC1.1 0x00699F10 PC1.0 0x00699E80 XB1.0 ?.
    void III_dequantize_sample(float* xr, SInt32 aiGranule);
    // Name src: ISO dist10.
    // FUNCTION PC1.2.1 0x006B2A30 XB1.2.1 ? PC1.2 0x006B2410 PC1.1 0x00699A00 PC1.0 0x00699970 XB1.0 ?.
    void III_get_scale_factors(SInt32 aiGranule);
    // Name src: maplay.
    // FUNCTION PC1.2.1 0x006B1EA0 XB1.2.1 ? PC1.2 0x006B1880 PC1.1 0x00699100 PC1.0 0x00699070 XB1.0 ?.
    void inv_mdct(float* in, float* out, SInt32 block_type);
    // Decodes the main data of the current frame into PCM samples and reads the next header; returns the
    // samples, or null when the stream ended or the main data is not available yet.
    // Name src: maplay.
    // FUNCTION PC1.2.1 0x006B3AE0 XB1.2.1 ? PC1.2 0x006B34C0 PC1.1 0x0069AB90 PC1.0 0x0069AB00 XB1.0 ?.
    SInt16* decode();

    L3Stream* stream;               // 0000. Name src: OR PDB
protected:
    BitReserve* br;        // 0004. Name src: OR PDB
    SynthesisFilter* filter;        // 0008. Name src: OR PDB
    Obuffer* outputBuffer;        // 000C. Name src: OR PDB
    SInt32 nonzero[2];              // 0010. Name src: OR PDB
    SInt32 CheckSumHuff;                 // 0018. Name src: OR PDB
    SInt32 is_1d[0x244];            // 001C. Name src: OR PDB
    float ro[32][18];                // 092C Name src: maplay. Name src: OR PDB
    float lr[32][18];                // 122C Name src: maplay. Name src: OR PDB
    float out_1d[0x240];            // 1B2C Name src: maplay. Name src: OR PDB
    float prevblck[0x240];          // 242C Name src: maplay. Name src: OR PDB
    float k[2][0x240];              // 2D2C. Name src: OR PDB
    // GLOBAL PC1.2.1 0x00B17F58 XB1.2.1 ? PC1.2 0x00B17F58 PC1.1 0x00AD84E8 PC1.0 0x00AC2ED8 XB1.0 ?. Name src: OR PDB
    static SBI sfBandIndex[6];
    // GLOBAL PC1.2.1 0x00B16320 XB1.2.1 ? PC1.2 0x00B16320 PC1.1 0x00AD68B0 PC1.0 0x00AC12A0 XB1.0 ?. Name src: OR PDB
    static SInt32 slen[2][16];
    // GLOBAL PC1.2.1 0x00B163A0 XB1.2.1 ? PC1.2 0x00B163A0 PC1.1 0x00AD6930 PC1.0 0x00AC1320 XB1.0 ?. Name src: OR PDB
    static SInt32 pretab[22];
    // GLOBAL PC1.2.1 0x00B18650 XB1.2.1 ? PC1.2 0x00B18650 PC1.1 0x00AD8BE0 PC1.0 0x00AC35D0 XB1.0 ?. Name src: OR PDB
    static SInt32 reorder_table[6][576];
    // GLOBAL PC1.2.1 0x00B18630 XB1.2.1 ? PC1.2 0x00B18630 PC1.1 0x00AD8BC0 PC1.0 0x00AC35B0 XB1.0 ?. Name src: OR PDB
    static float ca[8];
    // GLOBAL PC1.2.1 0x00B18610 XB1.2.1 ? PC1.2 0x00B18610 PC1.1 0x00AD8BA0 PC1.0 0x00AC3590 XB1.0 ?. Name src: OR PDB
    static float cs[8];
    // GLOBAL PC1.2.1 0x00B183D0 XB1.2.1 ? PC1.2 0x00B183D0 PC1.1 0x00AD8960 PC1.0 0x00AC3350 XB1.0 ?. Name src: OR PDB
    static float win[4][36];
    // GLOBAL PC1.2.1 0x00B1BC50 XB1.2.1 ? PC1.2 0x00B1BC50 PC1.1 0x00ADC1E0 PC1.0 0x00AC6BD0 XB1.0 ?. Name src: OR PDB
    static float t_43[8192];
    // GLOBAL PC1.2.1 0x00B182D0 XB1.2.1 ? PC1.2 0x00B182D0 PC1.1 0x00AD8860 PC1.0 0x00AC3250 XB1.0 ?. Name src: OR PDB
    static float two_to_negative_half_pow[64];
    SInt32 which_channels;          // 3F2C. Name src: OR PDB
    L3ScaleFactor III_scalefac_t;   // 3F30. Name src: OR PDB
    L3ScaleFactor scalefac;           // 4028. Name src: OR PDB
    SInt32 max_gr;                  // 4120 Name src: maplay. Name src: OR PDB
    SInt32 frame_start;             // 4124 Name src: maplay. Name src: OR PDB
    SInt32 part2_start;             // 4128 Name src: maplay. Name src: OR PDB
    SInt32 channels;                 // 412C. Name src: OR PDB
    SInt32 first_channel;                 // 4130. Name src: OR PDB
    SInt32 last_channel;                 // 4134. Name src: OR PDB
    SInt32 sfreq;  // 4138. Name src: OR PDB
};

#endif
