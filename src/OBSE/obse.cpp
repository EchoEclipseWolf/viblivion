#include "OBSE/obse_prefix.h"
// Start-up, the main loop hook and the save/load hooks, called directly by the game (OBSE/Hooks.h).
#include "OBSE/Hooks.h"
#include "NativeMods/NativeMods.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ProcessLists.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TES.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/GridCell.h"
#include <cmath>
#include <set>
#include "OBSE/CommandTable.h"
#include "OBSE/GameAPI.h"
#include "OBSE/Settings.h"
#include "OBSE/Serialization.h"
#include "OBSE/InternalSerialization.h"
#include "OBSE/PluginManager.h"
#include "OBSE/PortableCommands.h"
#include "OBSE/sdk/MenuEventOperations.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/GameMenus.h"
#include "OBSE/ThreadLocal.h"
#include "OBSE/EventManager.h"
#include "OBSE/StringVar.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/Utilities.h"
#include "OBSE/Hooks_Gameplay.h"
#include "OBSE/InventoryReference.h"
#include "OBSE/Commands_MiscReference.h"
#include "TESShared/TESScriptShared.h"
#include "OBSE/ScriptUtils.h"

#include "OBSE/sdk/MenuEventOperations.inl"

IDebugLog gLog("obse.log");

extern SCRIPT_FUNCTION flow[];

UInt32 g_gameLoaded = 0;
DWORD g_mainThreadID = 0;
static bool s_initialized;
namespace NativeMods { void ClearMagicQueries(); }
static void StartNativeMods(bool beforeRecords);

void OBSEHooks::Init()
{
	_MESSAGE("OBSE: initialize (version = %d.%d %08X)", OBSE_VERSION_INTEGER, OBSE_VERSION_INTEGER_MINOR, OBLIVION_VERSION_1_2_416);

	InitializeSettings();
	MersenneTwister::init_genrand(GetTickCount());

	// the editor accepted string_var and array_var as aliases of long and float (obse_editor)
	flow[FLOW_LONG - FLOW_BEGIN].pShortName = "string_var";
	flow[FLOW_FLOAT - FLOW_BEGIN].pShortName = "array_var";

	CommandTable::Init();
	Init_CoreSerialization_Callbacks();
	ThreadLocalData::Init();
	EventManager::Init();

	s_initialized = true;
	StartNativeMods(true);
	_MESSAGE("OBSE: %d script commands", g_scriptCommands.GetMaxID() - 0x1000);
}

// <Modified from original>
static int VIB_MOD_CALL LookupNativeModForm(const char* filename, uint32_t localID, VibForm* out)
{
    const UInt32 index = GetModIndexByName(filename);
    if (index == PluginFormID::Invalid) return 0;
    TESForm* form = LookupFormByID(PluginFormID::Find(index, localID));
    if (!form) return 0;
    *out = {form->GetFormID(), static_cast<uint32_t>(form->GetFormType())};
    return 1;
}

static int VIB_MOD_CALL ReadNativeModActor(uint32_t id, VibActorSnapshot* out)
{
    Actor* actor = dynamic_cast<Actor*>(LookupFormByID(id));
    if (!actor || actor->GetDeleted()) return 0;
    TESBoundObject* base = actor->GetObjectReference();
    if (!base || base->GetDeleted()) return 0;
    TESObjectCELL* cell = actor->GetParentCell();
    out->base_id = base->GetFormID();
    out->cell_id = cell ? cell->GetFormID() : 0;
    out->health = actor->GetActorFloatValue(ActorValue::HEALTH);
    const char* name = actor->GetFullName();
    std::snprintf(out->name, sizeof(out->name), "%s", name ? name : "");
    return 1;
}

#include "NativeMods/GameDisplay.inl"
#include "NativeMods/GameRecords.inl"

