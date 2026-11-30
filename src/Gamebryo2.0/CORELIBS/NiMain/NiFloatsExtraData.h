// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiFloatsExtraData.h).
#ifndef GAMEBRYO_NIFLOATSEXTRADATA_H
#define GAMEBRYO_NIFLOATSEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "SDK/BSMemory/MemoryHeap.h"

// Type location src: OR PDB.
// CLASS NiFloatsExtraData. Name src: EXE
class NiFloatsExtraData : public NiExtraData
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730150 XB1.2.1 0x8263C4A8 PC1.2 0x0090D1C0 PC1.1 0x007DE790 PC1.0 0x007DE6D0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00730080 XB1.2.1 0x8263C430 PC1.2 0x0090D0F0 PC1.1 0x007DE6D0 PC1.0 0x007DE680 XB1.0 ?.
    NiDeclareRTTI;

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatsExtraData() { m_pfValue = 0; m_uiSize = 0; }
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007DE8C0 PC1.0 0x007DE7E0 XB1.0 ?.
    virtual ~NiFloatsExtraData()
    {
        delete[] m_pfValue;
        m_pfValue = 0;
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730280 XB1.2.1 0x8263C440 PC1.2 0x0090D2F0 PC1.1 0x007DE8F0 PC1.0 0x007DE810 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730310 XB1.2.1 0x8263C600 PC1.2 0x0090D380 PC1.1 0x007E6390 PC1.0 F0x007E6220 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007303A0 XB1.2.1 0x8263C588 PC1.2 F0x0090CF60 PC1.1 0x007E6410 PC1.0 0x007DE890 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007301D0 XB1.2.1 ? PC1.2 0x0090D240 PC1.1 0x007DE830 PC1.0 0x007DE750 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00730400 XB1.2.1 0x8263C6B0 PC1.2 0x0090D410 PC1.1 0x007DE970 PC1.0 0x007DE8F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00730240 XB1.2.1 0x8263C518 PC1.2 0x0090D2B0 PC1.1 0x007DE8A0 PC1.0 0x007DE7C0 XB1.0 ?.
    bool SetValue(UInt32 uiIndex, float fValue);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007300B0 XB1.2.1 0x8263C2B0 PC1.2 0x0090D120 PC1.1 0x007DE700 PC1.0 0x007DE6B0 XB1.0 ?.
    float GetValue(UInt32 uiIndex) const;

protected:
    UInt32 m_uiSize;  // 0C. Name src: Gamebryo 1.2.2.6
    float* m_pfValue; // 10. Name src: Gamebryo 1.2.2.6

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007300D0 XB1.2.1 0x8263C2D8 PC1.2 0x0090D140 PC1.1 0x007DE720 PC1.0 0x007E5FF0 XB1.0 ?.
    void CopyMembers(NiFloatsExtraData* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetArray(unsigned int &uiSize, float* &pfValue) const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetArray(const unsigned int uiSize, const float* pfValue);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFloatsExtraData::GetArray(unsigned int &uiSize,
                                        float* &pfValue) const
{
    uiSize = m_uiSize;
    pfValue = m_pfValue;
}

#endif
