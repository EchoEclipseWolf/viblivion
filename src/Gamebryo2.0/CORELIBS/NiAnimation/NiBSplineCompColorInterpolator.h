// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompColorInterpolator.h).
#ifndef GAMEBRYO_NIBSPLINECOMPCOLORINTERPOLATOR_H
#define GAMEBRYO_NIBSPLINECOMPCOLORINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiObject;

class NiObjectNET;

class NiColorA;

class NiStream;

class NiCloningProcess;

class NiBSplineBasisData;

// Type location src: OR PDB.
// CLASS NiBSplineCompColorInterpolator. Name src: EXE
class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6570 XB1.2.1 0x8268FAC0 PC1.2 0x00982550 PC1.1 0x00786460 PC1.0 0x007866E0 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBSplineCompColorInterpolator(NiBSplineData* data = 0,
        UInt32 handle = NiBSplineData::INVALID_HANDLE,
        NiBSplineBasisData* basisData = 0)
        : NiBSplineColorInterpolator(data, handle, basisData)
    { m_afCompScalars[0] = NI_INFINITY; m_afCompScalars[1] = NI_INFINITY; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E6370 XB1.2.1 ? PC1.2 0x00982320 PC1.1 0x00786240 PC1.0 0x007864E0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E64C0 XB1.2.1 0x8268FA30 PC1.2 0x009824A0 PC1.1 0x007863C0 PC1.0 0x00786640 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBSplineCompColorInterpolator* pkDest, NiCloningProcess& kCloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E65F0 XB1.2.1 0x8268FB48 PC1.2 0x009825D0 PC1.1 0x007864D0 PC1.0 0x00786750 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6380 XB1.2.1 0x8268F858 PC1.2 0x00982040 PC1.1 F0x00786250 PC1.0 0x00785AA0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6630 XB1.2.1 0x8268FBA8 PC1.2 0x00982610 PC1.1 0x00786510 PC1.0 0x00786790 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E5D50 XB1.2.1 ? PC1.2 F0x00982330 PC1.1 0x00786260 PC1.0 F0x007864F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6390 XB1.2.1 0x8268F860 PC1.2 0x00982350 PC1.1 0x00786280 PC1.0 0x00786510 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E6670 XB1.2.1 0x8268FC08 PC1.2 0x00982650 PC1.1 0x00786550 PC1.0 0x007867D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool UsesCompressedControlPoints() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E63D0 XB1.2.1 0x8268F8F0 PC1.2 0x009823B0 PC1.1 0x007862E0 PC1.0 0x00786560 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
    // FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
    virtual ~NiBSplineCompColorInterpolator();

    enum
    {
        COLORA_OFFSET = 0,
        COLORA_RANGE,
        NUM_SCALARS
    };
protected:
    float m_afCompScalars[NUM_SCALARS];                     // 34. Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetHalfRange(unsigned short usChannel) const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetOffset(unsigned short usChannel) const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHalfRange(float fHalfRange, unsigned short usChannel);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOffset(float fOffset, unsigned short usChannel);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBSplineCompColorInterpolator::GetHalfRange(
    unsigned short usChannel) const
{
    switch (usChannel)
    {
        case COLORA:
            return m_afCompScalars[COLORA_RANGE];
    }
    return NI_INFINITY;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBSplineCompColorInterpolator::GetOffset(
    unsigned short usChannel) const
{
    switch (usChannel)
    {
        case COLORA:
            return m_afCompScalars[COLORA_OFFSET];
    }
    return NI_INFINITY;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompColorInterpolator::SetHalfRange(float fHalfRange, 
    unsigned short usChannel)
{
    switch (usChannel)
    {
        case COLORA:
            m_afCompScalars[COLORA_RANGE] = fHalfRange;
            break;
    }
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompColorInterpolator::SetOffset(float fOffset,
    unsigned short usChannel)
{
    switch (usChannel)
    {
        case COLORA:
            m_afCompScalars[COLORA_OFFSET] = fOffset;
            break;
    }
}

#endif
