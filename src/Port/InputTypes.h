// Layout copies of the DirectInput structs Controls stores, so shared headers need no dinput.h. Field names match
// DirectInput; controls.cpp checks the sizes against the real ones where it includes dinput.h.
#ifndef PORT_INPUTTYPES_H
#define PORT_INPUTTYPES_H

#include "Types.h"

namespace port
{
    struct Guid { UInt32 Data1; UInt16 Data2, Data3; UInt8 Data4[8]; };

    struct DIJoyState   // DIJOYSTATE
    {
        SInt32 lX, lY, lZ, lRx, lRy, lRz;
        SInt32 rglSlider[2];
        UInt32 rgdwPOV[4];
        UInt8 rgbButtons[32];
    };

    struct DIMouseState2 { SInt32 lX, lY, lZ; UInt8 rgbButtons[8]; };   // DIMOUSESTATE2

    struct DIDevCaps   // DIDEVCAPS (DirectInput 5+)
    {
        UInt32 dwSize, dwFlags, dwDevType, dwAxes, dwButtons, dwPOVs;
        UInt32 dwFFSamplePeriod, dwFFMinTimeResolution, dwFirmwareRevision, dwHardwareRevision, dwFFDriverVersion;
    };

    struct DIDeviceInstanceA   // DIDEVICEINSTANCEA
    {
        UInt32 dwSize;
        Guid guidInstance, guidProduct;
        UInt32 dwDevType;
        char tszInstanceName[260], tszProductName[260];
        Guid guidFFDriver;
        UInt16 wUsagePage, wUsage;
    };

    static_assert(sizeof(DIJoyState) == 80 && sizeof(DIMouseState2) == 20, "DirectInput state layout");
    static_assert(sizeof(DIDevCaps) == 44 && sizeof(DIDeviceInstanceA) == 580, "DirectInput caps layout");
}

#endif
