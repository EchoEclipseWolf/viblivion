// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h).
#ifndef GAMEBRYO_NIDYNAMICEFFECT_H
#define GAMEBRYO_NIDYNAMICEFFECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"

class NiNode;

typedef NiTPointerList<NiNode*> NiNodeList;

// Type location src: OR PDB.
// CLASS NiDynamicEffect. Name src: EXE
class NiDynamicEffect : public NiAVObject
{
    friend class TESObjectLIGH;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiNodeList& GetAffectedNodeList() { return m_kAffectedNodeList; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetPushCount() const { return m_uiPushCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiNodeList& GetUnaffectedNodeList() { return m_kUnaffectedNodeList; }
    // Type location src: OR PDB.
    enum EffectType { AMBIENT_LIGHT, DIRECTIONAL_LIGHT, POINT_LIGHT,
        SPOT_LIGHT, TEXTURE_EFFECT,
        // Gamebryo 1.2.2.6 spellings.
        DIR_LIGHT = DIRECTIONAL_LIGHT, MAX_LIGHT_TYPE = SPOT_LIGHT,
        MAX_TYPES = 5,
    };
    // FUNCTION PC1.2.1 0x007090C0 XB1.2.1 0x825F3850 PC1.2 0x008D47E0 PC1.1 0x006FEC10 PC1.0 0x006FEDC0 XB1.0 ?.
    NiDynamicEffect();
protected:
    // GLOBAL PC1.2.1 0x00B259FC XB1.2.1 ? PC1.2 0x00B2C634 PC1.1 0x00AE4E20 PC1.0 0x00ACF810 XB1.0 ?. Name src: OR PDB
    static int ms_iNextIndex;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00708E30 XB1.2.1 0x825F3780 PC1.2 0x008D4550 PC1.1 0x006FE940 PC1.0 0x006FEB40 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00708EB0 XB1.2.1 0x825F3948 PC1.2 0x008D45D0 PC1.1 0x006FE9C0 PC1.0 0x006FEBC0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00708F90 XB1.2.1 0x825F3790 PC1.2 0x008D46B0 PC1.1 0x006FEAA0 PC1.0 0x006FECA0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00708B40 XB1.2.1 ? PC1.2 F0x008D41E0 PC1.1 F0x007078B0 PC1.0 F0x006FE850 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709020 XB1.2.1 0x825F3A50 PC1.2 0x008D4740 PC1.1 0x006FEB20 PC1.0 0x006FED20 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00708C30 XB1.2.1 0x825F3538 PC1.2 0x008D4270 PC1.1 0x006FE750 PC1.0 0x006FE950 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00709160 XB1.2.1 0x825F3B28 PC1.2 0x008D48D0 PC1.1 0x006FED00 PC1.0 0x006FEEB0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    virtual EffectType GetEffectType() const = 0;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00708DA0 XB1.2.1 0x825F3710 PC1.2 0x008D44C0 PC1.1 0x006FE8A0 PC1.0 0x006FEAA0 XB1.0 ?.
    virtual ~NiDynamicEffect();

protected:
    bool m_bOn;                         // AC. Name src: Gamebryo 1.2.2.6
    SInt32 m_iIndex;                    // B0. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiPushCount;               // B4. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRevID;                   // B8. Name src: Gamebryo 1.2.2.6
    NiNodeList m_kAffectedNodeList;      // BC. Name src: Gamebryo 1.2.2.6
    NiNodeList m_kUnaffectedNodeList;    // CC. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSwitch() const { return m_bOn; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetIndex() const { return m_iIndex; }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00708CE0 XB1.2.1 0x825F3650 PC1.2 0x008D4320 PC1.1 0x006FE800 PC1.0 0x006FEA00 XB1.0 ?.
    bool IsUnaffectedNode(NiNode* node);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00708E40 XB1.2.1 ? PC1.2 0x008D4560 PC1.1 0x00702090 PC1.0 0x007022F0 XB1.0 ?.
    void AttachAffectedNode(NiNode* pkAffectedNode);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0070B930 XB1.2.1 ? PC1.2 F0x008D4880 PC1.1 0x006FECB0 PC1.0 0x006FEE60 XB1.0 ?.
    void DetachAffectedNode(NiNode* pkAffectedNode);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00708B80 XB1.2.1 ? PC1.2 F0x008D6350 PC1.1 0x007011B0 PC1.0 0x00701410 XB1.0 ?.
    void DetachAllAffectedNodes();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00708BE0 XB1.2.1 0x825F34B0 PC1.2 0x008D4220 PC1.1 0x006FE700 PC1.0 0x006FE900 XB1.0 ?.
    void DetachAllUnaffectedNodes();

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00708B00 XB1.2.1 0x825F33B8 PC1.2 0x008D41A0 PC1.1 0x006FE620 PC1.0 0x006FE810 XB1.0 ?.
    void CopyMembers(NiDynamicEffect* pkDest,
        NiCloningProcess& kCloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSwitch(bool bOn);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncRevisionID();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetRevisionID() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRevisionID(unsigned int uiRevID);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncPushCount();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DecPushCount();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AttachUnaffectedNode(NiNode* pkUnaffectedNode);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DetachUnaffectedNode(NiNode* pkUnaffectedNode);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDynamicEffect::SetSwitch(bool bOn)
{
    m_bOn = bOn;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDynamicEffect::IncRevisionID()
{
    m_uiRevID++;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiDynamicEffect::GetRevisionID() const
{
    return m_uiRevID;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDynamicEffect:: SetRevisionID(unsigned int uiRevID)
{
    m_uiRevID = uiRevID;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDynamicEffect::IncPushCount()
{
    m_uiPushCount++;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDynamicEffect::DecPushCount()
{
    m_uiPushCount--;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDynamicEffect::AttachUnaffectedNode(NiNode* pkUnaffectedNode)
{
    // ensure that we don't recurse forever
    if(m_kUnaffectedNodeList.FindPos(pkUnaffectedNode))
        return;

    m_kUnaffectedNodeList.AddHead(pkUnaffectedNode);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDynamicEffect::DetachUnaffectedNode(NiNode* pkUnaffectedNode)
{
    // ensure that we don't recurse forever
    if(!m_kUnaffectedNodeList.FindPos(pkUnaffectedNode))
        return;

    m_kUnaffectedNodeList.Remove(pkUnaffectedNode);
}

#endif
