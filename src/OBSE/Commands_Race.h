#include "OBSE/obse_prefix.h"
#pragma once

#include "OBSE/CommandTable.h"

extern CommandInfo kCommandInfo_GetRaceAttribute;
extern CommandInfo kCommandInfo_GetRaceSkillBonus;
extern CommandInfo kCommandInfo_IsRaceBonusSkill;
extern CommandInfo kCommandInfo_GetNthRaceBonusSkill;
extern CommandInfo kCommandInfo_GetRaceAttributeC;
extern CommandInfo kCommandInfo_GetRaceSkillBonusC;
extern CommandInfo kCommandInfo_IsRaceBonusSkillC;
extern CommandInfo kCommandInfo_GetRaceSpellCount;
extern CommandInfo kCommandInfo_GetNthRaceSpell;
extern CommandInfo kCommandInfo_GetRaceReaction;

extern CommandInfo kCommandInfo_SetRaceAlias;
extern CommandInfo kCommandInfo_SetRaceVoice;
extern CommandInfo kCommandInfo_SetRacePlayable;

extern CommandInfo kCommandInfo_IsRacePlayable;

extern CommandInfo kCommandInfo_GetRaceScale;
extern CommandInfo kCommandInfo_GetRaceWeight;

extern CommandInfo kCommandInfo_GetRaceDefaultHair;
extern CommandInfo kCommandInfo_GetRaceHairs;
extern CommandInfo kCommandInfo_GetRaceEyes;
extern CommandInfo kCommandInfo_GetRaceVoice;

extern CommandInfo kCommandInfo_SetRaceScale;
extern CommandInfo kCommandInfo_SetRaceWeight;

extern CommandInfo kCommandInfo_HasTail;
extern CommandInfo kCommandInfo_GetTailModelPath;

// GetIsRace condition: true if charRace was made an alias of aliasRace by SetRaceAlias
class TESRace;
bool OBSE_IsRaceAlias(TESRace* charRace, TESRace* aliasRace);
