// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Date.cpp).
#include <assert.h>
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/phantom/hkPhantom.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESQuestTarget.h"
#include <time.h>
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/GlobalFunc.h"
#include "TESShared/MessageHandler.h"



// Month name settings (defined with the calendar).
extern SettingT<GameSettingCollection>* pGSMonth[12];

// Builds the dirty-flags/property setup of a distant tree node.
typedef UInt32 (*PrepareObjectCallback)(NiAVObject* apObject);


// Declarations of code that stayed in its original file.
NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);

class NiAVObject;
class TESObjectREFR;

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// FUNCTION PC1.2.1 0x0047D260 XB1.2.1 ? PC1.2 0x0047D090 PC1.1 0x00475F70 PC1.0 0x00476000 XB1.0 ?.
Date::Date()
{
    sDate = 0;
    sYear = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D270 XB1.2.1 ? PC1.2 0x0047D0C0 PC1.1 0x00475FA0 PC1.0 0x00476010 XB1.0 ?.
Date::Date(const Date& aDate)
{
    sDate = aDate.sDate;
    sYear = aDate.sYear;
}

// GLOBAL PC1.2.1 0x00B06710 XB1.2.1 ? PC1.2 0x00B06710 PC1.1 0x00AC8248 PC1.0 0x00AB2C48 XB1.0 ?. Name src: OR PDB
UInt16 Date::DaysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

// GLOBAL PC1.2.1 0x00B06728 XB1.2.1 ? PC1.2 0x00B06728 PC1.1 0x00AC8260 PC1.0 0x00AB2C60 XB1.0 ?. Name src: OR PDB
UInt16 Date::DaysBeforeMonth[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047D290 XB1.2.1 ? PC1.2 0x0047D0A0 PC1.1 0x00475F80 PC1.0 0x00476030 XB1.0 ?.
UInt16 Date::GetDate() const
{
    return sDate;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047D2A0 XB1.2.1 ? PC1.2 0x0047D0B0 PC1.1 0x00475F90 PC1.0 0x00476040 XB1.0 ?.
UInt16 Date::GetYear() const
{
    return sYear;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D2B0 XB1.2.1 ? PC1.2 0x0047D0E0 PC1.1 0x00475FC0 PC1.0 0x00476050 XB1.0 ?.
UInt16 Date::GetDaysInMonth(CALENDAR_MONTH aIndex)
{
    if (aIndex >= 12)
        return 0;
    return Date::DaysInMonth[aIndex];
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D2D0 XB1.2.1 ? PC1.2 0x0047D100 PC1.1 0x00475FE0 PC1.0 0x00476070 XB1.0 ?.
UInt16 Date::CalculateDate(UInt16 asDay, UInt16 asMonth)
{
    UInt16 day = asDay;
    UInt16 month = asMonth;
    if (month > 12)
        month = 11;
    UInt16 days = Date::DaysInMonth[month];
    if (day >= days)
        day = days - 1;
    UInt16 sreturn = day;
    for (SInt32 i = 0; i < month; i++)
        sreturn += Date::DaysInMonth[i];
    return sreturn;
}

UInt16 Date::sDaysInYear = 365;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0047D330 XB1.2.1 0x821A9080 PC1.2 0x0047D160 PC1.1 0x00476030 PC1.0 0x004760C0 XB1.0 ?.
FullDate Date::CalculateFullDate(UInt16 asDate)
{
    UInt16 usDay = asDate;
    UInt16 usMonth = 1;
    if (usDay > Date::sDaysInYear)
        usDay = Date::sDaysInYear - 1;
    do
    {
        if (usDay < Date::DaysBeforeMonth[usMonth])
            break;
        usMonth++;
    } while (usMonth < 12);
    usMonth = (UInt16)(usMonth - 1);
    FullDate fulldateReturn;
    fulldateReturn.month = (CALENDAR_MONTH)usMonth;
    fulldateReturn.sDay = (UInt16)(usDay - Date::DaysBeforeMonth[usMonth]);
    return fulldateReturn;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047D3C0 XB1.2.1 ? PC1.2 0x0047D1F0 PC1.1 0x004760C0 PC1.0 0x00476150 XB1.0 ?.
UInt16 Date::GetDay() const
{
    return CalculateFullDate(sDate).sDay;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047D3E0 XB1.2.1 ? PC1.2 0x0047D210 PC1.1 0x004760E0 PC1.0 0x00476170 XB1.0 ?.
CALENDAR_MONTH Date::GetMonth() const
{
    return CalculateFullDate(sDate).month;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047D400 XB1.2.1 0x821A8EB8 PC1.2 0x0047D230 PC1.1 0x00476100 PC1.0 0x00476190 XB1.0 ?.
BSStringT<char> Date::GetDateString()
{
    BSStringT<char> xstr;
    const char ext[4][3] = {"th", "st", "nd", "rd"};
    UInt16 usDays = sDate;
    SInt8 cDay = (SInt8)CalculateFullDate(usDays).sDay;
    SInt32 iSuffix;
    if (cDay >= 1 && cDay <= 3)
        iSuffix = cDay;
    else
        iSuffix = 0;
    UInt16 usYear = sYear;
    Setting* pName = pGSMonth[CalculateFullDate(usDays).month];
    const char* pMonthName = pName ? pName->String() : 0;
    xstr.SPrintF("%d%s of %s, 3E%d", cDay, ext[iSuffix], pMonthName, usYear);
    return xstr;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D390 XB1.2.1 ? PC1.2 0x0047D1C0 PC1.1 0x00476090 PC1.0 0x00476120 XB1.0 ?.
Date::Date(UInt16 asDay, UInt16 asMonth, UInt16 asYear)
{
    sDate = CalculateDate(asDay, asMonth);
    sYear = asYear;
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
Date::~Date()
{
}
