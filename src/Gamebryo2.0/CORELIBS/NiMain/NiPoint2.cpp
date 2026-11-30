// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPoint2.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"

// GLOBAL PC1.2.1 0x00B3FC80 XB1.2.1 ? PC1.2 0x00BA4B80 PC1.1 0x00B62F9C PC1.0 0x00B4931C XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPoint2 NiPoint2::ZERO( 0.0f, 0.0f );
// GLOBAL PC1.2.1 0x00B270FC XB1.2.1 ? PC1.2 0x00B2DD1C PC1.1 0x00AE6450 PC1.0 0x00AD0E40 XB1.0 ?. Name src: OR PDB
const NiPoint2 NiPoint2::UNIT_X( 1.0f, 0.0f );
// GLOBAL PC1.2.1 0x00B27104 XB1.2.1 ? PC1.2 0x00B2DD24 PC1.1 0x00AE6458 PC1.0 0x00AD0E48 XB1.0 ?. Name src: OR PDB
const NiPoint2 NiPoint2::UNIT_Y( 0.0f, 1.0f );

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00714BA0 XB1.2.1 0x82602620 PC1.2 0x008E0230 PC1.1 0x0073D4F0 PC1.0 0x0073D6A0 XB1.0 ?.
void NiPoint2::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, x);
    NiStreamLoadBinary(stream, y);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00714BF0 XB1.2.1 0x82602688 PC1.2 0x008E0280 PC1.1 0x0073D540 PC1.0 0x0073D6F0 XB1.0 ?.
void NiPoint2::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary(stream, x);
    NiStreamSaveBinary(stream, y);
}

