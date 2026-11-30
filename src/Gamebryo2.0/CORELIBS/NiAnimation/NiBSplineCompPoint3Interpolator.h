// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompPoint3Interpolator.h).
#ifndef GAMEBRYO_NIBSPLINECOMPPOINT3INTERPOLATOR_H
#define GAMEBRYO_NIBSPLINECOMPPOINT3INTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplinePoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiObject;

class NiObjectNET;

class NiStream;

class NiPoint3;

class NiCloningProcess;

class NiBSplineBasisData;

// Type location src: OR PDB.
// CLASS NiBSplineCompPoint3Interpolator. Name src: EXE
class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5F40 XB1.2.1 0x8268F300 PC1.2 0x00981EE0 PC1.1 0x00785E50 PC1.0 0x007860F0 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBSplineCompPoint3Interpolator(NiBSplineData* data = 0,
        UInt32 handle = NiBSplineData::INVALID_HANDLE,
        NiBSplineBasisData* basisData = 0)
        : NiBSplinePoint3Interpolator(data, handle, basisData)
    { m_afCompScalars[0] = NI_INFINITY; m_afCompScalars[1] = NI_INFINITY; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E5D40 XB1.2.1 ? PC1.2 0x00981D00 PC1.1 0x00785C80 PC1.0 0x00785F20 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5E90 XB1.2.1 0x8268F270 PC1.2 0x00981E30 PC1.1 0x00785DB0 PC1.0 0x00786050 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBSplineCompPoint3Interpolator* pkDest, NiCloningProcess& kCloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5FC0 XB1.2.1 0x8268F388 PC1.2 0x00981F60 PC1.1 0x00785EC0 PC1.0 0x00786160 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6000 XB1.2.1 0x8268F3E8 PC1.2 0x00981FA0 PC1.1 0x00785F00 PC1.0 0x007861A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E5D50 XB1.2.1 ? PC1.2 F0x00982330 PC1.1 F0x00786260 PC1.0 F0x007864F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E6380 XB1.2.1 ? PC1.2 F0x00982040 PC1.1 F0x00786250 PC1.0 F0x00785AA0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5D70 XB1.2.1 0x8268F0C8 PC1.2 0x00981D10 PC1.1 0x00785C90 PC1.0 0x00785F30 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E6040 XB1.2.1 0x8268F448 PC1.2 0x00981FE0 PC1.1 0x00785F40 PC1.0 0x007861E0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool UsesCompressedControlPoints() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5DB0 XB1.2.1 0x8268F158 PC1.2 0x00981D50 PC1.1 0x00785CE0 PC1.0 0x00785F80 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
    // FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
    virtual ~NiBSplineCompPoint3Interpolator();

    enum
    {
        POINT3_OFFSET = 0,
        POINT3_RANGE,
        NUM_SCALARS
    };
protected:
    float m_afCompScalars[NUM_SCALARS];                     // 2C. Name src: Gamebryo 1.2.2.6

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
inline float NiBSplineCompPoint3Interpolator::GetHalfRange(
    unsigned short usChannel) const
{
    switch (usChannel)
    {
        case POINT3:
            return m_afCompScalars[POINT3_RANGE];
    }
    return NI_INFINITY;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBSplineCompPoint3Interpolator::GetOffset(
    unsigned short usChannel) const
{
    switch (usChannel)
    {
        case POINT3:
            return m_afCompScalars[POINT3_OFFSET];
    }
    return NI_INFINITY;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompPoint3Interpolator::SetHalfRange(float fHalfRange, 
    unsigned short usChannel)
{
    switch (usChannel)
    {
        case POINT3:
            m_afCompScalars[POINT3_RANGE] = fHalfRange;
            break;
    }
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompPoint3Interpolator::SetOffset(float fOffset,
    unsigned short usChannel)
{
    switch (usChannel)
    {
        case POINT3:
            m_afCompScalars[POINT3_OFFSET] = fOffset;
            break;
    }
}

#endif
