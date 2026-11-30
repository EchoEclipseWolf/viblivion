// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiUVData.h).
#ifndef GAMEBRYO_NIUVDATA_H
#define GAMEBRYO_NIUVDATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

class NiStream;

// Type location src: OR PDB.
// CLASS NiUVData. Name src: EXE
class NiUVData : public NiObject
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D46D0 XB1.2.1 0x8267B970 PC1.2 0x00970E30 PC1.1 0x00774970 PC1.0 0x00774C00 XB1.0 ?.
    NiUVData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D4730 XB1.2.1 0x8267BA58 PC1.2 0x00970E90 PC1.1 0x007749D0 PC1.0 0x00774C60 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4B90 XB1.2.1 0x8267C048 PC1.2 0x009712F0 PC1.1 0x00774E50 PC1.0 0x007750D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4DF0 XB1.2.1 0x8267C328 PC1.2 0x00971550 PC1.1 0x00775090 PC1.0 0x00775310 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4870 XB1.2.1 0x8267BB38 PC1.2 0x00970FD0 PC1.1 0x00774B00 PC1.0 0x00774D80 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
    // FUNCTION PC1.2.1 0x006D4F70 XB1.2.1 0x8267C548 PC1.2 0x009716D0 PC1.1 0x00775200 PC1.0 0x00775480 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4740 XB1.2.1 0x8267BA68 PC1.2 0x00970EA0 PC1.1 0x007749E0 PC1.0 0x00774C70 XB1.0 ?.
    virtual ~NiUVData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4800 XB1.2.1 0x8267BA10 PC1.2 0x00970F60 PC1.1 0x00774A90 PC1.0 0x00774D20 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4A10 XB1.2.1 0x8267BDE8 PC1.2 0x00971170 PC1.1 0x00774CD0 PC1.0 0x00774F50 XB1.0 ?.
    void ReplaceUOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
        NiAnimationKey::KeyType eType);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4A70 XB1.2.1 0x8267BE80 PC1.2 0x009711D0 PC1.1 0x00774D30 PC1.0 0x00774FB0 XB1.0 ?.
    void ReplaceVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
        NiAnimationKey::KeyType eType);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4AD0 XB1.2.1 0x8267BF18 PC1.2 0x00971230 PC1.1 0x00774D90 PC1.0 0x00775010 XB1.0 ?.
    void ReplaceUTilingAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
        NiAnimationKey::KeyType eType);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D4B30 XB1.2.1 0x8267BFB0 PC1.2 0x00971290 PC1.1 0x00774DF0 PC1.0 0x00775070 XB1.0 ?.
    void ReplaceVTilingAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
        NiAnimationKey::KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
        NiAnimationKey::KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
        NiAnimationKey::KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUTilingAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
        NiAnimationKey::KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVTilingAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
        NiAnimationKey::KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GuaranteeKeysAtStartAndEnd(float startTime, float endTime);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey* GetUOffsetAnim(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const
    {
        numKeys = m_uiNumUOffsetKeys;
        type = m_eUOffsetType;
        size = m_ucUOffsetSize;
        return m_pkUOffsetKeys;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey* GetVOffsetAnim(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const
    {
        numKeys = m_uiNumVOffsetKeys;
        type = m_eVOffsetType;
        size = m_ucVOffsetSize;
        return m_pkVOffsetKeys;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey* GetUTilingAnim(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const
    {
        numKeys = m_uiNumUTilingKeys;
        type = m_eUTilingType;
        size = m_ucUTilingSize;
        return m_pkUTilingKeys;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey* GetVTilingAnim(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const
    {
        numKeys = m_uiNumVTilingKeys;
        type = m_eVTilingType;
        size = m_ucVTilingSize;
        return m_pkVTilingKeys;
    }

protected:
    UInt32 m_uiNumUOffsetKeys;  // Name src: Gamebryo 1.2.2.6
    NiFloatKey* m_pkUOffsetKeys;  // Name src: Gamebryo 1.2.2.6
    NiAnimationKey::KeyType m_eUOffsetType;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumVOffsetKeys;  // Name src: Gamebryo 1.2.2.6
    NiFloatKey* m_pkVOffsetKeys;  // Name src: Gamebryo 1.2.2.6
    NiAnimationKey::KeyType m_eVOffsetType;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumUTilingKeys;  // Name src: Gamebryo 1.2.2.6
    NiFloatKey* m_pkUTilingKeys;  // Name src: Gamebryo 1.2.2.6
    NiAnimationKey::KeyType m_eUTilingType;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumVTilingKeys;  // Name src: Gamebryo 1.2.2.6
    NiFloatKey* m_pkVTilingKeys;  // Name src: Gamebryo 1.2.2.6
    NiAnimationKey::KeyType m_eVTilingType;  // Name src: Gamebryo 1.2.2.6
    float m_fLastUOffset;  // Name src: Gamebryo 1.2.2.6
    float m_fLastVOffset;  // Name src: Gamebryo 1.2.2.6
    float m_fLastUTiling;  // Name src: Gamebryo 1.2.2.6
    float m_fLastVTiling;  // Name src: Gamebryo 1.2.2.6
    UInt8 m_ucUOffsetSize;  // Name src: Gamebryo 1.2.2.6
    UInt8 m_ucVOffsetSize;  // Name src: Gamebryo 1.2.2.6
    UInt8 m_ucUTilingSize;  // Name src: Gamebryo 1.2.2.6
    UInt8 m_ucVTilingSize;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumUOffsetKeys() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumVOffsetKeys() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumUTilingKeys() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumVTilingKeys() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastUOffset() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastVOffset() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastUTiling() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastVTiling() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLastUVOffsetTiling(float fUOffset, float fVOffset, float fUTiling, float fVTiling);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiUVData::GetNumUOffsetKeys() const
{
    return m_uiNumUOffsetKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiUVData::GetNumVOffsetKeys() const
{
    return m_uiNumVOffsetKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiUVData::GetNumUTilingKeys() const
{
    return m_uiNumUTilingKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiUVData::GetNumVTilingKeys() const
{
    return m_uiNumVTilingKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiUVData::GetLastUOffset() const
{
    return m_fLastUOffset;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiUVData::GetLastVOffset() const
{
    return m_fLastVOffset;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiUVData::GetLastUTiling() const
{
    return m_fLastUTiling;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiUVData::GetLastVTiling() const
{
    return m_fLastVTiling;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiUVData::SetLastUVOffsetTiling(float fUOffset, float fVOffset, 
    float fUTiling, float fVTiling)
{
    m_fLastUOffset = fUOffset;
    m_fLastVOffset = fVOffset;
    m_fLastUTiling = fUTiling;
    m_fLastVTiling = fVTiling;
}

#endif
