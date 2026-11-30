// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierActiveCtlr.h).
#ifndef GAMEBRYO_NIPSYSMODIFIERACTIVECTLR_H
#define GAMEBRYO_NIPSYSMODIFIERACTIVECTLR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierBoolCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"

class NiStream;

class NiCloningProcess;

class NiObjectNET;

class NiObject;

// Type location src: OR PDB.
// CLASS NiPSysModifierActiveCtlr. Name src: EXE
class NiPSysModifierActiveCtlr : public NiPSysModifierBoolCtlr
{
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysModifierActiveCtlr() {}
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007566F0 XB1.2.1 ? PC1.2 0x0091BD00 PC1.1 0x007A9F00 PC1.0 0x007AA050 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756730 XB1.2.1 0x82652148 PC1.2 0x0091BD40 PC1.1 0x007A9F40 PC1.0 0x007AA090 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007567B0 XB1.2.1 0x82652208 PC1.2 0x0091BDC0 PC1.1 0x007A9FC0 PC1.0 0x007AA110 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756770 XB1.2.1 0x82652268 PC1.2 0x0091BD80 PC1.1 0x007A9F80 PC1.0 0x007AA0D0 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756760 XB1.2.1 ? PC1.2 0x0091BD70 PC1.1 0x007A9F70 PC1.0 0x007AA0C0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00756800 XB1.2.1 0x826522E0 PC1.2 0x0091BE10 PC1.1 0x007AA010 PC1.0 0x007AA160 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756700 XB1.2.1 ? PC1.2 0x0091BD10 PC1.1 0x007A9F10 PC1.0 0x007AA060 XB1.0 ?.
    void GetTargetBoolValue(bool& bValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00756710 XB1.2.1 0x826521D8 PC1.2 0x0091BD20 PC1.1 0x007A9F20 PC1.0 0x007AA070 XB1.0 ?.
    void SetTargetBoolValue(bool bValue);
public:
    // FUNCTION PC1.2.1 F0x0075E700 XB1.2.1 ? PC1.2 F0x00923CB0 PC1.1 F0x007B4AC0 PC1.0 F0x007B4BE0 XB1.0 ?.
    virtual ~NiPSysModifierActiveCtlr();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysModifierActiveCtlr* dest,
        NiCloningProcess& cloning);
};

#endif
