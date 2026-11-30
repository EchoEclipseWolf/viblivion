// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineTransformInterpolator.h).
#ifndef GAMEBRYO_NIBSPLINETRANSFORMINTERPOLATOR_H
#define GAMEBRYO_NIBSPLINETRANSFORMINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiObjectNET;

class NiObject;

class NiStream;

class NiCloningProcess;

class NiBSplineBasisData;

// Type location src: OR PDB.
// CLASS NiBSplineTransformInterpolator. Name src: EXE
class NiBSplineTransformInterpolator : public NiBSplineInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4B60 XB1.2.1 0x8268DB88 PC1.2 0x00980AF0 PC1.1 0x00784AD0 PC1.0 0x00784D60 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4930 XB1.2.1 0x8268D950 PC1.2 0x009808C0 PC1.1 0x007848A0 PC1.0 0x00784B30 XB1.0 ?.
    NiBSplineTransformInterpolator(NiBSplineData* data = 0,
        UInt32 transHandle = NiBSplineData::INVALID_HANDLE,
        UInt32 rotHandle = NiBSplineData::INVALID_HANDLE,
        UInt32 scaleHandle = NiBSplineData::INVALID_HANDLE,
        NiBSplineBasisData* basisData = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E49B0 XB1.2.1 0x8268D940 PC1.2 0x00980940 PC1.1 0x00784930 PC1.0 0x00784BC0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4DB0 XB1.2.1 0x8268DAE0 PC1.2 0x00980D40 PC1.1 0x00784D40 PC1.0 0x00785000 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4E60 XB1.2.1 0x8268DEF0 PC1.2 0x00980DF0 PC1.1 0x00784DE0 PC1.0 0x007850A0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4EF0 XB1.2.1 0x8268DE50 PC1.2 0x00980E80 PC1.1 0x00784E60 PC1.0 0x00785120 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E55C0 XB1.2.1 ? PC1.2 F0x00981190 PC1.1 F0x00786720 PC1.0 F0x007869C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4BE0 XB1.2.1 0x8268DBE8 PC1.2 0x00980B70 PC1.1 0x00784B40 PC1.0 0x00784DD0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E4F80 XB1.2.1 0x8268DF90 PC1.2 0x00980F10 PC1.1 0x00784EE0 PC1.0 0x007851A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4C30 XB1.2.1 0x8268DC88 PC1.2 0x00980BC0 PC1.1 0x00784B90 PC1.0 0x00784E50 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformValueSupported() const { return true; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D5A90 XB1.2.1 ? PC1.2 F0x009721A0 PC1.1 0x00784940 PC1.0 0x00784BD0 XB1.0 ?.
    virtual UInt16 GetChannelCount() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4A40 XB1.2.1 0x8268D7C8 PC1.2 0x009809D0 PC1.1 0x007849E0 PC1.0 0x00784C70 XB1.0 ?.
    virtual UInt32 GetDimension(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4A80 XB1.2.1 0x8268D800 PC1.2 0x00980A10 PC1.1 0x00784A10 PC1.0 0x00784CA0 XB1.0 ?.
    virtual UInt32 GetDegree(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E49C0 XB1.2.1 0x8268DA00 PC1.2 0x00980950 PC1.1 0x00784950 PC1.0 0x00784BE0 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4AB0 XB1.2.1 ? PC1.2 0x00980A40 PC1.1 0x00784A30 PC1.0 0x00784CC0 XB1.0 ?.
    virtual UInt32 GetControlHandle(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4AE0 XB1.2.1 0x8268D868 PC1.2 0x00980A70 PC1.1 0x00784A60 PC1.0 0x00784CF0 XB1.0 ?.
    virtual void SetControlHandle(UInt32 kControlHandle, UInt16 usChannel);
    // FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 0x00784E40 XB1.0 ?.
    virtual ~NiBSplineTransformInterpolator();

protected:
    NiQuatTransform m_kTransformValue;  // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_kTransCPHandle;            // 3C. Name src: Gamebryo 1.2.2.6
    UInt32 m_kRotCPHandle;              // 40. Name src: Gamebryo 1.2.2.6
    UInt32 m_kScaleCPHandle;            // 44. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4B20 XB1.2.1 0x8268D898 PC1.2 0x00980AB0 PC1.1 0x00784A90 PC1.0 0x00784D20 XB1.0 ?.
    void CopyMembers(NiBSplineTransformInterpolator* dest,
        NiCloningProcess& cloning);

public:
    // Type location src: OR PDB.
    enum Channel
        {
            POSITION,
            ROTATION,
            SCALE
        };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoseRotate(NiQuaternion kRotate);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoseScale(float fScale);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoseTranslate(NiPoint3 kTranslate);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoseValue(NiQuatTransform kPoseValue);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineTransformInterpolator::SetPoseRotate(NiQuaternion kRotate)
{
    m_kTransformValue.SetRotate(kRotate);
    if (m_spData)
        m_kRotCPHandle = NiBSplineData::INVALID_HANDLE;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineTransformInterpolator::SetPoseScale(float fScale)
{
    m_kTransformValue.SetScale(fScale);
    if (m_spData)
        m_kScaleCPHandle = NiBSplineData::INVALID_HANDLE;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineTransformInterpolator::SetPoseTranslate(NiPoint3 kTranslate)
{
    m_kTransformValue.SetTranslate(kTranslate);
    if (m_spData)
        m_kTransCPHandle = NiBSplineData::INVALID_HANDLE;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineTransformInterpolator::SetPoseValue(NiQuatTransform kPoseValue)
{
    SetPoseTranslate(kPoseValue.GetTranslate());
    SetPoseRotate(kPoseValue.GetRotate());
    SetPoseScale(kPoseValue.GetScale());
    m_spData = NULL;
}

#endif
