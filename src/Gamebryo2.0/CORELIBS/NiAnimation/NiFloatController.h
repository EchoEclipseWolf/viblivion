// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatController.h).
#ifndef GAMEBRYO_NIFLOATCONTROLLER_H
#define GAMEBRYO_NIFLOATCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

// Type location src: OR PDB.
// CLASS NiFloatController. Name src: EXE
class NiFloatController : public NiTimeController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatData* GetFloatData() { return m_spFloatData; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit NiFloatController(NiFloatData* data = 0)
        : m_spFloatData(data) { m_uiLastIdx = 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D9170 XB1.2.1 ? PC1.2 0x00975740 PC1.1 0x00779400 PC1.0 0x00779670 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC7A0 XB1.2.1 0x826954A8 PC1.2 0x00986FB0 PC1.1 0x007DDD60 PC1.0 0x007DDD30 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC980 XB1.2.1 0x82695628 PC1.2 0x00987190 PC1.1 0x007DDEF0 PC1.0 0x007DDEC0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC9E0 XB1.2.1 0x82695678 PC1.2 0x009871F0 PC1.1 0x007DDF50 PC1.0 0x007DDF20 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECA10 XB1.2.1 0x826956E0 PC1.2 0x00987220 PC1.1 0x007DDF80 PC1.0 0x007DDF50 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECA30 XB1.2.1 0x82695730 PC1.2 0x00987240 PC1.1 0x007DDFA0 PC1.0 0x007DDF70 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006ECA60 XB1.2.1 0x826957F8 PC1.2 0x00987270 PC1.1 0x007DDFD0 PC1.0 0x007DDFA0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC950 XB1.2.1 0x826955D0 PC1.2 0x00987160 PC1.1 0x007DDED0 PC1.0 0x007DDEA0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC810 XB1.2.1 0x826954E0 PC1.2 0x00987020 PC1.1 0x007DDD80 PC1.0 0x007DDD50 XB1.0 ?.
    virtual ~NiFloatController();

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC8C0 XB1.2.1 ? PC1.2 0x009870D0 PC1.1 0x007DDE20 PC1.0 0x007DDDF0 XB1.0 ?.
    NiFloatKey* GetAnim(UInt32& count, NiAnimationKey::KeyType& type,
        UInt8& size) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC7C0 XB1.2.1 ? PC1.2 0x00986FD0 PC1.1 - PC1.0 - XB1.0 ?.
    void SetFloatData(NiFloatData* pData);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC910 XB1.2.1 0x826957A8 PC1.2 0x00987120 PC1.1 0x007DDE70 PC1.0 0x007DDE40 XB1.0 ?.
    void CopyMembers(NiFloatController* dest, NiCloningProcess& cloning);

    UInt32 m_uiLastIdx;                  // 3C. Name src: Gamebryo 1.2.2.6
    NiPointer<NiFloatData> m_spFloatData; // 40. Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplaceAnim (unsigned int uiNumKeys, NiFloatKey* pkKeys,
            NiFloatKey::KeyType eType);
};

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC7C0 XB1.2.1 ? PC1.2 0x00986FD0 PC1.1 - PC1.0 - XB1.0 ?.
inline void NiFloatController::SetFloatData(NiFloatData* pData)
{
    m_spFloatData = pData;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFloatController::ReplaceAnim(unsigned int uiNumKeys,
    NiFloatKey* pkKeys, NiFloatKey::KeyType eType)
{

    if ( !m_spFloatData )
        m_spFloatData = new NiFloatData;
    m_spFloatData->ReplaceAnim(pkKeys,uiNumKeys,eType);

    unsigned char ucSize = NiFloatKey::GetKeySize(
        eType);

    m_uiLastIdx = 0;
    m_fLoKeyTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();
    m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetTime();
}

#endif
