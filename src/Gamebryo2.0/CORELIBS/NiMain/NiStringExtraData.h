// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiStringExtraData.h).
#ifndef GAMEBRYO_NISTRINGEXTRADATA_H
#define GAMEBRYO_NISTRINGEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "SDK/BSMemory/MemoryHeap.h"

// Type location src: OR PDB.
// CLASS NiStringExtraData. Name src: EXE
class NiStringExtraData : public NiExtraData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetValue() const { return m_pString; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716B20 XB1.2.1 0x8260ABB0 PC1.2 0x008E24A0 PC1.1 0x00729D30 PC1.0 0x00729F70 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00716AB0 XB1.2.1 0x8260AB28 PC1.2 0x008E2430 PC1.1 0x00729CA0 PC1.0 0x00729EE0 XB1.0 ?.
    NiDeclareRTTI;

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStringExtraData() { m_pString = 0; }
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00729E70 PC1.0 0x0072A0B0 XB1.0 ?.
    virtual ~NiStringExtraData()
    {
        operator delete(m_pString);
        m_pString = 0;
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716C90 XB1.2.1 0x8260AC90 PC1.2 0x008E2600 PC1.1 0x00729EA0 PC1.0 0x0072A0E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716BA0 XB1.2.1 0x8260AA18 PC1.2 0x008E2520 PC1.1 0x00729DA0 PC1.0 0x00729FE0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716BD0 XB1.2.1 0x8260AA60 PC1.2 0x008E2540 PC1.1 0x00729DC0 PC1.0 0x0072A000 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716BF0 XB1.2.1 ? PC1.2 0x008E2560 PC1.1 0x00729DE0 PC1.0 0x0072A020 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 ("m_kString" -> "m_pString"; m_kString -> m_pString).
    // FUNCTION PC1.2.1 0x00716D20 XB1.2.1 0x8260ACF8 PC1.2 0x008E2690 PC1.1 0x00729F20 PC1.0 0x0072A160 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

protected:
    char* m_pString; // 0C. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00716AC0 XB1.2.1 0x8260AB38 PC1.2 0x008E2440 PC1.1 0x00729CB0 PC1.0 0x00729EF0 XB1.0 ?.
    void CopyMembers(NiStringExtraData* dest, NiCloningProcess& cloning);
};

#endif
