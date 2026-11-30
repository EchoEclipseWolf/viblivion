// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESGrass.h).
#ifndef TESSHARED_TESGRASS_H
#define TESSHARED_TESGRASS_H

#include "TESShared/Settings/Setting.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"

// Grass form (GRAS). Field names follow the DATA subrecord layout.
// Type location src: OR PDB.
// CLASS TESGrass. Name src: EXE
class TESGrass : public TESBoundObject, public TESModel
{
    friend class TESWorldSpace;
    friend class TESObjectLAND; // CalculateGrasParams reads fWaveOffsetRange
protected:
    // GLOBAL PC1.2.1 0x00B080DC XB1.2.1 ? PC1.2 0x00B080DC PC1.1 0x00A0F688 PC1.0 0x00ADA678 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fWaveOffsetRange;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum GRASS_WATER_STATE
    {
        GWS_ABOVE_ONLY_ATLEAST = 0,
        GWS_ABOVE_ONLY_ATMOST = 1,
        GWS_BELOW_ONLY_ATLEAST = 2,
        GWS_BELOW_ONLY_ATMOST = 3,
        GWS_BOTH_ATLEAST = 4,
        GWS_BOTH_ATMOST = 5,
        GWS_BOTH_ATMOST_ABOVE = 6,
        GWS_BOTH_ATMOST_BELOW = 7,
        GWS_COUNT = 8,
    };
    // FUNCTION PC1.2.1 0x004AF040 XB1.2.1 ? PC1.2 0x004AED50 PC1.1 0x004A7340 PC1.0 0x004A74D0 XB1.0 ?.
    TESGrass();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AEDC0 XB1.2.1 0x821DEE50 PC1.2 0x004AEAD0 PC1.1 0x004A6FA0 PC1.0 0x004A7110 XB1.0 ?.
    virtual void InitializeData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF3B0 XB1.2.1 0x821DF0E0 PC1.2 0x004AF110 PC1.1 0x004A7130 PC1.0 0x004A72C0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AEE00 XB1.2.1 0x821DF078 PC1.2 0x004AEB10 PC1.1 0x004A70F0 PC1.0 0x004A7280 XB1.0 ?.
    virtual void Save();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0051ED30 XB1.2.1 ? PC1.2 0x004EEEC0 PC1.1 0x004A6FE0 PC1.0 0x004A7150 XB1.0 ?.
    virtual void ClearData();
    enum
    {
        kFlag_VertexLighting = 0x01,
        kFlag_UniformScaling = 0x02,
        kFlag_FitToSlope     = 0x04,
    };

