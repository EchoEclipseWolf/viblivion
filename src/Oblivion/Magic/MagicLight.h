// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicLight.h).
#ifndef OBLIVION_MAGICLIGHT_H
#define OBLIVION_MAGICLIGHT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/ExtraDataObjects.h"
#include "Types.h"

class TESObjectLIGH;

class NiAVObject;

class NiLight;

class NiNode;

class TESObjectREFR;

// Casting state owned by a caster.
// Type location src: OR PDB.
// CLASS MagicLight. Name src: OR PDB
class MagicLight
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFadeTimer(float a) { fFadeTimer = a; }
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069E250 XB1.2.1 0x82459900 PC1.2 0x0069DE30 PC1.1 0x00686860 PC1.0 0x00686BA0 XB1.0 ?.
    MagicLight(UInt32 aiLightID, NiAVObject* apObj);
    // FUNCTION PC1.2.1 0x0069E0B0 XB1.2.1 0x82459B70 PC1.2 0x0069DC90 PC1.1 0x006865B0 PC1.0 0x006868F0 XB1.0 ?.
    ~MagicLight();
private:
    // Creates the light node from the light form and attaches it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069DED0 XB1.2.1 0x82459978 PC1.2 0x0069DAB0 PC1.1 0x00686390 PC1.0 0x006866D0 XB1.0 ?.
    void Init(UInt32 aiLightID, NiAVObject* apObj);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069DDA0 XB1.2.1 0x82459CE0 PC1.2 0x0069D980 PC1.1 0x006866F0 PC1.0 0x00686A30 XB1.0 ?.
    void Update(float afDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069DD50 XB1.2.1 ? PC1.2 0x0069D930 PC1.1 0x00686370 PC1.0 0x006866B0 XB1.0 ?.
    void Fade(bool abIn, float afTime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069E200 XB1.2.1 0x82459E28 PC1.2 0x0069DDE0 PC1.1 0x006868F0 PC1.0 0x00686C30 XB1.0 ?.
    void Transfer(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00686800 PC1.0 0x00686B40 XB1.0 ?.
    void Transfer(NiAVObject*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFading() { return fFadeTargetTime > 0.0f; }

private:
    NiPointer<NiNode> pParent;      // 00. Name src: OR PDB
    TESObjectLIGH* pLightObject;    // 04. Name src: OR PDB
    REFR_LIGHT LightData;           // 08. Name src: OR PDB
    float fFadeTimer;       // 10. Name src: OR PDB
    float fFadeTargetTime;  // 14. Name src: OR PDB
    bool bFadeIn;           // 18. Name src: OR PDB
public:
    UInt8 pad19[3];         // 19. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFadeTimer() { return fFadeTimer; }
};

#endif
