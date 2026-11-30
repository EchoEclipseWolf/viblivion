// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/synfilt.h).
#ifndef OBLIVION_AUDIO_SYNFILT_H
#define OBLIVION_AUDIO_SYNFILT_H

#include "Types.h"
#include "Oblivion/Audio/bit_res.h"

// Ring of 16-bit PCM output samples written by the synthesis filter, owned by L3Decoder at +0C.
// CLASS Obuffer. Name src: OR PDB
// Output sample buffer.
// Type location src: OR PDB.
// CLASS Obuffer. Name src: OR PDB
class Obuffer
{
public:
    // FUNCTION PC1.2.1 0x006B57C0 XB1.2.1 ? PC1.2 0x006B51A0 PC1.1 0x0069C6A0 PC1.0 0x0069C610 XB1.0 ?.
    Obuffer();
    // FUNCTION PC1.2.1 F0x00732A20 XB1.2.1 ? PC1.2 F0x00902680 PC1.1 F0x007A2150 PC1.0 0x0069C630 XB1.0 ?.
    ~Obuffer();
    // Appends one PCM sample to the 0x480-sample ring.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void append(SInt16 asValue)
    {
        buffer[iWritePosition] = asValue;
        iWritePosition = (iWritePosition + 1) % 0x480;
    }

    SInt32 iWritePosition;  // 00. Name src: OR PDB
    SInt16* buffer;         // 04. Name src: OR PDB
};

// The polyphase synthesis filter of maplay, owned by L3Decoder at +08.
// Type location src: OR PDB.
// CLASS SynthesisFilter. Name src: OR PDB
class SynthesisFilter
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B5820 XB1.2.1 ? PC1.2 0x006B5200 PC1.1 0x0069C6C0 PC1.0 0x0069C640 XB1.0 ?.
    SynthesisFilter(float factor);
    // Zeroes both sample windows and the subband samples.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B47D0 XB1.2.1 ? PC1.2 0x006B41B0 PC1.1 0x0069B790 PC1.0 0x0069B700 XB1.0 ?.
    void reset();
private:
    // Converts a sample to 16 bits with saturation.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B57E0 XB1.2.1 ? PC1.2 0x006B51C0 PC1.1 0x0069B740 PC1.0 0x0069B6B0 XB1.0 ?.
    int clip(float afSample);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void input_sample(float sample, UInt32 subbandnumber);
    // Computes the next 32 PCM samples from the subband samples into the buffer.
    // Name src: maplay.
    // FUNCTION PC1.2.1 0x006B66A0 XB1.2.1 ? PC1.2 0x006B6080 PC1.1 0x0069D4A0 PC1.0 0x0069D420 XB1.0 ?.
    void CalculatePcmSamples(Obuffer* apBuffer);
    // Name src: maplay.
    // FUNCTION PC1.2.1 0x006B4820 XB1.2.1 ? PC1.2 0x006B4200 PC1.1 0x0069B7F0 PC1.0 0x0069B760 XB1.0 ?.
    void ComputeNewV();
    // Name src: maplay.
    // FUNCTION PC1.2.1 0x006B5840 XB1.2.1 ? PC1.2 0x006B5220 PC1.1 0x0069C6E0 PC1.0 0x0069C660 XB1.0 ?.
    void ComputePcmSamples(Obuffer* apBuffer);

private:
    float v1[0x200];            // 0000. Name src: OR PDB
    float v2[0x200];            // 0800. Name src: OR PDB
    float* actual_v;            // 1000. Name src: OR PDB
    UInt32 actual_write_pos;    // 1004. Name src: OR PDB
    float samples[0x20];        // 1008. Name src: OR PDB
    UInt32 channel;             // 1088. Name src: OR PDB
    float scalefactor;          // 108C. Name src: OR PDB

    // Synthesis window.
    // GLOBAL PC1.2.1 0x00A77C18 XB1.2.1 ? PC1.2 0x00A78120 PC1.1 0x00A45408 PC1.0 0x00A34840 XB1.0 ?. Name src: OR PDB
    static const float d[512];
};

#endif // OBLIVION_AUDIO_SYNFILT_H
