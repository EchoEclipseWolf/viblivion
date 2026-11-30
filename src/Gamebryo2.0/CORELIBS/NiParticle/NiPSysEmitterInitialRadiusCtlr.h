// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterInitialRadiusCtlr.h).
#ifndef GAMEBRYO_NIPSYSEMITTERINITIALRADIUSCTLR_H
#define GAMEBRYO_NIPSYSEMITTERINITIALRADIUSCTLR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.h"
#include "Types.h"

class NiCloningProcess;
class NiObjectNET;

// Type location src: OR PDB.
// CLASS NiPSysEmitterInitialRadiusCtlr. Name src: EXE
class NiPSysEmitterInitialRadiusCtlr : public NiPSysModifierFloatCtlr
{
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysEmitterInitialRadiusCtlr() {}
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00758010 XB1.2.1 ? PC1.2 0x0091D690 PC1.1 0x007AB7E0 PC1.0 0x007AB8A0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758040 XB1.2.1 ? PC1.2 0x0091D6C0 PC1.1 0x007AB810 PC1.0 0x007AB8D0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758070 XB1.2.1 0x82654730 PC1.2 F0x0091BEC0 PC1.1 0x007AB740 PC1.0 0x007AB900 XB1.0 ?.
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
    // FUNCTION PC1.2.1 0x007580C0 XB1.2.1 ? PC1.2 F0x0091BF10 PC1.1 0x007AB890 PC1.0 0x007AB950 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -assert(pkModifier);).
    // FUNCTION PC1.2.1 F0x00758250 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AB930 PC1.0 F0x007ABAE0 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758020 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 0x007AB6F0 PC1.0 0x007AB8B0 XB1.0 ?.
    virtual void GetTargetFloatValue(float& fValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758030 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 0x007AB700 PC1.0 0x007AB8C0 XB1.0 ?.
    virtual void SetTargetFloatValue(float fValue);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysEmitterInitialRadiusCtlr* dest, NiCloningProcess& cloning);
};

#endif
