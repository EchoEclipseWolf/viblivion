// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h).
#ifndef GAMEBRYO_NITEXTKEYEXTRADATA_H
#define GAMEBRYO_NITEXTKEYEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"

// Type location src: OR PDB.
// CLASS NiTextKeyExtraData. Name src: EXE
class NiTextKeyExtraData : public NiExtraData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTextKey* GetKeys(unsigned int& uiNumKeys) const
        { uiNumKeys = m_uiNumKeys; return m_pKeys; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7450 XB1.2.1 0x8267EB90 PC1.2 0x00973AF0 PC1.1 0x007775E0 PC1.0 0x00777870 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D7440 XB1.2.1 0x8267EB80 PC1.2 0x00973AE0 PC1.1 0x007775D0 PC1.0 0x00777860 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTextKeyExtraData() { m_uiNumKeys = 0; m_pKeys = 0; }
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7540 XB1.2.1 0x8267EEB0 PC1.2 0x00973BE0 PC1.1 0x007777F0 PC1.0 0x00777A80 XB1.0 ?.
    virtual ~NiTextKeyExtraData();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D76F0 XB1.2.1 0x8267EF28 PC1.2 0x00973D90 PC1.1 0x00777860 PC1.0 0x00777AF0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7780 XB1.2.1 0x8267EF90 PC1.2 0x00973E20 PC1.1 0x007778E0 PC1.0 0x00777B70 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7890 XB1.2.1 0x8267EE28 PC1.2 0x00973F30 PC1.1 0x007779C0 PC1.0 0x00777C50 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D74D0 XB1.2.1 0x8267EC00 PC1.2 0x00973B70 PC1.1 0x00777660 PC1.0 0x007778F0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D78F0 XB1.2.1 0x8267F090 PC1.2 0x00973F90 PC1.1 0x00777A20 PC1.0 0x00777CB0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

protected:
    UInt32 m_uiNumKeys;     // 0C. Name src: Gamebryo 1.2.2.6
    NiTextKey* m_pKeys;  // 10. Name src: Gamebryo 1.2.2.6

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsExactKindOf -> NiTextKeyExtraData::IsExactKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x006D75C0 XB1.2.1 0x8267ED00 PC1.2 0x00973C60 PC1.1 0x007776D0 PC1.0 0x00777960 XB1.0 ?.
    void CopyMembers(NiTextKeyExtraData* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetKeys (NiTextKey* pKeys, unsigned int uiNumKeys);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextKeyExtraData::SetKeys (NiTextKey* pKeys,
    unsigned int uiNumKeys)
{
    m_uiNumKeys = uiNumKeys;
    m_pKeys = pKeys;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7540 XB1.2.1 0x8267EEB0 PC1.2 0x00973BE0 PC1.1 0x007777F0 PC1.0 0x00777A80 XB1.0 ?.
inline NiTextKeyExtraData::~NiTextKeyExtraData()
{
    delete[] m_pKeys;
}

#endif
