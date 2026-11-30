// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiColorInterpolator.h).
#ifndef GAMEBRYO_NICOLORINTERPOLATOR_H
#define GAMEBRYO_NICOLORINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiColorData;

class NiInterpolator;

class NiStream;

class NiCloningProcess;

class NiObject;

class NiObjectNET;

// Type location src: OR PDB.
// CLASS NiColorInterpolator. Name src: EXE
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorData* GetColorData() const { return m_spColorData; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3CD0 XB1.2.1 0x8268C9D0 PC1.2 0x0097FCB0 PC1.1 0x00783C30 PC1.0 0x00783ED0 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3860 XB1.2.1 0x8268C4A0 PC1.2 0x0097F830 PC1.1 0x007837E0 PC1.0 0x007839F0 XB1.0 ?.
    explicit NiColorInterpolator(NiColorData* pkColorData = 0);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E38D0 XB1.2.1 0x8268C560 PC1.2 0x0097F8A0 PC1.1 0x00783850 PC1.0 0x00783A60 XB1.0 ?.
    explicit NiColorInterpolator(NiColorA kPoseValue);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E38C0 XB1.2.1 0x8268C550 PC1.2 0x0097F890 PC1.1 0x00783840 PC1.0 0x00783A50 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3E70 XB1.2.1 0x8268CBC0 PC1.2 0x0097FE50 PC1.1 0x00783DF0 PC1.0 0x007840C0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3D80 XB1.2.1 0x82681038 PC1.2 0x0097FD60 PC1.1 0x00779C60 PC1.0 F0x00779E70 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D9A30 XB1.2.1 0x8268C3D0 PC1.2 F0x00976050 PC1.1 0x00779CC0 PC1.0 0x00783F70 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3DE0 XB1.2.1 0x8268C440 PC1.2 0x0097FDC0 PC1.1 0x00783CD0 PC1.0 0x00781080 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3E10 XB1.2.1 0x8268CA70 PC1.2 0x0097FDF0 PC1.1 0x00783D00 PC1.0 0x00783FD0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E3F20 XB1.2.1 0x8268CC98 PC1.2 0x0097FF00 PC1.1 0x00783EA0 PC1.0 0x00784170 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3BE0 XB1.2.1 0x8268C808 PC1.2 0x0097FBC0 PC1.1 0x00783B40 PC1.0 0x00783D50 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsColorAValueSupported() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3960 XB1.2.1 0x8268C5D8 PC1.2 0x0097F940 PC1.1 0x007838C0 PC1.0 0x00783AD0 XB1.0 ?.
    virtual void Collapse();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3AF0 XB1.2.1 0x8268C3B8 PC1.2 0x0097FAD0 PC1.1 0x00783A50 PC1.0 0x00783C60 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiColorDataPtr -> NiPointer<NiColorData>).
    // FUNCTION PC1.2.1 0x006E3B20 XB1.2.1 0x8268C730 PC1.2 0x0097FB00 PC1.1 0x00783A60 PC1.0 0x00783C70 XB1.0 ?.
    virtual NiInterpolator* GetSequenceInterpolator(
        float fStartTime, float fEndTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
    virtual UInt16 GetKeyChannelCount() const { return 1; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9480 XB1.2.1 0x8268C278 PC1.2 0x00975AB0 PC1.1 0x007796A0 PC1.0 0x00779940 XB1.0 ?.
    virtual UInt32 GetKeyCount(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3910 XB1.2.1 0x8268C290 PC1.2 0x0097F8E0 PC1.1 0x007796B0 PC1.0 0x00779950 XB1.0 ?.
    virtual NiAnimationKey::KeyType GetKeyType(UInt16 usChannel) const;
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3850 XB1.2.1 0x82639100 PC1.2 0x0097F820 PC1.1 0x007837D0 PC1.0 0x007839E0 XB1.0 ?.
    virtual NiAnimationKey::KeyContent GetKeyContent(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9490 XB1.2.1 0x8268C2A8 PC1.2 0x0097F8F0 PC1.1 0x007796C0 PC1.0 0x00779960 XB1.0 ?.
    virtual NiAnimationKey* GetKeyArray(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3920 XB1.2.1 0x8268C2C0 PC1.2 0x0097F900 PC1.1 0x007796D0 PC1.0 0x00779970 XB1.0 ?.
    virtual UInt8 GetKeyStride(UInt16 usChannel) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3940 XB1.2.1 0x8268C2D8 PC1.2 0x0097F920 PC1.1 0x00783890 PC1.0 0x00783AA0 XB1.0 ?.
    virtual bool GetChannelPosed(UInt16 usChannel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DABF0 XB1.2.1 ? PC1.2 0x009759D0 PC1.1 - PC1.0 - XB1.0 ?.
    void SetColorData(NiColorData* pkColorData);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3AA0 XB1.2.1 0x8268C350 PC1.2 0x0097FA80 PC1.1 0x00783A00 PC1.0 0x00783C10 XB1.0 ?.
    void SetPoseValue(NiColorA kPoseValue);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiColorInterpolator* dest, NiCloningProcess& cloning);

    NiColorA m_kColorValue;  // Name src: Gamebryo 1.2.2.6
    NiPointer<NiColorData> m_spColorData;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLastIdx;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorKey* GetKeys(unsigned int& uiNumKeys, NiColorKey::KeyType& eType,
            unsigned char& ucSize) const;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplaceKeys(NiColorKey* pkKeys, unsigned int uiNumKeys,
            NiColorKey::KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetKeys(NiColorKey* pkKeys, unsigned int uiNumKeys,
            NiColorKey::KeyType eType);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey* NiColorInterpolator::GetKeys(unsigned int& uiNumKeys,
    NiColorKey::KeyType& eType, unsigned char& ucSize) const
{
    if (m_spColorData)
    {
        return m_spColorData->GetAnim(uiNumKeys, eType, ucSize);
    }

    uiNumKeys = 0;
    eType = NiColorKey::NOINTERP;
    ucSize = 0;
    return NULL;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColorInterpolator::ReplaceKeys(NiColorKey* pkKeys,
    unsigned int uiNumKeys, NiColorKey::KeyType eType)
{
    if (uiNumKeys > 0)
    {
        if (!m_spColorData)
        {
            m_spColorData = new NiColorData;
        }

        m_spColorData->ReplaceAnim(pkKeys, uiNumKeys, eType);
        m_uiLastIdx = 0;
    }
    else if (m_spColorData)
    {
        m_spColorData->ReplaceAnim(NULL, 0, NiAnimationKey::NOINTERP);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColorInterpolator::SetKeys(NiColorKey* pkKeys,
    unsigned int uiNumKeys, NiColorKey::KeyType eType)
{
    if (uiNumKeys > 0)
    {
        if (!m_spColorData)
        {
            m_spColorData = new NiColorData;
        }

        m_spColorData->SetAnim(pkKeys, uiNumKeys, eType);
        m_uiLastIdx = 0;
    }
    else if (m_spColorData)
    {
        m_spColorData->SetAnim(NULL, 0, NiAnimationKey::NOINTERP);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DABF0 XB1.2.1 ? PC1.2 0x009759D0 PC1.1 - PC1.0 - XB1.0 ?.
inline void NiColorInterpolator::SetColorData(NiColorData* pkColorData)
{
    m_spColorData = pkColorData;
}

#endif
