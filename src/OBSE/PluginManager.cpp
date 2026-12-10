#include "OBSE/obse_prefix.h"
// Plugin handles, opcode bases, messaging and the query API as in OBSE; extensions are linked in, not loaded.
#include "OBSE/PluginManager.h"
#include "OBSE/GameAPI.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Serialization.h"
#include "OBSE/StringVar.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/PortableCommands.h"
#include "OBSE/PortableSkills.h"
#include "NativeMods/NativeMods.h"
#include "OBSE/Utilities.h"
#include <algorithm>
#include "OBSE/sdk/ScriptMagicRecord.h"
#include <chrono>
#include <memory>
#include "OBSE/sdk/CosaveArchive.inl"
#include <list>
#include <set>

PluginManager g_pluginManager;

OBSEExtension* OBSEExtension::s_head;

OBSEExtension::OBSEExtension(_OBSEPlugin_Query q, _OBSEPlugin_Load l) : query(q), load(l), next(s_head)
{
	s_head = this;
}

PluginManager::LoadedPlugin* PluginManager::s_currentLoadingPlugin = NULL;
PluginHandle PluginManager::s_currentPluginHandle = 0;

static const OBSEInterface g_OBSEInterface =
{
	OBSE_VERSION_INTEGER,
	OBLIVION_VERSION_1_2_416,
	0,
	0,
	PluginManager::RegisterCommand,
	PluginManager::SetOpcodeBase,
	PluginManager::QueryInterface,
	PluginManager::GetPluginHandle,
	PluginManager::RegisterTypedCommand,
	PluginManager::GetOblivionDir,
	PluginManager::GetPluginLoaded,
	PluginManager::GetPluginVersion
};

static OBSEMessagingInterface g_OBSEMessagingInterface =
{
	OBSEMessagingInterface::kVersion,
	PluginManager::RegisterListener,
	PluginManager::Dispatch_Message
};

extern OBSESerializationInterface g_OBSESerializationInterface;

static OBSEStringVarInterface g_OBSEStringVarInterface =
{
	OBSEStringVarInterface::kVersion,
	PluginAPI::GetString,
	PluginAPI::SetString,
	PluginAPI::CreateString,
	RegisterStringVarInterface,
	AssignToStringVar,
	PluginAPI::GetStringWithSize
};

static OBSEArrayVarInterface g_OBSEArrayVarInterface =
{
	PluginAPI::ArrayAPI::CreateArray,
	PluginAPI::ArrayAPI::CreateStringMap,
	PluginAPI::ArrayAPI::CreateMap,
	PluginAPI::ArrayAPI::AssignArrayCommandResult,
	PluginAPI::ArrayAPI::SetElement,
	PluginAPI::ArrayAPI::AppendElement,
	PluginAPI::ArrayAPI::GetArraySize,
	PluginAPI::ArrayAPI::LookupArrayByID,
	PluginAPI::ArrayAPI::GetElement,
	PluginAPI::ArrayAPI::GetElements,
};

static OBSEScriptInterface g_OBSEScriptInterface =
{
	PluginAPI::CallFunctionScript,
	UserFunctionManager::GetFunctionParamTypes,
	ExtractArgsEx,
	ExtractFormatStringArgs,
	PluginAPI::IsUserFunction
};

