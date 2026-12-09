#pragma once

#include "OBSE/PortableCommands.h"

class Tile;

namespace LuauMenuQueEvents {
struct TileContext {
    std::string name;
    std::string path;
    SInt32 id;
};
const TileContext* CurrentTile();
void Describe(PortableCommands& commands);
UInt32 MenuSourceID(UInt32 menu);
bool CurrentMenuSource(UInt32 menu, UInt32& formID);
void ClearPending();
void Reset();
void DispatchPending();
}
