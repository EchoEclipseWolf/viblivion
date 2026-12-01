#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_Cell.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"
#include "OBSE/ScriptUtils.h"

#if OBLIVION

#include "OBSE/GameObjects.h"
#include "OBSE/GameExtraData.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/GameData.h"
#include "OBSE/ExpressionEvaluator.h"
#include "OBSE/Access.h"
#include "TESShared/ExtraDataCell.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESWaterForm.h"
#include "Oblivion/Misc/calendar.h"
#include <algorithm>

// TESObjectCELL DATA flags as OBSE names them
enum
{
	kCellFlag_Interior =			1 << 0,
	kCellFlag_HasWater =			1 << 1,
	kCellFlag_InvertFastTravel =	1 << 2,
	kCellFlag_OblivionInterior =	1 << 3,
	kCellFlag_Public =				1 << 5,
	kCellFlag_BehaveLikeExterior =	1 << 7,
};
static const UInt32 kFormFlag_CantWait = 0x00080000;

static UInt8 CellFlags(TESObjectCELL* cell) { return (UInt8)cell->GetCellFlags(); }

static void SetCellFlag(TESObjectCELL* cell, UInt8 flag, bool bSet)
{
	UInt8 flags = CellFlags(cell);
	cell->SetCellFlags((char)(bSet ? (flags | flag) : (flags & ~flag)));
}

// OBSE: exteriors always have water
static bool CellHasWater(TESObjectCELL* cell)
{
	return cell->GetInterior() ? ((CellFlags(cell) & kCellFlag_HasWater) != 0) : true;
}

static void CellSetHasWater(TESObjectCELL* cell, bool bHas)
{
	if (bHas)
		SetCellFlag(cell, kCellFlag_HasWater, true);
	else if (CellHasWater(cell)) {
		SetCellFlag(cell, kCellFlag_HasWater, false);
		cell->GetExtraDataList()->RemoveExtra(EXTRA_WATERTYPE);
		cell->GetExtraDataList()->RemoveExtra(EXTRA_WATERHEIGHT);
	}
}

static float CellGetWaterHeight(TESObjectCELL* cell)
{
	return CellHasWater(cell) ? cell->GetExtraDataList()->GetWaterHeight() : 0.0f;
}

static TESObjectCELL* PlayerCell()
{
	return pPlayer ? pPlayer->GetParentCell() : NULL;
}

static UInt32 GameHoursPassed()
{
	return appCalendar.GetDaysPassed() * 24 + appCalendar.GetHour();
}

static bool Cmd_GetCellMusicType_Execute(COMMAND_ARGS)
{
	result = 0;
	TESObjectCELL* curCell = PlayerCell();
	if (curCell)
		result = curCell->GetExtraDataList()->GetMusicType();

	return true;
}

static bool Cmd_SetCellMusicType_Execute(COMMAND_ARGS)
{
	TESObjectCELL* cell = NULL;
	UInt32 musicType = -1;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell, &musicType)) {
		if (cell && musicType < CMT_COUNT) {
			ExtraCellMusicType* xMusic = (ExtraCellMusicType*)cell->GetExtraDataList()->GetExtraData(EXTRA_CELLMUSICTYPE);
			if (xMusic)
				xMusic->cType = (char)musicType;
			else
				cell->GetExtraDataList()->AddExtra(new ExtraCellMusicType((CELL_MUSIC_TYPE)musicType));

			result = 1.0;
		}
	}

	return true;
}

static bool CellSetWaterHeight(TESObjectCELL* cell, float newHeight)
{
	if (!cell->GetInterior())
		return false;	// exterior height can't change

	if (!CellHasWater(cell))
		CellSetHasWater(cell, true);

	ExtraDataList* xList = cell->GetExtraDataList();
	ExtraWaterHeight* xHeight = (ExtraWaterHeight*)xList->GetExtraData(EXTRA_WATERHEIGHT);
	if (!xHeight) {
		if (!FloatEqual(newHeight, 0.0))
			xList->AddExtra(new ExtraWaterHeight(newHeight));
	}
	else if (FloatEqual(newHeight, 0.0))
		xList->RemoveExtra(xHeight, true);	// 0 is the default
	else
		xHeight->fWaterHeight = newHeight;

	return true;
}

static bool Cmd_SetCellWaterHeight_Execute(COMMAND_ARGS)
{
	result = 0;
	TESObjectCELL* cell = NULL;
	float newHeight = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell, &newHeight) && cell)
		result = CellSetWaterHeight(cell, newHeight) ? 1 : 0;

	return true;
}

