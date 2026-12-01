// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Message.h).
// Shared scratch text buffer (messageInstance) for formatted names and values.
#ifndef TESSHARED_MESSAGE_H
#define TESSHARED_MESSAGE_H

#include "Port/Win32.h"

// Type location src: FNV PDB.
// CLASS Message. Name src: OR PDB
class Message
{
    char cMessage[0x200];             // 00. Name src: OR PDB

public:
    // GetMessage is a windows.h macro, so the method compiles as GetMessageA.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007616D0 XB1.2.1 ? PC1.2 F0x008FB380 PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
    char* GetMessage();
};

// GLOBAL PC1.2.1 0x00B34448 XB1.2.1 ? PC1.2 0x00B34448 PC1.1 0x00AEF388 PC1.0 0x00AD8600 XB1.0 ?. Name src: OR PDB
extern Message messageInstance;

#endif
