#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_Weather.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"


#if OBLIVION
#include "OBSE/GameObjects.h"
#include "OBSE/GameForms.h"
#include "OBSE/Utilities.h"
#include "OBSE/GameAPI.h"
#include "OBSE/Access.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESWeather.h"
#include "TESShared/Sky/Sky.h"

// OBSE's names for TESWeather data
enum
{
	kHDR_Last = TESWeather::HDR_COUNT - 1,
	kColor_Lightning = TESWeather::NUM_TYPES,
	kColor_Last = kColor_Lightning,
	kTime_Night = TESWeather::NIGHT,

	kType_Rainy = 3,
	kType_Snow = 4,
};

static bool Cmd_GetWeatherInfo_Execute(COMMAND_ARGS)
{
	result = 0;
	TESWeather* weather = NULL;
	ExtractArgs(PASS_EXTRACT_ARGS, &weather);
	return true;
}

static bool Cmd_GetCurrentWeatherID_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	Sky* sky = Sky::GetInstance();
	if (!sky) return true;

	TESWeather* weather = sky->GetCurrentWeather();

	if (weather) {
		*refResult = weather->GetFormID();
	}

	return true;
}

static bool Cmd_GetCurrentClimateID_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	Sky* sky = Sky::GetInstance();
	if (!sky) return true;

	TESClimate* climate = sky->GetCurrentClimate();

	if (climate) {
		*refResult = climate->GetFormID();
	}

	return true;
}

static bool Cmd_SetCurrentClimate_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	TESForm* form = NULL;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	TESClimate* climate = dynamic_cast<TESClimate*>((TESForm*)(form));
	if (!climate) return true;

	Sky* sky = Sky::GetInstance();
	if (!sky) return true;

	TESClimate* oldClimate = sky->GetCurrentClimate();
	if (oldClimate) {
		*refResult = oldClimate->GetFormID();
	}

	// forced: picks new random weather etc
	sky->SetCurrentClimate(climate, true);
	return true;
}

static bool Cmd_SetWorldspaceClimate_Execute(COMMAND_ARGS)
{
	UInt32			* refResult = (UInt32*)&result;
	TESWorldSpace	* worldspace = NULL;
	TESClimate		* climate = NULL;

	result = 0;

	if(!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &worldspace, &climate)) return true;
	if(!worldspace) return true;

	UInt32			loopCheck = 0;

	while(worldspace->GetParentWorld())
	{
		worldspace = worldspace->GetParentWorld();

		// paranoia because this might loop forever
		loopCheck++;
		if(loopCheck >= 100)
			break;
	}

	TESClimate*& wsClimate = OBSEAccess::TESWorldSpace_pClimate(worldspace);
	if(wsClimate)
		*refResult = wsClimate->GetFormID();

	wsClimate = climate;

	return true;
}

static bool Cmd_RefreshCurrentClimate_Execute(COMMAND_ARGS)
{
	Sky* sky = Sky::GetInstance();
	if (!sky) return true;
	sky->SetCurrentClimate(sky->GetCurrentClimate(), true);
	return true;
}

enum {
	kClimate_SunriseBegin,
	kClimate_SunriseEnd,
	kClimate_SunsetBegin,
	kClimate_SunsetEnd,
	kClimate_MoonPhaseLength,
	kClimate_HasMasser,
	kClimate_HasSecunda,
	kClimate_Volatility,
};

// TESClimate::ucData: sunrise/sunset begin/end in 10 minute steps, volatility, moon info
enum {
	kClimateData_Volatility = 4,
	kClimateData_Moons = 5,

	kMoons_Masser = 0x80,
	kMoons_Secunda = 0x40,
	kMoons_PhaseLengthMask = 0x3F,
};

static bool GetClimateValue_Execute(COMMAND_ARGS, UInt32 whichVal)
{
	result = 0;
	TESForm* form = NULL;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	TESClimate* climate = dynamic_cast<TESClimate*>((TESForm*)(form));
	if (!climate) return true;

	UInt8* data = OBSEAccess::TESClimate_ucData(climate);
	switch (whichVal) {
		case kClimate_SunriseBegin:
		case kClimate_SunriseEnd:
		case kClimate_SunsetBegin:
		case kClimate_SunsetEnd:
			result = data[whichVal];
			break;
		case kClimate_MoonPhaseLength:
			result = data[kClimateData_Moons] & kMoons_PhaseLengthMask;
			break;
		case kClimate_HasMasser:
			result = (data[kClimateData_Moons] & kMoons_Masser) ? 1 : 0;
			break;
		case kClimate_HasSecunda:
			result = (data[kClimateData_Moons] & kMoons_Secunda) ? 1 : 0;
			break;
	}
	return true;
}

