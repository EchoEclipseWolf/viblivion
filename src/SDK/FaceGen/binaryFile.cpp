// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/binaryFile.cpp).
#include "Types.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include "SDK/FaceGen/binaryFile.hpp"
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/FileIO/FileFinder.h"
#include <vector>

// Defined in assert.cpp (FaceGen fr2Assert).
void __cdecl fr2Assert(const char* file, int line);

class NiFile;

#ifndef Warning // compiled out as a macro on Xbox (MessageHandler.h)
SInt32 Warning(const char* fmt, ...);
#endif

void __cdecl ReportFileError(int error, std::string fileName);

#ifdef _MSC_VER   // the MSVC library's out-of-line member
template <> std::string& std::string::assign(const char*, std::string::size_type);
#endif

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006F5ED0 XB1.2.1 0x8259FE40 PC1.2 0x00953A20 PC1.1 0x0095D310 PC1.0 0x0095D180 XB1.0 ?.
FutBinaryFileC::FutBinaryFileC(std::string a_fileId)
{
    fileId.assign(a_fileId, 0, std::string::npos);
    if (fileId.length() != 8)
        fr2Assert(".\\binaryFile.cpp", 0x1B);
    fptr = 0;
    fileId[5] = '0';
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006F63B0 XB1.2.1 0x825A0358 PC1.2 0x00953F00 PC1.1 0x0095D810 PC1.0 0x0095D680 XB1.0 ?.
bool FutBinaryFileC::openForRead(std::string fileName)
{
    close();

    fptr = fopen(fileName.c_str(), "rb");
    if (!fptr)
    {
        ReportFileError(4, std::string(fileName));
        return false;
    }

    std::vector<char> buff(fileId.length() + 1, 0);
    if (!readHeader(&buff[0],
        static_cast<UInt32>(fileId.length()), 1))
        return false;

    std::vector<char> buff2(buff);
    buff2[5] = fileId[5];
    if (fileId != &buff2[0])
    {
        ReportFileError(2, std::string(fileName));
        close();
        return false;
    }

    if (buff[5] > '0' && fileId[5] != buff[5])
    {
        ReportFileError(4, std::string(fileName));
        close();
        return false;
    }

    fileId[5] = buff[5];
    m_fname.assign(fileName, 0, std::string::npos);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F6230 XB1.2.1 0x825A01E0 PC1.2 0x00953D80 PC1.1 0x0095D670 PC1.0 0x0095D4E0 XB1.0 ?.
bool FutBinaryFileC::openForOverwrite(std::string a_fname)
{
    close();

    fptr = fopen(a_fname.c_str(), "wb");
    if (!fptr)
    {
        ReportFileError(5, std::string(a_fname));
        return false;
    }

    if (!writeHeader(fileId.c_str(),
        static_cast<UInt32>(fileId.length()), 1))
    {
        ReportFileError(5, std::string(a_fname));
        close();
        return false;
    }

    m_fname.assign(a_fname, 0, std::string::npos);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F5FD0 XB1.2.1 0x8259FF70 PC1.2 0x00953B20 PC1.1 0x0095D400 PC1.0 0x0095D270 XB1.0 ?.
bool FutBinaryFileC::writeHeader(
    const void* data, UInt32 size, UInt32 num)
{
    if (!fptr)
        return false;
    if (fwrite(data, size, num, fptr) != num)
    {
        ReportFileError(6, std::string(m_fname));
        close();
        return false;
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F6060 XB1.2.1 0x825A0010 PC1.2 0x00953BB0 PC1.1 0x0095D490 PC1.0 0x0095D300 XB1.0 ?.
bool FutBinaryFileC::readHeader(
    void* data, UInt32 size, UInt32 num)
{
    if (!fptr)
        return false;
    if (fread(data, size, num, fptr) != num)
    {
        ReportFileError(1, std::string(m_fname));
        close();
        return false;
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F60F0 XB1.2.1 0x825A00B0 PC1.2 0x00953C40 PC1.1 0x0095D520 PC1.0 0x0095D390 XB1.0 ?.
bool FutBinaryFileC::write(const void* data, UInt32 size, UInt32 num)
{
    return writeHeader(data, size, num);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F6100 XB1.2.1 0x825A00B8 PC1.2 0x00953C50 PC1.1 F0x0095D1F0 PC1.0 F0x0095D060 XB1.0 ?.
bool FutBinaryFileC::read(void* data, UInt32 size, UInt32 num)
{
    return readHeader(data, size, num);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006F5FA0 XB1.2.1 0x8259FF18 PC1.2 0x00953AF0 PC1.1 0x0095D3D0 PC1.0 0x0095D240 XB1.0 ?.
void FutBinaryFileC::close()
{
    if (fptr)
        fclose(fptr);
    m_fname.assign("", (std::string::size_type)0);
    fptr = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006F6110 XB1.2.1 0x825A00C0 PC1.2 0x00953C60 PC1.1 0x0095D540 PC1.0 0x0095D3B0 XB1.0 ?.
BSFaceGenBinaryFile::BSFaceGenBinaryFile(std::string apString) :
    FutBinaryFileC(apString),
    pFile(0)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F5D40 XB1.2.1 0x8259FBA8 PC1.2 0x00953900 PC1.1 0x0095D1F0 PC1.0 0x0095D060 XB1.0 ?.
bool BSFaceGenBinaryFile::read(
    void* data, UInt32 size, UInt32 num)
{
    NiFile* reader = pFile;
    if (!reader)
        return false;

    UInt32 itoRead = size * num;
    if (size > 0 && (size <= 2 || size == 4))
    {
        UInt32 ibytesRead = reader->BinaryRead(data, itoRead, &size, 1);
        if (itoRead != ibytesRead)
            return false;
        return true;
    }

    if ((size & 3) == 0)
        size = 4;
    else
    {
        fr2Assert(".\\binaryFile.cpp", 0x1BD);
        size = 1;
    }

    reader = pFile;
    UInt32 ibytesRead = reader->BinaryRead(data, itoRead, &size, 1);
    if (itoRead != ibytesRead)
        return false;
    return true;
}

// FUNCTION PC1.2.1 0x006ED7A0 XB1.2.1 0x82595E20 PC1.2 0x0094B7C0 PC1.1 0x009562E0 PC1.0 0x009560A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006ED830 XB1.2.1 0x82595ED8 PC1.2 0x0094B850 PC1.1 0x00956360 PC1.0 0x00956120 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F66E0 XB1.2.1 0x825A06B0 PC1.2 0x00954230 PC1.1 0x0095DAD0 PC1.0 0x0095D940 XB1.0 ?.
bool BSFaceGenBinaryFile::openForRead(std::string apFileName, bool abCTLFile)
{
    UInt32 uiFlags = 1;
    if (abCTLFile)
        uiFlags = 0x100;
    pFile = FileFinder::GetFile(apFileName.c_str(), NiFile::READ_ONLY, 0x2800, uiFlags);
    if (!pFile)
    {
        ReportFileError(4, std::string(apFileName));
        return false;
    }
    std::vector<char> kHeader(fileId.length() + 1, 0);
    if (!readHeader(&kHeader[0], fileId.length(), 1))
        return false;
    std::vector<char> kCompare(kHeader);
    kCompare[5] = fileId[5];
    if (fileId != &kCompare[0])
    {
        ReportFileError(2, std::string(apFileName));
        close();
        return false;
    }
    if (kHeader[5] > '0' && fileId[5] != kHeader[5])
    {
        ReportFileError(4, apFileName);
        close();
        return false;
    }
    fileId[5] = kHeader[5];
    m_fname.assign(apFileName, 0, std::string::npos);
    return pFile ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F5E50 XB1.2.1 0x8259FD90 PC1.2 0x009539A0 PC1.1 0x0095D290 PC1.0 0x0095D100 XB1.0 ?.
bool BSFaceGenBinaryFile::readHeader(
    void* data, UInt32 size, UInt32 num)
{
    if (pFile)
    {
        if (!read(data, 1, size * num))
        {
            ReportFileError(1, std::string(m_fname));
            close();
        }
        else
            return true;
    }
    return false;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x006EDA70 XB1.2.1 ? PC1.2 0x009305B0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F5CB0 XB1.2.1 ? PC1.2 0x007C2BC0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1210 XB1.2.1 ? PC1.2 0x0094EE50 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F5DE0 XB1.2.1 0x8259FC50 PC1.2 0x007C7030 PC1.1 0x008518C0 PC1.0 0x0084F6E0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x007890F0 XB1.2.1 ? PC1.2 0x0094D1E0 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x006F61A0 XB1.2.1 0x825A0140 PC1.2 0x00953CF0 PC1.1 0x0095D5C0 PC1.0 0x0095D430 XB1.0 ?.
template std::vector<unsigned char>::vector(const std::vector<unsigned char>&);

// Name src: EXE.
// FUNCTION PC1.2.1 0x006EDAA0 XB1.2.1 0x825960F8 PC1.2 0x00930640 PC1.1 0x0093EF50 PC1.0 0x0093EDF0 XB1.0 ?.
template std::string& std::string::append(size_t, char);
