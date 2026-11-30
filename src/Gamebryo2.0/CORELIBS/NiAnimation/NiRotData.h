// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiRotData.h).
#ifndef GAMEBRYO_NIROTDATA_H
#define GAMEBRYO_NIROTDATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

class NiStream;

// Type location src: OR PDB.
// CLASS NiRotData. Name src: EXE
class NiRotData : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumKeys() const { return m_uiNumKeys; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRotKey* GetAnim(unsigned int& iNumKeys, NiRotKey::KeyType& eType, unsigned char& ucSize) const
    {
        iNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRotData()
        : m_uiNumKeys(0), m_pkKeys(0), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0) {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D8CF0 XB1.2.1 ? PC1.2 0x009752C0 PC1.1 0x00778F70 PC1.0 0x007791E0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D8C30 XB1.2.1 ? PC1.2 0x00975200 PC1.1 0x00778EF0 PC1.0 0x00779160 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D8F60 XB1.2.1 0x826808D0 PC1.2 F0x006F5AA0 PC1.1 0x00779200 PC1.0 0x00779470 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D9010 XB1.2.1 0x826809C0 PC1.2 F0x006F5BF0 PC1.1 0x007792B0 PC1.0 0x00779520 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D8D70 XB1.2.1 0x826805A8 PC1.2 F0x009744E0 PC1.1 0x00778FF0 PC1.0 0x00779260 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D9090 XB1.2.1 0x82680A70 PC1.2 F0x006F5C60 PC1.1 0x00779320 PC1.0 0x00779590 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D8C40 XB1.2.1 ? PC1.2 0x00975210 PC1.1 0x00778F00 PC1.0 0x00779170 XB1.0 ?.
    virtual ~NiRotData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D8CB0 XB1.2.1 ? PC1.2 F0x00975280 PC1.1 F0x0077A040 PC1.0 F0x0077A220 XB1.0 ?.
    void SetAnim(NiRotKey* pkKeys, unsigned int uiNumKeys,
        NiRotKey::KeyType eType);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D8E10 XB1.2.1 0x82680700 PC1.2 0x009753E0 PC1.1 0x00779090 PC1.0 0x00779300 XB1.0 ?.
    void ReplaceAnim(NiRotKey* pkKeys, unsigned int uiNumKeys,
        NiRotKey::KeyType eType);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D8CB0 XB1.2.1 ? PC1.2 F0x00975280 PC1.1 F0x0077A040 PC1.0 F0x0077A220 XB1.0 ?.
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiRotDataPtr -> NiPointer<NiRotData>).
    // FUNCTION PC1.2.1 0x006D8E70 XB1.2.1 0x826807A0 PC1.2 0x00975440 PC1.1 0x007790F0 PC1.0 0x00779360 XB1.0 ?.
    NiPointer<NiRotData> GetSequenceData(float fStartTime, float fEndTime);

protected:
    UInt32 m_uiNumKeys;  // Name src: Gamebryo 1.2.2.6
    NiRotKey* m_pkKeys;  // Name src: Gamebryo 1.2.2.6
    NiRotKey::KeyType m_eType;  // Name src: Gamebryo 1.2.2.6
    UInt8 m_ucKeySize;  // Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#endif
