// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESFurniture.h).
#ifndef TESSHARED_TESFURNITURE_H
#define TESSHARED_TESFURNITURE_H

#include "TESShared/TESActorBase.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESProduceForm.h"

class TESObjectREFR;

class TESFile;

class TESForm;

// Furniture (FURN).
// Type location src: OR PDB.
// CLASS TESFurniture. Name src: EXE
class TESFurniture : public TESObjectACTI
{
public:
    // FUNCTION PC1.2.1 0x004AE660 XB1.2.1 ? PC1.2 0x004AE370 PC1.1 0x004A6CB0 PC1.0 0x004A6E20 XB1.0 ?.
    TESFurniture();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE540 XB1.2.1 0x821DE5A0 PC1.2 0x004AE250 PC1.1 0x004A6830 PC1.0 0x004A69A0 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004AEC50 XB1.2.1 0x821DE648 PC1.2 0x004AE960 PC1.1 0x004A6DF0 PC1.0 0x004A6F60 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE600 XB1.2.1 0x821DE728 PC1.2 0x004AE310 PC1.1 0x004A68F0 PC1.0 0x004A6A60 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE830 XB1.2.1 0x821DE6B0 PC1.2 0x004AE540 PC1.1 0x004A6D40 PC1.0 0x004A6EB0 XB1.0 ?.
    void VerifyMarkers();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE5B0 XB1.2.1 ? PC1.2 0x004AE2C0 PC1.1 0x004A68A0 PC1.0 0x004A6A10 XB1.0 ?.
    bool GetMarkerEnabled(UInt32 aiMarkerIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AEBE0 XB1.2.1 ? PC1.2 0x004AE8F0 PC1.1 0x004A6C60 PC1.0 0x004A6DD0 XB1.0 ?.
    float GetMarkerHeadingOffset(UInt32 aiMarker);
    // Offset of an actor sitting at a furniture marker.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AEB40 XB1.2.1 0x821DEBB0 PC1.2 0x004AE850 PC1.1 0x004A6BB0 PC1.0 0x004A6D20 XB1.0 ?.
    NiPoint3 GetMarkerTargetOffset(UInt32 aiMarker, float afScale);
    // Whether a marker index is a bed marker.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE5D0 XB1.2.1 ? PC1.2 0x004AE2E0 PC1.1 0x004A68C0 PC1.0 0x004A6A30 XB1.0 ?.
    static bool IsSleepMarker(UInt32 aiNumber);
    // Whether a marker index is a chair marker (10-19).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE5E0 XB1.2.1 ? PC1.2 0x004AE2F0 PC1.1 0x004A68D0 PC1.0 0x004A6A40 XB1.0 ?.
    static bool IsSitMarker(UInt32 aiNumber);
    // Flag bit 30.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE590 XB1.2.1 ? PC1.2 0x004AE2A0 PC1.1 0x004A6880 PC1.0 0x004A69F0 XB1.0 ?.
    bool CanSitOn();
    // Flag bit 31.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE5A0 XB1.2.1 ? PC1.2 0x004AE2B0 PC1.1 0x004A6890 PC1.0 0x004A6A00 XB1.0 ?.
    bool CanSleepOn();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE8C0 XB1.2.1 0x821DE7C0 PC1.2 0x004AE5D0 PC1.1 0x004A6940 PC1.0 0x004A6AB0 XB1.0 ?.
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                          bool abIdFlag, TESBoundObject* apObjectToGet, SInt32 aicount);
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AEC30 XB1.2.1 0x821DE3A8 PC1.2 0x004AE940 PC1.1 0x004A6DD0 PC1.0 0x004A6F40 XB1.0 ?.
    virtual void InitItem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE530 XB1.2.1 0x821DE398 PC1.2 0x004AE240 PC1.1 0x004A6700 PC1.0 0x004A6870 XB1.0 ?.
    virtual void InitializeData();
    // FUNCTION PC1.2.1 0x004AE4C0 XB1.2.1 ? PC1.2 0x004AE1D0 PC1.1 0x004A6690 PC1.0 0x004A6800 XB1.0 ?.
    virtual ~TESFurniture();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE700 XB1.2.1 0x821DE3F0 PC1.2 0x004AE410 PC1.1 0x004A6710 PC1.0 0x004A6880 XB1.0 ?.
    virtual bool Load(TESFile* file);

protected:
    union
    {
        SInt32 iFurnFlags;          // 58. Name src: OR PDB
        struct
        {
            UInt32 uiMarkers : 30;  // Name src: inferred
            UInt32 bCanSitOn : 1;  // Name src: inferred
            SInt32 bCanSleepOn : 1;  // Name src: inferred
        } kMarkerBits;
    };
};

#endif
