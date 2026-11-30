// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWaterForm.h).
#ifndef TESSHARED_TESWATERFORM_H
#define TESSHARED_TESWATERFORM_H

#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"
#ifdef XENON
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#endif

class TESSound;

// Water type (WATR).
// Water parameters (DATA). Only the initializer is declared.
// Type location src: OR PDB.
// CLASS WaterShaderData. Name src: OR PDB
struct WaterShaderData
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    WaterShaderData()
    {
        Initialize();
    }

    // Sets the default values.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED580 XB1.2.1 0x8222EE70 PC1.2 0x004ED550 PC1.1 0x004E35D0 PC1.0 0x004E3800 XB1.0 ?.
    void Initialize();
#ifdef XENON
    // Byte-swaps the little-endian file data; cBlend needs no swap.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8222F948 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian();
#endif

    // Field names follow the UESP WATR DATA layout.
    float fWindVelocity;             // 00. Name src: OR PDB
    float fWindDirection;            // 04. Name src: OR PDB
    float fWaveAmplitude;            // 08. Name src: OR PDB
    float fWaveFrequency;            // 0C. Name src: OR PDB
    float fSunPower;                 // 10. Name src: OR PDB
    float fReflectionAmount;             // 14. Name src: OR PDB
    float fFresnelAmount;                  // 18. Name src: OR PDB
    float fScrollSpeedX;                  // 1C. Name src: OR PDB
    float fScrollSpeedY;                  // 20. Name src: OR PDB
    float fFogDistNear;                  // 24. Name src: OR PDB
    float fFogDistFar;                   // 28. Name src: OR PDB
    UInt32 iShallowWaterColor;            // 2C. Name src: OR PDB
    UInt32 iDeepWaterColor;               // 30. Name src: OR PDB
    UInt32 iReflectionWaterColor;         // 34. Name src: OR PDB
    UInt8 cBlend;             // 38. Name src: OR PDB
    UInt8 pad39[3];                 // 39. Name src: inferred
    float fRainForce;                // 3C. Name src: OR PDB
    float fRainVelocity;             // 40. Name src: OR PDB
    float fRainFalloff;              // 44. Name src: OR PDB
    float fRainDampener;             // 48. Name src: OR PDB
    float fRainSize;                 // 4C. Name src: OR PDB
    float fDisplacementForce;        // 50. Name src: OR PDB
    float fDisplacementVelocity;     // 54. Name src: OR PDB
    float fDisplacementFalloff;      // 58. Name src: OR PDB
    float fDisplacementDampener;     // 5C. Name src: OR PDB
    float fDisplacementSize;         // 60. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS TESWaterForm. Name src: EXE
class TESWaterForm : public TESForm, public TESAttackDamageForm
{
protected:
    // GLOBAL PC1.2.1 0x00B09C10 XB1.2.1 ? PC1.2 0x00B09C10 PC1.1 0x00ACAD00 PC1.0 0x00AB5700 XB1.0 ?. Name src: OR PDB
    static char* pWaterWeatherControlStrings[3];
public:
    // FUNCTION PC1.2.1 0x004EDE40 XB1.2.1 0x8222EF70 PC1.2 0x004EDE10 PC1.1 0x004E3D20 PC1.0 0x004E3F50 XB1.0 ?.
    TESWaterForm();
    // FUNCTION PC1.2.1 0x004ED950 XB1.2.1 ? PC1.2 0x004ED920 PC1.1 0x004E3C30 PC1.0 0x004E3E60 XB1.0 ?.
    virtual ~TESWaterForm();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EDDE0 XB1.2.1 0x8222F0B8 PC1.2 0x004EDDB0 PC1.1 0x004E3CC0 PC1.0 0x004E3EF0 XB1.0 ?.
    virtual void InitializeData();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED9F0 XB1.2.1 0x8222F4D8 PC1.2 0x004ED9C0 PC1.1 0x004E37E0 PC1.0 0x004E3A10 XB1.0 ?.
    virtual void Save();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED6A0 XB1.2.1 0x8222F138 PC1.2 0x004ED670 PC1.1 0x004E39F0 PC1.0 0x004E3C20 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED640 XB1.2.1 0x8222F938 PC1.2 0x004ED610 PC1.1 0x004E3780 PC1.0 0x004E39B0 XB1.0 ?.
    virtual bool GetDangerous();                                        // 22
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EDB40 XB1.2.1 0x8222F6E0 PC1.2 0x004EDB10 PC1.1 0x004E3B70 PC1.0 0x004E3DA0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);                                 // 2D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED830 XB1.2.1 0x8222F398 PC1.2 0x004ED800 PC1.1 0x004E3670 PC1.0 0x004E38A0 XB1.0 ?.
    virtual void InitItem();                                         // 1B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EDBE0 XB1.2.1 0x8222F7C8 PC1.2 0x004EDBB0 PC1.1 0x004E3920 PC1.0 0x004E3B50 XB1.0 ?.
    virtual bool Compare(TESForm* apCompare);                           // 2E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED650 XB1.2.1 ? PC1.2 0x004ED620 PC1.1 0x004E3790 PC1.0 0x004E39C0 XB1.0 ?.
    bool GetReflective();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EDDA0 XB1.2.1 ? PC1.2 0x004EDD70 PC1.1 0x004E3C10 PC1.0 0x004E3E40 XB1.0 ?.
    void SetWaterTexture(const char* apTexture);
    // Texture path of the water.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x004EDD90 XB1.2.1 ? PC1.2 0x004EDD60 PC1.1 0x004E39E0 PC1.0 0x004E3C10 XB1.0 ?.
    const char* GetNoiseTextureName();
    // Opacity as a fraction.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED660 XB1.2.1 ? PC1.2 0x004ED630 PC1.1 0x004E37A0 PC1.0 0x004E39D0 XB1.0 ?.
    float GetAlpha();
    // Texture blend as a fraction.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED680 XB1.2.1 ? PC1.2 0x004ED650 PC1.1 0x004E37C0 PC1.0 0x004E39F0 XB1.0 ?.
    float GetBlend();

protected:
    TESTexture WaterTexture;             // 20. Name src: OR PDB
    UInt8 cAlpha;                  // 2C. Name src: OR PDB
    UInt8 cFlags;               // 2D. Name src: OR PDB
public:
    UInt8 pad2E[2];                 // 2E. Name src: inferred
protected:
    BSStringT<char> cMaterialID;             // 30 MNAM. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetMaterialName() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaterialName(const char* apName);
protected:
    // Name src: EXE
    friend class TESWaterSystem;
    TESSound* pWaterSound;                // 38 SNAM. Name src: OR PDB
    WaterShaderData Data;           // 3C. Name src: OR PDB
    TESWaterForm* pWaterWeatherControl[3]; // A0 GNAM: daytime, nighttime, underwater. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    WaterShaderData* GetData() { return &this->Data; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESSound* GetWaterSound();
};

#endif
