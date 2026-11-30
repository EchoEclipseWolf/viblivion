// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/FanCtlFile.cpp).
// (after binaryFile.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include <math.h>
#include "SDK/FaceGen/binaryFile.hpp"
#include <stdlib.h>
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "SDK/FaceGen/FanControls.hpp"
#include <time.h>

// Header of the FRCTL001 control file.
// Type location src: FNV PDB.
// CLASS fanCtlFileHeaderS. Name src: OR PDB
struct fanCtlFileHeaderS
{
    UInt32 basisKeyGeo;             // 00. Name src: OR PDB
    UInt32 basisKeyTex;             // 04. Name src: OR PDB
    UInt32 basisSize[2][2];         // 08. Name src: OR PDB

    // Byte order fix-up of the basis sizes; the element store is an identity on little-endian targets.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void fix()
    {
        for (UInt32 i = 0; i < 2; i++)
            for (UInt32 j = 0; j < 2; j++)
                basisSize[i][j] = basisSize[i][j];
    }
};

// Loads the FaceGen control file: header sizes, the entry tables and the fan controls.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006ED850 XB1.2.1 0x82595F60 PC1.2 0x0094B870 PC1.1 0x00956380 PC1.0 0x00956140 XB1.0 ?.
bool fanReadCtlFile(const std::string& fname, UInt32& basisKeyGeo, UInt32& basisKeyTex, UInt32 basisSize[][2],
    FanLinCtlGrpS& linCtl, FanGenCtlsGrpC& genCtl)
{
    BSFaceGenBinaryFile bfile(std::string("FRCTL001"));
    if (!bfile.openForRead(fname, true))
        return false;
    fanCtlFileHeaderS hdr;
    if (!bfile.readHeader(&hdr, 1, sizeof(hdr)))
        return false;
    hdr.fix();
    basisKeyGeo = hdr.basisKeyGeo;
    basisKeyTex = hdr.basisKeyTex;
    for (UInt32 i = 0; i < 2; i++)
    {
        for (UInt32 j = 0; j < 2; j++)
            basisSize[i][j] = hdr.basisSize[i][j];
    }
    if (!linCtl.readFromFile(bfile, basisSize))
        return false;
    if (!genCtl.readFromFile(bfile, basisSize))
        return false;
    return true;
}

