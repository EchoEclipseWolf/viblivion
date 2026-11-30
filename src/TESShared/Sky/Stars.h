// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Stars.h).
#ifndef TESSHARED_STARS_H
#define TESSHARED_STARS_H

#include "TESShared/Sky/SkyObject.h"
#include "Types.h"

class NiNode;
// Type location src: OR PDB.
// CLASS Stars. Name src: EXE
class Stars : public SkyObject
{
public:
    // Loads the night-sky NIF named by the climate.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00544780 XB1.2.1 0x82299200 PC1.2 0x00544840 PC1.1 0x00538D70 PC1.0 0x005393F0 XB1.0 ?.
    void LoadGeometry(const char* apFilename);
    // FUNCTION PC1.2.1 0x005442A0 XB1.2.1 ? PC1.2 0x00544310 PC1.1 0x005388B0 PC1.0 0x00538F30 XB1.0 ?.
    Stars();
    // FUNCTION PC1.2.1 0x00544330 XB1.2.1 0x82299158 PC1.2 0x005443A0 PC1.1 0x00538930 PC1.0 0x00538FB0 XB1.0 ?.
    virtual ~Stars();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005443E0 XB1.2.1 0x822991C0 PC1.2 0x00544450 PC1.1 0x005389D0 PC1.0 0x00539050 XB1.0 ?.
    virtual void Initialize(NiNode* apSkyRoot);
    // Fades the stars with the time of day and rotates them.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00544420 XB1.2.1 0x822995A0 PC1.2 0x005444E0 PC1.1 0x005389F0 PC1.0 0x00539070 XB1.0 ?.
    virtual void Update(Sky* apSky, float afSecondsPassed);
    // Detaches the star node from the root.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00540F50 XB1.2.1 ? PC1.2 0x00540FC0 PC1.1 0x00534DE0 PC1.0 0x00535470 XB1.0 ?.
    void UnloadGeometry();

protected:
    NiPointer<NiNode> spStars;  // 08. Name src: OR PDB
    float fAlpha;  // 0C. Name src: OR PDB
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetVisibility() { return fAlpha; }
};

#endif