static bool Cmd_GetClimateSunriseBegin_Execute(COMMAND_ARGS)
{
	return GetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_SunriseBegin);
}

static bool Cmd_GetClimateSunriseEnd_Execute(COMMAND_ARGS)
{
	return GetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_SunriseEnd);
}

static bool Cmd_GetClimateSunsetBegin_Execute(COMMAND_ARGS)
{
	return GetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_SunsetBegin);
}

static bool Cmd_GetClimateSunsetEnd_Execute(COMMAND_ARGS)
{
	return GetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_SunsetEnd);
}

static bool Cmd_GetClimateMoonPhaseLength_Execute(COMMAND_ARGS)
{
	return GetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_MoonPhaseLength);
}

static bool Cmd_GetClimateHasMasser_Execute(COMMAND_ARGS)
{
	return GetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_HasMasser);
}

static bool Cmd_GetClimateHasSecunda_Execute(COMMAND_ARGS)
{
	return GetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_HasSecunda);
}

static bool Cmd_GetClimateVolatility_Execute(COMMAND_ARGS)
{
	return GetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_Volatility);
}

static bool SetClimateValue_Execute(COMMAND_ARGS, UInt32 whichVal)
{
	result = 0;
	UInt32 intVal = 0;
	TESForm* form = NULL;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &intVal, &form);
	TESClimate* climate = dynamic_cast<TESClimate*>((TESForm*)(form));
	if (!climate) return true;
	UInt8 nuVal = (UInt8)intVal;

	// sunrise/sunset times must stay ordered
	UInt8* data = OBSEAccess::TESClimate_ucData(climate);
	UInt8& moons = data[kClimateData_Moons];
	switch (whichVal) {
		case kClimate_SunriseBegin:
			if (nuVal < data[kClimate_SunriseEnd])
				data[kClimate_SunriseBegin] = nuVal;
			break;
		case kClimate_SunriseEnd:
			if (nuVal > data[kClimate_SunriseBegin] && nuVal < data[kClimate_SunsetBegin])
				data[kClimate_SunriseEnd] = nuVal;
			break;
		case kClimate_SunsetBegin:
			if (nuVal > data[kClimate_SunriseEnd] && nuVal < data[kClimate_SunsetEnd])
				data[kClimate_SunsetBegin] = nuVal;
			break;
		case kClimate_SunsetEnd:
			if (nuVal > data[kClimate_SunsetBegin])
				data[kClimate_SunsetEnd] = nuVal;
			break;
		case kClimate_MoonPhaseLength:
			moons = (moons & ~kMoons_PhaseLengthMask) | (nuVal & kMoons_PhaseLengthMask);
			break;
		case kClimate_HasMasser:
			moons = (nuVal != 0) ? (moons | kMoons_Masser) : (moons & ~kMoons_Masser);
			break;
		case kClimate_HasSecunda:
			moons = (nuVal != 0) ? (moons | kMoons_Secunda) : (moons & ~kMoons_Secunda);
			break;
		case kClimate_Volatility:
			data[kClimateData_Volatility] = nuVal;
			break;
	}
	return true;
}

static bool Cmd_SetClimateSunriseBegin_Execute(COMMAND_ARGS)
{
	return SetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_SunriseBegin);
}

static bool Cmd_SetClimateSunriseEnd_Execute(COMMAND_ARGS)
{
	return SetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_SunriseEnd);
}

static bool Cmd_SetClimateSunsetBegin_Execute(COMMAND_ARGS)
{
	return SetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_SunsetBegin);
}

static bool Cmd_SetClimateSunsetEnd_Execute(COMMAND_ARGS)
{
	return SetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_SunsetEnd);
}

static bool Cmd_SetClimateMoonPhaseLength_Execute(COMMAND_ARGS)
{
	return SetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_MoonPhaseLength);
}

static bool Cmd_SetClimateHasMasser_Execute(COMMAND_ARGS)
{
	return SetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_HasMasser);
}

