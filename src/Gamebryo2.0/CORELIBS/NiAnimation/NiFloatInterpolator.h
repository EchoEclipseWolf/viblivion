// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h).
#ifndef GAMEBRYO_NIFLOATINTERPOLATOR_H
#define GAMEBRYO_NIFLOATINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

#ifndef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#endif

// Type location src: OR PDB.
// CLASS NiFloatInterpolator. Name src: EXE
class NiFloatInterpolator : public NiKeyBasedInterpolator
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatData* GetFloatData() const { return m_spFloatData; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; NULL -> 0).
    // FUNCTION PC1.2.1 F0x006D2940 XB1.2.1 ? PC1.2 F0x00914FE0 PC1.1 F0x00764C00 PC1.0 F0x0075EDA0 XB1.0 ?.
    inline NiFloatKey* GetKeys(unsigned int& uiNumKeys,
        NiFloatKey::KeyType& eType, unsigned char& ucSize) const
    {
        if (m_spFloatData)
            return m_spFloatData->GetAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = NiFloatKey::NOINTERP;
        ucSize = 0;
        return 0;
    }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2DD0 XB1.2.1 0x82677E08 PC1.2 0x0096DAD0 PC1.1 0x0075F110 PC1.0 0x0075F230 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D29D0 XB1.2.1 0x82677B38 PC1.2 0x0096D680 PC1.1 0x0075ED40 PC1.0 0x0075EE30 XB1.0 ?.
    NiDeclareRTTI;

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2990 XB1.2.1 0x82677AB0 PC1.2 0x0096D640 PC1.1 0x0075ED00 PC1.0 0x0075EDF0 XB1.0 ?.
    explicit NiFloatInterpolator(NiFloatData* pkFloatData = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070BD60 XB1.2.1 ? PC1.2 0x0089CEC0 PC1.1 0x006C8C00 PC1.0 0x006C8AD0 XB1.0 ?.
    void SetFloatData(NiFloatData* pkFloatData);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D29E0 XB1.2.1 0x82677BC8 PC1.2 0x0096D710 PC1.1 0x0075ED50 PC1.0 0x0075EE40 XB1.0 ?.
    explicit NiFloatInterpolator(float fPoseValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2EC0 XB1.2.1 0x82678250 PC1.2 0x0096DBE0 PC1.1 0x0075F2B0 PC1.0 0x0075F3A0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2F60 XB1.2.1 0x82678160 PC1.2 0x0096DC80 PC1.1 0x0075F340 PC1.0 0x0075F430 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E8400 XB1.2.1 ? PC1.2 F0x0096F400 PC1.1 0x0075F190 PC1.0 F0x007883E0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2FE0 XB1.2.1 0x826781D8 PC1.2 0x0096DD00 PC1.1 0x0075F3C0 PC1.0 0x0075F4B0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2E60 XB1.2.1 0x82677EF8 PC1.2 0x0096DB60 PC1.1 0x0075F1C0 PC1.0 0x0075F2B0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2CA0 XB1.2.1 0x82678088 PC1.2 0x0096D9A0 PC1.1 0x0075EFF0 PC1.0 0x0075F110 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsFloatValueSupported() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2A80 XB1.2.1 0x82677CB8 PC1.2 0x0096D780 PC1.1 0x0075EDD0 PC1.0 0x0075EEF0 XB1.0 ?.
    virtual void Collapse();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2BB0 XB1.2.1 0x82677DF0 PC1.2 0x0096D8B0 PC1.1 0x0075EF00 PC1.0 0x0075F020 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiFloatDataPtr -> NiPointer<NiFloatData>).
    // FUNCTION PC1.2.1 0x006D2BE0 XB1.2.1 0x82677FB0 PC1.2 0x0096D8E0 PC1.1 0x0075EF10 PC1.0 0x0075F030 XB1.0 ?.
    virtual NiInterpolator* GetSequenceInterpolator(
        float fStartTime, float fEndTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
    virtual UInt16 GetKeyChannelCount() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7FD0 XB1.2.1 0x82677C20 PC1.2 0x0096D740 PC1.1 0x00787D60 PC1.0 0x0075EE70 XB1.0 ?.
    virtual UInt32 GetKeyCount(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2A10 XB1.2.1 0x82677C38 PC1.2 0x0096EFA0 PC1.1 0x00787D70 PC1.0 0x0075EE80 XB1.0 ?.
    virtual NiAnimationKey::KeyType GetKeyType(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (FLOATKEY -> POSKEY).
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiAnimationKey::KeyContent GetKeyContent(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2A20 XB1.2.1 0x82677C50 PC1.2 0x0096EFB0 PC1.1 0x00787D80 PC1.0 0x0075EE90 XB1.0 ?.
    virtual NiAnimationKey* GetKeyArray(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2A30 XB1.2.1 0x82677C68 PC1.2 0x0096EFC0 PC1.1 0x0075ED80 PC1.0 0x0075EEA0 XB1.0 ?.
    virtual UInt8 GetKeyStride(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2A50 XB1.2.1 0x82677C80 PC1.2 0x0096D750 PC1.1 0x0075EDA0 PC1.0 0x0075EEC0 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 usChannel) const;
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D3030 XB1.2.1 0x826782E0 PC1.2 0x0096DD50 PC1.1 0x0075F400 PC1.0 0x0075F4F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E7B90 XB1.2.1 ? PC1.2 F0x0096D690 PC1.1 0x0075F240 PC1.0 0x0075F330 XB1.0 ?.
    virtual ~NiFloatInterpolator();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3830 XB1.2.1 0x82649610 PC1.2 0x0096FF50 PC1.1 0x00773A40 PC1.0 0x00773CE0 XB1.0 ?.
    void SetKeys(
        NiFloatKey* pkKeys, UInt32 count, NiFloatKey::KeyType type)
    {
        if (count > 0)
        {
            if (!m_spFloatData)
                m_spFloatData = new NiFloatData;
            m_spFloatData->SetAnim(pkKeys, count, type);
            m_uiLastIdx = 0;
        }
        else if (m_spFloatData)
        {
            m_spFloatData->SetAnim(0, 0, NiFloatKey::NOINTERP);
        }
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DE010 XB1.2.1 0x82649610 PC1.2 0x00915030 PC1.1 0x00764CE0 PC1.0 0x00764DD0 XB1.0 ?.
    void ReplaceKeys(
        NiFloatKey* pkKeys, UInt32 count, NiFloatKey::KeyType type)
    {
        if (count > 0)
        {
            if (!m_spFloatData)
                m_spFloatData = new NiFloatData;
            m_spFloatData->ReplaceAnim(pkKeys, count, type);
            m_uiLastIdx = 0;
        }
        else if (m_spFloatData)
        {
            m_spFloatData->ReplaceAnim(0, 0, NiFloatKey::NOINTERP);
        }
    }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2B70 XB1.2.1 0x82677DA8 PC1.2 0x0096D870 PC1.1 0x0075EEB0 PC1.0 0x0075EFD0 XB1.0 ?.
    void SetPoseValue(float fValue);

protected:
    float m_fFloatValue;                // 0C. Name src: Gamebryo 1.2.2.6
    NiPointer<NiFloatData> m_spFloatData; // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastIdx;                 // 14. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2D50 XB1.2.1 ? PC1.2 0x0096DA50 PC1.1 0x0075F090 PC1.0 0x0075F1B0 XB1.0 ?.
    void CopyMembers(NiFloatInterpolator* dest,
        NiCloningProcess& cloning);
};

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070BD60 XB1.2.1 ? PC1.2 0x0089CEC0 PC1.1 0x006C8C00 PC1.0 0x006C8AD0 XB1.0 ?.
inline void NiFloatInterpolator::SetFloatData(NiFloatData* pkFloatData)
{
    m_spFloatData = pkFloatData;
}

#endif