namespace {
using OpcodeRange = NativeMods::CommandPlugin::Range;
std::vector<OpcodeRange> publishedRanges;

std::map<std::string, NativeProviderHook> nativeHooks;
#include "OBSE/sdk/DeclaredCommands.inl"

bool CanPublish(const NativeMods::CommandPlugin& plugin, const PortableCommands& commands)
{
	for (const OpcodeRange& range : plugin.ranges) {
        for (const auto& used : publishedRanges) {
            if (range.first <= used.last && used.first <= range.last) {
                _WARNING("Cannot load %s: opcode range %04X-%04X overlaps an active provider", plugin.name.c_str(), range.first, range.last);
                return false;
            }
        }
		for (UInt32 op = range.first; op <= range.last; ++op) {
			auto* slot = g_scriptCommands.GetByOpcode(op);
			if (g_pluginManager.GetInfoFromBase(op) || (slot && slot->pFunctionName && *slot->pFunctionName)) {
				_WARNING("Cannot load %s: opcode %04X is occupied", plugin.name.c_str(), op);
				return false;
			}
		}
	}
	auto ignoreCase = [](const char* lhs, const char* rhs) { return _stricmp(lhs, rhs) < 0; };
	std::set<const char*, decltype(ignoreCase)> names(ignoreCase);
	std::set<UInt32> opcodes;
	for (const PortableCommand& cmd : commands) {
		const CommandInfo* info = cmd.info;
		if (!info || !info->execute || !info->longName || !*info->longName || cmd.returnType >= kRetnType_Max)
			return false;
		const bool inRange = std::any_of(plugin.ranges.begin(), plugin.ranges.end(),
			[&](const OpcodeRange& range) { return range.Contains(info->opcode); });
		if (!inRange || !opcodes.insert(info->opcode).second ||
			!names.insert(info->longName).second || g_scriptCommands.GetByName(info->longName)) {
			_WARNING("Cannot register %s command %s (%04X)", plugin.name.c_str(), info->longName, info->opcode);
			return false;
		}
		if (!info->shortName || !*info->shortName || !_stricmp(info->longName, info->shortName)) continue;
		const auto* alias = g_scriptCommands.GetByName(info->shortName);
		const bool shared = alias && cmd.sharedAlias && alias == cmd.sharedAlias;
		if (!names.insert(info->shortName).second || (alias && !shared)) {
			_WARNING("Cannot register %s command alias %s (%04X)", plugin.name.c_str(), info->shortName, info->opcode);
			return false;
		}
	}
	return !commands.empty();
}
}

bool ProviderHookActive(const char* key, const char* owner)
{
    const auto it = providerHooks.find(key);
    if (it == providerHooks.end() || *it->second->package != owner || !NativeMods::IsCommandProviderActive(owner)) return false;
    const auto& requirements = it->second->provider->hookRequirements;
    auto required = requirements.find(key);
    if (required == requirements.end()) return true;
    auto dependency = providerHooks.find(required->second);
    return dependency != providerHooks.end() && NativeMods::IsCommandProviderActive(dependency->second->package->c_str());
}

bool RegisterProviderHook(const char* name, NativeProviderHook callback)
{
    if (!name || !*name || !callback || providerHooks.count(name)) return false;
    return nativeHooks.emplace(name, callback).second;
}

bool CallProviderHook(const char* hook, std::initializer_list<NativeMods::ScriptCommandField> args, double& result)
{
    auto it = providerHooks.find(hook);
    if (it == providerHooks.end()) {
        auto native = nativeHooks.find(hook);
        return native != nativeHooks.end() && native->second(args, result);
    }
    auto& binding = *it->second;
    if (!ProviderHookActive(hook, binding.package->c_str())) return false;
    NativeMods::CommandReply reply;
    reply.invoke = GameCommand;
    reply.owner = binding.package->c_str();
    std::vector<NativeMods::ScriptCommandField> fields(args);
    fields.emplace_back("hook", hook);
    return NativeMods::InvokeScriptCommand(reply.owner, binding.command->opcode, fields.data(), fields.size(), result, &reply, nullptr);
}

PluginManager::PluginManager()
{
}

PluginManager::~PluginManager() = default;

bool PluginManager::Init(void)
{
	for (OBSEExtension* ext = OBSEExtension::s_head; ext; ext = ext->next)
	{
		LoadedPlugin plugin{};
		plugin.extension = ext;

		s_currentLoadingPlugin = &plugin;
		s_currentPluginHandle = (PluginHandle)m_plugins.size() + 1;	// +1 because 0 is reserved for internal use

		if (!ext->query || !ext->query(&g_OBSEInterface, &plugin.info) || !plugin.info.name)
		{
			_WARNING("extension query failed");
			continue;
		}

		// the plugin may register commands from Load, so add it first
		m_plugins.push_back(plugin);
		s_currentLoadingPlugin = &m_plugins.back();

		if (!ext->load || !ext->load(&g_OBSEInterface))
		{
			_WARNING("extension %s failed to load", plugin.info.name);
			m_plugins.pop_back();
			continue;
		}

		_MESSAGE("loaded extension %s version %d (handle %d)", plugin.info.name, plugin.info.version, s_currentPluginHandle);
	}

	s_currentLoadingPlugin = NULL;
	s_currentPluginHandle = 0;

	// alert any listeners that plugin load has finished
	Dispatch_Message(0, OBSEMessagingInterface::kMessage_PostLoad, NULL, 0, NULL);
	Dispatch_Message(0, OBSEMessagingInterface::kMessage_PostPostLoad, NULL, 0, NULL);

	return true;
}