static bool Cmd_SetClimateHasSecunda_Execute(COMMAND_ARGS)
{
	return SetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_HasSecunda);
}

static bool Cmd_SetClimateVolatility_Execute(COMMAND_ARGS)
{
	return SetClimateValue_Execute(PASS_COMMAND_ARGS, kClimate_Volatility);
}

enum {
	kWeather_WindSpeed,
	kWeather_CloudSpeedLower,
	kWeather_CloudSpeedUpper,
	kWeather_TransDelta,
	kWeather_SunGlare,
	kWeather_SunDamage,
	kWeather_FogDayNear,
	kWeather_FogDayFar,
	kWeather_FogNightNear,
	kWeather_FogNightFar,
	kWeather_PrecipType,
	kWeather_LightningFrequency,
	kWeather_LightningColorRed,
	kWeather_LightningColorGreen,
	kWeather_LightningColorBlue,
};

// byte in TESWeather::ucWeatherData, or -1
static SInt32 WeatherDataIndex(UInt32 which)
{
	switch (which) {
		case kWeather_WindSpeed:			return TESWeather::WD_WIND_SPEED;
		case kWeather_CloudSpeedLower:		return TESWeather::WD_CLOUD_SPEED_LL;
		case kWeather_CloudSpeedUpper:		return TESWeather::WD_CLOUD_SPEED_UL;
		case kWeather_TransDelta:			return TESWeather::WD_TRANS_DELTA;
		case kWeather_SunGlare:				return TESWeather::WD_SUN_GLARE;
		case kWeather_SunDamage:			return TESWeather::WD_SUN_DAMAGE;
		case kWeather_PrecipType:			return TESWeather::WD_FLAGS;
		case kWeather_LightningFrequency:	return TESWeather::WD_THUNDER_FREQ;
		case kWeather_LightningColorRed:	return TESWeather::WD_LIGHTNING_R;
		case kWeather_LightningColorGreen:	return TESWeather::WD_LIGHTNING_G;
		case kWeather_LightningColorBlue:	return TESWeather::WD_LIGHTNING_B;
		default:							return -1;
	}
}

// index in TESWeather::fFogData, or -1
static SInt32 WeatherFogIndex(UInt32 which)
{
	switch (which) {
		case kWeather_FogDayNear:		return TESWeather::NEAR_DIST_DAY;
		case kWeather_FogDayFar:		return TESWeather::FAR_DIST_DAY;
		case kWeather_FogNightNear:		return TESWeather::NEAR_DIST_NIGHT;
		case kWeather_FogNightFar:		return TESWeather::FAR_DIST_NIGHT;
		default:						return -1;
	}
}

static bool GetWeatherValue_Execute(COMMAND_ARGS, UInt32 whichValue)
{
	result = 0;
	TESWeather* weather = NULL;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &weather);
	if (!weather) return true;

	UInt8* data = OBSEAccess::TESWeather_ucWeatherData(weather);
	SInt32 fog = WeatherFogIndex(whichValue);
	switch(whichValue) {
		case kWeather_WindSpeed:
		case kWeather_CloudSpeedLower:
		case kWeather_CloudSpeedUpper:
		case kWeather_TransDelta:
		case kWeather_SunGlare:
		case kWeather_SunDamage:
			result = (data[WeatherDataIndex(whichValue)]/255.0);
			break;
		case kWeather_PrecipType:
		case kWeather_LightningFrequency:
		case kWeather_LightningColorRed:
		case kWeather_LightningColorGreen:
		case kWeather_LightningColorBlue:
			result = data[WeatherDataIndex(whichValue)];
			break;
		default:
			if (fog >= 0)
				result = OBSEAccess::TESWeather_fFogData(weather)[fog];
			break;
	}
	return true;
}

static bool Cmd_GetWeatherWindSpeed_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_WindSpeed);
}

static bool Cmd_GetWeatherCloudSpeedLower_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_CloudSpeedLower);
}

static bool Cmd_GetWeatherCloudSpeedUpper_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_CloudSpeedUpper);
}

static bool Cmd_GetWeatherTransDelta_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_TransDelta);
}

static bool Cmd_GetWeatherSunGlare_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_SunGlare);
}

static bool Cmd_GetWeatherSunDamage_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_SunDamage);
}

static bool Cmd_GetWeatherFogDayNear_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_FogDayNear);
}

