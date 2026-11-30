// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlrData.h).
#ifndef GAMEBRYO_NIPSYSEMITTERCTLRDATA_H
#define GAMEBRYO_NIPSYSEMITTERCTLRDATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"

#ifndef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#endif

// Type location src: OR PDB.
// CLASS NiPSysEmitterCtlrData. Name src: EXE
class NiPSysEmitterCtlrData : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey* GetBirthRateKeys(UInt32& uiNumKeys, NiAnimationKey::KeyType& eType, UInt8& ucSize) const
    {
        uiNumKeys = m_uiNumBirthRateKeys;
        eType = m_eBirthRateKeyType;
        ucSize = m_ucBirthRateSize;
        return m_pkBirthRateKeys;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoolKey* GetEmitterActiveKeys(UInt32& uiNumKeys, NiAnimationKey::KeyType& eType, UInt8& ucSize)
    {
        uiNumKeys = m_uiNumEmitterActiveKeys;
        eType = m_eEmitterActiveKeyType;
        ucSize = m_ucEmitterActiveSize;
        return m_pkEmitterActiveKeys;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumBirthRateKeys() const { return m_uiNumBirthRateKeys; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumEmitterActiveKeys() const { return m_uiNumEmitterActiveKeys; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758360 XB1.2.1 0x82654808 PC1.2 0x0091D9A0 PC1.1 0x007ABB20 PC1.0 0x007ABBF0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysEmitterCtlrData() throw()
        : m_uiNumBirthRateKeys(0), m_pkBirthRateKeys(0),
          m_eBirthRateKeyType(NiAnimationKey::NOINTERP), m_uiNumEmitterActiveKeys(0),
          m_pkEmitterActiveKeys(0), m_eEmitterActiveKeyType(NiAnimationKey::NOINTERP)
    {
    }
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00758350 XB1.2.1 0x82654888 PC1.2 0x0091D990 PC1.1 0x007ABB10 PC1.0 0x007ABBE0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiPSysEmitterCtlrData();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00758580 XB1.2.1 0x82654C20 PC1.2 0x0091DBC0 PC1.1 0x007ABD30 PC1.0 0x007ABE00 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x007586D0 XB1.2.1 0x82654DB0 PC1.2 0x0091DD10 PC1.1 0x007ABE80 PC1.0 0x007ABF50 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007583A0 XB1.2.1 0x82654928 PC1.2 0x0091D9E0 PC1.1 0x007ABB60 PC1.0 0x007ABC30 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007587D0 XB1.2.1 0x82654EF8 PC1.2 0x0091DE10 PC1.1 0x007ABF70 PC1.0 0x007AC040 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBirthRateKeys(NiFloatKey* keys, UInt32 count, NiAnimationKey::KeyType type)
    {
        if (keys && count)
        {
            m_ucBirthRateSize = NiAnimationKey::GetKeySize(NiAnimationKey::FLOATKEY, type);
            m_pkBirthRateKeys = keys;
            m_uiNumBirthRateKeys = count;
            m_eBirthRateKeyType = type;
        }
        else
        {
            m_uiNumBirthRateKeys = 0;
            m_pkBirthRateKeys = 0;
            m_eBirthRateKeyType = NiAnimationKey::NOINTERP;
            m_ucBirthRateSize = 0;
        }
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEmitterActiveKeys(NiBoolKey* keys, UInt32 count, NiAnimationKey::KeyType type)
    {
        if (keys && count)
        {
            m_ucEmitterActiveSize = NiAnimationKey::GetKeySize(NiAnimationKey::BOOLKEY, type);
            m_pkEmitterActiveKeys = keys;
            m_uiNumEmitterActiveKeys = count;
            m_eEmitterActiveKeyType = type;
        }
        else
        {
            m_uiNumEmitterActiveKeys = 0;
            m_pkEmitterActiveKeys = 0;
            m_ucEmitterActiveSize = 0;
        }
    }
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00758460 XB1.2.1 0x82654A48 PC1.2 0x0091DAA0 PC1.1 0x007ABC20 PC1.0 0x007ABCF0 XB1.0 ?.
    void ReplaceBirthRateKeys(
        NiFloatKey* keys, UInt32 count, NiAnimationKey::KeyType type);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007584C0 XB1.2.1 0x82654AE0 PC1.2 0x0091DB00 PC1.1 0x007ABC80 PC1.0 0x007ABD50 XB1.0 ?.
    void ReplaceEmitterActiveKeys(
        NiBoolKey* keys, UInt32 count, NiAnimationKey::KeyType type);

protected:
    UInt32 m_uiNumBirthRateKeys;       // 08. Name src: Gamebryo 1.2.2.6
    NiFloatKey* m_pkBirthRateKeys;        // 0C. Name src: Gamebryo 1.2.2.6
    NiAnimationKey::KeyType m_eBirthRateKeyType;        // 10. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucBirthRateSize;           // 14. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumEmitterActiveKeys;   // 18. Name src: Gamebryo 1.2.2.6
    NiBoolKey* m_pkEmitterActiveKeys;    // 1C. Name src: Gamebryo 1.2.2.6
    NiAnimationKey::KeyType m_eEmitterActiveKeyType; // 20. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucEmitterActiveSize;       // 24. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
};

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00758460 XB1.2.1 0x82654A48 PC1.2 0x0091DAA0 PC1.1 0x007ABC20 PC1.0 0x007ABCF0 XB1.0 ?.
inline void NiPSysEmitterCtlrData::ReplaceBirthRateKeys(
    NiFloatKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkBirthRateKeys)
        NiAnimationKey::GetDeleteFunction(NiAnimationKey::FLOATKEY, m_eBirthRateKeyType)(m_pkBirthRateKeys);
    SetBirthRateKeys(pkKeys, uiNumKeys, eType);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007584C0 XB1.2.1 0x82654AE0 PC1.2 0x0091DB00 PC1.1 0x007ABC80 PC1.0 0x007ABD50 XB1.0 ?.
inline void NiPSysEmitterCtlrData::ReplaceEmitterActiveKeys(
    NiBoolKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkEmitterActiveKeys)
        NiAnimationKey::GetDeleteFunction(NiAnimationKey::FLOATKEY, m_eEmitterActiveKeyType)(
            m_pkEmitterActiveKeys);
    SetEmitterActiveKeys(pkKeys, uiNumKeys, eType);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysEmitterCtlrData::GuaranteeKeysAtStartAndEnd(float fStartTime,
    float fEndTime)
{
    if (m_uiNumBirthRateKeys > 0)
    {
        NiAnimationKey* pkKeys = m_pkBirthRateKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY,
            m_eBirthRateKeyType, pkKeys, m_uiNumBirthRateKeys, fStartTime,
            fEndTime);
        m_pkBirthRateKeys = (NiFloatKey*) pkKeys;
    }

    if (m_uiNumEmitterActiveKeys > 0)
    {
        NiAnimationKey* pkKeys = m_pkEmitterActiveKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::BOOLKEY, 
            m_eEmitterActiveKeyType, pkKeys,
            m_uiNumEmitterActiveKeys, fStartTime, fEndTime);
    }
}

#endif
