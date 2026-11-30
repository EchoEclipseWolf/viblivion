// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/tallgrasstristrips.h).
#ifndef BSSHADER_TALLGRASSTRISTRIPS_H
#define BSSHADER_TALLGRASSTRISTRIPS_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"

// Type location src: FNV PDB.
// CLASS TallGrassTriStrips. Name src: EXE
class TallGrassTriStrips : public NiTriStrips
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864430 XB1.2.1 0x82790428 PC1.2 0x00873870 PC1.1 0x00905920 PC1.0 0x00934750 XB1.0 ?.
    TallGrassTriStrips(NiTriStripsData* pkModelData = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00864450 XB1.2.1 ? PC1.2 0x00873890 PC1.1 0x00905940 PC1.0 0x00934770 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864530 XB1.2.1 ? PC1.2 0x00873950 PC1.1 0x009059F0 PC1.0 0x00934810 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Sets the local and world bounds.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864460 XB1.2.1 ? PC1.2 0x00873A20 PC1.1 0x00905AD0 PC1.0 0x009348F0 XB1.0 ?.
    virtual void SetLocalBound(NiBound akBound);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008644A0 XB1.2.1 ? PC1.2 0x008738C0 PC1.1 0x00905B20 PC1.0 0x00934950 XB1.0 ?.
    virtual void SetInstanceCount(UInt16 ausCount);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00864600 XB1.2.1 ? PC1.2 0x00873A60 PC1.1 0x00905B10 PC1.0 0x00934780 XB1.0 ?.
    virtual UInt32* GetWorldBound();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00864610 XB1.2.1 ? PC1.2 0x008738A0 PC1.1 0x00905950 PC1.0 0x00934930 XB1.0 ?.
    virtual void UpdateWorldBound();
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864540 XB1.2.1 0x82790468 PC1.2 0x00873960 PC1.1 0x00905A00 PC1.0 0x00934820 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008644B0 XB1.2.1 ? PC1.2 0x008738D0 PC1.1 0x00905970 PC1.0 0x00934790 XB1.0 ?.
    virtual void RenderImmediate(NiRenderer* apRenderer);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008644F0 XB1.2.1 ? PC1.2 0x00873910 PC1.1 0x009059B0 PC1.0 0x009347D0 XB1.0 ?.
    virtual void OnlyRenderImmediate(NiRenderer* apRenderer);
    // FUNCTION PC1.2.1 F0x007226E0 XB1.2.1 ? PC1.2 F0x008EE000 PC1.1 F0x007DF530 PC1.0 F0x00499C40 XB1.0 ?.
    virtual ~TallGrassTriStrips();

    UInt16 usInstanceCount;           // C0. Name src: inferred
    UInt16 usPadC2;                   // C2. Name src: inferred
    NiBound kInstanceBound;           // C4. Name src: inferred
};

#endif
