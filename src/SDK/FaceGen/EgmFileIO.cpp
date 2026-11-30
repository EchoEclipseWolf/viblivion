// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/EgmFileIO.cpp).
#include "SDK/FaceGen/binaryFile.hpp"
#include "SDK/FaceGen/fffModes.hpp"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include <string>
#include <vector>

bool fffReadEgmFile(const std::string& fname, UInt32& basisKey, std::vector<FffModeGS, FaceGenAlloc<FffModeGS> >& symm, std::vector<FffModeGS, FaceGenAlloc<FffModeGS> >& asym);

// Reads the morphs of both EGM groups: a scale, then one SInt16 delta per vertex.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006F0A00 XB1.2.1 0x82598518 PC1.2 0x0094E6B0 PC1.1 0x009583C0 PC1.0 0x00958180 XB1.0 ?.
bool fffReadEgmFile(const std::string& fname, UInt32& basisKey, std::vector<FffModeGS, FaceGenAlloc<FffModeGS> >& symm, std::vector<FffModeGS, FaceGenAlloc<FffModeGS> >& asym)
{
    BSFaceGenBinaryFile bfile(std::string("FREGM002"));
    if (!bfile.openForRead(std::string(fname, 0, std::string::npos)))
        return false;
    FffEgmFileHeaderS hdr;
    if (!bfile.readHeader(&hdr, 1, sizeof(hdr)))
        return false;
#ifdef XENON  // EGM files are little-endian
    NiEndian::Swap32((char*)&hdr.numPoints, 1);
    NiEndian::Swap32((char*)&hdr.numSym, 1);
    NiEndian::Swap32((char*)&hdr.numAsym, 1);
    NiEndian::Swap32((char*)&hdr.basisKey, 1);
#endif
    basisKey = hdr.basisKey;
    symm.clear();
    asym.clear();
    symm.resize(hdr.numSym);
    asym.resize(hdr.numAsym);

    UInt32 mode;
    float scale;
    SInt16 stmp[3];
    for (mode = 0; mode < hdr.numSym; mode++)
    {
        symm[mode].vertPos.resize(hdr.numPoints);
        if (!bfile.read(&scale, 4, 1))
            return false;
        symm[mode].scale = scale;
        for (UInt32 pt = 0; pt < hdr.numPoints; pt++)
        {
            if (!bfile.read(stmp, 2, 3))
                return false;
            symm[mode].vertPos[pt].x1 = stmp[0];
            symm[mode].vertPos[pt].x2 = stmp[1];
            symm[mode].vertPos[pt].x3 = stmp[2];
        }
    }
    for (mode = 0; mode < hdr.numAsym; mode++)
    {
        asym[mode].vertPos.resize(hdr.numPoints);
        if (!bfile.read(&scale, 4, 1))
            return false;
        asym[mode].scale = scale;
        for (UInt32 pt = 0; pt < hdr.numPoints; pt++)
        {
            if (!bfile.read(stmp, 2, 3))
                return false;
            asym[mode].vertPos[pt].x1 = stmp[0];
            asym[mode].vertPos[pt].x2 = stmp[1];
            asym[mode].vertPos[pt].x3 = stmp[2];
        }
    }
    return true;
}
