// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompTransformInterpolator.h).
#ifndef GAMEBRYO_NIBSPLINECOMPTRANSFORMINTERPOLATOR_H
#define GAMEBRYO_NIBSPLINECOMPTRANSFORMINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiObject;

class NiObjectNET;

class NiStream;

class NiQuatTransform;

class NiCloningProcess;

class NiBSplineBasisData;

// Type location src: OR PDB.
// CLASS NiBSplineCompTransformInterpolator. Name src: EXE
class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5BF0 XB1.2.1 0x8268ED00 PC1.2 0x00981BB0 PC1.1 0x00785B40 PC1.0 0x00785DE0 XB1.0 ?.
    static NiObject* CreateObject();
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5920 XB1.2.1 ? PC1.2 0x009818E0 PC1.1 0x00785860 PC1.0 0x00785B00 XB1.0 ?.
    NiBSplineCompTransformInterpolator(NiBSplineData* data = 0,
        UInt32 transHandle = NiBSplineData::INVALID_HANDLE,
        UInt32 rotHandle = NiBSplineData::INVALID_HANDLE,
        UInt32 scaleHandle = NiBSplineData::INVALID_HANDLE,
        NiBSplineBasisData* basisData = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E58D0 XB1.2.1 ? PC1.2 0x00981890 PC1.1 0x00785800 PC1.0 0x00785A90 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5B40 XB1.2.1 0x8268EC28 PC1.2 0x00981B00 PC1.1 0x00785AA0 PC1.0 0x00785D40 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBSplineCompTransformInterpolator* pkDest, NiCloningProcess& kCloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5C70 XB1.2.1 0x8268EF90 PC1.2 0x00981C30 PC1.1 0x00785BB0 PC1.0 0x00785E50 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5CB0 XB1.2.1 0x8268EFF0 PC1.2 0x00981C70 PC1.1 0x00785BF0 PC1.0 0x00785E90 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E5D50 XB1.2.1 ? PC1.2 F0x00982330 PC1.1 F0x00786260 PC1.0 F0x007864F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E6380 XB1.2.1 ? PC1.2 F0x00982040 PC1.1 F0x00786250 PC1.0 F0x00785AA0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E58E0 XB1.2.1 0x8268EB98 PC1.2 0x009818A0 PC1.1 0x00785810 PC1.0 0x00785AB0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E5CF0 XB1.2.1 0x8268F050 PC1.2 0x00981CB0 PC1.1 0x00785C30 PC1.0 0x00785ED0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool UsesCompressedControlPoints() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5990 XB1.2.1 0x8268EDB0 PC1.2 0x00981950 PC1.1 0x007858D0 PC1.0 0x00785B70 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
    // FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
    virtual ~NiBSplineCompTransformInterpolator();

    enum
    {
        POSITION_OFFSET = 0,
        POSITION_RANGE,
        ROTATION_OFFSET,
        ROTATION_RANGE,
        SCALE_OFFSET,
        SCALE_RANGE,
        NUM_SCALARS
    };
protected:
    float m_afCompScalars[NUM_SCALARS];                     // 48. Name src: Gamebryo 1.2.2.6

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
inline float NiBSplineCompTransformInterpolator::GetHalfRange(
    unsigned short usChannel) const
{
    switch (usChannel)
    {
        case POSITION:
            return m_afCompScalars[POSITION_RANGE];
        case ROTATION:
            return m_afCompScalars[ROTATION_RANGE];
        case SCALE:
            return m_afCompScalars[SCALE_RANGE];
    }
    return NI_INFINITY;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBSplineCompTransformInterpolator::GetOffset(
    unsigned short usChannel) const
{
    switch (usChannel)
    {
        case POSITION:
            return m_afCompScalars[POSITION_OFFSET];
        case ROTATION:
            return m_afCompScalars[ROTATION_OFFSET];
        case SCALE:
            return m_afCompScalars[SCALE_OFFSET];
    }
    return NI_INFINITY;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompTransformInterpolator::SetHalfRange(float fHalfRange, 
    unsigned short usChannel)
{
    switch (usChannel)
    {
        case POSITION:
            m_afCompScalars[POSITION_RANGE] = fHalfRange;
            break;
        case ROTATION:
            m_afCompScalars[ROTATION_RANGE] = fHalfRange;
            break;
        case SCALE:
            m_afCompScalars[SCALE_RANGE] = fHalfRange;
            break;
    }
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompTransformInterpolator::SetOffset(float fOffset,
    unsigned short usChannel)
{
    switch (usChannel)
    {
        case POSITION:
            m_afCompScalars[POSITION_OFFSET] = fOffset;
            break;
        case ROTATION:
            m_afCompScalars[ROTATION_OFFSET] = fOffset;
            break;
        case SCALE:
            m_afCompScalars[SCALE_OFFSET] = fOffset;
            break;
    }
}

#endif
