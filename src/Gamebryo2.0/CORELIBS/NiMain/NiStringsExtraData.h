// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiStringsExtraData.h).
#ifndef GAMEBRYO_NISTRINGSEXTRADATA_H
#define GAMEBRYO_NISTRINGSEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"

// Type location src: OR PDB.
// CLASS NiStringsExtraData. Name src: EXE
class NiStringsExtraData : public NiExtraData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetValue(UInt32 uiIndex) const { return m_ppcValue[uiIndex]; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073CD30 XB1.2.1 0x82638BE8 PC1.2 0x0090A9E0 PC1.1 0x007E3AF0 PC1.0 0x007E39A0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073CC10 XB1.2.1 0x82638A58 PC1.2 0x0090A8C0 PC1.1 0x007E39F0 PC1.0 0x007E38A0 XB1.0 ?.
    NiDeclareRTTI;

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStringsExtraData() { m_ppcValue = 0; m_uiSize = 0; }
public:
    // Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073CC20 XB1.2.1 0x82638A68 PC1.2 0x0090A8D0 PC1.1 0x007E3C50 PC1.0 0x007E3B00 XB1.0 ?.
    virtual ~NiStringsExtraData();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073CEA0 XB1.2.1 0x82638CA8 PC1.2 0x0090AB50 PC1.1 0x007E3CA0 PC1.0 0x007E3B50 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073CF30 XB1.2.1 0x82638D98 PC1.2 0x0090ABE0 PC1.1 0x007E3D20 PC1.0 0x007E3BD0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073CFD0 XB1.2.1 0x82638D10 PC1.2 0x0090AC80 PC1.1 0x007E3DB0 PC1.0 0x007E3C60 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073CDB0 XB1.2.1 0x82638958 PC1.2 0x0090AA60 PC1.1 0x007E3B70 PC1.0 0x007E3A20 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073D030 XB1.2.1 0x82638E68 PC1.2 0x0090ACE0 PC1.1 0x007E3E10 PC1.0 0x007E3CC0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

protected:
    UInt32 m_uiSize;   // 0C. Name src: Gamebryo 1.2.2.6
    char** m_ppcValue; // 10. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0073CC70 XB1.2.1 0x82638AD8 PC1.2 0x0090A920 PC1.1 0x007E3A00 PC1.0 0x007E38B0 XB1.0 ?.
    void CopyMembers(NiStringsExtraData* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetArray(unsigned int &uiSize, char** &ppcValue) const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiStringsExtraData::GetArray(unsigned int &uiSize,
                                               char** &ppcValue) const
{
    uiSize = m_uiSize;
    ppcValue = m_ppcValue;
}

// Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073CC20 XB1.2.1 0x82638A68 PC1.2 0x0090A8D0 PC1.1 0x007E3C50 PC1.0 0x007E3B00 XB1.0 ?.
inline NiStringsExtraData::~NiStringsExtraData()
{
    for (unsigned int i=0; i < m_uiSize; i++)
    {
        NiFree(m_ppcValue[i]);
    }
    NiFree(m_ppcValue);
    m_ppcValue = NULL;
}

#endif
