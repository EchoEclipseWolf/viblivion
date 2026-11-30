// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/algs.cpp).
// and the Gaussian constant (0xB3F060) together, just before lastError.cpp's globals (0xB3F068).
#include <fstream>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include <math.h>
#include <stdlib.h>
#include <string>
#include "SDK/FaceGen/FanControls.hpp"
#include <time.h>
#include <vector>

void __cdecl ReportFileError(int error, std::string fileName);

// One line of a CSV file.
// Type location src: inferred.
// CLASS FutCsvLineS. Name src: FNV PDB
struct FutCsvLineS
{
    std::vector<std::string> fieldList; // 00. Name src: OR PDB
};

// Writes the lines as quoted, comma-separated fields.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool futSaveCsvFile(const std::string& filename, const std::vector<FutCsvLineS>& csvData)
{
    if (csvData.size() == 0)
    {
        ReportFileError(11, std::string("CSV input is empty."));
        return false;
    }
    std::ofstream file(filename.c_str());
    if (!file)
    {
        ReportFileError(5, filename);
        return false;
    }
    for (unsigned long ln = 0; ln < csvData.size(); ln++)
    {
        unsigned long numFields = csvData[ln].fieldList.size();
        for (unsigned long fd = 0; fd < numFields; fd++)
        {
            file << "\"" << csvData[ln].fieldList[fd] << "\"";
            if (fd == numFields - 1)
                file << std::endl << std::flush;
            else
                file << ",";
        }
    }
    if (file.fail())
    {
        ReportFileError(6, filename);
        file.close();
        return false;
    }
    file.close();
    return true;
}

// std::codecvt<char,char,int> facet, emitted here before 1.2.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0095E7C0 PC1.0 0x0095E620 XB1.0 ? std::codecvt<char,char,int>::`scalar deleting destructor'.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A09600 XB1.2.1 ? PC1.2 0x00A0C840 PC1.1 0x009EA540 PC1.0 0x009D8EF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09610 XB1.2.1 ? PC1.2 0x00A0C850 PC1.1 0x009EA550 PC1.0 0x009D8F00 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09620 XB1.2.1 ? PC1.2 0x00A0C860 PC1.1 0x009EA560 PC1.0 0x009D8F10 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09630 XB1.2.1 ? PC1.2 0x00A0C870 PC1.1 0x009EA570 PC1.0 0x009D8F20 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09640 XB1.2.1 ? PC1.2 0x00A0C880 PC1.1 0x009EA580 PC1.0 0x009D8F30 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09650 XB1.2.1 ? PC1.2 0x00A0C890 PC1.1 0x009EA590 PC1.0 0x009D8F40 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09660 XB1.2.1 ? PC1.2 0x00A0C8A0 PC1.1 0x009EA5A0 PC1.0 0x009D8F50 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09670 XB1.2.1 ? PC1.2 0x00A0C8B0 PC1.1 0x009EA5B0 PC1.0 0x009D8F60 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09680 XB1.2.1 ? PC1.2 0x00A0C8C0 PC1.1 0x009EA5C0 PC1.0 0x009D8F70 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09690 XB1.2.1 ? PC1.2 0x00A0C8D0 PC1.1 0x009EA5D0 PC1.0 0x009D8F80 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A096A0 XB1.2.1 ? PC1.2 0x00A0C8E0 PC1.1 0x009EA5E0 PC1.0 0x009D8F90 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A096B0 XB1.2.1 ? PC1.2 0x00A0C8F0 PC1.1 0x009EA5F0 PC1.0 0x009D8FA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A096C0 XB1.2.1 ? PC1.2 0x00A0C900 PC1.1 0x009EA600 PC1.0 0x009D8FB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A096D0 XB1.2.1 ? PC1.2 0x00A0C910 PC1.1 0x009EA610 PC1.0 0x009D8FC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A096E0 XB1.2.1 ? PC1.2 0x00A0C920 PC1.1 0x009EA620 PC1.0 0x009D8FD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A096F0 XB1.2.1 ? PC1.2 0x00A0C930 PC1.1 0x009EA630 PC1.0 0x009D8FE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09700 XB1.2.1 ? PC1.2 0x00A0C940 PC1.1 0x009EA640 PC1.0 0x009D8FF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09710 XB1.2.1 ? PC1.2 0x00A0C950 PC1.1 0x009EA650 PC1.0 0x009D9000 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09720 XB1.2.1 ? PC1.2 0x00A0C960 PC1.1 0x009EA660 PC1.0 0x009D9010 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09730 XB1.2.1 ? PC1.2 0x00A0C970 PC1.1 0x009EA670 PC1.0 0x009D9020 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09740 XB1.2.1 ? PC1.2 0x00A0C980 PC1.1 0x009EA680 PC1.0 0x009D9030 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A09750 XB1.2.1 ? PC1.2 0x00A0C990 PC1.1 0x009EA690 PC1.0 0x009D9040 XB1.0 ?.

// log(1 / sqrt(2 pi)).
// Name src: EXE.
// FUNCTION PC1.2.1 0x00A09760 XB1.2.1 ? PC1.2 0x00A0CAD0 PC1.1 0x009EEEE0 PC1.0 0x009DD890 XB1.0 ?.
#if !defined(XENON) // Xenon builds with /fp:fast, where fenv_access is rejected
#pragma fenv_access(on)
#endif
// GLOBAL PC1.2.1 0x00B3F060 XB1.2.1 ? PC1.2 0x00BA6D10 PC1.1 0x00B6DDA8 PC1.0 0x00B54118 XB1.0 ?. Name src: inferred
double g_dLogInvSqrt2Pi = log(3.141592653589793 + 3.141592653589793) * -0.5;
#if !defined(XENON)
#pragma fenv_access(off)
#endif

// Whether the uniform generator has seeded rand().
// GLOBAL PC1.2.1 0x00B3F058 XB1.2.1 ? PC1.2 0x00BA6D08 PC1.1 0x00B6DDA0 PC1.0 0x00B54110 XB1.0 ?. Name src: inferred
static bool s_bFaceGenRandSeeded;

// Uniform random number in [0, 1) built from four rand() calls.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006F6A10 XB1.2.1 0x825A0A00 PC1.2 0x00954560 PC1.1 0x0095DD90 PC1.0 0x0095DC00 XB1.0 ?.
double FutDensityC::rngUniform()
{
    if (!s_bFaceGenRandSeeded)
    {
        srand((unsigned int)time(0));
        s_bFaceGenRandSeeded = true;
    }
    double dValue = 0.0;
    for (unsigned int i = 4; i; i--)
        dValue = ::rand() + dValue * 32768.0;
    return dValue * 8.673617379884035e-19;
}

