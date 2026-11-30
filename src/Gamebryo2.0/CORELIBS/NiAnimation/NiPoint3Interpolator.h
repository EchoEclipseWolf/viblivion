// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h).
#ifndef GAMEBRYO_NIPOINT3INTERPOLATOR_H
#define GAMEBRYO_NIPOINT3INTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

// Type location src: OR PDB.
// CLASS NiPoint3Interpolator. Name src: EXE
class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiPosKey* GetKeys(unsigned int& uiNumKeys, NiPosKey::KeyType& eType, unsigned char& ucSize) const;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA160 XB1.2.1 0x82682138 PC1.2 0x009767D0 PC1.1 0x0077A4A0 PC1.0 0x0077A680 XB1.0 ?.
    explicit NiPoint3Interpolator(NiPosData* pkPoint3Data = 0);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA240 XB1.2.1 0x82682268 PC1.2 0x009768B0 PC1.1 0x0077A500 PC1.0 0x0077A6E0 XB1.0 ?.
    explicit NiPoint3Interpolator(NiPoint3 kPoseValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006DABA0 XB1.2.1 ? PC1.2 F0x00976780 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoint3Data(NiPosData* pkPoint3Data);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D39E0 XB1.2.1 0x8267AAF0 PC1.2 0x00970100 PC1.1 0x00773C60 PC1.0 0x00773F00 XB1.0 ?.
    void SetKeys(
        NiPosKey* pkKeys, UInt32 count, NiPosKey::KeyType type)
    {
        if (count > 0)
        {
            if (!m_spPoint3Data)
                m_spPoint3Data = new NiPosData;
            m_spPoint3Data->SetAnim(pkKeys, count, type);
            m_uiLastIdx = 0;
        }
        else if (m_spPoint3Data)
        {
            m_spPoint3Data->SetAnim(0, 0, NiPosKey::NOINTERP);
        }
    }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA440 XB1.2.1 0x82681FA0 PC1.2 0x00976AB0 PC1.1 0x0077A700 PC1.0 0x0077A8E0 XB1.0 ?.
    void SetPoseValue(NiPoint3 kPoseValue);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA6B0 XB1.2.1 ? PC1.2 0x00976D20 PC1.1 0x0077A970 PC1.0 0x0077AB50 XB1.0 ?.
    void CopyMembers(NiPoint3Interpolator* dest, NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA740 XB1.2.1 0x82682698 PC1.2 0x00976DB0 PC1.1 0x0077AA00 PC1.0 0x0077ABE0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DA1B0 XB1.2.1 0x826821D8 PC1.2 0x00976820 PC1.1 0x0077A4F0 PC1.0 0x0077A6D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA920 XB1.2.1 0x82682870 PC1.2 0x00976F90 PC1.1 0x0077AC40 PC1.0 0x0077AE20 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA7E0 XB1.2.1 0x82682010 PC1.2 0x00976E50 PC1.1 0x0077AA90 PC1.0 0x0077AC70 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA840 XB1.2.1 0x82682068 PC1.2 0x00976EB0 PC1.1 0x0077AAF0 PC1.0 0x0077ACD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA870 XB1.2.1 0x826820D8 PC1.2 0x00976EE0 PC1.1 0x0077AB20 PC1.0 0x0077AD00 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA8A0 XB1.2.1 0x82682730 PC1.2 0x00976F10 PC1.1 0x0077AB50 PC1.0 0x0077AD30 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA320 XB1.2.1 0x826822D8 PC1.2 0x00976990 PC1.1 0x0077A5E0 PC1.0 0x0077A7C0 XB1.0 ?.
    virtual void Collapse();
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DA580 XB1.2.1 0x82682508 PC1.2 0x00976BF0 PC1.1 0x0077A840 PC1.0 0x0077AA20 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006DA9D0 XB1.2.1 0x82682930 PC1.2 0x00977040 PC1.1 0x0077ACE0 PC1.0 0x0077AEC0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
    virtual UInt16 GetKeyChannelCount() const { return 1; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA280 XB1.2.1 0x82681ED8 PC1.2 0x009768F0 PC1.1 0x0077A540 PC1.0 0x0077A720 XB1.0 ?.
    virtual UInt32 GetKeyCount(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA290 XB1.2.1 0x82681EF0 PC1.2 0x00976900 PC1.1 0x0077A550 PC1.0 0x0077A730 XB1.0 ?.
    virtual NiAnimationKey::KeyType GetKeyType(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA150 XB1.2.1 ? PC1.2 0x00976770 PC1.1 F0x004039F0 PC1.0 F0x00758EC0 XB1.0 ?.
    virtual NiAnimationKey::KeyContent GetKeyContent(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA2A0 XB1.2.1 0x82681F08 PC1.2 0x00976910 PC1.1 0x0077A560 PC1.0 0x0077A740 XB1.0 ?.
    virtual NiAnimationKey* GetKeyArray(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA2B0 XB1.2.1 0x82681F20 PC1.2 0x00976920 PC1.1 0x0077A570 PC1.0 0x0077A750 XB1.0 ?.
    virtual UInt8 GetKeyStride(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA2D0 XB1.2.1 0x82681F38 PC1.2 0x00976940 PC1.1 0x0077A590 PC1.0 0x0077A770 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA490 XB1.2.1 0x82681FF8 PC1.2 0x00976B00 PC1.1 0x0077A750 PC1.0 0x0077A930 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiPosDataPtr -> NiPointer<NiPosData>).
    // FUNCTION PC1.2.1 0x006DA4C0 XB1.2.1 0x82682430 PC1.2 0x00976B30 PC1.1 0x0077A760 PC1.0 0x0077A940 XB1.0 ?.
    virtual NiInterpolator* GetSequenceInterpolator(
        float fStartTime, float fEndTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);

protected:
    NiPoint3 m_kPoint3Value;             // 0C. Name src: Gamebryo 1.2.2.6
    NiPointer<NiPosData> m_spPoint3Data;   // 18. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastIdx;                 // 1C. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsPoint3ValueSupported() const;
};

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006DABA0 XB1.2.1 ? PC1.2 F0x00976780 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPoint3Interpolator::SetPoint3Data(NiPosData* pkPoint3Data)
{
    m_spPoint3Data = pkPoint3Data;
}

#endif