static bool Cmd_GetWeatherFogDayFar_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_FogDayFar);
}

static bool Cmd_GetWeatherFogNightNear_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_FogNightNear);
}

static bool Cmd_GetWeatherFogNightFar_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_FogNightFar);
}

static bool Cmd_GetWeatherPrecipitationType_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_PrecipType);
}

static bool Cmd_GetWeatherLightningFrequency_Execute(COMMAND_ARGS)
{
	return GetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_LightningFrequency);
}

static bool Cmd_GetWeatherHDRValue_Execute(COMMAND_ARGS)
{
	result = 0;

	UInt32 whichValue;
	TESWeather* weather = NULL;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &whichValue, &weather);
	if (!weather) return true;
	if (whichValue > kHDR_Last) return true;

	result = OBSEAccess::TESWeather_fHDRData(weather)[whichValue];
	return true;
}

static bool Cmd_SetWeatherHDRValue_Execute(COMMAND_ARGS)
{
	result = 0;

	float floatVal = 0.0;
	UInt32 whichValue = 0;
	TESWeather* weather = NULL;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &floatVal, &whichValue, &weather);
	if (!weather) return true;
	if (whichValue > kHDR_Last) return true;

	// returns the old value
	float& hdr = OBSEAccess::TESWeather_fHDRData(weather)[whichValue];
	result = hdr;
	hdr = floatVal;
	return true;
}

// a weather color as RGBA bytes: the colors are packed UInt32s, lightning is three data bytes
static UInt8* WeatherColor(TESWeather* weather, UInt32 whichColor, UInt32 time)
{
	if (whichColor == kColor_Lightning)
		return &OBSEAccess::TESWeather_ucWeatherData(weather)[TESWeather::WD_LIGHTNING_R];
	return (UInt8*)&OBSEAccess::TESWeather_uiColorData(weather)[whichColor][time];
}

static bool Cmd_GetWeatherColor_Execute(COMMAND_ARGS)
{
	result = 0;

	UInt32 rgb = 0; // red = 0, green = 1, blue = 0
	UInt32 whichColor = 0;
	TESWeather* weather = NULL;
	UInt32 time = 0; // sunrise = 0, day = 1, sunset = 2, night = 3

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &rgb, &whichColor, &weather, &time);
	if (!weather) return true;
	if (whichColor > kColor_Last) return true;
	if (time > kTime_Night) return true;
	if (rgb > 2) return true;

	result = WeatherColor(weather, whichColor, time)[rgb];
	return true;
}

static bool Cmd_SetWeatherColor_Execute(COMMAND_ARGS)
{
	result = 0;

	UInt32 red = 0;
	UInt32 green = 0;
	UInt32 blue = 0;
	UInt32 whichColor = 0;
	TESWeather* weather = NULL;
	UInt32 time = 0;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &red, &green, &blue, &whichColor, &weather, &time);
	if (!weather) return true;
	if (whichColor > kColor_Last) return true;
	if (time > kTime_Night) return true;

	if (red > 255) red = 255;
	if (green > 255) green = 255;
	if (blue > 255) blue = 255;

	UInt8* rgba = WeatherColor(weather, whichColor, time);
	rgba[0] = red;
	rgba[1] = green;
	rgba[2] = blue;
	return true;
}

static bool SetWeatherValue_Execute(COMMAND_ARGS, UInt32 which)
{
	result = 0;

	TESWeather* weather = NULL;
	UInt32 intVal = 0;
	float floatVal = 0.0;

	switch(which) {
		// extract float and convert to int <= 255
		case kWeather_WindSpeed:
		case kWeather_CloudSpeedLower:
		case kWeather_CloudSpeedUpper:
		case kWeather_TransDelta:
		case kWeather_SunGlare:
		case kWeather_SunDamage: {
			ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &floatVal, &weather);
			intVal = (floatVal * 255.0);
			break;
		}

		// extract float
		case kWeather_FogDayNear:
		case kWeather_FogDayFar:
		case kWeather_FogNightNear:
		case kWeather_FogNightFar: {
			ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &floatVal, &weather);
			break;
		}

	   // extract int
		case kWeather_LightningFrequency:
		case kWeather_PrecipType: {
			ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &intVal, &weather);
			break;
		}
		default:
			break;
	}

	if (!weather) return true;

	UInt8* data = OBSEAccess::TESWeather_ucWeatherData(weather);
	switch(which) {
		case kWeather_WindSpeed:
		case kWeather_CloudSpeedLower:
		case kWeather_CloudSpeedUpper:
		case kWeather_TransDelta:
		case kWeather_SunGlare:
		case kWeather_SunDamage:
			data[WeatherDataIndex(which)] = (UInt8)intVal;
			break;
		case kWeather_FogDayNear:
		case kWeather_FogDayFar:
		case kWeather_FogNightNear:
		case kWeather_FogNightFar:
			OBSEAccess::TESWeather_fFogData(weather)[WeatherFogIndex(which)] = floatVal;
			break;
		case kWeather_LightningFrequency:
			if (intVal > 255) intVal = 255;
			if (intVal == 0) intVal = 1; // crashes if intVal == 0;
			data[TESWeather::WD_THUNDER_FREQ] = (UInt8)intVal;
			break;
	}
	return true;

}

