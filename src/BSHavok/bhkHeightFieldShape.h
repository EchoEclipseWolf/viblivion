// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkHeightFieldShape.h).
#ifndef BSHAVOK_BHKHEIGHTFIELDSHAPE_H
#define BSHAVOK_BHKHEIGHTFIELDSHAPE_H

#include "BSHavok/bhkShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Types.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkHeightFieldShape. Name src: EXE
class bhkHeightFieldShape : public bhkShape
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C4180 XB1.2.1 ? PC1.2 F0x00531990 PC1.1 0x007952F0 PC1.0 0x007954E0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00914F30 XB1.2.1 0x82839278 PC1.2 F0x006FAEA0 PC1.1 0x00806D50 PC1.0 0x00806C20 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827D72D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bhkHeightFieldShape() { ++iCount; }
    // FUNCTION PC1.2.1 0x00914EC0 XB1.2.1 0x82839228 PC1.2 0x0076D1E0 PC1.1 0x00806CF0 PC1.0 0x00806BC0 XB1.0 ?.
    virtual ~bhkHeightFieldShape();

    // GLOBAL PC1.2.1 0x00BA8400 XB1.2.1 ? PC1.2 0x00B9CE00 PC1.1 0x00B67480 PC1.0 0x00B4D800 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif
