// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiLODData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

// INIT PC1.2.1 0x00A0A4A0 XB1.2.1 ? PC1.2 0x00A06630 PC1.1 0x009E4A10 PC1.0 0x009D33E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4012C XB1.2.1 0x82A859B0 PC1.2 0x00BA50A0 PC1.1 0x00B65980 PC1.0 0x00B4BD00 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiLODData, NiObject);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EBA80 XB1.2.1 ? PC1.2 0x00907DF0 PC1.1 F0x00771CD0 PC1.0 F0x00771F60 XB1.0 ?.
void NiLODData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiLODData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00738760 XB1.2.1 0x82619778 PC1.2 0x00907DB0 PC1.1 0x007A1EC0 PC1.0 0x007A2070 XB1.0 ?.
NiLODData::NiLODData()
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00738790 XB1.2.1 0x82632728 PC1.2 0x00907DE0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiLODData::~NiLODData()
{
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007387A0 XB1.2.1 0x82632750 PC1.2 0x00907E00 PC1.1 0x00772580 PC1.0 0x00772800 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiLODData::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiLODData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
bool NiLODData::IsEqual(NiObject* pkObject)
{
    return true;
}
