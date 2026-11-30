// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiVertWeightsExtraData.h).
#ifndef GAMEBRYO_NIVERTWEIGHTSEXTRADATA_H
#define GAMEBRYO_NIVERTWEIGHTSEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"

// Legacy vertex weights are consumed from old streams but no longer retained.
// Type location src: OR PDB.
// CLASS NiVertWeightsExtraData. Name src: EXE
class NiVertWeightsExtraData : public NiExtraData
{
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVertWeightsExtraData() {}
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730B70 XB1.2.1 ? PC1.2 0x00901000 PC1.1 0x0078BE60 PC1.0 0x0078C0C0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00730B60 XB1.2.1 ? PC1.2 0x00900FF0 PC1.1 0x0078BE50 PC1.0 0x0078C0B0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0078BEF0 PC1.0 0x0078C150 XB1.0 ? NiVertWeightsExtraData::~NiVertWeightsExtraData.
    virtual ~NiVertWeightsExtraData() {}
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730C20 XB1.2.1 0x82629EE8 PC1.2 0x009010B0 PC1.1 0x0078BF00 PC1.0 0x0078C160 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730CA0 XB1.2.1 0x8262A010 PC1.2 0x00901130 PC1.1 0x0078BF80 PC1.0 0x0078C1E0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730BD0 XB1.2.1 0x82629EA8 PC1.2 0x00901060 PC1.1 0x0078BEB0 PC1.0 0x0078C110 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00730D30 XB1.2.1 0x8262A0B0 PC1.2 0x009011C0 PC1.1 0x0078C010 PC1.0 0x0078C270 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiVertWeightsExtraData* pkDest, NiCloningProcess& kCloning);
};

#endif
