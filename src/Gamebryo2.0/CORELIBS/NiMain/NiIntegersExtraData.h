// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiIntegersExtraData.h).
#ifndef GAMEBRYO_NIINTEGERSEXTRADATA_H
#define GAMEBRYO_NIINTEGERSEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "SDK/BSMemory/MemoryHeap.h"

// Type location src: OR PDB.
// CLASS NiIntegersExtraData. Name src: EXE
class NiIntegersExtraData : public NiExtraData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32* GetValue() const { return m_piValue; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740A10 XB1.2.1 0x8263B9B0 PC1.2 0x0090CDB0 PC1.1 0x007E61D0 PC1.0 0x007E6060 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00740980 XB1.2.1 0x8263B938 PC1.2 0x0090CD20 PC1.1 0x007E61C0 PC1.0 0x007E5FE0 XB1.0 ?.
    NiDeclareRTTI;

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiIntegersExtraData() { m_piValue = 0; m_uiSize = 0; }
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007E62E0 PC1.0 0x007E6170 XB1.0 ?.
    virtual ~NiIntegersExtraData()
    {
        delete[] m_piValue;
        m_piValue = 0;
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740B30 XB1.2.1 0x8263B948 PC1.2 0x0090CED0 PC1.1 0x007E6310 PC1.0 0x007E61A0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00730310 XB1.2.1 ? PC1.2 F0x0090D380 PC1.1 F0x007E6390 PC1.0 0x007E6220 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007303A0 XB1.2.1 ? PC1.2 0x0090CF60 PC1.1 F0x007E6410 PC1.0 F0x007DE890 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740A90 XB1.2.1 ? PC1.2 0x0090CE30 PC1.1 0x007E6250 PC1.0 0x007E60E0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00740BC0 XB1.2.1 0x8263BA90 PC1.2 0x0090CFC0 PC1.1 0x007E6470 PC1.0 0x007E62A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

protected:
    UInt32 m_uiSize;  // 0C. Name src: Gamebryo 1.2.2.6
    SInt32* m_piValue; // 10. Name src: Gamebryo 1.2.2.6

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740990 XB1.2.1 0x8263B7E0 PC1.2 0x0090CD30 PC1.1 F0x007DE720 PC1.0 F0x007E5FF0 XB1.0 ?.
    void CopyMembers(NiIntegersExtraData* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetArray(unsigned int &uiSize, int* &piValue) const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetArray(const unsigned int uiSize, const int* piValue);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetValue(const unsigned int uiIndex, int iValue);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiIntegersExtraData::GetArray(unsigned int &uiSize,
                                                int* &piValue) const
{
    uiSize = m_uiSize;
    piValue = m_piValue;
}

#endif
