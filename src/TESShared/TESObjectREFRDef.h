// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectREFRDef.h).
// Def header holds an enum.
#ifndef TESSHARED_TESOBJECTREFRDEF_H
#define TESSHARED_TESOBJECTREFRDEF_H

// Enum src: OR PDB
// Type location src: inferred.
enum LOCK_LEVEL
{
    LL_VERYEASY = 0,
    LL_EASY = 1,
    LL_AVERAGE = 2,
    LL_HARD = 3,
    LL_VERYHARD = 4,
    LL_IMPOSSIBLE = 5,
    LL_COUNT = 6,
};

// Enum src: OR PDB
// Type location src: inferred.
enum DOOR_OPEN_STATE
{
    DOOR_NONE = 0,
    DOOR_OPEN = 1,
    DOOR_OPENING = 2,
    DOOR_CLOSED = 3,
    DOOR_CLOSING = 4,
    DOOR_CONTINUE = 5,
    DOOR_STOP = 6,
    DOOR_DESTROYED = 7,
};

#endif
