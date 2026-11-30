// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPathInterpolator.h).
#ifndef GAMEBRYO_NIPATHINTERPOLATOR_H
#define GAMEBRYO_NIPATHINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiPosData;
class NiFloatData;
class NiMatrix3;
class NiQuatTransform;

// Type location src: OR PDB.
// CLASS NiPathInterpolator. Name src: EXE
class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    // Type location src: OR PDB.
    enum BankDir { NEGATIVE = -1, POSITIVE = 1 };

    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006DC1D0 XB1.2.1 0x82684238 PC1.2 0x009787B0 PC1.1 0x0077C220 PC1.0 0x0077C400 XB1.0 ?.
    explicit NiPathInterpolator(
        NiPosData* pkPathData = 0, NiFloatData* pkPctData = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DC5E0 XB1.2.1 0x826847B8 PC1.2 0x00978BC0 PC1.1 0x0077C670 PC1.0 0x0077C850 XB1.0 ?.
    static NiObject* CreateObject();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DAD80 XB1.2.1 ? PC1.2 0x00977360 PC1.1 0x0077AFE0 PC1.0 0x0077B1C0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DC6A0 XB1.2.1 ? PC1.2 0x00978C80 PC1.1 0x0077C720 PC1.0 0x0077C900 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DBF20 XB1.2.1 0x82683EE8 PC1.2 0x00978500 PC1.1 0x0077BF90 PC1.0 0x0077C170 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DB890 XB1.2.1 0x82682CF0 PC1.2 0x00977E70 PC1.1 0x0077B960 PC1.0 0x0077BB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DB850 XB1.2.1 0x82682C78 PC1.2 0x00977E30 PC1.1 0x0077B930 PC1.0 0x0077BB10 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DC000 XB1.2.1 0x82683FE0 PC1.2 0x009785E0 PC1.1 0x0077C060 PC1.0 0x0077C240 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DC0F0 XB1.2.1 0x826840B0 PC1.2 0x009786D0 PC1.1 0x0077C150 PC1.0 0x0077C330 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DB8D0 XB1.2.1 0x82683738 PC1.2 0x00977EB0 PC1.1 0x0077B9A0 PC1.0 0x0077BB80 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DAAD0 XB1.2.1 0x82682B60 PC1.2 0x00977150 PC1.1 0x0077ADE0 PC1.0 0x0077AFC0 XB1.0 ?.
    virtual void GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DB760 XB1.2.1 ? PC1.2 0x00977D40 PC1.1 0x0077B840 PC1.0 0x0077BA20 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiFloatDataPtr -> NiPointer<NiFloatData>).
    // FUNCTION PC1.2.1 0x006DB790 XB1.2.1 0x82683660 PC1.2 0x00977D70 PC1.1 0x0077B850 PC1.0 0x0077BA30 XB1.0 ?.
    virtual NiInterpolator* GetSequenceInterpolator(
        float fStartTime, float fEndTime);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DC2C0 XB1.2.1 0x82684388 PC1.2 0x009788A0 PC1.1 0x0077C300 PC1.0 0x0077C4E0 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformValueSupported() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074F830 XB1.2.1 ? PC1.2 0x00977110 PC1.1 0x0077ADB0 PC1.0 0x0077AF90 XB1.0 ?.
    virtual UInt16 GetKeyChannelCount() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DAD90 XB1.2.1 ? PC1.2 0x00977370 PC1.1 0x0077AFF0 PC1.0 0x0077B1D0 XB1.0 ?.
    virtual UInt32 GetKeyCount(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DADC0 XB1.2.1 ? PC1.2 0x009773A0 PC1.1 0x0077B020 PC1.0 0x0077B200 XB1.0 ?.
    virtual NiAnimationKey::KeyType GetKeyType(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (PATH -> 0; -else; PERCENTAGE -> 1).
    // FUNCTION PC1.2.1 0x006DAAA0 XB1.2.1 ? PC1.2 0x00977120 PC1.1 0x0077ADC0 PC1.0 0x0077AFA0 XB1.0 ?.
    virtual NiAnimationKey::KeyContent GetKeyContent(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DADF0 XB1.2.1 ? PC1.2 0x009773D0 PC1.1 0x0077B050 PC1.0 0x0077B230 XB1.0 ?.
    virtual NiAnimationKey* GetKeyArray(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x006DAE20 XB1.2.1 ? PC1.2 0x00977400 PC1.1 0x0077B080 PC1.0 0x0077B260 XB1.0 ?.
    virtual UInt8 GetKeyStride(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 usChannel) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPctData(NiFloatData* pkPctData);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DABA0 XB1.2.1 ? PC1.2 0x00976780 PC1.1 - PC1.0 - XB1.0 ?.
    void SetPathData(NiPosData* pkPathData);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NULL -> 0).
    // FUNCTION PC1.2.1 0x006DAC40 XB1.2.1 ? PC1.2 0x00977220 PC1.1 0x0077AEA0 PC1.0 0x0077B080 XB1.0 ?.
    NiPosKey* GetPathKeys(UInt32& uiNumKeys, NiAnimationKey::KeyType& eType,
        UInt8& ucSize) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey* GetPctKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType,
        unsigned char& ucSize) const
    {
        if (m_spPctData)
            return m_spPctData->GetAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0; eType = NiAnimationKey::NOINTERP; ucSize = 0;
        return 0;
    }
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DAE50 XB1.2.1 0x82682E88 PC1.2 0x00977430 PC1.1 0x0077B0B0 PC1.0 0x0077B290 XB1.0 ?.
    NiPoint3 GenPathInterp(SInt32 iI1, SInt32 iI2, float fNormTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x006DAEB0 XB1.2.1 0x82682F18 PC1.2 0x00977490 PC1.1 0x0077B120 PC1.0 0x0077B300 XB1.0 ?.
    void CalcRefFrame(UInt32 uiI1, UInt32 uiI2, float fNormTime,
        NiMatrix3& refFrame);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DB660 XB1.2.1 ? PC1.2 0x00977C40 PC1.1 - PC1.0 - XB1.0 ?.
    float PathSpeed(SInt32 iI0, SInt32 iI1, float fTime) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DB6F0 XB1.2.1 ? PC1.2 0x00977CD0 PC1.1 0x0077B780 PC1.0 0x0077B960 XB1.0 ?.
    float PathLength(SInt32 iI0, SInt32 iI1, float fTime) const;
public:
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x006DBB10 XB1.2.1 0x82683A00 PC1.2 0x009780F0 PC1.1 0x0077BB70 PC1.0 0x0077BD50 XB1.0 ?.
    float GetTotalPathLength() const;
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DBBC0 XB1.2.1 0x82683AE8 PC1.2 0x009781A0 PC1.1 0x0077BC00 PC1.0 0x0077BDE0 XB1.0 ?.
    void SetConstantVelocityData();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DBBE0 XB1.2.1 0x82683B38 PC1.2 0x009781C0 PC1.1 0x0077BC20 PC1.0 0x0077BE00 XB1.0 ?.
    void GetPercentLoc(float fPercent, UInt32& uiI1, UInt32& uiI2,
        float& fNormTime);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DBDB0 XB1.2.1 0x82683D60 PC1.2 0x00978390 PC1.1 0x0077BE10 PC1.0 0x0077BFF0 XB1.0 ?.
    void GetLoc(float fTime, UInt32& uiI1, UInt32& uiI2, float& fNormTime);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAllowFlip(bool value)
        { SetBit(value, 0x0004); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBank(bool value)
        { SetBit(value, 0x0008); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetConstVelocity(bool bConstVelocity)
    {
        SetBit(bConstVelocity, 0x0010);
        if (bConstVelocity)
            SetConstantVelocityData();
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFollow(bool value)
        { SetBit(value, 0x0020); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlip(bool value)
        { SetBit(value, 0x0040); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCurveTypeOpen(bool value)
        { SetBit(value, 0x0002); }
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCVDataNeedsUpdate(bool value)
        { SetBit(value, 0x0001); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCVDataNeedsUpdate() const { return GetBit(0x0001); }
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCurveTypeOpen() const { return GetBit(0x0002); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAllowFlip() const { return GetBit(0x0004); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetBank() const { return GetBit(0x0008); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetConstVelocity() const { return GetBit(0x0010); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFollow() const { return GetBit(0x0020); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFlip() const { return GetBit(0x0040); }
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006DC650 XB1.2.1 0x826841C0 PC1.2 0x00978C30 PC1.1 0x0077C6D0 PC1.0 0x0077C8B0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DAC80 XB1.2.1 0x82682D80 PC1.2 0x00977260 PC1.1 0x0077AEF0 PC1.0 0x0077B0D0 XB1.0 ?.
    virtual ~NiPathInterpolator();

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DC480 XB1.2.1 0x826845C0 PC1.2 0x00978A60 PC1.1 0x0077C4C0 PC1.0 0x0077C6A0 XB1.0 ?.
    void CopyMembers(NiPathInterpolator* dest, NiCloningProcess& cloning);

public:
    NiDeclareFlags(UInt16);                       // 0C
protected:
    UInt32 m_uiLastPathIdx;                // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastPctIdx;                 // 14. Name src: Gamebryo 1.2.2.6
    NiPointer<NiPosData> m_spPathData;     // 18. Name src: Gamebryo 1.2.2.6
    NiPointer<NiFloatData> m_spPctData;    // 1C. Name src: Gamebryo 1.2.2.6
    mutable float* m_pfPartialLength;      // 20. Name src: Gamebryo 1.2.2.6
    mutable float m_fTotalLength;          // 24. Name src: Gamebryo 1.2.2.6
    float m_fMaxBankAngle;                 // 28. Name src: Gamebryo 1.2.2.6
    float m_fSmoothing;                    // 2C. Name src: Gamebryo 1.2.2.6
    SInt16 m_sFollowAxis;                  // 30. Name src: Gamebryo 1.2.2.6
    float m_fMaxCurvature;                 // 34. Name src: Gamebryo 1.2.2.6
    BankDir m_eBankDir;                    // 38. Name src: Gamebryo 1.2.2.6
    NiQuaternion m_kRotation;              // 3C. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kPosition;                  // 4C. Name src: Gamebryo 1.2.2.6
    float m_fLastTime;                     // 58. Name src: Gamebryo 1.2.2.6
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BankDir GetBankDir() const { return m_eBankDir; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt16 GetFollowAxis() const { return m_sFollowAxis; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMaxBankAngle() const { return m_fMaxBankAngle; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPosData* GetPathData() { return m_spPathData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatData* GetPctData() { return m_spPctData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSmoothing() const { return m_fSmoothing; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBankDir(BankDir v) { m_eBankDir = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFollowAxis(SInt16 v) { m_sFollowAxis = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaxBankAngle(float v) { m_fMaxBankAngle = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSmoothing(float v) { m_fSmoothing = v; }
public:
    enum
    {
        CVDATAUPDATE_MASK = 1,
        OPENCURVE_MASK = 2,
        ALLOWFLIP_MASK = 4,
        BANK_MASK = 8,
        CONSTVELOCITY_MASK = 16,
        FOLLOW_MASK = 32,
        FLIP_MASK = 64,
    };
public:
    enum
    {
        MAX_POS = 12,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplacePathKeys(NiPosKey* pkPathKeys, unsigned int uiNumKeys,
            NiPosKey::KeyType ePathType);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplacePctKeys(NiFloatKey* pkPctKeys, unsigned int uiNumKeys,
            NiFloatKey::KeyType eType);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPathInterpolator::SetPctData(NiFloatData* data)
{
    m_spPctData = data;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DABA0 XB1.2.1 ? PC1.2 0x00976780 PC1.1 - PC1.0 - XB1.0 ?.
inline void NiPathInterpolator::SetPathData(NiPosData* pPathData)
{
    m_spPathData = pPathData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NULL -> 0).
// FUNCTION PC1.2.1 0x006DAC40 XB1.2.1 ? PC1.2 0x00977220 PC1.1 0x0077AEA0 PC1.0 0x0077B080 XB1.0 ?.
inline NiPosKey* NiPathInterpolator::GetPathKeys(
    UInt32& uiNumKeys, NiAnimationKey::KeyType& eType, UInt8& ucSize) const
{
    NiPosKey* pkPathKeys = 0;
    if (m_spPathData)
    {
        pkPathKeys = m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
    }
    else
    {
        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
    }
    return pkPathKeys;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPathInterpolator::ReplacePathKeys(NiPosKey* pkKeys,
    unsigned int uiNumKeys, NiPosKey::KeyType eType)
{
    if (!m_spPathData)
        m_spPathData = new NiPosData;

    m_spPathData->ReplaceAnim(pkKeys,uiNumKeys,eType);

    unsigned char ucSize = NiPosKey::GetKeySize(eType);
    m_uiLastPathIdx = 0;

    // determine if curve is open or closed
    SetCurveTypeOpen(pkKeys->GetKeyAt(0, ucSize)->GetPos() !=
        pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetPos());

    // preserve constant velocity status
    SetCVDataNeedsUpdate(true);
    if (GetConstVelocity())
        SetConstantVelocityData();

    // approximate the maximum curvature of path
    NiPosKey::CurvatureFunction pfnCF;
    pfnCF = NiPosKey::GetCurvatureFunction(eType);
    m_fMaxCurvature = pfnCF((NiAnimationKey*) pkKeys, uiNumKeys);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPathInterpolator::ReplacePctKeys(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiFloatKey::KeyType eType)
{
    if (!m_spPctData)
        m_spPctData = new NiFloatData;

    m_spPctData->ReplaceAnim(pkKeys,uiNumKeys,eType);

    m_uiLastPctIdx = 0;
}

#endif