void PluginManager::DeInit(void)
{
    nativeHooks.clear();
	for (const auto& plugin : m_plugins) {
        if (plugin.extension && plugin.extension->unload) plugin.extension->unload();
		for (UInt32 opcode : plugin.commands) g_scriptCommands.ClearCommand(opcode);
	}
    m_plugins.clear();
	providerHooks.clear();
    CosaveArchive::Reset();
    PortableSkills::Invalidate();
    MenuEventOperations::Reset();
    MenuOperations::ResetWorld();
    ActorValueOperations::ResetIndex();
    commandBindings.clear();
	declaredProviders.clear();
	publishedRanges.clear();
}

void PluginManager::LoadPortablePlugins()
{
    PortableSkills::Invalidate();
    for (auto& declaration : NativeMods::DeclaredCommandPlugins()) {
        auto& provider = declaredProviders.emplace_back();
        provider.declaration = std::move(declaration);
        const auto& d = provider.declaration;
        auto commands = BindCommands(provider);
        if (LookupHandleFromName(d.name.c_str()) != kPluginHandle_Invalid || !CanPublish(d, commands)) {
            declaredProviders.pop_back();
            continue;
        }
        auto& plugin = m_plugins.emplace_back();
        plugin.info = {PluginInfo::kInfoVersion, d.name.c_str(), d.version};
        s_currentLoadingPlugin = &plugin;
        s_currentPluginHandle = static_cast<PluginHandle>(m_plugins.size());
        SetOpcodeBase(d.ranges.front().first);
        for (const auto& cmd : commands) {
            g_scriptCommands.PadTo(cmd.info->opcode);
            RegisterTypedCommand(cmd.info, cmd.returnType);
        }
        g_scriptCommands.SetCurID(g_scriptCommands.GetMaxID());
        if (d.preserve) CosaveArchive::Register(s_currentPluginHandle);
        for (const auto& binding : provider.bindings) {
            for (auto& [name, opcode] : d.hooks)
                if (binding.command->opcode == opcode) providerHooks.emplace(name, &binding);
            if (binding.command->forward.empty()) commandBindings.emplace(binding.parameters, &binding);
        }
        _MESSAGE("loaded %s Luau command adapter at %04X (version %u, handle %u, %u commands)",
            d.name.c_str(), plugin.baseOpcode, d.version, s_currentPluginHandle, UInt32(commands.size()));
        s_currentLoadingPlugin = nullptr;
        s_currentPluginHandle = 0;
        publishedRanges.insert(publishedRanges.end(), d.ranges.begin(), d.ranges.end());
    }
}

void PluginManager::NotifyOperations(OperationEvent event)
{
    CosaveArchive::Notify(event);
    MenuEventOperations::Notify(event);
    if (event == OperationEvent::WorldReset) MenuOperations::ResetWorld();
    if (event == OperationEvent::PreLoad || event == OperationEvent::WorldReset) PortableSkills::Invalidate();
    if (event == OperationEvent::PreLoad) ActorValueOperations::ResetIndex();
}

UInt32 PluginManager::GetNumPlugins(void)
{
	return (UInt32)m_plugins.size();
}

UInt32 PluginManager::GetBaseOpcode(UInt32 idx)
{
	return idx < m_plugins.size() ? m_plugins[idx].baseOpcode : 0;
}

PluginHandle PluginManager::LookupHandleFromBaseOpcode(UInt32 baseOpcode)
{
	UInt32 idx = 1;
	for (LoadedPluginList::iterator iter = m_plugins.begin(); iter != m_plugins.end(); ++iter, idx++)
		if (iter->baseOpcode == baseOpcode)
			return idx;

	return kPluginHandle_Invalid;
}

PluginInfo* PluginManager::GetInfoByName(const char* name)
{
	for (LoadedPluginList::iterator iter = m_plugins.begin(); iter != m_plugins.end(); ++iter)
		if (iter->info.name && !_stricmp(name, iter->info.name))
			return &iter->info;

	return NULL;
}

PluginInfo* PluginManager::GetInfoFromHandle(PluginHandle handle)
{
	if (handle > 0 && handle <= m_plugins.size())
		return &m_plugins[handle - 1].info;

	return NULL;
}

