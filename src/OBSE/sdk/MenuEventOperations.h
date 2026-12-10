#pragma once

#include "OBSE/PortableCommands.h"

class Tile;

namespace MenuEventOperations {
struct TileContext {
    std::string name;
    std::string path;
    SInt32 id;
};
const TileContext* CurrentTile();
UInt32 MenuSourceID(UInt32 menu);
bool CurrentMenuSource(UInt32 menu, UInt32& formID);
void ClearPending();
void Reset();
void DispatchPending();
}