    // FUNCTION PC1.2.1 0x004AF220 XB1.2.1 ? PC1.2 0x004AEF60 PC1.1 0x004A7520 PC1.0 0x004A76A0 XB1.0 ?.
    virtual ~TESGrass();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF2A0 XB1.2.1 0x821DEEA8 PC1.2 0x004AF000 PC1.1 0x004A6FF0 PC1.0 0x004A7180 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004AEE40 XB1.2.1 0x821DF170 PC1.2 0x004AEB50 PC1.1 0x004A7170 PC1.0 0x004A7300 XB1.0 ?.
    virtual bool Compare(TESForm* form);                    // 2E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00799EA0 XB1.2.1 ? PC1.2 F0x0093BAF0 PC1.1 F0x004A1FF0 PC1.0 F0x00948F90 XB1.0 ?.
    virtual UInt8 GetDensity() const { return Data.cDensity; } // 48
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AECA0 XB1.2.1 0x821DECE8 PC1.2 0x004AE9B0 PC1.1 0x004A6E40 PC1.0 0x004A6FB0 XB1.0 ?.
    virtual bool SetDensity(UInt8 value);                   // 49
    // Shared with TESCombatStyle::GetAttackChance.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004AF100 XB1.2.1 ? PC1.2 F0x004AEE10 PC1.1 F0x004A2000 PC1.0 F0x004A2130 XB1.0 ?.
    virtual UInt8 GetMinSlopeDegrees() const { return Data.cMinSlopeDegrees; } // 4A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AECC0 XB1.2.1 0x821DED10 PC1.2 0x004AE9D0 PC1.1 0x004A6E60 PC1.0 0x004A6FD0 XB1.0 ?.
    virtual bool SetMinSlopeDegrees(UInt8 value);           // 4B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF110 XB1.2.1 0x821DF5D0 PC1.2 0x004AEE20 PC1.1 0x004A73E0 PC1.0 0x004A7570 XB1.0 ?.
    virtual UInt8 GetMaxSlopeDegrees() const;                     // 4C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AECE0 XB1.2.1 0x821DED40 PC1.2 0x004AE9F0 PC1.1 0x004A6E80 PC1.0 0x004A6FF0 XB1.0 ?.
    virtual bool SetMaxSlopeDegrees(UInt8 value);           // 4D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF120 XB1.2.1 0x821DF5A8 PC1.2 0x004AEE30 PC1.1 0x004A73F0 PC1.0 0x004A7580 XB1.0 ?.
    virtual float GetMinSlope() const;                            // 4E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF140 XB1.2.1 0x821DF580 PC1.2 0x004AEE50 PC1.1 0x004A7410 PC1.0 0x004A75A0 XB1.0 ?.
    virtual float GetMaxSlope() const;                            // 4F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00702950 XB1.2.1 0x825F9140 PC1.2 0x004AEE70 PC1.1 0x004A7430 PC1.0 0x006F8790 XB1.0 ?.
    virtual UInt16 GetDistanceFromWaterLevel() const;             // 50
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF160 XB1.2.1 0x821DF578 PC1.2 0x004AEE80 PC1.1 0x004A7440 PC1.0 0x004A75C0 XB1.0 ?.
    virtual void SetDistanceFromWaterLevel(UInt16 value);   // 51
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF170 XB1.2.1 0x821DF570 PC1.2 F0x004C9B10 PC1.1 0x004A7450 PC1.0 0x004A75D0 XB1.0 ?.
    virtual TESGrass::GRASS_WATER_STATE GetUnderwaterState() const;                    // 52
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629410 XB1.2.1 0x821DF568 PC1.2 0x004AEE90 PC1.1 0x004A7460 PC1.0 0x004A75E0 XB1.0 ?.
    virtual void SetUnderwaterState(TESGrass::GRASS_WATER_STATE value);          // 53
    // Shared with TESCombatStyle::GetAttackHandBonus.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A9780 XB1.2.1 ? PC1.2 F0x004AEEA0 PC1.1 F0x004A2030 PC1.0 F0x004A2160 XB1.0 ?.
    virtual float GetPositionRange() const { return Data.fPositionRange; } // 54
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AED00 XB1.2.1 0x821DED70 PC1.2 0x004AEA10 PC1.1 0x004A6EA0 PC1.0 0x004A7010 XB1.0 ?.
    virtual bool SetPositionRange(float value);             // 55
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF180 XB1.2.1 0x821DF560 PC1.2 0x004AEEB0 PC1.1 0x004A7470 PC1.0 0x004A75F0 XB1.0 ?.
    virtual float GetHeightRange() const;                         // 56
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AED30 XB1.2.1 0x821DEDA8 PC1.2 0x004AEA40 PC1.1 0x004A6EE0 PC1.0 0x004A7050 XB1.0 ?.
    virtual bool SetHeightRange(float value);               // 57
    // Shared with TESCombatStyle::GetPowerAttackRecoilStaggerBonus.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A97A0 XB1.2.1 ? PC1.2 F0x004AEEC0 PC1.1 F0x004A2050 PC1.0 F0x004A2180 XB1.0 ?.
    virtual float GetColorRange() const { return Data.fColorRange; } // 58
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AED60 XB1.2.1 0x821DEDE0 PC1.2 0x004AEA70 PC1.1 0x004A6F20 PC1.0 0x004A7090 XB1.0 ?.
    virtual bool SetColorRange(float value);                // 59
    // Shared with TESCombatStyle::GetPowerAttackUnconsciousBonus.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A97B0 XB1.2.1 ? PC1.2 F0x004A94F0 PC1.1 F0x004A2060 PC1.0 F0x004A2190 XB1.0 ?.
    virtual float GetWavePeriod() const { return Data.fWavePeriod; } // 5A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AED90 XB1.2.1 0x821DEE18 PC1.2 0x004AEAA0 PC1.1 0x004A6F60 PC1.0 0x004A70D0 XB1.0 ?.
    virtual bool SetWavePeriod(float value);                // 5B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF190 XB1.2.1 0x821DF550 PC1.2 0x004AEED0 PC1.1 0x004A7480 PC1.0 0x004A7600 XB1.0 ?.
    virtual bool GetVertexLighting() const;                       // 5C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF1A0 XB1.2.1 0x821DF520 PC1.2 0x004AEEE0 PC1.1 0x004A7490 PC1.0 0x004A7610 XB1.0 ?.
    virtual void SetVertexLighting(bool set);               // 5D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF1C0 XB1.2.1 0x821DF510 PC1.2 0x004AEF00 PC1.1 0x004A74B0 PC1.0 0x004A7630 XB1.0 ?.
    virtual bool GetUniformScaling() const;                        // 5E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF1D0 XB1.2.1 0x821DF4E0 PC1.2 0x004AEF10 PC1.1 0x004A74C0 PC1.0 0x004A7640 XB1.0 ?.
    virtual void SetUniformScaling(bool set);               // 5F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF1F0 XB1.2.1 0x821DF4D0 PC1.2 0x004AEF30 PC1.1 0x004A74E0 PC1.0 0x004A7660 XB1.0 ?.
    virtual bool GetFitToSlope() const;                            // 60
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF200 XB1.2.1 0x821DF4A0 PC1.2 0x004AEF40 PC1.1 0x004A74F0 PC1.0 0x004A7670 XB1.0 ?.
    virtual void SetFitToSlope(bool set);                   // 61

