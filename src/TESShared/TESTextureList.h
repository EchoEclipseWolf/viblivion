// File src: inferred.
#ifndef TESSHARED_TESTEXTURELIST_H
#define TESSHARED_TESTEXTURELIST_H

#include "Types.h"
#include "BSShared/BSArchive.h"

class TESFile;
class TESForm;
class BSFileEntry;

// One texture hash record of a NIFT subrecord. Name src: OR PDB
// Type location src: inferred.
struct BSHashData
{
    UInt8 cLast;        // 00. Name src: OR PDB
    UInt8 cLast2;       // 01. Name src: OR PDB
    UInt8 cLength;      // 02. Name src: OR PDB
    UInt8 cFirst;       // 03. Name src: OR PDB
    UInt32 iCRC;        // 04. Name src: OR PDB
    UInt8 cXLast;       // 08. Name src: OR PDB
    UInt8 cXLast2;      // 09. Name src: OR PDB
    UInt8 cXLength;     // 0A. Name src: OR PDB
    UInt8 cXFirst;      // 0B. Name src: OR PDB
    UInt32 iXCRC;       // 0C. Name src: OR PDB
    UInt8 cDirLast;     // 10. Name src: OR PDB
    UInt8 cDirLast2;    // 11. Name src: OR PDB
    UInt8 cDirLength;   // 12. Name src: OR PDB
    UInt8 cDirFirst;    // 13. Name src: OR PDB
    UInt32 iDirCRC;     // 14. Name src: OR PDB
};


#endif