static bool Cmd_SetWeatherLightningFrequency_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_LightningFrequency);
}

static bool Cmd_SetWeatherWindSpeed_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_WindSpeed);
}

static bool Cmd_SetWeatherCloudSpeedLower_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_CloudSpeedLower);
}

static bool Cmd_SetWeatherCloudSpeedUpper_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_CloudSpeedUpper);
}

static bool Cmd_SetWeatherTransDelta_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_TransDelta);
}

static bool Cmd_SetWeatherSunGlare_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_SunGlare);
}

static bool Cmd_SetWeatherSunDamage_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_SunDamage);
}

static bool Cmd_SetWeatherFogDayNear_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_FogDayNear);
}

static bool Cmd_SetWeatherFogDayFar_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_FogDayFar);
}

static bool Cmd_SetWeatherFogNightNear_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_FogNightNear);
}

static bool Cmd_SetWeatherFogNightFar_Execute(COMMAND_ARGS)
{
	return SetWeatherValue_Execute(PASS_COMMAND_ARGS, kWeather_FogNightFar);
}

static bool Cmd_GetWeatherClassification_Execute(COMMAND_ARGS)
{
	TESWeather* weather = NULL;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &weather) && weather)
	{
		UInt8 precipType = OBSEAccess::TESWeather_ucWeatherData(weather)[TESWeather::WD_FLAGS];
		switch (precipType)
		{
		case kType_Rainy:
			result = 3;
			break;
		case kType_Snow:
			result = 4;
			break;
		default:
			result = precipType;
		}
	}

	return true;
}

static bool Cmd_GetWeatherOverride_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	Sky* sky = Sky::GetInstance();
	if (sky && OBSEAccess::Sky_pOverrideWeather(sky)) {
		*refResult = OBSEAccess::Sky_pOverrideWeather(sky)->GetFormID();
	}

	return true;
}

#endif