    // Model path, or "" without one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF3F0 XB1.2.1 ? PC1.2 0x004AF150 PC1.1 0x004A7590 PC1.0 0x004A7710 XB1.0 ?.
    char* GetModel();
public:
    // DATA subrecord of a grass.
    // Type location src: FNV PDB.
    // CLASS GRASS_DATA. Name src: OR PDB
    struct GRASS_DATA
    {
        UInt8 cDensity;                 // 00. Name src: OR PDB
        UInt8 cMinSlopeDegrees;         // 01. Name src: OR PDB
        UInt8 cMaxSlopeDegrees;         // 02. Name src: OR PDB
        UInt16 sDistanceFromWaterLevel; // 04. Name src: OR PDB
        GRASS_WATER_STATE eUnderwater;  // 08. Name src: OR PDB
        float fPositionRange;           // 0C. Name src: OR PDB
        float fHeightRange;             // 10. Name src: OR PDB
        float fColorRange;              // 14. Name src: OR PDB
        float fWavePeriod;              // 18. Name src: OR PDB
        char cFlags;                   // 1C. Name src: OR PDB
    };
protected:
    GRASS_DATA Data;                  // 3C. Name src: OR PDB
    // Start of the 0x20-byte DATA record.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    GRASS_DATA* GetData() { return &Data; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A9B70 XB1.2.1 ? PC1.2 0x004AEFE0 PC1.1 F0x004A1E80 PC1.0 F0x004A7160 XB1.0 ?.
    virtual void InitItem();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF110 XB1.2.1 0x821DF5D0 PC1.2 0x004AEE20 PC1.1 0x004A73E0 PC1.0 0x004A7570 XB1.0 ?.
inline UInt8 TESGrass::GetMaxSlopeDegrees() const
{
    return Data.cMaxSlopeDegrees;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF120 XB1.2.1 0x821DF5A8 PC1.2 0x004AEE30 PC1.1 0x004A73F0 PC1.0 0x004A7580 XB1.0 ?.
inline float TESGrass::GetMinSlope() const
{
    return Data.cMinSlopeDegrees * 0.01745329238474369f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF140 XB1.2.1 0x821DF580 PC1.2 0x004AEE50 PC1.1 0x004A7410 PC1.0 0x004A75A0 XB1.0 ?.
inline float TESGrass::GetMaxSlope() const
{
    return Data.cMaxSlopeDegrees * 0.01745329238474369f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00702950 XB1.2.1 0x825F9140 PC1.2 0x004AEE70 PC1.1 0x004A7430 PC1.0 0x006F8790 XB1.0 ?.
inline UInt16 TESGrass::GetDistanceFromWaterLevel() const
{
    return Data.sDistanceFromWaterLevel;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AF160 XB1.2.1 0x821DF578 PC1.2 0x004AEE80 PC1.1 0x004A7440 PC1.0 0x004A75C0 XB1.0 ?.
inline void TESGrass::SetDistanceFromWaterLevel(UInt16 asDistanceFromWaterLevel)
{
    Data.sDistanceFromWaterLevel = asDistanceFromWaterLevel;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF190 XB1.2.1 0x821DF550 PC1.2 0x004AEED0 PC1.1 0x004A7480 PC1.0 0x004A7600 XB1.0 ?.
inline bool TESGrass::GetVertexLighting() const
{
    return (Data.cFlags & kFlag_VertexLighting) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AF1A0 XB1.2.1 0x821DF520 PC1.2 0x004AEEE0 PC1.1 0x004A7490 PC1.0 0x004A7610 XB1.0 ?.
inline void TESGrass::SetVertexLighting(bool abFlag)
{
    if (abFlag)
        Data.cFlags |= kFlag_VertexLighting;
    else
        Data.cFlags &= ~kFlag_VertexLighting;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF1C0 XB1.2.1 0x821DF510 PC1.2 0x004AEF00 PC1.1 0x004A74B0 PC1.0 0x004A7630 XB1.0 ?.
inline bool TESGrass::GetUniformScaling() const
{
    return ((SInt8)Data.cFlags & kFlag_UniformScaling) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF1F0 XB1.2.1 0x821DF4D0 PC1.2 0x004AEF30 PC1.1 0x004A74E0 PC1.0 0x004A7660 XB1.0 ?.
inline bool TESGrass::GetFitToSlope() const
{
    return ((SInt8)Data.cFlags & kFlag_FitToSlope) ? true : false;
}

#endif
