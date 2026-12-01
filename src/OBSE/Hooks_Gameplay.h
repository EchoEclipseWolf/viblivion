#include "OBSE/obse_prefix.h"
// State OBSE's gameplay hooks kept; the hooks themselves are direct calls from the game.
#pragma once

class TESObjectREFR;
class TESForm;

extern UInt32 g_gameLoaded;		// set by a new game or a load; GetGameLoaded clears it
extern DWORD g_mainThreadID;

extern TESForm* g_LastEnchantedItem;
extern TESForm* g_LastCreatedSpell;
extern TESForm* g_LastCreatedPotion;
extern TESForm* g_LastUniqueCreatedPotion;

void ToggleUIMessages(bool enableSpam);
void ToggleConsoleOutput(bool enable);

void ModPlayerSpellEffectiveness(double modBy, bool recordChange = false);
double GetPlayerSpellEffectivenessModifier();
double GetPersistentPlayerSpellEffectivenessModifier();
void ModPlayerMovementSpeed(double modBy, bool recordChange = false);
double GetPlayerMovementSpeedModifier();
double GetPersistentPlayerMovementSpeedModifier();
