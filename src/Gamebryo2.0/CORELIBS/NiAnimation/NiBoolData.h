// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolData.h).
#ifndef GAMEBRYO_NIBOOLDATA_H
#define GAMEBRYO_NIBOOLDATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

#ifndef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#endif

// Type location src: OR PDB.
// CLASS NiBoolData. Name src: EXE
class NiBoolData : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumKeys() const { return m_uiNumKeys; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoolKey* GetAnim(unsigned int& iNumKeys, NiBoolKey::KeyType& eType, unsigned char& ucSize) const
    {
        iNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8740 XB1.2.1 0x82679918 PC1.2 0x0096E560 PC1.1 0x00788460 PC1.0 0x007886F0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82648DB0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiBoolData()
        : m_uiNumKeys(0), m_pkKeys(0), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0)
    {
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E86F0 XB1.2.1 ? PC1.2 0x00914CA0 PC1.1 0x00764A60 PC1.0 0x00764BA0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8A30 XB1.2.1 0x82679C78 PC1.2 0x0096E830 PC1.1 0x00788740 PC1.0 0x007889D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8AF0 XB1.2.1 ? PC1.2 0x0096E8F0 PC1.1 0x00788800 PC1.0 0x00788A90 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E87C0 XB1.2.1 0x82679990 PC1.2 0x0096E5E0 PC1.1 0x007884E0 PC1.0 0x00788770 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E8B70 XB1.2.1 ? PC1.2 0x0096E970 PC1.1 0x00788870 PC1.0 0x00788B00 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8840 XB1.2.1 0x82679A58 PC1.2 0x0096E660 PC1.1 0x00788560 PC1.0 0x007887F0 XB1.0 ?.
    virtual ~NiBoolData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E88C0 XB1.2.1 0x82679AA8 PC1.2 0x0096E6E0 PC1.1 0x007885D0 PC1.0 0x00788860 XB1.0 ?.
    void ReplaceAnim(NiBoolKey* pkKeys, unsigned int uiNumKeys,
        NiBoolKey::KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAnim(NiBoolKey* pkKeys, unsigned int uiNumKeys,
        NiBoolKey::KeyType eType);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E8700 XB1.2.1 0x826798C8 PC1.2 0x0096E520 PC1.1 0x00788420 PC1.0 0x007886B0 XB1.0 ?.
    void GuaranteeKeysAtStartAndEnd(
        float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiBoolDataPtr -> NiPointer<NiBoolData>).
    // FUNCTION PC1.2.1 0x006E8920 XB1.2.1 0x82679B48 PC1.2 0x0096E740 PC1.1 0x00788630 PC1.0 0x007888C0 XB1.0 ?.
    NiPointer<NiBoolData> GetSequenceData(float fStartTime, float fEndTime);

protected:
    UInt32 m_uiNumKeys;                 // 08. Name src: Gamebryo 1.2.2.6
    NiBoolKey* m_pkKeys;                // 0C. Name src: Gamebryo 1.2.2.6
    NiBoolKey::KeyType m_eType;        // 10. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucKeySize;                  // 14. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#endif
