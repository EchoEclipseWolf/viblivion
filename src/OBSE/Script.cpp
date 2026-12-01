#include "OBSE/obse_prefix.h"
#include "OBSE/Script.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameObjects.h"
#include "OBSE/CommandTable.h"
#include "OBSE/GameAPI.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/TESScriptRunManager.h"

UInt32 GetDeclaredVariableType(const char* varName, const char* scriptText)
{
	Tokenizer scriptLines(scriptText, "\n\r");
	std::string curLine;
	while (scriptLines.NextToken(curLine) != -1)
	{
		Tokenizer tokens(curLine.c_str(), " \t\n\r");
		std::string curToken;

		if (tokens.NextToken(curToken) != -1)
		{
			UInt32 varType = -1;

			// variable declaration?
			if (!_stricmp(curToken.c_str(), "string_var"))
				varType = Script::eVarType_String;
			else if (!_stricmp(curToken.c_str(), "array_var"))
				varType = Script::eVarType_Array;
			else if (!_stricmp(curToken.c_str(), "float"))
				varType = Script::eVarType_Float;
			else if (!_stricmp(curToken.c_str(), "long") || !_stricmp(curToken.c_str(), "int") || !_stricmp(curToken.c_str(), "short"))
				varType = Script::eVarType_Integer;
			else if (!_stricmp(curToken.c_str(), "ref") || !_stricmp(curToken.c_str(), "reference"))
				varType = Script::eVarType_Ref;

			if (varType != -1 && tokens.NextToken(curToken) != -1 && !_stricmp(curToken.c_str(), varName))
				return varType;
		}
	}

	return Script::eVarType_Invalid;
}

Script* GetScriptFromForm(TESForm* form)
{
	TESObjectREFR* refr = OBLIVION_CAST(form, TESForm, TESObjectREFR);
	if (refr)
		form = (TESForm*)refr->GetObjectReference();

	return form ? TESScriptableForm::GetFormScript(form) : NULL;
}

UInt32 Script::GetVariableType(VariableInfo* varInfo)
{
	if (m_text)
		return GetDeclaredVariableType(varInfo->cName.m_data, m_text);

	// if it's a ref var a matching variable index will appear in the ref list
	for (BSSimpleList<RefVariable*>* entry = &listRefObjects; entry && !entry->IsEmpty(); entry = entry->m_pkNext)
	{
		if (entry->m_item->uiVariableID == varInfo->data.uiID)
			return eVarType_Ref;
	}

	return varInfo->data.bIsInteger ? eVarType_Integer : eVarType_Float;
}

Script::VariableInfo* VarListGetVariableByName(Script::VarInfoList* list, const char* varName)
{
	for (Script::VarInfoList* entry = list; entry && !entry->IsEmpty(); entry = entry->m_pkNext)
	{
		if (entry->m_item && entry->m_item->cName.m_data && !_stricmp(entry->m_item->cName.m_data, varName))
			return entry->m_item;
	}

	return NULL;
}

Script::VariableInfo* Script::GetVariableByName(const char* varName)
{
	for (BSSimpleList<VariableInfo*>* entry = &listVariables; entry && !entry->IsEmpty(); entry = entry->m_pkNext)
	{
		if (entry->m_item && entry->m_item->cName.m_data && !_stricmp(entry->m_item->cName.m_data, varName))
			return entry->m_item;
	}

	return NULL;
}

Script::RefVariable* Script::GetVariable(UInt32 reqIdx)
{
	UInt32 idx = 1;	// yes, really starts at 1
	for (BSSimpleList<RefVariable*>* entry = &listRefObjects; entry && !entry->IsEmpty(); entry = entry->m_pkNext)
	{
		if (idx == reqIdx)
			return entry->m_item;
		idx++;
	}

	return NULL;
}

Script::VariableInfo* Script::GetVariableInfo(UInt32 idx)
{
	for (BSSimpleList<VariableInfo*>* entry = &listVariables; entry && !entry->IsEmpty(); entry = entry->m_pkNext)
		if (entry->m_item && entry->m_item->data.uiID == idx)
			return entry->m_item;

	return NULL;
}

UInt32 Script::AddVariable(TESForm* form)
{
	RefVariable* var = new RefVariable;
	var->pForm = form;
	var->uiVariableID = 0;

	UInt32 resultIdx = 1;
	if (listRefObjects.IsEmpty())
		listRefObjects.m_item = var;	// adding the first object
	else
	{
		resultIdx++;
		BSSimpleList<RefVariable*>* entry = &listRefObjects;
		for (; entry->m_pkNext; entry = entry->m_pkNext, resultIdx++) ;
		BSSimpleList<RefVariable*>* newEntry = new BSSimpleList<RefVariable*>;
		newEntry->m_item = var;
		newEntry->m_pkNext = NULL;
		entry->m_pkNext = newEntry;
	}

	m_header.refObjectCount = resultIdx;
	return resultIdx;
}

