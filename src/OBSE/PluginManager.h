#include "OBSE/obse_prefix.h"
// Runs the built-in extensions (PluginAPI.h) the way OBSE ran plugin DLLs.
#pragma once

#include "OBSE/PluginAPI.h"
#include <deque>
#include <vector>

enum class OperationEvent;

class PluginManager
{
public:
	PluginManager();
	~PluginManager();

	bool	Init(void);
	void	DeInit(void);
	void    LoadPortablePlugins();
    void NotifyOperations(OperationEvent event);

	PluginInfo *	GetInfoByName(const char * name);
	PluginInfo *	GetInfoFromHandle(PluginHandle handle);
	PluginInfo *	GetInfoFromBase(UInt32 baseOpcode);
	const char *	GetPluginNameFromHandle(PluginHandle handle);

	UInt32			GetNumPlugins(void);
	UInt32			GetBaseOpcode(UInt32 idx);
	PluginHandle	LookupHandleFromBaseOpcode(UInt32 baseOpcode);
	PluginHandle	LookupHandleFromName(const char* pluginName);

	static bool			RegisterCommand(CommandInfo * _info);
	static bool			RegisterTypedCommand(CommandInfo * _info, CommandReturnType retnType);
	static void			SetOpcodeBase(UInt32 opcode);
	static void *		QueryInterface(UInt32 id);
	static PluginHandle	GetPluginHandle(void);
	static const char *	GetOblivionDir();
	static bool			GetPluginLoaded(const char* pluginName);
	static UInt32		GetPluginVersion(const char* pluginName);

	static bool Dispatch_Message(PluginHandle sender, UInt32 messageType, void * data, UInt32 dataLen, const char* receiver);
	static bool	RegisterListener(PluginHandle listener, const char* sender, OBSEMessagingInterface::EventCallback handler);

private:
	struct LoadedPlugin
	{
		OBSEExtension*	extension;
		PluginInfo		info;
		UInt32			baseOpcode;
		std::vector<UInt32> commands;
	};

	// PluginInfo pointers returned to extensions must survive later registrations.
	typedef std::deque<LoadedPlugin> LoadedPluginList;

	LoadedPluginList	m_plugins;

	static LoadedPlugin		* s_currentLoadingPlugin;
	static PluginHandle		s_currentPluginHandle;
};

extern PluginManager	g_pluginManager;

extern CommandInfo kCommandInfo_IsPluginInstalled;
extern CommandInfo kCommandInfo_GetPluginVersion;
