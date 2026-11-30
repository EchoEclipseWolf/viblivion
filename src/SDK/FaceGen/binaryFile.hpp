// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/BinaryFile.hpp).
#ifndef GAMEBRYO_BSFACEGENBINARYFILE_H
#define GAMEBRYO_BSFACEGENBINARYFILE_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <stdio.h>
#include <string>
#include "Types.h"

// Type location src: OR PDB.
// CLASS FutBinaryFileC. Name src: EXE
class FutBinaryFileC
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006F5ED0 XB1.2.1 0x8259FE40 PC1.2 0x00953A20 PC1.1 0x0095D310 PC1.0 0x0095D180 XB1.0 ?.
    FutBinaryFileC(std::string version = std::string());
    // FUNCTION PC1.2.1 0x006ED710 XB1.2.1 0x82595DA8 PC1.2 0x0094B730 PC1.1 0x00956250 PC1.0 0x00956010 XB1.0 ?.
    virtual ~FutBinaryFileC();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006F63B0 XB1.2.1 0x825A0358 PC1.2 0x00953F00 PC1.1 0x0095D810 PC1.0 0x0095D680 XB1.0 ?.
    virtual bool openForRead(std::string fileName);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F6230 XB1.2.1 0x825A01E0 PC1.2 0x00953D80 PC1.1 0x0095D670 PC1.0 0x0095D4E0 XB1.0 ?.
    virtual bool openForOverwrite(std::string a_fname);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F60F0 XB1.2.1 0x825A00B0 PC1.2 0x00953C40 PC1.1 0x0095D520 PC1.0 0x0095D390 XB1.0 ?.
    virtual bool write(const void* buffer, UInt32 elementSize, UInt32 count);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F6100 XB1.2.1 0x825A00B8 PC1.2 0x00953C50 PC1.1 F0x0095D1F0 PC1.0 F0x0095D060 XB1.0 ?.
    virtual bool read(void* buffer, UInt32 elementSize, UInt32 count);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F5FD0 XB1.2.1 0x8259FF70 PC1.2 0x00953B20 PC1.1 0x0095D400 PC1.0 0x0095D270 XB1.0 ?.
    bool writeHeader(
        const void* data, UInt32 size, UInt32 num);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F6060 XB1.2.1 0x825A0010 PC1.2 0x00953BB0 PC1.1 0x0095D490 PC1.0 0x0095D300 XB1.0 ?.
    bool readHeader(
        void* data, UInt32 size, UInt32 num);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006F5FA0 XB1.2.1 0x8259FF18 PC1.2 0x00953AF0 PC1.1 0x0095D3D0 PC1.0 0x0095D240 XB1.0 ?.
    void close();

protected:
    std::string m_fname;    // 04. Name src: OR PDB
    std::string fileId;     // 20. Name src: OR PDB
    FILE* fptr;             // 3C. Name src: OR PDB
protected:
    // Name src: OR PDB
    FutBinaryFileC(FutBinaryFileC&);
    FutBinaryFileC& operator=(FutBinaryFileC&);
};

// Type location src: OR PDB.
// CLASS BSFaceGenBinaryFile. Name src: EXE
class BSFaceGenBinaryFile : public FutBinaryFileC
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F6110 XB1.2.1 0x825A00C0 PC1.2 0x00953C60 PC1.1 0x0095D540 PC1.0 0x0095D3B0 XB1.0 ?.
    BSFaceGenBinaryFile(std::string version = std::string());
    // FUNCTION PC1.2.1 0x006ED7C0 XB1.2.1 0x82595E70 PC1.2 0x0094B7E0 PC1.1 0x00956300 PC1.0 0x009560C0 XB1.0 ?.
    virtual ~BSFaceGenBinaryFile()
    {
        close();
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F5D40 XB1.2.1 0x8259FBA8 PC1.2 0x00953900 PC1.1 0x0095D1F0 PC1.0 0x0095D060 XB1.0 ?.
    virtual bool read(void* data, UInt32 size, UInt32 num);
    // Opens a file through the archive file finder and checks its version header.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F66E0 XB1.2.1 0x825A06B0 PC1.2 0x00954230 PC1.1 0x0095DAD0 PC1.0 0x0095D940 XB1.0 ?.
    virtual bool openForRead(std::string apFileName, bool abCTLFile = false);

    // Reads a block through the virtual read; closes the reader when that fails.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F5E50 XB1.2.1 0x8259FD90 PC1.2 0x009539A0 PC1.1 0x0095D290 PC1.0 0x0095D100 XB1.0 ?.
    bool readHeader(void* data, UInt32 size, UInt32 num);
    // Deletes the reader interface.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006ED6F0 XB1.2.1 0x82595D00 PC1.2 0x0094B710 PC1.1 0x00956230 PC1.0 0x00955FF0 XB1.0 ?.
    void close()
    {
        NiFile* pReader = pFile;
        if (pReader)
            delete pReader;
        pFile = 0;
    }

private:
    class NiFile* pFile; // 40 Name src: OR PDB. Name src: OR PDB
};

// FUNCTION PC1.2.1 0x006ED710 XB1.2.1 0x82595DA8 PC1.2 0x0094B730 PC1.1 0x00956250 PC1.0 0x00956010 XB1.0 ?.
inline FutBinaryFileC::~FutBinaryFileC()
{
    close();
}

#endif
