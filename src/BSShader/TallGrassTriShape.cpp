// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/tallgrasstrishape.cpp).
#include "BSShader/TallGrassTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Types.h"

// INIT PC1.2.1 0x00A11FC0 XB1.2.1 ? PC1.2 0x00A05590 PC1.1 0x009EEBE0 PC1.0 0x009DD610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47878 XB1.2.1 ? PC1.2 0x00BA33F8 PC1.1 0x00B6D824 PC1.0 0x00B53D28 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(TallGrassTriShape, NiTriShape);

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008646B0 XB1.2.1 ? PC1.2 F0x004A16F0 PC1.1 0x00905BB0 PC1.0 0x009349E0 XB1.0 ?.
NiObject* TallGrassTriShape::CreateClone(NiCloningProcess& arCloneData)
{
    return NiTriShape::CreateClone(arCloneData);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00864610 XB1.2.1 ? PC1.2 F0x008738A0 PC1.1 F0x00905950 PC1.0 F0x00934930 XB1.0 ?.
void TallGrassTriShape::UpdateWorldBound()
{
    m_kWorldBound.Update(kInstanceBound, m_kWorld);
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008646C0 XB1.2.1 0x827905F8 PC1.2 0x00873B20 PC1.1 0x00905BE0 PC1.0 0x00934A10 XB1.0 ?.
void TallGrassTriShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiTriShape::GetViewerStrings(apStrings);
    apStrings->Add(kInstanceBound.GetViewerString("pLocalBound"));
    apStrings->Add(NiGetViewerString("instance count", usInstanceCount));
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00864630 XB1.2.1 ? PC1.2 F0x004A17A0 PC1.1 F0x00499C10 PC1.0 F0x00499C90 XB1.0 ?.
void TallGrassTriShape::RenderImmediate(NiRenderer* apRenderer)
{
    m_kWorldBound = kInstanceBound;
    if (usInstanceCount > 0)
        NiTriShape::RenderImmediate(apRenderer);
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008645D0 XB1.2.1 0x827905B8 PC1.2 0x008739F0 PC1.1 0x00905AA0 PC1.0 0x009348C0 XB1.0 ?.
TallGrassTriShape::TallGrassTriShape(NiTriShapeData* pkModelData) : NiTriShape(pkModelData)
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00864460 XB1.2.1 ? PC1.2 F0x00873A20 PC1.1 F0x00905AD0 PC1.0 F0x009348F0 XB1.0 ?.
void TallGrassTriShape::SetInstanceBound(NiBound akBound)
{
    kInstanceBound = akBound;
    m_kWorldBound = akBound;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 F0x008644A0 XB1.2.1 ? PC1.2 F0x008738C0 PC1.1 F0x00905B20 PC1.0 F0x00934950 XB1.0 ?.
void TallGrassTriShape::SetInstanceCount(UInt16 aiCount)
{
    usInstanceCount = aiCount;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00864600 XB1.2.1 ? PC1.2 F0x00873A60 PC1.1 F0x00905B10 PC1.0 F0x00934780 XB1.0 ?.
UInt32* TallGrassTriShape::GetInstanceBound() { return (UInt32*)&kInstanceBound; }

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00864670 XB1.2.1 ? PC1.2 F0x008E3020 PC1.1 F0x0072BE30 PC1.0 F0x0072C140 XB1.0 ?.
void TallGrassTriShape::OnlyRenderImmediate(NiRenderer* apRenderer)
{
    m_kWorldBound = kInstanceBound;
    if (usInstanceCount > 0)
        NiTriShape::OnlyRenderImmediate(apRenderer);
}

// FUNCTION PC1.2.1 F0x007226E0 XB1.2.1 ? PC1.2 F0x008EE000 PC1.1 F0x007DF530 PC1.0 F0x00499C40 XB1.0 ?.
TallGrassTriShape::~TallGrassTriShape()
{
}
