// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTPointerList.h).
#ifndef GAMEBRYO_NITPOINTERLIST_H
#define GAMEBRYO_NITPOINTERLIST_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerListBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"

// The game code never needs the derived vtable store here; the Gamebryo library does.
#ifdef NI_GAMEBRYO_LIB
#define NI_GAME_NOVTABLE
#else
#define NI_GAME_NOVTABLE __declspec(novtable)
#endif
// Type location src: Gamebryo 2.3.0.1.
// CLASS NiTPointerList. Name src: EXE
template <class T>
class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<UInt32>, T>
{
public:
    using NiTPointerListBase<NiTPointerAllocator<UInt32>, T>::DeleteItem;
};


#endif
