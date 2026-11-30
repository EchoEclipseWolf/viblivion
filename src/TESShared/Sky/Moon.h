// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Moon.h).
#ifndef TESSHARED_MOON_H
#define TESSHARED_MOON_H

#include "TESShared/BSString.h"
#include "TESShared/Sky/SkyObject.h"
#include "Types.h"

class NiNode;
class NiTriShape;
class Sky;
class NiAVObject;

// Type location src: OR PDB.
// CLASS Moon. Name src: EXE
class Moon : public SkyObject
{
    friend class Sky;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum UpdateStatus
    {
        US_NOT_REQUIRED = 0,
        US_WHEN_CULLED = 1,
        US_INITIALIZE = 2,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum Phase
    {
        PH_FULL = 0,
        PH_3Q_WAN = 1,
        PH_HALF_WAN = 2,
        PH_1Q_WAN = 3,
        PH_NEW = 4,
        PH_1Q_WAX = 5,
        PH_HALF_WAX = 6,
        PH_3Q_WAX = 7,
        NUM_PHASES = 8,
    };
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053D260 XB1.2.1 0x82290650 PC1.2 0x0053D2D0 PC1.1 0x005319F0 PC1.0 0x00531FA0 XB1.0 ?.
    Moon(const char* apMoonName, float afAngleFadeStart, float afAngleFadeEnd, float afAngleShadowEarlyFade, float afSpeed, float afZOffset, UInt32 aiSize);
    // FUNCTION PC1.2.1 0x0053C630 XB1.2.1 0x82290908 PC1.2 0x0053C6A0 PC1.1 0x00531BC0 PC1.0 0x00532170 XB1.0 ?.
    virtual ~Moon();
    // Moves the moon along its orbit and fades its phase and shadow.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053C1F0 XB1.2.1 0x82291478 PC1.2 0x0053C260 PC1.1 0x00530C60 PC1.0 0x00531210 XB1.0 ?.
    virtual void Update(Sky* apSky, float afSecondsPassed);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0053C5E0 XB1.2.1 ? PC1.2 0x0053C650 PC1.1 0x00530C10 PC1.0 0x005311C0 XB1.0 ?.
    static bool UpdatePhase(const Sky* apSky);
public:
    // Builds the moon root node and its textured quads.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053C830 XB1.2.1 0x82290A38 PC1.2 0x0053C8A0 PC1.1 0x00531040 PC1.0 0x005315F0 XB1.0 ?.
    virtual void Initialize(NiNode* apSkyRoot, const char* apName);
protected:
    // Brightness fraction of the moon from its angle in the sky.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0053C030 XB1.2.1 ? PC1.2 0x0053C0A0 PC1.1 0x00530A70 PC1.0 0x00531020 XB1.0 ?.
    float GetMoonVisibility() const;
    // Brightness fraction of the moon shadow from its angle in the sky.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0053C100 XB1.2.1 ? PC1.2 0x0053C170 PC1.1 0x00530B30 PC1.0 0x005310E0 XB1.0 ?.
    float GetMoonShadowVisibility() const;

    // GLOBAL PC1.2.1 0x00B365BC XB1.2.1 ? PC1.2 0x00B365BC PC1.1 0x00AF55CC PC1.0 0x00ADC804 XB1.0 ?. Name src: OR PDB
    static Phase eCurrentPhase;

    NiPointer<NiNode> spMoonNode;    // 08. Name src: OR PDB
    NiPointer<NiNode> spShadowNode;    // 0C. Name src: OR PDB
    NiPointer<NiTriShape> spMoonMesh; // 10 shape of the moon. Name src: OR PDB
    NiPointer<NiTriShape> spShadowMesh; // 14 shadow shape. Name src: OR PDB
    BSStringT<char> strTextures[NUM_PHASES]; // 18 texture path of each phase. Name src: OR PDB
    float fAngleFadeStart;                    // 58. Name src: OR PDB
    float fAngleFadeEnd;                    // 5C. Name src: OR PDB
    float fAngleShadowEarlyFade;                    // 60. Name src: OR PDB
    float fSpeed;                    // 64. Name src: OR PDB
    float fZOffset;                    // 68. Name src: OR PDB
    UInt32 iSize;                   // 6C. Name src: OR PDB
    Moon::UpdateStatus eUpdateMoonTexture;                   // 70. Name src: OR PDB
    float fPos;                    // 74. Name src: OR PDB
    float fLastPosUpdate;                    // 78. Name src: OR PDB
};

#endif
