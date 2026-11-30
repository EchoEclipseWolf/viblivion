// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.h).
#ifndef GAMEBRYO_NIEXTRADATACONTROLLER_H
#define GAMEBRYO_NIEXTRADATACONTROLLER_H

#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"

class NiExtraData;

// Type location src: OR PDB.
// CLASS NiExtraDataController. Name src: EXE
class NiExtraDataController : public NiSingleInterpController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetExtraDataName() { return m_pcExtraDataName; }
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECD20 XB1.2.1 0x82695CD0 PC1.2 0x00987580 PC1.1 0x007DE350 PC1.0 0x007DE300 XB1.0 ?.
    NiExtraDataController();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006ECD40 XB1.2.1 0x82695CC0 PC1.2 0x009875A0 PC1.1 0x007DE370 PC1.0 0x007DE320 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006ECEE0 XB1.2.1 0x82695B40 PC1.2 0x00987740 PC1.1 0x007DE4F0 PC1.0 0x007DE4A0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECF30 XB1.2.1 0x82695EE0 PC1.2 0x00987790 PC1.1 0x007DE550 PC1.0 0x007DE500 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075E460 XB1.2.1 ? PC1.2 F0x009239F0 PC1.1 F0x007DE290 PC1.0 F0x007B4940 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075E480 XB1.2.1 ? PC1.2 F0x00987360 PC1.1 F0x007DE2B0 PC1.0 F0x007B4960 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECC90 XB1.2.1 0x82695A58 PC1.2 0x009874F0 PC1.1 0x007DE2C0 PC1.0 0x007DE290 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (-);assert(m_pcExtraDataName).
    // FUNCTION PC1.2.1 0x006ECCB0 XB1.2.1 ? PC1.2 0x00987510 PC1.1 0x007DE2E0 PC1.0 F0x007B4970 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECF50 XB1.2.1 0x82695BA8 PC1.2 0x009877B0 PC1.1 0x007DE570 PC1.0 0x007DE520 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; m_kExtraDataName -> m_pcExtraDataName; m_kExtraDataName -> m_pcExtraDataName).
    // FUNCTION PC1.2.1 0x006ED000 XB1.2.1 0x82695F30 PC1.2 0x00987880 PC1.1 0x007DE640 PC1.0 0x007DE5F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECDE0 XB1.2.1 0x82695DB0 PC1.2 0x00987640 PC1.1 0x007DE400 PC1.0 0x007DE3B0 XB1.0 ?.
    virtual void SetTarget(NiObjectNET* pkTarget);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECD50 XB1.2.1 0x82695D18 PC1.2 0x009875B0 PC1.1 0x007DE380 PC1.0 0x007DE330 XB1.0 ?.
    virtual ~NiExtraDataController();

private:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECCD0 XB1.2.1 ? PC1.2 0x00987530 PC1.1 0x007DE300 PC1.0 0x007DE2B0 XB1.0 ?.
    void GetExtraDataPointerFromName();
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiObjectNET::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x006ECE30 XB1.2.1 0x82695E08 PC1.2 0x00987690 PC1.1 0x007DE450 PC1.0 0x007DE400 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075E410 XB1.2.1 0x82695AD0 PC1.2 0x009874A0 PC1.1 0x007DE260 PC1.0 0x007B4910 XB1.0 ?.
    void CopyMembers(NiExtraDataController* pkDest,
        NiCloningProcess& kCloning);
    char* m_pcExtraDataName;             // 40. Name src: Gamebryo 1.2.2.6
    NiPointer<NiExtraData> m_spExtraData; // 44. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007B47F0 PC1.0 0x007DE220 XB1.0 ?.
    NiExtraData* GetExtraDataPointer();
private:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007B47F0 PC1.0 0x007DE220 XB1.0 ?.
    void SetExtraDataName(const char* pcName);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006ECC80 XB1.2.1 ? PC1.2 F0x0051C110 PC1.1 F0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
    virtual const char* GetCtlrID();
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007B47F0 PC1.0 0x007DE220 XB1.0 ?.
inline NiExtraData* NiExtraDataController::GetExtraDataPointer()
{
    return m_spExtraData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007B47F0 PC1.0 0x007DE220 XB1.0 ?.
inline void NiExtraDataController::SetExtraDataName(const char* pcName)
{
    char* oldName = m_pcExtraDataName;
    delete oldName;
    size_t length = strlen(pcName) + 1;
    m_pcExtraDataName = new char[length];
    NiStrcpy(m_pcExtraDataName, length, pcName);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECCD0 XB1.2.1 ? PC1.2 0x00987530 PC1.1 0x007DE300 PC1.0 0x007DE2B0 XB1.0 ?.
inline void NiExtraDataController::GetExtraDataPointerFromName()
{
    assert(m_pTarget && m_pcExtraDataName);
    m_spExtraData = m_pTarget->GetExtraData(m_pcExtraDataName);
    assert(m_spExtraData);
}

#endif
