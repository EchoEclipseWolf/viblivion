// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterDeclinationCtlr.h).
#ifndef GAMEBRYO_NIPSYSEMITTERDECLINATIONCTLR_H
#define GAMEBRYO_NIPSYSEMITTERDECLINATIONCTLR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.h"
#include "Types.h"

class NiCloningProcess;
class NiObjectNET;

// Type location src: OR PDB.
// CLASS NiPSysEmitterDeclinationCtlr. Name src: EXE
class NiPSysEmitterDeclinationCtlr : public NiPSysModifierFloatCtlr
{
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysEmitterDeclinationCtlr() {}
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00758200 XB1.2.1 ? PC1.2 0x0091D890 PC1.1 0x007ABA30 PC1.0 0x007ABA90 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758220 XB1.2.1 ? PC1.2 0x0091D8B0 PC1.1 0x007ABA40 PC1.0 0x007ABAB0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007582B0 XB1.2.1 ? PC1.2 F0x0091BEC0 PC1.1 0x007ABA70 PC1.0 0x007ABB40 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00758300 XB1.2.1 ? PC1.2 F0x0091BF10 PC1.1 0x007ABAC0 PC1.0 0x007ABB90 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -assert(pkModifier);).
    // FUNCTION PC1.2.1 F0x00758250 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AB930 PC1.0 F0x007ABAE0 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00757B40 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 0x007AB310 PC1.0 0x007AB3F0 XB1.0 ?.
    virtual void GetTargetFloatValue(float& fValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758210 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 0x007AB320 PC1.0 0x007ABAA0 XB1.0 ?.
    virtual void SetTargetFloatValue(float fValue);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysEmitterDeclinationCtlr* dest, NiCloningProcess& cloning);
};

#endif
