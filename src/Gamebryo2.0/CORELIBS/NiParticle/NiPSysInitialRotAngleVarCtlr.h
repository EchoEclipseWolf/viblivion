// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotAngleVarCtlr.h).
#ifndef GAMEBRYO_NIPSYSINITIALROTANGLEVARCTLR_H
#define GAMEBRYO_NIPSYSINITIALROTANGLEVARCTLR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.h"
#include "Types.h"

class NiCloningProcess;
class NiObjectNET;

// Type location src: OR PDB.
// CLASS NiPSysInitialRotAngleVarCtlr. Name src: EXE
class NiPSysInitialRotAngleVarCtlr : public NiPSysModifierFloatCtlr
{
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysInitialRotAngleVarCtlr() {}
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00756AB0 XB1.2.1 ? PC1.2 0x0091C070 PC1.1 0x007AA220 PC1.0 0x007AA3E0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00756AE0 XB1.2.1 ? PC1.2 0x0091C090 PC1.1 0x007AA240 PC1.0 0x007AA400 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00756B10 XB1.2.1 0x82652728 PC1.2 F0x0091BEC0 PC1.1 F0x007AA3D0 PC1.0 0x007AA430 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00756B60 XB1.2.1 0x82652788 PC1.2 F0x0091BF10 PC1.1 0x007AA2E0 PC1.0 0x007AA480 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (-{; -}; m_kModifierName);NIASSERT(pkModifier -> m_pcModifierName).
    // FUNCTION PC1.2.1 F0x007568B0 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AA370 PC1.0 F0x007AA1F0 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00756AC0 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 F0x007AB1B0 PC1.0 F0x007AB290 XB1.0 ?.
    virtual void GetTargetFloatValue(float& fValue);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00756AD0 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 F0x007AB1C0 PC1.0 F0x007AB2A0 XB1.0 ?.
    virtual void SetTargetFloatValue(float fValue);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysInitialRotAngleVarCtlr* dest, NiCloningProcess& cloning);
};

#endif