static bool Cmd_CellHasWater_Execute(COMMAND_ARGS)
{
	result = 0;

	if(!thisObj) return true;
	TESObjectCELL* cell = thisObj->GetParentCell();
	if (!cell) return true;

	result = CellHasWater(cell) ? 1 : 0;

	return true;
}

static bool Cmd_GetCellWaterHeight_Execute(COMMAND_ARGS)
{
	result = 0;
	if(!thisObj) return true;
	TESObjectCELL* cell = thisObj->GetParentCell();
	if (!cell) return true;

	if (!CellHasWater(cell)) return true;

	result = CellGetWaterHeight(cell);
	return true;
}

static bool Cmd_GetCellDetachTime_Execute(COMMAND_ARGS)
{
	result = -1;
	TESObjectCELL* cell = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell)
	{
		ExtraDetachTime* detachTime = (ExtraDetachTime*)cell->GetExtraDataList()->GetExtraData(EXTRA_CELLDETACHTIME);
		if (detachTime)
			result = (SInt32)detachTime->iTime;
	}
	return true;
}

static bool Cmd_GetCellResetHours_Execute(COMMAND_ARGS)
{
	result = -1;
	TESObjectCELL* cell = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell)
	{
		SInt32 iHoursToRespawn = TESObjectCELL::GetHoursToRespawnCell();
		SInt32 iHoursPassed = GameHoursPassed();

		ExtraDetachTime* xDetach = (ExtraDetachTime*)cell->GetExtraDataList()->GetExtraData(EXTRA_CELLDETACHTIME);
		if (xDetach)
		{
			SInt32 detachTime = xDetach->iTime;
			if (xDetach->iTime == 0xFFFFFFFF)		// ResetInterior sets it to this for immediate respawn
				result = 0;
			else
			{
				detachTime += iHoursToRespawn;
				if (detachTime <= iHoursPassed)
					result = 0;
				else
					result = detachTime - iHoursPassed;
			}
		}
	}

	return true;
}

static bool Cmd_SetCellResetHours_Execute(COMMAND_ARGS)
{
	// specifies # of hours from now until cell reset
	result = 0;
	TESObjectCELL* cell = NULL;
	UInt32 numHours = -1;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell, &numHours) && cell && numHours != -1)
	{
		if (cell->GetInterior() && cell != PlayerCell())
		{
			SInt32 iHoursToRespawn = TESObjectCELL::GetHoursToRespawnCell();
			SInt32 iHoursPassed = GameHoursPassed();
			SInt32 detachTime = iHoursPassed + numHours - iHoursToRespawn;
			if (detachTime < iHoursPassed)
			{
				result = 1;
				cell->SetDetachTime(detachTime);
				if (IsConsoleMode())
					Console_Print("Current hours passed :%d Detach time: %d", iHoursPassed, detachTime);
			}
			else if (IsConsoleMode())
				Console_Print("Detach time %d cannot be greater than current hours passed %d", detachTime, iHoursPassed);
		}
	}

	return true;
}

static bool Cmd_GetWorldSpaceParentWorldSpace_Execute(COMMAND_ARGS)
{
	TESWorldSpace* space = NULL;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &space) && space && space->GetParentWorld())
		*refResult = space->GetParentWorld()->GetFormID();

	return true;
}

static bool Cmd_GetCellBehavesAsExterior_Execute(COMMAND_ARGS)
{
	TESObjectCELL* cell = NULL;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell)
		if (CellFlags(cell) & kCellFlag_BehaveLikeExterior)
			result = 1;

	if (IsConsoleMode())
		Console_Print("GetCellBehavesAsExterior >> %.0f", result);

	return true;
}

// lighting colors are RGBA bytes packed little-endian
static ArrayID RGBAToArray(UInt32 rgba, Script* script)
{
	ArrayID id = g_ArrayMap.Create(kDataType_Numeric, true, script->GetModIndex());
	g_ArrayMap.SetElementNumber(id, 0.0, rgba & 0xFF);
	g_ArrayMap.SetElementNumber(id, 1.0, (rgba >> 8) & 0xFF);
	g_ArrayMap.SetElementNumber(id, 2.0, (rgba >> 16) & 0xFF);
	return id;
}