PluginInfo* PluginManager::GetInfoFromBase(UInt32 baseOpcode)
{
	PluginHandle handle = LookupHandleFromBaseOpcode(baseOpcode);
	return handle != kPluginHandle_Invalid ? GetInfoFromHandle(handle) : NULL;
}

const char* PluginManager::GetPluginNameFromHandle(PluginHandle handle)
{
	if (handle == 0)
		return "OBSE";
	PluginInfo* info = GetInfoFromHandle(handle);
	return info ? info->name : NULL;
}

PluginHandle PluginManager::LookupHandleFromName(const char* pluginName)
{
	if (!_stricmp("OBSE", pluginName))
		return 0;

	UInt32 idx = 1;
	for (LoadedPluginList::iterator iter = m_plugins.begin(); iter != m_plugins.end(); ++iter, idx++)
		if (iter->info.name && !_stricmp(iter->info.name, pluginName))
			return idx;

	return kPluginHandle_Invalid;
}

bool PluginManager::RegisterCommand(CommandInfo* _info)
{
	return RegisterTypedCommand(_info, kRetnType_Default);
}

bool PluginManager::RegisterTypedCommand(CommandInfo* _info, CommandReturnType retnType)
{
	ASSERT(_info);
	ASSERT_STR(s_currentLoadingPlugin, "PluginManager::RegisterCommand: called outside of plugin load");

	CommandInfo info = *_info;
	if (!info.parse)
		info.parse = Cmd_Default_Parse;
	if (!info.shortName)
		info.shortName = "";
	if (!info.helpText)
		info.helpText = "";

	_MESSAGE("RegisterCommand %s (%04X)", info.longName, g_scriptCommands.GetCurID());
	s_currentLoadingPlugin->commands.push_back(g_scriptCommands.GetCurID());
	g_scriptCommands.Add(&info, retnType, s_currentLoadingPlugin->baseOpcode);
	return true;
}

void PluginManager::SetOpcodeBase(UInt32 opcode)
{
	_MESSAGE("SetOpcodeBase %08X", opcode);

	ASSERT_STR(s_currentLoadingPlugin, "PluginManager::SetOpcodeBase: called outside of plugin load");

	if (opcode < kObseOpCodeStart)
		_ERROR("opcode base too low");

	s_currentLoadingPlugin->baseOpcode = opcode;
	g_scriptCommands.PadTo(opcode);
}

void* PluginManager::QueryInterface(UInt32 id)
{
	switch (id)
	{
	case kInterface_Serialization:	return (void*)&g_OBSESerializationInterface;
	case kInterface_StringVar:		return (void*)&g_OBSEStringVarInterface;
	case kInterface_Messaging:		return (void*)&g_OBSEMessagingInterface;
	case kInterface_ArrayVar:		return (void*)&g_OBSEArrayVarInterface;
	case kInterface_Script:			return (void*)&g_OBSEScriptInterface;
	default:
		_WARNING("unknown QueryInterface %08X", id);
		return NULL;
	}
}

PluginHandle PluginManager::GetPluginHandle(void)
{
	ASSERT_STR(s_currentPluginHandle, "A plugin has called OBSEInterface::GetPluginHandle outside of its Query/Load handlers");
	return s_currentPluginHandle;
}

const char* PluginManager::GetOblivionDir()
{
	static char s_dir[MAX_PATH];
	if (!s_dir[0])
		strcpy_s(s_dir, GetOblivionDirectory().c_str());
	return s_dir;
}

bool PluginManager::GetPluginLoaded(const char* pluginName)
{
	return pluginName && g_pluginManager.GetInfoByName(pluginName);
}

UInt32 PluginManager::GetPluginVersion(const char* pluginName)
{
	PluginInfo* plugin = pluginName ? g_pluginManager.GetInfoByName(pluginName) : NULL;
	return plugin ? plugin->version : 0;
}

// Plugin communication interface
struct PluginListener {
	PluginHandle	listener;
	OBSEMessagingInterface::EventCallback	handleMessage;
};

typedef std::vector<std::vector<PluginListener> > PluginListeners;
static PluginListeners s_pluginListeners;

