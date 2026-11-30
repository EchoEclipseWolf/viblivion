// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRendererSpecificProperty.h).
#ifndef GAMEBRYO_NIRENDERERSPECIFICPROPERTY_H
#define GAMEBRYO_NIRENDERERSPECIFICPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Type location src: OR PDB.
// CLASS NiRendererSpecificProperty. Name src: EXE
class NiRendererSpecificProperty : public NiProperty
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRendererSpecificProperty() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073FD60 XB1.2.1 ? PC1.2 0x00908D90 PC1.1 0x007DD4E0 PC1.0 0x007DD470 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073FED0 XB1.2.1 0x82632958 PC1.2 0x00908F00 PC1.1 0x007DD640 PC1.0 0x007DD5D0 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073FF80 XB1.2.1 ? PC1.2 0x00908FB0 PC1.1 0x007DD6E0 PC1.0 0x007DD670 XB1.0 ?.
    static void _SDMShutdown();
protected:
    // GLOBAL PC1.2.1 0x00B401D8 XB1.2.1 ? PC1.2 0x00BA50B8 PC1.1 0x00B66E7C PC1.0 0x00B4D1F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiRendererSpecificProperty> ms_spDefault;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007DD4D0 PC1.0 0x007DD460 XB1.0 ?.
    virtual ~NiRendererSpecificProperty() {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073FD40 XB1.2.1 ? PC1.2 0x00908D80 PC1.1 0x007DD4C0 PC1.0 0x007DD450 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073FE50 XB1.2.1 0x82632830 PC1.2 0x00908E80 PC1.1 0x007DD5C0 PC1.0 0x007DD550 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073FDC0 XB1.2.1 ? PC1.2 0x00908DF0 PC1.1 0x007DD540 PC1.0 0x007DD4D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073FDD0 XB1.2.1 0x826327B8 PC1.2 0x00908E00 PC1.1 0x007DD550 PC1.0 0x007DD4E0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073FDF0 XB1.2.1 0x826327E8 PC1.2 0x00908E20 PC1.1 0x007DD570 PC1.0 0x007DD500 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073FE00 XB1.2.1 0x826327F0 PC1.2 0x00908E30 PC1.1 0x007DD580 PC1.0 0x007DD510 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073FFC0 XB1.2.1 0x826329C8 PC1.2 0x00908FF0 PC1.1 0x007DD720 PC1.0 0x007DD6B0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0073FD50 XB1.2.1 ? PC1.2 F0x004A5520 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
    virtual int Type() const { return REND_SPEC; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiRendererSpecificProperty& kProp) const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiRendererSpecificProperty *GetDefault ();
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiRendererSpecificProperty* pkDest, NiCloningProcess& kCloning);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRendererSpecificProperty *NiRendererSpecificProperty::GetDefault ()
{
    return ms_spDefault;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiRendererSpecificProperty::IsEqualFast (
    const NiRendererSpecificProperty& kProp) const
{
    // For now, return that any two distinct properties are different.
    return this == &kProp;
}

#endif
