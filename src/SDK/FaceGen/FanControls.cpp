// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/FanControls.cpp).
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
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <mbstring.h>
#include <new>
#include "BSHavok/bhkRefObject.h"
#include <stdexcept>
#include <string>
#include <string.h>
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// FanGenCtlsGrpC::readFromFile (FanControls.cpp): reads the fan control tables from the control file and
// derives the orthonormal control axes and the per age and part inverse Gram matrices.

void __cdecl fr2Assert(const char* file, int line);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006EE270 XB1.2.1 0x82596838 PC1.2 0x0094C150 PC1.1 0x00956BE0 PC1.0 0x009569A0 XB1.0 ?.
bool FanGenCtlsGrpC::readFromFile(FutBinaryFileC& file, UInt32 dims[2][2])
{
    for (UInt32 uiAge = 0; uiAge < 5; uiAge++)
    {
        for (UInt32 uiSex = 0; uiSex < 2; uiSex++)
        {
            for (UInt32 uiPart = 0; uiPart < 2; uiPart++)
            {
                FanPrtOffLinCtlS& rElement = attr[uiAge][uiSex][uiPart];
                rElement.ctl.resize(1, dims[uiPart][0]);
                if (!file.read(rElement.ctl.GetValues(), 4, dims[uiPart][0]))
                    return false;
                if (!file.read(&rElement.off, 4, 1))
                    return false;
                rElement.scale = 1.0f / rElement.ctl.lengthSqr();
            }
        }
    }

    // Maps between two different ages.
    for (UInt32 uiFrom = 0; uiFrom < 5; uiFrom++)
    {
        for (UInt32 uiTo = 0; uiTo < 5; uiTo++)
        {
            if (uiTo == uiFrom)
                continue;
            FanOffLinCtlS& rMap = race[uiFrom][uiTo];
            float fSum = 0.0f;
            for (UInt32 uiPart = 0; uiPart < 2; uiPart++)
            {
                rMap.ctl[uiPart].resize(1, dims[uiPart][0]);
                if (!file.read(rMap.ctl[uiPart].GetValues(), 4, dims[uiPart][0]))
                    return false;
                fSum += rMap.ctl[uiPart].lengthSqr();
            }
            if (!file.read(&rMap.off, 4, 1))
                return false;
            rMap.scale = 1.0f / fSum;
        }
    }

    // Per age bases.
    UInt32 uiTotal = dims[0][0] + dims[1][0];
    for (UInt32 uiAge = 0; uiAge < 5; uiAge++)
    {
        FanRaceDistS& rBasis = distrib[uiAge];
        for (UInt32 uiPart = 0; uiPart < 2; uiPart++)
        {
            UInt32 uiSize = dims[uiPart][0];
            rBasis.mean[uiPart].resize(uiSize, 1);
            if (!file.read(rBasis.mean[uiPart].GetValues(), 4, uiSize))
                return false;
        }
        rBasis.eigBasis.resize(uiTotal, uiTotal);
        if (!file.read(rBasis.eigBasis.GetValues(), 4, uiTotal * uiTotal))
            return false;
        for (UInt32 uiPart = 0; uiPart < 2; uiPart++)
        {
            UInt32 uiSize = dims[uiPart][0];
            rBasis.invEigBasis[uiPart].resize(uiSize, uiSize);
            if (!file.read(rBasis.invEigBasis[uiPart].GetValues(), 4, uiSize * uiSize))
                return false;
        }
    }

    // Orthonormal axes of each age and part, from the two sexes' elements (Gram-Schmidt).
    for (UInt32 uiAge = 0; uiAge < 5; uiAge++)
    {
        for (UInt32 uiPart = 0; uiPart < 2; uiPart++)
        {
            FR2MatrixVTC<float>& rFirst = attr[uiAge][0][uiPart].ctl;
            FR2MatrixVTC<float>& rSecond = attr[uiAge][1][uiPart].ctl;
            FR2MatrixVTC<float>& rAxisX = basis[uiAge][uiPart][0];
            FR2MatrixVTC<float>& rAxisY = basis[uiAge][uiPart][1];

            float ctlLen = (float)sqrt(rFirst.lengthSqr());
            if (!(ctlLen > 0.001))
                fr2Assert(".\\FanControls.cpp", 0x85);
            rAxisX = rFirst.operator/(ctlLen);
            rAxisY = rSecond - rAxisX.operator*((rSecond * rAxisX.transpose()).GetValues()[0]);
            ctlLen = (float)sqrt(rAxisY.lengthSqr());
            if (!(ctlLen > 0.001))
                fr2Assert(".\\FanControls.cpp", 0x8D);
            rAxisY /= ctlLen;
        }
    }

    // Inverse Gram matrix of the two sexes' elements, per age and part.
    for (UInt32 uiAge = 0; uiAge < 5; uiAge++)
    {
        for (UInt32 uiPart = 0; uiPart < 2; uiPart++)
        {
            FR2MatrixCTC<float, 2, 2>& pMatrix = invAttCov[uiAge][uiPart];
            pMatrix.setZero();
            for (UInt32 uiRow = 0; uiRow < 2; uiRow++)
            {
                for (UInt32 uiCol = 0; uiCol < 2; uiCol++)
                {
                    pMatrix[uiRow * 2 + uiCol] +=
                        (attr[uiAge][uiRow][uiPart].ctl * attr[uiAge][uiCol][uiPart].ctl.transpose()).GetValues()[0];
                }
            }
            pMatrix = futMatInverse(pMatrix);
        }
    }

    initialized = true;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006EE130 XB1.2.1 ? PC1.2 0x0094C010 PC1.1 0x00956A60 PC1.0 0x00956820 XB1.0 ?.
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::operator/(float afDivisor) const
{
    return operator*(1.0f / afDivisor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006EDD30 XB1.2.1 0x825962F0 PC1.2 0x0094BC10 PC1.1 0x009566F0 PC1.0 0x009564B0 XB1.0 ?.
float FanGenCtlsGrpC::getAttribute(FanRaceE race, FanAttribE att, FanTypeE type, const FaceGenData coord) const
{
    if ((SInt32)race >= 5)
        fr2Assert(".\\FanControls.cpp", 0xBB);
    if ((SInt32)att >= 2)
        fr2Assert(".\\FanControls.cpp", 0xBC);
    if ((SInt32)type >= 2)
        fr2Assert(".\\FanControls.cpp", 0xBD);
    if (!initialized)
        return 0.0f;
    const FR2MatrixVTC<float>* pCoords = &attr[race][att][type].ctl;
    const FR2MatrixVTC<float>* pOther = &coord[type][0];
    float retval = (*pCoords * *pOther).GetValues()[0];
    return attr[race][att][type].off + retval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006EDE10 XB1.2.1 0x825963F8 PC1.2 0x0094BCF0 PC1.1 0x009567C0 PC1.0 0x00956580 XB1.0 ?.
void FanGenCtlsGrpC::setAttributes(FanRaceE race, FanTypeE type, const float* val, FaceGenData coord) const
{
    if ((SInt32)race >= 5)
        fr2Assert(".\\FanControls.cpp", 0xD9);
    if (!initialized)
        return;
    float attBoundLo[2] = { 15.0f, -4.0f };
    float attBoundHi[2] = { 65.0f, 4.0f };
    FR2Vect2TC<float> valDiff(0.0f);
    for (UInt32 aa = 0; aa < 2; aa++)
    {
        float fValue = val[aa];
        if (fValue < attBoundLo[aa])
            fValue = attBoundLo[aa];
        if (fValue > attBoundHi[aa])
            fValue = attBoundHi[aa];
        valDiff[aa] = fValue - getAttribute(race, (FanAttribE)aa, type, coord);
    }
    FR2Vect2TC<float> delta = invAttCov[race][type] * valDiff;
    for (UInt32 aa = 0; aa < 2; aa++)
        coord[type][0] += attr[race][aa][type].ctl.transpose().operator*(delta[aa]);
}

#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: EXE.
// FUNCTION PC1.2.1 0x006EE160 XB1.2.1 0x82596748 PC1.2 0x0094C040 PC1.1 - PC1.0 - XB1.0 ?.
template FanLinCtlS* stdext::unchecked_copy<FanLinCtlS*, FanLinCtlS*>(FanLinCtlS*, FanLinCtlS*, FanLinCtlS*);
#endif

#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: EXE.
// FUNCTION PC1.2.1 0x006EDB80 XB1.2.1 0x825961D0 PC1.2 0x0094BA60 PC1.1 - PC1.0 - XB1.0 ?.
template FanLinCtlS* std::_Copy_opt<FanLinCtlS*, FanLinCtlS*, std::forward_iterator_tag>(FanLinCtlS*, FanLinCtlS*, FanLinCtlS*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
#endif

// FUNCTION PC1.2.1 0x006EDC20 XB1.2.1 0x825967B0 PC1.2 0x0094BB00 PC1.1 0x00956620 PC1.0 0x009563E0 XB1.0 ?.

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006EDB50 XB1.2.1 ? PC1.2 0x0094BA30 PC1.1 0x009564F0 PC1.0 0x009562B0 XB1.0 ?.

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006EDCD0 XB1.2.1 ? PC1.2 0x0094BBB0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006EE010 XB1.2.1 0x825965E8 PC1.2 0x0094BEF0 PC1.1 0x009569A0 PC1.0 0x00956760 XB1.0 ?.
void FanGenCtlsGrpC::geneticRandom(float randomness, const FaceGenData currCoord, FaceGenData outCoord) const
{
    for (UInt32 i = 0; i < 2; i++)
    {
        for (UInt32 j = 0; j < 2; j++)
        {
            outCoord[i][j].resize(currCoord[i][j].numRows(), currCoord[i][j].numCols());
            for (UInt32 rr = 0; rr < currCoord[i][j].numRows(); rr++)
            {
                for (UInt32 cc = 0; cc < currCoord[i][j].numCols(); cc++)
                {
                    double delta = FutStdNormDensityC::rand() * randomness * 1.5;
                    outCoord[i][j][rr][cc] = currCoord[i][j][rr][cc] + delta;
                }
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006EF020 XB1.2.1 0x82597660 PC1.2 0x0094CF00 PC1.1 0x00957930 PC1.0 0x009576F0 XB1.0 ?.
bool FanLinCtlGrpS::readFromFile(FutBinaryFileC& file, UInt32 dims[2][2]) throw()
{
    // FanLinCtlGrpS::readFromFile: dims[tt][ss], grp[tt][ss].
    unsigned int numCtls;
    unsigned int labSize;
    for (unsigned int tt = 0; tt < 2; tt++)
    {
        for (unsigned int ss = 0; ss < 2; ss++)
        {
            if (!file.read(&numCtls, 4, 1))
                return false;
            grp[tt][ss].resize(numCtls);
            for (unsigned int ii = 0; ii < numCtls; ii++)
            {
                grp[tt][ss][ii].ctl.resize(1, dims[tt][ss]);
                if (!file.read(&grp[tt][ss][ii].ctl[0][0], 4, dims[tt][ss]))
                    return false;
                if (!file.read(&labSize, 4, 1))
                    return false;
                grp[tt][ss][ii].label.resize(labSize);
                if (!file.read(&grp[tt][ss][ii].label[0], 1, labSize))
                    return false;
            }
        }
    }
    return true;
}
