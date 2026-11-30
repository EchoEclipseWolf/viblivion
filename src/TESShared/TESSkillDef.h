// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSkillDef.h).
// Def header holds an enum.
#ifndef TESSHARED_TESSKILLDEF_H
#define TESSHARED_TESSKILLDEF_H

// Enum src: OR PDB
// Type location src: inferred.
enum SPECIALIZATION
{
    SPECIALIZATION_NONE = -1,
    SPECIALIZATION_COMBAT = 0,
    SPECIALIZATION_MAGIC = 1,
    SPECIALIZATION_STEALTH = 2,
    SPECIALIZATION_COUNT = 3,
};

// Enum src: OR PDB
// Type location src: inferred.
enum SKILL_ACTION
{
    SA_BLOCK = 0,
    SA_REPAIR = 0,
    SA_ATTACK = 0,
    SA_CAST = 0,
    SA_BARGAIN = 0,
    SA_PERSUASION = 0,
    SA_HIT_BY_OPPONENT = 0,
    SA_SECOND_OF_RUNNING = 0,
    SA_POTION_CREATION = 0,
    SA_PICK_LOCK = 0,
    SA_AVOID_NOTICE = 0,
    SA_JUMP = 0,
    SA_SECOND_OF_SWIMMING = 1,
    SA_INGREDIENT_USE = 1,
    SA_PICK_POCKET = 1,
    SA_FALL = 1,
    SA_SPELLHIT = 1,
    MAX_SKILL_ACTION = 2,
};

#endif
