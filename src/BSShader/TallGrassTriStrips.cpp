// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/tallgrasstristrips.cpp).
#include "BSShader/TallGrassTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A11FA0 XB1.2.1 ? PC1.2 0x00A05570 PC1.1 0x009EEBC0 PC1.0 0x009DD5F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4786C XB1.2.1 ? PC1.2 0x00BA33EC PC1.1 0x00B6D81C PC1.0 0x00B53D20 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(TallGrassTriStrips, NiTriStrips);

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00864430 XB1.2.1 0x82790428 PC1.2 0x00873870 PC1.1 0x00905920 PC1.0 0x00934750 XB1.0 ?.
TallGrassTriStrips::TallGrassTriStrips(NiTriStripsData* pkModelData) : NiTriStrips(pkModelData)
{
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00864460 XB1.2.1 ? PC1.2 0x00873A20 PC1.1 0x00905AD0 PC1.0 0x009348F0 XB1.0 ?.
void TallGrassTriStrips::SetLocalBound(NiBound apBound)
{
    kInstanceBound = apBound;
    m_kWorldBound = apBound;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x008644A0 XB1.2.1 ? PC1.2 0x008738C0 PC1.1 0x00905B20 PC1.0 0x00934950 XB1.0 ?.
void TallGrassTriStrips::SetInstanceCount(UInt16 aiCount)
{
    usInstanceCount = aiCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00864600 XB1.2.1 ? PC1.2 0x00873A60 PC1.1 0x00905B10 PC1.0 0x00934780 XB1.0 ?.
UInt32* TallGrassTriStrips::GetWorldBound() { return (UInt32*)&kInstanceBound; }

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008644B0 XB1.2.1 ? PC1.2 0x008738D0 PC1.1 0x00905970 PC1.0 0x00934790 XB1.0 ?.
void TallGrassTriStrips::RenderImmediate(NiRenderer* apRenderer)
{
    m_kWorldBound = kInstanceBound;
    if (usInstanceCount > 0)
        NiTriStrips::RenderImmediate(apRenderer);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008644F0 XB1.2.1 ? PC1.2 0x00873910 PC1.1 0x009059B0 PC1.0 0x009347D0 XB1.0 ?.
void TallGrassTriStrips::OnlyRenderImmediate(NiRenderer* apRenderer)
{
    m_kWorldBound = kInstanceBound;
    if (usInstanceCount > 0)
        NiTriStrips::OnlyRenderImmediate(apRenderer);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00864530 XB1.2.1 ? PC1.2 0x00873950 PC1.1 0x009059F0 PC1.0 0x00934810 XB1.0 ?.
NiObject* TallGrassTriStrips::CreateClone(NiCloningProcess& arCloneData)
{
    return NiTriStrips::CreateClone(arCloneData);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00864610 XB1.2.1 ? PC1.2 0x008738A0 PC1.1 0x00905950 PC1.0 0x00934930 XB1.0 ?.
void TallGrassTriStrips::UpdateWorldBound()
{
    m_kWorldBound.Update(kInstanceBound, m_kWorld);
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00864540 XB1.2.1 0x82790468 PC1.2 0x00873960 PC1.1 0x00905A00 PC1.0 0x00934820 XB1.0 ?.
void TallGrassTriStrips::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiTriStrips::GetViewerStrings(apStrings);
    apStrings->Add(kInstanceBound.GetViewerString("pLocalBound"));
    apStrings->Add(NiGetViewerString("instance count", usInstanceCount));
}

// FUNCTION PC1.2.1 ? XB1.2.1 ? PC1.2 F0x00873B00 PC1.1 0x00905BC0 PC1.0 0x009349F0 XB1.0 ? TallGrassTriStrips::`scalar deleting destructor'.

// FUNCTION PC1.2.1 F0x007226E0 XB1.2.1 ? PC1.2 F0x008EE000 PC1.1 F0x007DF530 PC1.0 F0x00499C40 XB1.0 ?.
TallGrassTriStrips::~TallGrassTriStrips()
{
}