CommandInfo kCommandInfo_GetCurrentWeatherID =
{
	"GetCurrentWeatherID",
	"",
	0,
	"returns the form ID of the current weather",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetCurrentWeatherID_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCurrentClimateID =
{
	"GetCurrentClimateID",
	"",
	0,
	"returns the form ID of the current climate",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetCurrentClimateID_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};


static ParamInfo kParams_OneWeatherType[] =
{
	{	"weather",	kParamType_WeatherID,	0 },
};

CommandInfo kCommandInfo_GetWeatherInfo =
{
	"GetWeatherInfo",
	"",
	0,
	"returns weather info",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherInfo_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneClimateType[] =
{
	{	"climate",	kParamType_Climate,	0 },
};


CommandInfo kCommandInfo_GetClimateSunriseBegin =
{
	"GetClimateSunriseBegin",
	"GetSunriseBegin",
	0,
	"returns the sunrise begin time for the specified climate",
	0,
	1,
	kParams_OneClimateType,
	HANDLER(Cmd_GetClimateSunriseBegin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetClimateSunriseEnd =
{
	"GetClimateSunriseEnd",
	"GetSunriseEnd",
	0,
	"returns the sunrise end time for the specified climate",
	0,
	1,
	kParams_OneClimateType,
	HANDLER(Cmd_GetClimateSunriseEnd_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetClimateSunsetBegin =
{
	"GetClimateSunsetBegin",
	"GetSunsetBegin",
	0,
	"returns the sunset begin time for the specified climate",
	0,
	1,
	kParams_OneClimateType,
	HANDLER(Cmd_GetClimateSunsetBegin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetClimateSunsetEnd =
{
	"GetClimateSunsetEnd",
	"GetSunsetEnd",
	0,
	"returns the sunset end time for the specified climate",
	0,
	1,
	kParams_OneClimateType,
	HANDLER(Cmd_GetClimateSunsetEnd_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetClimateMoonPhaseLength =
{
	"GetClimateMoonPhaseLength",
	"GetMoonPhaseLength",
	0,
	"returns the length of the moon phase",
	0,
	1,
	kParams_OneClimateType,
	HANDLER(Cmd_GetClimateMoonPhaseLength_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetClimateHasMasser =
{
	"GetClimateHasMasser",
	"HasMasser",
	0,
	"returns 1 if the specified climate shows Masser",
	0,
	1,
	kParams_OneClimateType,
	HANDLER(Cmd_GetClimateHasMasser_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetClimateHasSecunda =
{
	"GetClimateHasSecunda",
	"HasSecunda",
	0,
	"returns 1 if the specified climate shows Secunda",
	0,
	1,
	kParams_OneClimateType,
	HANDLER(Cmd_GetClimateHasSecunda_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetClimateInteger[] =
{
	{	"value",	kParamType_Integer,		0 },
	{	"climate",	kParamType_Climate,	0 },
};

CommandInfo kCommandInfo_SetClimateSunriseBegin =
{
	"SetClimateSunriseBegin",
	"SetSunriseBegin",
	0,
	"sets the sunrise begin time for the specified climate",
	0,
	2,
	kParams_SetClimateInteger,
	HANDLER(Cmd_SetClimateSunriseBegin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetClimateSunriseEnd =
{
	"SetClimateSunriseEnd",
	"SetSunriseEnd",
	0,
	"sets the sunrise end time for the specified climate",
	0,
	2,
	kParams_SetClimateInteger,
	HANDLER(Cmd_SetClimateSunriseEnd_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetClimateSunsetBegin =
{
	"SetClimateSunsetBegin",
	"SetSunsetBegin",
	0,
	"sets the sunset begin time for the specified climate",
	0,
	2,
	kParams_SetClimateInteger,
	HANDLER(Cmd_SetClimateSunsetBegin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetClimateSunsetEnd =
{
	"SetClimateSunsetEnd",
	"SetSunsetEnd",
	0,
	"sets the sunset end time for the specified climate",
	0,
	2,
	kParams_SetClimateInteger,
	HANDLER(Cmd_SetClimateSunsetEnd_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetClimateMoonPhaseLength =
{
	"SetClimateMoonPhaseLength",
	"SetMoonPhaseLength",
	0,
	"sets the length of the moon phase",
	0,
	2,
	kParams_SetClimateInteger,
	HANDLER(Cmd_SetClimateMoonPhaseLength_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetClimateHasMasser =
{
	"SetClimateHasMasser",
	"",
	0,
	"sets whether the specified climate shows Masser",
	0,
	2,
	kParams_SetClimateInteger,
	HANDLER(Cmd_SetClimateHasMasser_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetClimateHasSecunda =
{
	"SetClimateHasSecunda",
	"",
	0,
	"marks the climate has showing secunda or not",
	0,
	2,
	kParams_SetClimateInteger,
	HANDLER(Cmd_SetClimateHasSecunda_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetClimateVolatility =
{
	"GetClimateVolatility",
	"",
	0,
	"returns the climate's volatility",
	0,
	2,
	kParams_OneClimateType,
	HANDLER(Cmd_GetClimateVolatility_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetClimateVolatility =
{
	"SetClimateVolatility",
	"",
	0,
	"changes the climate's volatility",
	0,
	2,
	kParams_SetClimateInteger,
	HANDLER(Cmd_SetClimateVolatility_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherWindSpeed =
{
	"GetWeatherWindSpeed",
	"GetWindSpeed",
	0,
	"returns the wind speed of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherWindSpeed_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherCloudSpeedLower =
{
	"GetWeatherCloudSpeedLower",
	"GetCloudSpeedLower",
	0,
	"returns the speed of the lower cloud levels",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherCloudSpeedLower_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherCloudSpeedUpper =
{
	"GetWeatherCloudSpeedUpper",
	"GetCloudSpeedUpper",
	0,
	"returns the wind speed of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherCloudSpeedUpper_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherTransDelta =
{
	"GetWeatherTransDelta",
	"GetTransDelta",
	0,
	"returns the trans delts of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherTransDelta_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherSunGlare =
{
	"GetWeatherSunGlare",
	"GetSunGlare",
	0,
	"returns the sun glare of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherSunGlare_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherSunDamage =
{
	"GetWeatherSunDamage",
	"GetSunDamage",
	0,
	"returns the sun damage of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherSunDamage_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherFogDayNear =
{
	"GetWeatherFogDayNear",
	"GetFogDayNear",
	0,
	"returns the near fog in the day of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherFogDayNear_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherFogDayFar =
{
	"GetWeatherFogDayFar",
	"GetFogDayFar",
	0,
	"returns the far fog in the day of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherFogDayFar_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherFogNightNear =
{
	"GetWeatherFogNightNear",
	"GetFogNightNear",
	0,
	"returns the near fog in the night of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherFogNightNear_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherFogNightFar =
{
	"GetWeatherFogNightFar",
	"GetFogNightFar",
	0,
	"returns the far fog in the night of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherFogNightFar_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_WeatherInt[] =
{
	{	"value",	kParamType_Integer,		0 },
	{	"weather",	kParamType_WeatherID,	0 },
};


CommandInfo kCommandInfo_GetWeatherHDRValue =
{
	"GetWeatherHDRValue",
	"GetHDRValue",
	0,
	"returns the HDR Eye Adapt value of the specified weather",
	0,
	2,
	kParams_WeatherInt,
	HANDLER(Cmd_GetWeatherHDRValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetHDRValue[] =
{
	{	"nuVal",	kParamType_Float,		0 },
	{	"which",	kParamType_Integer,		0 },
	{	"weather",	kParamType_WeatherID,	0 },
};

CommandInfo kCommandInfo_SetWeatherHDRValue =
{
	"SetWeatherHDRValue",
	"SetHDRValue",
	0,
	"returns the HDR Eye Adapt value of the specified weather",
	0,
	3,
	kParams_SetHDRValue,
	HANDLER(Cmd_SetWeatherHDRValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};


CommandInfo kCommandInfo_GetWeatherPrecipitationType =
{
	"GetWeatherPrecipitationType",
	"GetPrecipType",
	0,
	"returns the precipitation type of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherPrecipitationType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetWeatherLightningFrequency =
{
	"GetWeatherLightningFrequency",
	"GetLightningFrequency",
	0,
	"returns the lightning frequency of the specified weather",
	0,
	1,
	kParams_OneWeatherType,
	HANDLER(Cmd_GetWeatherLightningFrequency_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetWeatherColor[] =
{
	{	"rgb",		kParamType_Integer,		0 },
	{	"whichColor", kParamType_Integer,	0 },
	{	"weather",	kParamType_WeatherID,	0 },
	{	"time",		kParamType_Integer,		1 },
};

CommandInfo kCommandInfo_GetWeatherColor =
{
	"GetWeatherColor",
	"",
	0,
	"gets the specified color of the specified weather",
	0,
	4,
	kParams_GetWeatherColor,
	HANDLER(Cmd_GetWeatherColor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetWeatherColor[] =
{
	{	"red",		kParamType_Integer,		0 },
	{	"green",	kParamType_Integer,		0 },
	{	"blue",		kParamType_Integer,		0 },
	{	"whichColor", kParamType_Integer,	0 },
	{	"weather",	kParamType_WeatherID,	0 },
	{	"time",		kParamType_Integer,		1},
};

CommandInfo kCommandInfo_SetWeatherColor =
{
	"SetWeatherColor",
	"",
	0,
	"sets the specified color of the specified weather",
	0,
	6,
	kParams_SetWeatherColor,
	HANDLER(Cmd_SetWeatherColor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetWeatherFloat[] =
{
	{	"value",	kParamType_Float,		0 },
	{	"weather",	kParamType_WeatherID,	0 },
};

static ParamInfo kParams_SetWeatherInt[] =
{
	{	"value",	kParamType_Integer,		0 },
	{	"weather",	kParamType_WeatherID,	0 },
};


CommandInfo kCommandInfo_SetWeatherLightningFrequency =
{
	"SetWeatherLightningFrequency",
	"SetLightningFrequency",
	0,
	"sets the lightning color of the specified weather",
	0,
	2,
	kParams_SetWeatherInt,
	HANDLER(Cmd_SetWeatherLightningFrequency_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};


CommandInfo kCommandInfo_SetWeatherWindSpeed =
{
	"SetWeatherWindSpeed",
	"SetWindSpeed",
	0,
	"sets the wind speed of the specified weather",
	0,
	2,
	kParams_SetWeatherFloat,
	HANDLER(Cmd_SetWeatherWindSpeed_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeatherCloudSpeedLower =
{
	"SetWeatherCloudSpeedLower",
	"SetCloudSpeedLower",
	0,
	"sets the lower cloud speed of the specified weather",
	0,
	2,
	kParams_SetWeatherFloat,
	HANDLER(Cmd_SetWeatherCloudSpeedLower_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeatherCloudSpeedUpper =
{
	"SetWeatherCloudSpeedUpper",
	"SetCloudSpeedUpper",
	0,
	"sets the upper cloud speed of the specified weather",
	0,
	2,
	kParams_SetWeatherFloat,
	HANDLER(Cmd_SetWeatherCloudSpeedUpper_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeatherTransDelta =
{
	"SetWeatherTransDelta",
	"SetTransDelta",
	0,
	"sets the transition delta of the specified weather",
	0,
	2,
	kParams_SetWeatherFloat,
	HANDLER(Cmd_SetWeatherTransDelta_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeatherSunGlare =
{
	"SetWeatherSunGlare",
	"SetSunGlare",
	0,
	"sets the sun glare of the specified weather",
	0,
	2,
	kParams_SetWeatherFloat,
	HANDLER(Cmd_SetWeatherSunGlare_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeatherSunDamage =
{
	"SetWeatherSunDamage",
	"SetSunDamage",
	0,
	"sets the sun damage of the specified weather",
	0,
	2,
	kParams_SetWeatherFloat,
	HANDLER(Cmd_SetWeatherSunDamage_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeatherFogDayNear =
{
	"SetWeatherFogDayNear",
	"SetFogDayNear",
	0,
	"sets the fog day near of the specified weather",
	0,
	2,
	kParams_SetWeatherFloat,
	HANDLER(Cmd_SetWeatherFogDayNear_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeatherFogDayFar =
{
	"SetWeatherFogDayFar",
	"SetFogDayFar",
	0,
	"sets the fog day far of the specified weather",
	0,
	2,
	kParams_SetWeatherFloat,
	HANDLER(Cmd_SetWeatherFogDayFar_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeatherFogNightNear =
{
	"SetWeatherFogNightNear",
	"SetFogNightNear",
	0,
	"sets the fog night near of the specified weather",
	0,
	2,
	kParams_SetWeatherFloat,
	HANDLER(Cmd_SetWeatherFogNightNear_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetWeatherFogNightFar =
{
	"SetWeatherFogNightFar",
	"SetFogNightFar",
	0,
	"sets the fog night far of the specified weather",
	0,
	2,
	kParams_SetWeatherFloat,
	HANDLER(Cmd_SetWeatherFogNightFar_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCurrentClimate =
{
	"SetCurrentClimate",
	"SetClimate",
	0,
	"sets the current climate to the passed value",
	0,
	1,
	kParams_OneClimateType,
	HANDLER(Cmd_SetCurrentClimate_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_RefreshCurrentClimate =
{
	"RefreshCurrentClimate",
	"RefreshClimate",
	0,
	"refreshes the current climate",
	0,
	0,
	0,
	HANDLER(Cmd_RefreshCurrentClimate_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetWorldspaceClimate[] =
{
	{	"worldspace",	kParamType_WorldSpace,	0 },
	{	"climate",		kParamType_ObjectRef,	0 },
};

CommandInfo kCommandInfo_SetWorldspaceClimate =
{
	"SetWorldspaceClimate",
	"",
	0,
	"sets the climate of a worldspace",
	0,
	2,
	kParams_SetWorldspaceClimate,
	HANDLER(Cmd_SetWorldspaceClimate_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetWeatherClassification, returns the precip type, 0, 1, kParams_OneWeatherType);
DEFINE_COMMAND(GetWeatherOverride, returns the currently overriding weather, 0, 0, NULL);
