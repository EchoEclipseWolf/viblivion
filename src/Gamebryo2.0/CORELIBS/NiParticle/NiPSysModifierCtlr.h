// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h).
#ifndef GAMEBRYO_NIPSYSMODIFIERCTLR_H
#define GAMEBRYO_NIPSYSMODIFIERCTLR_H

#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"

class NiPSysModifier;

// Type location src: OR PDB.
// CLASS NiPSysModifierCtlr. Name src: EXE
class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetModifierName() const { return m_pcModifierName; }
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E540 XB1.2.1 0x8264D7A8 PC1.2 0x00923AF0 PC1.1 0x007B4920 PC1.0 0x007B4A40 XB1.0 ?.
    NiPSysModifierCtlr();
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E700 XB1.2.1 0x8264D8B0 PC1.2 0x00923CB0 PC1.1 0x007B4AC0 PC1.0 0x007B4BE0 XB1.0 ?.
    virtual ~NiPSysModifierCtlr();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006C3680 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x007BBC80 PC1.0 F0x006FF210 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075E560 XB1.2.1 0x8264D7F0 PC1.2 0x00923B10 PC1.1 0x007B4940 PC1.0 0x007B4A60 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E460 XB1.2.1 0x8264D5C0 PC1.2 0x009239F0 PC1.1 0x007DE290 PC1.0 0x007B4940 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E480 XB1.2.1 ? PC1.2 F0x00987360 PC1.1 F0x007DE2B0 PC1.0 0x007B4960 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006ECCB0 XB1.2.1 0x82695A88 PC1.2 F0x00987510 PC1.1 F0x007DE2E0 PC1.0 0x007B4970 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E490 XB1.2.1 0x8264D608 PC1.2 0x00923A10 PC1.1 0x007B4870 PC1.0 0x007B4990 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0075E670 XB1.2.1 0x8264D848 PC1.2 0x00923C20 PC1.1 0x007B4A30 PC1.0 0x007B4B50 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E6C0 XB1.2.1 0x8264DA28 PC1.2 0x00923C70 PC1.1 0x007B4A80 PC1.0 0x007B4BA0 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E5C0 XB1.2.1 0x8264D918 PC1.2 0x00923B70 PC1.1 0x007B4990 PC1.0 0x007B4AB0 XB1.0 ?.
    virtual void SetTarget(NiObjectNET* pkTarget);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiParticleSystem::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x0075E600 XB1.2.1 0x8264D980 PC1.2 0x00923BB0 PC1.1 0x007B49D0 PC1.0 0x007B4AF0 XB1.0 ?.
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void HandleReset();
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; m_kModifierName -> m_pcModifierName; m_kModifierName -> m_pcModifierName).
    // FUNCTION PC1.2.1 0x0075E760 XB1.2.1 0x8264DA88 PC1.2 0x00923D10 PC1.1 0x007B4B20 PC1.0 0x007B4C40 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

protected:
    char* m_pcModifierName;             // 40. Name src: Gamebryo 1.2.2.6
    NiPSysModifier* m_pkModifier;       // 44. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0075E410 XB1.2.1 ? PC1.2 F0x009874A0 PC1.1 F0x007DE260 PC1.0 F0x007B4910 XB1.0 ?.
    void CopyMembers(NiPSysModifierCtlr* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysModifier* GetModifierPointer() const;
private:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetModifierPointerFromName();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetModifierName(const char* pcName);
public:
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006ECC80 XB1.2.1 ? PC1.2 F0x0051C110 PC1.1 F0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
    virtual const char* GetCtlrID();
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPSysModifier* NiPSysModifierCtlr::GetModifierPointer() const
{
    return m_pkModifier;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysModifierCtlr::GetModifierPointerFromName()
{
    assert(m_pkTarget && m_pcModifierName);
    m_pkModifier = ((NiParticleSystem*) m_pTarget)->GetModifierByName(
        m_pcModifierName);
    assert(m_pkModifier);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysModifierCtlr::SetModifierName(const char* pcName)
{
    assert(pcName);
    delete[] m_pcModifierName;
    m_pcModifierName = new char[strlen(pcName) + 1];
    strcpy(m_pcModifierName, pcName);
}

#endif
