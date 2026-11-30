// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTList.h).
#ifndef GAMEBRYO_NITLIST_H
#define GAMEBRYO_NITLIST_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerListBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTDefaultAllocator.h"
// Not in Gamebryo's NiTList.h; kept so the many includers of NiTList.h still see NiTPointerList.
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerList.h"

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiTList. Name src: Gamebryo 1.2.2.6
template <class T>
class NiTList : public NiTPointerListBase<DFALL<T>, T>
{
public:
};

#endif
