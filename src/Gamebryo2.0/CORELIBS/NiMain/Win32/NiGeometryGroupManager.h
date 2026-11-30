// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiGeometryGroupManager.h).
#ifndef GAMEBRYO_NIGEOMETRYGROUPMANAGER_H
#define GAMEBRYO_NIGEOMETRYGROUPMANAGER_H

#include "Types.h"

class NiGeometryData;
class NiGeometryGroup;
class NiScreenTexture;
class NiSkinInstance;

// Gamebryo 1.2 is the target-compatible interface family.
// DX9 renderer supplies the useful overrides.
// Type location src: FNV PDB.
// CLASS NiGeometryGroupManager. Name src: EXE
class NiGeometryGroupManager
{
public:
    // Type location src: OR PDB.
    enum RepackingBehavior
    {
        STATIC,
        UNSHARED,
        DYNAMIC
    };

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725D80 XB1.2.1 ? PC1.2 0x008F16C0 PC1.1 0x00744C70 PC1.0 0x00744D60 XB1.0 ?.
    virtual ~NiGeometryGroupManager() throw();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiGeometryGroup* CreateGroup(RepackingBehavior eBehavior);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool DestroyGroup(NiGeometryGroup* pkGroup);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool IsGroupEmpty(NiGeometryGroup* pkGroup) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool AddObjectToGroup(NiGeometryGroup* pkGroup,
        NiGeometryData* pkData, NiSkinInstance* pkSkinInstance = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool AddObjectToGroup(NiGeometryGroup* pkGroup,
        NiScreenTexture* pkScreenTexture);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool RemoveObjectFromGroup(NiGeometryData* pkData,
        NiSkinInstance* pkSkinInstance);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool RemoveObjectFromGroup(NiScreenTexture* pkScreenTexture);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiGeometryGroupManager* GetManager() { return ms_pkManager; }

protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725D70 XB1.2.1 ? PC1.2 0x008F16B0 PC1.1 0x00744C60 PC1.0 0x00744D50 XB1.0 ?.
    NiGeometryGroupManager();

    // GLOBAL PC1.2.1 0x00B3FD8C XB1.2.1 ? PC1.2 0x00BA4C8C PC1.1 0x00B630E4 PC1.0 0x00B49464 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiGeometryGroupManager* ms_pkManager;
};

#endif
