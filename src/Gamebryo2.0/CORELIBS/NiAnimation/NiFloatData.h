// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h).
#ifndef GAMEBRYO_NIFLOATDATA_H
#define GAMEBRYO_NIFLOATDATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiStream;

// Type location src: OR PDB.
// CLASS NiFloatData. Name src: EXE
class NiFloatData : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumKeys() const { return m_uiNumKeys; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3440 XB1.2.1 ? PC1.2 0x0096EB00 PC1.1 0x007833B0 PC1.0 0x007835C0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82648E60 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiFloatData()
        : m_uiNumKeys(0), m_pkKeys(0), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0) {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D1800 XB1.2.1 ? PC1.2 0x00914CD0 PC1.1 0x0073DDA0 PC1.0 0x0073DF50 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3690 XB1.2.1 0x8267A2D8 PC1.2 0x0096ED50 PC1.1 0x00783620 PC1.0 0x00783830 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3740 XB1.2.1 0x8267A3C0 PC1.2 0x0096EE00 PC1.1 0x007836D0 PC1.0 0x007838E0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E34C0 XB1.2.1 0x8267A040 PC1.2 0x0096EB80 PC1.1 0x00783430 PC1.0 0x00783640 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E37C0 XB1.2.1 0x8267A468 PC1.2 0x0096EE80 PC1.1 0x00783740 PC1.0 0x00783950 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3340 XB1.2.1 0x82679F10 PC1.2 0x0096EA00 PC1.1 0x007832B0 PC1.0 0x007834C0 XB1.0 ?.
    virtual ~NiFloatData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3540 XB1.2.1 0x8267A108 PC1.2 0x0096EC00 PC1.1 0x007834B0 PC1.0 0x007836C0 XB1.0 ?.
    void ReplaceAnim(NiFloatKey* pkFloatKeys, unsigned int uiNumKeys,
        NiFloatKey::KeyType eType);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E33B0 XB1.2.1 ? PC1.2 0x0096EA70 PC1.1 0x00783320 PC1.0 0x00783530 XB1.0 ?.
    void SetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
        NiFloatKey::KeyType eType);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E3400 XB1.2.1 0x82679EC0 PC1.2 0x0096EAC0 PC1.1 0x00783370 PC1.0 0x00783580 XB1.0 ?.
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiFloatDataPtr -> NiPointer<NiFloatData>).
    // FUNCTION PC1.2.1 0x006E35A0 XB1.2.1 0x8267A1A8 PC1.2 0x0096EC60 PC1.1 0x00783510 PC1.0 0x00783720 XB1.0 ?.
    NiPointer<NiFloatData> GetSequenceData(float fStartTime, float fEndTime);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey* GetAnim(unsigned int& iNumKeys, NiFloatKey::KeyType& eType,
        unsigned char& ucSize) const
    {
        iNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

protected:
    UInt32 m_uiNumKeys;                 // 08. Name src: Gamebryo 1.2.2.6
    NiFloatKey* m_pkKeys;               // 0C. Name src: Gamebryo 1.2.2.6
    NiFloatKey::KeyType m_eType;       // 10. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucKeySize;                  // 14. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#endif