static bool Cmd_GetCellLighting_Execute(COMMAND_ARGS)
{
	ArrayID arr = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
	TESObjectCELL* cell = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell && cell->GetInterior()) {
		INTERIOR_DATA* data = OBSEAccess::TESObjectCELL_GetInteriorData(cell);
		if (data) {
			g_ArrayMap.SetElementArray(arr, "ambient", RGBAToArray(data->iAmbient, scriptObj));
			g_ArrayMap.SetElementArray(arr, "directional", RGBAToArray(data->iDirectional, scriptObj));
			g_ArrayMap.SetElementArray(arr, "fog", RGBAToArray(data->iFog, scriptObj));
			g_ArrayMap.SetElementNumber(arr, "rotxy", data->iDirectionalXY);
			g_ArrayMap.SetElementNumber(arr, "rotz", data->iDirectionalZ);
			g_ArrayMap.SetElementNumber(arr, "fognear", data->fFogNear);
			g_ArrayMap.SetElementNumber(arr, "fogfar", data->fFogFar);
			g_ArrayMap.SetElementNumber(arr, "clip", data->fClipDist);
			g_ArrayMap.SetElementNumber(arr, "fade", data->fDirectionalFade);
		}
	}

	result = arr;
	return true;
}

static bool SetRGBFromArray(ArrayID arr, UInt32& outRGB)
{
	ArrayVar* var = g_ArrayMap.Get(arr);
	if (var && var->IsPacked() && var->Size() == 3) {
		double rgb[3];
		for (UInt32 i=0; i < 3; i++) {
			if (g_ArrayMap.GetElementNumber(arr, i, &rgb[i])) {
				rgb[i] = (std::min)((std::max)(0.0, rgb[i]), 255.0);
			}
			else {
				return false;
			}
		}
		// alpha cleared
		outRGB = (UInt32)(UInt8)rgb[0] | ((UInt32)(UInt8)rgb[1] << 8) | ((UInt32)(UInt8)rgb[2] << 16);
		return true;
	}

	return false;
}

static bool Cmd_SetCellLighting_Execute(COMMAND_ARGS)
{
	result = 0.0;
	ExpressionEvaluator eval(PASS_COMMAND_ARGS);
	if (eval.ExtractArgs() && eval.NumArgs() == 2) {
		TESObjectCELL* cell = OBLIVION_CAST(eval.Arg(0)->GetTESForm(), TESForm, TESObjectCELL);
		ArrayID data = eval.Arg(1)->GetArray();
		INTERIOR_DATA* lighting = cell ? OBSEAccess::TESObjectCELL_GetInteriorData(cell) : NULL;
		if (cell && data && cell->GetInterior() && lighting && g_ArrayMap.GetKeyType(data) == kDataType_String) {
			ArrayID arr;
			double num;

			if (g_ArrayMap.GetElementArray(data, "ambient", &arr)) {
				SetRGBFromArray(arr, lighting->iAmbient);
			}
			if (g_ArrayMap.GetElementArray(data, "directional", &arr)) {
				SetRGBFromArray(arr, lighting->iDirectional);
			}
			if (g_ArrayMap.GetElementArray(data, "fog", &arr)) {
				SetRGBFromArray(arr, lighting->iFog);
			}
			if (g_ArrayMap.GetElementNumber(data, "rotxy", &num)) {
				// ###TODO: limits
				lighting->iDirectionalXY = num;
			}
			if (g_ArrayMap.GetElementNumber(data, "rotz", &num)) {
				// ###TODO: limits
				lighting->iDirectionalZ = num;
			}
			if (g_ArrayMap.GetElementNumber(data, "fognear", &num)) {
				lighting->fFogNear = num;
			}
			if (g_ArrayMap.GetElementNumber(data, "fogfar", &num)) {
				lighting->fFogFar = num;
			}
			if (g_ArrayMap.GetElementNumber(data, "clip", &num)) {
				lighting->fClipDist = num;
			}
			if (g_ArrayMap.GetElementNumber(data, "fade", &num)) {
				lighting->fDirectionalFade = num;
			}

			result = 1.0;
		}
	}

	return true;
}

static bool Cmd_GetCellClimate_Execute(COMMAND_ARGS)
{
	TESObjectCELL* cell = PlayerCell();
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell) {
		TESClimate* climate = cell->GetExtraDataList()->GetClimate();
		if (climate) {
			*refResult = climate->GetFormID();
		}
	}

	return true;
}

