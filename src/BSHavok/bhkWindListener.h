// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWindListener.h).
#ifndef BSHAVOK_BHKWINDLISTENER_H
#define BSHAVOK_BHKWINDLISTENER_H

#include "BSHavok/bhkEntityListener.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkWindListener. Name src: EXE
class bhkWindListener : public bhkEntityListener
{
	friend void InitHavokSystem();
protected:
    // GLOBAL PC1.2.1 0x00B2E8A8 XB1.2.1 ? PC1.2 0x00B246C0 PC1.1 0x00AE61AC PC1.0 0x00AD0B9C XB1.0 ?. Name src: OR PDB
    static float fMaxWind;
    // GLOBAL PC1.2.1 0x00BA7B9C XB1.2.1 ? PC1.2 0x00B9C59C PC1.1 0x00B6251C PC1.0 0x00B488B4 XB1.0 ?. Name src: OR PDB
    static float fWindSpeed;
    // GLOBAL PC1.2.1 0x00BA7BA0 XB1.2.1 ? PC1.2 0x00B9C5A0 PC1.1 0x00B62520 PC1.0 0x00B488B8 XB1.0 ?. Name src: OR PDB
    static float fWindDir;
public:
    // Stores the wind strength (scaled) and the second wind value.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008984A0 XB1.2.1 ? PC1.2 0x006F08F0 PC1.1 0x00720FE0 PC1.0 0x00721290 XB1.0 ?.
    static void SetWind(float afSpeed, float afDir);
    // FUNCTION PC1.2.1 0x008984C0 XB1.2.1 ? PC1.2 0x006F0910 PC1.1 0x00721000 PC1.0 0x007212B0 XB1.0 ?.
    bhkWindListener();
    // FUNCTION PC1.2.1 F0x004CD260 XB1.2.1 ? PC1.2 F0x004CD2B0 PC1.1 F0x004C1DF0 PC1.0 F0x004C1C10 XB1.0 ?.
    virtual ~bhkWindListener();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008984E0 XB1.2.1 0x827A1980 PC1.2 0x006F0940 PC1.1 0x00721020 PC1.0 0x007212D0 XB1.0 ?.
    virtual void Update(float afTime);
    // Wind response of the listener; the base returns zero.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0B0 XB1.2.1 ? PC1.2 F0x006F0930 PC1.1 F0x005FCA30 PC1.0 F0x00759980 XB1.0 ?.
    virtual float GetRandom(float afSize) { return 0.0f; }
};

#endif
