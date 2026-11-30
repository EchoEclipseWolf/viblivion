// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTransformInterpolator.h).
#ifndef GAMEBRYO_NITRANSFORMINTERPOLATOR_H
#define GAMEBRYO_NITRANSFORMINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiTransformData;

// Type location src: OR PDB.
// CLASS NiTransformInterpolator. Name src: EXE
class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006D5B20 XB1.2.1 0x8267D4D0 PC1.2 0x009721E0 PC1.1 0x00775CE0 PC1.0 0x00775F70 XB1.0 ?.
    explicit NiTransformInterpolator(NiTransformData* pkData = 0);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006D5C30 XB1.2.1 0x8267D648 PC1.2 0x009722F0 PC1.1 0x00775D80 PC1.0 0x00776010 XB1.0 ?.
    explicit NiTransformInterpolator(NiQuatTransform kPoseValue);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C3910 XB1.2.1 0x8266F6E8 PC1.2 0x0095EAE0 PC1.1 0x006FF2D0 PC1.0 0x006FF4E0 XB1.0 ?.
    void SetPoseScale(float fScale);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C3960 XB1.2.1 0x8266F758 PC1.2 0x0095EB30 PC1.1 0x006FF320 PC1.0 0x006FF530 XB1.0 ?.
    void SetPoseValue(NiQuatTransform kPoseValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D66E0 XB1.2.1 0x8267E038 PC1.2 0x00972DA0 PC1.1 0x00776830 PC1.0 0x00776AC0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D5BA0 XB1.2.1 ? PC1.2 0x00972260 PC1.1 0x00775D70 PC1.0 0x00776000 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D67B0 XB1.2.1 0x8267D2E0 PC1.2 0x00972E70 PC1.1 0x00776890 PC1.0 0x00776B20 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6810 XB1.2.1 0x8267D338 PC1.2 0x00972ED0 PC1.1 0x007768F0 PC1.0 0x00776B80 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6840 XB1.2.1 0x8267D3A8 PC1.2 0x00972F00 PC1.1 0x00776920 PC1.0 0x00776BB0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6870 XB1.2.1 0x8267D408 PC1.2 0x00972F30 PC1.1 0x00776950 PC1.0 0x00776BE0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D68F0 XB1.2.1 0x8267E0D0 PC1.2 0x00972FB0 PC1.1 0x00776A40 PC1.0 0x00776CD0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D60B0 XB1.2.1 0x8267D970 PC1.2 0x00972770 PC1.1 0x007761A0 PC1.0 0x00776430 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D62D0 XB1.2.1 0x8267DB40 PC1.2 0x00972990 PC1.1 0x00776410 PC1.0 0x007766A0 XB1.0 ?.
    virtual void Collapse();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5FB0 XB1.2.1 ? PC1.2 0x00972670 PC1.1 0x007760B0 PC1.0 0x00776340 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiTransformDataPtr -> NiPointer<NiTransformData>; m_uiLastTransIdx -> m_usLastTransIdx; m_uiLastRotIdx -> m_usLastRotIdx; m_uiLastScaleIdx -> m_usLastScaleIdx).
    // FUNCTION PC1.2.1 0x006D5FE0 XB1.2.1 0x8267D890 PC1.2 0x009726A0 PC1.1 0x007760C0 PC1.0 0x00776350 XB1.0 ?.
    virtual NiInterpolator* GetSequenceInterpolator(
        float fStartTime, float fEndTime);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D5DB0 XB1.2.1 ? PC1.2 0x00972470 PC1.1 0x00775F00 PC1.0 0x00776190 XB1.0 ?.
    virtual void GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const;
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5A90 XB1.2.1 ? PC1.2 0x009721A0 PC1.1 F0x00784940 PC1.0 F0x00784BD0 XB1.0 ?.
    virtual UInt16 GetKeyChannelCount() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5C70 XB1.2.1 ? PC1.2 0x00972330 PC1.1 0x00775DC0 PC1.0 0x00776050 XB1.0 ?.
    virtual UInt32 GetKeyCount(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D5CC0 XB1.2.1 ? PC1.2 0x00972380 PC1.1 0x00775E10 PC1.0 0x007760A0 XB1.0 ?.
    virtual NiAnimationKey::KeyType GetKeyType(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5AA0 XB1.2.1 ? PC1.2 0x009721B0 PC1.1 0x00775CA0 PC1.0 0x00775F30 XB1.0 ?.
    virtual NiAnimationKey::KeyContent GetKeyContent(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D5D10 XB1.2.1 ? PC1.2 0x009723D0 PC1.1 0x00775E60 PC1.0 0x007760F0 XB1.0 ?.
    virtual NiAnimationKey* GetKeyArray(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D5D60 XB1.2.1 ? PC1.2 0x00972420 PC1.1 0x00775EB0 PC1.0 0x00776140 XB1.0 ?.
    virtual UInt8 GetKeyStride(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D6230 XB1.2.1 0x8267D1E0 PC1.2 0x009728F0 PC1.1 0x00776370 PC1.0 0x00776600 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 usChannel) const;
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D69D0 XB1.2.1 0x8267E128 PC1.2 0x00973090 PC1.1 0x00776AB0 PC1.0 0x00776D40 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D5AD0 XB1.2.1 ? PC1.2 0x009744F0 PC1.1 0x00777F20 PC1.0 0x00778190 XB1.0 ?.
    void SetTransformData(NiTransformData* pkData);
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D6660 XB1.2.1 0x8267DFB8 PC1.2 0x00972D20 PC1.1 0x007767B0 PC1.0 0x00776A40 XB1.0 ?.
    void CopyMembers(
        NiTransformInterpolator* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTransformData* GetTransformData() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3AA0 XB1.2.1 ? PC1.2 0x009701C0 PC1.1 0x00773D30 PC1.0 0x00773FD0 XB1.0 ?.
    NiPosKey* GetPosData(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3AF0 XB1.2.1 ? PC1.2 0x00970210 PC1.1 0x00773D80 PC1.0 0x00774020 XB1.0 ?.
    NiFloatKey* GetScaleData(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRotKey* GetRotData(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoseTranslate(NiPoint3 arTranslate);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoseRotate(NiQuaternion arRotate);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumPosKeys() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumRotKeys() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumScaleKeys() const;

protected:
    NiQuatTransform m_kTransformValue;      // 0C. Name src: Gamebryo 1.2.2.6
    NiPointer<NiTransformData> m_spData;    // 2C. Name src: Gamebryo 1.2.2.6
    UInt16 m_usLastTransIdx;                // 30. Name src: OR PDB
    UInt16 m_usLastRotIdx;                  // 32. Name src: OR PDB
    UInt16 m_usLastScaleIdx;                // 34. Name src: OR PDB

public:
    // Type location src: OR PDB.
    enum Channel
        {
            POSITION = 0,
            ROTATION,
            SCALE
        };
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformValueSupported() const;
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformInterpolator.inl"

#endif
