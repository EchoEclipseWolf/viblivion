// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiColorExtraData.h).
#ifndef GAMEBRYO_NICOLOREXTRADATA_H
#define GAMEBRYO_NICOLOREXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"

// Type location src: OR PDB.
// CLASS NiColorExtraData. Name src: EXE
class NiColorExtraData : public NiExtraData
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730560 XB1.2.1 0x8263CBB0 PC1.2 0x0090D7A0 PC1.1 0x007DEAE0 PC1.0 0x007DEA60 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00730530 XB1.2.1 0x8263CB28 PC1.2 0x0090D770 PC1.1 0x007DEAA0 PC1.0 0x007DEA20 XB1.0 ?.
    NiDeclareRTTI;

protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8263CAA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiColorExtraData() { m_kColorA = NiColorA::BLACK; }
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007DEC40 PC1.0 0x007DEBC0 XB1.0 ? NiColorExtraData::~NiColorExtraData.
    virtual ~NiColorExtraData() {}
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007306B0 XB1.2.1 0x8263CB38 PC1.2 0x0090D8F0 PC1.1 0x007DEC50 PC1.0 0x007DEBD0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007305F0 XB1.2.1 0x8263CBF8 PC1.2 0x0090D830 PC1.1 0x007DEB80 PC1.0 0x007DEB00 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730660 XB1.2.1 0x8263CA60 PC1.2 0x0090D8A0 PC1.1 0x007DEC00 PC1.0 0x007DEB80 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730780 XB1.2.1 ? PC1.2 0x0090D9C0 PC1.1 0x007DED10 PC1.0 0x007DEC90 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007307B0 XB1.2.1 0x8263CD68 PC1.2 0x0090D9F0 PC1.1 0x007DED40 PC1.0 0x007DECC0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00730540 XB1.2.1 ? PC1.2 0x0090D780 PC1.1 0x007DEAB0 PC1.0 0x007DEA30 XB1.0 ?.
    void SetValue(NiColorA value);
    void SetValue(const NiColor kColor);

protected:
    NiColorA m_kColorA; // 0C. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColorA GetValue() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRed(const float fRed);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGreen(const float fGreen);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBlue(const float fBlue);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAlpha(const float fAlpha);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRed() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetGreen() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBlue() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetAlpha() const;
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiColorExtraData* dest, NiCloningProcess& cloning);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor GetValueColor3() const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiColorA NiColorExtraData::GetValue() const
{
    return m_kColorA;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColorExtraData::SetRed(const float fRed)
{
    m_kColorA.r = fRed;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColorExtraData::SetGreen(const float fGreen)
{
    m_kColorA.g = fGreen;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColorExtraData::SetBlue(const float fBlue)
{
    m_kColorA.b = fBlue;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColorExtraData::SetAlpha(const float fAlpha)
{
    m_kColorA.a = fAlpha;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiColorExtraData::GetRed() const
{
    return m_kColorA.r;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiColorExtraData::GetGreen() const
{
    return m_kColorA.g;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiColorExtraData::GetBlue() const
{
    return m_kColorA.b;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiColorExtraData::GetAlpha() const
{
    return m_kColorA.a;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiColor NiColorExtraData::GetValueColor3() const
{
    NiColor kColor(m_kColorA.r, m_kColorA.g, m_kColorA.b);
    return kColor;
}

#endif