static bool Cmd_SetCellClimate_Execute(COMMAND_ARGS)
{
	result = 0.0;

	ExpressionEvaluator eval(PASS_COMMAND_ARGS);
	if (eval.ExtractArgs() && eval.NumArgs() == 2) {
		TESObjectCELL* cell = OBLIVION_CAST(eval.Arg(0)->GetTESForm(), TESForm, TESObjectCELL);
		TESClimate* clim = OBLIVION_CAST(eval.Arg(1)->GetTESForm(), TESForm, TESClimate);
		if (clim && cell) {
			if (cell->GetInterior() && cell != PlayerCell()) {
				cell->GetExtraDataList()->SetClimate(clim);
				result = 1.0;
			}
		}
	}

	return true;
}

static bool Cmd_SetCellBehavesAsExterior_Execute(COMMAND_ARGS)
{
	TESObjectCELL* cell = NULL;
	UInt32 bSet = 0;
	result = 0.0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell, &bSet) && cell) {
		if (cell->GetInterior() && cell != PlayerCell()) {
			SetCellFlag(cell, kCellFlag_BehaveLikeExterior, bSet ? true : false);
			result = 1.0;
		}
	}

	return true;
}

static bool Cmd_SetCellHasWater_Execute(COMMAND_ARGS)
{
	TESObjectCELL* cell = NULL;
	UInt32 bHas = 0;
	result = 0.0;

	if (ExtractArgs(PASS_EXTRACT_ARGS,&cell, &bHas) && cell) {
		if (cell->GetInterior() && cell != PlayerCell()) {
			CellSetHasWater(cell, bHas ? true : false);
			result = 1.0;
		}
	}

	return true;
}

static bool Cmd_SetCellIsPublic_Execute(COMMAND_ARGS)
{
	TESObjectCELL* cell = NULL;
	UInt32 bPublic = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell, &bPublic) && cell) {
		if (cell->GetInterior())
			SetCellFlag(cell, kCellFlag_Public, bPublic ? true : false);
	}

	return true;
}

static bool Cmd_IsCellPublic_Execute(COMMAND_ARGS)
{
	TESObjectCELL* cell = NULL;
	result = 0.0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell) {
		if (cell->GetInterior() && (CellFlags(cell) & kCellFlag_Public)) {
			result = 1.0;
		}
	}

	return true;
}

static bool Cmd_GetTerrainHeight_Execute(COMMAND_ARGS)
{
	float pos[3] = { 0.0, 0.0, 0.0 };
	result = 0.0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &pos[0], &pos[1])) {
		float height = 0.0;
		if (tes && tes->GetLandHeight(NiPoint3(pos[0], pos[1], pos[2]), height)) {
			result = height;
		}
	}

	return true;
}

static bool Cmd_IsOblivionInterior_Execute(COMMAND_ARGS)
{
	TESObjectCELL* cell = NULL;
	result = 0.0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell) {
		if (cell->GetInterior() && (CellFlags(cell) & kCellFlag_OblivionInterior)) {
			result = 1.0;
		}
	}

	return true;
}

static bool Cmd_IsOblivionWorld_Execute(COMMAND_ARGS)
{
	TESWorldSpace* world = NULL;
	result = 0.0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &world) && world) {
		if (world->GetOblivion()) {
			result = 1.0;
		}
	}

	return true;
}

static bool Cmd_CanFastTravelFromWorld_Execute(COMMAND_ARGS)
{
	TESWorldSpace* world = NULL;
	result = 0.0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &world) && world && !world->CantTravelFrom()) {
		result = 1.0;
	}

	return true;
}

static bool Cmd_IsInvertFastTravel_Execute(COMMAND_ARGS)
{
    TESObjectCELL* cell = NULL;
    result = 0.0;

    if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell) {
        if (CellFlags(cell) & kCellFlag_InvertFastTravel) {
            result = 1.0;
        }
    }

    return true;
}

static bool Cmd_SetInvertFastTravel_Execute(COMMAND_ARGS)
{
    TESObjectCELL* cell = NULL;
    UInt32 act = 0;
    result = 0.0;

    if (ExtractArgs(PASS_EXTRACT_ARGS, &cell, &act) && cell) {
        SetCellFlag(cell, kCellFlag_InvertFastTravel, act ? true : false);
        result = 1.0;
    }

    return true;
}

