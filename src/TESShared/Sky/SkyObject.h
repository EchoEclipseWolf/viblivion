// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/SkyObject.h).
#ifndef TESSHARED_SKYOBJECT_H
#define TESSHARED_SKYOBJECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Types.h"

class Sky;

// Type location src: OR PDB.
// CLASS SkyObject. Name src: EXE
class SkyObject
{
public:
    // FUNCTION PC1.2.1 0x00543C10 XB1.2.1 0x82298B58 PC1.2 0x00543C80 PC1.1 0x005381D0 PC1.0 0x00538860 XB1.0 ?.
    SkyObject();
    // FUNCTION PC1.2.1 0x00543C90 XB1.2.1 0x82298C18 PC1.2 0x00543D00 PC1.1 0x00538240 PC1.0 0x005388D0 XB1.0 ?.
    virtual ~SkyObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    virtual NiNode* GetRoot() const { return spRoot; }
    // Creates the root node and attaches it to the parent.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00543D30 XB1.2.1 0x82298C78 PC1.2 0x00543DA0 PC1.1 0x005382D0 PC1.0 0x00538960 XB1.0 ?.
    virtual void Initialize(NiNode* apSkyRoot);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void Update(Sky* apSky, float afSecondsPassed);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDisplayObject(bool abDisplay) { spRoot->SetDisplayObject(abDisplay); }

protected:
    NiPointer<NiNode> spRoot;   // 04. Name src: OR PDB
};

#endif
