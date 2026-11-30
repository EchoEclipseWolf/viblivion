// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiSequenceStreamHelper.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequenceStreamHelper.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

// INIT PC1.2.1 0x00A047A0 XB1.2.1 ? PC1.2 0x00A11820 PC1.1 0x009E0420 PC1.0 0x009CEDF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DAA8 XB1.2.1 ? PC1.2 0x00BA8890 PC1.1 0x00B64634 PC1.0 0x00B4A9BC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSequenceStreamHelper, NiObjectNET);

// FUNCTION PC1.2.1 0x00741370 XB1.2.1 0x8263C850 PC1.2 0x007D6FA0 PC1.1 0x00405360 PC1.0 0x007E4210 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7D90 XB1.2.1 ? PC1.2 0x00974410 PC1.1 0x00777DE0 PC1.0 0x00778070 XB1.0 ?.
NiObject* NiSequenceStreamHelper::CreateObject()
{
    return new NiSequenceStreamHelper;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00700FC0 XB1.2.1 ? PC1.2 F0x00974470 PC1.1 F0x00777E40 PC1.0 F0x007780D0 XB1.0 ?.
void NiSequenceStreamHelper::LoadBinary(NiStream& stream)
{
    NiObjectNET::LoadBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D7DF0 XB1.2.1 ? PC1.2 F0x008CC360 PC1.1 F0x00777E50 PC1.0 F0x007780E0 XB1.0 ?.
void NiSequenceStreamHelper::LinkObject(NiStream& stream)
{
    NiObjectNET::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00700A70 XB1.2.1 ? PC1.2 F0x00974480 PC1.1 F0x00777E60 PC1.0 F0x007780F0 XB1.0 ?.
bool NiSequenceStreamHelper::RegisterStreamables(NiStream& stream)
{
    return NiObjectNET::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00700A80 XB1.2.1 ? PC1.2 F0x008CC370 PC1.1 F0x00777E70 PC1.0 F0x00778100 XB1.0 ?.
void NiSequenceStreamHelper::SaveBinary(NiStream& stream)
{
    NiObjectNET::SaveBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D7E00 XB1.2.1 ? PC1.2 F0x008CC380 PC1.1 F0x00777E80 PC1.0 F0x00778110 XB1.0 ?.
bool NiSequenceStreamHelper::IsEqual(NiObject* pObject)
{
    return NiObjectNET::IsEqual(pObject);
}
