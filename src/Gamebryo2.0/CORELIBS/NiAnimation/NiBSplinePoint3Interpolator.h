// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplinePoint3Interpolator.h).
#ifndef GAMEBRYO_NIBSPLINEPOINT3INTERPOLATOR_H
#define GAMEBRYO_NIBSPLINEPOINT3INTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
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

class NiStream;

class NiCloningProcess;

class NiBSplineBasisData;

// Type location src: OR PDB.
// CLASS NiBSplinePoint3Interpolator. Name src: EXE
class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5160 XB1.2.1 0x8268E380 PC1.2 0x00981120 PC1.1 0x007850D0 PC1.0 0x00785390 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5090 XB1.2.1 0x8268E188 PC1.2 0x00981020 PC1.1 0x00784FF0 PC1.0 0x007852B0 XB1.0 ?.
    NiBSplinePoint3Interpolator(NiBSplineData* data = 0,
        UInt32 handle = NiBSplineData::INVALID_HANDLE,
        NiBSplineBasisData* basisData = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E50C0 XB1.2.1 0x8268E178 PC1.2 0x00981050 PC1.1 0x00785020 PC1.0 0x007852E0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E52A0 XB1.2.1 0x8268E2E8 PC1.2 0x00981280 PC1.1 0x007851F0 PC1.0 0x007854B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5380 XB1.2.1 0x8268E518 PC1.2 0x00981360 PC1.1 0x007852D0 PC1.0 0x00785590 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E53C0 XB1.2.1 0x8268E3F8 PC1.2 0x009813A0 PC1.1 0x00785310 PC1.0 0x007855D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E55C0 XB1.2.1 ? PC1.2 0x00981190 PC1.1 F0x00786720 PC1.0 F0x007869C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5340 XB1.2.1 0x8268E468 PC1.2 0x00981320 PC1.1 0x00785290 PC1.0 0x00785550 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E5400 XB1.2.1 0x8268E588 PC1.2 0x009813E0 PC1.1 0x00785350 PC1.0 0x00785610 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E51D0 XB1.2.1 0x8268E1D8 PC1.2 0x009811B0 PC1.1 0x00785130 PC1.0 0x007853F0 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsPoint3ValueSupported() const { return true; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
    virtual UInt16 GetChannelCount() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E50D0 XB1.2.1 ? PC1.2 F0x00981090 PC1.1 0x00785030 PC1.0 0x007852F0 XB1.0 ?.
    virtual UInt32 GetDimension(UInt16 value) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E50D0 XB1.2.1 ? PC1.2 F0x00981090 PC1.1 F0x00785030 PC1.0 F0x007852F0 XB1.0 ?.
    virtual UInt32 GetDegree(UInt16 value) const;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E6710 XB1.2.1 ? PC1.2 F0x00981060 PC1.1 F0x00785420 PC1.0 F0x00786870 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 value) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E50F0 XB1.2.1 ? PC1.2 0x009810B0 PC1.1 0x00785050 PC1.0 0x00785310 XB1.0 ?.
    virtual UInt32 GetControlHandle(UInt16 value) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5110 XB1.2.1 0x8268E100 PC1.2 0x009810D0 PC1.1 0x00785070 PC1.0 0x00785330 XB1.0 ?.
    virtual void SetControlHandle(UInt32 value, UInt16 index);
    // FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
    virtual ~NiBSplinePoint3Interpolator();

protected:
    NiPoint3 m_kPoint3Value;            // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_kPoint3CPHandle;           // 28. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5130 XB1.2.1 0x8268E118 PC1.2 0x009810F0 PC1.1 0x00785090 PC1.0 0x00785350 XB1.0 ?.
    void CopyMembers(NiBSplinePoint3Interpolator* dest,
        NiCloningProcess& cloning);

public:
    // Type location src: OR PDB.
    enum Channel
        {
            POINT3
        };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoseValue(NiPoint3& rkPoseValue);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplinePoint3Interpolator::SetPoseValue(NiPoint3& rkPoseValue)
{
    m_kPoint3Value = rkPoseValue;
    if (m_spData)
        m_kPoint3CPHandle = NiBSplineData::INVALID_HANDLE;
    m_spData = NULL;
}

#endif
