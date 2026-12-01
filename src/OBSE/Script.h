#include "OBSE/obse_prefix.h"
// OBSE's Script helpers. The class itself is the decomp's Script; its OBSE methods are declared in TESScript.h.
#pragma once

#include "OBSE/Utilities.h"
#include "OBSE/GameForms.h"

UInt32 GetDeclaredVariableType(const char* varName, const char* scriptText);	// parses scriptText to determine var type
Script* GetScriptFromForm(TESForm* form);
Script::VariableInfo* VarListGetVariableByName(Script::VarInfoList* list, const char* name);	// OBSE's VarInfoEntry::GetVariableByName