static bool Cmd_IsCantWait_Execute(COMMAND_ARGS)
{
    TESObjectCELL* cell = NULL;
    result = 0.0;

    if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell) {
        if (cell->GetFormFlags() & kFormFlag_CantWait) {
            result = 1.0;
        }
    }

    return true;
}

static bool Cmd_SetCantWait_Execute(COMMAND_ARGS)
{
    TESObjectCELL* cell = NULL;
    UInt32 act = 0;
    result = 0.0;

    if (ExtractArgs(PASS_EXTRACT_ARGS, &cell, &act) && cell) {
        UInt32 flags = cell->GetFormFlags();
        cell->SetFormFlags(act ? (flags | kFormFlag_CantWait) : (flags & ~kFormFlag_CantWait));
        result = 1.0;
    }

    return true;
}

static bool Cmd_SetCanFastTravelFromWorld_Execute(COMMAND_ARGS)
{
	TESWorldSpace* world = NULL;
	UInt32 bCanTravel = -1;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &world, &bCanTravel) && world) {
		UInt8& flags = OBSEAccess::TESWorldSpace_cFlags(world);
		if (bCanTravel)
			flags &= ~2;	// no fast travel
		else
			flags |= 2;
	}

	return true;
}

static bool Cmd_GetCellWaterType_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	TESObjectCELL* cell = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell) {
		TESWaterForm* water = CellHasWater(cell) ? cell->GetExtraDataList()->GetWaterType() : NULL;
		if (water) {
			*refResult = water->GetFormID();
		}
	}

	return true;
}

static bool Cmd_SetCellWaterType_Execute(COMMAND_ARGS)
{
	TESObjectCELL* cell = NULL;
	TESForm* waterForm = NULL;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &cell, &waterForm) && cell && waterForm) {
		TESWaterForm* water = OBLIVION_CAST(waterForm, TESForm, TESWaterForm);
		if (water && cell->GetInterior()) {
			if (!CellHasWater(cell))
				CellSetHasWater(cell, true);
			cell->GetExtraDataList()->SetWaterType(water);
		}
	}

	return true;
}

static bool Cmd_GetCellNorthRotation_Execute(COMMAND_ARGS)
{
	// negative because ExtraNorthRotation is negative of north marker ref's Z rotation
	// easier for scripts to deal with rotation as defined in editor
	const double mult = -180.0/3.14159265358979;

	TESObjectCELL* cell = NULL;
	result = 0.0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &cell) && cell) {
		ExtraNorthRotation* rot = (ExtraNorthRotation*)cell->GetExtraDataList()->GetExtraData(EXTRA_NORTHROTATION);
		if (rot) {
			// radians -> degrees
			result = rot->fNorthRot * mult;
		}
	}

	return true;
}

#endif