static void ScanNativeModActors(NativeMods::ActorBatch& batch, uint32_t firstTier, uint32_t lastTier)
{
    if (!pPlayer || !pPlayer->GetParentCell() || !pSaveLoadGame || pSaveLoadGame->GetLoading()) return;
    for (unsigned level = firstTier; level <= lastTier; ++level) {
        auto* list = g_processManager.GetReferenceProcessList(static_cast<PROCESS_TYPE>(level));
        for (auto* node = list->GetMobList(); node; node = node->m_pkNext) {
            auto* ref = node->m_item;
            if (!ref || ref == pPlayer || ref->GetDeleted() || ref->GetDisabled()) continue;
            auto type = ref->GetFormType();
            if (type != ACHR_ID && type != ACRE_ID) continue;
            auto* base = ref->GetObjectReference();
            if (!base || base->GetDeleted() || !ref->GetCurrentAIProcess() ||
                ref->GetCurrentAIProcess()->GetProcessLevel() != level) continue;
            auto* cell = ref->GetParentCell();
            const auto& pos = ref->GetLocationOnReference();
            batch.add({ref->GetFormID(), base->GetFormID(), cell ? cell->GetFormID() : 0u, level,
                type == ACHR_ID ? uint32_t(VIB_ACTOR_NPC) : uint32_t(VIB_ACTOR_CREATURE), pos.x, pos.y, pos.z,
                formEnumString[base->GetFormType()].iFormString});
        }
    }
}

static bool NativeModEnemy(uint32_t actorId, uint32_t centerId)
{
    auto* actor = dynamic_cast<Actor*>(LookupFormByID(actorId));
    auto* center = dynamic_cast<Actor*>(LookupFormByID(centerId));
    return actor && center && !actor->GetDeleted() && !center->GetDeleted() && !actor->IsDead(false) &&
        (actor->GetCombatTarget() == center || actor->GetShouldAttackActor(center));
}

static void ScanNativeModWorld(NativeMods::ActorBatch& batch)
{
    if (!tes || !pPlayer || !pPlayer->GetParentCell() || !pSaveLoadGame || pSaveLoadGame->GetLoading()) return;
    std::set<TESObjectCELL*> cells;
    std::set<std::pair<int,int>> exterior;
    TESObjectCELL* persistent = nullptr;
    if (auto* interior = tes->GetInterior()) cells.insert(interior);
    else if (auto* grid = tes->GetGridCellA()) {
        for (UInt32 x=0; x<grid->GetDimension(); ++x) for (UInt32 y=0; y<grid->GetDimension(); ++y) {
            auto* slot = grid->Get(x,y);
            if (!slot || !slot->pCell || !slot->pCell->GetAttached()) continue;
            cells.insert(slot->pCell);
            exterior.emplace(slot->pCell->GetDataX(), slot->pCell->GetDataY());
        }
        if (tes->GetWorldSpace()) persistent = tes->GetWorldSpace()->GetPersistentCell();
        if (persistent) cells.insert(persistent);
    }
    auto collect = [&](TESObjectREFR* ref, bool fromPersistent) {
        if (!ref || ref->GetDeleted() || ref->GetDisabled()) return;
        auto* base = ref->GetObjectReference();
        auto* cell = ref->GetParentCell();
        if (!base || base->GetDeleted() || !cell) return;
        const auto& pos = ref->GetLocationOnReference();
        if (fromPersistent) {
            const double x = std::floor(pos.x / 4096.), y = std::floor(pos.y / 4096.);
            if (!(x >= INT32_MIN && x <= INT32_MAX && y >= INT32_MIN && y <= INT32_MAX) ||
                !exterior.count({int(x), int(y)})) return;
        }
        uint32_t kind = VIB_ACTOR_ANY, level = VIB_PROCESS_ANY;
        const auto type = ref->GetFormType();
        if (type == ACHR_ID || type == ACRE_ID) {
            kind = type == ACHR_ID ? VIB_ACTOR_NPC : VIB_ACTOR_CREATURE;
            if (auto* process = static_cast<Actor*>(ref)->GetCurrentAIProcess()) level = process->GetProcessLevel();
        }
        batch.add({ref->GetFormID(), base->GetFormID(), cell->GetFormID(), level, kind,
                       pos.x, pos.y, pos.z, formEnumString[base->GetFormType()].iFormString});
    };
    collect(pPlayer, false);
    for (auto* cell : cells)
        for (auto* node = cell->GetRefList(); node; node = node->m_pkNext)
            collect(node->m_item, cell == persistent);
}