void SCRIPT_REFERENCED_OBJECT::Resolve(ScriptLocals* eventList)
{
	if (uiVariableID && eventList)
	{
		SCRIPT_LOCAL* var = eventList->GetVariable(uiVariableID);
		if (var)
		{
			UInt32 refID = 0;
			Script::GetNumericIDFromDouble(refID, var->fValue);
			pForm = LookupFormByID(refID);
		}
	}
}

bool Script::Execute(TESObjectREFR* thisObj, ScriptLocals* eventList, TESObjectREFR* containingObj, bool arg3)
{
	return Run(thisObj, eventList, containingObj, arg3);
}

SCRIPT_LOCAL* ScriptLocals::GetVariable(UInt32 id)
{
	for (BSSimpleList<SCRIPT_LOCAL*>* entry = m_pLocalList; entry && !entry->IsEmpty(); entry = entry->m_pkNext)
		if (entry->m_item && entry->m_item->uiID == id)
			return entry->m_item;

	return NULL;
}

UInt32 ScriptLocals::ResetAllVariables()
{
	UInt32 numVars = 0;
	for (BSSimpleList<SCRIPT_LOCAL*>* entry = m_pLocalList; entry && !entry->IsEmpty(); entry = entry->m_pkNext)
		if (entry->m_item)
		{
			entry->m_item->fValue = 0.0;
			numVars++;
		}

	return numVars;
}

// ScriptBuffer (compile data) helpers used by the expression parser.

Script::RefVariable* ScriptCompileData::ResolveRef(const char* refName)
{
	// already in the ref list?
	for (BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* cur = &listRefObjects; cur && !cur->IsEmpty(); cur = cur->m_pkNext)
	{
		if (cur->m_item && cur->m_item->cEditorID.m_data && !_stricmp(cur->m_item->cEditorID.m_data, refName))
			return cur->m_item;
	}

	// a local ref variable, a form or a global: the game's own lookup adds it to the list
	SCRIPT_WORD word;
	strncpy(word.pText, refName, sizeof(word.pText) - 1);
	ScriptVariable* varInfo = GetVariableByName(refName);
	if (varInfo)
	{
		// a local ref variable
		if (GetVariableType(varInfo, NULL) != Script::eVarType_Ref)
			return NULL;
		word.uiVariableID = varInfo->data.uiID;
		if (!GetReferencedObject(&word, true, true) || !word.uiRefObjectIndex)
			return NULL;
	}
	else if (!GetReferencedObject(&word, false, false) || !word.uiRefObjectIndex)
		return NULL;
	return GetReferencedObject(word.uiRefObjectIndex);
}

UInt32 ScriptCompileData::GetRefIdx(Script::RefVariable* ref)
{
	UInt32 idx = 0;
	for (BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* cur = &listRefObjects; cur && !cur->IsEmpty(); cur = cur->m_pkNext)
	{
		idx++;
		if (ref == cur->m_item)
			break;
	}

	return idx;
}

ScriptVariable* ScriptCompileData::GetVariableByName(const char* varName)
{
	for (BSSimpleList<ScriptVariable*>* entry = &listVariables; entry && !entry->IsEmpty(); entry = entry->m_pkNext)
	{
		if (entry->m_item && entry->m_item->cName.m_data && !_stricmp(entry->m_item->cName.m_data, varName))
			return entry->m_item;
	}

	return NULL;
}

UInt32 ScriptCompileData::GetVariableType(ScriptVariable* varInfo, Script::RefVariable* refVar)
{
	const char* scrText = input;
	if (refVar)
	{
		if (refVar->pForm)
		{
			Script* script = NULL;
			switch (refVar->pForm->GetFormType())
			{
			case REFR_ID:
			case ACHR_ID:
			case ACRE_ID:
			case QUST_ID:
				script = GetScriptFromForm(refVar->pForm);
				break;
			}

			if (script)
			{
				if (script->GetText())
					scrText = script->GetText();
				else
					return script->GetVariableType(varInfo);
			}
		}
		else	// a ref variable, not a literal form: can't look up its script's vars
			return Script::eVarType_Invalid;
	}

	return GetDeclaredVariableType(varInfo->cName.m_data, scrText);
}
