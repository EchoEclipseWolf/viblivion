// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTransformData.h).
#ifndef GAMEBRYO_NITRANSFORMDATA_H
#define GAMEBRYO_NITRANSFORMDATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"

// Type location src: OR PDB.
// CLASS NiTransformData. Name src: EXE
class NiTransformData : public NiObject
{
    friend class NiTransformInterpolator;  // GetPosAnim copies cannot
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumPosKeys() const { return m_usNumPosKeys; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumRotKeys() const { return m_usNumRotKeys; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumScaleKeys() const { return m_usNumScaleKeys; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E1C00 XB1.2.1 ? PC1.2 0x0097E120 PC1.1 0x00781AC0 PC1.0 0x00781CA0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E1A70 XB1.2.1 0x8268A6F8 PC1.2 0x0097DF90 PC1.1 0x00781950 PC1.0 0x00781B30 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x006E2180 XB1.2.1 0x8268AE28 PC1.2 0x0097E6A0 PC1.1 0x00782030 PC1.0 0x00782210 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E23A0 XB1.2.1 0x8268B0C8 PC1.2 0x0097E8C0 PC1.1 0x00782240 PC1.0 0x00782420 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E1CA0 XB1.2.1 0x8268A7A0 PC1.2 0x0097E1C0 PC1.1 0x00781B50 PC1.0 0x00781D30 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006E2500 XB1.2.1 0x8268B288 PC1.2 0x0097EA20 PC1.1 0x00782390 PC1.0 0x00782570 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8268A538 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiTransformData()
    {
        m_usNumRotKeys = 0;
        m_pkRotKeys = 0;
        m_eRotType = NiAnimationKey::NOINTERP;
        m_ucRotSize = 0;
        m_usNumPosKeys = 0;
        m_pkPosKeys = 0;
        m_ePosType = NiAnimationKey::NOINTERP;
        m_ucPosSize = 0;
        m_usNumScaleKeys = 0;
        m_pkScaleKeys = 0;
        m_eScaleType = NiAnimationKey::NOINTERP;
        m_ucScaleSize = 0;
    }
    // FUNCTION PC1.2.1 0x006E1DE0 XB1.2.1 0x8268A980 PC1.2 0x0097E300 PC1.1 0x00781CB0 PC1.0 0x00781E90 XB1.0 ?.
    virtual ~NiTransformData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    UInt16 m_usNumRotKeys;       // 08. Name src: OR PDB
    UInt16 m_usNumPosKeys;       // 0A. Name src: OR PDB
    UInt16 m_usNumScaleKeys;     // 0C. Name src: OR PDB
    NiAnimationKey::KeyType m_eRotType;    // 10. Name src: Gamebryo 1.2.2.6
    NiAnimationKey::KeyType m_ePosType;    // 14. Name src: Gamebryo 1.2.2.6
    NiAnimationKey::KeyType m_eScaleType;  // 18. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucRotSize;           // 1C. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucPosSize;           // 1D. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucScaleSize;         // 1E. Name src: Gamebryo 1.2.2.6
    NiRotKey* m_pkRotKeys;           // 20. Name src: Gamebryo 1.2.2.6
    NiPosKey* m_pkPosKeys;           // 24. Name src: Gamebryo 1.2.2.6
    NiFloatKey* m_pkScaleKeys;         // 28. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRotKey* GetRotAnim(UInt32& ruiNumKeys, NiAnimationKey::KeyType& reType, UInt8& rucSize) const
    {
        ruiNumKeys = m_usNumRotKeys;
        reType = m_eRotType;
        rucSize = m_ucRotSize;
        return m_pkRotKeys;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPosKey* GetPosAnim(UInt32& ruiNumKeys, NiAnimationKey::KeyType& reType, UInt8& rucSize) const
    {
        ruiNumKeys = m_usNumPosKeys;
        reType = m_ePosType;
        rucSize = m_ucPosSize;
        return m_pkPosKeys;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey* GetScaleAnim(UInt32& ruiNumKeys, NiAnimationKey::KeyType& reType, UInt8& rucSize) const
    {
        ruiNumKeys = m_usNumScaleKeys;
        reType = m_eScaleType;
        rucSize = m_ucScaleSize;
        return m_pkScaleKeys;
    }

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_uiNumRotKeys -> m_usNumRotKeys).
    // FUNCTION PC1.2.1 0x006E1E90 XB1.2.1 0x8268AA38 PC1.2 0x0097E3B0 PC1.1 0x00781D50 PC1.0 0x00781F30 XB1.0 ?.
    void ReplaceRotAnim(NiRotKey* keys, UInt32 count, NiAnimationKey::KeyType type);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E1F00 XB1.2.1 0x8268AAF0 PC1.2 0x0097E420 PC1.1 0x00781DC0 PC1.0 0x00781FA0 XB1.0 ?.
    void ReplacePosAnim(NiPosKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E1F60 XB1.2.1 0x8268AB90 PC1.2 0x0097E480 PC1.1 0x00781E20 PC1.0 0x00782000 XB1.0 ?.
    void ReplaceScaleAnim(NiFloatKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRotAnim(NiRotKey* keys, UInt32 count, NiAnimationKey::KeyType type);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_uiNumPosKeys -> m_usNumPosKeys; m_uiNumPosKeys -> m_usNumPosKeys; NiPosKey -> NiAnimationKey; +NiAnimationKey::POSKEY,).
    // FUNCTION PC1.2.1 0x006E1A80 XB1.2.1 ? PC1.2 0x0097DFA0 PC1.1 0x00781960 PC1.0 0x00781B40 XB1.0 ?.
    void SetPosAnim(NiPosKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_uiNumScaleKeys -> m_usNumScaleKeys; m_uiNumScaleKeys -> m_usNumScaleKeys; NiFloatKey -> NiAnimationKey; +NiAnimationKey::FLOATKEY,).
    // FUNCTION PC1.2.1 0x006E1AC0 XB1.2.1 ? PC1.2 0x0097DFE0 PC1.1 0x007819A0 PC1.0 0x00781B80 XB1.0 ?.
    void SetScaleAnim(NiFloatKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006E1B00 XB1.2.1 0x8268A5A8 PC1.2 0x0097E020 PC1.1 0x007819E0 PC1.0 0x00781BC0 XB1.0 ?.
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E1FC0 XB1.2.1 0x8268AC28 PC1.2 0x0097E4E0 PC1.1 0x00781E80 PC1.0 0x00782060 XB1.0 ?.
    NiPointer<NiTransformData> GetSequenceData(
        float fStartTime, float fEndTime);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CleanRotAnim(NiRotKey* pkRotKeys, UInt32 uiRotKeys, NiAnimationKey::KeyType eType);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#endif