static void StartNativeMods(bool beforeRecords)
{
    NativeMods::Start([](const char* line) { _MESSAGE("%s", line); }, LookupNativeModForm, ReadNativeModActor, ScanNativeModActors, ScanNativeModWorld, NativeModEnemy, displayHooks, recordHooks, beforeRecords);
}

void OBSEHooks::OnFrame()
{
	if (!s_initialized)
		return;

	if (!g_mainThreadID)
	{
		g_mainThreadID = GetCurrentThreadId();
		StartNativeMods(false);
		g_pluginManager.LoadPortablePlugins();
		PluginManager::Dispatch_Message(0, OBSEMessagingInterface::kMessage_GameInitialized, NULL, 0, NULL);
	}

	// clean up any temp arrays/strings
	g_ArrayMap.Clean();
	g_StringMap.Clean();
	// refs queued by DeleteReference
	DoDeferredDelete();
	// inventory references live for one frame
	if (InventoryReference::HasData())
		InventoryReference::Clean();

	NativeMods::ClearMagicQueries();
	NativeMods::Frame(pPlayer && pPlayer->GetParentCell() && pSaveLoadGame && !pSaveLoadGame->GetLoading());
	g_pluginManager.NotifyOperations(OperationEvent::Frame);
	EventManager::Tick();
}

SCRIPT_FUNCTION* OBSEHooks::GetFunctionDef(UInt32 auiOpcode)
{
	if (!s_initialized)
		return NULL;
	SCRIPT_FUNCTION* cmd = g_scriptCommands.GetByOpcode(auiOpcode);
	// padding entries have no name and no handler of their own
	return (cmd && cmd->pFunctionName && cmd->pFunctionName[0]) ? cmd : NULL;
}

// all zero: no condition function, no parameters
static SCRIPT_FUNCTION s_noFunction;

SCRIPT_FUNCTION* OBSEHooks::ConditionFunction(UInt32 index)
{
	if (index < SCRIPT_FUNCTION_COUNT)
		return &scriptFunctions[index];
	SCRIPT_FUNCTION* cmd = GetFunctionDef(index + 0x1000);
	return cmd ? cmd : &s_noFunction;
}

UInt32 OBSEHooks::ConditionFunctionCount()
{
	return s_initialized ? g_scriptCommands.GetMaxID() - 0x1000 : SCRIPT_FUNCTION_COUNT;
}

SCRIPT_FUNCTION* OBSEHooks::GetFunctionByName(const char* apName)
{
	if (!s_initialized || !apName || !apName[0])
		return NULL;
	return g_scriptCommands.GetByName(apName);
}

// TESSaveLoadGame (OBSE's Hooks_SaveLoad)

#ifdef VIBLIVION
bool OBSEHooks::StageSaveGame(const char* apPath, const char* pendingPath)
{
	_MESSAGE("DoSaveGameHook: %s", apPath);
	return Serialization::StageSaveGame(apPath, pendingPath);
}
#else
void OBSEHooks::SaveGame(const char* apPath)
{
	_MESSAGE("DoSaveGameHook: %s", apPath);
	Serialization::HandleSaveGame(apPath);
}
#endif

void OBSEHooks::PreLoadGame(const char* apPath)
{
	NativeMods::ClearMagicQueries();
	g_pluginManager.NotifyOperations(OperationEvent::PreLoad);
	NativeMods::InvalidateActorViews();
	Serialization::HandlePreloadGame(apPath);
}

static std::string s_loadPath;

void OBSEHooks::LoadGame(const char* apPath)
{
	g_gameLoaded = 1;
	_MESSAGE("DoLoadGameHook: %s", apPath);
	s_loadPath = apPath;
	NativeMods::ClearPendingRecords();
	g_pluginManager.NotifyOperations(OperationEvent::BeginLoad);
	Serialization::HandleLoadGame(apPath);
	EventManager::HandleOBSEMessage(OBSEMessagingInterface::kMessage_LoadGame, (void*)apPath);
}

