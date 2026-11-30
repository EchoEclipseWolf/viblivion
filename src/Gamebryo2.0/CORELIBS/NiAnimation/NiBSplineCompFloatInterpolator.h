// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompFloatInterpolator.h).
#ifndef GAMEBRYO_NIBSPLINECOMPFLOATINTERPOLATOR_H
#define GAMEBRYO_NIBSPLINECOMPFLOATINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiObject;

class NiObjectNET;

class NiStream;

class NiCloningProcess;

class NiBSplineBasisData;

// Type location src: OR PDB.
// CLASS NiBSplineCompFloatInterpolator. Name src: EXE
class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6220 XB1.2.1 0x8268F698 PC1.2 0x009821D0 PC1.1 0x00786100 PC1.0 0x007863A0 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBSplineCompFloatInterpolator(NiBSplineData* data = 0,
        UInt32 handle = NiBSplineData::INVALID_HANDLE,
        NiBSplineBasisData* basisData = 0)
        : NiBSplineFloatInterpolator(data, handle, basisData)
    { m_afCompScalars[0] = NI_INFINITY; m_afCompScalars[1] = NI_INFINITY; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E6090 XB1.2.1 ? PC1.2 0x00982030 PC1.1 0x00785F90 PC1.0 0x00786230 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6170 XB1.2.1 0x8268F608 PC1.2 0x00982120 PC1.1 0x00786060 PC1.0 0x00786300 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBSplineCompFloatInterpolator* pkDest, NiCloningProcess& kCloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E62A0 XB1.2.1 0x8268F720 PC1.2 0x00982250 PC1.1 0x00786170 PC1.0 0x00786410 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E62E0 XB1.2.1 0x8268F780 PC1.2 0x00982290 PC1.1 0x007861B0 PC1.0 0x00786450 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5D50 XB1.2.1 0x8268EB68 PC1.2 0x00982330 PC1.1 F0x00786260 PC1.0 0x007864F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E6380 XB1.2.1 ? PC1.2 F0x00982040 PC1.1 0x00786250 PC1.0 F0x00785AA0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E60A0 XB1.2.1 0x8268F4C0 PC1.2 0x00982050 PC1.1 0x00785FA0 PC1.0 0x00786240 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E6320 XB1.2.1 0x8268F7E0 PC1.2 0x009822D0 PC1.1 0x007861F0 PC1.0 0x00786490 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool UsesCompressedControlPoints() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E60E0 XB1.2.1 0x8268F550 PC1.2 0x00982090 PC1.1 0x00785FF0 PC1.0 0x00786290 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& kValue);
    // FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
    virtual ~NiBSplineCompFloatInterpolator();

    enum
    {
        FLOAT_OFFSET = 0,
        FLOAT_RANGE,
        NUM_SCALARS
    };
protected:
    float m_afCompScalars[NUM_SCALARS];                     // 24. Name src: Gamebryo 1.2.2.6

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
inline float NiBSplineCompFloatInterpolator::GetHalfRange(
    unsigned short usChannel) const
{
    switch (usChannel)
    {
        case FLOAT:
            return m_afCompScalars[FLOAT_RANGE];
    }
    return NI_INFINITY;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBSplineCompFloatInterpolator::GetOffset(
    unsigned short usChannel) const
{
    switch (usChannel)
    {
        case FLOAT:
            return m_afCompScalars[FLOAT_OFFSET];
    }
    return NI_INFINITY;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompFloatInterpolator::SetHalfRange(float fHalfRange, 
    unsigned short usChannel)
{
    switch (usChannel)
    {
        case FLOAT:
            m_afCompScalars[FLOAT_RANGE] = fHalfRange;
            break;
    }
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompFloatInterpolator::SetOffset(float fOffset,
    unsigned short usChannel)
{
    switch (usChannel)
    {
        case FLOAT:
            m_afCompScalars[FLOAT_OFFSET] = fOffset;
            break;
    }
}

#endif
