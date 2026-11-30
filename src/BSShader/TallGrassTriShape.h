// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/tallgrasstrishape.h).
#ifndef GAMEBRYO_TALLGRASSTRISHAPE_H
#define GAMEBRYO_TALLGRASSTRISHAPE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS TallGrassTriShape. Name src: EXE
class TallGrassTriShape : public NiTriShape
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008645D0 XB1.2.1 0x827905B8 PC1.2 0x008739F0 PC1.1 0x00905AA0 PC1.0 0x009348C0 XB1.0 ?.
    TallGrassTriShape(NiTriShapeData* apData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008645F0 XB1.2.1 ? PC1.2 0x00873A10 PC1.1 0x00905AC0 PC1.0 0x009348E0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008646B0 XB1.2.1 ? PC1.2 F0x004A16F0 PC1.1 0x00905BB0 PC1.0 0x009349E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864630 XB1.2.1 ? PC1.2 F0x004A17A0 PC1.1 F0x00499C10 PC1.0 F0x00499C90 XB1.0 ?.
    virtual void RenderImmediate(NiRenderer* apRenderer);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864670 XB1.2.1 ? PC1.2 F0x008E3020 PC1.1 F0x0072BE30 PC1.0 F0x0072C140 XB1.0 ?.
    virtual void OnlyRenderImmediate(NiRenderer* apRenderer);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00864610 XB1.2.1 ? PC1.2 F0x008738A0 PC1.1 F0x00905950 PC1.0 F0x00934930 XB1.0 ?.
    virtual void UpdateWorldBound();
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008646C0 XB1.2.1 0x827905F8 PC1.2 0x00873B20 PC1.1 0x00905BE0 PC1.0 0x00934A10 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00864460 XB1.2.1 ? PC1.2 F0x00873A20 PC1.1 F0x00905AD0 PC1.0 F0x009348F0 XB1.0 ?.
    virtual void SetInstanceBound(NiBound akBound);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x008644A0 XB1.2.1 ? PC1.2 F0x008738C0 PC1.1 F0x00905B20 PC1.0 F0x00934950 XB1.0 ?.
    virtual void SetInstanceCount(UInt16 aiCount);
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00864600 XB1.2.1 ? PC1.2 F0x00873A60 PC1.1 F0x00905B10 PC1.0 F0x00934780 XB1.0 ?.
    virtual UInt32* GetInstanceBound();
    // FUNCTION PC1.2.1 F0x007226E0 XB1.2.1 ? PC1.2 F0x008EE000 PC1.1 F0x007DF530 PC1.0 F0x00499C40 XB1.0 ?.
    virtual ~TallGrassTriShape();

    UInt16 usInstanceCount;               // C0. Name src: inferred
    UInt16 usPadC2;                       // C2. Name src: inferred
    NiBound kInstanceBound;               // C4. Name src: inferred
};

#endif
