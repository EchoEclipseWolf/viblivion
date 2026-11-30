// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkEntity.h).
#ifndef BSHAVOK_BHKENTITY_H
#define BSHAVOK_BHKENTITY_H

#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkdynamics/entity/hkEntity.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkEntity. Name src: EXE
class bhkEntity : public bhkWorldObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00532C50 XB1.2.1 0x82287BF8 PC1.2 0x005328B0 PC1.1 0x005275D0 PC1.0 0x00527AE0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0010 XB1.2.1 0x827BD7E8 PC1.2 0x00708460 PC1.1 0x007578B0 PC1.0 0x007578D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0080 XB1.2.1 0x827BD900 PC1.2 0x007084D0 PC1.1 0x00757910 PC1.0 0x00757930 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0060 XB1.2.1 0x827BD8B0 PC1.2 0x007084B0 PC1.1 0x007578F0 PC1.0 0x00757910 XB1.0 ?.
    virtual void UpdateCFilter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0020 XB1.2.1 0x827BD840 PC1.2 0x00708470 PC1.1 0x007578C0 PC1.0 0x007578E0 XB1.0 ?.
    virtual bool Remove();
    // FUNCTION PC1.2.1 0x008AFFA0 XB1.2.1 0x827BD798 PC1.2 0x007083F0 PC1.1 0x00757850 PC1.0 0x00757870 XB1.0 ?.
    virtual ~bhkEntity();

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkEntity() { ++iCount; }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkEntity* Gethk() const { return static_cast<hkEntity*>(phkObject); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkEntity* operator*() { return this ? Gethk() : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSimulationIsland* GetSimulationIsland() { hkEntity* pEntity = this ? (hkEntity*)phkObject : 0; return pEntity ? pEntity->getSimulationIsland() : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Deactivate() { if (Gethk()) Gethk()->deactivate(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bhkEntity* Getbhk(const hkWorldObject* apObject) { return (bhkEntity*)const_cast<hkWorldObject*>(apObject)->getUserData(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsActive() { return this && Gethk() ? Gethk()->isActive() : hkBool(false); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00607880 XB1.2.1 ? PC1.2 0x006076D0 PC1.1 0x005F7690 PC1.0 0x005F7780 XB1.0 ?.
    bool IsFixed();

    // GLOBAL PC1.2.1 0x00BA7F8C XB1.2.1 ? PC1.2 0x00B9C98C PC1.1 0x00A22C7C PC1.0 0x00A11EF4 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif
