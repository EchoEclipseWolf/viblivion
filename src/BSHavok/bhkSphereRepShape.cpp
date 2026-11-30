// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSphereRepShape.cpp).
#include "BSHavok/bhkSphereRepShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"



// FUNCTION PC1.2.1 0x00531E30 XB1.2.1 0x82285DF8 PC1.2 0x00531A80 PC1.1 0x005267D0 PC1.0 0x00526D00 XB1.0 ?.

// INIT PC1.2.1 0x00A12420 XB1.2.1 ? PC1.2 0x00A005A0 PC1.1 0x009DDAE0 PC1.0 0x009CC490 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7F48 XB1.2.1 0x82AEC3F4 PC1.2 0x00B9C948 PC1.1 0x00B63438 PC1.0 0x00B497B8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkSphereRepShape, bhkShape);

// GLOBAL PC1.2.1 0x00BA7F44 XB1.2.1 ? PC1.2 0x00B9C944 PC1.1 0x00B63434 PC1.0 0x00B497B4 XB1.0 ?. Name src: OR PDB
UInt32 bhkSphereRepShape::iCount;

// FUNCTION PC1.2.1 0x008AE930 XB1.2.1 0x827B73A8 PC1.2 0x00706CF0 PC1.1 0x00756370 PC1.0 0x00756310 XB1.0 ?.
bhkSphereRepShape::~bhkSphereRepShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008AE9A0 XB1.2.1 0x827B73F8 PC1.2 F0x006FAEA0 PC1.1 0x007563D0 PC1.0 0x00756370 XB1.0 ?.
void bhkSphereRepShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}