void OBSEHooks::PostLoadGame(bool abLoaded)
{
	if (abLoaded) g_pluginManager.NotifyOperations(OperationEvent::WorldReset);
	NativeMods::InvalidateActorViews();
	NativeMods::FinishLoad(abLoaded);
	g_pluginManager.NotifyOperations(abLoaded ? OperationEvent::LoadSucceeded : OperationEvent::LoadFailed);
	Serialization::HandlePostLoadGame(abLoaded);
	EventManager::HandleOBSEMessage(OBSEMessagingInterface::kMessage_PostLoadGame, (void*)abLoaded);
	if (abLoaded) NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_GAME_LOADED, 0, 0, 0});
}

void OBSEHooks::DeleteGame(const char* apPath)
{
	_MESSAGE("DeleteGameHook: %s", apPath);
	Serialization::HandleDeleteGame(apPath);
#ifndef VIBLIVION
}

void OBSEHooks::RenameGame(const char* apOldPath, const char* apNewPath)
{
	_MESSAGE("RenameGameHook: %s -> %s", apOldPath, apNewPath);
	Serialization::HandleRenameGame(apOldPath, apNewPath);
#endif
}

void OBSEHooks::NewGame()
{
	g_pluginManager.NotifyOperations(OperationEvent::WorldReset);
	NativeMods::ClearMagicQueries();
	g_pluginManager.NotifyOperations(OperationEvent::PreLoad);
	NativeMods::InvalidateActorViews();
	_MESSAGE("HandleNewGameHook");

	// sent here: Serialization::HandleNewGame() also runs for a save without a co-save, which is not a new game
	EventManager::HandleEvent(EventManager::kEventID_OnNewGame, nullptr, nullptr);

	g_gameLoaded = 1;
	Serialization::HandleNewGame();
	NativeMods::FinishLoad(true);
	g_pluginManager.NotifyOperations(OperationEvent::BeginLoad);
	g_pluginManager.NotifyOperations(OperationEvent::LoadSucceeded);
	NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_NEW_GAME, 0, 0, 0});
}

// Harness: writes the OBSE command table for the smoke test generator (toolchain/tools/obse_smoke.py).
// One line per command: opcode, name, ref flag, return type, expression-parsed flag, params as type:optional.
static char ObseParamCode(SCRIPT_PARAM_TYPE t)
{
	if (t == kOBSEParamType_Number) return 'N';
	if (t == kOBSEParamType_Boolean) return 'B';
	if (t == kOBSEParamType_String) return 'S';
	if (t == kOBSEParamType_Form) return 'F';
	if (t == kOBSEParamType_Array) return 'A';
	if (t == kOBSEParamType_ArrayElement) return 'E';
	if (t == kOBSEParamType_ArrayIndex) return 'I';
	if (t == kOBSEParamType_BasicType) return 'T';
	if (t == kOBSEParamType_FormOrNumber) return 'O';
	if (t == kOBSEParamType_StringVar) return 'V';
	if (t == kOBSEParamType_ArrayVar) return 'R';
	if (t == kOBSEParamType_NoTypeCheck) return 'X';
	return '?';
}

void OBSEHooks::DumpCommands(const char* path)
{
	FILE* f = fopen(path, "w");
	if (!f)
		return;
	for (UInt32 op = 0x1400; op < g_scriptCommands.GetMaxID(); op++)
	{
		SCRIPT_FUNCTION* cmd = g_scriptCommands.GetByOpcode(op);
		if (!cmd || !cmd->pFunctionName || !cmd->pFunctionName[0])
			continue;
		bool bExpr = cmd->pCompileFunction == Cmd_Expression_Parse;
		fprintf(f, "%04X\t%s\t%d\t%d\t%d\t", op, cmd->pFunctionName, cmd->bReferenceFunction ? 1 : 0,
			(int)g_scriptCommands.GetReturnType(cmd), bExpr ? 1 : 0);
		for (UInt32 i = 0; i < cmd->sParamCount && cmd->pParameters; i++)
		{
			const SCRIPT_PARAMETER& p = cmd->pParameters[i];
			if (bExpr)
				fprintf(f, "%s%c:%d", i ? "," : "", ObseParamCode(p.eParamType), p.bOptional ? 1 : 0);
			else
				fprintf(f, "%s%d:%d", i ? "," : "", (int)p.eParamType, p.bOptional ? 1 : 0);
		}
		fputc('\n', f);
	}
	fclose(f);
}
