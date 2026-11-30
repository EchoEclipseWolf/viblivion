// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.h).
#ifndef GAMEBRYO_NIBOOLINTERPOLATOR_H
#define GAMEBRYO_NIBOOLINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

#ifndef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#endif

// CLASS NiBoolInterpolator. Name src: EXE
// Translation units that saw this constructor as non-throwing (no EH frame
// around `new NiBoolInterpolator(data)`) define the attribute before inclusion.

// Type location src: OR PDB.
class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoolData* GetBoolData() const { return m_spBoolData; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8370 XB1.2.1 0x82678930 PC1.2 0x0096F370 PC1.1 0x00788100 PC1.0 0x00788360 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E7F90 XB1.2.1 0x82678690 PC1.2 0x0096EF60 PC1.1 0x00787D20 PC1.0 0x00787FB0 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7F50 XB1.2.1 0x82678608 PC1.2 0x0096EF20 PC1.1 0x00787CE0 PC1.0 0x00787F70 XB1.0 ?.
    explicit NiBoolInterpolator(NiBoolData* pkBoolData = 0);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7FA0 XB1.2.1 0x826786A0 PC1.2 0x0096EF70 PC1.1 0x00787D30 PC1.0 0x00787FC0 XB1.0 ?.
    explicit NiBoolInterpolator(bool bPoseValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8550 XB1.2.1 0x82678A40 PC1.2 0x0096F530 PC1.1 0x00788290 PC1.0 0x00788520 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8400 XB1.2.1 0x82677E88 PC1.2 0x0096F400 PC1.1 F0x0075F190 PC1.0 0x007883E0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E85D0 XB1.2.1 0x82678AB8 PC1.2 0x0096F5B0 PC1.1 0x00788310 PC1.0 0x007885A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8430 XB1.2.1 0x82678550 PC1.2 0x0096F430 PC1.1 0x00788180 PC1.0 0x00788410 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E8620 XB1.2.1 0x82678B30 PC1.2 0x0096F600 PC1.1 0x00788350 PC1.0 0x007885E0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8230 XB1.2.1 0x826787D0 PC1.2 0x0096F230 PC1.1 0x00787FD0 PC1.0 0x00788230 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsBoolValueSupported() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8000 XB1.2.1 0x82678400 PC1.2 0x0096F000 PC1.1 0x00787DB0 PC1.0 0x00788010 XB1.0 ?.
    virtual void Collapse();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8140 XB1.2.1 0x82678538 PC1.2 0x0096F140 PC1.1 0x00787EE0 PC1.0 0x00788140 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiBoolDataPtr -> NiPointer<NiBoolData>).
    // FUNCTION PC1.2.1 0x006E8170 XB1.2.1 0x826786F8 PC1.2 0x0096F170 PC1.1 0x00787EF0 PC1.0 0x00788150 XB1.0 ?.
    virtual NiInterpolator* GetSequenceInterpolator(
        float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E84B0 XB1.2.1 0x826789B0 PC1.2 0x0096F490 PC1.1 0x00788200 PC1.0 0x00788490 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
    virtual UInt16 GetKeyChannelCount() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E7FD0 XB1.2.1 ? PC1.2 F0x0096D740 PC1.1 F0x00787D60 PC1.0 F0x0075EE70 XB1.0 ?.
    virtual UInt32 GetKeyCount(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiBoolData*pkData=m_spBoolData;; m_spBoolData -> pkData; m_spBoolData -> pkData).
    // FUNCTION PC1.2.1 F0x006D2A10 XB1.2.1 ? PC1.2 F0x0096EFA0 PC1.1 F0x00787D70 PC1.0 F0x0075EE80 XB1.0 ?.
    virtual NiAnimationKey::KeyType GetKeyType(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7F40 XB1.2.1 ? PC1.2 0x0096EF10 PC1.1 0x00787CD0 PC1.0 0x00787F60 XB1.0 ?.
    virtual NiAnimationKey::KeyContent GetKeyContent(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006D2A20 XB1.2.1 ? PC1.2 F0x0096EFB0 PC1.1 F0x00787D80 PC1.0 F0x0075EE90 XB1.0 ?.
    virtual NiAnimationKey* GetKeyArray(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiBoolData*pkData=m_spBoolData;; m_spBoolData -> pkData; m_spBoolData -> pkData).
    // FUNCTION PC1.2.1 F0x006D2A30 XB1.2.1 ? PC1.2 F0x0096EFC0 PC1.1 F0x0075ED80 PC1.0 F0x0075EEA0 XB1.0 ?.
    virtual UInt8 GetKeyStride(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7FE0 XB1.2.1 0x826783C8 PC1.2 0x0096EFE0 PC1.1 0x00787D90 PC1.0 0x00787FF0 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074FA10 XB1.2.1 0x82649568 PC1.2 0x00914F60 PC1.1 0x00764C50 PC1.0 0x00764D40 XB1.0 ?.
    void ReplaceKeys(NiBoolKey* pkKeys, NiBoolKey::KeyType eType,
        unsigned int uiNumKeys) throw();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0070BD60 XB1.2.1 ? PC1.2 F0x0089CEC0 PC1.1 F0x006C8C00 PC1.0 F0x006C8AD0 XB1.0 ?.
    void SetBoolData(NiBoolData* pkBoolData);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E80F0 XB1.2.1 0x826784F0 PC1.2 0x0096F0F0 PC1.1 0x00787E90 PC1.0 0x007880F0 XB1.0 ?.
    void SetPoseValue(bool bPoseValue);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006D2940 XB1.2.1 ? PC1.2 F0x00914FE0 PC1.1 F0x00764C00 PC1.0 F0x0075EDA0 XB1.0 ?.
    inline NiBoolKey* GetKeys(UInt32& count,
        NiAnimationKey::KeyType& eType,
        UInt8& size) const
    {
        if (m_spBoolData)
            return m_spBoolData->GetAnim(count, eType, size);
        count = 0;
        eType = NiAnimationKey::NOINTERP;
        size = 0;
        return 0;
    }
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E82F0 XB1.2.1 0x826788D8 PC1.2 0x0096F2F0 PC1.1 0x00788080 PC1.0 0x007882E0 XB1.0 ?.
    void CopyMembers(NiBoolInterpolator* dest, NiCloningProcess& cloning);

    UInt8 m_bBoolValue;    // 0C. Name src: Gamebryo 1.2.2.6
    NiPointer<NiBoolData> m_spBoolData; // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastIdx; // 14. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetKeys(NiBoolKey* pkKeys, NiBoolKey::KeyType eType, 
            unsigned int uiNumKeys);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBoolInterpolator::SetKeys(NiBoolKey* pkKeys,
    NiBoolKey::KeyType eType, unsigned int uiNumKeys)
{
    if (uiNumKeys > 0)
    {
        if (!m_spBoolData)
        {
            m_spBoolData = new NiBoolData;
        }

        m_spBoolData->SetAnim(pkKeys, uiNumKeys, eType);
        m_uiLastIdx = 0;
    }
    else if (m_spBoolData)
    {
        m_spBoolData->SetAnim(NULL, 0, NiAnimationKey::NOINTERP);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074FA10 XB1.2.1 0x82649568 PC1.2 0x00914F60 PC1.1 0x00764C50 PC1.0 0x00764D40 XB1.0 ?.
inline void NiBoolInterpolator::ReplaceKeys(NiBoolKey* pkKeys,
    NiBoolKey::KeyType eType, unsigned int uiNumKeys) throw()
{
    if (uiNumKeys > 0)
    {
        if (!m_spBoolData)
        {
            m_spBoolData = new NiBoolData;
        }

        m_spBoolData->ReplaceAnim(pkKeys, uiNumKeys, eType);
        m_uiLastIdx = 0;
    }
    else if (m_spBoolData)
    {
        m_spBoolData->ReplaceAnim(NULL, 0, NiAnimationKey::NOINTERP);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0070BD60 XB1.2.1 ? PC1.2 F0x0089CEC0 PC1.1 F0x006C8C00 PC1.0 F0x006C8AD0 XB1.0 ?.
inline void NiBoolInterpolator::SetBoolData(NiBoolData* pkBoolData)
{
    m_spBoolData = pkBoolData;
}

#endif
