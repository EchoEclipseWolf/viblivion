// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/BSMemory/CriticalSection.cpp).
#include "SDK/BSMemory/CriticalSection.h"

// FUNCTION PC1.2.1 0x00401000 XB1.2.1 ? PC1.2 0x00401000 PC1.1 0x00401050 PC1.0 0x00401000 XB1.0 ?.
BSCriticalSection::BSCriticalSection()
{
    InitializeCriticalSection(&CriticalSectionO);
}

// FUNCTION PC1.2.1 0x00401010 XB1.2.1 ? PC1.2 0x00401010 PC1.1 0x0042F510 PC1.0 0x0042F5E0 XB1.0 ?.
BSCriticalSection::~BSCriticalSection()
{
    DeleteCriticalSection(&CriticalSectionO);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00401020 XB1.2.1 ? PC1.2 0x00401020 PC1.1 0x00401060 PC1.0 0x00401010 XB1.0 ?.
void BSCriticalSection::Enter(const char* apDescription)
{
    EnterCriticalSection(&CriticalSectionO);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00401030 XB1.2.1 ? PC1.2 0x00401030 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSCriticalSection::TryEnter(const char* apDescription)
{
    return TryEnterCriticalSection(&CriticalSectionO) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00401040 XB1.2.1 ? PC1.2 0x00401040 PC1.1 0x00401070 PC1.0 0x00401020 XB1.0 ?.
void BSCriticalSection::Leave()
{
    LeaveCriticalSection(&CriticalSectionO);
}
