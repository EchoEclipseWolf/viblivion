// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldAirFrictionCtlr.h).
#ifndef GAMEBRYO_NIPSYSAIRFIELDAIRFRICTIONCTLR_H
#define GAMEBRYO_NIPSYSAIRFIELDAIRFRICTIONCTLR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.h"

class NiStream;

class NiCloningProcess;

class NiObject;

// Type location src: OR PDB.
// CLASS NiPSysAirFieldAirFrictionCtlr. Name src: EXE
class NiPSysAirFieldAirFrictionCtlr : public NiPSysModifierFloatCtlr
{
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysAirFieldAirFrictionCtlr() {}
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075D3E0 XB1.2.1 ? PC1.2 0x00922A70 PC1.1 0x007B08A0 PC1.0 0x007B09D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D450 XB1.2.1 0x82659C88 PC1.2 0x00922AE0 PC1.1 0x007B0910 PC1.0 0x007B0A40 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D4E0 XB1.2.1 ? PC1.2 0x00922B10 PC1.1 0x007B0950 PC1.0 0x007B0AC0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 0x0091D8E0 PC1.1 0x007AA270 PC1.0 0x007B0A70 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 0x007AA280 PC1.0 0x007B0A80 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 0x0091D7E0 PC1.1 0x007AA950 PC1.0 0x007B0A90 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 0x0091D070 PC1.1 0x007AA960 PC1.0 0x007B0AA0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 0x007B0940 PC1.0 0x007B0AB0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075D530 XB1.2.1 0x82659E28 PC1.2 0x00922B60 PC1.1 0x007B09A0 PC1.0 0x007B0B10 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D3F0 XB1.2.1 0x82659D00 PC1.2 0x00922A80 PC1.1 0x007B08B0 PC1.0 0x007B09E0 XB1.0 ?.
    virtual void GetTargetFloatValue(float& fValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D400 XB1.2.1 0x82659D10 PC1.2 0x00922A90 PC1.1 0x007B08C0 PC1.0 0x007B09F0 XB1.0 ?.
    virtual void SetTargetFloatValue(float fValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -assert(pkModifier);).
    // FUNCTION PC1.2.1 F0x0075D480 XB1.2.1 ? PC1.2 F0x00921760 PC1.1 F0x007B07A0 PC1.0 F0x007AF810 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysAirFieldAirFrictionCtlr* dest,
        NiCloningProcess& cloning);
};

#endif