bool PluginManager::RegisterListener(PluginHandle listener, const char* sender, OBSEMessagingInterface::EventCallback handler)
{
	// because this can be called while plugins are loading, gotta make sure number of plugins hasn't increased
	UInt32 numPlugins = g_pluginManager.GetNumPlugins() + 1;
	if (s_pluginListeners.size() < numPlugins)
		s_pluginListeners.resize(numPlugins + 5);	// add some extra room to avoid unnecessary re-alloc

	// handle > num plugins = invalid
	if (listener > g_pluginManager.GetNumPlugins() || !handler)
		return false;

	if (sender)
	{
		// is target loaded?
		PluginHandle target = g_pluginManager.LookupHandleFromName(sender);
		if (target == kPluginHandle_Invalid)
			return false;

		// is listener already registered?
		for (std::vector<PluginListener>::iterator iter = s_pluginListeners[target].begin(); iter != s_pluginListeners[target].end(); ++iter)
		{
			if (iter->listener == listener)
				return true;
		}

		// register new listener
		PluginListener newListener;
		newListener.handleMessage = handler;
		newListener.listener = listener;

		s_pluginListeners[target].push_back(newListener);
	}
	else
	{
		// register listener to every loaded plugin
		UInt32 idx = 0;
		for (PluginListeners::iterator iter = s_pluginListeners.begin(); iter != s_pluginListeners.end(); ++iter)
		{
			// don't add the listener to its own list
			if (idx && idx != listener)
			{
				bool skipCurrentList = false;
				for (std::vector<PluginListener>::iterator iterEx = iter->begin(); iterEx != iter->end(); ++iterEx)
				{
					if (iterEx->listener == listener)
					{
						skipCurrentList = true;
						break;
					}
				}
				if (skipCurrentList)
					continue;

				PluginListener newListener;
				newListener.handleMessage = handler;
				newListener.listener = listener;

				iter->push_back(newListener);
			}
			idx++;
		}
	}
	return true;
}

bool PluginManager::Dispatch_Message(PluginHandle sender, UInt32 messageType, void * data, UInt32 dataLen, const char* receiver)
{
	UInt32 numRespondents = 0;
	PluginHandle target = kPluginHandle_Invalid;

	if (!s_pluginListeners.size())	// no listeners yet registered
		return false;
	else if (sender >= s_pluginListeners.size())
		return false;

	if (receiver)
	{
		target = g_pluginManager.LookupHandleFromName(receiver);
		if (target == kPluginHandle_Invalid)
			return false;
	}

	const char* senderName = g_pluginManager.GetPluginNameFromHandle(sender);
	if (!senderName)
		return false;

	// s_pluginListeners can be resized during this call, iterate via index
	for (UInt32 i = 0; i < s_pluginListeners[sender].size(); i++)
	{
		PluginListener* listener = &s_pluginListeners[sender][i];

		OBSEMessagingInterface::Message msg;
		msg.data = data;
		msg.type = messageType;
		msg.sender = senderName;
		msg.dataLen = dataLen;

		if (target != kPluginHandle_Invalid)	// sending message to specific plugin
		{
			if (listener->listener == target)
			{
				listener->handleMessage(&msg);
				return true;
			}
		}
		else
		{
			listener->handleMessage(&msg);
			numRespondents++;
		}
	}

	return numRespondents ? true : false;
}

bool Cmd_IsPluginInstalled_Execute(COMMAND_ARGS)
{
	char pluginName[256];

	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &pluginName)) return true;

	result = (g_pluginManager.GetInfoByName(pluginName) != NULL) ? 1 : 0;
	if (IsConsoleMode()) Console_Print("Plugin %s  is %s", pluginName, result == 1 ? "Active" : "Not Active");
	return true;
}

bool Cmd_GetPluginVersion_Execute(COMMAND_ARGS)
{
	char pluginName[256];

	result = -1;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &pluginName)) return true;

	PluginInfo* info = g_pluginManager.GetInfoByName(pluginName);

	if (info) result = info->version;
	if (IsConsoleMode()) Console_Print("Plugin %s  version %d", pluginName, (int)result);

	return true;
}

CommandInfo kCommandInfo_IsPluginInstalled =
{
	"IsPluginInstalled", "", 0, "returns 1 if the specified plugin is installed, else 0", 0, 1, kParams_OneString,
	HANDLER(Cmd_IsPluginInstalled_Execute), Cmd_Default_Parse, NULL, 0
};

CommandInfo kCommandInfo_GetPluginVersion =
{
	"GetPluginVersion", "", 0, "returns the version of the specified plugin, or -1 if the plugin is not installed", 0, 1, kParams_OneString,
	HANDLER(Cmd_GetPluginVersion_Execute), Cmd_Default_Parse, NULL, 0
};
