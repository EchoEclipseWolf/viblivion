// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h).
#ifndef GAMEBRYO_NIPOSDATA_H
#define GAMEBRYO_NIPOSDATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiStream;

// Type location src: OR PDB.
// CLASS NiPosData. Name src: EXE
class NiPosData : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumKeys() const { return m_uiNumKeys; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPosData()
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = NiAnimationKey::NOINTERP;
        m_ucKeySize = 0;
    }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9D40 XB1.2.1 0x82681980 PC1.2 0x00976360 PC1.1 0x0077A080 PC1.0 0x0077A260 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3800 XB1.2.1 ? PC1.2 0x0096FF20 PC1.1 0x00773A10 PC1.0 0x00773CB0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9F90 XB1.2.1 0x82681C90 PC1.2 0x009765B0 PC1.1 0x0077A2F0 PC1.0 0x0077A4D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DA040 XB1.2.1 0x82681D80 PC1.2 0x00976660 PC1.1 0x0077A3A0 PC1.0 0x0077A580 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9DC0 XB1.2.1 0x826819F8 PC1.2 0x009763E0 PC1.1 0x0077A100 PC1.0 0x0077A2E0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006DA0C0 XB1.2.1 0x82681E30 PC1.2 0x009766E0 PC1.1 0x0077A410 PC1.0 0x0077A5F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9C90 XB1.2.1 0x826818C8 PC1.2 0x009762B0 PC1.1 0x00779F90 PC1.0 0x0077A170 XB1.0 ?.
    virtual ~NiPosData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9E40 XB1.2.1 0x82681AC0 PC1.2 0x00976460 PC1.1 0x0077A180 PC1.0 0x0077A360 XB1.0 ?.
    void ReplaceAnim(NiPosKey* pkKeys, unsigned int uiNumKeys,
        NiPosKey::KeyType eType);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9D00 XB1.2.1 ? PC1.2 0x00976320 PC1.1 0x0077A000 PC1.0 0x0077A1E0 XB1.0 ?.
    void SetAnim(NiPosKey* pkKeys, unsigned int uiNumKeys,
        NiPosKey::KeyType eType);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D8CB0 XB1.2.1 ? PC1.2 0x00975280 PC1.1 0x0077A040 PC1.0 0x0077A220 XB1.0 ?.
    void GuaranteeKeysAtStartAndEnd(
        float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPosDataPtr -> NiPointer<NiPosData>).
    // FUNCTION PC1.2.1 0x006D9EA0 XB1.2.1 0x82681B60 PC1.2 0x009764C0 PC1.1 0x0077A1E0 PC1.0 0x0077A3C0 XB1.0 ?.
    NiPointer<NiPosData> GetSequenceData(float fStartTime, float fEndTime);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPosKey* GetAnim(unsigned int& iNumKeys, NiPosKey::KeyType& eType,
        unsigned char& ucSize) const
    {
        iNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

protected:
    UInt32 m_uiNumKeys;                 // 08. Name src: Gamebryo 1.2.2.6
    NiPosKey* m_pkKeys;                 // 0C. Name src: Gamebryo 1.2.2.6
    NiPosKey::KeyType m_eType;          // 10. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucKeySize;                  // 14. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#endif
