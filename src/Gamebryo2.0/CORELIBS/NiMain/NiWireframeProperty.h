// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h).
#ifndef GAMEBRYO_NIWIREFRAMEPROPERTY_H
#define GAMEBRYO_NIWIREFRAMEPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Type location src: OR PDB.
// CLASS NiWireframeProperty. Name src: EXE
class NiWireframeProperty : public NiProperty
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007069C0 XB1.2.1 0x825F4920 PC1.2 0x008D2030 PC1.1 0x006FC480 PC1.0 0x006FC670 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706A40 XB1.2.1 0x825F4990 PC1.2 0x008D20B0 PC1.1 0x006FC4F0 PC1.0 0x006FC6E0 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706AF0 XB1.2.1 ? PC1.2 0x008D2160 PC1.1 0x006FC5A0 PC1.0 0x006FC790 XB1.0 ?.
    static void _SDMShutdown();
protected:
    // GLOBAL PC1.2.1 0x00B3F984 XB1.2.1 ? PC1.2 0x00BA4884 PC1.1 0x00B61F30 PC1.0 0x00B482AC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiWireframeProperty> ms_spDefault;
public:
    enum
    {
        WIREFRAME_MASK = 0x0001,
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004059F0 XB1.2.1 0x8211B680 PC1.2 0x004059A0 PC1.1 0x00405310 PC1.0 0x00405360 XB1.0 ?.
    NiDeclareRTTI;

    // FUNCTION PC1.2.1 0x004059D0 XB1.2.1 ? PC1.2 0x00405980 PC1.1 0x004052F0 PC1.0 0x00405340 XB1.0 ?.
    NiWireframeProperty();

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706930 XB1.2.1 0x825F48B0 PC1.2 0x008D1FA0 PC1.1 0x006FC3F0 PC1.0 0x006FC5E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);         // 06
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007414A0 XB1.2.1 ? PC1.2 F0x008FE8A0 PC1.1 F0x007DD990 PC1.0 F0x007DD920 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741500 XB1.2.1 ? PC1.2 F0x0090D690 PC1.1 0x006FC5E0 PC1.0 F0x007DD980 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00706900 XB1.2.1 ? PC1.2 F0x0090D540 PC1.1 F0x007E4380 PC1.0 F0x007E6A10 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00706B30 XB1.2.1 0x825F4A68 PC1.2 0x008D21A0 PC1.1 0x006FC620 PC1.0 0x006FC7D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00419750 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
    virtual int Type() const;                            // 13

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWireframe(bool bWireframe);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetWireframe() const;

    NiDeclareFlags(unsigned short);   // 18

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiWireframeProperty* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiWireframeProperty& kProp) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiWireframeProperty* GetDefault();
public:
    enum
    {
        MAX_POS = 1,
    };
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.inl"

#endif
