// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWaterListener.h).
#ifndef BSHAVOK_BHKWATERLISTENER_H
#define BSHAVOK_BHKWATERLISTENER_H

#include "BSHavok/bhkEntityListener.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkWaterListener. Name src: EXE
class bhkWaterListener : public bhkEntityListener
{
public:
    // FUNCTION PC1.2.1 0x008B2170 XB1.2.1 ? PC1.2 0x0070A5B0 PC1.1 0x00759960 PC1.0 0x00759960 XB1.0 ?.
    bhkWaterListener();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Update(float afTime)
    {
    }
    // Random offset applied to the buoyancy samples; none in the base listener. Slot 7.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0B0 XB1.2.1 ? PC1.2 F0x006F0930 PC1.1 F0x005FCA30 PC1.0 F0x00759980 XB1.0 ?.
    virtual float GetRandom(float afSize) { return 0.0f; }
};

#endif
