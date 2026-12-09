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
void Reset();
void DispatchPending();
}
