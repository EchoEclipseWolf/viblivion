#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_InventoryRef.h"
#include "OBSE/ParamInfos.h"

#if OBLIVION

#include "OBSE/GameObjects.h"
#include "OBSE/GameExtraData.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/InventoryReference.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/Script.h"



static bool Cmd_RemoveMeIR_Execute(COMMAND_ARGS)
{
	result = 0;
	if (thisObj) {
		InventoryReference* iref = InventoryReference::GetForRefID(thisObj->GetFormID());
		if (iref) {
			TESObjectREFR* dest = NULL;
			if (ExtractArgs(PASS_EXTRACT_ARGS, &dest)) {
				if (dest) {
					result = iref->MoveToContainer(dest) ? 1.0 : 0.0;
				}
				else {
					result = iref->RemoveFromContainer() ? 1.0 : 0.0;
				}
			}
		}
	}

	return true;
}

static bool Cmd_CopyIR_Execute(COMMAND_ARGS)
{
	result = 0;
	if (thisObj) {
		InventoryReference* iref = InventoryReference::GetForRefID(thisObj->GetFormID());
		if (iref) {
			TESObjectREFR* dest = NULL;
			if (ExtractArgs(PASS_EXTRACT_ARGS, &dest) && dest) {
				result = iref->CopyToContainer(dest) ? 1.0 : 0.0;
			}
		}
	}

	return true;
}

static bool Cmd_CreateTempRef_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	TESForm* form = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &form) && form) {
		InventoryReference* iref = InventoryReference::CreateInventoryRef(NULL, InventoryReference::Data(form, 1), false);
		if (iref) {
			*refResult = iref->GetRef()->GetFormID();
		}
	}

	return true;
}

static bool Cmd_GetInvRefsForItem_Execute(COMMAND_ARGS)
{
	// array of inventory references for the base object in the calling object's inventory
	using namespace InvUtil;
	TESForm* item = NULL;
	ArrayID arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;
	if (thisObj && ExtractArgs(PASS_EXTRACT_ARGS, &item) && item) {
		double arrIndex = 0.0;
		TESContainer* cont = GetBaseContainer(thisObj);
		if (cont) {
			SInt32 baseCount = 0;
			bool isBaseItem = false;
			for (BSSimpleList<ContainerObject*>* n = BaseObjects(cont); n; n = n->GetNext()) {
				ContainerObject* obj = n->GetItem();
				if (obj && (TESForm*)obj->pObj == item) {
					isBaseItem = true;
					baseCount = obj->i_count > 0 ? obj->i_count : 0;
					break;
				}
			}
			ItemChange* ed = FindEntry(GetChanges(thisObj), item);
			if (ed) {
				baseCount += EntryCount(ed);
				if (baseCount > 0) {
					for (XList* x = EntryExtend(ed); x; x = x->GetNext()) {
						ExtraDataList* xData = x->GetItem();
						if (!xData)
							continue;
						InventoryReference* iref = InventoryReference::CreateInventoryRef(thisObj, InventoryReference::Data(item, ed, xData, isBaseItem), false);
						g_ArrayMap.SetElementFormID(arrID, arrIndex, iref->GetRef()->GetFormID());
						arrIndex += 1.0;
						baseCount -= GetCountForExtraDataList(xData);
					}
				}
				if (baseCount > 0) {
					InventoryReference* iref = InventoryReference::CreateInventoryRef(thisObj, InventoryReference::Data(item, ed, baseCount, isBaseItem), false);
					g_ArrayMap.SetElementFormID(arrID, arrIndex, iref->GetRef()->GetFormID());
					arrIndex += 1.0;
					baseCount = 0;
				}
			}
			if (baseCount > 0) {
				// base container items with no entry
				TESObjectREFR* iref = InventoryReference::CreateInventoryRefEntry(thisObj, item, baseCount, NULL);
				g_ArrayMap.SetElementFormID(arrID, arrIndex, iref->GetFormID());
				arrIndex += 1.0;
			}
		}
	}
	return true;
}

#endif

static ParamInfo kParams_OneOptionalContainerRef[1] =
{
	{ "containerRef",	kParamType_Container,	1	},
};

static ParamInfo kParams_OneContainerRef[1] =
{
	{	"containerRef",	kParamType_Container,	1	},
};

DEFINE_COMMAND(RemoveMeIR, "removes an inventory reference from its container, optionally transferring it to a different container, in much the same way as the vanilla RemoveMe command. The inventory reference becomes invalid once this command is called and should no longer be used.",
			   1, 1, kParams_OneOptionalContainerRef);
DEFINE_COMMAND(CopyIR, "copies an inventory reference to the specified container. The calling object needn't be in a container and remains valid after the command is called. If the calling object is equipped, the copy will not be equipped.",
			   1, 1, kParams_OneContainerRef);
DEFINE_COMMAND(CreateTempRef, "creates a temporary reference to the specified form. This reference does not exist in the gameworld or in a container, and remains valid for only one frame. It is mostly useful for creating a stack of one or more items to be added to a container with CopyIR",
			   0, 1, kParams_OneInventoryObject);
DEFINE_COMMAND(GetInvRefsForItem, returns an array of temp refs to objects of the specified type in the calling container,
			   1, 1, kParams_OneInventoryObject);