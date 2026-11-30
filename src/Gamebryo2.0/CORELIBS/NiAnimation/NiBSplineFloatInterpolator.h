// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineFloatInterpolator.h).
#ifndef GAMEBRYO_NIBSPLINEFLOATINTERPOLATOR_H
#define GAMEBRYO_NIBSPLINEFLOATINTERPOLATOR_H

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
// CLASS NiBSplineFloatInterpolator. Name src: EXE
class NiBSplineFloatInterpolator : public NiBSplineInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5550 XB1.2.1 0x8268E778 PC1.2 0x00981530 PC1.1 0x007854D0 PC1.0 0x00785760 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5490 XB1.2.1 0x8268E630 PC1.2 0x00981470 PC1.1 0x007853E0 PC1.0 0x007856A0 XB1.0 ?.
    NiBSplineFloatInterpolator(NiBSplineData* data = 0,
        UInt32 handle = NiBSplineData::INVALID_HANDLE,
        NiBSplineBasisData* basisData = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E54C0 XB1.2.1 0x8268E860 PC1.2 0x009814A0 PC1.1 0x00785410 PC1.0 0x007856D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E56A0 XB1.2.1 0x8268E920 PC1.2 0x00981660 PC1.1 0x007855E0 PC1.0 0x00785870 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5740 XB1.2.1 0x8268EA10 PC1.2 0x00981700 PC1.1 0x00785670 PC1.0 0x00785900 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E57A0 XB1.2.1 0x8268E9A0 PC1.2 0x00981760 PC1.1 0x007856D0 PC1.0 0x00785960 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E55C0 XB1.2.1 0x8268D910 PC1.2 F0x00981190 PC1.1 0x00786720 PC1.0 F0x007869C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E55E0 XB1.2.1 0x8268E7F0 PC1.2 0x009815A0 PC1.1 0x00785530 PC1.0 0x007857C0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E5800 XB1.2.1 0x8268EA80 PC1.2 0x009817C0 PC1.1 0x00785730 PC1.0 0x007859C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5620 XB1.2.1 0x8268E870 PC1.2 0x009815E0 PC1.1 0x00785570 PC1.0 0x00785800 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsFloatValueSupported() const { return true; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
    virtual UInt16 GetChannelCount() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E54D0 XB1.2.1 ? PC1.2 0x009814B0 PC1.1 0x00785450 PC1.0 0x007856E0 XB1.0 ?.
    virtual UInt32 GetDimension(UInt16 value) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E50D0 XB1.2.1 ? PC1.2 F0x00981090 PC1.1 F0x00785030 PC1.0 F0x007852F0 XB1.0 ?.
    virtual UInt32 GetDegree(UInt16 value) const;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E6710 XB1.2.1 ? PC1.2 F0x00981060 PC1.1 0x00785420 PC1.0 F0x00786870 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 value) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E54E0 XB1.2.1 ? PC1.2 0x009814C0 PC1.1 0x00785460 PC1.0 0x007856F0 XB1.0 ?.
    virtual UInt32 GetControlHandle(UInt16 value) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5500 XB1.2.1 0x8268E718 PC1.2 0x009814E0 PC1.1 0x00785480 PC1.0 0x00785710 XB1.0 ?.
    virtual void SetControlHandle(UInt32 value, UInt16 index);
    // FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
    virtual ~NiBSplineFloatInterpolator();

protected:
    float m_fFloatValue;                // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_kFloatCPHandle;            // 20. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E5520 XB1.2.1 0x8268E730 PC1.2 0x00981500 PC1.1 0x007854A0 PC1.0 0x00785730 XB1.0 ?.
    void CopyMembers(NiBSplineFloatInterpolator* dest,
        NiCloningProcess& cloning);

public:
    // Type location src: OR PDB.
    enum Channel
        {
            FLOAT
        };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoseValue(float fPoseValue);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineFloatInterpolator::SetPoseValue(float fPoseValue)
{
    m_fFloatValue = fPoseValue;
    if (m_spData)
        m_kFloatCPHandle = NiBSplineData::INVALID_HANDLE;
    m_spData = NULL;
}

#endif
