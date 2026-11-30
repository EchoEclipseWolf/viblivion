// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiColorData.h).
#ifndef GAMEBRYO_NICOLORDATA_H
#define GAMEBRYO_NICOLORDATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"

// Type location src: OR PDB.
// CLASS NiColorData. Name src: EXE
class NiColorData : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumKeys() const { return m_uiNumKeys; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorKey* GetAnim(unsigned int& uiNumKeys, NiColorKey::KeyType& eType,
        unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4520 XB1.2.1 0x8268D218 PC1.2 0x009804B0 PC1.1 0x00784490 PC1.0 0x00784720 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E4460 XB1.2.1 ? PC1.2 0x009803F0 PC1.1 0x007843D0 PC1.0 0x00784660 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4790 XB1.2.1 0x8268D5B8 PC1.2 0x00980720 PC1.1 0x00784710 PC1.0 0x007849A0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4820 XB1.2.1 0x8268D670 PC1.2 0x009807B0 PC1.1 0x007847A0 PC1.0 0x00784A30 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E45A0 XB1.2.1 0x8268D290 PC1.2 0x00980530 PC1.1 0x00784500 PC1.0 0x00784790 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E48A0 XB1.2.1 0x8268D720 PC1.2 0x00980830 PC1.1 0x00784810 PC1.0 0x00784AA0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4470 XB1.2.1 ? PC1.2 0x00980400 PC1.1 0x007843E0 PC1.0 0x00784670 XB1.0 ?.
    virtual ~NiColorData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAnim(NiColorKey* pkKeys, unsigned int uiNumKeys, NiColorKey::KeyType eType);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E4640 XB1.2.1 0x8268D3E8 PC1.2 0x009805D0 PC1.1 0x007845A0 PC1.0 0x00784830 XB1.0 ?.
    void ReplaceAnim(NiColorKey* pkKeys, unsigned int uiNumKeys, NiColorKey::KeyType eType);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E44E0 XB1.2.1 0x8268D1B8 PC1.2 0x00980470 PC1.1 0x00784450 PC1.0 0x007846E0 XB1.0 ?.
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiColorDataPtr -> NiPointer<NiColorData>).
    // FUNCTION PC1.2.1 0x006E46A0 XB1.2.1 0x8268D488 PC1.2 0x00980630 PC1.1 0x00784600 PC1.0 0x00784890 XB1.0 ?.
    NiPointer<NiColorData> GetSequenceData(float fStartTime, float fEndTime);

protected:
    UInt32 m_uiNumKeys;                 // 08. Name src: Gamebryo 1.2.2.6
    NiColorKey* m_pkKeys;               // 0C. Name src: Gamebryo 1.2.2.6
    NiColorKey::KeyType m_eType;        // 10. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucKeySize;                  // 14. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#endif
