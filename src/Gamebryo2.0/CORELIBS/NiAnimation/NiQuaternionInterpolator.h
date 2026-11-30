// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiQuaternionInterpolator.h).
#ifndef GAMEBRYO_NIQUATERNIONINTERPOLATOR_H
#define GAMEBRYO_NIQUATERNIONINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiInterpolator;

class NiStream;

class NiCloningProcess;

class NiRotData;

class NiObject;

class NiObjectNET;

// Type location src: OR PDB.
// CLASS NiQuaternionInterpolator. Name src: EXE
class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRotData* GetQuaternionData() const { return m_spQuaternionData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiRotKey* GetKeys(unsigned int& uiNumKeys, NiRotKey::KeyType& eType, unsigned char& ucSize) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9980 XB1.2.1 0x82681618 PC1.2 0x00975FA0 PC1.1 0x00779BC0 PC1.0 0x00779DD0 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit NiQuaternionInterpolator(NiRotData* pkQuaternionData = 0);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit NiQuaternionInterpolator(NiQuaternion kPoseValue);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D93F0 XB1.2.1 0x826811E8 PC1.2 0x00975A20 PC1.1 0x00779690 PC1.0 0x00779930 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 F0x00779DA0 PC1.0 0x00779F80 XB1.0 ?.
    virtual ~NiQuaternionInterpolator();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9B10 XB1.2.1 0x826816B8 PC1.2 0x00976130 PC1.1 0x00779E10 PC1.0 0x00779FF0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 F0x006E3D80 XB1.2.1 ? PC1.2 F0x0097FD60 PC1.1 F0x00779C60 PC1.0 0x00779E70 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}).
    // FUNCTION PC1.2.1 0x006D9A30 XB1.2.1 ? PC1.2 0x00976050 PC1.1 F0x00779CC0 PC1.0 F0x00783F70 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9A60 XB1.2.1 0x82681090 PC1.2 0x00976080 PC1.1 0x00779CF0 PC1.0 0x00779ED0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9A90 XB1.2.1 0x826810F0 PC1.2 0x009760B0 PC1.1 0x00779D20 PC1.0 0x00779F00 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D9BC0 XB1.2.1 0x82681790 PC1.2 0x009761E0 PC1.1 0x00779EC0 PC1.0 0x0077A0A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9800 XB1.2.1 0x82681450 PC1.2 0x00975E20 PC1.1 0x00779A40 PC1.0 0x00779CE0 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsQuaternionValueSupported() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D95C0 XB1.2.1 0x82680E88 PC1.2 0x00975BE0 PC1.1 0x00779800 PC1.0 0x00779AA0 XB1.0 ?.
    virtual void Collapse();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D94A0 XB1.2.1 0x82681278 PC1.2 0x00975AC0 PC1.1 0x007796F0 PC1.0 0x00779990 XB1.0 ?.
    virtual void GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9710 XB1.2.1 0x82681020 PC1.2 0x00975D30 PC1.1 0x00779950 PC1.0 0x00779BF0 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiRotDataPtr -> NiPointer<NiRotData>).
    // FUNCTION PC1.2.1 0x006D9740 XB1.2.1 0x82681378 PC1.2 0x00975D60 PC1.1 0x00779960 PC1.0 0x00779C00 XB1.0 ?.
    virtual NiInterpolator* GetSequenceInterpolator(
        float fStartTime, float fEndTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
    virtual UInt16 GetKeyChannelCount() const { return 1; }
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006D9480 XB1.2.1 ? PC1.2 F0x00975AB0 PC1.1 F0x007796A0 PC1.0 F0x00779940 XB1.0 ?.
    virtual UInt32 GetKeyCount(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiRotData*pkData=m_spQuaternionData;; m_spQuaternionData -> pkData; m_spQuaternionData -> pkData).
    // FUNCTION PC1.2.1 F0x006E3910 XB1.2.1 ? PC1.2 F0x0097F8E0 PC1.1 F0x007796B0 PC1.0 F0x00779950 XB1.0 ?.
    virtual NiAnimationKey::KeyType GetKeyType(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D93E0 XB1.2.1 ? PC1.2 0x009759C0 PC1.1 0x00779680 PC1.0 0x00779920 XB1.0 ?.
    virtual NiAnimationKey::KeyContent GetKeyContent(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006D9490 XB1.2.1 ? PC1.2 F0x0097F8F0 PC1.1 F0x007796C0 PC1.0 F0x00779960 XB1.0 ?.
    virtual NiAnimationKey* GetKeyArray(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiRotData*pkData=m_spQuaternionData;; m_spQuaternionData -> pkData; 0x00 -> 0; m_spQuaternionData -> pkData).
    // FUNCTION PC1.2.1 F0x006E3920 XB1.2.1 ? PC1.2 F0x0097F900 PC1.1 F0x007796D0 PC1.0 F0x00779970 XB1.0 ?.
    virtual UInt8 GetKeyStride(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D95A0 XB1.2.1 0x82680E10 PC1.2 0x00975BC0 PC1.1 0x007797D0 PC1.0 0x00779A70 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetQuaternionData(NiRotData* pkQuaternionData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPoseValue(NiQuaternion kPoseValue);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D98F0 XB1.2.1 ? PC1.2 0x00975F10 PC1.1 0x00779B30 PC1.0 0x00783E40 XB1.0 ?.
    void CopyMembers(NiQuaternionInterpolator* dest,
        NiCloningProcess& cloning);

    NiQuaternion m_kQuaternionValue;  // Name src: Gamebryo 1.2.2.6
    NiPointer<NiRotData> m_spQuaternionData;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastIdx;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplaceKeys(NiRotKey* pkKeys, unsigned int uiNumKeys,
            NiRotKey::KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetKeys(NiRotKey* pkKeys, unsigned int uiNumKeys,
            NiRotKey::KeyType eType);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternionInterpolator::ReplaceKeys(NiRotKey* pkKeys,
    unsigned int uiNumKeys, NiRotKey::KeyType eType)
{
    if (uiNumKeys > 0)
    {
        if (!m_spQuaternionData)
        {
            m_spQuaternionData = new NiRotData;
        }

        m_spQuaternionData->ReplaceAnim(pkKeys, uiNumKeys, eType);
        m_uiLastIdx = 0;
    }
    else if (m_spQuaternionData)
    {
        m_spQuaternionData->ReplaceAnim(NULL, 0, NiAnimationKey::NOINTERP);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternionInterpolator::SetKeys(NiRotKey* pkKeys,
    unsigned int uiNumKeys, NiRotKey::KeyType eType)
{
    if (uiNumKeys > 0)
    {
        if (!m_spQuaternionData)
        {
            m_spQuaternionData = new NiRotData;
        }

        m_spQuaternionData->SetAnim(pkKeys, uiNumKeys, eType);
        m_uiLastIdx = 0;
    }
    else if (m_spQuaternionData)
    {
        m_spQuaternionData->SetAnim(NULL, 0, NiAnimationKey::NOINTERP);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternionInterpolator::SetQuaternionData(NiRotData* data)
{
    m_spQuaternionData = data;
}

#endif
