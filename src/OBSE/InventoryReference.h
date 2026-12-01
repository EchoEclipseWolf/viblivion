#pragma once
// InventoryReference: a temporary reference standing for one stack of items in a container.
// Valid only for the frame it was created in. EntryData is the decomp's ItemChange.

#include "OBSE/GameExtraData.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/TESContainer.h"
#include <map>
#include <queue>
#include <vector>

typedef ItemChange InvEntryData;

class InventoryReference
{
public:
	struct Data
	{
		TESForm*		type;
		InvEntryData*	entry;
		ExtraDataList*	xData;
		SInt32			count;				// stack count when xData is NULL or has no count, else -1
		bool			fromBaseContainer;	// entry extends a base container item

		Data(TESForm* t, InvEntryData* en, ExtraDataList* ex) : type(t), entry(en), xData(ex), count(-1), fromBaseContainer(false) { }
		Data(TESForm* t, InvEntryData* en, ExtraDataList* ex, bool isFromBaseContainer) : type(t), entry(en), xData(ex), count(-1), fromBaseContainer(isFromBaseContainer) { }
		Data() : type(NULL), entry(NULL), xData(NULL), count(-1), fromBaseContainer(false) { }
		Data(TESForm* t, InvEntryData* en, SInt32 c) : type(t), entry(en), xData(nullptr), count(c), fromBaseContainer(false) { }
		Data(TESForm* t, InvEntryData* en, SInt32 c, bool isFromBaseContainer) : type(t), entry(en), xData(nullptr), count(c), fromBaseContainer(isFromBaseContainer) { }
		Data(TESForm* form, SInt32 c) : type(form), entry(nullptr), xData(nullptr), count(c), fromBaseContainer(false) { }
	};

	enum DeferredActionType
	{
		Action_Equip,
		Action_Remove
	};

	class DeferredAction
	{
		DeferredActionType	type;
		Data				data;
		TESObjectREFR*		dest;
		SInt32				count;
	public:
		DeferredAction(DeferredActionType action, const Data& d, TESObjectREFR* to, SInt32 c) : type(action), data(d), dest(to), count(c) { }
		bool Execute(InventoryReference* iref);
	};

	ExtraDataList*		m_backupList;	// copy of xData when set, to detect edits made through the temp ref
	Data				m_data;
	TESObjectREFR*		m_containerRef;
	TESObjectREFR*		m_tempRef;
	bool				m_bRemoved;
	bool				m_bDoValidation;
	std::queue<DeferredAction*>	actions;

	InventoryReference(TESObjectREFR* container, bool bValidate);
	~InventoryReference();

	TESObjectREFR* GetContainer() { return m_containerRef; }
	void SetContainer(TESObjectREFR* cont) { m_containerRef = cont; }
	bool SetData(Data data);
	TESObjectREFR* GetRef() { return m_tempRef; }

	bool WriteRefDataToContainer();
	bool RemoveFromContainer();
	bool MoveToContainer(TESObjectREFR* dest);
	bool CopyToContainer(TESObjectREFR* dest);
	bool SetEquipped(bool bEquipped);
	void SetRemoved() { m_bRemoved = true; }
	void Release();
	bool Validate();
	void DoDeferredActions();
	SInt32 GetCount();
	static InventoryReference* GetForRefID(UInt32 refID);

	static InventoryReference* CreateInventoryRef(TESObjectREFR* container, InventoryReference::Data data, bool bValidate);
	static InvEntryData* CreateTempEntry(TESForm* itemForm, SInt32 countDelta, ExtraDataList* xData);
	static TESObjectREFR* CreateInventoryRefEntry(TESObjectREFR* container, TESForm* itemForm, SInt32 countDelta, ExtraDataList* xData);
	static void InvalidateByItemAndContainer(TESObjectREFR* cont, TESForm* item);
	static void ReleaseNonDeferred(TESObjectREFR* cont);
	static void Clean();				// end of frame: destroys the temp refs
	static bool HasData() { return !s_refmap.empty(); }
	static std::map<UInt32, InventoryReference*> s_refmap;
	static bool releaseNonDeferred;
};

// Inventory helpers over the decomp's InventoryChanges (OBSE's ExtraContainerChanges).
namespace InvUtil
{
	typedef BSSimpleList<ExtraDataList*> XList;
	typedef BSSimpleList<ItemChange*> EntryList;

	inline TESForm* EntryType(ItemChange* e) { return (TESForm*)e->GetContainerObject(); }
	inline SInt32 EntryCount(ItemChange* e) { return e->GetCount(); }
	inline void SetEntryCount(ItemChange* e, SInt32 c) { e->SetCountDelta(c); }
	inline XList*& EntryExtend(ItemChange* e) { return e->pExtraObjectList; }
	ItemChange* CreateEntry(SInt32 countDelta, TESForm* type);
	InventoryChanges* GetChanges(TESObjectREFR* ref);			// existing changes or NULL
	InventoryChanges* GetOrCreateChanges(TESObjectREFR* ref);
	ItemChange* FindEntry(InventoryChanges* changes, TESForm* type);
	void Cleanup(InventoryChanges* changes);					// drops NULL extra lists, splits count-only lists
	SInt32 GetCountForExtraDataList(ExtraDataList* list);
	bool IsWorn(ExtraDataList* list);
	void ClearList(ExtraDataList* list);						// removes and frees every extra
	void AddCount(ExtraDataList* list, SInt32 count);
	TESContainer* GetBaseContainer(TESObjectREFR* ref);
	BSSimpleList<ContainerObject*>* BaseObjects(TESContainer* cont);
	void ListAddHead(XList*& list, ExtraDataList* item);
	void ListRemove(XList* list, ExtraDataList* item);
	void ListAddHead(EntryList*& list, ItemChange* item);
	void ListRemove(EntryList* list, ItemChange* item);
}
