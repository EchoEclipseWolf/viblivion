// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineColorInterpolator.h).
#ifndef GAMEBRYO_NIBSPLINECOLORINTERPOLATOR_H
#define GAMEBRYO_NIBSPLINECOLORINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiBSplineBasisData;

class NiCloningProcess;

class NiObject;

class NiStream;

class NiObjectNET;

// Type location src: OR PDB.
// CLASS NiBSplineColorInterpolator. Name src: EXE
class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E67E0 XB1.2.1 0x8268FFF0 PC1.2 0x00982790 PC1.1 0x00786690 PC1.0 0x00786940 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E66C0 XB1.2.1 0x8268FD48 PC1.2 0x009826A0 PC1.1 0x007865A0 PC1.0 0x00786820 XB1.0 ?.
    NiBSplineColorInterpolator(NiBSplineData* data = 0,
        UInt32 handle = NiBSplineData::INVALID_HANDLE,
        NiBSplineBasisData* basisData = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E6700 XB1.2.1 0x8268FD38 PC1.2 0x009826E0 PC1.1 0x007865E0 PC1.0 0x00786860 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6940 XB1.2.1 0x8268FF38 PC1.2 0x009828F0 PC1.1 0x00786840 PC1.0 0x00786AC0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6A40 XB1.2.1 0x826901B0 PC1.2 0x009829F0 PC1.1 0x00786930 PC1.0 0x00786BB0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6A80 XB1.2.1 0x82690080 PC1.2 0x00982A30 PC1.1 0x00786970 PC1.0 0x00786BF0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E55C0 XB1.2.1 ? PC1.2 F0x00981190 PC1.1 F0x00786720 PC1.0 0x007869C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6A00 XB1.2.1 0x826900F0 PC1.2 0x009829B0 PC1.1 0x007868F0 PC1.0 0x00786B70 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E6AC0 XB1.2.1 0x82690220 PC1.2 0x00982A70 PC1.1 0x007869B0 PC1.0 0x00786C30 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6860 XB1.2.1 0x8268FE00 PC1.2 0x00982810 PC1.1 0x00786760 PC1.0 0x007869E0 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsColorAValueSupported() const { return true; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE190 XB1.2.1 ? PC1.2 0x009759B0 PC1.1 0x00727460 PC1.0 0x00787F50 XB1.0 ?.
    virtual UInt16 GetChannelCount() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6740 XB1.2.1 ? PC1.2 0x009826F0 PC1.1 0x007865F0 PC1.0 0x007868A0 XB1.0 ?.
    virtual UInt32 GetDimension(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E50D0 XB1.2.1 ? PC1.2 0x00981090 PC1.1 F0x00785030 PC1.0 F0x007852F0 XB1.0 ?.
    virtual UInt32 GetDegree(UInt16 channel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6710 XB1.2.1 0x8268E680 PC1.2 0x00981060 PC1.1 F0x00785420 PC1.0 0x00786870 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6760 XB1.2.1 ? PC1.2 0x00982710 PC1.1 0x00786610 PC1.0 0x007868C0 XB1.0 ?.
    virtual UInt32 GetControlHandle(UInt16 value) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E6780 XB1.2.1 0x8268FCB8 PC1.2 0x00982730 PC1.1 0x00786630 PC1.0 0x007868E0 XB1.0 ?.
    virtual void SetControlHandle(UInt32 value, UInt16 index);

protected:
    NiColorA m_kColorAValue;            // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_kColorACPHandle;           // 2C. Name src: Gamebryo 1.2.2.6
    UInt32 m_kBasisHandle;               // 30. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E67A0 XB1.2.1 0x8268FCD0 PC1.2 0x00982750 PC1.1 0x00786650 PC1.0 0x00786900 XB1.0 ?.
    void CopyMembers(NiBSplineColorInterpolator* dest,
        NiCloningProcess& cloning);

public:
    // Type location src: OR PDB.
    enum Channel
        {
            COLORA
        };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoseValue(NiColorA& rkPoseValue);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineColorInterpolator::SetPoseValue(NiColorA& rkPoseValue)
{
    m_kColorAValue = rkPoseValue;
    if (m_spData)
        m_kColorACPHandle = NiBSplineData::INVALID_HANDLE;
    m_spData = NULL;
}

#endif
