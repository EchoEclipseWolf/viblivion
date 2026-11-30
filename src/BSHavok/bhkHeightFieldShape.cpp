// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkHeightFieldShape.cpp).
#include "BSHavok/bhkHeightFieldShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// FUNCTION PC1.2.1 0x008C4190 XB1.2.1 0x827D7358 PC1.2 0x0071C450 PC1.1 0x00795300 PC1.0 0x007954F0 XB1.0 ?.

// INIT PC1.2.1 0x00A13A40 XB1.2.1 ? PC1.2 0x00A01BC0 PC1.1 0x009EB1D0 PC1.0 0x009D9B80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8404 XB1.2.1 0x82AEC8AC PC1.2 0x00B9CE04 PC1.1 0x00B67484 PC1.0 0x00B4D804 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkHeightFieldShape, bhkShape);

// GLOBAL PC1.2.1 0x00BA8400 XB1.2.1 ? PC1.2 0x00B9CE00 PC1.1 0x00B67480 PC1.0 0x00B4D800 XB1.0 ?. Name src: OR PDB
UInt32 bhkHeightFieldShape::iCount;

// FUNCTION PC1.2.1 0x00914EC0 XB1.2.1 0x82839228 PC1.2 0x0076D1E0 PC1.1 0x00806CF0 PC1.0 0x00806BC0 XB1.0 ?.
bhkHeightFieldShape::~bhkHeightFieldShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00914F30 XB1.2.1 0x82839278 PC1.2 F0x006FAEA0 PC1.1 0x00806D50 PC1.0 0x00806C20 XB1.0 ?.
void bhkHeightFieldShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}
