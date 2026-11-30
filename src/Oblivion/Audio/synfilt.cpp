// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/synfilt.cpp).
// Polyphase synthesis filter of the MP3 decoder (maplay synthesis_filter.cpp).
#include "Oblivion/Audio/MP3Decoder.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <math.h>

// FUNCTION PC1.2.1 0x006B57C0 XB1.2.1 ? PC1.2 0x006B51A0 PC1.1 0x0069C6A0 PC1.0 0x0069C610 XB1.0 ?.
Obuffer::Obuffer()
{
    buffer = (SInt16*)operator new(0x900);
    iWritePosition = 0;
}

// FUNCTION PC1.2.1 F0x00732A20 XB1.2.1 ? PC1.2 F0x00902680 PC1.1 F0x007A2150 PC1.0 0x0069C630 XB1.0 ?.
Obuffer::~Obuffer()
{
    delete buffer;
}

// Synthesis window of the filter (maplay d[512]).
// GLOBAL PC1.2.1 0x00A77C18 XB1.2.1 ? PC1.2 0x00A78120 PC1.1 0x00A45408 PC1.0 0x00A34840 XB1.0 ?. Name src: OR PDB
const float SynthesisFilter::d[512] = { 0.0f, -0.000442505f, 0.003250122f, -0.007003784f, 0.031082153f, -0.07862854f, 0.10031128f, -0.57203674f, 1.144989f, 0.57203674f, 0.10031128f, 0.07862854f, 0.031082153f, 0.007003784f, 0.003250122f, 0.000442505f, -1.5259e-05f, -0.000473022f, 0.003326416f, -0.007919312f, 0.030517578f, -0.08418274f, 0.090927124f, -0.6002197f, 1.1442871f, 0.54382324f, 0.1088562f, 0.07305908f, 0.03147888f, 0.006118774f, 0.003173828f, 0.000396729f, -1.5259e-05f, -0.000534058f, 0.003387451f, -0.008865356f, 0.029785156f, -0.08970642f, 0.08068848f, -0.6282959f, 1.1422119f, 0.51560974f, 0.11657715f, 0.06752014f, 0.03173828f, 0.0052948f, 0.003082275f, 0.000366211f, -1.5259e-05f, -0.000579834f, 0.003433228f, -0.009841919f, 0.028884888f, -0.09516907f, 0.06959534f, -0.6562195f, 1.1387634f, 0.48747253f, 0.12347412f, 0.06199646f, 0.031845093f, 0.004486084f, 0.002990723f, 0.000320435f, -1.5259e-05f, -0.00062561f, 0.003463745f, -0.010848999f, 0.027801514f, -0.10054016f, 0.057617188f, -0.6839142f, 1.1339264f, 0.45947266f, 0.12957764f, 0.056533813f, 0.031814575f, 0.003723145f, 0.00289917f, 0.000289917f, -1.5259e-05f, -0.000686646f, 0.003479004f, -0.011886597f, 0.026535034f, -0.1058197f, 0.044784546f, -0.71131897f, 1.1277466f, 0.43165588f, 0.1348877f, 0.051132202f, 0.031661987f, 0.003005981f, 0.002792358f, 0.000259399f, -1.5259e-05f, -0.000747681f, 0.003479004f, -0.012939453f, 0.02508545f, -0.110946655f, 0.031082153f, -0.7383728f, 1.120224f, 0.40408325f, 0.13945007f, 0.045837402f, 0.03138733f, 0.002334595f, 0.002685547f, 0.000244141f, -3.0518e-05f, -0.000808716f, 0.003463745f, -0.014022827f, 0.023422241f, -0.11592102f, 0.01651001f, -0.7650299f, 1.1113739f, 0.37680054f, 0.14326477f, 0.040634155f, 0.03100586f, 0.001693726f, 0.002578735f, 0.000213623f, -3.0518e-05f, -0.00088501f, 0.003417969f, -0.01512146f, 0.021575928f, -0.12069702f, 0.001068115f, -0.791214f, 1.1012115f, 0.34986877f, 0.1463623f, 0.03555298f, 0.030532837f, 0.001098633f, 0.002456665f, 0.000198364f, -3.0518e-05f, -0.000961304f, 0.003372192f, -0.016235352f, 0.01953125f, -0.1252594f, -0.015228271f, -0.816864f, 1.0897827f, 0.32331848f, 0.1487732f, 0.03060913f, 0.029937744f, 0.000549316f, 0.002349854f, 0.000167847f, -3.0518e-05f, -0.001037598f, 0.00328064f, -0.017349243f, 0.01725769f, -0.12956238f, -0.03237915f, -0.84194946f, 1.0771179f, 0.2972107f, 0.15049744f, 0.025817871f, 0.029281616f, 3.0518e-05f, 0.002243042f, 0.000152588f, -4.5776e-05f, -0.001113892f, 0.003173828f, -0.018463135f, 0.014801025f, -0.1335907f, -0.050354004f, -0.8663635f, 1.0632172f, 0.2715912f, 0.15159607f, 0.0211792f, 0.028533936f, -0.000442505f, 0.002120972f, 0.000137329f, -4.5776e-05f, -0.001205444f, 0.003051758f, -0.019577026f, 0.012115479f, -0.13729858f, -0.06916809f, -0.89009094f, 1.0481567f, 0.24650574f, 0.15206909f, 0.016708374f, 0.02772522f, -0.000869751f, 0.00201416f, 0.00012207f, -6.1035e-05f, -0.001296997f, 0.002883911f, -0.020690918f, 0.009231567f, -0.14067078f, -0.088775635f, -0.9130554f, 1.0319366f, 0.22198486f, 0.15196228f, 0.012420654f, 0.02684021f, -0.001266479f, 0.001907349f, 0.000106812f, -6.1035e-05f, -0.00138855f, 0.002700806f, -0.02178955f, 0.006134033f, -0.14367676f, -0.10916138f, -0.9351959f, 1.0146179f, 0.19805908f, 0.15130615f, 0.00831604f, 0.025909424f, -0.001617432f, 0.001785278f, 0.000106812f, -7.6294e-05f, -0.001480103f, 0.002487183f, -0.022857666f, 0.002822876f, -0.1462555f, -0.13031006f, -0.95648193f, 0.99624634f, 0.17478943f, 0.15011597f, 0.004394531f, 0.024932861f, -0.001937866f, 0.001693726f, 9.1553e-05f, -7.6294e-05f, -0.001586914f, 0.002227783f, -0.023910522f, -0.000686646f, -0.14842224f, -0.15220642f, -0.9768524f, 0.9768524f, 0.15220642f, 0.14842224f, 0.000686646f, 0.023910522f, -0.002227783f, 0.001586914f, 7.6294e-05f, -9.1553e-05f, -0.001693726f, 0.001937866f, -0.024932861f, -0.004394531f, -0.15011597f, -0.17478943f, -0.99624634f, 0.95648193f, 0.13031006f, 0.1462555f, -0.002822876f, 0.022857666f, -0.002487183f, 0.001480103f, 7.6294e-05f, -0.000106812f, -0.001785278f, 0.001617432f, -0.025909424f, -0.00831604f, -0.15130615f, -0.19805908f, -1.0146179f, 0.9351959f, 0.10916138f, 0.14367676f, -0.006134033f, 0.02178955f, -0.002700806f, 0.00138855f, 6.1035e-05f, -0.000106812f, -0.001907349f, 0.001266479f, -0.02684021f, -0.012420654f, -0.15196228f, -0.22198486f, -1.0319366f, 0.9130554f, 0.088775635f, 0.14067078f, -0.009231567f, 0.020690918f, -0.002883911f, 0.001296997f, 6.1035e-05f, -0.00012207f, -0.00201416f, 0.000869751f, -0.02772522f, -0.016708374f, -0.15206909f, -0.24650574f, -1.0481567f, 0.89009094f, 0.06916809f, 0.13729858f, -0.012115479f, 0.019577026f, -0.003051758f, 0.001205444f, 4.5776e-05f, -0.000137329f, -0.002120972f, 0.000442505f, -0.028533936f, -0.0211792f, -0.15159607f, -0.2715912f, -1.0632172f, 0.8663635f, 0.050354004f, 0.1335907f, -0.014801025f, 0.018463135f, -0.003173828f, 0.001113892f, 4.5776e-05f, -0.000152588f, -0.002243042f, -3.0518e-05f, -0.029281616f, -0.025817871f, -0.15049744f, -0.2972107f, -1.0771179f, 0.84194946f, 0.03237915f, 0.12956238f, -0.01725769f, 0.017349243f, -0.00328064f, 0.001037598f, 3.0518e-05f, -0.000167847f, -0.002349854f, -0.000549316f, -0.029937744f, -0.03060913f, -0.1487732f, -0.32331848f, -1.0897827f, 0.816864f, 0.015228271f, 0.1252594f, -0.01953125f, 0.016235352f, -0.003372192f, 0.000961304f, 3.0518e-05f, -0.000198364f, -0.002456665f, -0.001098633f, -0.030532837f, -0.03555298f, -0.1463623f, -0.34986877f, -1.1012115f, 0.791214f, -0.001068115f, 0.12069702f, -0.021575928f, 0.01512146f, -0.003417969f, 0.00088501f, 3.0518e-05f, -0.000213623f, -0.002578735f, -0.001693726f, -0.03100586f, -0.040634155f, -0.14326477f, -0.37680054f, -1.1113739f, 0.7650299f, -0.01651001f, 0.11592102f, -0.023422241f, 0.014022827f, -0.003463745f, 0.000808716f, 3.0518e-05f, -0.000244141f, -0.002685547f, -0.002334595f, -0.03138733f, -0.045837402f, -0.13945007f, -0.40408325f, -1.120224f, 0.7383728f, -0.031082153f, 0.110946655f, -0.02508545f, 0.012939453f, -0.003479004f, 0.000747681f, 1.5259e-05f, -0.000259399f, -0.002792358f, -0.003005981f, -0.031661987f, -0.051132202f, -0.1348877f, -0.43165588f, -1.1277466f, 0.71131897f, -0.044784546f, 0.1058197f, -0.026535034f, 0.011886597f, -0.003479004f, 0.000686646f, 1.5259e-05f, -0.000289917f, -0.00289917f, -0.003723145f, -0.031814575f, -0.056533813f, -0.12957764f, -0.45947266f, -1.1339264f, 0.6839142f, -0.057617188f, 0.10054016f, -0.027801514f, 0.010848999f, -0.003463745f, 0.00062561f, 1.5259e-05f, -0.000320435f, -0.002990723f, -0.004486084f, -0.031845093f, -0.06199646f, -0.12347412f, -0.48747253f, -1.1387634f, 0.6562195f, -0.06959534f, 0.09516907f, -0.028884888f, 0.009841919f, -0.003433228f, 0.000579834f, 1.5259e-05f, -0.000366211f, -0.003082275f, -0.0052948f, -0.03173828f, -0.06752014f, -0.11657715f, -0.51560974f, -1.1422119f, 0.6282959f, -0.08068848f, 0.08970642f, -0.029785156f, 0.008865356f, -0.003387451f, 0.000534058f, 1.5259e-05f, -0.000396729f, -0.003173828f, -0.006118774f, -0.03147888f, -0.07305908f, -0.1088562f, -0.54382324f, -1.1442871f, 0.6002197f, -0.090927124f, 0.08418274f, -0.030517578f, 0.007919312f, -0.003326416f, 0.000473022f, 1.5259e-05f };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B57E0 XB1.2.1 ? PC1.2 0x006B51C0 PC1.1 0x0069B740 PC1.0 0x0069B6B0 XB1.0 ?.
int SynthesisFilter::clip(float afSample)
{
    if (afSample > 32767.0f)
        return 0x7FFF;
    if (afSample < -32768.0f)
        return -0x8000;
    return (SInt16)(SInt32)afSample;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006B5820 XB1.2.1 ? PC1.2 0x006B5200 PC1.1 0x0069C6C0 PC1.0 0x0069C640 XB1.0 ?.
SynthesisFilter::SynthesisFilter(float factor)
{
    scalefactor = factor;
    reset();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B47D0 XB1.2.1 ? PC1.2 0x006B41B0 PC1.1 0x0069B790 PC1.0 0x0069B700 XB1.0 ?.
void SynthesisFilter::reset()
{
    float* pFront = v2;
    float* pBack = v2 + 0x200;
    while (pFront > v1)
    {
        --pBack;
        *pBack = 0.0f;
        --pFront;
        *pFront = 0.0f;
    }
    float* pEntry = samples + 0x20;
    while (pEntry > samples)
    {
        --pEntry;
        *pEntry = 0.0f;
    }
    actual_v = v1;
    actual_write_pos = 15;
}

// Cosine tables of the MP3 decoder's 64-point DCT (SynthesisFilter::ComputeNewV): 1 / (2 cos((2k + 1) pi / 2N)).
// Each entry is its own global with its own dynamic initializer.

// INIT PC1.2.1 0x009FFD50 XB1.2.1 ? PC1.2 0x009FFA70 PC1.1 0x009D83F0 PC1.0 0x009C71C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C190 XB1.2.1 ? PC1.2 0x00B3C190 PC1.1 0x00B002F4 PC1.0 0x00AE6754 XB1.0 ?. Name src: OR PDB
float cos1_64 = 1.0f / (2.0f * cos(0.04908738657832146f));
// INIT PC1.2.1 0x009FFD70 XB1.2.1 ? PC1.2 0x009FFA90 PC1.1 0x009D8410 PC1.0 0x009C71E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C194 XB1.2.1 ? PC1.2 0x00B3C194 PC1.1 0x00B002F8 PC1.0 0x00AE6700 XB1.0 ?. Name src: OR PDB
float cos3_64 = 1.0f / (2.0f * cos(0.14726215600967407f));
// INIT PC1.2.1 0x009FFD90 XB1.2.1 ? PC1.2 0x009FFAB0 PC1.1 0x009D8430 PC1.0 0x009C7200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C198 XB1.2.1 ? PC1.2 0x00B3C198 PC1.1 0x00B002B4 PC1.0 0x00AE671C XB1.0 ?. Name src: OR PDB
float cos5_64 = 1.0f / (2.0f * cos(0.24543693661689758f));
// INIT PC1.2.1 0x009FFDB0 XB1.2.1 ? PC1.2 0x009FFAD0 PC1.1 0x009D8450 PC1.0 0x009C7220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C19C XB1.2.1 ? PC1.2 0x00B3C19C PC1.1 0x00B002A0 PC1.0 0x00AE6718 XB1.0 ?. Name src: OR PDB
float cos7_64 = 1.0f / (2.0f * cos(0.3436117172241211f));
// INIT PC1.2.1 0x009FFDD0 XB1.2.1 ? PC1.2 0x009FFAF0 PC1.1 0x009D8470 PC1.0 0x009C7240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1A0 XB1.2.1 ? PC1.2 0x00B3C1A0 PC1.1 0x00B002D0 PC1.0 0x00AE6720 XB1.0 ?. Name src: OR PDB
float cos9_64 = 1.0f / (2.0f * cos(0.4417864680290222f));
// INIT PC1.2.1 0x009FFDF0 XB1.2.1 ? PC1.2 0x009FFB10 PC1.1 0x009D8490 PC1.0 0x009C7260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1A4 XB1.2.1 ? PC1.2 0x00B3C1A4 PC1.1 0x00B00250 PC1.0 0x00AE66F4 XB1.0 ?. Name src: OR PDB
float cos11_64 = 1.0f / (2.0f * cos(0.5399612784385681f));
// INIT PC1.2.1 0x009FFE10 XB1.2.1 ? PC1.2 0x009FFB30 PC1.1 0x009D84B0 PC1.0 0x009C7280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1A8 XB1.2.1 ? PC1.2 0x00B3C1A8 PC1.1 0x00B0027C PC1.0 0x00AE6768 XB1.0 ?. Name src: OR PDB
float cos13_64 = 1.0f / (2.0f * cos(0.6381360292434692f));
// INIT PC1.2.1 0x009FFE30 XB1.2.1 ? PC1.2 0x009FFB50 PC1.1 0x009D84D0 PC1.0 0x009C72A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1AC XB1.2.1 ? PC1.2 0x00B3C1AC PC1.1 0x00B00300 PC1.0 0x00AE675C XB1.0 ?. Name src: OR PDB
float cos15_64 = 1.0f / (2.0f * cos(0.7363107800483704f));
// INIT PC1.2.1 0x009FFE50 XB1.2.1 ? PC1.2 0x009FFB70 PC1.1 0x009D84F0 PC1.0 0x009C72C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1B0 XB1.2.1 ? PC1.2 0x00B3C1B0 PC1.1 0x00B002A4 PC1.0 0x00AE66F8 XB1.0 ?. Name src: OR PDB
float cos17_64 = 1.0f / (2.0f * cos(0.8344855904579163f));
// INIT PC1.2.1 0x009FFE70 XB1.2.1 ? PC1.2 0x009FFB90 PC1.1 0x009D8510 PC1.0 0x009C72E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1B4 XB1.2.1 ? PC1.2 0x00B3C1B4 PC1.1 0x00B0024C PC1.0 0x00AE6738 XB1.0 ?. Name src: OR PDB
float cos19_64 = 1.0f / (2.0f * cos(0.9326603412628174f));
// INIT PC1.2.1 0x009FFE90 XB1.2.1 ? PC1.2 0x009FFBB0 PC1.1 0x009D8530 PC1.0 0x009C7300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1B8 XB1.2.1 ? PC1.2 0x00B3C1B8 PC1.1 0x00B002F0 PC1.0 0x00AE6750 XB1.0 ?. Name src: OR PDB
float cos21_64 = 1.0f / (2.0f * cos(1.0308351516723633f));
// INIT PC1.2.1 0x009FFEB0 XB1.2.1 ? PC1.2 0x009FFBD0 PC1.1 0x009D8550 PC1.0 0x009C7320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1BC XB1.2.1 ? PC1.2 0x00B3C1BC PC1.1 0x00B002C4 PC1.0 0x00AE672C XB1.0 ?. Name src: OR PDB
float cos23_64 = 1.0f / (2.0f * cos(1.1290098428726196f));
// INIT PC1.2.1 0x009FFED0 XB1.2.1 ? PC1.2 0x009FFBF0 PC1.1 0x009D8570 PC1.0 0x009C7340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1C0 XB1.2.1 ? PC1.2 0x00B3C1C0 PC1.1 0x00B002A8 PC1.0 0x00AE66FC XB1.0 ?. Name src: OR PDB
float cos25_64 = 1.0f / (2.0f * cos(1.2271846532821655f));
// INIT PC1.2.1 0x009FFEF0 XB1.2.1 ? PC1.2 0x009FFC10 PC1.1 0x009D8590 PC1.0 0x009C7360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1C4 XB1.2.1 ? PC1.2 0x00B3C1C4 PC1.1 0x00B00308 PC1.0 0x00AE6760 XB1.0 ?. Name src: OR PDB
float cos27_64 = 1.0f / (2.0f * cos(1.3253594636917114f));
// INIT PC1.2.1 0x009FFF10 XB1.2.1 ? PC1.2 0x009FFC30 PC1.1 0x009D85B0 PC1.0 0x009C7380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1C8 XB1.2.1 ? PC1.2 0x00B3C1C8 PC1.1 0x00B00294 PC1.0 0x00AE66F0 XB1.0 ?. Name src: OR PDB
float cos29_64 = 1.0f / (2.0f * cos(1.4235341548919678f));
// INIT PC1.2.1 0x009FFF30 XB1.2.1 ? PC1.2 0x009FFC50 PC1.1 0x009D85D0 PC1.0 0x009C73A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1CC XB1.2.1 ? PC1.2 0x00B3C1CC PC1.1 0x00B00284 PC1.0 0x00AE6728 XB1.0 ?. Name src: OR PDB
float cos31_64 = 1.0f / (2.0f * cos(1.5217089653015137f));
// INIT PC1.2.1 0x009FFF50 XB1.2.1 ? PC1.2 0x009FFC70 PC1.1 0x009D85F0 PC1.0 0x009C73C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1D0 XB1.2.1 ? PC1.2 0x00B3C1D0 PC1.1 0x00B002DC PC1.0 0x00AE6748 XB1.0 ?. Name src: OR PDB
float cos1_32 = 1.0f / (2.0f * cos(0.09817477315664291f));
// INIT PC1.2.1 0x009FFF70 XB1.2.1 ? PC1.2 0x009FFC90 PC1.1 0x009D8610 PC1.0 0x009C73E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1D4 XB1.2.1 ? PC1.2 0x00B3C1D4 PC1.1 0x00B002D4 PC1.0 0x00AE674C XB1.0 ?. Name src: OR PDB
float cos3_32 = 1.0f / (2.0f * cos(0.29452431201934814f));
// INIT PC1.2.1 0x009FFF90 XB1.2.1 ? PC1.2 0x009FFCB0 PC1.1 0x009D8630 PC1.0 0x009C7400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1D8 XB1.2.1 ? PC1.2 0x00B3C1D8 PC1.1 0x00B00260 PC1.0 0x00AE6724 XB1.0 ?. Name src: OR PDB
float cos5_32 = 1.0f / (2.0f * cos(0.49087387323379517f));
// INIT PC1.2.1 0x009FFFB0 XB1.2.1 ? PC1.2 0x009FFCD0 PC1.1 0x009D8650 PC1.0 0x009C7420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1DC XB1.2.1 ? PC1.2 0x00B3C1DC PC1.1 0x00B00310 PC1.0 0x00AE6764 XB1.0 ?. Name src: OR PDB
float cos7_32 = 1.0f / (2.0f * cos(0.6872234344482422f));
// INIT PC1.2.1 0x009FFFD0 XB1.2.1 ? PC1.2 0x009FFCF0 PC1.1 0x009D8670 PC1.0 0x009C7440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1E0 XB1.2.1 ? PC1.2 0x00B3C1E0 PC1.1 0x00B0029C PC1.0 0x00AE6740 XB1.0 ?. Name src: OR PDB
float cos9_32 = 1.0f / (2.0f * cos(0.8835729360580444f));
// INIT PC1.2.1 0x009FFFF0 XB1.2.1 ? PC1.2 0x009FFD10 PC1.1 0x009D8690 PC1.0 0x009C7460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1E4 XB1.2.1 ? PC1.2 0x00B3C1E4 PC1.1 0x00B00288 PC1.0 0x00AE6730 XB1.0 ?. Name src: OR PDB
float cos11_32 = 1.0f / (2.0f * cos(1.0799225568771362f));
// INIT PC1.2.1 0x00A00010 XB1.2.1 ? PC1.2 0x009FFD30 PC1.1 0x009D86B0 PC1.0 0x009C7480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1E8 XB1.2.1 ? PC1.2 0x00B3C1E8 PC1.1 0x00B00290 PC1.0 0x00AE6710 XB1.0 ?. Name src: OR PDB
float cos13_32 = 1.0f / (2.0f * cos(1.2762720584869385f));
// INIT PC1.2.1 0x00A00030 XB1.2.1 ? PC1.2 0x009FFD50 PC1.1 0x009D86D0 PC1.0 0x009C74A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1EC XB1.2.1 ? PC1.2 0x00B3C1EC PC1.1 0x00B002E0 PC1.0 0x00AE6758 XB1.0 ?. Name src: OR PDB
float cos15_32 = 1.0f / (2.0f * cos(1.4726215600967407f));
// INIT PC1.2.1 0x00A00050 XB1.2.1 ? PC1.2 0x009FFD70 PC1.1 0x009D86F0 PC1.0 0x009C74C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1F0 XB1.2.1 ? PC1.2 0x00B3C1F0 PC1.1 0x00B00248 PC1.0 0x00AE6714 XB1.0 ?. Name src: OR PDB
float cos1_16 = 1.0f / (2.0f * cos(0.19634954631328583f));
// INIT PC1.2.1 0x00A00070 XB1.2.1 ? PC1.2 0x009FFD90 PC1.1 0x009D8710 PC1.0 0x009C74E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1F4 XB1.2.1 ? PC1.2 0x00B3C1F4 PC1.1 0x00B00278 PC1.0 0x00AE6708 XB1.0 ?. Name src: OR PDB
float cos3_16 = 1.0f / (2.0f * cos(0.5890486240386963f));
// INIT PC1.2.1 0x00A00090 XB1.2.1 ? PC1.2 0x009FFDB0 PC1.1 0x009D8730 PC1.0 0x009C7500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1F8 XB1.2.1 ? PC1.2 0x00B3C1F8 PC1.1 0x00B002CC PC1.0 0x00AE6734 XB1.0 ?. Name src: OR PDB
float cos5_16 = 1.0f / (2.0f * cos(0.9817477464675903f));
// INIT PC1.2.1 0x00A000B0 XB1.2.1 ? PC1.2 0x009FFDD0 PC1.1 0x009D8750 PC1.0 0x009C7520 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C1FC XB1.2.1 ? PC1.2 0x00B3C1FC PC1.1 0x00B00264 PC1.0 0x00AE6704 XB1.0 ?. Name src: OR PDB
float cos7_16 = 1.0f / (2.0f * cos(1.3744468688964844f));
// INIT PC1.2.1 0x00A000D0 XB1.2.1 ? PC1.2 0x009FFDF0 PC1.1 0x009D8770 PC1.0 0x009C7540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C200 XB1.2.1 ? PC1.2 0x00B3C200 PC1.1 0x00B002C8 PC1.0 0x00AE670C XB1.0 ?. Name src: OR PDB
float cos1_8 = 1.0f / (2.0f * cos(0.39269909262657166f));
// INIT PC1.2.1 0x00A000F0 XB1.2.1 ? PC1.2 0x009FFE10 PC1.1 0x009D8790 PC1.0 0x009C7560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C204 XB1.2.1 ? PC1.2 0x00B3C204 PC1.1 0x00B002AC PC1.0 0x00AE6744 XB1.0 ?. Name src: OR PDB
float cos3_8 = 1.0f / (2.0f * cos(1.1780972480773926f));
// INIT PC1.2.1 0x00A00110 XB1.2.1 ? PC1.2 0x009FFE30 PC1.1 0x009D87B0 PC1.0 0x009C7580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C208 XB1.2.1 ? PC1.2 0x00B3C208 PC1.1 0x00B002D8 PC1.0 0x00AE673C XB1.0 ?. Name src: OR PDB
float cos1_4 = 1.0f / (2.0f * cos(0.7853981852531433f));


// The butterfly stages of the 32-point fast cosine transform shared by both halves of compute_new_v.
#define L3_DCT_STAGES()                                                                                     \
    pp[0] = p[0] + p[15];                                                                                   \
    pp[1] = p[1] + p[14];                                                                                   \
    pp[2] = p[2] + p[13];                                                                                   \
    pp[3] = p[3] + p[12];                                                                                   \
    pp[4] = p[4] + p[11];                                                                                   \
    pp[5] = p[5] + p[10];                                                                                   \
    pp[6] = p[6] + p[9];                                                                                    \
    pp[7] = p[7] + p[8];                                                                                    \
    pp[8] = (p[0] - p[15]) * cos1_32;                                                                 \
    pp[9] = (p[1] - p[14]) * cos3_32;                                                                 \
    pp[10] = (p[2] - p[13]) * cos5_32;                                                                \
    pp[11] = (p[3] - p[12]) * cos7_32;                                                                \
    pp[12] = (p[4] - p[11]) * cos9_32;                                                                \
    pp[13] = (p[5] - p[10]) * cos11_32;                                                                \
    pp[14] = (p[6] - p[9]) * cos13_32;                                                                 \
    pp[15] = (p[7] - p[8]) * cos15_32;                                                                 \
    p[0] = pp[0] + pp[7];                                                                                   \
    p[1] = pp[1] + pp[6];                                                                                   \
    p[2] = pp[2] + pp[5];                                                                                   \
    p[3] = pp[3] + pp[4];                                                                                   \
    p[4] = (pp[0] - pp[7]) * cos1_16;                                                                 \
    p[5] = (pp[1] - pp[6]) * cos3_16;                                                                 \
    p[6] = (pp[2] - pp[5]) * cos5_16;                                                                 \
    p[7] = (pp[3] - pp[4]) * cos7_16;                                                                 \
    p[8] = pp[8] + pp[15];                                                                                  \
    p[9] = pp[9] + pp[14];                                                                                  \
    p[10] = pp[10] + pp[13];                                                                                \
    p[11] = pp[11] + pp[12];                                                                                \
    p[12] = (pp[8] - pp[15]) * cos1_16;                                                               \
    p[13] = (pp[9] - pp[14]) * cos3_16;                                                               \
    p[14] = (pp[10] - pp[13]) * cos5_16;                                                              \
    p[15] = (pp[11] - pp[12]) * cos7_16;                                                              \
    pp[0] = p[0] + p[3];                                                                                    \
    pp[1] = p[1] + p[2];                                                                                    \
    pp[2] = (p[0] - p[3]) * cos1_8;                                                                   \
    pp[3] = (p[1] - p[2]) * cos3_8;                                                                   \
    pp[4] = p[4] + p[7];                                                                                    \
    pp[5] = p[5] + p[6];                                                                                    \
    pp[6] = (p[4] - p[7]) * cos1_8;                                                                   \
    pp[7] = (p[5] - p[6]) * cos3_8;                                                                   \
    pp[8] = p[8] + p[11];                                                                                   \
    pp[9] = p[9] + p[10];                                                                                   \
    pp[10] = (p[8] - p[11]) * cos1_8;                                                                 \
    pp[11] = (p[9] - p[10]) * cos3_8;                                                                 \
    pp[12] = p[12] + p[15];                                                                                 \
    pp[13] = p[13] + p[14];                                                                                 \
    pp[14] = (p[12] - p[15]) * cos1_8;                                                                \
    pp[15] = (p[13] - p[14]) * cos3_8;                                                                \
    p[0] = pp[0] + pp[1];                                                                                   \
    p[1] = (pp[0] - pp[1]) * cos1_4;                                                                  \
    p[2] = pp[2] + pp[3];                                                                                   \
    p[3] = (pp[2] - pp[3]) * cos1_4;                                                                  \
    p[4] = pp[4] + pp[5];                                                                                   \
    p[5] = (pp[4] - pp[5]) * cos1_4;                                                                  \
    p[6] = pp[6] + pp[7];                                                                                   \
    p[7] = (pp[6] - pp[7]) * cos1_4;                                                                  \
    p[8] = pp[8] + pp[9];                                                                                   \
    p[9] = (pp[8] - pp[9]) * cos1_4;                                                                  \
    p[10] = pp[10] + pp[11];                                                                                \
    p[11] = (pp[10] - pp[11]) * cos1_4;                                                               \
    p[12] = pp[12] + pp[13];                                                                                \
    p[13] = (pp[12] - pp[13]) * cos1_4;                                                               \
    p[14] = pp[14] + pp[15];                                                                                \
    p[15] = (pp[14] - pp[15]) * cos1_4;

// Computes the 32 new values of the V vector from the subband samples with a fast cosine transform and
// inserts them and their mirrored values into both halves of the ring at the write position (maplay
// compute_new_v).
// Name src: maplay.
// FUNCTION PC1.2.1 0x006B4820 XB1.2.1 ? PC1.2 0x006B4200 PC1.1 0x0069B7F0 PC1.0 0x0069B760 XB1.0 ?.
void SynthesisFilter::ComputeNewV()
{
    float new_v[32];
    float p[16];
    float pp[16];
    float tmp1;
    float tmp2;
    const float* x = samples;

    p[0] = samples[0] + samples[31];
    p[1] = samples[1] + samples[30];
    p[2] = samples[2] + samples[29];
    p[3] = samples[3] + samples[28];
    p[4] = samples[4] + samples[27];
    p[5] = samples[5] + samples[26];
    p[6] = samples[6] + samples[25];
    p[7] = samples[7] + samples[24];
    p[8] = samples[8] + samples[23];
    p[9] = samples[9] + samples[22];
    p[10] = samples[10] + samples[21];
    p[11] = samples[11] + samples[20];
    p[12] = samples[12] + samples[19];
    p[13] = samples[13] + samples[18];
    p[14] = samples[14] + samples[17];
    p[15] = samples[15] + samples[16];
    L3_DCT_STAGES()

    new_v[19] = -(new_v[4] = (new_v[12] = p[7]) + p[5]) - p[6];
    new_v[27] = -p[6] - p[7] - p[4];
    new_v[6] = (new_v[10] = (new_v[14] = p[15]) + p[11]) + p[13];
    new_v[17] = -(new_v[2] = p[15] + p[13] + p[9]) - p[14];
    new_v[21] = (tmp1 = -p[14] - p[15] - p[10] - p[11]) - p[13];
    new_v[29] = -p[14] - p[15] - p[12] - p[8];
    new_v[25] = tmp1 - p[12];
    new_v[31] = -p[0];
    new_v[0] = p[1];
    new_v[23] = -(new_v[8] = p[3]) - p[2];

    p[0] = (x[0] - x[31]) * cos1_64;
    p[1] = (x[1] - x[30]) * cos3_64;
    p[2] = (x[2] - x[29]) * cos5_64;
    p[3] = (x[3] - x[28]) * cos7_64;
    p[4] = (x[4] - x[27]) * cos9_64;
    p[5] = (x[5] - x[26]) * cos11_64;
    p[6] = (x[6] - x[25]) * cos13_64;
    p[7] = (x[7] - x[24]) * cos15_64;
    p[8] = (x[8] - x[23]) * cos17_64;
    p[9] = (x[9] - x[22]) * cos19_64;
    p[10] = (x[10] - x[21]) * cos21_64;
    p[11] = (x[11] - x[20]) * cos23_64;
    p[12] = (x[12] - x[19]) * cos25_64;
    p[13] = (x[13] - x[18]) * cos27_64;
    p[14] = (x[14] - x[17]) * cos29_64;
    p[15] = (x[15] - x[16]) * cos31_64;
    L3_DCT_STAGES()

    new_v[5] = (new_v[11] = (new_v[13] = (new_v[15] = p[15]) + p[7]) + p[11]) + p[5] + p[13];
    new_v[7] = (new_v[9] = p[15] + p[11] + p[3]) + p[13];
    new_v[16] = -(new_v[1] = (tmp1 = p[13] + p[15] + p[9]) + p[1]) - p[14];
    new_v[18] = -(new_v[3] = tmp1 + p[5] + p[7]) - p[6] - p[14];
    new_v[22] = (tmp1 = -p[10] - p[11] - p[14] - p[15]) - p[13] - p[2] - p[3];
    new_v[20] = tmp1 - p[13] - p[5] - p[6] - p[7];
    new_v[24] = tmp1 - p[12] - p[2] - p[3];
    new_v[26] = tmp1 - p[12] - (tmp2 = p[4] + p[6] + p[7]);
    new_v[30] = (tmp1 = -p[8] - p[12] - p[14] - p[15]) - p[0];
    new_v[28] = tmp1 - tmp2;

    // V[0-15] == new_v[0-15], V[16] == 0 and V[17-31] == -new_v[15-1] go into the actual half
    float* pDest = actual_v + actual_write_pos;
    pDest[0] = new_v[0];
    pDest[16] = new_v[1];
    pDest[32] = new_v[2];
    pDest[48] = new_v[3];
    pDest[64] = new_v[4];
    pDest[80] = new_v[5];
    pDest[96] = new_v[6];
    pDest[112] = new_v[7];
    pDest[128] = new_v[8];
    pDest[144] = new_v[9];
    pDest[160] = new_v[10];
    pDest[176] = new_v[11];
    pDest[192] = new_v[12];
    pDest[208] = new_v[13];
    pDest[224] = new_v[14];
    pDest[240] = new_v[15];
    pDest[256] = 0.0f;
    pDest[272] = -new_v[15];
    pDest[288] = -new_v[14];
    pDest[304] = -new_v[13];
    pDest[320] = -new_v[12];
    pDest[336] = -new_v[11];
    pDest[352] = -new_v[10];
    pDest[368] = -new_v[9];
    pDest[384] = -new_v[8];
    pDest[400] = -new_v[7];
    pDest[416] = -new_v[6];
    pDest[432] = -new_v[5];
    pDest[448] = -new_v[4];
    pDest[464] = -new_v[3];
    pDest[480] = -new_v[2];
    pDest[496] = -new_v[1];

    // V[32] == -new_v[0], V[33-48] == new_v[16-31] and V[49-63] == new_v[30-16] go into the other half
    pDest = ((actual_v == v1) ? v2 : v1) + actual_write_pos;
    pDest[0] = -new_v[0];
    pDest[16] = new_v[16];
    pDest[32] = new_v[17];
    pDest[48] = new_v[18];
    pDest[64] = new_v[19];
    pDest[80] = new_v[20];
    pDest[96] = new_v[21];
    pDest[112] = new_v[22];
    pDest[128] = new_v[23];
    pDest[144] = new_v[24];
    pDest[160] = new_v[25];
    pDest[176] = new_v[26];
    pDest[192] = new_v[27];
    pDest[208] = new_v[28];
    pDest[224] = new_v[29];
    pDest[240] = new_v[30];
    pDest[256] = new_v[31];
    pDest[272] = new_v[30];
    pDest[288] = new_v[29];
    pDest[304] = new_v[28];
    pDest[320] = new_v[27];
    pDest[336] = new_v[26];
    pDest[352] = new_v[25];
    pDest[368] = new_v[24];
    pDest[384] = new_v[23];
    pDest[400] = new_v[22];
    pDest[416] = new_v[21];
    pDest[432] = new_v[20];
    pDest[448] = new_v[19];
    pDest[464] = new_v[18];
    pDest[480] = new_v[17];
    pDest[496] = new_v[16];
}

#define L3_PCM_TERM(K, T) pWindow[T] * pV[((K) + 16 - (T)) & 15]
#define L3_PCM_CASE(K)                                                                                      \
    case K:                                                                                                 \
        for (SInt32 i = 0; i < 32; i++)                                                                         \
        {                                                                                                   \
            float fSample = (L3_PCM_TERM(K, 0) + L3_PCM_TERM(K, 1) + L3_PCM_TERM(K, 2) + L3_PCM_TERM(K, 3)  \
                + L3_PCM_TERM(K, 4) + L3_PCM_TERM(K, 5) + L3_PCM_TERM(K, 6) + L3_PCM_TERM(K, 7)              \
                + L3_PCM_TERM(K, 8) + L3_PCM_TERM(K, 9) + L3_PCM_TERM(K, 10) + L3_PCM_TERM(K, 11)            \
                + L3_PCM_TERM(K, 12) + L3_PCM_TERM(K, 13) + L3_PCM_TERM(K, 14) + L3_PCM_TERM(K, 15))         \
                * scalefactor;                                                                                   \
            apBuffer->append((SInt16)clip(fSample));                                                                  \
            pWindow += 16;                                                                                  \
            pV += 16;                                                                                       \
        }                                                                                                   \
        break;

// Windows the 16 rows of the ring that end at the write position into 32 PCM samples.
// Name src: maplay.
// FUNCTION PC1.2.1 0x006B5840 XB1.2.1 ? PC1.2 0x006B5220 PC1.1 0x0069C6E0 PC1.0 0x0069C660 XB1.0 ?.
void SynthesisFilter::ComputePcmSamples(Obuffer* apBuffer)
{
    const float* pWindow = d;
    float* pV = actual_v;
    switch (actual_write_pos)
    {
    L3_PCM_CASE(0)
    L3_PCM_CASE(1)
    L3_PCM_CASE(2)
    L3_PCM_CASE(3)
    L3_PCM_CASE(4)
    L3_PCM_CASE(5)
    L3_PCM_CASE(6)
    L3_PCM_CASE(7)
    L3_PCM_CASE(8)
    L3_PCM_CASE(9)
    L3_PCM_CASE(10)
    L3_PCM_CASE(11)
    L3_PCM_CASE(12)
    L3_PCM_CASE(13)
    L3_PCM_CASE(14)
    L3_PCM_CASE(15)
    }
}

// Name src: maplay.
// FUNCTION PC1.2.1 0x006B66A0 XB1.2.1 ? PC1.2 0x006B6080 PC1.1 0x0069D4A0 PC1.0 0x0069D420 XB1.0 ?.
void SynthesisFilter::CalculatePcmSamples(Obuffer* apBuffer)
{
    ComputeNewV();
    ComputePcmSamples(apBuffer);
    actual_write_pos = (actual_write_pos + 1) & 0xF;
    actual_v = (actual_v == v1) ? v2 : v1;
    for (float* p = samples + 0x20; p > samples;)
        *--p = 0.0f;
}
