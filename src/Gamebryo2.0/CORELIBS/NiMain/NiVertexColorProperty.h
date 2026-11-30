// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h).
#ifndef GAMEBRYO_NIVERTEXCOLORPROPERTY_H
#define GAMEBRYO_NIVERTEXCOLORPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Vertex color source and lighting mode.
// Type location src: OR PDB.
// CLASS NiVertexColorProperty. Name src: EXE
class NiVertexColorProperty : public NiProperty
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706530 XB1.2.1 0x825F3F70 PC1.2 0x008D1BD0 PC1.1 0x006FC030 PC1.0 0x006FC220 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007065A0 XB1.2.1 0x825F3FE0 PC1.2 0x008D1C40 PC1.1 0x006FC090 PC1.0 0x006FC280 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706650 XB1.2.1 ? PC1.2 0x008D1CF0 PC1.1 0x006FC140 PC1.0 0x006FC330 XB1.0 ?.
    static void _SDMShutdown();
protected:
    // GLOBAL PC1.2.1 0x00B3F980 XB1.2.1 ? PC1.2 0x00BA4880 PC1.1 0x00B61F2C PC1.0 0x00B482A8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiVertexColorProperty> ms_spDefault;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiVertexColorProperty& kProp) const;
    // Type location src: OR PDB.
    enum SourceVertexMode
    {
        SOURCE_IGNORE,
        SOURCE_EMISSIVE,
        SOURCE_AMB_DIFF,
        SOURCE_NUM_MODES
    };
    // Type location src: OR PDB.
    enum LightingMode
    {
        LIGHTING_E, // Emissive only
        LIGHTING_E_A_D, // Emissive, ambient and diffuse
        LIGHTING_NUM_MODES
    };
    enum
    {
        COLORMODE_MASK          = 0x0007,
        COLORMODE_POS           = 0,
        LIGHTINGMODE_MASK       = 0x0008,
        LIGHTINGMODE_POS        = 3,
        SOURCEVERTEXMODE_MASK   = 0x0030,
        SOURCEVERTEXMODE_POS    = 4
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004059B0 XB1.2.1 0x8211B800 PC1.2 0x00405970 PC1.1 0x004052E0 PC1.0 0x00405330 XB1.0 ?.
    NiDeclareRTTI;

    // FUNCTION PC1.2.1 0x00405990 XB1.2.1 ? PC1.2 0x00405950 PC1.1 0x004052C0 PC1.0 0x00405310 XB1.0 ?.
    NiVertexColorProperty();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007064A0 XB1.2.1 0x825F3F00 PC1.2 0x008D1B40 PC1.1 0x006FBFA0 PC1.0 0x006FC190 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00706690 XB1.2.1 0x825F4058 PC1.2 0x008D1D30 PC1.1 0x006FC180 PC1.0 0x006FC370 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00706770 XB1.2.1 0x825F4158 PC1.2 0x008D1E10 PC1.1 0x006FC260 PC1.0 0x006FC450 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706370 XB1.2.1 0x825F3D68 PC1.2 0x008D1A10 PC1.1 0x006FBE80 PC1.0 0x006FC070 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00706820 XB1.2.1 0x825F4230 PC1.2 0x008D1EC0 PC1.1 0x006FC310 PC1.0 0x006FC500 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x004059C0 XB1.2.1 ? PC1.2 F0x004129A0 PC1.1 F0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
    virtual int Type() const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004045C0 PC1.0 0x00404530 XB1.0 ?.
    void SetSourceMode(SourceVertexMode eSource);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SourceVertexMode GetSourceMode() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004045F0 PC1.0 0x00404560 XB1.0 ?.
    void SetLightingMode(LightingMode eLighting);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LightingMode GetLightingMode() const;

    NiDeclareFlags(unsigned short); // 18

static char* GetViewerString(const char* pcPrefix, SourceVertexMode eMode);
    static char* GetViewerString(const char* pcPrefix, LightingMode eMode);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiVertexColorProperty* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiVertexColorProperty* GetDefault();
public:
    enum
    {
        MAX_POS = 3,
    };
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.inl"

#endif
