// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSXFlags.h).
#ifndef GAMEBRYO_BSXFLAGS_H
#define GAMEBRYO_BSXFLAGS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"

class NiObjectNET;

// Type location src: OR PDB.
// CLASS BSXFlags. Name src: EXE
class BSXFlags : public NiIntegerExtraData
{
public:
    static const char pTag[];
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(BSXFlags* pDest, NiCloningProcess& arCloneData);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00700640 XB1.2.1 ? PC1.2 0x007B3420 PC1.1 F0x006F0F80 PC1.0 F0x006F1110 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum FLAGS
    {
        ANIMATED = 1,
        HAVOK = 2,
        RAGDOLL = 4,
        COMPLEX = 8,
        FLAME = 16,
        EDITORMARKER = 32,
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FA900 XB1.2.1 0x825A6650 PC1.2 0x007B35A0 PC1.1 0x007187D0 PC1.0 0x00718A40 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 0x006FA780 XB1.2.1 ? PC1.2 0x007B3410 PC1.1 F0x00718680 PC1.0 F0x007188E0 XB1.0 ?.
    BSXFlags();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x00718950 XB1.0 ?.
    void Init();
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA890 XB1.2.1 0x825A65F0 PC1.2 0x007B3530 PC1.1 0x00718770 PC1.0 0x007189E0 XB1.0 ?.
    BSXFlags(SInt32 aiValue);
    // Type location src: OR PDB.
    enum Flag
    {
        FLAG_ANIMATED = 1 << 0,
        FLAG_HAVOK = 1 << 1,
        FLAG_RAGDOLL = 1 << 2,
        FLAG_COMPLEX = 1 << 3,
        FLAG_FLAME = 1 << 4
    };

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetFlags(NiObjectNET* apObject, UInt32 aiFlags)
    {
        BSXFlags* pFlags = Find(apObject);
        return pFlags ? pFlags->GetFlags(aiFlags) : 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags(UInt32 aiFlags) { return m_iValue & aiFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(UInt32 auiFlags, bool abSet)
    {
        if (abSet)
            m_iValue |= auiFlags;
        else
            m_iValue &= ~auiFlags;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearFlags(UInt32 auiFlags) { m_iValue &= ~auiFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QFlags(UInt32 auiFlags) { return (m_iValue & auiFlags) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QAnimated();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QHavok() { return (((UInt32)m_iValue >> 1) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QRagDoll() { return (((UInt32)m_iValue >> 2) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QComplex() { return (((UInt32)m_iValue >> 3) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QFlame() { return (((UInt32)m_iValue >> 4) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QEditorMarker() { return (((UInt32)m_iValue >> 5) & 1) ? true : false; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FA880 XB1.2.1 0x825A65E0 PC1.2 0x007B34F0 PC1.1 0x00718760 PC1.0 0x007189D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA790 XB1.2.1 0x825A6528 PC1.2 0x007B3430 PC1.1 0x00718690 PC1.0 0x007188F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA7A0 XB1.2.1 0x825A6530 PC1.2 0x007B3440 PC1.1 0x007186A0 PC1.0 0x00718900 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA7B0 XB1.2.1 0x825A6538 PC1.2 0x007B3450 PC1.1 0x007186B0 PC1.0 0x00718910 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA7D0 XB1.2.1 0x825A6568 PC1.2 0x007B3470 PC1.1 0x007186D0 PC1.0 0x00718930 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA7E0 XB1.2.1 0x825A6570 PC1.2 0x007B3480 PC1.1 0x007186E0 PC1.0 0x00718940 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA9A0 XB1.2.1 0x825A67C0 PC1.2 0x007B3640 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 F0x006FA7F0 XB1.2.1 ? PC1.2 F0x007B3500 PC1.1 F0x007186F0 PC1.0 F0x00718960 XB1.0 ?.
    virtual ~BSXFlags();

    // Finds the BSX extra data of an object.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA970 XB1.2.1 0x821CF438 PC1.2 0x007B3610 PC1.1 0x00718840 PC1.0 0x00718AB0 XB1.0 ?.
    static BSXFlags* Find(NiObjectNET* apObject);
};

#endif
