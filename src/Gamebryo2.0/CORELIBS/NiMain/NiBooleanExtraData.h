// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBooleanExtraData.h).
#ifndef GAMEBRYO_NIBOOLEANEXTRADATA_H
#define GAMEBRYO_NIBOOLEANEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"

// Type location src: OR PDB.
// CLASS NiBooleanExtraData. Name src: EXE
class NiBooleanExtraData : public NiExtraData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetValue() const { return m_bValue; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetValue(bool v) { m_bValue = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741D00 XB1.2.1 0x8263D6B8 PC1.2 0x0090E120 PC1.1 0x007E7470 PC1.0 0x007E7300 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00741CF0 XB1.2.1 0x8263D638 PC1.2 0x0090E110 PC1.1 0x007E7460 PC1.0 0x007E72F0 XB1.0 ?.
    NiDeclareRTTI;

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBooleanExtraData() { m_bValue = false; }
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007E7520 PC1.0 0x007E73C0 XB1.0 ? NiBooleanExtraData::~NiBooleanExtraData.
    virtual ~NiBooleanExtraData() {}
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741DD0 XB1.2.1 0x8263D648 PC1.2 0x0090E200 PC1.1 0x007E7530 PC1.0 0x007E73D0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741E60 XB1.2.1 0x8263D788 PC1.2 0x0090E290 PC1.1 0x007E75B0 PC1.0 0x007E7450 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 0x0090E1A0 PC1.1 F0x007DE810 PC1.0 0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741EB0 XB1.2.1 0x8263D800 PC1.2 0x0090E2E0 PC1.1 0x007E7600 PC1.0 0x007E74A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741D80 XB1.2.1 ? PC1.2 0x0090E1B0 PC1.1 0x007E74E0 PC1.0 0x007E7380 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00741F00 XB1.2.1 0x8263D868 PC1.2 0x0090E330 PC1.1 0x007E7640 PC1.0 0x007E74E0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

protected:
    bool m_bValue; // 0C. Name src: Gamebryo 1.2.2.6
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBooleanExtraData* dest, NiCloningProcess& cloning);
};

#endif
