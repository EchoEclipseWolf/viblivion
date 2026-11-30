// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/TESWaterListener.h).
#ifndef TESSHARED_TESWATERLISTENER_H
#define TESSHARED_TESWATERLISTENER_H

#include "BSHavok/bhkWaterListener.h"
#include "BSHavok/bhkWindListener.h"
#include "Types.h"

// CLASS TESWaterListener. Name src: EXE
// GLOBAL PC1.2.1 0x00A3B888 XB1.2.1 0x820BD59C PC1.2 0x00A3B92C PC1.1 0x00A0D050 PC1.0 0x009FC208 XB1.0 ?.
extern const float g_fNoWaterHeight;

// Type location src: OR PDB.
class TESWaterListener : public bhkWaterListener
{
    friend class TESObjectCELL;
protected:
    // GLOBAL PC1.2.1 0x00B3659C XB1.2.1 0x82AF1508 PC1.2 0x00B3659C PC1.1 0x00AF501C PC1.0 0x00ADC35C XB1.0 ?. Name src: OR PDB
    static TESWaterListener* pExteriorListener;
public:
    // FUNCTION PC1.2.1 0x00537830 XB1.2.1 ? PC1.2 0x00537750 PC1.1 0x0052C120 PC1.0 0x0052C690 XB1.0 ?.
    TESWaterListener();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00537E40 XB1.2.1 ? PC1.2 0x00537D90 PC1.1 0x0052C700 PC1.0 0x0052CC70 XB1.0 ?.
    TESWaterListener(float afValue);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0052C190 PC1.0 0x0052C700 XB1.0 ?.
    virtual ~TESWaterListener() { operator delete(pfWaterLevels); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00538860 XB1.2.1 0x8228C500 PC1.2 0x005388A0 PC1.1 0x0052D1B0 PC1.0 0x0052D720 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* apEntity);
protected:
    // Rigid body of an entity that is in a layer the water affects.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00537C10 XB1.2.1 0x8228D240 PC1.2 0x00537B30 PC1.1 0x0052C4E0 PC1.0 0x0052CA50 XB1.0 ?.
    virtual class bhkRigidBody* GetRB(hkEntity* apEntity);
public:
    // Random value in [-afRange, afRange].
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005388D0 XB1.2.1 0x8228C4A8 PC1.2 0x00537650 PC1.1 0x0052D210 PC1.0 0x0052D780 XB1.0 ?.
    virtual float GetRandom(float afSize);
    // Shared listener for exterior water, created on first use.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00537CC0 XB1.2.1 0x8228D358 PC1.2 0x00537BE0 PC1.1 0x0052C5B0 PC1.0 0x0052CB20 XB1.0 ?.
    static TESWaterListener* GetExteriorListener();
    // Applies buoyancy and submerged damping to the listed bodies. Vtable slot 5.
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00537F10 XB1.2.1 0x8228C890 PC1.2 0x00537E60 PC1.1 0x0052C7A0 PC1.0 0x0052CD10 XB1.0 ?.
    virtual void Update(float afTime);
    // Stores the sample in Havok units; the highest height is kept in game units.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWaterHeight(float afHeight, UInt32 aiX, UInt32 aiY)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
        static const float hkFactor = 0.142876729f;
#else
        extern const double hkFactor;
#endif
        pfWaterLevels[uiCellArrayWidth * aiY + aiX] = (float)(afHeight * hkFactor);
        if (fHighestWaterLevel < afHeight)
            fHighestWaterLevel = afHeight;
    }
    // Refills the water height samples from the loaded exterior cells.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00537D40 XB1.2.1 0x8228D418 PC1.2 0x00537C60 PC1.1 0x0052C620 PC1.0 0x0052CB90 XB1.0 ?.
    static void RefreshExteriorWaterHeights();
    // Water height sample at grid cell (x, y), or the default height out of range.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005377E0 XB1.2.1 ? PC1.2 0x00537700 PC1.1 - PC1.0 - XB1.0 ?.
    float GetWaterHeight(UInt32 x, UInt32 y)
    {
        UInt32 uiIndex = uiCellArrayWidth * y + x;
        return uiIndex < uiCellArrayWidth * uiCellArrayWidth ? pfWaterLevels[uiIndex] : g_fNoWaterHeight;
    }

protected:
    float fSplashTimer;                   // 14. Name src: OR PDB
    float* pfWaterLevels;                 // 18. Name src: OR PDB
    float fHighestWaterLevel;               // 1C. Name src: OR PDB
    UInt32 uiCellArrayWidth;                   // 20. Name src: OR PDB
    SInt32 iBaseCellNumberX;                   // 24. Name src: OR PDB
    SInt32 iBaseCellNumberY;                   // 28. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005378B0 XB1.2.1 0x8228C5A8 PC1.2 0x005377D0 PC1.1 0x0052C1B0 PC1.0 0x0052C720 XB1.0 ?.
    void PlaySplashSound(bhkRigidBody* apBody, float afWaterHeight);
};

// Type location src: OR PDB.
// CLASS TESWindListener. Name src: EXE
class TESWindListener : public bhkWindListener
{
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x005388D0 XB1.2.1 ? PC1.2 F0x00537650 PC1.1 F0x0052D210 PC1.0 F0x0052D780 XB1.0 ?.
    virtual float GetRandom(float afSize);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWindListener() {}
    // FUNCTION PC1.2.1 F0x004CD260 XB1.2.1 ? PC1.2 F0x004CD2B0 PC1.1 F0x004C1DF0 PC1.0 F0x004C1C10 XB1.0 ?.
    virtual ~TESWindListener();
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x00538920 XB1.2.1 0x8228E168 PC1.2 0x00538910 PC1.1 0x0052D280 PC1.0 0x0052D7F0 XB1.0 ?.
void InitCustomPick2Collisions();

#endif
