// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSwitchStringExtraData.h).
#ifndef GAMEBRYO_NISWITCHSTRINGEXTRADATA_H
#define GAMEBRYO_NISWITCHSTRINGEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"

// Type location src: OR PDB.
// CLASS NiSwitchStringExtraData. Name src: EXE
class NiSwitchStringExtraData : public NiExtraData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char** GetValue() const { return m_ppcValue; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073C710 XB1.2.1 0x82638470 PC1.2 0x0090A3C0 PC1.1 0x007E34D0 PC1.0 0x007E3380 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073C5D0 XB1.2.1 0x826382C0 PC1.2 0x0090A280 PC1.1 0x007E33C0 PC1.0 0x007E3270 XB1.0 ?.
    NiDeclareRTTI;

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSwitchStringExtraData() { m_ppcValue = 0; m_uiSize = 0; m_iIndex = -1; }
public:
    // Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073C5E0 XB1.2.1 0x826382D0 PC1.2 0x0090A290 PC1.1 0x007E3640 PC1.0 0x007E34F0 XB1.0 ?.
    virtual ~NiSwitchStringExtraData();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073C890 XB1.2.1 0x82638538 PC1.2 0x0090A540 PC1.1 0x007E3690 PC1.0 0x007E3540 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073C930 XB1.2.1 0x826385A8 PC1.2 0x0090A5E0 PC1.1 0x007E3720 PC1.0 0x007E35D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073C9E0 XB1.2.1 0x82638688 PC1.2 0x0090A690 PC1.1 0x007E37C0 PC1.0 0x007E3670 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073C7A0 XB1.2.1 0x826381B0 PC1.2 0x0090A450 PC1.1 0x007E3550 PC1.0 0x007E3400 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073CA60 XB1.2.1 0x82638730 PC1.2 0x0090A710 PC1.1 0x007E3840 PC1.0 0x007E36F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

protected:
    UInt32 m_uiSize;   // 0C. Name src: Gamebryo 1.2.2.6
    char** m_ppcValue; // 10. Name src: Gamebryo 1.2.2.6
    SInt32 m_iIndex;   // 14. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0073C630 XB1.2.1 0x82638340 PC1.2 0x0090A2E0 PC1.1 0x007E33D0 PC1.0 0x007E3280 XB1.0 ?.
    void CopyMembers(NiSwitchStringExtraData* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActiveIndex(const int iIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const int GetActiveIndex() const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSwitchStringExtraData::SetActiveIndex(const int iIndex)
{
    m_iIndex = iIndex;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const int NiSwitchStringExtraData::GetActiveIndex() const
{
    return m_iIndex;
}

// Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073C5E0 XB1.2.1 0x826382D0 PC1.2 0x0090A290 PC1.1 0x007E3640 PC1.0 0x007E34F0 XB1.0 ?.
inline NiSwitchStringExtraData::~NiSwitchStringExtraData()
{
    for (unsigned int i=0; i < m_uiSize; i++)
    {
        NiFree(m_ppcValue[i]);
    }
    NiFree(m_ppcValue);
    m_ppcValue = NULL;
}

#endif