CommandInfo kCommandInfo_GetCellMusicType =
{
	"GetCellMusicType", "GetMusicType", 0,
	"returns the music type associated with the player's current cell",
	0, 0, NULL,
	HANDLER(Cmd_GetCellMusicType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetWaterHeight[] =
{
	{	"cell",		kParamType_Cell,	0	},
	{	"height",	kParamType_Float,	0	},
};

DEFINE_COMMAND(SetCellWaterHeight, changes the height of water in a cell, 0, 2, kParams_SetWaterHeight);

CommandInfo kCommandInfo_ParentCellHasWater =
{
	"ParentCellHasWater",
	"HasWater",
	0,
	"returns whether the cell has water",
	1,
	0,
	NULL,
	HANDLER(Cmd_CellHasWater_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetParentCellWaterHeight =
{
	"GetParentCellWaterHeight",
	"GetWaterHeight",
	0,
	"returns the height of the cell's water",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetCellWaterHeight_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneCell[1] =
{
	{	"cell",	kParamType_Cell,	0	},
};

static ParamInfo kParams_OneCellOneInt[2] =
{
	{	"cell",	kParamType_Cell,	0	},
	{	"int",	kParamType_Integer,	0	},
};

DEFINE_COMMAND(GetCellDetachTime, returns the cell detach time, 0, 1, kParams_OneCell);
DEFINE_COMMAND(GetCellResetHours, returns the number of hours until a cell resets, 0, 1, kParams_OneCell);
DEFINE_COMMAND(SetCellResetHours, sets the number of hours until a cell resets, 0, 2, kParams_OneCellOneInt);

DEFINE_CMD_ALT(GetWorldSpaceParentWorldSpace, GetWorldParentWorld, returns a worldspaces parent worldspace, 0, kParams_OneWorldSpace);
DEFINE_COMMAND(GetCellBehavesAsExterior, returns 1 if the cell is flagged as behaving as an exterior, 0, 1, kParams_OneCell);

DEFINE_COMMAND(GetCellLighting, returns the lighting data for an interior cell, 0, 1, kParams_OneCell);

static ParamInfo kOBSEParams_SetCellLighting[2] =
{
	{	"cell", kOBSEParamType_Form, 0 },
	{	"data", kOBSEParamType_Array, 0 },
};

CommandInfo kCommandInfo_SetCellLighting =
{
	"SetCellLighting", "", 0,
	"sets the lighting data for an interior cell",
	0, 2, kOBSEParams_SetCellLighting,
	HANDLER(Cmd_SetCellLighting_Execute),
	Cmd_Expression_Parse,
	NULL, 0
};

static ParamInfo kOBSEParams_SetCellClimate[2] =
{
	{	"cell",		kOBSEParamType_Form,	0	},
	{	"climate",	kOBSEParamType_Form,	0	},
};

DEFINE_COMMAND(GetCellClimate, returns the climate for the interior cell, 0, 1, kParams_OneCell);
DEFINE_COMMAND(SetCellBehavesAsExterior, sets the flag for the cell, 0, 2, kParams_OneCellOneInt);
DEFINE_COMMAND(SetCellHasWater, sets the flag for the cell, 0, 2, kParams_OneCellOneInt);

CommandInfo kCommandInfo_SetCellClimate = {
	"SetCellClimate", "", 0,
	"sets the climate for the interior cell",
	0, 2, kOBSEParams_SetCellClimate,
	HANDLER(Cmd_SetCellClimate_Execute),
	Cmd_Expression_Parse,
	NULL, 0
};

DEFINE_COMMAND(SetCellIsPublic, sets the public flag, 0, 2, kParams_OneCellOneInt);
DEFINE_COMMAND(IsCellPublic, returns true if the cell is public, 0, 1, kParams_OneCell);

static ParamInfo kParams_GetTerrainHeight[2] =
{
	{	"x",	kParamType_Float,	0	},
	{	"y",	kParamType_Float,	0	},
};

DEFINE_COMMAND(GetTerrainHeight, returns height of terrain at specified x and y position, 0, 2, kParams_GetTerrainHeight);

DEFINE_COMMAND(IsOblivionInterior, returns 1 if the cell is an oblivion interior, 0, 1, kParams_OneCell);
DEFINE_COMMAND(IsOblivionWorld, returns 1 if the worldspace is in Oblivion, 0, 1, kParams_OneWorldSpace);
DEFINE_COMMAND(CanFastTravelFromWorld, returns 1 if the player can fast travel from the world space, 0, 1, kParams_OneWorldSpace);

static ParamInfo kParams_OneWorld_OneInt[2] =
{
	{	"worldspace",	kParamType_WorldSpace,	0	},
	{	"int",			kParamType_Integer,		0	},
};

DEFINE_COMMAND(SetCanFastTravelFromWorld, enables or disables fast travel from the world space, 0, 2, kParams_OneWorld_OneInt);

DEFINE_COMMAND(GetCellWaterType, returns the cells water type, 0, 1, kParams_OneCell);

static ParamInfo kParams_OneCell_OneInventoryObject[2] =
{
	{ "cell",	kParamType_Cell,			0	},
	{ "form",	kParamType_InventoryObject,	0	},
};

DEFINE_COMMAND(SetCellWaterType, sets the cell water type, 0, 2, kParams_OneCell_OneInventoryObject);
DEFINE_COMMAND(GetCellNorthRotation, returns the rotation of the north marker for the specified cell, 0, 1, kParams_OneCell);

DEFINE_COMMAND(SetCellMusicType, sets the music type for a cell, 0, 2, kParams_OneCellOneInt);

DEFINE_COMMAND(SetInvertFastTravel, sets the InvertFastTravel flag, 0, 2, kParams_OneCellOneInt);
DEFINE_COMMAND(IsInvertFastTravel, returns true if the cell has InvertFastTravel flag, 0, 1, kParams_OneCell);

DEFINE_COMMAND(SetCantWait, sets the CantWait flag, 0, 2, kParams_OneCellOneInt);
DEFINE_COMMAND(IsCantWait, returns true if the cell has CantWait flag, 0, 1, kParams_OneCell);
